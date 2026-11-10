// Public synthetic simulation: actual endpoint/adapter/MC request frontend.
// Logical-address DDR/B responses and native owner remain models.
// Physical channel-address placement is intentionally not claimed here.
#include "Vcxltee_native_board_sim_top.h"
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
class Sim {
public:
  Vcxltee_native_board_sim_top d;
  uint64_t t = 0, cycles = 0, aw_count = 0, w_count = 0, b_count = 0, reads = 0,
           pubs = 0, pub_id = 0, pub_b = 0;
  bool stop_cfg = false;
  bool block_aw = false, block_w = false, block_b = false, bad_bid = false,
       bad_bresp = false, auth_seen = false;
  unsigned cfg_half = 5, hdm_half = 3;
  bool cfg_edge = false, hdm_edge = false, haw = false, hw = false, hb = false,
       har = false, hr = false;
  uint8_t host_resp = 0;
  Bytes host_data;
  std::map<uint64_t, std::array<uint8_t, 64>> mem;
  bool pending_aw = false, pending_b = false, pending_r = false;
  uint64_t addr = 0, raddr = 0;
  unsigned delay_b = 0, delay_r = 0;
  uint8_t rid = 0;
  Sim() {
    d.cfg_rst_n = 0;
    d.hdm_rst_n = 0;
    d.admission_enable = 1;
    d.cfg_byteenable = 15;
    d.s_bready = 0;
    d.s_rready = 0;
    d.s_awsize = 6;
    d.s_awburst = 1;
    d.s_wstrb = ~0ULL;
    d.s_wlast = 1;
    d.s_arsize = 6;
    d.s_arburst = 1;
    d.host_source = 1;
  }
  void step() {
    // MC AW/W readiness is shared. These inputs control the real frontend's
    // readiness pipeline; they are not independent AXI handshakes.
    d.m_awready = !pending_b && !block_aw && !block_w;
    d.m_wready = d.m_awready;
    d.m_bvalid = pending_b && delay_b == 0 && !block_b;
    d.m_bid = bad_bid ? 1 : 0;
    d.m_bresp = bad_bresp ? 2 : 0;
    d.m_arready = !pending_r;
    d.m_rvalid = pending_r && delay_r == 0;
    d.m_rid = rid;
    d.m_rresp = 0;
    d.m_rlast = 1;
    auto it = mem.find(raddr);
    for (unsigned i = 0; i < 16; ++i) {
      uint32_t v = 0;
      for (unsigned j = 0; j < 4; ++j)
        if (it != mem.end())
          v |= uint32_t(it->second[i * 4 + j]) << (8 * j);
      d.m_rdata[i] = v;
    }
    d.eval();
    ++t;
    bool nc = stop_cfg ? bool(d.cfg_clk) : (t / cfg_half) % 2,
         nh = (t / hdm_half) % 2;
    cfg_edge = nc && !d.cfg_clk;
    hdm_edge = nh && !d.hdm_clk;
    haw = hdm_edge && d.s_awvalid && d.s_awready;
    hw = hdm_edge && d.s_wvalid && d.s_wready;
    hb = hdm_edge && d.s_bvalid && d.s_bready;
    har = hdm_edge && d.s_arvalid && d.s_arready;
    hr = hdm_edge && d.s_rvalid && d.s_rready;
    if (hb) {
      host_resp = d.s_bresp;
      require(d.s_bid == d.s_awid, "host BID mismatch");
    }
    if (hr) {
      host_resp = d.s_rresp;
      host_data.assign(64, 0);
      for (unsigned i = 0; i < 64; ++i)
        host_data[i] = (d.s_rdata[i / 4] >> (8 * (i % 4))) & 255;
      require(d.s_rid == d.s_arid && d.s_rlast, "read response shape");
    }
    if (hdm_edge) {
      ++cycles;
      auth_seen |= d.k1_authenticated;
      if (d.mc_capture) {
        require(auth_seen, "native write before K1 authenticated");
        require(!pending_aw && !pending_b && d.m_awid == 0 && d.m_awlen == 0 &&
                    d.m_awsize == 6 && d.m_awburst == 1,
                "native AW shape");
        addr = d.m_awaddr;
        pending_aw = true;
        ++aw_count;
      }
      if (d.mc_capture) {
        require(d.mc_shared_ready && d.m_awvalid && d.m_wvalid,
                "actual MC captured incomplete AW/data");
        require(d.mc_capture_id == 0x100 && d.mc_capture_strb == d.m_wstrb,
                "actual MC capture ID/strobe");
        // Actual default two-channel frontend drops address bit 6. Check
        // that transform visibly; this logical DDR owner uses the original
        // request address to isolate crypto/adapter correctness. It is not
        // evidence of correct physical storage placement.
        require(d.mc_capture_address == (d.m_awaddr >> 7),
                "actual MC channel address transform");
        require(pending_aw && d.m_wlast, "W without AW/last");
        require(d.m_wstrb == ~0ULL || d.m_wstrb == 65535, "native strobe");
        auto &v = mem[addr];
        for (unsigned i = 0; i < 64; ++i)
          if ((d.m_wstrb >> i) & 1)
            v[i] = (d.mc_capture_data[i / 4] >> (8 * (i % 4))) & 255;
        pending_aw = false;
        pending_b = true;
        delay_b = 5;
        ++w_count;
      } else if (delay_b)
        --delay_b;
      if (d.m_bvalid && d.m_bready) {
        pending_b = false;
        ++b_count;
      }
      if (d.m_arvalid && d.m_arready) {
        require(d.m_arlen == 0 && d.m_arsize == 6 && d.m_arburst == 1,
                "backend AR shape");
        pending_r = true;
        delay_r = 3;
        raddr = d.m_araddr;
        rid = d.m_arid;
        ++reads;
      } else if (delay_r)
        --delay_r;
      if (d.m_rvalid && d.m_rready)
        pending_r = false;
      if (d.publication_valid) {
        ++pubs;
        pub_id = d.publication_reservation_id;
        pub_b = b_count;
        require(!pending_aw && !pending_b, "publication before memory fence");
      }
    }
    d.cfg_clk = nc;
    d.hdm_clk = nh;
    d.eval();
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
    require(!pending_aw && !pending_b && !pending_r,
            "reset with memory obligations");
    d.cfg_rst_n = 0;
    d.hdm_rst_n = 0;
    d.external_revoke = 0;
    d.s_awvalid = 0;
    d.s_wvalid = 0;
    d.s_arvalid = 0;
    d.s_bready = 0;
    d.s_rready = 0;
    d.cfg_write = 0;
    d.policy_cfg_write = 0;
    d.policy_cfg_lock = 0;
    ticks(8);
    d.cfg_rst_n = 1;
    d.hdm_rst_n = 1;
    ticks(650);
    auth_seen = false;
    d.policy_base = 0;
    d.policy_limit = 0x3fffff;
    d.policy_source_mask = 6;
    d.policy_cfg_write = 1;
    ticks(1);
    d.policy_cfg_write = 0;
    d.policy_cfg_lock = 1;
    ticks(1);
    d.policy_cfg_lock = 0;
    require(d.policy_locked && !d.policy_error, "IOPMP install");
  }
  void install(const Fixture &f, uint64_t gen = 9, uint64_t sid = 42) {
    u64(2, gen);
    u64(6, sid);
    words(28, f.k2);
    write(0, 4);
    until([&] { return (status() & 3) == 1; }, "install");
    require(d.authority_valid, "installed authority");
  }
  void reserve(const Fixture &f, const Binding &b, const Nonce &nonce) {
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
  void send_line(uint64_t address, const uint8_t *bytes, unsigned len = 0,
                 uint64_t strobe = ~0ULL, bool last = true,
                 bool wait_b = true) {
    d.s_awid = 0x35;
    d.s_awaddr = address;
    d.s_awlen = len;
    d.s_awvalid = 1;
    until([&] { return haw; }, "host AW");
    d.s_awvalid = 0;
    for (unsigned beat = 0; beat <= len; ++beat) {
      for (unsigned i = 0; i < 16; ++i) {
        uint32_t x = 0;
        for (unsigned j = 0; j < 4; ++j)
          x |= uint32_t(bytes[i * 4 + j]) << (8 * j);
        d.s_wdata[i] = x;
      }
      d.s_wstrb = strobe;
      d.s_wlast = last && (beat == len);
      d.s_wvalid = 1;
      until([&] { return hw; }, "host W");
      d.s_wvalid = 0;
    }
    if (wait_b)
      response();
  }
  unsigned response() {
    d.s_bready = 1;
    until([&] { return hb; }, "host B");
    d.s_bready = 0;
    return host_resp;
  }
  void send_record(const Fixture &f, const Binding &b,
                   const Bytes *override_bytes = nullptr) {
    const Bytes &record = override_bytes ? *override_bytes : f.record;
    for (unsigned i = 0; i < 68; ++i) {
      send_line(b.source + i * 64, record.data() + i * 64);
      require(host_resp == 0,
              "positive host response line " + std::to_string(i));
    }
  }
  bool result(uint64_t id, bool expected) {
    until([&] { return status() & 4; }, "retained result");
    uint64_t got = rd(68) | (uint64_t(rd(69)) << 32);
    bool success = status() & 8;
    require(got == id && success == expected, "result id/success");
    write(0, 8);
    until([&] { return !(status() & 6); }, "result ACK");
    return success;
  }
  Bytes read_line(uint64_t address) {
    d.s_araddr = address;
    d.s_arid = 0x72;
    d.s_arlen = 0;
    d.s_arvalid = 1;
    until([&] { return har; }, "host AR");
    d.s_arvalid = 0;
    d.s_rready = 1;
    until([&] { return hr; }, "host R");
    d.s_rready = 0;
    require(host_resp == 0, "host RRESP");
    return host_data;
  }
  Bytes consumer_read(const Binding &b) {
    d.host_source = 2;
    Bytes out;
    for (unsigned i = 0; i < 65; ++i) {
      Bytes line = read_line(i == 64 ? b.tag : b.cipher + i * 64);
      out.insert(out.end(), line.begin(), line.begin() + (i == 64 ? 16 : 64));
    }
    d.host_source = 1;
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
  bool quiescent(const Sim &s) const { return !active && !s.pending_r; }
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
      require(s.cfg_half && s.hdm_half, "nonzero clocks");
    }
    Provider owner;
    NativeConsumerModel consumer;
    uint64_t request = 0, generation = 0x100000009ULL;
    unsigned groups = 0;
    auto pass = [&](const char *label) {
      ++groups;
      std::cout << "PASS " << label << std::endl;
    };
    Fixture f0(std::string(argv[1]) + "/case0");
    Key key{};
    std::copy(f0.k2.begin(), f0.k2.end(), key.begin());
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
                     "object-version-" + std::to_string(request)};
    };
    auto begin = [&](const Fixture &f, Binding b, Nonce nonce) {
      s.auth_seen = false;
      Nonce mask{};
      for (unsigned i = 0; i < 12; ++i)
        mask[i] = 0x91 + i * 7;
      owner.prepare(b, xor_nonce(nonce, mask), mask);
      consumer.map(b);
      require(!consumer.unmap_verified(b.request, s),
              "reserved mapping released before completion");
      s.reserve(f, b, nonce);
      require(s.d.busy, "descriptor rejected");
    };
    auto restart = [&] {
      require(!s.pending_aw && !s.pending_b && !s.pending_r,
              "recovery before memory drain");
      require(consumer.quiescent(s),
              "native tracker not drained before modeled reboot");
      owner.reboot(consumer.quiescent(s),
                   !s.pending_aw && !s.pending_b && !s.pending_r);
      consumer.reboot(s);
      ++generation;
      s.reset();
      owner.admit(key, generation, 42);
      s.install(f0, generation);
    };
    s.reset();
    uint64_t before = s.aw_count;
    s.send_line(0x10000, f0.record.data());
    require(s.host_resp == 3 && s.aw_count == before,
            "unkeyed write admission");
    Bytes denied = s.read_line(0x20000);
    require(denied == Bytes(64, 0) && s.reads == 0, "unkeyed read policy");
    pass("unkeyed admission closes native write and memory read");
    owner.admit(key, generation, 42);
    s.install(f0, generation);
    s.write(0, 2);
    s.until([&] { return !s.d.authority_valid && s.d.cleanup_done; },
            "trusted CSR revoke scrub acknowledgment");
    s.install(f0, generation);
    pass("trusted CSR revoke scrub and fresh key installation");
    s.write(20, 0xdeadbeef);
    s.stop_cfg = true;
    s.d.external_revoke = 1;
    s.ticks(20);
    require(!s.d.authority_valid && !s.d.cleanup_done,
            "idle close acknowledged before stopped cfg secret scrub");
    s.stop_cfg = false;
    s.until([&] { return s.d.cleanup_done; }, "idle cfg scrub acknowledgment");
    s.d.external_revoke = 0;
    s.ticks(20);
    s.install(f0, generation);
    pass("installed idle revoke waits for cfg secret scrub even with stopped "
         "cfg clock");
    for (unsigned c = 0; c < 3; ++c) {
      Fixture f(std::string(argv[1]) + "/case" + std::to_string(c));
      Binding b = binding();
      Nonce nonce{};
      std::copy(f.nonce.begin(), f.nonce.end(), nonce.begin());
      uint64_t wb = s.w_count, bb = s.b_count, pb = s.pubs, rb = s.reads;
      begin(f, b, nonce);
      s.write(16, 0xdeadbeef);
      require(s.status() & 32, "busy nonce mutation rejection");
      s.write(0, 8);
      require(s.status() & 32, "early result ack rejection");
      s.send_record(f, b);
      s.result(b.request, true);
      require(s.pubs == pb + 1 && s.pub_id == b.request && s.pub_b - bb == 65 &&
                  s.w_count - wb == 65,
              "65-line publication contract");
      owner.published(s.pub_id, b.generation, b.cipher, b.tag, s.pub_b - bb);
      owner.submit(b.request);
      consumer.submit(b, s);
      require(!consumer.quiescent(s) &&
                  !owner.reset_allowed(consumer.quiescent(s),
                                       !s.pending_aw && !s.pending_b),
              "reset admitted while native event pending");
      Bytes native = consumer.execute(s, owner, key, nonce, f.plain);
      require(s.reads - rb == 65, "consumer bypassed admitted memory reads");
      require(native == f.expected, "all ciphertext and tag bytes");
      owner.retire(b.request, consumer.quiescent(s),
                   consumer.unmap_verified(b.request, s));
      std::ofstream o(std::string(argv[2]) + "/board_native_" +
                          std::to_string(c) + ".bin",
                      std::ios::binary);
      o.write(reinterpret_cast<const char *>(native.data()), native.size());
      require(bool(o), "write actual memory image");
      uint64_t reserves = owner.stats.reserves,
               submits = owner.stats.submissions;
      owner.prepare(b, nonce, Nonce{});
      require(owner.stats.reserves == reserves &&
                  owner.stats.submissions == submits,
              "cached request repeats work");
    }
    pass("three CSR CDC K1 native AXI admitted-read authenticated transfers "
         "and cached retries");
    s.d.host_source = 3;
    before = s.aw_count;
    s.send_line(0x10000, f0.record.data());
    require(s.host_resp == 3 && s.aw_count == before,
            "unauthorized host write");
    uint64_t reads = s.reads;
    require(s.read_line(0x24000) == Bytes(64, 0) && s.reads == reads,
            "unauthorized host read");
    s.d.host_source = 1;
    require(s.rd(20) == 0 && s.rd(28) == 0 && s.rd(16) == 0,
            "secret CSR readback");
    pass("IOPMP source isolation and write-only secret CSR");
    // Published output history is conservatively quarantined on revoke even
    // after a successful owner retirement. It cannot silently re-key in place.
    s.write(0, 2);
    s.until([&] { return !s.d.authority_valid && s.d.cleanup_done; },
            "post-publication revoke cleanup");
    require(s.d.quarantined, "published output history not quarantined");
    s.u64(2, generation + 1);
    s.u64(6, 42);
    s.words(28, f0.k2);
    s.write(0, 4);
    s.ticks(20);
    require(!s.d.authority_valid && (s.status() & 32),
            "quarantined endpoint accepted re-key without reset");
    restart();
    pass("published history quarantine blocks in-place re-key until explicit "
         "modeled recovery");
    // Revoke after host AW acceptance, before classification/endpoint
    // forwarding.
    {
      Binding b = binding();
      Nonce n{};
      n[0] = 0xa0;
      n[11] = request;
      begin(f0, b, n);
      uint64_t pub = s.pubs, wr = s.w_count;
      s.d.s_awid = 0x35;
      s.d.s_awaddr = b.source;
      s.d.s_awlen = 0;
      s.d.s_awvalid = 1;
      s.until([&] { return s.haw; }, "queued ingress AW");
      s.d.s_awvalid = 0;
      s.d.external_revoke = 1;
      for (unsigned i = 0; i < 16; ++i)
        s.d.s_wdata[i] = 0;
      s.d.s_wstrb = ~0ULL;
      s.d.s_wlast = 1;
      s.d.s_wvalid = 1;
      s.until([&] { return s.hw; }, "revoked queued ingress W", 20000);
      s.d.s_wvalid = 0;
      require(s.response() == 2, "revoked queued ingress B");
      s.result(b.request, false);
      require(s.pubs == pub && s.w_count == wr,
              "revoked queued ingress wrote native output");
      rejection([&] { owner.abort(b.request, "queued ingress revoke"); },
                "queued revoke");
      restart();
    }
    pass("queued accepted ingress AW drains after revoke");
    // Five full-record K1/frame corruptions must never reach native memory.
    for (unsigned offset : {0U, 128U, 4224U, 4240U, 4351U}) {
      Binding b = binding();
      Nonce n{};
      n[0] = 0xa1;
      n[11] = request;
      begin(f0, b, n);
      Bytes corrupt = f0.record;
      corrupt[offset] ^= 1;
      uint64_t old = s.w_count, pub = s.pubs;
      bool failed = false;
      for (unsigned i = 0; i < 68; ++i) {
        s.send_line(b.source + i * 64, corrupt.data() + i * 64);
        if (s.host_resp != 0) {
          failed = true;
          break;
        }
      }
      require(failed, "corrupt input accepted");
      s.result(b.request, false);
      require(s.w_count == old && s.pubs == pub, "corrupt input published");
      rejection([&] { owner.abort(b.request, "K1/frame failure"); }, "K1");
      require(owner.lease(b.request).resources_held,
              "K1 failure released owner");
      restart();
    }
    pass("header ciphertext tag and both padding edges fail closed");
    // Trusted descriptors still fail validation before any host payload or DDR
    // write.
    for (unsigned kind = 0; kind < 8; ++kind) {
      Binding b = binding(), wire = b;
      Nonce n{};
      n[0] = 0xa6;
      n[11] = request;
      owner.prepare(b, n, Nonce{});
      consumer.map(b);
      if (kind == 0)
        wire.cipher += 64;
      if (kind == 1)
        wire.tag = wire.cipher;
      if (kind == 2)
        wire.cipher = wire.source;
      if (kind == 3)
        wire.cipher = 1ULL << 52;
      if (kind == 4)
        wire.cipher = 0x400000000ULL;
      if (kind == 5)
        wire.generation ^= 1ULL << 32;
      if (kind == 6)
        wire.session ^= 1ULL << 32;
      if (kind == 7)
        wire.length = 4095;
      uint64_t wr = s.w_count, pub = s.pubs;
      s.reserve(f0, wire, n);
      require(!s.d.busy, "bad descriptor active");
      s.result(b.request, false);
      require(s.w_count == wr && s.pubs == pub,
              "bad descriptor wrote/published");
      rejection([&] { owner.abort(b.request, "rejected descriptor"); },
                "descriptor");
      restart();
    }
    pass("alignment output overlap source overlap address width range stale "
         "scope length rejected");
    // Shape errors must drain accepted bursts and retain native ownership.
    for (unsigned shape = 0; shape < 6; ++shape) {
      Binding b = binding();
      Nonce n{};
      n[0] = 0xa2;
      n[11] = request;
      begin(f0, b, n);
      before = s.w_count;
      uint64_t pub = s.pubs;
      s.d.s_awsize = shape == 4 ? 5 : 6;
      s.d.s_awburst = shape == 5 ? 0 : 1;
      s.send_line(b.source + (shape == 0 ? 64 : 0), f0.record.data(),
                  shape == 1 ? 1 : 0, shape == 2 ? 1 : ~0ULL, shape != 3);
      require(s.host_resp == (shape == 3 ? 3 : 2),
              "malformed AXI response shape=" + std::to_string(shape) +
                  " resp=" + std::to_string(s.host_resp));
      s.d.s_awsize = 6;
      s.d.s_awburst = 1;
      s.result(b.request, false);
      require(s.w_count == before && s.pubs == pub,
              "malformed AXI publication");
      rejection([&] { owner.abort(b.request, "malformed AXI"); }, "shape");
      restart();
    }
    pass("wrong address AWLEN AWSIZE AWBURST WSTRB WLAST drain without "
         "publication");
    // Revocation while the coupled MC request is blocked by either
    // readiness control, and while a real capture awaits delayed B.
    for (unsigned phase = 0; phase < 3; ++phase) {
      Binding b = binding();
      Nonce n{};
      n[0] = 0xa3;
      n[11] = request;
      begin(f0, b, n);
      uint64_t oldpub = s.pubs, oldb = s.b_count;
      s.block_aw = phase == 0;
      s.block_w = phase == 1;
      s.block_b = phase == 2;
      for (unsigned i = 0; i < 67; ++i) {
        s.send_line(b.source + i * 64, f0.record.data() + i * 64);
        require(s.host_resp == 0, "revoke preparation");
      }
      s.send_line(b.source + 67 * 64, f0.record.data() + 67 * 64, 0, ~0ULL,
                  true, false);
      s.until(
          [&] {
            return phase == 0   ? bool(s.d.m_awvalid)
                   : phase == 1 ? bool(s.d.m_wvalid)
                                : s.pending_b;
          },
          "stalled native phase");
      require(!owner.reset_allowed(false, false), "DMA reset allowed");
      s.d.external_revoke = 1;
      s.ticks(10);
      require(s.pubs == oldpub && !s.d.cleanup_done,
              "revoke cleanup before obligation drain");
      s.block_aw = s.block_w = s.block_b = false;
      require(s.response() == 2, "revoked host success");
      s.result(b.request, false);
      require(s.pubs == oldpub && s.b_count >= oldb + 1 && !s.pending_aw &&
                  !s.pending_b,
              "revoke obligation not drained");
      rejection([&] { owner.abort(b.request, "revoked native source"); },
                "revoke");
      require(owner.outstanding(), "revoked resources released");
      restart();
    }
    pass("revoke during AW W B stalls drains fabric and quarantines native "
         "resources");
    // Abort during crypto and in the registered-publication observation window.
    for (unsigned phase = 0; phase < 2; ++phase) {
      Binding b = binding();
      Nonce n{};
      n[0] = 0xa7;
      n[11] = request;
      begin(f0, b, n);
      uint64_t pub = s.pubs, wr = s.w_count;
      for (unsigned i = 0; i < 67; ++i)
        s.send_line(b.source + i * 64, f0.record.data() + i * 64);
      s.send_line(b.source + 67 * 64, f0.record.data() + 67 * 64, 0, ~0ULL,
                  true, false);
      s.until(
          [&] {
            return phase == 0 ? bool(s.d.k1_authenticated)
                              : bool(s.d.publication_valid);
          },
          "crypto/publication revoke window");
      s.d.external_revoke = 1;
      s.d.eval();
      require(!s.d.publication_valid, "late publication not masked");
      unsigned response = s.response();
      require(phase == 1 || response == 2, "crypto revoke host B");
      s.result(b.request, false);
      require(s.pubs == pub && (phase != 0 || s.w_count == wr),
              "revoked crypto/publication escaped");
      rejection([&] { owner.abort(b.request, "crypto/publication revoke"); },
                "late revoke");
      restart();
    }
    pass("crypto and pre-observation publication revoke prevent native "
         "submission");
    for (unsigned mode = 0; mode < 2; ++mode) {
      Binding b = binding();
      Nonce n{};
      n[0] = 0xa4;
      n[11] = request;
      begin(f0, b, n);
      uint64_t pub = s.pubs;
      for (unsigned i = 0; i < 67; ++i)
        s.send_line(b.source + i * 64, f0.record.data() + i * 64);
      s.bad_bid = mode == 0;
      s.bad_bresp = mode == 1;
      s.send_line(b.source + 67 * 64, f0.record.data() + 67 * 64);
      require(s.host_resp == 2, "bad backend response accepted");
      s.result(b.request, false);
      require(s.pubs == pub, "bad backend publication");
      s.bad_bid = s.bad_bresp = false;
      rejection([&] { owner.abort(b.request, "bad DDR response"); }, "DDR");
      restart();
    }
    pass("wrong backend BID and BRESP prevent publication");
    // The GPU model consumes actual admitted memory bytes; mutation must fail
    // auth.
    Binding b = binding();
    Nonce n{};
    n[0] = 0xa5;
    n[11] = request;
    begin(f0, b, n);
    uint64_t bb = s.b_count;
    s.send_record(f0, b);
    s.result(b.request, true);
    owner.published(s.pub_id, b.generation, b.cipher, b.tag, s.pub_b - bb);
    owner.submit(b.request);
    consumer.submit(b, s);
    s.mem[b.cipher][17] ^= 1;
    rejection([&] { consumer.execute(s, owner, key, n, f0.plain); },
              "GPU authentication");
    require(consumer.quiescent(s) && !consumer.unmap_verified(b.request, s),
            "failed native event released mappings");
    require(owner.outstanding() && owner.stats.verified == 3 &&
                owner.stats.retirements == 3,
            "failure upgraded to verified/retired");
    pass("post-publication memory mutation rejected by modeled native consumer "
         "with resources pinned");
    restart();
    Binding duplicate = binding();
    Nonce original_nonce{};
    std::copy(f0.nonce.begin(), f0.nonce.end(), original_nonce.begin());
    uint64_t reservations = owner.stats.reserves, publications = s.pubs;
    rejection([&] { owner.prepare(duplicate, original_nonce, Nonce{}); },
              "same effective key/nonce after actual DUT resets and generation "
              "changes");
    require(owner.stats.reserves == reservations + 1 && owner.outstanding() &&
                s.pubs == publications,
            "nonce reuse was released or reached RTL");
    pass("persistent owner ledger rejects nonce reuse after actual DUT resets "
         "and re-admission");
    std::cout << "BOARD_SLICE_E2E_PASS groups=" << groups
              << " verified=" << owner.stats.verified
              << " retired=" << owner.stats.retirements
              << " writes=" << s.w_count << " reads=" << s.reads
              << " publications=" << s.pubs << " ns=" << s.t << std::endl;
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FAIL board_e2e: " << e.what() << std::endl;
    return 1;
  }
}
