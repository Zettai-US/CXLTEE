// Synthetic two-channel fullcrypto composition. Actual captured MC request keys
// own storage. Responses/provider/completion remain explicit software models.
#include "Vcxltee_native_two_channel_board_sim_top.h"
#include "provider_model.hpp"
#include "verilated.h"
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <map>
#include <openssl/evp.h>
#include <optional>
#include <set>
#include <vector>
using namespace native_sim;
using Bytes = std::vector<uint8_t>;
static void require(bool b, const std::string &s) {
  if (!b)
    throw std::runtime_error(s);
}
static Bytes readbin(const std::string &p) {
  std::ifstream f(p, std::ios::binary);
  require(bool(f), "open " + p);
  return Bytes(std::istreambuf_iterator<char>(f), {});
}
static Bytes hex(const std::string &s) {
  Bytes b;
  for (size_t i = 0; i < s.size(); i += 2)
    b.push_back(std::stoul(s.substr(i, 2), nullptr, 16));
  return b;
}
struct Fixture {
  Bytes header, k1, k2, nonce, record, plain, expected;
  Fixture(const std::string &p) {
    std::ifstream f(p + "/config.hex");
    std::string a, b, c, d;
    f >> a >> b >> c >> d;
    header = hex(a);
    k1 = hex(b);
    k2 = hex(c);
    nonce = hex(d);
    record = readbin(p + "/record_cxltc.bin");
    plain = readbin(p + "/plain_cxltc.bin");
    expected = readbin(p + "/expected_cxltc.bin");
    require(header.size() == 128 && k1.size() == 32 && k2.size() == 32 &&
                nonce.size() == 12 && record.size() == 4352 &&
                plain.size() == 4096 && expected.size() == 4112,
            "fixture shape");
  }
};
#include <algorithm>
#include <deque>
#include <random>
class Sim {
public:
  Vcxltee_native_two_channel_board_sim_top d;
  uint64_t admitted_reads = 0, native_write_accepts = 0, collisions = 0,
           stalled_collisions = 0;
  uint64_t active_b_baseline = 0;
  bool prev_publication = false;
  uint64_t t = 0, cycles = 0, aw_count = 0, w_count = 0, b_count = 0, reads = 0,
           r_count = 0, pubs = 0, pub_id = 0, pub_b = 0;
  unsigned cfg_half = 5, hdm_half = 3;
  bool stop_cfg = false, block_aw = false, block_w = false, block_b = false,
       block_r = false, bad_bid = false, bad_bresp = false, auth_seen = false;
  bool cfg_edge = false, hdm_edge = false;
  bool haw[2]{}, hw[2]{}, hb[2]{}, har[2]{}, hr[2]{};
  uint8_t host_resp[2]{};
  unsigned host_write_owed[2]{}, host_read_owed[2]{};
  Bytes host_data[2];
  using Cell = std::array<uint8_t, 64>;
  using Physical = std::pair<unsigned, uint64_t>;
  std::map<Physical, Cell> mem;
  struct Pending {
    uint64_t due, address;
    uint8_t id;
  };
  std::deque<Pending> bq[2], rq[2];
  std::set<Physical> written;
  unsigned bad_channel = 2;
  bool pending_aw = false, background_reads = false;
  unsigned background_phase[2]{}, background_done[2]{};
  uint64_t background_base = 0;

