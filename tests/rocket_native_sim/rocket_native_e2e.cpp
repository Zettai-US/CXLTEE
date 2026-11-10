// Synthetic two-channel fullcrypto composition. Actual captured MC request keys
// own storage. Responses/provider/completion remain explicit software models.
#include "Vcxltee_rocket_native_sim_top.h"
#include "../gpu_native_board_sim/provider_model.hpp"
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
  Vcxltee_rocket_native_sim_top d;
  uint64_t admitted_reads = 0, native_write_accepts = 0, collisions = 0,
           stalled_collisions = 0;
  uint64_t active_b_baseline = 0;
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
      if (d.publication_valid) {
        ++pubs;
        pub_id = d.publication_reservation_id;
        pub_b = b_count;
        require(auth_seen && !pending_b() && b_count - active_b_baseline == 65,
                "publication before 65 real modeled B fence");
      }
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
                             " CPU_progress=" + std::to_string(d.sim_progress) +
                             " error=" + std::to_string(d.error_status));
  }
  void ticks(unsigned n) {
    uint64_t goal = cycles + n;
    until([&] { return cycles >= goal; }, "cycles");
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
    ticks(20);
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
    require(d.policy_locked && !d.policy_error, "four IOPMP install/lock");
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
        ticks(5);
        require(d.s_bvalid[c] && d.s_bid[c] == id && d.s_bresp[c] == resp,
                "final B unstable under stall");
        response(c);
      }
    }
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

