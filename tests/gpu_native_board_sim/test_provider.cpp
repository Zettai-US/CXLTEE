#include "provider_model.hpp"
#include <iostream>
#include <stdexcept>
using namespace native_sim;
static unsigned checks = 0;
static void check(bool value, const char *name) {
  if (!value)
    throw std::runtime_error(name);
  ++checks;
}
template <class F> static void rejects(F f, const char *name) {
  try {
    f();
  } catch (const ProviderError &) {
    ++checks;
    return;
  }
  throw std::runtime_error(name);
}
static Key key(unsigned n = 0) {
  Key k{};
  for (unsigned i = 0; i < k.size(); ++i)
    k[i] = uint8_t(i + n);
  return k;
}
static Nonce iv(unsigned n) {
  Nonce v{};
  for (unsigned i = 0; i < v.size(); ++i)
    v[i] = uint8_t(i * 13 + n);
  return v;
}
static Binding binding(uint64_t id = 1, uint64_t gen = 9) {
  return Binding{id,      gen,  7,           0x10000,    0x20000,
                 0x21000, 4096, "GPU_SIM_0", "object-v7"};
}
static void finish(Provider &p, uint64_t id = 1) {
  p.published(id, 9, 0x20000, 0x21000, 65);
  p.submit(id);
  p.complete(id, true, true);
  p.retire(id, true, true);
}
int main() {
  try {
    {
      Provider p;
      p.admit(key(), 9, 7);
      auto &l = p.prepare(binding(), iv(1), iv(4));
      check(l.nonce == xor_nonce(iv(1), iv(4)), "opaque XOR nonce");
      check(l.resources_held, "reserved resources");
      auto saved = p.stats;
      p.prepare(binding(), iv(99), iv(88));
      check(p.stats.reserves == saved.reserves,
            "exact pending retry no reserve");
      finish(p);
      check(!p.lease(1).resources_held, "checked retirement");
      saved = p.stats;
      p.prepare(binding(), iv(1), iv(4));
      check(p.stats.reserves == saved.reserves &&
                p.stats.submissions == saved.submissions,
            "cached complete retry");
    }
    {
      Provider p;
      p.admit(key(), 9, 7);
      p.prepare(binding(), iv(1), iv(4));
      auto b = binding();
      b.object = "other";
      rejects([&] { p.prepare(b, iv(2), iv(3)); }, "changed binding rejected");
      check(p.lease(1).resources_held && p.fatal(),
            "changed binding quarantine");
    }
    {
      Provider p;
      p.admit(key(), 9, 7);
      p.prepare(binding(), iv(1), iv(4));
      finish(p);
      check(p.reset_allowed(true, true), "clean reset allowed");
      p.observe_datapath_reset();
      p.admit(key(), 10, 7);
      rejects([&] { p.prepare(binding(2, 10), iv(1), iv(4)); },
              "same keynonce across reset generation");
      check(p.used_nonce_count() == 1, "nonce ledger retained");
    }
    {
      Provider p;
      p.admit(key(), 9, 7);
      rejects([&] { p.prepare(binding(), iv(1), iv(4), false); },
              "uncertain prepare fails");
      check(p.stats.reserves == 1 && p.lease(1).resources_held &&
                p.used_nonce_count() == 1,
            "failed prepare burns retains");
      rejects([&] { p.reboot(false, true); }, "reboot without quiescence");
      p.reboot(true, true);
      p.admit(key(), 10, 7);
      rejects([&] { p.prepare(binding(2, 10), iv(1), iv(4)); },
              "failed prepare nonce never reused");
    }
    {
      Provider p;
      p.admit(key(), 9, 7);
      p.prepare(binding(), iv(1), iv(4));
      rejects([&] { p.published(1, 9, 0x20000, 0x21000, 64); },
              "early publication rejected");
      check(p.lease(1).resources_held, "early publication retains");
    }
    {
      Provider p;
      p.admit(key(), 9, 7);
      p.prepare(binding(), iv(1), iv(4));
      rejects([&] { p.complete(1, true, true); },
              "premature completion rejected");
    }
    {
      Provider p;
      p.admit(key(), 9, 7);
      p.prepare(binding(), iv(1), iv(4));
      p.published(1, 9, 0x20000, 0x21000, 65);
      p.submit(1);
      check(!p.reset_allowed(false, true), "outstanding native reset refused");
      rejects([&] { p.complete(1, false, false); },
              "native authentication fails");
      check(p.lease(1).resources_held, "native failure pins resource");
    }
    {
      Provider p;
      p.admit(key(), 9, 7);
      p.prepare(binding(), iv(1), iv(4));
      p.published(1, 9, 0x20000, 0x21000, 65);
      p.submit(1);
      p.complete(1, true, true);
      rejects([&] { p.retire(1, true, false); }, "cleanup failure quarantines");
      check(p.lease(1).resources_held, "cleanup failure references retained");
    }
    {
      Provider p;
      p.admit(key(), 9, 7);
      p.prepare(binding(), iv(1), iv(4));
      finish(p);
      p.admit(key(1), 10, 7);
      p.prepare(binding(2, 10), iv(1), iv(4));
      check(p.used_nonce_count() == 2, "same nonce allowed distinct key");
    }
    {
      Provider p;
      p.admit(key(), 9, 7);
      auto b = binding();
      b.generation = 8;
      rejects([&] { p.prepare(b, iv(1), iv(4)); }, "stale generation");
      check(p.stats.reserves == 0, "stale owner no native reservation");
    }
    {
      Provider p;
      p.admit(key(), 9, 7);
      p.observe_datapath_reset();
      rejects([&] { p.admit(key(), 8, 7); }, "generation rollback after reset");
    }
    {
      Provider p;
      p.admit(key(), 9, 7);
      p.observe_datapath_reset();
      p.admit(key(), 9, 7);
      check(!p.outstanding(),
            "same owner scope can re-admit after clean datapath reset");
    }
    {
      Provider p;
      p.admit(key(), 9, 7);
      rejects([&] { p.complete(77, true, true); }, "unknown completion");
    }
    {
      Provider p;
      p.admit(key(), 9, 7);
      p.prepare(binding(), iv(1), iv(4));
      rejects([&] { p.abort(1, "native timeout"); }, "timeout quarantine");
      check(p.outstanding(), "timeout keeps mapping references");
    }
    std::cout << "PASS provider checks=" << checks << "\n";
    return 0;
  } catch (const std::exception &e) {
    std::cerr << "FAIL provider " << e.what() << "\n";
    return 1;
  }
}
