# Continuous native development

This is the resume checklist for the local `breeze/sugarbombs-phase-one` integration worktree on the Windows build host. The deployment/installation and save data are outside the worktree. The original `fnv_decomp` checkout and accepted reports are read-only inputs. No remote pushes.

## Resume gate

1. Read this file, the latest entries in `SYMBOL_RECONCILIATION_LEDGER.md`, and `git status --short --branch` / `git log -5`. Start from live state, not old chat counts. Inspect the whole active batch output folder, Git working-tree changes and lock before opening an integration step. Use UTC cycle folder names or a new sequence number; never reuse output.
2. Only the integration coordinator runs full Windows builds, using the canonical worktree and the lock `../.sugarbombs-native-build.lock.json`. If it exists, inspect its PID and output on the same Windows host (match command line to the guarded runner; PID alone is not proof). Do not clear a live or unverified lock. If the process demonstrably exited, preserve incomplete output and the stale lock record; continue in fresh outputs after clearing only the verified-stale lock. Never run another full-build entry point while a guarded batch owns the lock. A lock prevents collisions between participating builds, not from arbitrary user programs.
3. Read the freshest verified strict pair, provider index, and exact deltas. Start independent narrow work in up to six native worker slots, requesting GPT-6.2 Astra / ultra without substitution. Keep isolated worktrees and direct sibling coordination. Reserve independent review of the actual patch, not just the idea. Do not depend on an agent thread staying alive across wakes.
4. Apply only reviewed staged patches. Run targeted native regressions and actual-object checks, then serial fresh strict x86/x64 builds, compare every unresolved and duplicate name and the startup frontier. Build success, full retained recipe coverage, and exact intended deltas are independent gates. Use `tools/run_strict_native_cycle.py` for guarded full builds with an explicit expected-removal map. Preserve before/after artifacts; never weaken asserts, introduce new engine behavior or production placeholders, force links, or disguise the remaining failures.
5. Commit each verified correction independently and locally. Record the actual commits, tests, exact symbol changes, source/provider/owner evidence and current blocker in the ledger, then choose the next group. No installation/save changes, pushes, destructive operations or platform bypass. Significant or genuinely missing/uncertain behavior is escalated, not guessed. Do not let an individual blocked lane stop an independent one.

## Current checkpoint

Before autonomous cycle 001: integration HEAD `3471997a`; latest verified strict pair `../provider-family-integration/builds`, unresolved x86 122,956 and x64 123,040; 613 duplicate definitions each; no game executable. Index: `../provider-family-integration/index-post-copy`. These values describe the last completed comparison, not an unfinished run.

Verified cycle 001: local commits `92bc4ee4` and `39069971`; latest verified strict pair `../autonomous-cycle-001/builds`, x86 122,952 and x64 123,035 unresolved, 613 duplicates each, no game executable. See ledger before using counts. Cycle 002 is staged only when its reviewed patches and active lock/output agree; do not assume completion.

Cycle 001 folder: `../autonomous-cycle-001/`. Reviewed lanes: four narrow copy aliases/eight call edges through the existing bridge on both targets; x64-only scalar `InterlockedExchangeAdd` staging pilot in unit 2856. Their raw predicted deltas are in `expected-symbols.json`. No other symbol or runtime behavior is accepted as part of this batch. Verify actual state/output before any future claim or integration.

Next independent lanes: `BGSEncounterZone` declaration tag at the existing `TESObjectCELL::FindEncounterZone` call, if audited against the real retained caller/provider; `PathingLocation` default initialization transplant into the real typed owner (vtable and LoadGame remain separate); monitor-stream duplicate ownership (54 names per target, potentially 35 shared exact section/relocation cases under transitive-owner review). Full-path, bulk atomic variants and FindFirstFile/FindClose ownership remain higher-risk, separate tasks. Do not revive held copy pointer-truncation cases or path wrappers without resolving their prerequisites.

Verified cycle 002: commits `78120d21` and `109a311e`. Latest verified strict pair is `../autonomous-cycle-002/builds` with **122,949 x86 / 123,032 x64 unresolved** and 613 duplicate definitions each, no strict game image. Detailed local evidence and candidate next-cycle instructions: `../AUTONOMOUS_NEXT_QUEUE.md`. Do not treat those candidates as applied. First scheduled wake observed at 7:45 p.m. while the guarded cycle was active; it did not duplicate work.

## Cadence and interruption

One recurring Dot continuation checks for resumable work about every 30 minutes, not a resident process. The first consolidated scheduled progress report is due around 9:15 p.m. Central on Dec 19, then reports are roughly every two hours. It can reattach only while the required connected Windows host is available. Continue pending independent work first if a lane is blocked. Report consolidated verified results in the private chat about every two hours; do not duplicate unchanged offline notices. When a wake interrupts another live batch, retain it and report only verified status. Continue until verified project completion, Jinxy asks to stop, or no safe work remains.

Verified cycle 003: local source commits 8ec39c8f and 6b8ec90e. Latest accepted strict pair ../autonomous-cycle-003/builds with provider index ../autonomous-cycle-003/index. Unresolved 122,948 x86 / 123,032 x64, duplicate names 610 per target, no image. See ledger and actual COFF proofs. Standalone cycle 004 uses ../autonomous-cycle-004/RESUME.md. Next scheduled report remains approximately 9:15 p.m. Central.

Verified cycle 004: local constructor source commit f99e3b69. Latest accepted strict pair ../autonomous-cycle-004/builds; provider index ../autonomous-cycle-004/index. Unresolved 122,946 x86 / 123,030 x64; 610 exact duplicates per target, no image. Proof preserves actual caller sites, named stores, and held routes. Next autonomous-cycle-005 is the independently reviewed Solver scalar duplicate pair; FrameUpdate and SPECIAL Book are queued afterward.


## Accepted strict pair after resumed cycle 005

Local solver source commit `729eff16`. Use `../autonomous-cycle-005/builds` as the comparison point: 122,946 x86 and 123,030 x64 unresolved, 608 duplicate names each, no game image. Two exact duplicate leaves and eight LNK2005 records removed per target; unresolved maps and startup frontiers unchanged. See the cycle 005 ledger for exact spellings, COFF and tests. The cycle 004 index is historical, not a fresh cycle 005 index; regenerate against the accepted pair before relying on duplicate rankings. Next: `../autonomous-cycle-006/RESUME.md`, not yet applied.


## Accepted Cycle 006

Use the verified strict `../autonomous-cycle-006/builds` and fresh `../autonomous-cycle-006/index` for subsequent comparisons. Source commits `628c55f2`, `1acd3f24`, `0f2dd4a0`. 122,941 x86 / 123,025 x64 unresolved, 608 duplicate names each, 1,460 / 1,461 depth-six unresolved frontier, no image. Review packets are leads only. Preserve the separate failed long-path attempt and use short fresh build directories. Next: isolated loading-menu visibility, separate MSAA and menu duplicate candidates, not yet integrated. Pathfinding wrappers held; see ledger and parent AUTONOMOUS_NEXT_QUEUE.md.
