# SDD ledger — plan: docs/superpowers/plans/2026-10-11-cxlcc-p2-provider.md

User approved implementation of the handed-off P2A design and an isolated worktree.
Worktree: /home/5iri/ia780i_type2_vortex/.worktrees/cxlcc-p2-provider
Branch: codex/cxlcc-p2-provider; base before implementation: 37324fb.
Native scratch: /tmp/cxlcc-p2a-20261011.wDXReU/driver, pinned HEAD unchanged.
Baseline: 207 hosted C executions through six Python test methods and five launcher tests passed.

Pre-flight Task 1 -> Task 2: provider submit supplies GPU virtual address plus
is_unprotected; backend must preserve both. No address conversion via physical integers.
Pre-flight Task 2 -> Task 3: delivery is second patch over P1, prepared HEAD must
remain the NVIDIA pin so existing native tests retain their identity check.
Spec gate: user request to start implementation follows written handoff/design.
Scope: code-only; no live device actions; host compilation if available, guest
compilation separate because 6.8.0-106 headers are not installed on this host.

Task 3 packaging failure: trimEnd during mechanical patch serialization removed
the final blank context line, so fresh git apply --check rejected line 524.
Restoring the exact git diff bytes makes that check pass. First fresh tree
/tmp/cxlcc-p2-check.xxcsgx/driver retained, including failed hosted checks and
an inadvertently started P1-only build; that build was terminated and is not
P2 evidence. New validation tree: /tmp/cxlcc-p2-verified.2rpqV8/driver.

Task 3 acceptance recheck: the specification allows only repeat release on a
RELEASED view; abort was incorrectly idempotent there too. A new assertion failed
against that implementation, then passed after returning INVALID_STATE for
abort on RELEASED. Quarantine abort remains idempotent and never frees mappings.
The artifact syntax regression also caught git's cwd-based path filtering;
running numstat in its temporary fixture directory verifies all six patch paths.

Final review: fresh-context Tesla, range 37324fb..b749bfa. No actionable Critical,
Important, or Minor findings. Reviewer independently reran 276 C executions plus
11 Python tests, verified hashes, and checked all six delivery/build source files.
Final: Ruling: hardware behavior and future DAX or recycled/multiple owner scopes
remain unqualified — keep P2_PROVIDER_SOFTWARE_ONLY and existing NOT_RUN gates —
claiming deployment readiness could hide unsafe DMA lifetimes and invalidate
confidentiality or placement claims. No deferred minors.

Task 1: in progress. Source is edited only in the fresh pinned native tree;
the additive patch and hosted tests are versioned in this isolated worktree.
Task 1: complete (commits 37324fb..3922b09, tests: python3 kernel_driver/nvidia-595.91.07-cxlcc-p1/tests/test_buffer_provider.py /tmp/cxlcc-p2a-20261011.wDXReU/driver → OK)
Task 2: complete (commits 3922b09..0c0a7a2, tests: bash -c 'set -e; cd kernel_driver/nvidia-595.91.07-cxlcc-p1; python3 tests/test_buffer_provider.py /tmp/cxlcc-p2a-20261011.wDXReU/driver; python3 tests/test_native_snapshot.py /tmp/cxlcc-p2a-20261011.wDXReU/driver; python3 -m unittest discover -s tests -p test_probe.py -v' → OK)
Task 3: complete (commits 0c0a7a2..453ee84, tests: bash -c 'set -e; cd kernel_driver/nvidia-595.91.07-cxlcc-p1; python3 tests/test_buffer_provider.py /tmp/cxlcc-p2-release.xqhrqU/driver; python3 tests/test_native_snapshot.py /tmp/cxlcc-p2-release.xqhrqU/driver; python3 -m unittest discover -s tests -p "test_p*.py" -v' → Prepared P2_PROVIDER_SOFTWARE_ONLY source at /tmp/cxlcc-prepare-test-x7uwsxck/new-driver; nothing installed.)