  bool pending_b() const { return !bq[0].empty() || !bq[1].empty(); }
  bool pending_r() const { return !rq[0].empty() || !rq[1].empty(); }
  Cell &cell(unsigned c, uint64_t row) {
    auto [it, fresh] = mem.try_emplace({c, row});
    if (fresh)
      it->second.fill(0xa5);
    return it->second;
  }
  Sim() {
    d.admission_enable = 1;
    d.cfg_byteenable = 15;
    for (unsigned c = 0; c < 2; ++c) {
      d.s_awsize[c] = 6;
      d.s_awburst[c] = 1;
      d.s_arsize[c] = 6;
      d.s_arburst[c] = 1;
      d.s_wstrb[c] = ~0ULL;
      d.s_wlast[c] = 1;
      d.host_source[c] = 1;
    }
  }
  void step() {
    if (background_reads && w_count > active_b_baseline)
      for (unsigned c = 0; c < 2; ++c) {
        if (background_phase[c] == 0 && background_done[c] < 8) {
          d.s_arid[c] = 0x80 + c;
          d.s_araddr[c] =
              background_base + c * 64 + (background_done[c] % 4) * 128;
          d.s_arlen[c] = 0;
          d.s_arvalid[c] = 1;
          background_phase[c] = 1;
        }
        if (background_phase[c] == 2)
          d.s_rready[c] = (cycles % 11) >= 5;
      }
    for (unsigned c = 0; c < 2; ++c) {
      // The real frontend delays readiness two cycles. Queues retain every
      // actual capture including drainage; readiness is a capacity hint, not a
      // handshake.
      d.mem_ready[c] = !block_aw && !block_w && bq[c].size() < 4 &&
                       rq[c].size() < 4 &&
                       (!background_reads || (cycles % 19) > 8);
      d.m_bvalid[c] = !bq[c].empty() && cycles >= bq[c].front().due && !block_b;
      d.m_bid[c] =
          bq[c].empty()
              ? 0
              : uint8_t(bq[c].front().id ^
                        (bad_bid && (bad_channel == 2 || bad_channel == c)
                             ? 1
                             : 0));
      d.m_bresp[c] =
          bad_bresp && (bad_channel == 2 || bad_channel == c) ? 2 : 0;
      d.m_rvalid[c] = !rq[c].empty() && cycles >= rq[c].front().due && !block_r;
      d.m_rid[c] = rq[c].empty() ? 0 : rq[c].front().id;
      d.m_rresp[c] = 0;
      d.m_rlast[c] = 1;
      Cell v{};
      v.fill(0xa5);
      if (!rq[c].empty())
        v = cell(c, rq[c].front().address);
      for (unsigned i = 0; i < 16; ++i) {
        uint32_t x = 0;
        for (unsigned j = 0; j < 4; ++j)
          x |= uint32_t(v[i * 4 + j]) << (8 * j);
        d.m_rdata[c][i] = x;
      }
    }
    d.eval();
    ++t;
    bool nc = stop_cfg ? bool(d.cfg_clk) : (t / cfg_half) % 2,
         nh = (t / hdm_half) % 2;
    cfg_edge = nc && !d.cfg_clk;
    hdm_edge = nh && !d.hdm_clk;
    for (unsigned c = 0; c < 2; ++c) {
      haw[c] = hdm_edge && d.s_awvalid[c] && d.s_awready[c];
      hw[c] = hdm_edge && d.s_wvalid[c] && d.s_wready[c];
      hb[c] = hdm_edge && d.s_bvalid[c] && d.s_bready[c];
      har[c] = hdm_edge && d.s_arvalid[c] && d.s_arready[c];
      hr[c] = hdm_edge && d.s_rvalid[c] && d.s_rready[c];
      if (haw[c])
        ++host_write_owed[c];
      if (har[c])
        ++host_read_owed[c];
      if (hb[c]) {
        require(host_write_owed[c] > 0, "host B without accepted AW");
        --host_write_owed[c];
        host_resp[c] = d.s_bresp[c];
        require(d.s_bid[c] == d.s_awid[c], "host BID custody");
      }
      if (hr[c]) {
        require(host_read_owed[c] > 0, "host R without accepted AR");
        --host_read_owed[c];
        host_resp[c] = d.s_rresp[c];
        host_data[c].assign(64, 0);
        for (unsigned i = 0; i < 64; ++i)
          host_data[c][i] = (d.s_rdata[c][i / 4] >> (8 * (i % 4))) & 255;
        require(d.s_rid[c] == d.s_arid[c] && d.s_rlast[c],
                "host RID/last custody");
      }
    }
    if (hdm_edge) {
      ++cycles;
      native_write_accepts += bool(d.native_write_accept);
      for (unsigned c = 0; c < 2; ++c) {
        admitted_reads += bool(d.admitted_read[c]);
        collisions += bool(d.mc_offer_collision[c]);
        stalled_collisions +=
            bool(d.mc_offer_collision[c] && d.mc_offer_stalled[c]);
      }
      auth_seen |= d.k1_authenticated;
      // Consume responses from their previously captured queue events before
      // enqueueing this edge's requests. No response is derived from host
      // AWADDR.
      for (unsigned c = 0; c < 2; ++c) {
        if (d.m_bvalid[c] && d.m_bready[c]) {
          require(!bq[c].empty(), "B without captured write");
          bq[c].pop_front();
          ++b_count;
        }
        if (d.m_rvalid[c] && d.m_rready[c]) {
          require(!rq[c].empty(), "R without captured read");
          rq[c].pop_front();
          ++r_count;
        }
        require(!(d.mc_capture_write[c] && d.mc_capture_read[c]),
                "MC queue simultaneous R/W");
        if (d.mc_capture_write[c]) {
          require(auth_seen, "native write before authentication");
          require(!pending_b(), "more than one native write outstanding");
          require(d.mc_capture_wr_id[c] == 0x100, "captured write ID");
          uint64_t strobe = d.mc_capture_strb[c];
          require(strobe == ~0ULL || strobe == 65535, "captured write strobes");
          Physical key{c, d.mc_capture_address[c]};
          require(written.insert(key).second, "NATIVE_PHYSICAL_ALIAS");
          auto &v = cell(c, d.mc_capture_address[c]);
          for (unsigned i = 0; i < 64; ++i)
            if ((strobe >> i) & 1)
              v[i] = (d.mc_capture_data[c][i / 4] >> (8 * (i % 4))) & 255;
          bq[c].push_back({cycles + 7, d.mc_capture_address[c],
                           uint8_t(d.mc_capture_wr_id[c])});
          ++aw_count;
          ++w_count;
        }
        if (d.mc_capture_read[c]) {
          require(d.mc_capture_rd_id[c] < 256, "captured read ID");
          rq[c].push_back({cycles + 5, d.mc_capture_address[c],
                           uint8_t(d.mc_capture_rd_id[c])});
          ++reads;
        }
        require(bq[c].size() < 8 && rq[c].size() < 8, "backend queue capacity");
      }
      // The cluster presents one publication per enable-high cycle, so count
      // its leading edge rather than every cycle it is held.
      if (d.publication_valid && !prev_publication) {
        ++pubs;
        pub_id = d.publication_reservation_id;
        pub_b = b_count;
        require(auth_seen && !pending_b() && b_count - active_b_baseline == 65,
                "publication before 65 real modeled B fence");
      }      prev_publication = d.publication_valid;

    }
    d.cfg_clk = nc;
    d.hdm_clk = nh;
    d.eval();
    if (background_reads)
      for (unsigned c = 0; c < 2; ++c) {
        if (har[c]) {
          d.s_arvalid[c] = 0;
          background_phase[c] = 2;
        }
        if (hr[c]) {
          d.s_rready[c] = 0;
          background_phase[c] = 0;
          ++background_done[c];
        }
      }
  }
  void until(const std::function<bool()> &p, const std::string &msg,
             uint64_t max = 4000000) {
    for (uint64_t n = 0; n < max; ++n) {
      step();
      if (p())
        return;
    }
    throw std::runtime_error("timeout " + msg +
                             " status=" + std::to_string(status()) +
                             " error=" + std::to_string(d.error_status));
  }
  void ticks(unsigned n) {
    uint64_t goal = cycles + n;
    until([&] { return cycles >= goal; }, "cycles");
  }
  void write(unsigned word, uint32_t value, unsigned strobe = 15) {
    d.cfg_address = word * 4;
    d.cfg_writedata = value;
    d.cfg_byteenable = strobe;
    d.cfg_write = 1;
    until([&] { return cfg_edge && d.cfg_ready; }, "CSR write");
    d.cfg_write = 0;
    d.eval();
  }
  uint32_t rd(unsigned word) {
    d.cfg_read = 1;
    d.cfg_address = word * 4;
    d.eval();
    uint32_t x = d.cfg_readdata;
    d.cfg_read = 0;
    d.eval();
    return x;
  }
  uint32_t status() { return rd(1); }
  void u64(unsigned w, uint64_t v) {
    write(w, v);
    write(w + 1, v >> 32);
  }
  void words(unsigned w, const Bytes &b) {
    require(b.size() % 4 == 0, "words length");
    for (unsigned i = 0; i < b.size() / 4; ++i)
      write(w + i, uint32_t(b[i * 4]) << 24 | uint32_t(b[i * 4 + 1]) << 16 |
                       uint32_t(b[i * 4 + 2]) << 8 | b[i * 4 + 3]);
  }
  void reset() {
    require(!pending_b() && !pending_r(),
            "hard reset requires externally quiesced memory");
    for (unsigned c = 0; c < 2; ++c)
      require(host_write_owed[c] == 0 && host_read_owed[c] == 0,
              "hard reset requires both host gates drained");
    d.cfg_rst_n = 0;
    d.hdm_rst_n = 0;
    d.external_revoke = 0;
    d.cfg_write = 0;
    d.policy_cfg_write = 0;
    d.policy_cfg_lock = 0;
    for (unsigned c = 0; c < 2; ++c) {
      d.s_awvalid[c] = d.s_wvalid[c] = d.s_arvalid[c] = d.s_bready[c] =
          d.s_rready[c] = 0;
      d.s_awsize[c] = d.s_arsize[c] = 6;
      d.s_awburst[c] = d.s_arburst[c] = 1;
    }
    ticks(8);
    d.cfg_rst_n = 1;
    d.hdm_rst_n = 1;
    ticks(2400);
    auth_seen = false;
    written.clear();
    d.policy_base = 0;
    d.policy_limit = 0x3fffff;
    d.policy_source_mask = 6;
    d.policy_cfg_write = 1;
    ticks(1);
    d.policy_cfg_write = 0;
    d.policy_cfg_lock = 1;
    ticks(1);
    d.policy_cfg_lock = 0;
    printf("DBG policy_locked=%d policy_error=%d\n", (int)d.policy_locked, (int)d.policy_error);
    require(d.policy_locked && !d.policy_error, "four IOPMP install/lock");
  }
  void install(const Fixture &f, uint64_t gen = 9, uint64_t sid = 42) {
    ticks(10);
    u64(2, gen);
    u64(6, sid);
    words(28, f.k2);
    write(0, 4);
    until([&] { return (status() & 3) == 1; }, "install");
    require(d.authority_valid, "installed authority");
  }
  void reserve(const Fixture &f, const Binding &b, const Nonce &nonce) {
    until([&] { return !d.busy; }, "prior context drain");
    ticks(10);
    active_b_baseline = b_count;
    u64(2, b.generation);
    u64(4, b.request);
    u64(6, b.session);
    u64(8, b.source);
    u64(10, b.cipher);
    u64(12, b.tag);
    write(14, b.length);
    words(16, Bytes(nonce.begin(), nonce.end()));
    words(20, f.k1);
    words(36, f.header);
    write(0, 1);
    until([&] { return d.busy || (status() & 4); }, "reserve");
  }
  void offer(unsigned c, uint64_t address, const uint8_t *bytes,
             unsigned id = 0x35, unsigned len = 0, uint64_t strobe = ~0ULL,
             bool last = true) {
    d.s_awid[c] = id;
    d.s_awaddr[c] = address;
    d.s_awlen[c] = len;
    d.s_awvalid[c] = 1;
    until([&] { return haw[c]; }, "host AW");
    d.s_awvalid[c] = 0;
    for (unsigned beat = 0; beat <= len; ++beat) {
      for (unsigned i = 0; i < 16; ++i) {
        uint32_t x = 0;
        for (unsigned j = 0; j < 4; ++j)
          x |= uint32_t(bytes[i * 4 + j]) << (8 * j);
        d.s_wdata[c][i] = x;
      }
      d.s_wstrb[c] = strobe;
      d.s_wlast[c] = last && (beat == len);
      d.s_wvalid[c] = 1;
      until([&] { return hw[c]; }, "host W");
      d.s_wvalid[c] = 0;
    }
  }
  unsigned response(unsigned c) {
    d.s_bready[c] = 1;
    until([&] { return hb[c]; }, "host B");
    d.s_bready[c] = 0;
    return host_resp[c];
  }
  void send_line(uint64_t address, const uint8_t *bytes, bool wait = true,
                 unsigned forced = 2, unsigned id = 0x35, unsigned len = 0,
                 uint64_t strobe = ~0ULL, bool last = true) {
    unsigned c = forced < 2 ? forced : ((address >> 6) & 1);
    offer(c, address, bytes, id, len, strobe, last);
    if (wait)
      response(c);
  }
  void concurrent_pair(const Fixture &f, const Binding &b, unsigned first,
                       unsigned id) {
    bool awdone[2]{}, wdone[2]{}, bdone[2]{};
    for (unsigned c = 0; c < 2; ++c) {
      unsigned line = first + c;
      d.s_awid[c] = id + (first % 4 == 0 ? c : 0);
      d.s_awaddr[c] = b.source + line * 64;
      d.s_awlen[c] = 0;
      d.s_awvalid[c] = 1;
      d.s_wstrb[c] = ~0ULL;
      d.s_wlast[c] = 1;
      for (unsigned i = 0; i < 16; ++i) {
        uint32_t x = 0;
        for (unsigned j = 0; j < 4; ++j)
          x |= uint32_t(f.record[line * 64 + i * 4 + j]) << (8 * j);
        d.s_wdata[c][i] = x;
      }
    }
    uint64_t start = cycles;
    until(
        [&] {
          for (unsigned c = 0; c < 2; ++c) {
            if (haw[c]) {
              awdone[c] = true;
              d.s_awvalid[c] = 0;
            }
            if (hw[c]) {
              wdone[c] = true;
              d.s_wvalid[c] = 0;
            }
            if (awdone[c] && !wdone[c] && cycles >= start + 2 + c * 3)
              d.s_wvalid[c] = 1;
            if (wdone[c] && cycles >= start + 10 + c * 3)
              d.s_bready[c] = 1;
            if (hb[c]) {
              bdone[c] = true;
              d.s_bready[c] = 0;
              require(host_resp[c] == 0, "concurrent port B");
            }
          }
          return bdone[0] && bdone[1];
        },
        "simultaneous port AW/W/B");
  }
  void delayed_port0_data_record(const Fixture &f, const Binding &b) {
    auto old_writes = w_count, old_publications = pubs;
    // Establish genuine AW0 custody through admission while W0 is absent.
    d.s_awid[0] = 0x62;
    d.s_awaddr[0] = b.source;
    d.s_awlen[0] = 0;
    d.s_awvalid[0] = 1;
    until([&] { return haw[0]; }, "delayed-W0 host AW0");
    d.s_awvalid[0] = 0;
    ticks(8);
    require(host_write_owed[0] == 1 && !d.s_wvalid[0] && !d.s_bvalid[0],
            "AW0 custody missing before independent port1 progress");
    // Port1 must collect and acknowledge its line without any W0 offer.
    send_line(b.source + 64, f.record.data() + 64, true, 1, 0x73);
    require(host_resp[1] == 0 && host_write_owed[1] == 0 &&
                host_write_owed[0] == 1 && !d.s_wvalid[0] && !d.s_bvalid[0],
            "port1 B did not complete independently of withheld W0");
    require(w_count == old_writes && pubs == old_publications &&
                !d.k1_authenticated,
            "partial delayed-W0 collection escaped authentication barrier");
    for (unsigned i = 0; i < 16; ++i) {
      uint32_t x = 0;
      for (unsigned j = 0; j < 4; ++j)
        x |= uint32_t(f.record[i * 4 + j]) << (8 * j);
      d.s_wdata[0][i] = x;
    }
    d.s_wstrb[0] = ~0ULL;
    d.s_wlast[0] = 1;
    d.s_wvalid[0] = 1;
    until([&] { return hw[0]; }, "delayed-W0 eventual W0");
    d.s_wvalid[0] = 0;
    require(response(0) == 0, "delayed-W0 original AW0 response");
    for (unsigned i = 2; i < 68; ++i) {
      send_line(b.source + i * 64, f.record.data() + i * 64);
      require(host_resp[(b.source / 64 + i) & 1] == 0,
              "delayed-W0 remaining frame response");
      if (i < 67)
        require(!d.k1_authenticated && pubs == old_publications,
                "delayed-W0 authentication/publication before full frame");
    }
  }
  void send_record(const Fixture &f, const Binding &b, unsigned mode = 0,
                   const Bytes *override_bytes = nullptr) {
    if (mode == 5) {
      delayed_port0_data_record(f, b);
      return;
    }
    if (mode == 4) {
      for (unsigned i = 0; i < 68; i += 2)
        concurrent_pair(f, b, i, i % 4 ? 0x49 : 0x35);
      return;
    }
    const Bytes &record = override_bytes ? *override_bytes : f.record;
    std::vector<unsigned> order(68);
    for (unsigned i = 0; i < 68; ++i)
      order[i] = i;
    if (mode == 1)
      std::reverse(order.begin(), order.end());
    if (mode == 2) {
      std::mt19937 g(0x521);
      std::shuffle(order.begin(), order.end(), g);
    }
    if (mode == 3)
      std::rotate(order.begin(), order.end() - 1, order.end());
    for (unsigned n = 0; n < 68; ++n) {
      unsigned i = order[n];
      uint64_t a = b.source + i * 64;
      send_line(a, record.data() + i * 64, false, 2, 0x30 + (i % 7));
      if (n < 67) {
        require(response((a >> 6) & 1) == 0, "collection B");
        require(!d.k1_authenticated, "authentication before 68 unique lines");
      } else {
        unsigned c = (a >> 6) & 1;
        until([&] { return d.s_bvalid[c]; }, "actual final missing line B");
        auto id = d.s_bid[c];
        auto resp = d.s_bresp[c];
        // The native cluster presents its response on enable-high cycles, so
        // retention under stall is observed across a whole enable period:
        // payload stays identical and VALID returns rather than dropping.
        ticks(5);
        until([&] { return d.s_bvalid[c]; }, "final B re-presented");
        require(d.s_bvalid[c] && d.s_bid[c] == id && d.s_bresp[c] == resp,
                "final B unstable under stall");
        response(c);
      }
    }
  }
  bool result(uint64_t id, bool expected) {
    until([&] { return status() & 4; }, "retained result");
    uint64_t got = rd(68) | (uint64_t(rd(69)) << 32);
    bool success = status() & 8;
    require(got == id && success == expected, "result id/success");
    write(0, 8);
    until([&] { return !(status() & 4); }, "result ACK");
    return success;
  }
  Bytes read_line(uint64_t address) {
    unsigned c = (address >> 6) & 1;
    d.s_araddr[c] = address;
    d.s_arid[c] = 0x70 + c;
    d.s_arlen[c] = 0;
    d.s_arvalid[c] = 1;
    until([&] { return har[c]; }, "host AR");
    d.s_arvalid[c] = 0;
    d.s_rready[c] = 1;
    until([&] { return hr[c]; }, "host R");
    d.s_rready[c] = 0;
    require(host_resp[c] == 0, "host RRESP");
    return host_data[c];
  }
  Bytes consumer_read(const Binding &b) {
    for (unsigned c = 0; c < 2; ++c)
      d.host_source[c] = 2;
    Bytes out;
    for (unsigned i = 0; i < 65; ++i) {
      auto line = read_line(i == 64 ? b.tag : b.cipher + i * 64);
      out.insert(out.end(), line.begin(), line.begin() + (i == 64 ? 16 : 64));
    }
    for (unsigned c = 0; c < 2; ++c)
      d.host_source[c] = 1;
    return out;
  }
};
static bool decrypt(const Bytes &record, const Key &key, const Nonce &nonce,
                    const Bytes &expected) {
  require(record.size() == 4112, "native length");
  EVP_CIPHER_CTX *c = EVP_CIPHER_CTX_new();
  require(c, "EVP allocation");
  Bytes p(4112);
  int n = 0, m = 0;
  bool ok =
      EVP_DecryptInit_ex(c, EVP_aes_256_gcm(), nullptr, nullptr, nullptr) ==
          1 &&
      EVP_CIPHER_CTX_ctrl(c, EVP_CTRL_GCM_SET_IVLEN, 12, nullptr) == 1 &&
      EVP_DecryptInit_ex(c, nullptr, nullptr, key.data(), nonce.data()) == 1 &&
      EVP_DecryptUpdate(c, p.data(), &n, record.data(), 4096) == 1 &&
      EVP_CIPHER_CTX_ctrl(c, EVP_CTRL_GCM_SET_TAG, 16,
                          const_cast<uint8_t *>(record.data() + 4096)) == 1;
  require(ok, "EVP setup");
  ok = EVP_DecryptFinal_ex(c, p.data() + n, &m) == 1;
  EVP_CIPHER_CTX_free(c);
  p.resize(4096);
  return ok && n + m == 4096 && p == expected;
}
// Explicit asynchronous software model. Completion cannot be supplied by the
// caller: it follows scheduled admitted reads and EVP authentication. Mapping
// release checks the model tracker and a verified completion event.
class NativeConsumerModel {
  std::map<uint64_t, Binding> mappings;
  std::optional<Binding> active;
  std::set<uint64_t> verified;
  uint64_t due = 0;

public:
  void map(const Binding &b) {
    require(mappings.emplace(b.request, b).second, "duplicate model mapping");
  }
  void submit(const Binding &b, const Sim &s) {
    require(!active && mappings.count(b.request) && mappings.at(b.request) == b,
            "native model submit ownership");
    active = b;
    due = s.cycles + 17;
  }
  bool quiescent(const Sim &s) const { return !active && !s.pending_r(); }
  bool unmap_verified(uint64_t id, const Sim &s) {
    if (!quiescent(s) || !verified.count(id) || !mappings.count(id))
      return false;
    mappings.erase(id);
    return true;
  }
  Bytes execute(Sim &s, Provider &owner, const Key &key, const Nonce &nonce,
                const Bytes &plain) {
    require(bool(active), "no native model work");
    s.until([&] { return s.cycles >= due; }, "native scheduled submission");
    Binding b = *active;
    Bytes bytes = s.consumer_read(b);
    bool good = decrypt(bytes, key, nonce, plain);
    active.reset();
    if (good)
      verified.insert(b.request);
    owner.complete(b.request, good, good);
    return bytes;
  }
  void reboot(const Sim &s) {
    require(quiescent(s), "native model reboot while work pending");
    mappings.clear();
    verified.clear();
  }
};
static void rejection(const std::function<void()> &f, const std::string &why) {
  bool rejected = false;
  try {
    f();
  } catch (const ProviderError &) {
    rejected = true;
  }
  require(rejected, "missing provider rejection " + why);
}
int main(int argc, char **argv) {
  try {
    require(argc == 3 || argc == 5,
            "usage FIXTURES OUTPUT [CFG_HALF HDM_HALF]");
    Verilated::commandArgs(argc, argv);
    Sim s;
    if (argc == 5) {
      s.cfg_half = std::stoul(argv[3]);
      s.hdm_half = std::stoul(argv[4]);
    }
    Fixture f0(std::string(argv[1]) + "/case0");
    Provider owner;
    NativeConsumerModel consumer;
    Key key{};
    std::copy(f0.k2.begin(), f0.k2.end(), key.begin());
    uint64_t generation = 0x100000009ULL, request = 0;
    unsigned groups = 0;
    auto pass = [&](const char *x) {
      ++groups;
      std::cout << "PASS " << x << std::endl;
    };
    auto binding = [&] {
      ++request;
      return Binding{request,
                     generation,
                     42,
                     0x10000,
                     0x20000 + request * 0x4000,
                     0x21000 + request * 0x4000,
                     4096,
                     "GPU_SIM_0",
                     "object-" + std::to_string(request)};
    };
    auto restart = [&] {
      require(!s.pending_b() && !s.pending_r(),
              "recovery before modeled drain");
      require(consumer.quiescent(s), "native model tracker before reboot");
      owner.reboot(consumer.quiescent(s), true);
      consumer.reboot(s);
      ++generation;
      s.reset();
      owner.admit(key, generation, 42);
      s.install(f0, generation);
    };
    auto begin = [&](const Fixture &f, Binding b, Nonce n) {
      s.auth_seen = false;
      Nonce mask{};
      for (unsigned i = 0; i < 12; ++i)
        mask[i] = 0x91 + i * 7;
      owner.prepare(b, xor_nonce(n, mask), mask);
      consumer.map(b);
      require(!consumer.unmap_verified(b.request, s),
              "unmap before native verification");
      s.reserve(f, b, n);
      require(s.d.busy, "descriptor rejected");
    };
    auto nonce = [&](unsigned family) {
      Nonce n{};
      n[0] = family;
      n[10] = request >> 8;
      n[11] = request;
      return n;
    };
    s.reset();
    s.send_line(0x10000, f0.record.data());
    require(s.host_resp[0] == 3 && s.w_count == 0, "unkeyed write");
    auto denied = s.read_line(0x20040);
    require(denied == Bytes(64, 0) && s.reads == 0, "unkeyed channel1 read");
    owner.admit(key, generation, 42);
    s.install(f0, generation);
    pass("both-port unkeyed admission and four locked IOPMPs");
    for (unsigned mode = 0; mode < 6; ++mode) {
      Fixture f(std::string(argv[1]) + "/case" +
                std::to_string(mode == 5 ? 4 : mode % 3));
      Binding b = binding();
      Nonce n{};
      std::copy(f.nonce.begin(), f.nonce.end(), n.begin());
      if (mode >= 3 && mode < 5)
        n[0] ^= 0x55 + mode;
      uint64_t wb = s.w_count, bb = s.b_count, pb = s.pubs, rb = s.reads,
               rc = s.r_count;
      begin(f, b, n);
      if (mode == 4) {
        s.background_reads = true;
        s.background_base = b.cipher;
      }
      s.send_record(f, b, mode);
      if (mode == 4) {
        s.until(
            [&] {
              return s.background_done[0] == 8 && s.background_done[1] == 8;
            },
            "overlapped admitted reads");
        s.background_reads = false;
      }
      s.result(b.request, true);
      require(s.pubs == pb + 1 && s.pub_b - bb == 65 && s.w_count - wb == 65,
              "publication requires 65 actual modeled B");
      require(s.written.size() == 65, "physical key uniqueness");
      require(s.native_write_accepts == s.w_count &&
                  s.admitted_reads == s.reads,
              "accepted requests differ from actual MC queue records");
      if (mode == 4)
        require(s.collisions && s.stalled_collisions,
                "missing stalled read/write collision coverage");
      auto &tag = s.cell((b.tag >> 6) & 1, b.tag >> 7);
      for (unsigned i = 16; i < 64; ++i)
        require(tag[i] == 0xa5, "partial tag touched guard bytes");
      owner.published(s.pub_id, b.generation, b.cipher, b.tag, s.pub_b - bb);
      owner.submit(b.request);
      consumer.submit(b, s);
      require(!consumer.quiescent(s) &&
                  !owner.reset_allowed(false, !s.pending_b()),
              "reset with native tracker active");
      Bytes native = consumer.execute(s, owner, key, n, f.plain);
      require(s.reads - rb == (mode == 4 ? 81 : 65) &&
                  s.r_count - rc == (mode == 4 ? 81 : 65),
              "actual read captures/completions");
      require(decrypt(native, key, n, f.plain),
              "physical native consumer AES-GCM bytes");
      if (mode < 3 || mode == 5)
        require(native == f.expected, "fixture ciphertext/tag match");
      owner.retire(b.request, consumer.quiescent(s),
                   consumer.unmap_verified(b.request, s));
      if (mode < 3 || mode == 5) {
        std::ofstream o(std::string(argv[2]) + "/two_channel_native_" +
                            std::to_string(mode == 5 ? 4 : mode) + ".bin",
                        std::ios::binary);
        o.write(reinterpret_cast<char *>(native.data()), native.size());
      }
      s.written.clear();
      pass(mode == 0   ? "sequential physical 65-line roundtrip"
           : mode == 1 ? "reverse input actual last missing line zero"
           : mode == 2 ? "shuffled input multiple original IDs"
           : mode == 3 ? "last-address-first without deadlock"
           : mode == 4 ? "simultaneous ports same-ID custody and overlapping "
                         "stalled MC reads/writes"
                       : "AW0 custody permits AW1/W1/B1 before withheld W0; "
                         "fullcrypto physical roundtrip");
    }
    // Once all 68 lines are captured, the reserved replay owns its existing
    // authority. Closing ordinary live admission cannot revoke that
    // reservation.
    {
      Binding b = binding();
      Nonce n = nonce(0xab);
      begin(f0, b, n);
      auto bb = s.b_count;
      for (unsigned i = 0; i < 67; ++i)
        s.send_line(b.source + i * 64, f0.record.data() + i * 64);
      s.send_line(b.source + 67 * 64, f0.record.data() + 67 * 64, false);
      s.ticks(30);
      require(!s.d.k1_authenticated, "admission drop missed replay window");
      s.d.admission_enable = 0;
      require(s.response(1) == 0,
              "captured reservation replay aborted by admission drop");
      s.result(b.request, true);
      auto wr = s.w_count;
      s.send_line(b.source, f0.record.data());
      require(s.host_resp[0] == 3 && s.w_count == wr,
              "inactive reservation reused after admission drop");
      owner.published(s.pub_id, b.generation, b.cipher, b.tag, s.pub_b - bb);
      s.d.admission_enable = 1;
      s.ticks(10);
      owner.submit(b.request);
      consumer.submit(b, s);
      Bytes native = consumer.execute(s, owner, key, n, f0.plain);
      require(decrypt(native, key, n, f0.plain), "admission-drop native bytes");
      owner.retire(b.request, consumer.quiescent(s),
                   consumer.unmap_verified(b.request, s));
      s.written.clear();
    }
    pass("captured reservation survives live admission drop; inactive context "
         "cannot reuse");
    // Corruption is in encrypted CXLTC input; no plaintext/raw ingress may
    // reach MC.
    for (unsigned kind = 0; kind < 3; ++kind) {
      Binding b = binding();
      Nonce n = nonce(0xa1);
      begin(f0, b, n);
      Bytes bad = f0.record;
      bad[kind == 0 ? 0 : kind == 1 ? 128 : 4224] ^= 1;
      auto wr = s.w_count, pb = s.pubs;
      s.send_record(f0, b, kind, &bad);
      s.result(b.request, false);
      require(s.w_count == wr && s.pubs == pb,
              "corrupt ingress wrote or published");
      rejection([&] { owner.abort(b.request, "K1/frame failure"); },
                "quarantine");
      require(owner.outstanding(), "failed provider ownership released");
      restart();
    }
    pass("corrupt header cipher tag fail before DDR capture");
    // Each invalid line is offered through an actual protected gate.
    for (unsigned kind = 0; kind < 9; ++kind) {
      Binding b = binding();
      Nonce n = nonce(0xa2);
      begin(f0, b, n);
      auto wr = s.w_count, pb = s.pubs;
      uint64_t a = b.source;
      unsigned forced = 2, len = 0;
      uint64_t strobe = ~0ULL;
      bool last = true;
      if (kind == 0) {
        s.send_line(a, f0.record.data());
        require(s.host_resp[0] == 0, "duplicate preparation");
      }
      if (kind == 1)
        forced = 1;
      if (kind == 2)
        a += 4352;
      if (kind == 3)
        a += 1;
      if (kind == 4)
        len = 1;
      if (kind == 5)
        strobe = 1;
      if (kind == 6)
        last = false;
      if (kind == 7)
        s.d.s_awsize[0] = 5;
      if (kind == 8)
        s.d.s_awburst[0] = 0;
      s.send_line(a, f0.record.data(), true, forced, 0x59, len, strobe, last);
      unsigned c = forced < 2 ? forced : ((a >> 6) & 1);
      require(s.host_resp[c] != 0, "malformed input success");
      s.result(b.request, false);
      require(s.w_count == wr && s.pubs == pb, "malformed publication");
      rejection([&] { owner.abort(b.request, "shape/collection failure"); },
                "shape");
      restart();
    }
    pass(
        "duplicate wrong-port range alignment length strobe WLAST size reject");
    // A distinct synthetic K2 exercises actual installation and full crypto,
    // while the provider and consumer retain the same explicit model
    // boundaries.
    {
      Fixture f(std::string(argv[1]) + "/case3");
      Key alternate{};
      std::copy(f.k2.begin(), f.k2.end(), alternate.begin());
      owner.reboot(consumer.quiescent(s), !s.pending_b() && !s.pending_r());
      consumer.reboot(s);
      ++generation;
      s.reset();
      owner.admit(alternate, generation, 42);
      s.install(f, generation);
      Binding b = binding();
      Nonce n{};
      std::copy(f.nonce.begin(), f.nonce.end(), n.begin());
      auto bb = s.b_count;
      begin(f, b, n);
      s.send_record(f, b, 2);
      s.result(b.request, true);
      owner.published(s.pub_id, b.generation, b.cipher, b.tag, s.pub_b - bb);
      owner.submit(b.request);
      consumer.submit(b, s);
      Bytes native = consumer.execute(s, owner, alternate, n, f.plain);
      require(native == f.expected, "alternate K2 physical output");
      owner.retire(b.request, consumer.quiescent(s),
                   consumer.unmap_verified(b.request, s));
      std::ofstream o(std::string(argv[2]) + "/two_channel_native_3.bin",
                      std::ios::binary);
      o.write(reinterpret_cast<char *>(native.data()), native.size());
      restart();
    }
    pass("distinct synthetic K2 installation and independently authenticated "
         "output");
    // External close after host AW acceptance must drain the accepted data/B
    // custody even though no new reservation or key authority survives.
    for (unsigned c = 0; c < 2; ++c) {
      Binding b = binding();
      Nonce n = nonce(0xa8);
      begin(f0, b, n);
      auto pb = s.pubs, wr = s.w_count;
      s.d.s_awid[c] = 0x61 + c;
      s.d.s_awaddr[c] = b.source + c * 64;
      s.d.s_awlen[c] = 0;
      s.d.s_awvalid[c] = 1;
      s.until([&] { return s.haw[c]; }, "accepted AW before revoke");
      s.d.s_awvalid[c] = 0;
      s.d.external_revoke = 1;
      s.ticks(7);
      require(!s.d.cleanup_done && !s.d.authority_valid,
              "AW obligation vanished at revoke");
      for (unsigned i = 0; i < 16; ++i) {
        uint32_t x = 0;
        for (unsigned j = 0; j < 4; ++j)
          x |= uint32_t(f0.record[c * 64 + i * 4 + j]) << (8 * j);
        s.d.s_wdata[c][i] = x;
      }
      s.d.s_wstrb[c] = ~0ULL;
      s.d.s_wlast[c] = 1;
      s.d.s_wvalid[c] = 1;
      s.until([&] { return s.hw[c]; }, "accepted AW W drain");
      s.d.s_wvalid[c] = 0;
      require(s.response(c) != 0, "revoked AW success");
      s.result(b.request, false);
      s.until([&] { return s.d.cleanup_done; }, "AW revoke scrub");
      require(s.pubs == pb && s.w_count == wr,
              "revoked partial collection wrote");
      rejection([&] { owner.abort(b.request, "accepted AW revoke"); },
                "AW custody quarantine");
      restart();
    }
    pass("both ports accepted AW drains W/B after revoke");
    // Config-domain secrets must also scrub before an idle close is
    // acknowledged.
    s.write(20, 0xdeadbeef);
    s.stop_cfg = true;
    s.d.external_revoke = 1;
    s.ticks(20);
    require(!s.d.authority_valid && !s.d.cleanup_done,
            "idle revoke acknowledged before stopped cfg scrub");
    s.stop_cfg = false;
    s.until([&] { return s.d.cleanup_done; },
            "cfg secret scrub acknowledgement");
    restart();
    pass("stopped config clock delays trusted secret scrub acknowledgement");
    // Backend errors preserve true ownership and cannot publish.
    for (unsigned mode = 0; mode < 4; ++mode) {
      Binding b = binding();
      Nonce n = nonce(0xa3);
      begin(f0, b, n);
      auto pb = s.pubs;
      for (unsigned i = 0; i < 67; ++i)
        s.send_line(b.source + i * 64, f0.record.data() + i * 64);
      s.bad_channel = mode / 2;
      s.bad_bid = (mode % 2) == 0;
      s.bad_bresp = (mode % 2) == 1;
      s.send_line(b.source + 67 * 64, f0.record.data() + 67 * 64);
      require(s.host_resp[1] != 0, "backend error host success");
      s.result(b.request, false);
      require(s.pubs == pb, "backend error publication");
      s.bad_bid = s.bad_bresp = false;
      rejection([&] { owner.abort(b.request, "backend uncertainty"); },
                "backend");
      restart();
    }
    pass("wrong BID and error BRESP on both physical channels block "
         "publication");
    // Revoke while collection owns an accepted transaction or crypto replay
    // runs, while a captured real MC write awaits B, and before actual MC
    // capture.
    for (unsigned phase = 0; phase < 4; ++phase) {
      Binding b = binding();
      Nonce n = nonce(0xa4);
      begin(f0, b, n);
      auto pb = s.pubs;
      if (phase == 0) {
        s.send_line(b.source + 67 * 64, f0.record.data() + 67 * 64);
        s.d.external_revoke = 1;
        s.ticks(10);
      } else {
        for (unsigned i = 0; i < 67; ++i)
          s.send_line(b.source + i * 64, f0.record.data() + i * 64);
        s.block_aw = phase == 2;
        s.block_b = phase == 3;
        s.send_line(b.source + 67 * 64, f0.record.data() + 67 * 64, false);
        if (phase == 1)
          s.until([&] { return s.d.k1_authenticated; }, "replay/auth revoke");
        if (phase == 2)
          s.ticks(10000);
        if (phase == 3)
          s.until([&] { return s.pending_b(); }, "captured B revoke");
        s.d.external_revoke = 1;
        s.ticks(10);
        require(!s.d.cleanup_done, "cleanup before held final B drain");
        s.block_aw = s.block_b = false;
        require(s.response(1) != 0, "revoked final B success");
      }
      s.result(b.request, false);
      s.until(
          [&] { return s.d.cleanup_done && !s.pending_b() && !s.pending_r(); },
          "both gates/private scrub drain");
      require(!s.d.authority_valid && s.pubs == pb,
              "revoked native authority/publication");
      rejection([&] { owner.abort(b.request, "revoke quarantine"); }, "revoke");
      restart();
    }
    pass("collection replay pre-capture and B-stall revoke drain/scrub");
    // Read response remains owed through revoke and response backpressure.
    for (unsigned c = 0; c < 2; ++c) {
      s.block_r = true;
      s.d.s_araddr[c] = 0x20000 + c * 64;
      s.d.s_arid[c] = 0x71 + c;
      s.d.s_arlen[c] = 0;
      s.d.s_arvalid[c] = 1;
      s.until([&] { return s.har[c]; }, "revoke AR");
      s.d.s_arvalid[c] = 0;
      s.until([&] { return !s.rq[c].empty(); }, "actual read capture");
      s.d.external_revoke = 1;
      s.ticks(12);
      require(!s.d.cleanup_done, "read revoke cleanup before R");
      s.block_r = false;
      s.d.s_rready[c] = 1;
      s.until([&] { return s.hr[c]; }, "revoked actual R drain");
      s.d.s_rready[c] = 0;
      s.until([&] { return s.d.cleanup_done; }, "read revoke scrub");
      restart();
    }
    pass("both channel real captured reads drain through revoke and R stalls");
    Binding dup = binding();
    Nonce original{};
    std::copy(f0.nonce.begin(), f0.nonce.end(), original.begin());
    rejection([&] { owner.prepare(dup, original, Nonce{}); },
              "persistent same-key nonce reuse across resets");
    require(owner.outstanding(), "nonce failure ownership not retained");
    pass("persistent provider nonce ledger and quarantine model");
    std::cout << "TWO_CHANNEL_BOARD_E2E_PASS groups=" << groups
              << " writes=" << s.w_count << " reads=" << s.reads
              << " modeled_B=" << s.b_count << " modeled_R=" << s.r_count
              << " admitted_reads=" << s.admitted_reads
              << " native_write_accepts=" << s.native_write_accepts
              << " collisions=" << s.collisions
              << " stalled_collisions=" << s.stalled_collisions
              << " publications=" << s.pubs
              << " verified=" << owner.stats.verified
              << " retired=" << owner.stats.retirements << std::endl;
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FAIL two_channel_board_e2e: " << e.what() << std::endl;
    return 1;
  }
}
