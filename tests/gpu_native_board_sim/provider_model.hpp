#pragma once
// SIMULATED_DRIVER_OWNED_PROVIDER. Public fixture keys only. This ledger is
// deliberately outside DUT reset; it neither calls RM nor enrolls an FPGA.
#include <array>
#include <cstdint>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <tuple>
namespace native_sim {
using Key = std::array<uint8_t, 32>;
using Nonce = std::array<uint8_t, 12>;
inline Nonce xor_nonce(const Nonce &raw, const Nonce &mask) {
  Nonce n{};
  for (unsigned i = 0; i < n.size(); ++i)
    n[i] = raw[i] ^ mask[i];
  return n;
}
struct ProviderError : std::runtime_error {
  using std::runtime_error::runtime_error;
};
struct Binding {
  uint64_t request, generation, session, source, cipher, tag;
  uint32_t length;
  std::string gpu, object;
  bool operator==(const Binding &b) const {
    return std::tie(request, generation, session, source, cipher, tag, length,
                    gpu, object) == std::tie(b.request, b.generation, b.session,
                                             b.source, b.cipher, b.tag,
                                             b.length, b.gpu, b.object);
  }
};
enum class Phase {
  Reserved,
  Published,
  Submitted,
  Complete,
  Retired,
  Quarantined
};
struct Lease {
  Binding binding;
  Key key;
  Nonce nonce;
  Phase phase = Phase::Reserved;
  bool resources_held = true;
};
struct Counters {
  uint64_t iv_advances = 0, reserves = 0, publications = 0, submissions = 0,
           verified = 0, retirements = 0, reboot_retirements = 0;
};
class Provider {
  Key key_{};
  uint64_t generation_ = 0, session_ = 0, last_request_ = 0;
  bool installed_ = false, fatal_ = false;
  std::set<std::array<uint8_t, 44>> used_;
  std::map<uint64_t, Lease> leases_;
  [[noreturn]] void fail(const std::string &why) {
    fatal_ = true;
    for (auto &p : leases_)
      if (p.second.resources_held)
        p.second.phase = Phase::Quarantined;
    throw ProviderError(why);
  }
  Lease &lookup(uint64_t id) {
    auto i = leases_.find(id);
    if (i == leases_.end())
      fail("unknown native completion/reservation");
    return i->second;
  }
  void healthy() {
    if (fatal_)
      throw ProviderError("provider quarantined; simulated reboot required");
  }

public:
  Counters stats;
  bool fatal() const { return fatal_; }
  size_t used_nonce_count() const { return used_.size(); }
  const Lease &lease(uint64_t id) const { return leases_.at(id); }
  bool outstanding() const {
    for (const auto &p : leases_)
      if (p.second.resources_held)
        return true;
    return false;
  }
  void admit(const Key &key, uint64_t generation, uint64_t session) {
    healthy();
    if (outstanding())
      fail("cannot replace native scope with owned resources");
    if (generation == 0 || session == 0 ||
        (generation < generation_ ||
         (generation == generation_ &&
          (installed_ || key != key_ || session != session_))))
      fail("stale owner admission");
    key_ = key;
    generation_ = generation;
    session_ = session;
    installed_ = true;
  }
  Lease &prepare(const Binding &b, const Nonce &raw, const Nonce &mask,
                 bool prepare_success = true) {
    healthy();
    auto old = leases_.find(b.request);
    if (old != leases_.end()) {
      if (!(old->second.binding == b))
        fail("changed cached request binding");
      if (old->second.phase == Phase::Quarantined)
        fail("cached failure");
      return old->second;
    }
    if (!installed_ || b.generation != generation_ || b.session != session_)
      throw ProviderError("no matching native owner scope");
    if (outstanding())
      throw ProviderError("native ownership busy");
    if (b.request == 0 || b.request <= last_request_ || b.length != 4096 ||
        b.gpu != "GPU_SIM_0")
      throw ProviderError("invalid request identity/length/GPU");
    last_request_ = b.request;
    // Native IV advance precedes prepare/accounting. Even uncertain preparation
    // consumes the effective nonce and holds resources; no failed-reserve
    // retry.
    ++stats.iv_advances;
    ++stats.reserves;
    const Nonce nonce = xor_nonce(raw, mask);
    auto &l =
        leases_.emplace(b.request, Lease{b, key_, nonce, Phase::Reserved, true})
            .first->second;
    std::array<uint8_t, 44> identity{};
    for (unsigned i = 0; i < 32; ++i)
      identity[i] = key_[i];
    for (unsigned i = 0; i < 12; ++i)
      identity[32 + i] = nonce[i];
    if (!used_.insert(identity).second)
      fail("effective nonce reused with same key");
    if (!prepare_success)
      fail("uncertain prepare/accounting failure after IV advance");
    return l;
  }
  void published(uint64_t id, uint64_t generation, uint64_t cipher,
                 uint64_t tag, unsigned acknowledged_lines) {
    healthy();
    auto &l = lookup(id);
    if (l.phase != Phase::Reserved || generation != l.binding.generation ||
        cipher != l.binding.cipher || tag != l.binding.tag ||
        acknowledged_lines != 65)
      fail("untrusted/mismatched/premature publication");
    l.phase = Phase::Published;
    ++stats.publications;
  }
  void submit(uint64_t id) {
    healthy();
    auto &l = lookup(id);
    if (l.phase != Phase::Published)
      fail("submit without native source publication");
    l.phase = Phase::Submitted;
    ++stats.submissions;
  }
  void complete(uint64_t id, bool authenticated,
                bool private_plaintext_matches) {
    healthy();
    auto &l = lookup(id);
    if (l.phase != Phase::Submitted || !authenticated ||
        !private_plaintext_matches)
      fail("unknown/premature/failed native verification");
    l.phase = Phase::Complete;
    ++stats.verified;
  }
  void retire(uint64_t id, bool tracker_empty, bool unmaps_checked) {
    healthy();
    auto &l = lookup(id);
    if (l.phase != Phase::Complete || !tracker_empty || !unmaps_checked)
      fail("native resource retirement failure");
    l.resources_held = false;
    l.phase = Phase::Retired;
    ++stats.retirements;
  }
  void abort(uint64_t id, const std::string &reason) {
    lookup(id);
    fail(reason);
  }
  bool reset_allowed(bool native_quiescent, bool memory_quiescent) const {
    return native_quiescent && memory_quiescent && !outstanding();
  }
  void observe_datapath_reset() {
    if (outstanding())
      fail("unexpected DUT reset retains native resources");
    installed_ = false;
  }
  // Explicit SIMULATED reboot, not a claimed P1 runtime recovery API.
  // Persistent nonce history and request bindings remain; owners retire only
  // after both modeled native tracker and memory fabric have independently
  // drained.
  void reboot(bool native_quiescent, bool memory_quiescent) {
    if (!native_quiescent || !memory_quiescent)
      throw ProviderError("unquiesced simulated owner reboot");
    for (auto &p : leases_)
      if (p.second.resources_held) {
        p.second.resources_held = false;
        p.second.phase = Phase::Quarantined;
        ++stats.reboot_retirements;
      }
    installed_ = false;
    fatal_ = false;
  }
};
} // namespace native_sim