int main(int argc,char **argv) {
 try {
  require(argc>=4,"usage FIXTURES OUTPUT MODE [clock halves] [+fixture_image=...] ");
  Verilated::commandArgs(argc,argv); Sim s; unsigned mode=std::stoul(argv[3]);s.d.sim_scenario=mode;
  if(argc>=6 && argv[4][0]!='+') {s.cfg_half=std::stoul(argv[4]);s.hdm_half=std::stoul(argv[5]);}
  Fixture f(std::string(argv[1])+"/case0"); Provider owner;Key key{};Nonce nonce{};
  std::copy(f.k2.begin(),f.k2.end(),key.begin());std::copy(f.nonce.begin(),f.nonce.end(),nonce.begin());
  Binding b{0x200000001ULL,0x100000009ULL,42,0x10000,0x24000,0x25000,4096,"GPU_SIM_0","rocket-public-object"};
  owner.admit(key,b.generation,b.session);owner.prepare(b,nonce,Nonce{});
  s.reset();
  s.until([&]{return s.d.sim_progress==3||s.d.sim_progress==7||s.d.sim_progress==0xdead||s.d.sim_progress==0xbad;},"CPU boot/reservation");
  if(s.d.sim_progress==0xdead||s.d.sim_progress==0xbad) {
   s.ticks(100);
   std::cerr<<"CPU diagnostic progress="<<s.d.sim_progress<<" status="<<s.d.sim_status<<" pc="<<s.d.sim_result_low<<" fetches="<<s.d.sim_fetches<<" MMIOerrors="<<s.d.sim_mmio_errors<<" cfgwrites="<<s.d.sim_cfg_writes<<std::endl;
   require(s.d.sim_fetches>0&&s.d.sim_progress==0xbad&&s.d.sim_status==9&&s.d.sim_result_low==1&&s.d.sim_mmio_errors>0&&s.d.sim_cfg_writes==0&&s.pubs==0,"mutation outside intended CPU/MMIO failure");
   throw std::runtime_error("CPU_REQUIRED_ASSERTION: actual CPU native MMIO disconnected; bounded firmware install TIMEOUT");
  }
  std::cout<<"CPU startup-line-fetches="<<s.d.sim_fetches<<" installs="<<s.d.sim_installs<<" reserves="<<s.d.sim_reserves<<" cfgwrites="<<s.d.sim_cfg_writes<<std::endl;
  require(s.d.sim_installs==1&&s.d.sim_reserves==1&&s.d.sim_fetches>0&&s.d.sim_cfg_writes>60,"CPU command/fetch evidence");
  if(mode==2) {
   s.until([&]{return s.d.sim_progress==7;},"CPU bounded timeout/cancel");
   require(s.d.busy&&s.d.sim_status==10&&s.d.sim_acks==0&&s.d.sim_revokes==0&&s.w_count==0&&s.pubs==0,"timeout/cancel ownership evidence");
   bool held=false;try{owner.abort(b.request,"CPU timeout/cancel uncertainty");}catch(const ProviderError&){held=true;}
   require(held&&owner.outstanding()&&owner.lease(b.request).resources_held&&owner.stats.retirements==0,"timeout released resources");
   std::cout<<"ROCKET_NATIVE_TIMEOUT_CANCEL_RETAINED_PASS CPU_poll_timeout=1 CPU_cancelled=1 no_ack=1 resources_held=1"<<std::endl;return 0;
  }
  require(s.d.sim_progress==3&&s.d.busy,"host injected before CPU reservation");
  Bytes record=f.record;if(mode==1)record[4224]^=1;
  if(mode==3){s.bad_bresp=true;s.bad_channel=0;}
  s.send_record(f,b,0,&record);
  s.until([&]{return s.d.sim_progress==(mode==0?5:mode==3?8:6)||s.d.sim_progress==0xbad||s.d.sim_progress==0xdead;},"CPU matching result and ACK");
  if(mode==3) {
   require(s.d.sim_progress==8&&s.d.sim_status==4&&s.d.sim_acks==0&&s.d.sim_revokes==1&&s.pubs==0&&s.w_count>0,"CPU backend quarantine/revoke assertion");
   bool held=false;try{owner.abort(b.request,"MC BRESP uncertainty");}catch(const ProviderError&){held=true;}
   require(held&&owner.outstanding()&&owner.stats.retirements==0,"backend error released ownership");
   std::cout<<"ROCKET_NATIVE_BACKEND_ERROR_RETAINED_PASS CPU_quarantined=1 no_ack=1 publication=0 resources_held=1"<<std::endl;return 0;
  }
  if(s.d.sim_progress==0xbad||s.d.sim_progress==0xdead)std::cerr<<"CPU failure progress="<<s.d.sim_progress<<" status="<<s.d.sim_status<<" stage="<<s.d.sim_result_low<<std::endl;
  require(s.d.sim_progress==(mode==0?5:6)&&s.d.sim_result_low==1&&s.d.sim_result_high==2&&s.d.sim_acks==1&&s.d.sim_mmio_errors==0,"CPU matching result/ACK assertion");
  if(mode==1){
   require(s.pubs==0&&s.d.sim_revokes==1&&s.w_count==0,"failed ingress/backend published or missed CPU revoke");
   bool held=false;try{owner.abort(b.request,"K1 tag failure");}catch(const ProviderError&){held=true;}
   require(held&&owner.outstanding()&&owner.stats.retirements==0,"corruption released resources");
   std::cout<<"ROCKET_NATIVE_CORRUPTION_RETAINED_PASS"<<" authenticated_output=0 publication=0 resources_held=1"<<std::endl;return 0;
  }
  require(s.pubs==1&&s.w_count==65&&s.b_count==65&&s.written.size()==65,"publication/actual MC count");
  auto &tag=s.cell((b.tag>>6)&1,b.tag>>7);for(unsigned i=16;i<64;i++)require(tag[i]==0xa5,"tag guard48 changed");
  owner.published(s.pub_id,b.generation,b.cipher,b.tag,s.pub_b);owner.submit(b.request);
  require(owner.outstanding()&&owner.stats.retirements==0,"early provider retirement");
  Bytes actual=s.consumer_read(b);
  require(actual==f.expected&&actual.size()==4112,"physical native ciphertext/tag mismatch");
  require(s.reads==65&&s.r_count==65&&s.admitted_reads==65&&!s.pending_r()&&!s.pending_b(),"consumer actual MC custody");
  std::ofstream o(std::string(argv[2])+"/rocket_native.bin",std::ios::binary);o.write(reinterpret_cast<const char*>(actual.data()),actual.size());o.close();
  // SIMULATED software consumer completion after actual admitted reads and EVP
  // authentication; never a physical GPU completion event.
  require(decrypt(actual,key,nonce,f.plain),"OpenSSL authenticated 4096 plaintext bytes");
  owner.complete(b.request,true,true);owner.retire(b.request,!s.pending_r()&&!s.pending_b(),true);
  require(!owner.outstanding()&&owner.stats.verified==1&&owner.stats.retirements==1,"modeled provider retirement");
  std::cout<<"ROCKET_NATIVE_E2E_CAPTURE_PASS DIRECT_SIM_FIXTURE_BOOT fetches="<<s.d.sim_fetches<<" CPUcfgwrites="<<s.d.sim_cfg_writes<<" CPUinstall="<<s.d.sim_installs<<" CPUreserve="<<s.d.sim_reserves<<" CPUack="<<s.d.sim_acks<<" writes="<<s.w_count<<" reads="<<s.reads<<" modeled_B="<<s.b_count<<" modeled_R="<<s.r_count<<" MODELED_SOFTWARE_OPENSSL_COMPLETION verified=1 retired=1"<<std::endl;
  return 0;
 }catch(const std::exception&e){std::cerr<<"FAIL rocket_native_e2e: "<<e.what()<<std::endl;return 1;}
}
