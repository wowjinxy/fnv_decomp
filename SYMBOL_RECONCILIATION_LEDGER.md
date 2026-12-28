# SugarBombs symbol reconciliation ledger

## Phase One · 2026-12-19

- Pinned baseline: `832cfa4f396625bc868eab16f0bed4d2f11496a1`, `windows-x64`.
- Windows MSVC 14.44.35207, Windows SDK 10.0.26100.0, Python 3.12.10. x86 and x64 full builds ran serially with six compiler jobs each. Both used fresh output directories and architecture-matched shared FFmpeg. No historical output, installed game or saves were changed.
- Data location: the Phase One directory alongside the original checkout contains `baseline-summary.json`, `objects-x86/report.json`, `objects-x64/report.json`, `strict-x86/{report.json,link.log,link.rsp,startup-frontier.json}`, `x86-vs-saved-routing-symbol-delta.json`, and `regression-baseline/`. Reports and compiled objects are not committed.

| Target | Objects | Strict link | Distinct unresolved | Duplicate names | Depth-six frontier |
|---|---|---|---:|---:|---:|
| x86 | 2,989/2,989; 2,979 retained inputs | LNK1120, no image | 122,961 | 613 | 1,436 |
| x64 | 2,988/2,989; unit 722 failed | Driver rejected incomplete inputs before Microsoft LINK | Not measured | Not measured | Not measured |

x86 exact set comparison versus the historical strict routing report: 76 unresolved names removed, 12 added; zero duplicate names removed or added. Historical routing used overrides, so this is a comparison of input sets, not an edit delta. The fresh x86 set is the comparator for future patches. Historical x64 reports are not substitutes for a fresh x64 link.

## Build blocker: ExtraWaterZoneMap

- **Original address/provider evidence:** `0x00437750` constructor and `0x00437850` `SetInWaterZone` already exist in `src/fallout_shared/extradataobjects.cpp`; `0x004383B0` supplies map construction evidence (vtable `0x01015FBC`). No missing engine body is alleged.
- **Referencing unit:** build recipe 722, `src/fallout_shared/extradatalist.cpp`. MSVC emits C2338 for `offsetof(ExtraWaterZoneMap, pTarget)` and `sizeof(ExtraWaterZoneMap)` using the unmodified generated header. This is a compiler blocker; there is no fresh x64 unresolved linker name or corrected signature.
- **Cause:** `extradatalist.cpp:98` includes `layout_support.h` before it reaches the water-zone map header. `layout_support.h:21,286–287,360` first imports `NiTMapBase.h` via the map headers inside `pack(4)`. The provider TU first sees the canonical map headers in native packing, via `ExtraWaterZoneMap.h`.
- **Verification:** MSVC reports (map/target/total size) x86 consumer `0xC/0x1C/0x20`; x64 failing consumer `0x18/0x30/0x38`; x64 successful provider `0x18/0x38/0x40`. A separate **syntax-only diagnostic** adding an early canonical `NiTMapBase.h` include produced `0x18/0x38/0x40` on x64 and unchanged x86 dimensions; both probes exited 0. No source edits, compile objects, linker overrides, or production configuration were involved in that diagnostic.
- **Pending correction:** keep the canonical map definitions out of the first packed include in this consumer; leave the layout assertions, storage and existing implementation intact. Await explicit approval to unblock the missing clean-checkpoint x64 strict baseline. Then confirm both real translation units' field/node layouts with the normal compiler command; run Win32 water-zone regression, establish strict x64, and compare x86 against the fresh set. Audit other consumers separately rather than broadening the include change.

## Pathing: confirmed x86 dependencies, no changes

These four names are present in both fresh and saved-routing x86 unresolved sets; none is duplicated or in the fresh depth-six frontier. COFF sections listed below are from fresh strict input objects. Original-address matches are candidate evidence only, not permission to alias incompatible ABIs. No corrected signatures are accepted yet.

| Original PC address | Fresh unresolved decorated name and referring unit | Existing candidate provider | Evidence and verification |
|---|---|---|---|
| `0x006D8A00` | `?CollectMeshes@@YAXPAUPathActor@@MPAUMeshList@@@Z`, `0862-pathbuilder.obj`; caller `0x006D4120` | `0863-pathfind.obj` SECT84, `?Pathing_FindPotentialNavmeshesForLocation@fnv_006d8a00@@YAXHMH@Z` | Pointer–float–pointer caller vs int–float–int definition. Hold pending verified pointee layouts and ABI. |
| `0x006D8A20` | `?Pathing_FindConnectedNavmeshesForLocation@@YAXPAVNiPoint3@@MPAX@Z`, `0863-pathfind.obj`, caller `GetCoverPoints` at `0x006D62E0` | `0863-pathfind.obj` SECT7F, `?Pathing_FindConnectedNavmeshesForLocation@@YAXPAXMH@Z` | Caller ignores return, last slot differs in width/type. A separate existing resolving caller at `0x006D9480` narrows an output pointer to int. |
| `0x006D8A20` | `?Pathing_FindConnectedNavmeshesForLocation@@YAEPAXMPAULoc14@@@Z`, `0872-pathinglosgridmap.obj`, caller `0x006E0320` | Same SECT7F provider | Grid initializer consumes byte result; provider returns void. A rename would hide a real return-value problem. Verify original PC wrapper/caller and list ownership first. |
| `0x006D8A40` | `_Pathing_FindNavmeshesForLocation`, two undefined references in `0863-pathfind.obj` | Same unit SECT80, `?Pathing_FindNavmeshesForLocation@@YAEPAUSearchObject@@MPAV?$BSSimpleArray@UNavMeshPtr@@$0EAA@@@_N@Z` | Existing C++ implementation returns an unsigned byte and takes typed location and mesh-array pointers plus a Boolean. Existing wrappers' return propagation and placeholder layout need independent verification. |

## Renderer: no evidence for the proposed aliases

- **Factory/vtable:** `0x00BBD0D0` `?CreateLighting30@BSShaderFactories@@YAPAVNiShader@@XZ`, referred to by `0131-bsshadermanager.obj`, defined by strict input `0180-lighting30shader.obj` (section 73). `0x010BA0F8` `??_7Lighting30Shader@@6B@` also defined (169). Constructor `0x00BBC640`, destructor `0x00BBC9C0`, scalar-deleting destructor `0x00BBEF60` all have x86 COFF definitions. Not unresolved or duplicate candidates; no changes.
- **Projected textures:** `0x011F95E4` `?projectedShadow@BSProjectedShadows@@3V?$NiPointer@VNiTexture@@@@A` and `0x011F95E8` `?projectedShadowMask@BSProjectedShadows@@3V?$NiPointer@VNiTexture@@@@A` are present in `0133-bsshadermanager_nogf_variant.obj`, through `bsprojectedshadows.inl`. Getter references from strict units 0139, 0206, 2756, 2762 resolve to 0133. Existing raw getters `?BSShaderManager_GetProjectedShadowTexture@@YAPAVNiTexture@@XZ` and `?BSShaderManager_GetProjectedShadowMaskTexture@@YAPAVNiTexture@@XZ` are not missing or duplicate. Do not alias raw address spellings to storage. Native x64 and runtime ownership are unverified.
- **Separate real frontier candidate:** `?InvalidateCanopyShadowMasksForDeviceReset@FnvStartup@@YAXXZ` unresolved in the x86 frontier from `0577-main.obj`, section 235 +0x47 (`TESMain_ResetDeviceCallback`). Original address/provider unknown. This does not justify touching either projected-texture slot. Hold until an existing provider is demonstrated.

## Regression and integration gates

- Win32 LOS: passed; 3 cycles, 2,049 handles, zero live objects. It does not test wrapper signatures.
- Win32 water-zone map: passed; typed lookup, collision handling, signed counts, target selection and teardown. No x64 runtime coverage.
- Win32 projected shadows: original harness hit a temporary executable cleanup lock. The same fixture, rerun with preserved output and fresh staged sources, exited 0; shared owner and all 15 selectors passed.
- Win32 Lighting30 fixture: blocked before native compilation by Python's expected shader-table declaration substring not matching the pinned source. No behavior pass claimed.
- Three native workers requested as GPT-6.2 Astra / ultra: independent layout review, pathing caller/provider audit, renderer ownership audit. Each had a separate detached Git worktree. Root ran the native builds and probes centrally. No engine source changes or verified integration corrections in this phase.
- Acceptance for an eventual edit: verify the original mapping and native pointee layouts; show intended caller still references the correct externally visible symbol and exactly one real provider is in that architecture's strict inputs. Run applicable regressions and compare raw added/removed unresolved and duplicate sets independently per target. No stubs, forced links or false-green caller removal.

**Historical next action:** approval was subsequently granted and the results are recorded below.

## Phase One follow-up — approved include-order correction

- Local engine commit: `9c768723`. `extradatalist.cpp` includes the canonical `NiTMapBase.h` (and transitively `NiTMapItem.h`) before `layout_support.h`. No layout assertions, pack pragmas, implementation bodies, or architecture conditionals changed. Independently reviewed against blob `dffab59d4a32fcbf3e6ed28572255e3f6a486421` before applying.
- Original reports remain in their original directories. Five historical compilation/link report and log hashes used as controls remained unchanged. New logs, responses, object reports, frontier files, the exact x86 set delta, and `summary.json` live under `verified-include-order/`, alongside the baseline worktree. Full builds and links ran serially, x64 then x86, six compile jobs. Native strict WinMain links used no override reports, diagnostic stubs or forced-link flags.

| Target | Compiled / retained | Strict linker result | Distinct unresolved | Duplicate names | Depth-six frontier |
|---|---:|---|---:|---:|---:|
| x86 | 2,989 / 2,979 | LNK1120, no executable | 122,961 | 613 | 1,436 |
| x64 | 2,989 / 2,979 | LNK1120, no executable | 123,045 | 613 | 1,437 |

`x86-exact-symbol-delta.json`: zero names added or removed from either the unresolved or duplicate-definition set. The x64 row is the first complete fresh strict linker result, after the corrective prerequisite, not a successful link or a claim about the unmodified checkpoint.

- MSVC compiled both real native generated TUs (`extradatalist` and `extradataobjects`) without forced map preincludes. In both TUs `(m_map, pTarget, sizeof)` now agrees: x64 `(0x18, 0x38, 0x40)`; x86 `(0xC, 0x1C, 0x20)`, identical before and after. The original x64 consumer `(0x18, 0x30, 0x38)` and C2338 failures remain captured.
- Six append-only layout probes from the same generated TUs passed, with the historical x86 source copies used for the before controls. Map `(hash size, table, count, size)` is x86 `(4,8,12,16)` before/after and x64 `(8,16,24,32)` after; node `(next,key,value,size)` is x86 `(0,4,8,12)` unchanged and x64 `(0,8,16,24)` after. x64 node alignment is eight. No probe assertions were added to tracked source.
- Win32 water-zone fixture passed (lookup, collisions, signed counts, target selection and teardown); Win32 LOS passed (3 cycles, 2,049 handles, zero live objects); Win32 projected shadows passed (shared ownership, cleanup and 15 selectors). LOS does not validate the four unresolved call edges. No x64 runtime test or game launch.
- Local test-only commit `382938ce` fixes the Lighting30 fixture's assumption that the namespace directly precedes the pixel-shader table. Independent review reproduced the old failure, and the entire repaired fixture matched the old extractor after removing only the unrelated light-limit insertion in memory. Providers and oracle unchanged. Win32 native fixture passed (114 pass codes, 112 pairs and masks, 679 stages, 110 commands, four filter modes).
- Native workers requested as GPT-6.2 Astra / ultra: layout patch author, independent reviewer, Lighting30 harness author, original PC pathing ABI investigator, fresh COFF/pathing ownership audit. Separate author and investigation worktrees; review was read-only and pathing workers coordinated directly. No runtime echo independently authenticated model/effort. Root applied reviewed blobs and performed all Windows compilation and linking.

### Fresh pathing evidence (no engine patch)

The four x86 names above remain unresolved, and the following x64 names are unresolved. Each architecture has zero duplicates and zero depth-six startup stops for this group. Original PC disassembly was limited to this ordinary game code using a read-only reference that passed 16/16 repository reference checks. No raw reference bytes, game executable, or original assets are included.

| Address | Exact x64 unresolved name / referencing object | Existing x64 `0863-pathfind.obj` provider |
|---|---|---|
| `0x006D8A00` | `?CollectMeshes@@YAXPEAUPathActor@@MPEAUMeshList@@@Z` / `0862-pathbuilder.obj`, once | Section 203, `?Pathing_FindPotentialNavmeshesForLocation@fnv_006d8a00@@YAXHMH@Z` |
| `0x006D8A20` | `?Pathing_FindConnectedNavmeshesForLocation@@YAXPEAVNiPoint3@@MPEAX@Z` / `0863-pathfind.obj`, once | Section 193, `?Pathing_FindConnectedNavmeshesForLocation@@YAXPEAXMH@Z` |
| `0x006D8A20` | `?Pathing_FindConnectedNavmeshesForLocation@@YAEPEAXMPEAULoc14@@@Z` / `0872-pathinglosgridmap.obj`, once | Same section 193 |
| `0x006D8A40` | `Pathing_FindNavmeshesForLocation` / `0863-pathfind.obj`, twice | Section 194, `?Pathing_FindNavmeshesForLocation@@YAEPEAUSearchObject@@MPEAV?$BSSimpleArray@UNavMeshPtr@@$0EAA@@@_N@Z` |

The PC wrappers take caller-cleaned x86 stack slots at +8/+0xC/+0x10 (address, float, address), delegate to `0x006D8A40` with the same arguments and a fourth 0/1 (provider reads a byte), clean their 16-byte outgoing stack and return without clobbering AL. The inner routine produces 0/1 in AL; the original LOS grid caller tests AL at `0x006E0394`. This proves byte behavior, not a unique C++ spelling. In the connected branch, PC `0x006D8DAA` / `0x006D8DCC` call `0x006DD6F0` / `0x006DD610` through the input object. The location logic can mutate fields; a const `NiPoint3` is not a substitute for the mutable `PathingLocation` owner.

| Original PC call site -> target | Input / output slot | Original output lifetime | Return use |
|---|---|---|---|
| `0x006D41A1` -> `0x006D8A00` | incoming `[ebp+8]`; output `[ebp-0x34]` | plain `BSSimpleArray<NavMeshPtr,1024>`, `0x0042F800` -> `0x0042F830` | ignored |
| `0x006D648B` -> `0x006D8A20` | request getter `0x0048D150`; output `[ebp-0x108]` | scratch array, `0x006DB7A0` -> `0x006C6CE0` | ignored |
| `0x006E038C` -> `0x006D8A20` | `this+0x1C`; output `[ebp-0x20]` | scratch array, `0x006C6C60` -> `0x006C6CE0` | tests AL |
| `0x006D94D2` -> `0x006D8A20` | incoming `[ebp+8]`; output `[ebp-0x3C]` | plain array, `0x0042F800` -> `0x0042F830` | ignored |

Fresh x64 COFF confirms pointer loss: `IsPathingLocationClear` computes the full stack address then passes `mov r8d,eax` (section 121, call relocation +0x42). The potential wrapper loads ECX/R8D and the connected wrapper loads R8D from 32-bit slots. The grid still consumes AL. Current grid/cover scratch placeholders (`Loc14`, `MeshCollection`) are five ints (20 bytes); the native x64 plain array layout alone needs 24 bytes before any scratch allocator state. The independently declared `BSScrapArray` header does not establish native substitute/derived layout or safe ownership. Grid also has an untyped location slot and a literal lock offset.

**Status:** original ABI and specific x64 mismatches verified; no corrected signature signed off, no replacement providers or aliases. Next isolate the original scratch constructor/destructor and location storage owners and verify typed offsets, vtables and handle lifetime on both architectures. Then reconcile the smallest coherent caller/provider group; gate on AL propagation, full-width pointers, independent review and exact link deltas.

### Renderer follow-up (no production changes)

Both arches have actual Lighting30 and projected texture storage providers. x64 `0180-lighting30shader.obj` defines `?CreateLighting30@BSShaderFactories@@YAPEAVNiShader@@XZ` (section 79) and `??_7Lighting30Shader@@6B@` (396). `0133-bsshadermanager_nogf_variant.obj` owns both projected slots (253) and getters (75/76). None is in either architecture's missing or duplicate set. Do not change these providers.

The real separate depth-three startup stop is `?InvalidateCanopyShadowMasksForDeviceReset@FnvStartup@@YAXXZ` from `0577-main.obj` (x86 section 235 +0x47; x64 section 268 +0x5B). This spelling is the native port adapter, not a separate original function. The existing decompiled PC callback `0x00872570` has the inline loop; original PC calls `0x00457050` at `0x0087264C` and `0x005477F0` at `0x00872667`, then clears state+4 at `0x00872684` if both returned pointers and the flag are nonzero. That is not the standalone projected-shadow texture clear at `0x004BAEC0`. The only exact-name definition discovered is the aborting diagnostic stub, which stays out of strict links. Next verify typed grid owner, cell lookup, output-state ownership and reset order on both targets before restoring the existing inline sequence through the native route.

No pushes; no game installation or save changes.

## Accepted-baseline cross-architecture audit — 2026-12-19 Central

Primary inputs remain the strict reports and link logs under `verified-include-order/` (2,989 compiled, 2,979 retained per target). `cross-arch-evidence/accepted-baseline-sha256.json` records 13 controls. Report SHA-256: x86 `4a2eecc9ef4d9c2cfce85fdfd44743c4a4e27f20ad9c56a87bbea3d8a585129f`; x64 `075aa74c35b353ff652e30757082b6e2555190311cc8e6317b71e85a3051d941`.

Run `py -3 -B tools/compare_arch_symbols.py <strict-x86/report.json> <strict-x64/report.json> <new-output-dir>`. The reviewed comparator keeps every raw spelling and count, records full MSVC DbgHelp displays, retains C++ widths/tags/cv/references/indirection, keeps import and direct references separate, and rejects ambiguous or unmatched names. It normalizes native pointer markers and the native member calling convention only for cross-target spelling analysis, with a second gate on raw decoration changes. C-linkage names do not encode a full prototype; explicit Win32 outer calling conventions that disappear on Win64 are separately classified. This is not an ABI or provider equivalence test. System DbgHelp used here: 10.0.19041.5848. Eight checked-in tests and 18 independent controls passed; the inventory reconstructed both original raw name/count maps exactly.

| Comparison tier | Unresolved pairs | Duplicate pairs |
|---|---:|---:|
| Exact literal overlap (independent count, not additive) | 23,561 | 31 |
| Raw identical in unambiguous one-to-one groups | 23,463 | 31 |
| Full C++ spelling pair with reviewed architecture-normalization rules | 93,908 | 520 |
| C-linkage name only | 2,745 | 50 |
| Explicit x86 convention lost on x64: candidate only | 1,994 | 8 |
| Total one-to-one spelling counterparts | 122,110 | 609 |

Unresolved: 84 ambiguous buckets contain 90 x86 and 167 x64 names; 761 x86 and 768 x64 names are one-sided by the conservative rule. Supplemental nonmerging triage links 611 width-bearing candidate pairs (352 operator-new, 183 operator-delete, 76 other) and 115 nested-calling-convention candidates. The 35 x86 and 42 x64 residual spellings are **not** a count of genuine target-only dependencies: nested/template and array-return spelling limits still leave recognizable counterparts among them. Complete per-name inventories, raw widths, and summary: `cross-arch-comparison-v2/` and `cross-arch-residuals-v2/`.

Confirmed target-specific **link** cases: the old x64-only IAT imports `__imp_InterlockedIncrement` (144 diagnostics), `__imp_InterlockedDecrement` (168), `__imp_InterlockedCompareExchange` (6) and `__imp_InterlockedExchangeAdd` (1) have no corresponding entries in the linked x64 SDK `kernel32.lib`; the Win32 SDK library has the stdcall forms `@4`, `@4`, `@12`, `@8`, respectively. This is one common x64 declaration/routing family, not four missing algorithms. Conversely x86-only `__imp__FindFirstFileA@4` in `2745-blk_00b00000_od.obj` comes from a one-argument reconstruction (original catalog IAT `0x00FDF070`); x64 emits the SDK's undecorated import and link accepts the spelling even though the source still omits the output parameter. Do not infer x64 behavioral correctness. Other residuals require source, SDK and COFF evidence before being labeled target-only.

All 613 duplicate families are accounted for: the last four are width-bearing `operator new` declarations (three members and global placement allocation), correlated by source owner and original full LNK2005 owner sets, not collapsed to one prototype. Comparing actual LNK2005 owner sets across all pairs produced **612 identical and one different**. `std::basic_string::assign(char const*, unsigned int)` has x86 listed units 0100/0805 versus x64 0805/2746/2928. COFF unit 0100 uses the widened overload on x64; 2746 and 2928 also carry x86 definitions that LINK did not report as conflicts, so these sets are not an inventory of every compatible COMDAT. Full owner sets and input log hashes: `cross-arch-evidence/duplicate-owner-comparison.json` (replay matched SHA-256 `559a8d964b5985e1f4fed68ee6800a225f5f123acda18c4cf0729c911d9ee9bb`).

### Prioritized recurring causes

1. **Scoped placeholder names referring to one real provider on both targets.** 18 unresolved `CopyStringToBuffer` spellings per target map to the existing `TaskQueueInterface::CopyStringToBuffer` at `0x00406D30`, retained unit 0607. The PC audit found 24 call sites across 18 containing functions, and the x86 native COFF counts match by caller. Next confirm each x64 declaration's argument/operation and canonical provider before rebinding, then use per-caller relocation checks and exact deltas. MediaClear and the indexed mesh store are separate narrow examples below.
2. **Recipe variants emit overlapping external helpers.** LNK2005 lists 53 shared names from monitor-stream analyzer units 1796/1797, with 35 of those also duplicated by unit 1798, on both targets. Do not drop either variant: 1797 uniquely owns original `0x00E0DA00`, 1798 owns `0x00E0DAF0` and `0x00E0E0C0`. Partition only verified identical/link-compatible helper bodies while retaining unique originals and their call ownership. No blanket COMDAT or force-link workaround.
3. **Distinct ABI or ownership despite name similarity.** Audio lock-enter/leave names map to real PC routines but currently reference different declarations of the same original storage `0x011DD3D8`, whose generated owner uses another type. Hold that pair until a shared, correct owner and balanced operations are verified. The x64 atomic-import family and the x86 FindFirstFileA issue above are separate tracks, not shared fixes.

### Pathfinding native layout and lifetime gate

All 18 isolated MSVC layout probes decoded, across nine exact staged TUs on each architecture. Measurements are from native object constants, with no game runtime:

| Type or slot | x86 | x64 |
|---|---:|---:|
| Canonical `PathingLocation`, size/alignment | `0x28/4` | `0x40/8` |
| Plain `BSSimpleArray<NavMeshPtr>`, size; buffer/count/capacity | `0x10; 4/8/C` | `0x18; 8/10/14` |
| Default and parameterized scratch ctor types, size; heap offset | `0x14; 0x10` | `0x20; 0x18` |
| Three `BSScrapArray` virtuals' compiled types, size; heap offset | `0x14; 0x10` | `0x28; 0x20` |
| Grid `Loc14` and cover `MeshCollection` storage, size | `0x14` | `0x14` |

x64 grid ctor code stages the location at `this+0x30` and radius at `+0x70`; the initializer uses location `+0x24` and both takes the lock and writes radius at `+0x4C`. The scratch locals are too small even for the x64 ctor view, and that view writes the heap pointer eight bytes before the allocator view expects it. The original x86 scratch vtable `0x0106C6E0` preserves a chosen heap at `+0x10`; scratch dtor `0x006C6CE0` clears through the scratch vtable before invoking plain base dtor `0x0042F830`. Its allocator slots (`0x006F2870`, `0x006CF4A0`, `0x006CFC20`) dispatch through the saved heap; existing staged specialization bodies still use a four-byte element stride, not a native 8-byte NavMeshPtr. Do not swap in a generic array, mask a wrong offset, or assume destructor lifetime from names.

Original x86 wrappers pass mutable location address, float radius and output address in three caller-cleaned stack slots, forward their 0/1 selector and AL result, and the existing LOS grid tests AL. Fresh x64 machine code has the previous pointer narrowing and incompatible ownership. **Keep all four wrapper dependencies open.** Next gate is a shared typed location/storage owner and two-architecture mode/early-failure fixture that checks allocation/free owner identity and return propagation. Existing Win32 LOS can exercise traversal only. Directly observed PC smart-pointer assignment releases the old handle before storing/retaining the new one; the native helper retains new first and releases old last. That distinction was not changed or validated for destructor reentrancy.

### Two independently reviewed shared corrections

- `6e3490a1`: in `NavMeshSearch::BuildNodePath` (`0x006A6B70`), use the existing typed `BSSimpleArray<NavMeshPtr>::GetAt(unsigned)` provider from unit 0722 for the guarded store. Original `0x006A6E4D` calls the slot helper `0x00877A30`; `0x006A6E54` assigns the retained handle through `0x0042F4C0`. No change to the branch, ownership sequence, or loop. The active unit-0855 recipe key moved to the typed spelling at the same PC address.
- `3faba7d8`: both `FalloutAudioMedia_MediaClear` calls in unit 0412 now target the already-retained global routine in unit 0498 instead of the erroneous `StartMenu` static declaration. Original `0x008300F6` and `0x008304A8` both target `0x0082FA30`, as does unchanged correct caller `0x007D0ACD`. The matching recipe key follows the same address. No lock-enter/leave or provider behavior changed. The provider's pre-existing media-bank dependencies still prevent full execution.

Serial fresh verification under `post-shared-reconciliation-v1/`: both architectures compiled all 2,989 units, retained 2,979 object inputs, and ran normal strict links with no overrides or diagnostic stubs. Both still fail with LNK1120; no game executable. All 13 accepted-baseline hashes were unchanged after verification.

| Target | Before / after distinct unresolved | Before / after duplicates | Exact added/removed names |
|---|---:|---:|---|
| x86 | 122,961 / 122,959 | 613 / 613 | Two intended names removed; no additions, no duplicate deltas |
| x64 | 123,045 / 123,043 | 613 / 613 | Two intended names removed; no additions, no duplicate deltas |

Removed on both: `?FalloutAudioMedia_MediaClear@StartMenu@@SAXXZ`. Removed on x86: `??A?$BSSimpleArray@UNavMeshPtr@@$0EAA@@@QAEAAUNavMeshPtr@@I@Z`. Removed on x64: `??A?$BSSimpleArray@UNavMeshPtr@@$0EAA@@@QEAAAEAUNavMeshPtr@@I@Z`. All three changed caller sections had identical code bytes and exactly one retargeted relocation each; both retained providers had the same function bytes and relocation targets (including associated sections where present and equivalent renumbered local strings). The initial whole-object byte gate rejected unrelated path/metadata and compiler-local identifiers; exact scoped evidence is in each `*-exact-edge-verification.json`, with the initial run preserved.

Each depth-six startup frontier now includes 28 previously unresolved names newly reachable through the corrected call graph; none is a newly introduced global unresolved symbol. The old MediaClear spelling leaves the frontier. The Win32 LOS and Audio/Core fixtures passed. The targeted production-store fixture (`7e57e45b`) confirms old exact operator[] unresolved failures on both targets, and new Win32/Win64 executables pass distinct indexed slots, full native pointer stride, guarded success/failure and retained-handle lifetime. It uses a controlled resolver and payload, not the full engine or scratch wrapper chain. No game was launched, no installation or saves changed, and nothing was pushed.

Native worker assignments: comparator, independent comparator review, shared root-cause/media correction, independent media review, pathing lifetime/accessor correction, native layout and independent accessor/test review. All requested GPT-6.2 Astra / ultra. Effective settings not independently echoed. Separate worktrees for authors; central sequential MSVC runs.

## Provider families and bounded Windows/ownership audit — 2026-12-19 Central

Input baselines: `verified-include-order/` and `post-shared-reconciliation-v1/`; the latter is the primary comparison for new deltas. The reviewed `tools/index_provider_families.py` streams both strict LINK logs, reconciles per-symbol counts with each full JSON report and preserves all raw names, display signatures, file/recipe identifiers, exact diagnostic sites, duplicate owners and frontier stops. Candidate original PC addresses retain the exact manifest lookup/recipe provenance; neither cross-architecture spelling nor common address is a merge instruction. Unknown original addresses, architecture signature differences, folded providers, incompatible owners, and support objects without a TU are visible. A candidate recipe owner is not an actual native COFF definition. `--vetted` attaches manually reviewed per-architecture, per-raw, per-recipe-row evidence; a vetted owner does not transfer to other owners or to omitted link inputs.

Run from the ledger worktree: `py -3 -B tools/index_provider_families.py build/units.json ../post-shared-reconciliation-v1 ../NEW_OUTPUT_DIR` (optional `--vetted ../provider-family-integration/copy-vetted.json` for the six verified raw edges). `py -3 -B tools/test_index_provider_families.py`: 8/8 groups, including folded address, nonretained owner, and input/log count rejection. Unmodified accepted runs are `provider-index-verified-include-order/` and `provider-index-post-shared-v1/`; vetted output is under `provider-family-integration/`. Independent reviewer reconstructed the full raw/owner maps.

| Input | x86/x64 unique unresolved names | x86/x64 unresolved LINK lines | x86/x64 duplicate LINK lines |
|---|---:|---:|---:|
| `verified-include-order` | 122,961 / 123,045 | 159,211 / 159,428 | 1,129 / 1,130 |
| `post-shared-reconciliation-v1` | 122,959 / 123,043 | 159,209 / 159,426 | 1,129 / 1,130 |

The vetted queue ranks `0x00406D30` first for six reviewed raw edges (three per target), despite 169 additional address-only/ambiguous edges in that packet. Those other edges do not boost the rank or authorize a binding. Both inventories preserve 613 duplicate names per target, 25,334 candidate review packets, and no unassigned or mismatched diagnostic counts. On the primary input, 112,754 x86 and 112,263 x64 unresolved names have at least one candidate original PC address; these counts are not resolutions. As a negative control, original `0x0084E3A0` has 428 address-only candidate names on each target and gets no strong rank boost. Exact spelling + same-caller-recipe leads at `0x008D4500`, `0x009B3160`, `0x00AFDF00` and `0x00546C20` are triage only; verify retained native providers and behavior before edits.

### Shared group ranking

1. **CopyStringToBuffer (`0x00406D30`), both targets.** Three audited local buffers have the strongest evidence and lowest integration risk. All 18 scoped aliases were traced; the remaining 15 have owner/ABI prerequisites. A separate `TaskQueueAttachHelper` alias (19th raw spelling) also reaches this PC address but is not interchangeable. Next candidate work: review the four local-array calls in `005636E0`, `005B6B50`, `005B72F0`, `005BA7C0` for staging scope isolation without taking on their unrelated queue classes.
2. **Monitor-stream analyzer duplicate ownership (up to 53 reported shared names), both targets.** Same reported collisions in 1796/1797/1798 and three original bodies uniquely owned by variants. High possible leverage, higher risk. First partition by exact native COMDAT/reloc/body ownership; do not drop whole units.
3. **Native scalar InterlockedExchangeAdd exception (one exact x64 import, two proven calls).** Low breadth and bounded pilot; do not generalize to address-taken wrappers or pointer CAS. Keep separate from x86 FindFirstFileA diagnosis and from shared provider counts.
4. **Pathing scratch/grid/cover ownership.** Four shared unresolved names and additional callers, but highest risk. Validate existing typed default location provider and scratch inheritance/lifetime before a wrapper patch.

### CopyStringToBuffer evidence

All 18 scoped opposing-target spellings in eight TUs map to the retained 0607 provider. On a PC image passing all 16 reference controls, 24 direct caller sites target `0x00406D30`, marshal three dwords and clean 12 bytes in the caller. The provider is a 25-byte wrapper over original `_strcpy_s` (`0x00EC65A6`), ends in plain `ret`, and none of the audited sites uses a result from the copy operation before the register is clobbered or the void path returns. Native retained signature: static `void __cdecl(char*, unsigned int, const char*)`; native x64 carries destination/source full-width in RCX/R8 and the unsigned count in EDX, widening it at the CRT boundary. Both accepted native targets contain 24 actual call relocations to the scoped spellings. The portable [call-site audit](COPY_STRING_PROVIDER_AUDIT.md) lists every scoped caller. Exact decorated pairs, sites, register audit, input hashes and hold reasons are in `cross-arch-evidence/COPY_STRING_EVIDENCE.md`, `copy-abi-evidence.json` and `verify_copy_abi.py`.

Separate ninth TU 2644 holds `TaskQueueAttachHelper::CopyStringToBuffer`. The PC call at `0x004F8ADD` passes `this+4`, capacity 260, and a true source pointer to the same provider; its sibling writes the matching original file-handle slot at `+0x108`. The native x64 shell sign-extends a 32-bit source and still writes `this+4`, despite a native vptr being eight bytes before a typed filename buffer. Keep it out of the patch. Of the 18 scoped spellings, the save setters `0x00851F60`, `0x00851F90`, `0x00852030` also demonstrably narrow x64 source pointers. Some other held names have native argument widths but unproven receiver offsets, returned pointer width, globals or allocator lifetime. The ledger does not count any hold as a resolved dependency.

### Pathfinding: original ownership narrowed; native wrappers unchanged

- Original RTTI `0x0106C6E0` / locator `0x0111613C` identifies `BSScrapArray<NavMeshPtr,1024>` with the sole nonvirtual `BSSimpleArray<NavMeshPtr,1024>` base at offset zero; existing independent-field public template cannot be assumed a match. Cover requests an 8-slot reserve, 0 live elements, null heap defaulting to the current thread; grid default reserves zero. Original scratch allocator is thread selected, the scratch vtable frees before base destructor, and no global change to unrelated `BSScrapArray<T>` types is warranted. Audit four additional default-ctor obstacle callers (`0x006C1395`, `0x006C1853`, `0x006C1B4D`, `0x006C52BF`) besides grid; direct calls are not proof indirect/unwind paths are absent.
- Original GridMap is a 0x54-byte NiRefObject with concrete `NiTMap<unsigned,PathingLOSGrid*>` at +8, PathingLocation +0x1C, writer lock two DWORDs at +0x4C. Both original owning allocations use 0x54 and its deleting destructor agrees. Initialize and AddNavMeshes recursively take the same writer lock; replacing it with a nonrecursive lock changes behavior. The native proposed natural layout is not yet proven for its actual owning allocators; the prior native constructor and initializer layouts already disagree. Save/load serializes three scalars and the location through virtual methods, not a native pointer or raw struct.
- A real typed `PathingLocation` ctor currently resolves to an empty-body reconstruction (compiler vptr and the default point construction only): original `0x006DCBB0` also fills FLT_MAX coordinates, nulls owner pointers, and initializes `DEADDEAD`, `FFFF` and zero flags. Existing original-mapped body elsewhere writes a raw PC vtable; it is not a native alias candidate. Cover RTTI shows `PathingRequestCover` via base layout, while staging uses different x64 layout/return shells, and `0x0048D150` still lacks a verified typed native owner. Before integrating wrapper changes, first verify an independently owned location default/placement/copy contract; then build an isolated real scratch specialization probe covering actual derived vtable, owner identity, reserve-vs-live counts, retain/release under growth and early cleanup.

### Bounded Windows compatibility investigations

- SDK 10.0.26100 scalar `InterlockedIncrement`, `Decrement`, `CompareExchange` and `ExchangeAdd`: x64 import library does not supply the legacy names; Win32 supplies stdcall imports. Installed SDK header uses intrinsic forms on x64. Do not blanket-rewrite: current sets mix C/C++, const and nonconst declarations, address-taken callbacks and multiple `tessaveloadgame` sites narrowing pointer CAS through 32-bit `long`. Smallest next pilot is x64 only: ordinary PC sites `0x00DF7A60` and `0x00DF9840` use the exact 32-bit counter increment by 1, ignore the old value and independently signal a semaphore; one legacy import in unit 2856. A candidate must preserve both branches/order and remove only that exact raw name.
- `FindFirstFileA`: original `0x00B01510` first pushes local `WIN32_FIND_DATAA` address, invokes the vtable getter (`0x005D43C0`, plain ret; does not pop an argument), pushes returned ANSI filename, then calls the true API. It closes on success and returns a Boolean; it never writes its apparent timestamp output argument. The original `0x00B01AF0` has a related Boolean contract; a separate routine `0x00B01B60` writes timestamp output. The present same translation unit has malformed direct and address-taken declarations and int handles. Keep that group open until coherent typed `HANDLE`/`FindClose` changes preserve all call contracts. SDK legal declarations/closes plus all four scalar atomics passed standalone on both targets: `HANDLE` 4/8, `WIN32_FIND_DATAA` 0x140, `LONG` 4. Object-only negative control with wrong old prototype emitted `__imp__FindFirstFileA@4` on x86 but regular `__imp_FindFirstFileA` on x64, proving why x64 symbol resolution can hide the error. The wrong prototype was not executed, and no production compatibility edits were made.

### Verified three-call native correction

Local `1c2617c7` routes only `0x005AFEB0` (ScriptCompiler, 512-byte local text), `0x00653520` (facegen EGM filename, 260-byte local array), and `0x007073D0` (settings-name lookup, 260-byte local array) through the existing `FnvStartup::CopyStringToBuffer` bridge into the existing retained method in unit 0607. The original matching-source calls and manifest remain unchanged. Native emitter review confirms exactly a global forward declaration and a qualified call change per selected scope; 18 malformed-anchor controls fail closed. The source body, argument expressions, exact sizes, existing bridge and CRT provider remain unchanged.

| Target | Units compiled/retained | Distinct unresolved before → after | Duplicate definitions |
|---|---|---:|---:|
| x86 | 2,989 / 2,979 | 122,959 → 122,956 | 613, exact set unchanged |
| x64 | 2,989 / 2,979 | 123,043 → 123,040 | 613, exact set unchanged |

The only removed names on each target are `?CopyStringToBuffer@TaskQueueInterface@fnv_{005afeb0,00653520,007073d0}@@SAXPADIPBD@Z` (x86) and the same scopes with `@@SAXPEADIPEBD@Z` (x64). Zero other removals, zero additions, and depth-six unresolved frontier sets exactly unchanged (1,463/1,464). Both strict links still report LNK1120; no game executable. For each architecture exact native COFF verification found three REL32 retargets, one per selected scope, with identical containing machine code bytes, relocations of unchanged types/offsets, and unchanged bridge/provider bytes and bindings. Audit outputs are under `provider-family-integration/builds/` (exact deltas, edge verification, logs); 20 read-only report/log/response/frontier/build hash controls across both accepted baselines were unchanged.

`tools/test_copy_string_to_buffer.py` extracts the actual staged body, compiles it for both Windows machine targets, and checks ordinary, empty, exact-fit, and too-small buffers with bounded comparisons, invalid-parameter handling and surrounding canaries. Both passed. This does not exercise the live game or held receivers. No wrapper, pathing owner, or Win32 API production changes were integrated. Native GPU/engine runtime not tested, no pushes, installed game and saves unchanged. All work requests used existing GPT-6.2 Astra / ultra worker sessions with separate evidence/author/review context; effective backend settings were not echoed.

## Autonomous cycle 001 (verified)

Baseline was the accepted `provider-family-integration/builds` pair. Serial fresh artifacts: `autonomous-cycle-001/builds`. Both compile reports contain all 2,989 recipes and both strict links retained the same 2,979 manifest inputs and equivalent-repeat policy; root compared exact names, report provenance, and depth-six frontiers. No image produced (LNK1120). Prior baseline artifacts were unchanged.

- `92bc4ee4`: four copy aliases, eight call relocations per target. The original direct copy targets are all `0x00406D30` and were corroborated in both native COFFs. Units 1083 and 1118: `0x005636E0` two 260-byte literal writes, `0x005B6B50` two 512-byte literal writes, `0x005B72F0` three 260-byte local writes, `0x005BA7C0` one 260-byte local write. Native stage only, via existing typed bridge. Source snapshots independently unchanged outside scoped calls/declarations; actual section bytes, relocation offsets and kinds, canonical provider and bridge were preserved except the intended eight targets. Remaining getter/helper edges and unsafe held copy sites unchanged. Win32/Win64 copy fixtures passed. Evidence: `cross-arch-evidence/copy-local-arrays-abi-evidence.json` and per-target COFF proofs.
- `39069971`: x64-only removal of `__imp_InterlockedExchangeAdd` in unit 2856 by using the existing compiler intrinsic for the two real ordinary `LONG` increment sites. Both actual x64 bodies contain a guarded locked 32-bit operation before the unchanged semaphore call; x86 emitted unit and bodies unchanged. Separate negative fixture rejected old x64 import, x64 and x86 native execution passed null branches, observed increment-before-release, old-value and concurrent increment checks. No global Interlocked change, pointer CAS, other imported APIs or profile/archive edits.
- Exact missing-set deltas: x86 four removals, x64 the same four architecture-decorated copy aliases plus `__imp_InterlockedExchangeAdd`; no additions. Copy names are `?CopyStringToBuffer@TaskQueueInterface@fnv_{005636e0,005b6b50,005b72f0,005ba7c0}@@SAXPADIPBD@Z` x86 and `@@SAXPEADIPEBD@Z` x64. Totals: x86 **122,952**, x64 **123,035** unresolved. Exact duplicate sets unchanged at **613** each. Exact depth-six unresolved frontiers unchanged **1,463/1,464**. Compare per-name `*-exact-delta.json` and COFF verification in the build folder, not just counts.

Additional investigations: actual HUD region identity `0x00705420` is a PC region pointer stored as the do-not-repeat key, not a numeric ID; x64 upstream/private receiver and cache remain wrong-width. No safe new copy bindings from the remaining group. Full monitor-stream cohort actually has 54 duplicates per target (including one among variants only), of which 35 match direct code/relocation/associated-section evidence; transitive ownership unresolved. Pathing default ctor is a native-only candidate: exact 30 typed relocations in 13 importing objects plus owner, 14 caller/owner TU packing checks pending, wrong `LoadGame` virtual overload and currently unwired x64 truncated allocation route remain separate. Do not bind or activate those legacy paths. Next independent narrow group: `BGSEncounterZone` tag through the existing retained cell provider and two PersonalPath scopes through retained read-only getter/borrowed static buffer, with separate fixture and COFF gates.

## Autonomous cycle 002 (verified)

Primary controls: `autonomous-cycle-001/builds` (new outputs `autonomous-cycle-002/builds`). The guarded runner recorded the same full compile roster (2,989 each), 2,979 retained manifest inputs and identical omission policy, same strict root, no override reports, and 40 protected files unchanged across previous strict baselines. Both links remain LNK1120 (no game executable).

- `78120d21`: native unit 2652 uses the existing canonical EncounterZone declaration. Actual holder slot offset remains x86 `+0x40` / x64 `+0x60`, with normal full-width returns. The original `0x00567DA8` called the existing cell provider `0x00546C20`. Actual COFF shows one changed REL32 target to the retained `1060` struct-tag provider, identical holder and provider instructions/unwind dependencies and identical exterior/reference fallback relocations. Any holder spelling retag is private to the actual retained owner; held `ActorSelect` and `MoveActor` aliases were not bound. Isolated exact-body fixtures passed interior/exterior, typed extra and null/reference fallback on x86 and x64.
- `109a311e`: route only four path-getter call relocations (three at `0x005B72F0`, one at `0x005BA7C0`) to the existing no-arg borrowed static buffer getter. Original bound calls target `0x004DC110`; current getter in 2640 returns the exact address of the retained 260-byte buffer from `fnv_profile_paths.obj`, full width on both architectures. Actual caller instructions, other external relocations, getter body and storage unchanged. MSVC renamed internal `$SG` labels; the precise verifier required same offsets and full referenced data and relocation values. Tests used only synthetic in-process static storage; both ran successfully. No profile initialization, file write, new shell behavior or save access.

Exact deltas: x86 **122,949** unresolved, x64 **123,032**; exactly three removals each, no additions. Removed `?FindEncounterZone@TESObjectCELL@@QBEPAVBGSEncounterZone@@XZ` (x86) or `?FindEncounterZone@TESObjectCELL@@QEBAPEAVBGSEncounterZone@@XZ` (x64), plus `?BSUtilities_GetPersonalPath@fnv_005b72f0@@YAPADXZ` and `?BSUtilities_GetPersonalPath@fnv_005ba7c0@@YAPADXZ` (x64 spellings end `@@YAPEADXZ`). Duplicate sets unchanged at 613 each; exact startup frontier unchanged at 1,463/1,464. See `*-exact-delta.json`, `encounter-edge-verification.json`, and `autonomous-cycle-002/personal-edge-verification.json` and the fixture logs. `run_strict_native_cycle.py` now also accepts explicit per-target duplicate-set expectations for later reviewed batches.

Autonomous cadence is one roughly 30-minute continuation and roughly two-hour consolidated reports. Its first scheduled wake was observed while Cycle 002 held the live Windows lock and did not start a competing build. Updated next work is in `../AUTONOMOUS_NEXT_QUEUE.md`. No game launch, install/save changes or push.

## Autonomous cycle 003 (verified)

Accepted pair: autonomous-cycle-003/builds. Both targets compiled 2,989 recipes, retained the same 2,979 manifest inputs, preserved protected hashes and ended at strict LNK1120 without an image. Current unresolved: **122,948 x86 / 123,032 x64**; duplicate definitions **610 each**. No added names, no surviving diagnostic count changes and exact classified depth-six frontier unchanged. See builds/*-exact-delta.json and central-diagnostic-details.json.

- Local commit 8ec39c8f: native variants 1797 and 1798 now declare (not redefine) only three exact scalar leaves at original PC 0x00E0C260, 0x00E0C290, 0x00E0C2E0. Existing 1796 remains sole provider. Removed duplicate names ?NiMin_00e0c260@@YAMMM@Z and ?MaxFloat@@YAMMM@Z on both, ?RoundUpToNextPowerOfTwo@@YIII@Z on x86 and ?RoundUpToNextPowerOfTwo@@YAII@Z on x64 (six LNK2005 lines per target). No unresolved delta from this lane. Independent 3,020-input COFF scan, exact surviving section bytes and relocations, x64 unwind and variant-specific closures passed. Initial comparator incorrectly read the COFF header timestamp as .bss data. The repaired verifier retains exact flags and declared length and compares actual file bytes/relocations. Receipt: monitor-review-proof/cycle003-post-bss-fixed.json. Native fixtures passed nine comparator bit patterns and thirteen round-up boundaries per target; eight malformed emitter inputs rejected.
- Local commit 6b8ec90e: match PC Archive 0x00B01510 pathname slot-six call to existing 0x00B01AF0 existence-only provider, now solely in 0236 (Archive remains 2745). Exact x86 unresolved removal __imp__FindFirstFileA@4; no x64 unresolved change. SDK receives the native pathname and find-data buffer, compares native INVALID_HANDLE_VALUE and closes only a valid full-width HANDLE; no timestamp/result write. Real synthetic-file and SDK-recorder fixtures passed each target. Actual COFF preserved five neighboring bodies and real targets (two compiler local literal labels renumbered at unchanged same section offsets/content); older malformed neighboring imports remain distinct. Proof central-find-file-post.json. No user file, game installation or save access.

Next: isolated PathingLocation constructor candidate. Keep held wrappers, LoadGame and allocator paths unbound. Other reviewed FrameUpdate and SPECIAL Book candidates and proposed solver duplicate leaves remain queued. No pushes.

## Autonomous cycle 004 (verified)

Local commit f99e3b69. Existing PC default constructor 0x006DCBB0 had a raw vtable write, named initial values, and no trailing-union/padding writes. Retained native source now binds the same reviewed defaults at its existing typed constructor, regenerated in 1083 instead of the empty 2671 native body. Old legacy matching inputs untouched. The compiler sets the typed vptr and calls the verified no-op NiPoint3 constructor before the preserved finite max XYZ, four full-width null pointers, 0xDEADDEAD, 0xFFFF and zero flags stores. COFF: exactly one typed owner and 30 unchanged caller relocations per target; 11 writes including vptr, all named and width-correct. Reconfirmed actual 30 TU layout probes and scoped dirty-storage/copy/assignment regression (248 x86 / 344 x64 assertions); test fixtures use isolated virtual observers only. Production vtable remains compiler-owned. LoadGame still unresolved with the same total references, moved vtable referrer only; wrappers and allocator routes held.

Accepted pair autonomous-cycle-004/builds, 2,989 compiled and 2,979 retained per target. Strict LINK remains LNK1120 without image. x86 122,946 / x64 123,030 unresolved; exactly two removed each: ?DAT_0102583c@fnv_006dcbb0@@3HA and ?_ref_006815c0@fnv_006dcbb0@@YIXPAX@Z (x86) / ?_ref_006815c0@fnv_006dcbb0@@YAXPEAX@Z (x64). Exact duplicate maps unchanged at 610 per target; no added unresolved names, surviving diagnostic counts or classified depth-six frontier changes. Protected hashes unchanged. Proof autonomous-cycle-004/pathing-post-coff.json plus actual per-target strict and fixture outputs. No game runtime, push, installation or save changes.


## Autonomous cycle 005 (verified; accepted after resumption, December 22)

Local source commit: `729eff16`. In the native emission for four solver variants (2237–2240), declare rather than redefine the two C-linkage leaves below. Keep unit 2236, `hkpsolver.cpp`, as the sole native provider. Both original signatures are `extern "C" void __cdecl(LocalM128* out, const LocalM128* left, const LocalM128* right)`; argument names vary. AddScalarFloat at PC 0x00C6CCE0 and SubtractScalarFloat at PC 0x00C6CCC0 retain their original scalar SSE arithmetic and destination write. No inbound production relocations to these leaf symbols were found in the retained input scan. No wide alias, changes to matching source, omission of variant objects, linker option changes, or new engine implementation.

Accepted strict outputs: `../autonomous-cycle-005/builds`, compared directly to cycle 004. x86 and x64 each compiled 2,989 manifest recipes; 2,979 retained manifest objects. Both strict links still end in LNK1120; no game image. Exact unresolved maps (including occurrence counts) unchanged: 122,946 x86 and 123,030 x64. Duplicate names fell 610 to 608 on each. Only names removed: x86 `_AddScalarFloat`, `_SubtractScalarFloat`; x64 `AddScalarFloat`, `SubtractScalarFloat`. No additions or surviving multiplicity changes. LNK2005 records 1,123 to 1,115 x86 and 1,124 to 1,116 x64; other diagnostic counts and each entire parsed startup frontier identical. All 70 protected inputs rehashed successfully upon resumption.

Evidence: `../solver-review-proof/cycle005-independent-targeted-checksums.json`, `../autonomous-cycle-005/solver-post-coff.json`, both `solver-final-fixture/<arch>/run.log` files, and the per-target strict `report.json`, `link.rsp`, and startup frontier. The independently reviewed corrected verifier (Git blob `cd98ec164898875367425833416729dc56cd893d`) was rerun on the actual cycle 004/005 COFF and strict response files before promotion: PASS on both architectures, 3,020 inputs each, nine distinct variant bodies preserved. It separately validates linker-removed checksum metadata, not relaxed runtime bytes/relocations. Both native numerical fixtures passed low-lane arithmetic, upper-lane bit identity, aliasing and canaries; fixture passes are not game-runtime verification.

Next: the three bounded Cycle 006 binding lanes per their own RESUME. Do not treat their isolated fixtures as integrated. No pushes or install/save changes.


## Autonomous cycle 006 (accepted December 22; fresh strict pair and index)

Control `../autonomous-cycle-005/builds`; accepted `../autonomous-cycle-006/builds`; index `../autonomous-cycle-006/index`. All 2,989 recipes compiled on each target, same 2,979 retained manifest inputs, serial MSVC strict link returned LNK1120 with no game image. Exactly five unresolved names removed on each; **122,941 x86 / 123,025 x64** remain. Both complete duplicate maps unchanged at **608**; no new symbols or changes to diagnostic counts of surviving symbols. LNK2019 down five each; all other LNK diagnostic counts unchanged.

1. Local `628c55f2` (`tools/x64_startup.py`): in 0577-main, original Main::OnIdle call PC 0x0086E83B targets 0x0086EF30 (`void __cdecl bhkWorld_ResetBatchProcessed()`, one zero byte written); PC 0x0086E89C targets 0x0086EFA0 (`bool __cdecl StartMenu_CreditsMenuIsActive()`, AL tested). Both existing global providers in 0577. Actual E8 REL32s +0x1EA/+0x247 x86 and +0x252/+0x2C4 x64, no changed caller body, neighboring relocations, associated unwind or provider closure. Existing 2333 physics slot, 0498 StartMenu pointer, true flag mask 0x10000 and pointer-width/field offset verified. 256 reset/canary and six credits states each arch, eleven guard mutations rejected, seven controls plus actual compiled stage matched. Only two named uses routed.
2. Local `1acd3f24` (`tools/x64_startup_calls.py`): 0497 SPECIALBookMenu_Close at 0x007C6120, PC 0x007C6126 -> existing 0x007C6110, no-argument int getter in 2682. Remove only incorrect C linkage on the consumer declaration; existing C++ provider `?SPECIALBookMenu_GetClassStatic@@YAHXZ` returns signed int 1060 in EAX. Actual REL32 offsets +7/+5 x86/x64; getter and caller bytes unchanged. Native exact-body getter fixture returned 1060 on both targets. No new menu lookup, lifetime management or replacement.
3. Local `0f2dd4a0` (`tools/x64_fixes.py`): existing 2905 SDK forwarders 0x00EE6D8C `int WSAAPI gethostname(char*, int)` and 0x00EE6DAA `unsigned short WSAAPI ntohs(unsigned short)`: fix import language linkage only. Exact target SDK imports `__imp__gethostname@8` / `__imp__ntohs@4` x86, `__imp_gethostname` / `__imp_ntohs` x64. Caller ABI, return widths, neighboring bodies and link directives preserved; four sister TUs unchanged. Injected hostname buffer/length/result, SDK ntohs and ten malformed guards tested on both target builds, no network or hostname query. Leave unrelated unit1824 and wrong-width socket wrappers unchanged.

Exact unresolved removals:
- x86: `?StartMenu_CreditsMenuIsActive@FrameUpdate@@YA_NXZ`, `?bhkWorld_ResetBatchProcessed@FrameUpdate@@YAXXZ`, `_SPECIALBookMenu_GetClassStatic`, `__imp_?gethostname@@YGHPADH@Z`, `__imp_?ntohs@@YGGG@Z`.
- x64: `?StartMenu_CreditsMenuIsActive@FrameUpdate@@YA_NXZ`, `?bhkWorld_ResetBatchProcessed@FrameUpdate@@YAXXZ`, `SPECIALBookMenu_GetClassStatic`, `__imp_?gethostname@@YAHPEADH@Z`, `__imp_?ntohs@@YAGG@Z`.

Depth-six startup frontier: 1,463 -> 1,460 unresolved by LINK x86 and 1,464 -> 1,461 x64. Exactly the two FrameUpdate and SPECIAL aliases disappeared; six/ten additional sections visited. No new frontier stop or differences to surviving stop records, and the Winsock imports were not frontier members. Historical protected files: 80/80 unchanged. Fresh provider index recovered all unresolved/duplicate raw names (zero diagnostic count mismatches); 25,331 candidate review packets, not proof of binding.

Evidence: `autonomous-cycle-006/verification-20261222-0415/` contains fixture logs, stage/COFF gates, both actual frontier comparisons, and the initial failed long-path builds. That first attempt had 19 C1083 errors per arch, all referencing present, byte-identical files with raw paths at least 260 characters; no linker baseline from it. Only the fresh, shorter canonical output path was used for the successful strict comparison; no code or compiler workaround. Do not overwrite either attempt. The project still has no natural game image. No push or install/save changes.

Queue: independently gated loading visibility, then MSAA, then menu duplicate getters, as distinct reviewed batches with fresh control pairs. See parent AUTONOMOUS_NEXT_QUEUE.md. Do not bind held pathfinding wrappers: original 0x0106C6E0 has four slots, native ctor vtables in 0863/2672 have only one; x64 heap-field offset +0x18 vs +0x20 and 4-byte allocation/copy stride remain unresolved. Candidate bodies in 2674/0028/2923 reflect different specializations, not missing original code.


Cycle 007 loading-menu visibility (held, not integrated), December 22: restored only the exact two reviewed emitter postimages to clean 5742c6d0 after archiving them and the patch in m7d/loading-recovery. The existing 0433 static no-arg bool provider (PC 0x00705E80, menu ID 0x3EF) has original ABI support, but changing its emitted name also moves x64 associated unwind metadata in this compiler. Seven actual target objects per arm; byte-identical same-path A/A' and include-only A/H comparisons pass all seven on both targets. Candidate H/B and A/B pass x86; x64 0433 alone fails strict section #282 .xdata (794 records on each side); do not normalize this away. Both architectures' same-bytes/different-staging-path control A/P reproduced exactly the separate 0577, 0951, 1060 refusals. All 70 diagnostic compiles succeeded, 6840 staged file hashes verified per arm; targeted evidence in a7diag/summary.json, *-exact.json. No Cycle007 whole-game link or new accepted result. Retain Cycle006 as sole current strict reference. Next: separate MSAA pilot from 5742c6d0; do not compose with the held two-file change.


## Cycle 007: accepted MSAA threshold provider / seven caller edges (2026-12-22)

Local source-only commit `256b69d6e5b00d1be60ee043cf682107f6e6c226` after independent source, raw-object and linked-fixture review. The native emitter now directs seven existing calls in 0577 (main.cpp) and 0911 (renderer.cpp) to the already retained 0577 `?TESRenderer_GetMultiSampleEnabled@@YA_NXZ` (global `bool __cdecl(void)`). Original PC leaf at 0x004DC310, verified in the identified archive, compares signed 32-bit [0x011C70CC] against 2 and returns SETGE in AL. Only 2640 defines the corresponding native `?DAT_011c70cc@@3HA`, section 3 offset 0x114 on both targets. No original/provider body, data storage, renderer branch, forced alias, or other variant changed.

**Verified call sites** (original PC call instruction / caller), five AL consumers in 0577: 0x008703D3 Main_Swap, 0x008707D9 TESMain_DrawWorldRenderedMenu, 0x00870A37 Main_DrawWorldWireframe (old IsFlag870), 0x00870C0B TESMain_DrawWorldStandard, 0x00872959 Main_DrawWorldMenu3D. In 0911, 0x004DB4D1 and 0x004DB4D8 both remain calls in Renderer_Init; both results are discarded. Original archive identity, PC/reloc mapping and source evidence: `../cycle007-msaa-candidate/MSAA_GATE_PLAN.md`. Patch SHA-256 `870002a40dc8fcd735539ae0f70b4d1a67e9da83c28472c5668bf121eb3fd505`, Git emitter blob `abeb8a67961eaa6b0d4452972dde671c897cbc7d`.

**Accepted strict B:** `../m8b`, against same literal staged source paths as `../m8a`. Actual x86 122,941 -> **122,935** unresolved; x64 123,025 -> **123,019** unresolved. Six exact removals on each target:

- `?IsFlag870@@YA_NXZ`
- `?TESRenderer_GetMultiSampleEnabled@fnv_004da670@@YA_NXZ`
- `?TESRenderer_GetMultiSampleEnabled@fnv_0086ff70@@YA_NXZ`
- `?TESRenderer_GetMultiSampleEnabled@fnv_008707c0@@YA_NXZ`
- `?TESRenderer_GetMultiSampleEnabled@fnv_00870bd0@@YA_NXZ`
- `?TESRenderer_GetMultiSampleEnabled@fnv_00872940@@YA_NXZ`

No added name, no surviving count changes, all duplicate names, occurrence multiplicities and LINK defining-object rows unchanged (608 per target). Six fewer LNK2019 per target; no other diagnostic count changed. Serial strict x86/x64 each compiled all 2,989 recipes; each response selected 2,979 distinct manifest objects and 41 support objects, no force/stub/override. No game executable: strict LINK still returns 1120. Real full startup frontier projected exactly; the sole removed stop is the fnv_004da670 Renderer_Init query at depth 4 (two sites); no added or changed stop. Depth-six unresolved-by-LINK 1,460 -> 1,459 / 1,461 -> 1,460; all-kind stops 2,099 -> 2,098 / 2,096 -> 2,095; visited sections 7,144 -> 7,145 / 13,524 -> 13,527 (x86 / x64). Per-arch complete raw diffs: `m8b/{x86,x64}-exact-delta.json`.

**Path-conditioned proof, not universal slot normalization.** Historical accepted Cycle006 and its logs remain unchanged. Genuine A matched all historical raw linker inventories and duplicates; separately verified frontier correspondences covered 11 x86 / 13 x64 sites (seven affected stop records on each target). Runtime private RTTI spelling in 0020 changed between paths; historical off-path x86 pilot also differed in 0911 BSS placement and private discriminators. A is a separate differential control, NOT globally equivalent to either old object set. A x86 historical ambient flags were sampled rather than proven for every process. The prospective non-accepting diagnostic correctly kept HOLD receipts; two separate, independently reviewed actual m8a->m8b raw reconstructions close the bounded 0577/0911 check without modifying those receipts. All 2,977 other selected manifest inputs and 41 actual support inputs per arch passed their separate checks; real process, source and RSP receipts are retained. Per architecture seven allowed call targets; all remaining physical edges, data bytes and unwind/handler identities verified, with concrete tool-generated output path/index/checksum changes. Comparison of selected affected objects (SHA-256 A -> B):

- x86 0577-main.obj: `88b0649e6ca36ebb997505c7bf30ce03debacbe58ac42d0b5249e8f1ac260ba1` -> `a7d2294ed9ff50dfc3ad430512411a58636492d8dc5387458147e9090f1f15c0`
- x86 0911-renderer.obj: `46cf19dcbf033de92def104cc0b1db0126d50a17533945860a6e334fa9a27701` -> `7f99f2ef56ea839b3c976e29023c4364685dd29f0ad9167dc0a8368c468b67fc`
- x64 0577-main.obj: `b0b659f3a0e4c9bfbda96bcc0ccbe7da0e3a07af6868c3a6318252576fa11e49` -> `54b89f1d5efd87fde6ef81f3d1ec8fe762a9f739a8ae189c49f16e8f1e1d6638`
- x64 0911-renderer.obj: `a2d0fa5016681e6d1ae96aab704083c43d046491d77ae385e0f1245ca2e8c9b7` -> `83a83c451ff370cc268f4deb559eeebcb8315138674ecf5f9d5f69be8debb19b`

Bound raw proof: x86 both objects together 2,318 sections / 8,765 relocs, 34 mutation rejects; x64 4,967 sections / 12,281 relocs, 40 rejects + four independent negatives. For each object all B bytes predicted except the explicit four-byte timestamp. x86 SAFESEH retained logical handler identities even when physical indices moved; no generic reindex or path masking. The native final linked threshold fixture matched the real selected getter leaf, global relocation, final PE/map caller E8 and backing address. 11/11 signed threshold and flip cases per target, including INT_MIN/-1/0/1/2/4/8/INT_MAX and repeat flips, adjacent canaries unchanged. Evidence: `m8b/*-hold-comparator-output.log`, `m8b/full-fixture-provenance.json`, `m8b/full-fixture.log`, `m8fx/{x86,x64}`, `cycle007-msaa-candidate/review-evidence/s7-actual-target-*-result.json` plus pinned scripts/profiles. This is link and fixture verification, not gameplay.

B artifacts sealed outside B: `autonomous-cycle-007/accepted-msaa-seal/seal.json`, SHA-256 `97d5fedc82eb9a56f325f034a23179ac939226b3ff628d9b8cbf1d48696fdf47`; x86 `fe419744611a998856038e9568275412a8c4b92bdc6102d578c6627796b78235`, x64 `a62ff8ceaeb9fc90067212bccb75203e48741488b023cb60b553ed044b9fd041`. Per architecture 3,020 ordered response-selected separate files (hash/size/path), 6,840 archive file hashes cross-checked with staged pre/post manifests and live canonical source, 49/50 actual evidence files including earlier A seal, target proof and fixture. All 90 older protected files remained unchanged. The original A seal is independently anchored at 59297190ea7ad3314505ba8b9ce63f372c0ca306b10413de235f44a40e99da69. Do not rewrite a receipt to say a previously gated run had passed.

Provider index `autonomous-cycle-007/index-msaa`: 25,330 review packets (leads, not aliases); per-name roundtrip confirmed both raw maps and every occurrence against actual B reports/logs (x86 159,185 unresolved sites + 1,115 duplicate rows; x64 159,402 + 1,116), no unassigned diagnostics or count mismatches. Index artifact pins: `autonomous-cycle-007/index-msaa-roundtrip.json` SHA-256 `710c841ef17f92745c915f63de780d052a38d8c6b013587271a7980284656d50`. No push, installation, or save changes.

## Cycle 007: loading-menu visibility accepted (2026-12-22)

**Local source commit:** `09325730cb8d94a9df90b3f984b72a3f17b10930`. Compared sealed, path-conditioned MSAA `../m8b` to `../m8c`, same literal `../s7/x86` and `../s7/x64` manifest source roots. Canonical ABI is `bool __cdecl Interface::IsGamePaused(void)` (static, no receiver); original PC 0x00705E80 calls 0x007027B0 with menu ID 0x3EF, returns Boolean in AL. Archived PC identity authenticated with 16/16 probes; objective is **loading-menu visibility**, not screen pause state generally. Bound five existing consumer spellings to the existing interface implementation; TESWater 1139 used the canonical spelling already. Retagged the existing provider in 0433 (from `InterfaceInterfaceView` to `Interface`); body, enum and visibility-table storage preserved. No replacement, duplicate-body omission, force, stub or matching-source edit. Source emitter postimages `d1db344778c8f7f3a327cb704338dc258f99db3b` / `a9bb913861970b34df4b772e0c60f07935214726`; earlier MSAA emitter `abeb8a67961eaa6b0d4452972dde671c897cbc7d` unchanged.

**Original call instructions and exact unresolved removals** (both targets unless noted; actual post-retarget list):
- `0x00832b11` in `0413-falloutradio.obj`: `?IsGamePaused@FalloutradioInterfaceView@@SA_NXZ`
- `0x0087603e` in `0577-main.obj`: `?FUN_00705e80@fnv_00875fd0@@YA_NXZ`
- `0x00457d85` in `0951-tes.obj`: `?FUN_00705e80@@YA_NXZ`
- `0x00549492` in `1060-tesobjectcell.obj`: `_FUN_00705e80` (x64: `FUN_00705e80`)
- `0x00861ebd` in `1110-tessaveloadgame.obj`: `?IsGamePaused@TessaveloadgameInterfaceView@@SA_NXZ`
- `0x00452972` in `1139-teswater.obj`: `?IsGamePaused@Interface@@SA_NXZ`

**Strict results.** All 2,989 recipes compiled on each architecture. LINK selected 2,979 manifest and 41 support objects; 10 duplicate-recipe outputs were compiled and audited but not linked. x86 122,935 -> **122,929 unresolved**, x64 123,019 -> **123,013**; 608 duplicate names per arch, exact existing definitions/occurrences preserved. No new name or surviving occurrence change. LINK exited 1120, no game image. Exact projected depth-six frontier: only FalloutRadio's depth-3 unresolved stop was removed (one site); visited 7,145 -> 7,148 and 13,527 -> 13,536; all stops 2,098 -> 2,097 and 2,095 -> 2,094; unresolved-by-LINK 1,459 -> 1,458 and 1,460 -> 1,459. No other changed frontier row/site/order. Startup unresolved subset stayed empty, 126 adapter entries unchanged per target.

**Do not infer caller identity from these three changed printed diagnostic labels.** Kept the original refused literal row check, genuine LINK logs, original x86 summary and separate x64 continuation receipt unchanged. Accepted by independent byte-for-byte log/COFF supplements specific to this actual pair, not a rule equating LNK2001 and LNK2019:

- x86 1110 `?Interface_GetTopMenuID@@YAHXZ`, 2001 -> 2019. LINK printed a NiTPointerMap ctor (section 133) with no such relocation. Actual sole 1110 E8 in section 173, `TESSaveLoadGame_GetSavingAllowed@FUN_008616f0_shell`, offset +83 (relocation +84). All eight physical calls across five objects remain. Six intended rows plus this pair and terminal total explain the entire log, 180,016 other rows identical in order. LNK2019 116,233 -> 116,228, LNK2001 42,952 -> 42,951; LNK2005 1,115 unchanged.
- x64 0951 `?DAT_011e0e80@@3HA`, 2001 -> 2019. Printed `BSTempNodeManager::UpdateDownwardPass` section 216 has no such reference. Actual six 0951 RIP-relative LEAs occur in sections 116/190/212 (`MoveToCell`, `TES_ReloadGridCells`, `UpdateCellAnimations`); 31 identical data LEAs across six selected TUs. x64 1110 `?TESObjectREFR_GetWorldSpace@TESObjectREFR@@QEAAPEAVTESWorldSpace@@XZ`, 2019 -> 2001. Previously printed `FUN_00857320` ctor section 28 has no such call. Actual three 1110 calls are in sections 167/206 (`TESSaveLoadGame_CheckFlags`, `TESSaveLoadGame_SaveInitialData`); all 30 method calls across six TUs unchanged. 180,233 other raw rows identical in order; LNK2019 116,265 -> 116,259, LNK2001 43,137 unchanged net, LNK2005 1,116 unchanged. The cause of LINK's presentation choices is unknown; global counts alone concealed these changes.

**Physical/provenance evidence.** Both full real LNK inputs audited immediately at invocation/return; confirmed all 3,020 ordered files, exact RSP bytes, 2,989 individual compiler output observations plus 41 support processes. Matched all 2,982 non-scope recipe objects (2,972 selected + ten omitted) and 41 support objects per target; covered seven scoped objects including already-canonical 1139. Direct actual scoped proof: x86 4,177 sections/21,788 slots/23,606 relocs, 262 SAFESEH, 46 negatives; x64 9,363 sections/38,692 slots/30,298 relocs, 32 negatives. Original positional checker passes 13/14; known x64 0433 section #282 unwinding metadata refusal deliberately preserved. Only the independently fixed 794-section, 3,407-slot, 2,689-relocation mapping under 17 negatives is accepted for that actual pair. No broad semantic normalization. Anchored evidence in `../l8p/{x86,x64}-actual-row-hold-7tu-strict-raw.json`, `x64-actual-row-hold-0433-fixed.json`, `x64-held-components.json`, `x86-row-specialization-all-gates.log`, and `../cycle007-loading-query-candidate/review-evidence/actual-m8b-m8c-*.json`. The actual dual-strict archived original-PC/ABI proof is `../l8p/x64-held-actual-abi-strict.json`.

**Native regression, not gameplay.** Both fresh x86/x64 extracted-body PEs under `../l8g` passed the five 0x3EF/0x3F5 visibility transitions. Original regression script hash d3e234c4...; `../l8p/full-native-loading-fixture-final.json` and machine/table observations trace the actual linked query and first two bridges to the writable visibility table. Query+two bridges match actual strict 0433 machine bytes and all typed relocations. The separate unchanged header helper `FnvMenu::IsVisible` is **not** byte-identical fixture to production: the fixture uses extra stack temporaries. Its actual m8b -> m8c production body/relocations/owner did not change; helper paths verified same signed bounds, byte index id-1001, named Entries() pointer, relaxed atomic load and Boolean result. No game image was produced or run; no installed game/save touched.

**Accepted C seal and provider index.** `../autonomous-cycle-007/accepted-loading-seal/seal.json` SHA-256 `72b9ee9b5d83cf6dcd07d24c3fa36477a1fdaa4bff0108040103d8fb007fdad5`; x86 `fd8fe41abe912b25479ceccc0adca70e350d762ac79b1ff5f0b37bac87459781`; x64 `03a8af4b67407df2a07c2f7da58bb8dc75bf4ba11e1b2106331a902f215a189f`. Each seals all **3,030** separate actual output files: 3,020 explicitly ordered selected inputs, plus 10 separately recorded omissions and the retained twin recipe identities; hashes/size/file ID and the 6,840-file source archive for each arch. Full held tree (19,782 files) SHA manifest `57e29ae2507bac3229ae0064e10291c2c2a8b70a1ee16c26bd3ed09e426775a5`; both original HOLDs, 90 prior protections and earlier MSAA controls retained, not silently upgraded. Live s7 exactly reverified for C before acceptance. Provider index `../autonomous-cycle-007/index-loading`, roundtrip `6993b9cb98094c43ac3d3c3fcab01f3b2abfdd67720610ff4c180471ca8d5f7d`: 25,329 review packets; x86 159,179 unresolved appearances and 1,115 duplicate rows, x64 159,396 and 1,116. Each raw name and per-name occurrence count matched the respective reports and actual log records. Review packets are leads, not merger authority.

## Cycle 007: RepairMenu and StatsMenu ownership accepted (2026-12-22)

**Source-only local commit:** d26322f0045efa4e17afb6b8ac7c408870266954. Source emitter tools/x64_sources.py blob 2f87f3feaad8e560f6ea1e7755752701fe00f85b. Only native-staged 0491 repairmenu_h_unit.cpp and 0502's private statsmenu.h changed: omitted two redundant existing method bodies from the two additional native compilation contexts. Kept primary source implementations in 0490/0501, class declarations, slot layouts, AssignTileByID, BodyPartDisplay and all other distinct helpers. Original matching sources/manifests, game files, saves and published repository were not changed.

| Original PC | Canonical existing provider | Removed duplicate ownership | Raw x86 / x64 (each had one LNK2005) | ABI and evidence |
|---|---|---|---|---|
| 0x007B54B0 | 0490 RepairMenu::GetClass | 0491 repairmenu_h_unit | `?GetClass@RepairMenu@@UAEHXZ` / `?GetClass@RepairMenu@@UEAAHXZ` | Virtual int(void), original x86 thiscall with receiver, native x64 member; 1035 in EAX. 16 exact original bytes; slots in 0474 and 0490. |
| 0x0071F660 | 0501 StatsMenu::GetClass | 0502 statsmenu_h_unit | `?GetClass@StatsMenu@@UAEHXZ` / `?GetClass@StatsMenu@@UEAAHXZ` | Same shape; 1003 in EAX. 16 exact original bytes; slot in 0449. |
| 0x007B5720 | 0490 RepairMenu_GetClassStatic | none | `?RepairMenu_GetClassStatic@@YAHXZ` retained both | Distinct cdecl int(void), returns 1035; separate matching 10-byte original x86 leaf. Not merged with virtual RepairMenu::GetClass. |

Archived original authenticated at 16/16 probe sites. Vtable sections 0449/0474/0490 point to the retained virtual leaves at section-relative 0x38 / 0x70; after +4/+8 address points this is callable slot 13, not slot 14. In x86 0502, .sxdata physical symbol #34 -> #31 resolves to the same __ehhandler$??0BodyPartDisplay@StatsMenu@@QAE@XZ section 4 .text$x +0x1B. .voltbl exact byte 0x24 and existing flags/association retained. The four unchanged scope objects plus both remaining object graphs were independently audited. x86 and x64 each have only these two changed manifest COFF outputs relative to the actual accepted m8c control, with separately validated timestamp/CodeView output-path metadata.

**Strict and runtime regressions.** The guarded, serial m8d pair compared against accepted m8c at the identical s7 source paths. 2,989/2,989 manifest recipes compiled per target; 41 support objects compiled. All 3,020 genuine selected files observed at LINK invocation and return; ten unselected repeat-recipe outputs remained separate and were verified, never linked. Both 6,840-file source inventories (live+archival) and nonselected physical files were also matched at both callbacks. All 3,028 unaffected objects each verified, including all ten omitted. No placeholders, forced symbols, new engine implementation, broad log normalization or prior loading label exceptions. Both strict links exited LNK1120 without a game image.

- x86: 122,929 unresolved names / 159,179 raw occurrences **unchanged**. 608 -> **606** duplicate names; LNK2005 **1,115 -> 1,113**. Only raw pre-link-log rows 75 and 79 (1-based) removed, 180,016 remaining records in original order, SHA256 17bfda94a03ae3cb7b949e953fe7c8b2333c6cf7e1de7a71f4b3a5ea84edb462. Complete depth-six frontier file unchanged, 7,148 visited/2,097 stops/1,458 unresolved.
- x64: 123,013 unresolved names / 159,396 occurrences **unchanged**. 608 -> **606** duplicates, LNK2005 **1,116 -> 1,114**. Same two raw row numbers removed, 180,234 surviving in order, SHA256 52bb389b74a222df8616cdf1ace40f6b82ed83ff3e48868b377683d9b6f791eb. Complete frontier unchanged: 13,536 visited/2,094 stops/1,459 unresolved. All diagnostic owners and occurrence maps outside those rows remained unchanged on both architectures.
- Independently confirmed six targeted object pairs per arch, full genuine C/D object provenance and dispatch fixture PEs. Direct Repair/Stats/static calls plus four calls through slot 13 produced 1035,1003,1035,1035,1003,1035,1003 on both x86 and x64. Both MAPs, actual PE branch targets, retained getter bytes and distinct static getter were checked. This is an extracted native regression; the non-linking game was never launched.

**Accepted evidence.** `../m8d` is the primary accepted strict diagnostic pair. Frozen guarded collector V2 SHA 237081712ccaedcfa958c3c37d9fd0cb78a111e3f61577f5e3a9f4d28a889863, summary 4e9bb8e45ac8d61e1e39005795533788bb8d965c2d7ce95ef04ca65878c53f78. Seals: top 6b71f0d53d43515059097c7714f2f84c25f594ef3d5c807015a111ba0bc72760, x86 00b4e94c7a36258bd930d39d9d3927b4f61a677c9d72c57f9c7393aaecdb8fc4, x64 eaf79a1eafcc9f0f347a777ec143faef24d4733dcefa3442572b147eb6f03d18. All 19789 files in m8d sealed as a complete tree (8d92a31b1b9379a772cd75424889e1148b18b72470b09b6cd38952355f24b0ea); 3,030 physical outputs per architecture, 3,020 ordered selected + 10 explicit omissions and retained recipe identities. Previous 19,782-file m8c and its original HOLDs, earlier A/B artifacts and 90 older protections preserved; archival evidence check 543ef23e643138a2d9c5d3fed89a9b4bef5b00c7cca1933888215e016e26b682. Closure check distinguishes 41 actual support CL commands in production capture order from the 41 actual selected LINK entries in response order; the same files are present in both, but the two orders are not equal. Initial metadata seal writer retained its no-output refusal of that incorrect ordering assumption; genuine build outputs and gates were not rerun or relabeled.
Provider index: `../autonomous-cycle-007/index-menu`; roundtrip e5dade3d818743bea38a1f9d6a78d25fa36ae4384c9a126f577d0e3f0671af0d. Each undecorated/decorated input is retained as originally recorded, with raw per-name maps round-tripped to actual linker outputs, not automatically aliased. 25,329 review packets.

## Upstream main refresh: native archive layout and destructor ownership (2026-12-24)

**Source:** merge `38445297df8b3d2893dffba22b4ee139b5f7653f` (published fork parent `2f6eb87fa50457d53e1fa6c609801a3a643f36d6`, upstream `3cbfabe4a0a56b8ca9ef1bd27999be712988df9a`), corrective source commit `5e8d549b211a9d06aea288843321829ad8f24feb`. Only `tools/x64_startup_files.py` changed in the correction; raw matching source, declarations, distinct wrappers, existing native implementations and manifest are unchanged. The initial merged x86 full build completed 2,988/2,989; recipe 214 (`src/bssystem/archive.cpp`) exposed mismatched native size checks and the obsolete retail-field destructor shell. Its failure evidence remains separate.

**Corrected existing native layout and ownership.** The raw matching size checks stay active at ArchiveFile 0x160/0x188 and CompressedArchiveFile 0x178/0x1A8 (x86/x64). The native emitter now requires the exact matching checks and preserves the active negative-size typedefs while correcting the projected native values to 0x164/0x190 and 0x168/0x198 respectively. NiFile 0x30/0x48 and BSFile 0x158/0x178 are unchanged. This is the existing native storedLength/ArchiveInflater layout, not new fields, padding or weakened assertions. Independently replayed whole source generation produced 6,840 files per target; only native archive.cpp changed.

| Original PC or dependency | Existing provider / owner | Observed evidence and status |
|---|---|---|
| 0x00AFBFE0, compressed destructor | Original retail thiscall destructor; native existing typed CompressedArchiveFile::~CompressedArchiveFile in `tools/x64/fnv_native_archive_payload.inl`, compiled via `tools/x64/fnv_native_archive_io.cpp` | Original live vtable 0x010A464C -> 0x00AFC6F0 calls 0x00AFBFE0, which cleans original stream/buffer then base 0x00AFB520. Do not call it globally dead. Old native shell had no retained inbound native relocation; omit exactly its one incompatible native-only definition, not the raw matching body or declaration. |
| 0x00AFC6C0 / 0x00AFC6F0 | Distinct original base/derived deleting wrappers; separate native namespace references still unresolved | Do not merge them or invent a forwarding owner. Both actual retained wrapper machine bodies, call sites, zero addends and all outgoing symbolic edges match prior objects. |
| Fresh native typed destructor and allocator | Existing fnv_native_archive_io.cpp / archive payload implementation | Actual allocator sizes ArchiveFile 0x164/0x190, CompressedArchiveFile 0x168/0x198. Actual native vtable slot +4/+8 weak deleting fallback -> strong scalar deleting -> typed destructor and BSFile delete, sole inflater at +0x164/+0x190 with real inflateEnd/vector cleanup and base archive reference release. Both native archive-stream fixtures passed. |

**Exact archive diagnostic changes.** Each of the following previously appeared once and is absent in both current fresh strict reports:

| x86 | x64 |
|---|---|
| `?DAT_010a464c@@3HA` | `?DAT_010a464c@@3HA` |
| `?_inflateEnd@@YAHPAUZlibStream@@@Z` | `?_inflateEnd@@YAHPEAUZlibStream@@@Z` |
| `?FUN_00afb520@@YIXPAX@Z` | `?FUN_00afb520@@YAXPEAX@Z` |

The two distinct namespace dependencies `?DestroyCompressedArchiveFile@fnv_00afc6c0@@YIXPAX@Z` and `?DestroyCompressedArchiveFile@fnv_00afc6f0@@YIXPAX@Z` (x64 suffix `@@YAXPEAX@Z`) remain one occurrence each. Other constructor-family dependencies, including x64 `?DAT_010a464c@fnv_00afc430@@3HA` and `?_inflateEnd@fnv_00afc430@@YAHPEAX@Z`, remain separate. No new engine implementation, alias or replacement owner was introduced.

**Actual fresh dual-architecture validation.** Targeted recipe 214 passed both ABIs with the active checks. Fresh stock full builds compiled all 2,989 recipes each (2,979 distinct retained manifest inputs, 10 exact normalized identical-repeat omissions), and fresh strict native support compiled 41 objects per target. Actual stock archive-stream fixtures passed all 11 milestone groups, including compression/embedded names/seek/lifetime/corruption and loose files, with fresh typed provider COFF and synthetic native PE verification, not gameplay. Both strict responses used the exact original 94 typed allocator aliases, selected object order/omissions and SDK/FFmpeg library list; LINK returned 1120, no game image.

| Baseline | x86 unresolved names / occurrences | x86 duplicate names / rows | x64 unresolved names / occurrences | x64 duplicate names / rows |
|---|---:|---:|---:|---:|
| Published parent m8d | 122,929 / 159,179 | 606 / 1,113 | 123,013 / 159,396 | 606 / 1,114 |
| Local accepted Cycle009 d9c (separate branch) | 122,929 / 159,176 | 604 / 1,111 | 123,013 / 159,393 | 604 / 1,112 |
| Current merged candidate | 122,885 / 159,167 | 606 / 1,113 | 122,969 / 159,384 | 606 / 1,114 |

Per architecture, exact unresolved map changes vs published parent: 45 removed, one added, 33 changed surviving counts; -44 unique and -12 occurrences. Vs local d9c: same added/removed names, 36 changed surviving counts; -9 occurrences. Duplicates exactly unchanged vs published parent. The two additional names/rows vs local d9c are its separate protected ownership corrections, not a new duplicate introduced by the archive fix: x86 `?BSFaceGenAnimationData_GetCurrentExpression@FUN_0064bda0_Class@@QAEHXZ`, `?NiPSysGravityFieldModifier_GetRTTI@@YAPBXXZ`; x64 `?BSFaceGenAnimationData_GetCurrentExpression@FUN_0064bda0_Class@@QEAAHXZ`, `?NiPSysGravityFieldModifier_GetRTTI@@YAPEBXXZ`. These local corrections are not silently promoted or mixed into the merged baseline.

**New import and frontier changes are not verified provider resolutions.** The added `__imp__BinkPause@8` / `__imp_BinkPause` is upstream's correction in recipe 2903, Movie::Pause at 0x00EC1FB0 (formerly incorrectly named SetThreadPriorityBoost). Original Pause/Resume calls at 0x00EC1FBF/0x00EC1FDF use the same IAT 0x00FDF3B0 (_BinkPause@8), flags 1/0, return ignored. The separate old resume spelling `__imp___BinkPause_8@8` / `__imp__BinkPause_8` remains unresolved. The native movie player does not establish an equivalent pause owner; x64's raw int handle cast truncates a true pointer. Hold proper native provider/ABI/lifetime reconciliation; no alias to Stop/Interrupt or the old wrong API.

Direct startup lists remain 0 and adapter lists 126 each. Depth-six visited sections remain 7,148/13,536, unresolved stops 1,458/1,459; total stops 2,097->2,098 and 2,094->2,095. Six unresolved frontier spellings are substituted at the same original float addresses (x86 actual consumer bytes and all eight relocation sites unchanged); no frontier provider was resolved:

| Old decorated symbol | New decorated symbol |
|---|---|
| `?DAT_0118945c@@3MA` | `?g_fGRGamma@@3MA` |
| `?DAT_01189500@@3MA` | `?g_fDebrisRangeX@@3MA` |
| `?DAT_01189504@@3MA` | `?g_fDebrisRangeY@@3MA` |
| `?DAT_01189550@@3MA` | `?xScaleX@@3MA` |
| `?DAT_01189554@@3MA` | `?xScaleY@@3MA` |
| `?g_011adbd0@@3MA` | `?shaderToneB@@3MA` |

Full frontier stop-record changes are 17 added/16 removed x86 and 18/17 x64; GetActiveWindow/GetUserNameA weak/external stops added, GetComputerNameA removed and GetForegroundWindow sites changed. Do not equate these upstream API/name corrections with resolved engine behavior.

**Evidence qualification.** Genuine x86 native LINK report1120, decoded durable diagnostic, ordered response, full report maps and actual selected frontier were independently replayed after the original verification wrapper failed on a read-only helper argument TypeError. The original false wrapper and evidence were preserved, no linker rerun or retroactive wrapper-success claim. The distinct x64 stock continuation returned the expected outer diagnostic exit1/native1120 and its verification wrapper completed normally. Both actual current full input sets and same-ABI complete delta maps were independently checked. Exact machine-readable deltas are retained separately; canonical complete delta SHA-256 (published-parent / local-d9c): x86 `b1d7d7ada6d3cb42eb2f1216f57e9b255840b1e241aca2eff813be5da164f96f` / `016e7199a2d498e99923ce685d0b9fc34f3152eff7a57b97db386b1c6528a213`; x64 `11750c686a98257a1e064376abc1a126dc5d667970c7c00a1602975b9fe61d19` / `86b5116d1eba1b7384dbf2b7f049f6ea933250dbef6747ef0265c8234f36ac92`. These hashes describe full decoded line multisets, symbol counts and frontier records, not identical raw logs across the changed source tree. Earlier m8d, d9c, local candidate and failed evidence remain separate. No linked game image, gameplay run, or installed data/save modification is claimed.

## 2026-12-24 — fresh published baseline and native duplicate-variant ownership

**Independent reference and reviewed source commit.** Published main `367e3349669298eb2f47753b8617ca42a7a97268` (tree `01afd032257a86f42495bcaa952944e0c4ff92f8`) was freshly cloned and both architectures built in isolated outputs using the unchanged stock serial strict-cycle runner. That new reference (`b24run`) reproduced the published archive baseline's complete unresolved/duplicate maps, all 6,840 generated source files per ABI, complete startup JSONs and exact selected response order. The seven changed raw diagnostic rows per ABI differed only in compiler-private anonymous-namespace hashes in their referring function names. This is a separate reproducible native baseline, not recovery or retrospective acceptance of any historical coordination failure. Prior surviving artifacts and failed evidence remain separate. Historical coordination-record custody remained incomplete; this fresh baseline does not establish recovery or current custody of those missing records.

Local source-only commit `9abc32b50ea7ae8ac4be7e5ef70a92a42f5d29da` modifies only `tools/x64_sources.py` (Git blob `63617b808157e24bc2dcf2d8bf60b938f7201063`, exact 2,646-byte diff SHA-256 `d9a341d1c48065b293aad51e7dab14845ef37849a5514ebf02b6cf7017ea5f59`). Native source projection removes only two redundant variant getter definitions, preserving original matched sources, declarations, other methods, and newline count. The helper refuses changed source or body hashes/context. No replacement implementation, alias, or production stub is introduced.

| Original PC address | Preserved owning recipe | Redundant variant recipe | x86 duplicate removed | x64 duplicate removed |
|---|---|---|---|---|
| `0x00C2A9B0` | 1613 `nipsysgravityfieldmodifier.cpp` | 1614 `nipsysgravityfieldmodifier_od_variant.cpp` | `?NiPSysGravityFieldModifier_GetRTTI@@YAPBXXZ` | `?NiPSysGravityFieldModifier_GetRTTI@@YAPEBXXZ` |
| `0x0064BDA0` | 2665 `blk_00640000_od.cpp` | 2666 `blk_00640000_od_ctx_variant.cpp` | `?BSFaceGenAnimationData_GetCurrentExpression@FUN_0064bda0_Class@@QAEHXZ` | `?BSFaceGenAnimationData_GetCurrentExpression@FUN_0064bda0_Class@@QEAAHXZ` |

The fresh original-owner and copied getter code/typed relocations matched both ABIs. Native RTTI returns a const pointer through the original global reference (x86 DIR32 / x64 REL32). FaceGen's original expression getter preserves its member ABI, slot-37 dispatch and comparison doubles; removal does not resolve their globals. The copied x64 expression getter's exact associative unwind/runtime-function records disappear with the duplicate code. The distinct `FUN_0064be40_shell` and other variant functions remain unchanged. Actual source tests passed 18 negative context controls; eight fresh donor/synthetic exact COFF controls passed with 62 negative controls. Actual full builds reproduced all eight whole-object models (two owners plus two variants per ABI). The specific obsolete 2666 compiler floating-point use marker disappears after all float instructions in that variant's removed getter are eliminated: x86 exact 20-byte unreferenced `__fltused` symbol record and terminal 10-byte string, x64 exact 20-byte inline `_fltused` symbol record. No relocations, weak fallback, or SafeSEH indices reference the removed or shifted tail slots. No other byte difference beyond modeled COFF timestamps/paths/checksums, removed duplicate sections/symbols and associated fixups was allowed.

**Actual fresh native comparison.** The candidate (`c24run`) used the unmodified ordinary serial strict runner with the accepted fresh published reference and exact expected name map. Each architecture compiled 2,989/2,989 recipes without failures (2,979 retained manifest inputs, 10 normal repeated-unit omissions, 41 native support objects); response order, 94 existing typed aliases and 28 library inputs unchanged. Stock comparison runner exit 0 means exact comparison gates passed, **not** a successful link. Both strict script exits were 1/native LINK 1120 and no game executable was produced.

| Actual strict baseline | x86 unresolved names / occurrences | x86 duplicate names / rows | x64 unresolved names / occurrences | x64 duplicate names / rows |
|---|---:|---:|---:|---:|
| Fresh published reference | 122,885 / 159,167 | 606 / 1,113 | 122,969 / 159,384 | 606 / 1,114 |
| Verified local candidate | **122,885 / 159,164** | **604 / 1,111** | **122,969 / 159,381** | **604 / 1,112** |

Exact unique unresolved name delta: none added or removed on either ABI. The surviving occurrence counts for `_g_01202708` (x86) / `g_01202708` (x64) change 2→1 (recipe 1614 obsolete occurrence), `?DAT_01012060@@3NA` 46→45 and `?DAT_01012070@@3NA` 23→22 (recipe 2666 obsolete occurrences). The two exact listed duplicate names each lose one LNK2005 row; no other duplicate rows or names change. All five intended diagnostic rows per ABI were attributed to actual copied getter definitions and their removed dependencies. Direct startup/adapter lists remain 0/126 per ABI. Depth-six frontier visited sections/stops/unresolved names: x86 7,148/2,098/1,458, x64 13,536/2,095/1,459. All three startup/frontier JSONs are byte-identical, with independent full selected-object graph replay.

**Qualification of exact diagnostic rows.** The first frozen read-only candidate verifier exited 1 at its diagnostic-category forecast; the genuine stock run and original verifier failure are preserved separately. No build rerun or retroactive verifier-success claim. In x86 alone, actual TU 2758 `blk_00b80000_o2.cpp` changes the diagnostic for the same existing `?DAT_01012070@@3NA` occurrence from LNK2001 to LNK2019, with the LINK context `?ImageSpaceShaderWaterDisplacementNormals_ReloadShaders@FUN_00b931f0_cls@@QAEXXZ`. Its actual 529,224-byte object is completely identical after accounting for only the COFF timestamp, same-width S_OBJNAME output path, and corresponding one 8-byte checksum entry. The sole undefined reference is still section 504, offset 67, DIR32, from the existing internal `?FinalClamp@@YAMM@Z`; a context label in a diagnostic is not runtime call-graph evidence. Net categories: x86 LNK2001 −4, LNK2019 +1, LNK2005 −2; x64 LNK2001 −3 and LNK2005 −2, LNK2019 unchanged. No other unpaired raw rows: each ABI has seven proven one-to-one compiler-private caller-hash-only row pairings (two TESObjectCell, four hkpworld, one native Havok boot), in addition to the five intended removals and the single x86 reclassification. A separate versioned pure verification, with only the precise diagnostic reclassification attribution and individually checked hash pairings, exited 0; independent actual review validated all fresh selected objects, complete symbol maps, frontier, and original protected reference hashes. Original frozen failing report remains intact.

**Evidence index (local retained outputs, no machine-specific paths).** Fresh published reference `b24run` and corrected `c24run` contain stock compile reports, strict link logs/reports/response files, startup JSONs, exact delta per ABI and protected-input hashes. Candidate frozen verifier failure SHA-256 `68bf2eecb5387755d43f538c1853d6c866430649aadebb9daf8ee950f7038f41`; exact expected-name map SHA-256 `3a65494639627658f33947d4c94ce4dd86ed70a1a8e50fc4beb5caaf26461d3b`; source and synthetic control report SHA-256 `5be59a0cedaf38017d66e68e9acdf1a01e949047900a48b531adf69e231495c9`; independently replayed versioned complete proof SHA-256 `237eade7bc6fb9166e2135a4074c35a0ce140d65804b4dc8722eacdfaa6ac4a8`. These are strict diagnostic comparisons, not gameplay tests. No matched-source replacement, installed-game or save changes, or remote publication were performed.

**Next bounded lanes.** VATS ActionPoints_IsAttackAction (recipe 0608 / original `0x0066DDE0`, four callers) and ImpactSound FloatEQ (recipe 0705 / original `0x0040EB10`, one stale call) remain prospective and must first pass actual genuine whole-object typed fixtures and architecture-specific ABI/source verification against the new reference. Do not bind uncertain wrappers or invent missing providers; update exact sets only after actual fresh reviewed builds.

## 2026-12-24 — genuine donor fixture hold and canonical hkaBoneClass address-getter ownership

**VATS / FloatEQ whole-object fixture hold (prior accepted c24 reference).** One independently reviewed ordinary direct genuine whole-object fixture sequence ran; x86 VATS was the first and only attempted role. Actual CL exit 2 and LINK1120 (four unresolved): SettingT_GameSettingCollection_::Float(), StartMenu::GetMenuTitle(), fActionPointsRestoreRate, DAT_0119bb50. The failure is from two other functions in genuine 0608, not a demonstrated behavior defect in the action predicate. No fixture PE/test execution occurred, x64 VATS and either FloatEQ fixture did not start, the fixture sequence itself returned 1 and the exact donor and baseline remained unchanged. Whole-object LINK did not discard these unrelated external references despite the ordinary /OPT:REF setting. A reachable-function closure alone did not establish natural whole-object feasibility. Actual whole donor 0705 also has ten distinct outside-leaf external engine symbol targets on each ABI; AppendChunk, ContainerItemExtraFileData::Endian and TESForm_QEndianSwapOnSave remain genuinely unresolved in the full strict inventories (3/7/49 occurrences). FloatEQ is therefore held by a source/COFF screen, not an observed FloatEQ fixture link failure or a behavioral result. No extracted/stripped code, artificial provider, force-link option, retry, or caller binding was attempted. Initial VATS stale callers 0507/0977 and separately held xIsGreeting 0397/2713, plus FloatEQ caller 0415, remain unresolved. Preserved failure evidence: fixture-results SHA-256 `499f9008a6414ebe036a521e13c80f41a40126f6a8fedf4dbee4e7e9f4907fc9`; compile-link log `ffddc098d79fc12b3bc65888b7d4399368e8d836e354fd4465cd48d1d92c2b45`; terminal `9bb3e82c65c873b83f010fce9cc985f172005c73c608752ecbec598e8c4630b3`; concise fixture hold report `38d5e96472bfe02582ca6fb3779b7fe43f8e7d64c5697324c52aa506340e2e1a`.

**Separate verified local source commit.** Commit `a910851e3e786e78162a34ab40f502a0c2b02d2b`, based on accepted `d0af7b56`, modifies only `tools/x64_sources.py` (Git blob `db33e314dcb0dec2ec290be0c1bf6b5eb47fe539`, exact 2,964-byte diff SHA-256 `2ecb16bb91b34e06eb23dc793b3afb3f60083d32610a41bad67ff939b01538e5`). Canonical recipe 2856 `src/staging/blk_00de0000_o2.cpp` alone owns original PC `0x00DFBC10`, 6 bytes `b8 78 b0 26 01 c3`: returns the address 0x0126B078, not its contents. The original image was authenticated and checked read-only, not executed. Preserve its native `extern "C" void* __cdecl Runtime_GetGlobal0126B078Address()` and plain C hkaBoneClass dependency. The three variant recipes have no separate original owner:

| Recipe | Raw matched source | Native scoped duplicate omission |
|---|---|---:|
| 2857 | `blk_00de0000_o2_gs_ehsc_nogs_noehsc_variant.cpp` | 5 lines |
| 2858 | `blk_00de0000_o2_gs_nogs_variant.cpp` | 6 lines |
| 2859 | `blk_00de0000_o2_gs_nogs_variant_rtm_variant.cpp` | 6 lines |

Only native generated duplicate bodies are replaced by the same newline counts, guarded by exact full source and body hashes plus the immediate preceding C-linkage declaration and following CpuOpaque declarations. Unrelated Clang guards, raw matched files, other symbols and 2856 remain unchanged. Strong getter COFF code in each actual selected donor has only the one ordinary undefined hkaBoneClass relocation (x86 DIR32 offset 4 of 10-byte body; x64 REL32 offset 3 of 8-byte body), no retained inbound or associative/weak/SafeSEH dependency. Full actual selected graph: precisely 2856–2859 C getters plus recipe 1681's distinct typed `?hkaBoneClass@@3VGlobalObjectO2_00d472a0@@A`. Recipe 1681's own typed initializer references remain separate (x86 section 590 offset 36 → section 901 value 1760; x64 section 590 offset 110 → section 2697 value 1760). The type/size correspondence of this storage to the original C address getter has not been established; no alias, type rewrite, or artificial storage.

**Actual source and raw native proof.** 36 source rejection tests, 10 exact fresh donor/synthetic positive controls including both typed-owner objects, and 58 negative COFF controls passed. The full actual candidate matches the eight complete getter-object models plus both complete recipe 1681 models. Canonical 2856 and typed 1681 differ only in genuine COFF timestamps, output-path CodeView record and its checksum. Three duplicate variant sections/symbols and their one outgoing undefined reference each disappear. For 2857 only, two precise compiler-local monitor label digits are updated in the independently verified long string table: x86 `$SG120152/154` → `$SG120150/152` at byte offsets 22153/22163, x64 `$SG120047/049` → `$SG120045/047` at offsets 33423/33433. The two labels stay static slots 12/13 in section 4 with identical 27-byte monitor literal payload (exact two section-52 relocation sites per arm, zero addends; no weak/SafeSEH/name-dependent consumer). Full raw models match actual whole images with those two precisely predicted bytes, rebased COFF tables/checksums and specifically removed sections/symbols only; no blanket metadata allowance. No new engine behavior or provider code is introduced.

**Actual fresh native comparison.** The unchanged ordinary serial stock runner compared independent candidate `g24run` to accepted `c24run`; both architectures compiled 2,989/2,989 (2,979 retained manifest inputs, 10 exact omissions, 41 support objects). Ordered response/94 existing typed aliases/28 library inputs unchanged. Both strict script exits 1/native LINK1120, no executable; stock comparison runner exit 0 means comparison passed, not successful linking.

| Actual strict baseline | x86 unresolved names / occurrences | x86 duplicate names / rows | x64 unresolved names / occurrences | x64 duplicate names / rows |
|---|---:|---:|---:|---:|
| Accepted c24 reference | 122,885 / 159,164 | 604 / 1,111 | 122,969 / 159,381 | 604 / 1,112 |
| Verified g24 candidate | **122,885 / 159,161** | **603 / 1,108** | **122,969 / 159,378** | **603 / 1,109** |

Exactly one duplicate name (`_Runtime_GetGlobal0126B078Address` x86 / `Runtime_GetGlobal0126B078Address` x64) loses its three LNK2005 rows, all in recipes 2857–2859 against owner 2856. `_hkaBoneClass` / `hkaBoneClass` surviving unresolved occurrence count 4→1 (three copied LNK2001 rows removed; canonical dependency is still unresolved). No unique unresolved names added/removed, no other duplicate names/rows or occurrence changes. Actual LNK2001 and LNK2005 categories each reduced exactly three rows on both ABIs. Seven independently paired private caller-hash-only diagnostic rows per ABI are accounted for individually; no other raw row changes or reclassification. All 6,840 generated files per ABI matched the prior path roster with exactly three expected changed native variant files. Full startup frontier and both startup symbol JSONs are byte-identical, independently replayed depth-six x86 7,148 visited/2,098 stops/1,458 unresolved and x64 13,536/2,095/1,459. Whole actual source/object and exact row proof passed on first post-verifier invocation; no verifier failure or re-run for this candidate.

Retained evidence: exact expected-name map SHA-256 `8bd47b6b6d271f0c3c3c3c9b958d8b44e485041faa986fb4ccb1762753a3777b`; source and COFF controls `be5d164a50b78dca66cb6d06ecee440517274c2cd2d27294c276112f2401de46`; unchanged stock terminal/summary `8895ebafa77cee93e68013b0c0ddf2ba4179102ef8b982b878809d5c19a2f537`; actual pure full image/source/rows/frontier proof `c3cf568e80d628b0af99ea68830882eb105694859dcd92c771e647b2bbb7c11b`. Old surviving evidence and accepted baselines unchanged; earlier missing historical coordination records remain missing, not recovered by this stock cycle. No game runtime, installed files, existing saves, or remote publication.

**Next bounded dependency investigation.** In 0608 ActionPoints::GetActionPoints at original 0x0066DDA0, investigate whether the native setting registry's existing `FnvGame::Float1786` (original object 0x011D5FF4, fActionPointsRestoreRate) and canonical `Setting::Float` already own the actual setting access. Confirm original x87/address-return call semantics, complete actual native registry ownership/default/initializer/lifetime and COFF on both architectures before any native-only call correction. This is a separate provider reconciliation, not a retry of the failed VATS fixture or a validation of the predicate. DAT_0119bb50 table ownership/layout, FloatEQ wire-vs-live serialization, and uncertain ABI/caller bindings remain held.

## 2026-12-24 — verified native ActionPoints restore-rate setting ownership

**Original call and existing typed provider.** Recipe 0608 `src/fallout_shared/actionpoints.cpp`, ActionPoints::GetActionPoints at PC `0x0066DDA0` (17 bytes `55 8b ec b9 f4 5f 1d 01 e8 73 60 d9 ff d9 00 5d c3`), loads static non-null this `0x011D5FF4`, calls original `0x00403E20` (returns this+4 on this path), then loads the float from the returned address via x87. The distinct original null path using shared storage is not involved; no general alias or rewrite for other shell users is justified. The authenticated original backup was examined read-only, not executed. The original key at `0x01067384` is fActionPointsRestoreRate, initial value IEEE float 1.0. Original initializer `0x00F834A0` calls constructor `0x0040E0B0` with key/value/owned object, registers it with the game collection and registers original fini `0x00FD72C0`, which removes/destroys that same object. The existing native source projection already suppresses the raw matching 1679 initializer for this PC setting and emits the canonical owned `FnvGame::Float1786` in recipe 1685 via `FNV_GAME_FLOAT(1786, 011d5ff4, "fActionPointsRestoreRate", 0x1.0000000000000p+0f)`. No new setting storage is required.

In both actual native ABIs, recipe 1685 is the unique strong `?Float1786@FnvGame@@3V?$SettingT@VGameSettingCollection@@@@A` owner, BSS section 5 offsets x86 9,876/x64 19,752. Key bytes and float default `00 00 80 3f` verified. Actual typed initializer section 1163 registers the exact object through 0075's typed SettingT constructor; its CRT pointer and atexit/dtor section 4887 refer to that object. Recipe 0075 supplies the existing typed SettingT construction (base Setting, collection and Add) and destruction (Remove and base destructor) and canonical `Setting::Float()` returning a live float pointer at this+4 (x86) /this+8 (x64). These are genuine existing native implementations, not a recreation, constant, unsafe shell cast or artificial alias. The current generated source and actual relevant owner code/relocation kinds/addends/targets, key/default/CRT initializer/fini/association graphs remained exact after the candidate. Independent assessment covered 22 such physical reference records x86 and 20 x64. Existing Add/Remove bodies and target locations/code also match after six precise private local target-token pairs per ABI (five distinct same primary symbols, not general removal of private names); no claim that the unrelated portions of the entire 0075 object are raw-byte identical.

**Existing synthetic settings evidence.** Before changing this caller, the unmodified stock `--settings-smoke` ran serially on genuine 0075+1685 objects without a master argument. Both actual stock drivers exited 0; real synthetic console PE machines x86/x64 and the before/after donor physical and byte pins were independently verified. All three milestones passed: calendar checks; game settings all 1,786 floats/350 ints/1,602 strings, identity/type/default/registry and generic lifetime/override; synthetic main/renderer/prefs typed/default/string reload/scoped saves. This checks the Float1786 registry identity and default, with the generic override test on Float1, not a proven Float1786-specific override runtime. Existing test-only heap adapters remained confined to that synthetic fixture; no game allocator parity, no VATS 0608 execution, no retail file read/write, game launch or existing save change. Actual settings results SHA-256 `988cfd6bc5e60ceae89b64db9f76a8c5258d4674fe8564a2d6fe211a51c4bcca`; identical actual milestone logs `4ee965f01d1c0b75ac4f89534783b7fbcf47db60ad5795a204f2ba5c6cd2244a`. Earlier whole-object 0608 predicate fixture failed and was not retried; the settings smoke is a separate existing diagnostic test.

**Exact local source-only correction.** Commit `20eaffc92e67ebd7c7414a8ba8f8d24231aeddf9`, based on accepted `b0fe42a1`, changes only `tools/x64_game_settings.py` (blob `95661e3269cdac46ab07a2d3590745a40dae5422`, exact 1,719-byte diff `e15b79c3115db94b4e3ced7441218cf853aeba7e3c68160a00de01e59251a790`). The early path-specific native projection is guarded by the exact actionpoints.cpp normalized source SHA and unique include/extern/return anchors. It replaces the local legacy shell header with `fnv_game_settings.h`, blanks the obsolete single extern declaration without shifting line count, and changes only the return to `*::FnvGame::Float1786.Float()`. The exact matching raw sources remain untouched, all other methods and shell users remain unchanged. The initial isolated clone checkout wrapper reported a failure; independent later actual clean commit/tree/physical clone identity was verified instead, no clone retry or retrospective wrapper-success claim.

Actual 0608 code retains the same instruction body, with precisely two ordinary undefined relocation names redirected: bare `?fActionPointsRestoreRate@@3VSettingT_GameSettingCollection_@@A` to canonical typed `?Float1786@FnvGame@@3V?$SettingT@VGameSettingCollection@@@@A`, and stale shell `?Float@SettingT_GameSettingCollection_@@QAEPATSETTING_VALUE@@XZ` (x86) / `?Float@SettingT_GameSettingCollection_@@QEAAPEATSETTING_VALUE@@XZ` (x64) to canonical `?Float@Setting@@QAEPAMXZ` / `?Float@Setting@@QEAAPEAMXZ`. Exact section 6 relocations x86 offsets 4/9 kinds DIR32=6/REL32=20; x64 offsets 7/12 REL32=4. The complete consumer object matches the predicted raw model on both ABIs (x86 2,603→2,561 bytes; x64 4,561→4,519 bytes; exact long-string table reduction 42 bytes each). No other code, object/symbol/aux/relocation section changes beyond modeled ordinary COFF clock/path/checksum and the two long symbol substitutions. Actual full selected graph retains exactly one strong typed owner 1685 and one canonical Float owner 0075 per ABI; canonical Float external consumers 134→135 objects, 1,212→1,213 actual references, stale shell 19→18 objects/96→95 actual refs, bare old global 1→0; typed object now has one direct consumer. Pure candidate controls passed 12 source refusals, 2 exact fresh synthetic consumer predictions and 12 COFF refusals.

**Actual fresh native comparison and exact linker rows.** Ordinary unchanged stock comparison `h24run` versus accepted `g24run`: both full compiles 2,989/2,989, 2,979 retained manifest inputs, 10 identical repeated-unit omissions and 41 support objects per ABI; strict ordered inputs/94 existing typed aliases/28 libraries unchanged. Both strict script exits 1/native LINK1120, no image. Stock runner exit 0 is an exact diagnostic comparison pass, not a successful game link. Actual source roster 6,840/ABI, one expected changed native generated file (0608) only.

| Actual strict baseline | x86 unresolved names / occurrences | x86 duplicate names / rows | x64 unresolved names / occurrences | x64 duplicate names / rows |
|---|---:|---:|---:|---:|
| Accepted g24 reference | 122,885 / 159,161 | 603 / 1,108 | 122,969 / 159,378 | 603 / 1,109 |
| Verified h24 candidate | **122,884 / 159,159** | **603 / 1,108** | **122,968 / 159,376** | **603 / 1,109** |

One unique bare global name and its single LNK2019 occurrence disappear each ABI. One stale shell Float() LNK2001 row from 0608 disappears (other 19→18 occurrences survive), no other symbol-set or duplicate changes. LNK1120 summary count decreases exactly one each. The first frozen pure post-verifier exited 1 on its stricter x64 diagnostic-category forecast; original failure retained with SHA-256 `83f7382e2b6fdbb89166388ebc1c4cfd27b6c90c5a02406525ac02d494416abe`. Actual x64 0912 `screencustomsplatter.cpp` reports its single existing stale Float occurrence as LNK2019 instead of LNK2001. Its full 33,628-byte actual old/new object is exact beyond the normal timestamp, same-width S_OBJNAME path and its one checksum entry (11 raw bytes changed); actual reference is section 28 offset 211 slot 144 REL32 kind 4 zero addend in ScreenCustomSplatter_Activate. LINK's newly named Clear context exists separately; diagnostic labeling is not runtime call-graph evidence. No dependency added or changed there. Actual categories x86 LNK2001 −1/LNK2019 −1, x64 LNK2001 −2/LNK2019 unchanged; every duplicate row unchanged. Seven individually proven private caller-hash-only row pairs per ABI plus exactly that one x64 category pair and the count-line changes; no other unpaired raw rows. Separate narrowly versioned pure actual complete proof passed without repeating a native build or pretending first verifier success. All three startup/frontier JSON files byte-identical, actual independent full selected depth-six replay same x86 7,148/2,098/1,458 and x64 13,536/2,095/1,459 (sections/stops/unresolved names).

Retained evidence: exact name map SHA-256 `c13bce0ce80020cba7c67ebe0d22decc0305914016673caa234f24f5d232dfc4`; source/model controls `d4460269714b9aa89b0bf00cce4f65fbecc95ca1ea9983e69c96b9e3de0c7b03`; actual unchanged stock terminal/summary `739e74cd068f1d247dae9e0ede48544cfb819fb79276952cc08c6e08e77712e7`; actual typed physical relocation supplement `ce8d10c3e81b23204fc10b26d23ac04a0ad0af97050a450413276e15654527e3`; actual complete versioned proof 18,896 bytes SHA-256 `3cb7aaa0642ffbd00be7684a06d2e1d5789b2e5d9d5edc07473ea806efffb121` (verifier 24,978 bytes `e7b65cbd82faa365d4d20292743e9b7ca56e367f85270f30cf8849a62833b0fc`). Existing accepted baselines and surviving historical evidence unchanged; earlier missing coordination records were not recovered. No game/runtime, existing saves, or remote publication.

**Remaining genuine whole-donor holds.** ActionPoints predicate current 0507/0977 and separately held xIsGreeting callers 0397/2713 still need actual provider proof. DAT_0119BB50 original table storage, lifetime and boundaries remain unresolved; no invented table. FloatEQ 0415 predicate binding remains held (the natural whole donor references additional unresolved engine dependencies); QEndian original flag owner and ABI require bounded independent evidence, and COED serialized-vs-live owner/layout must be established before broader serialization work. Move onto other evidenced providers if these prerequisites cannot be established; never force linking or supply production diagnostic stubs.

### Cycle: native renderer atomic SDK import reconciliation (local i24 candidate)

**Original/owner scope.** Original PC `ReleaseOwnerItems` at `0x00E6F9B0` invokes the actual named KERNEL32 `InterlockedDecrement` import via its IAT slot at `0x00FDF1C4` (calls at `0x00E6FA0D` and `0x00E6FA60`). The original non-null item reference, 32-bit LONG decrement at object +4, post-decrement zero check, virtual Release slot +4 and then item-reference clear are retained. The actual native typed consumer is recipe 1322, `niconsolerenderer.cpp`, whose emitted helper `PktReleaseItem` owns the one stale external reference per ABI. The native x86/x64 typed object references use +4/+8 counter offsets, 32-bit LONG on both, full native-width item pointer; native owner holder +0x24/+0x28 and six-item array +0x4C/+0x58 with pointer stride 4/8; the existing outer `ReleaseOwnerItems` code remains unchanged. This is a bounded SDK compatibility correction, not a claim that the renderer's wider reconstructed ABI or actual game lifetime behavior is qualified.

**Correction and exclusions.** Source-only local commit `d02c624ee618d2caeefe0220328a7c057544ac6e` (parent `2d94a580`), sole reviewed emitter blob `1e744fcd6439f67d8b15d2fdb6d77195d2654a94`, diff SHA-256 `90fdb3f097aa68dea72d3c5cc7aeaeb498e977204f72aa4abc578f1a85fa8390`. Native emitter `tools/x64_sources.py` adds a source-hash-fenced one-path transform to blank the exact stale import declaration and call the existing forced-header `_InterlockedDecrement(&obj->refCount)` intrinsic directly. The matching raw source, other calls, recipes 1323–1326, pointer types, virtual dispatch, ownership order, assertion/layout checks and forced header are untouched. [Microsoft's Windows SDK documentation](https://learn.microsoft.com/en-us/windows/win32/api/winnt/nf-winnt-interlockeddecrement) and [MSVC intrinsic documentation](https://learn.microsoft.com/en-us/cpp/intrinsics/interlockeddecrement-intrinsic-functions) establish the aligned 32-bit signed operand, post-decrement result and full fence; the existing forced header declares and marks this genuine intrinsic. The x64 SDK import-library discrepancy is genuinely separate: do not redirect other stale imports to the currently unresolved `__imp_InterlockedDecrement` or invent aliases, wrappers, storage, or replacement engine behavior. The current native source owner is the exact path, not every address/name match.

**Targeted standalone diagnostic.** Independently reviewed genuine compiler-backed scalar probe compiled and executed serially for Windows x86 and x64 with exit 0 for both compile/link and test. Actual COFF and PE/MAP test-only owner bytes independently match, one locked DWORD XADD with -1 and DEC of the returned old value into EAX. Actual 3 milestones on both architectures: signed post-decrement/adjacent-word guards; all 16,384 unique returned contention values and final zero; 1,024 observed publication handoffs. Handoff stress is an observation, not a proof of the full memory model; the SDK contract remains authoritative. The test links ordinary CRT and its own probe only, not decompiled donor code or production renderer, and opens no retail assets or saves. Actual results SHA-256 `087399565a5a26ed2ba618db2821df5d222d9e272eb6e8e2e692551a5c6b4866`; terminal `396549711f7758c1361b7034c54568dd9d48b66210af1a41143d977b0c42190c`; identical raw milestone logs `abb3dae0912dca696484f6c6dbb720a1e077cbb7e177963104f40ec9ca40717b`.

**Actual ordinary strict stock comparison.** Fresh isolated native source from accepted h24; one unchanged stock serial comparison compiled 2,989/2,989 per ABI (2,979 retained +41 native support, 10 documented repeated recipes omitted). The stock outer comparison returned 0 because expected exact unique deltas matched; both strict commands returned 1 from LINK1120, neither generated a game image. x86 unique unresolved 122,884→122,883 / occurrences 159,159→159,158; duplicates 603 names/1,108 occurrences unchanged. x64 unique unresolved 122,968→122,967 / occurrences 159,376→159,375; duplicates 603/1,109 unchanged. Exactly one `LNK2019` row removed from each current native 1322 helper: x86 `__imp__fnv_InterlockedDecrement@4`, x64 `__imp_fnv_InterlockedDecrement`. No other unique/occurrence/duplicate/category delta. Exact LNK1120 summary count shift and seven individually attributed private caller name-token raw row pairs per architecture (two 1060, four 2333, one actual reported native Havok boot support object, same caller code, symbol ownership and relocation kinds/addends/semantics). No broad token-based acceptance. Three startup artifacts remain byte-identical, selected depth-six replay unchanged (x86 7148/2098/1458; x64 13536/2095/1459). Actual stock summary/terminal SHA-256 `d0bc9b88819401e5e0a05000eb9285f762368fd53dfd935c6f9ffc176acccc90`.

**First frozen verifier failure explicitly retained; separate actual-only proof.** The originally frozen prospective V2 raw equation/semantic gate rejected the actual x86 compiler scratch-register allocation in the helper and was not treated as successful. Actual failure SHA-256 `000dd49efe80357a2fac03799fb20e1a79471c0b070d6e4d28b3c95462c900a5`; frozen script `cfc29df03214fd3495ad5fb779eb5c473e2a9a3c0b521947223c285f30016fbd`. No native rerun or modification/retroactive pass of that comparator. Independent complete actual read-only forensic reconstruction verified the scoped machine equivalence and exact metadata. x86 helper 73→72 bytes: same item/ref non-null branch and typed +4 LONG address, LOCK XADD(-1) then DEC ECX directly sets zero flag, JNE bypasses release only for nonzero post-result, scratch EAX/EDX allocation changes retain the same ECX=this and virtual slot +4, pointer clear through original saved field reference, same frame and return. x64 helper 100→104 bytes: exact preproved typed +8 address, locked DWORD XADD(-1), DEC returned old, EAX post-result TEST, original virtual slot +8 and qword pointer clear/order/frame, unchanged xdata and own Pdata extent 104. Native outer code and reference graph unchanged.

Both actual complete 1322 BIGOBJ images match the separate pinned full raw equation: x86 275096 bytes SHA-256 `3ee76c32d66d0ede8a7d47349c3c9603ce30eeaf616ffb1bc13dbe76b48762d4`, x64 462967 bytes SHA-256 `54d9eff218e41ab4b1ed9805bc932084b9976d64dc88d6a61f1cd72d29b983a0`. The exact removed stale symbol/long-string/relocation, retained relocation/aux indices, old/current section digests and x86 six SafeSEH slot reindexes/CRC are verified. In each arm exactly 21 compiler-local inline `$SG` names at physical slots 14–19,25–36,47–49 shift ordinal by -2, all same static primary section/value/storage, same raw literal bytes and exact single referencing code section/site/relocation kind/addend; no weak edges or broad rename allowance. x64 solely adds the exact one-byte compiler-associated `.voltbl` section 704 (flags 0x101a00, byte 0x3a corresponding to its locked instruction offset, parent 352; section anchor/aux and local `_volmd` records 3132–3134, no incoming/outgoing relocations or weak reference). The retained old section/symbol index shifts, associations and table lengths are exact, not a general metadata exemption. Both actual generated trees (6,840 files each) differ only by the intended exact 1322 source projection; all eight neighboring 1323–1326 object controls match their complete path/time/checksum model and all 6,060 current object artifacts (2,989 compiled +41 support per ABI) have actual native-machine/geometry/time/physical custody checks. Independent reviewer separately replayed the actual full-input/startup/strict/target proof. Distinct actual-only V3 script SHA-256 `c6a3f4a7b69347382665e285b274468a7750bf0b292c4ac69cf3211dce554d40`; frozen actual controls `b36654dda9b95922004b9f642abd372fcd7d5a97325f8f2d1cfff2eaf632afb0` (10 refusal controls and 21 precise local-name proofs per ABI); actual complete proof `9a43c0a8157da99aaac36a686a34f7d8f1a055c6763ed1e0e49d0a42e46f3f53`. Normal stock coordination released in the successful stock terminal; earlier missing historical coordination custody is not repaired or established by this separate cycle.

**Remaining data-provider holds (read-only).** The existing unsigned-byte QEndian provider in 0989, original `0x00401500`, reads AL directly from `0x011C54BA` (virtual zero-fill region; one authenticated direct read, no direct writer or verified native storage owner). Original bounded scalar caller `0x00485910` zero-extends AL immediately and tests it. Current actual selected provider references the one genuinely undefined data symbol per ABI; 49 Boolean spelling caller objects (157 actual relocations) remain separately unbound. Adjacent bookkeeping bytes are distinct, and global Boolean or serialization retyping is not justified by this witness. The VATS/ActionPoints string getter `0x0066DDC0` loads an unchecked table index from original `0x0119BB50` then calls nullable `0x00403DF0` raw setting-value accessor. Original candidate 22 slots comprise 16 non-null and six null pointers to 11 genuine existing typed string settings; no proven hard domain bound, native table owner or verified array definition. Ghidra read-only showed the constant-9 calls and one dynamic action-index path; the attack predicate false path is not a range check. Actual 1685 owns all eleven distinct typed string settings and the current getter's table remains genuinely unresolved once on each architecture. Original data shape/values alone do not authorize synthesis or retyping. Hold both data definitions pending user scope decision and additional original ownership/domain proof; no donor fixture retry, forced link, stubs, aliases or engine reimplementation. Next bounded eligible lane: original/current PathBuilder borrowed Origin/Destination field and allocator/lifetime/ABI proof; leave separate unresolved scratch/deleting-destructor layout concerns held.



### Cycle: original PathBuilder borrowed request members (local j24 candidate)

**Original identities and limited scope.** `PathBuilder::BuildPath`, recipe 0862, original PC `0x006C8E10` (315 bytes, SHA-256 `5002084fe81ba4a8bc3ef1db6c54a5b245a6f028b2bfb1d28683815b39b75fe7`): the authenticated original borrowed getters `0x0048D150` and `0x006A9540` each have the 17-byte this-pointer-to-EAX address calculation for request+0xC and request+0x34, with no dereference/copy/allocation/refcount/construction/destruction. All eight original calls pass the returned embedded address directly as the location receiver: Origin at `0x006C8E2C` ResetLocation, `0x006C8E76` FindContainingTriangle, `0x006C8E8E` GetAssociatedNavMesh if true, `0x006C8F08` else Find; Destination at `0x006C8E3D`, `0x006C8EA9`, `0x006C8EC1`, `0x006C8F20` in that same role order. Actual original request ctor `0x006E2420` constructs both subobjects at these offsets via `0x006DCBB0`, and request dtor `0x006E2620` destroys them in reverse through `0x004FF7E0`. Original stack caller `0x006D0B10` constructs the builder at `0x006C8D30`, stores borrowed request/solution pointers, calls BuildPath, destroys only its own builder subobjects and returns the saved AL result. Existing ResetLocation `0x006DDBE0` writes the same location triangle WORD, FindContainingTriangle `0x006DD6F0` mutates that same receiver, and GetAssociatedNavMesh `0x006DD540` reads it. This establishes the original eight receiver identities/order and borrowing, not all request/solution/allocator ownership or whole pathfinding behavior.

**Current native ABI and isolated diagnostic.** Actual emitted canonical `PathingRequest.h` declares real public embedded `PathingLocation Origin; PathingLocation Destination;` after `Actor* pActor`; no new layout/type assertion or header change. Actual compiled request constructor 0875 calls the same existing PathingLocation ctor with native x86 +0xC/+0x34 and x64 +0x18/+0x58; the current builder request and solution pointers retain full native width. The actual ordinary compile-only canonical-header probe used the stock architecture /I and /FI context, stock compile flags and independently reviewed active type, layout, offset/alignment and pointer-width assertions, with no fabricated object or runtime. Serial x86 and x64 CL both exit 0. Each actual raw include trace has 88 entries: 48 generated header paths and 40 vendor/SDK paths, genuine generated header bytes/physical identities independently verified; the preexisting architecture-specific NiGlobalStringTable declaration difference is not a new header edit. Both complete test COFFs contain five sections, 15 symbol records, zero relocations and no undefined/weak/constructor/copy/allocator/dtor/refcount references; borrowed functions return EAX+0xC/+0x34 or full RAX+0x18/+0x58. x86 object 1024 bytes SHA-256 `db7a050fa2cdb6b04f371c66e013f75a3460ee56f48361db34e1a8ebfba0f2dc`, x64 object 1030 bytes `de86da0b78ea3c26c9fd723d0e7e0568194a2eff2a0d8fe20f80443c0b7a326e`; independently verified probe receipt `675fb0a22f6790bb790ba1dea647e0d9011cf95203c9bc21c35eb08a20506c3e`, terminal `d90de4d2e3e41b3cb4a770da8be3bf71f780ca987f60de019c623367a29a4413`. No link/execution or synthetic request lifetime claim.

**Correction.** Source-only local commit `a7806115a80619069a2afc4091d3831924bd4a5a` (parent `6e1db95a`), sole native emitter `tools/x64_sources.py` blob `c2e4fb809afcaa99f01ccf6151a78c043812792a`, exact 2776-byte review diff SHA-256 `b686436b05556a4c476aed2feeb7855439be62d54a51488c0e78117db5d27d32`. The path/source/body hashes and multiplicity guards restrict the native projection to exactly four Origin and four Destination direct embedded member receivers in the single existing BuildPath body: replace the stale `PathingRequest::GetOffsetC()` and `TESRecipe::GetConditions()` shell receiver expressions with `pRequest->Origin` and `pRequest->Destination`. The original matched source/header/layout/catalog, line count, other callers, result casts, branch order, zero checks, location filter and subsequent detailed call remain unchanged; no copy, unsafe cast, new provider, alias or replacement implementation. Both actual emitted trees (6,840 files each) differ only in the intended 0862 source projection, raw 201086 bytes SHA-256 `4d39cb389e9c4cee31195b08c4c822d5ae2db8055636e3f806e9e157811431ab`, LF SHA-256 `bfb2e9236cfc69eb1def4df9a8a9aaa6d62cb803da4f8d1a61e94f8001fcf8df`.

**Bounded semantic verification and exact actual native object proof.** The original prospective pure V1 was retained; independent review demonstrated its finite binary-only count/bool witnesses failed to reject narrower TEST AL and whole-EAX rather than MOVZX-AL mutations. Before any native candidate build, separate V2 `9a3962e56217320b58daa54c0e478c19e2d6fd06e6f5f759745a17403efd5bcb` added independent unsigned 32-bit count representatives 0,1,0x100,0x10000,0x1000000,0x80000000,0xffffffff, adversarial unspecified upper bool and (x64) count return bits, strict disjoint stack slots, saved register and x64 alignment/shadow-space checks, and actual mutation refusals. Independent pre replay `e7722c31f1c9a802bc8392a8f1412475c5ccdc4f0cd5cef4d46ff9a878ad8cd6` passed 8/9 refusals; no V1 retroactive success claim. Frozen V2 first actual post passed both (receipt `e764bef8c2a546911ba9f32fc0134eab064652a1d8b38ef663eb90dcc77eb036`), independent exact replay: 6,272/12,544 abstract scenarios, 13 distinct call-role paths, all actual 98/96 new instructions and 12 actual retained decorated call edges. Same original and new finite branch/receiver/argument/return witness hash per ABI; provider outputs remain symbolic (not a game execution, provider correctness proof or mathematical proof for all inputs). The current emitted BuildPath uses direct full-width pointer arithmetic, count TEST EAX and bool MOVZX AL, correct native borrow/filter arguments and AL return.

The actual complete 0862 object images match an independent whole-byte reconstruction: x86 146279 to 146089 bytes, actual SHA-256 `1999d5ecbe06ce7e64a5f044fe2e72bd5e9167883c080806eec625bc0616762c`, body 317 to 285 bytes SHA-256 `321e2b277397d3b61f27d943d35575b72dc618dce0a92bd54d510f3b40691456`; x64 246538 to 246318 bytes, SHA-256 `0234476f2afc1074ed0071dd74a33251ce434fbbe5f140b9c25ae18abdbd363e`, body 435 to 375 bytes SHA-256 `a5234335e299cf6477fa00663b9e2d11be5fb6a8a61010e2c26fd1a68836c654`. Exactly eight stale getter relocation edges disappear. Exact 12 retained decorated call/zero-addend relative relocations (x86 kind20, offsets 32,45,57,99,119,142,162,181,199,229,249,264; x64 kind4, offsets 42,62,77,132,159,193,220,245,266,305,334,353), same underlying called symbols and filter/receiver roles. The six unrelated existing DialX origin refs (0862) are byte/semantic-equivalent, no other destination refs in that TU. The only primary removed is the destination shell at old slot 473/557 (exact long-name offset 4030/4171 and lengths 58/60); all later symbol slots shift -1, exact retained primaries/aux/weak/reloc identities, no alias or other storage. x86 same frame, exact 32 SafeSEH handler remaps/CRC; x64 observed stack allocation 0x68 to 0x48, own `.xdata` `0109010009c20000` to `0109010009820000` encoding verified allocation, `.pdata` extent 435 to 375 with same associations. Only exact source/target body, necessary metadata/CodeView path/timestamp, checksums and indices change. Six entire unchanged control objects per ABI (0858, 0865, 0871, 0875, 1108, 2708) match precise timestamp/path/checksum-only reconstruction; actual direct member mutation refusal and complete native object and selected graph verification. Separate supplemental actual-only script `cd9a925257bc0ddbc1c2629bd4e25d503b8206687b613c2cceb2c240c6a75d5a`, actual 49,536-byte complete proof SHA-256 `8320ec76ababb92383bc0b288a57e9b03cd4300a5fadeccc6928fca9e37705c5`; independently re-derived whole target byte equation and full actual verification. No native rerun or general metadata tolerance.

**Actual ordinary strict comparison and exact diagnostic sets.** One unchanged stock serial run vs accepted `i24run`, both 2,989/2,989 compiled; 2,979 selected recipes +41 native support, 10 documented repeated units omitted, exact ordered RSP/94 existing aliases/28 libraries unchanged (only new output paths); all 6,060 freshly compiled recipe and native support object files (including the 20 omitted recipe objects) complete geometry/machine/timestamp/physical-identity verified. Stock outer comparison returned 0 because expected exact name deltas are empty; both strict commands exit 1 from LINK1120, no game image. x86 unique 122,883 unchanged, occurrences 159,158 to 159,157, duplicates 603 names/1,108 rows unchanged. x64 unique 122,967 unchanged, occurrences 159,375 to 159,374, duplicates 603/1,109 unchanged. Exactly one raw `LNK2019` destination row from 0862 removed each: `?GetConditions@TESRecipe@@QAEPAVPerkEntryConditionSet@@XZ` / `?GetConditions@TESRecipe@@QEAAPEAVPerkEntryConditionSet@@XZ`; same unresolved name remains in 1108. The origin `?GetOffsetC@PathingRequest@@QAEAAVPathingLocation@@XZ` / `?GetOffsetC@PathingRequest@@QEAAAEAVPathingLocation@@XZ` remains 3 actual diagnostic rows per ABI (0858,0862,0865), including exactly the same 0862 raw LNK2001 row; 14 to 10 total physical origin refs, destination 6 to 2 physical refs (both remaining 1108). No unique or duplicate-definition symbol removed, hence isolated ABI correction rather than aggregate progress. Three startup artifacts and complete independently replayed selected depth-six frontier are unchanged (x86 7148 visited/2098 stops/1458 unresolved; x64 13536/2095/1459). Actual stock summary/terminal SHA-256 `455133330b378236f17e9fc356a339f8a9c83e10ed26fb0773395287a865a0c5`.

Exact raw row context/category changes on unchanged whole native object controls: 1108 each ABI `GetConditions` LNK2001 to LNK2019 reporting `TESRecipe::ClearData` (same actual two direct refs in ClearData and Load); x86 2708 `S5460::BSSimpleArray_NavMeshInfo_1024_ShouldGrow` LNK2001 to LNK2019 reporting `FUN_00996740`, and `...GetNewSizeForGrow` LNK2019 to LNK2001 (old context `FUN_00996770`); x64 2708 `...GetNewSizeForGrow` LNK2019 to LNK2001 (old context `NiTArray_CombatGroup_NiTMallocInterface_CombatGroup_Init`). Actual 2708 relocation/owner evidence same in `BSSimpleArray_CombatTarget_1024_AddUninitialized`: x86 sec58+13 slot593/+86 slot594, x64 sec53+105 slot600 for the reclassified row, same kind20/4 and zero addends. Reported contexts are existing primary symbols in those byte-proven unchanged objects, not an inferred call graph. Exactly seven separately attributed private referrer-name pairs per ABI (two 1060, four 2333, one actual selected native Havok support object, identical caller code/slot/reloc graph with that specific token); no other raw/category/name/occurrence/duplicate differences. Normal stock coordination released; prior missing historical custody not repaired by this separate cycle.

**Explicit separate holds.** This solves only eight incorrect receiver expressions. Existing x64 0871 GetAssociatedNavMesh fallback still goes through stale unsigned GetAt then reads a 32-bit value where a native pointer is required. Original borrowed indexed element helpers `0x006A7AD0` and `0x00877A30` and typed producer wrappers `0x006D6F40`/`0x006D6F60` do not establish a genuine safe native array owner/count/allocator or pointer-return providers. Seven additional stale unsigned GetAt refs in FindContainingTriangle, typed native GetAt/producer spellings, nested map pointer widths/ownership, scratch allocator and PathBuilder/request lifetime issues (including the hardcoded deleting-dtor 0xB0 size) remain held. Do not alias, retype or fabricate a provider, change any downstream behavior, or claim pathfinding/game runtime until actual safe ownership and both ABI behavior are proved. Missing QEndian backing flag and VATS table data owner/domain holds and blocked genuine whole-donor tests remain as before. No installed game/save changes, matching source or raw catalog changes, replacement implementation, forced link/stub, or remote push.


### Cycle: existing Havok primitive-index count integer provider (local k24 candidate)

**Current provider review index and original evidence.** A fresh unchanged `index_provider_families.py` run against independently accepted `j24run` source/strict reports reconstructed all x86 122,883 unique / 159,157 unresolved occurrences and 603 / 1,108 duplicates, x64 122,967 / 159,374 and 603 / 1,109, zero unassigned/mismatched diagnostic names, 25,329 review packets. Actual summary SHA-256 `5d132e60107768a70ae30828342f05e5a026b3bfca6b0b73f9ed0f1a05f2bfb6`, provider review queue `f29ff5d8a9a931a8f2af6587ffff2369d744a686f2d7f2d06d4758b9631627d0`; independently streamed exact raw log/manifest/edge checks. Queue rank 19180 is an address-only lead, not proof of a merge. Higher-ranked folded getters and major renderer/file families have materially differing caller signatures/layouts or large additional object dependencies, not automatic fixes. This candidate is a bounded scalar with a genuine self-contained whole object. Original `hkMeshPrimitiveUtil::calculateNumIndices` at `0x00E60CB0` recipe 1855, 64 bytes, SHA-256 `3f7dccd0556867225bb7409f10a5981b11f99d283578797e987bf221ab276b11`, verified stack cdecl two dword ints (mode/count), EAX int return and caller cleanup. Original unsigned mode-1 range test and four-way jump table `0x00E60CE0` select n, 2n, 3n, n+2 for mode 1 through 4 respectively, default EAX zero. Actual original whole-code direct call census gives four real sites: 1853 `hkMemoryMeshShape::GetSection` `0x00E4A040`, call `0x00E4A068` loads unsigned byte entry+8, count dword+C, stores EAX to output+8; 2880 constructor-region `0x00E4A1D0`, calls `0x00E4A23D`, `0x00E4A35B`, `0x00E4A3C6` use zero-extended entry mode byte/count dword with the same cdecl stack order and EAX consumed by existing sum or local count calculations. This proves the original scalar boundary, not broader mesh/object allocation, count bounds, serialization, lifetime or signed-overflow behavior.

**Actual genuine standalone scalar fixture.** Current genuine whole native 1855 objects have unique canonical strong `?hkMeshPrimitiveUtil_calculateNumIndices@@YAHHH@Z` slot9/sec3, zero external/weak references, only standard LIBCMT/OLDNAMES directives, no TLS/CRT initializer/SafeSEH/non-COMDAT executable roots. x86 object 1015 bytes SHA-256 `eb72380f933e19b724c02f12a64da7b0ea7235fd1f844627deed13e1453f3ff1`, exact code/jump-table bytes84 with only five own DIR32 relocations; x64 object1264 bytes `01d1874b4b5bdc02ac938d366e3ba355d98ed965d970b260a6d6d418f0e8a56f`, 82-byte body and own xdata/pdata. One independently reviewed normal separate x86 then x64 fixture linked each complete existing donor and ordinary CRT/OS only, typed volatile int-cdecl function pointer, actual CL/link and unique standalone test child both exit0. PE/MAP verified exact canonical public provider owner, real linked code and actual typed pointer initialization/indirect call, each only KERNEL32 import. Actual x86 linked function preferred address 0x4015F0, exact 84-byte body including the donor-derived absolute jump-table base and four internal switch entries, with corresponding HIGHLOW offsets31/68/72/76/80; body SHA-256 `e3fd36f690768bad38147114190618be70cd92dbbc3e49e060db202299418580`. x64 actual preferred address 0x140001630 exact 82 bytes SHA-256 `7c2871a8349cf3528f986c1b59a0a47b3451e206299143d471454d3277a2dfe1`, own actual linked runtime-function[5680,5762,131088] and unwind `010c01000c220000`. Actual x86/x64 harness canonical external pointer relocations [13,0,7,6]/[23,0,7,1], linked pointer addresses and full indirect argument/result use independently verified, no alternate definition. Each test executes 531,436 signed-representable cases: 524,544 all256 byte modes x−1024..1024, 6,632 signed extreme/neighbor tests, 260 invalid full-width modes; 24 mode/count results that would be unrepresentable signed C++ arithmetic deliberately **not called**. Wider int64 oracle only diagnostic; no signed-overflow parity, actual mesh buffer, allocator or game-runtime qualification. Actual result SHA-256 `1836875a104d21835d8a10cbe4b49c284cf2765f02e7ebec58fd81d67daab5a2`, terminal `5e3f587eeb4d69e2c0b84bc323c58669115b0975a9422c9df997952fd45f8485`, identical three-milestone raw logs `47c8663637b8b2061d31116a6da1132cf9fa6bad1664b34ba39a2addf926d611`. No engine provider replacement/extraction/stub/force or game assets.

**Correction and precise current scopes.** Source-only local commit `2fb671fe21d1b0d9a72dc13ad2af442dd542b6a1` (parent `1fdecf97`), sole native `tools/x64_sources.py` blob `1fd0eafa99de2b14dd575e6d4b7dc78ae46cdac0`, exact3451-byte reviewed diff SHA-256 `cc2f51a1aa168ad509b8c290324e7e4670c22a6359b883622dcf111b04904af7`. Original/source/path/scope hashes and multiplicity fences constrain exactly two native caller boundaries: recipe1853 `hkmemorymeshshape.cpp` changes the declaration from `PrimitiveType` to int and passes genuine existing public unsigned-byte `cinfo.m_primitiveType.m_kStorage` directly to int promotion, the same byte returned by its old enum conversion (avoids casting through incomplete enum); recipe2880 `blk_00e40000_o2.cpp` changes both stale unsigned-char declarations to int,int, existing `int t=type;` and signed count/result expression unchanged. No raw matching/source/catalog/provider/header/enum/storage/layout/allocator/lifetime edits, aliases, replacement methods or other callers. Both emitted trees (6,840 files per architecture) only two exact scoped projections: 1853 raw10106 bytes SHA-256 `fee0b69bd2cc24c3f89d916a3e8cee99c76b4b44b0bc78251b1398ca0a6fc869`, LF `52a475c0ec14a345f0e7cfc7e40accf0c81ca3c6e8f8b1a55c2d08dcf5d896c4`; 2880 raw238213 `6d19713fc67b96e6eb42a40ef53ed6b435a76c3565179f571b2fb92441f1d111`, LF `3ac3e6e59819e624604c22768a2c29fdd3c65696829fb0899b920ce415a84f47`. Original matching material and emitted 1855 provider source unchanged.

**Native caller argument and complete COFF proof.** Frozen actual first caller semantic post passed both 1853 and2880 per ABI, exact unchanged surrounding prefix/suffix/frame/output fields/return, all actual scoped argument instructions decoded and correct mode byte zero-extend, full 32-bit count, exact x86 two cdecl pushes/cleanup and x64 ECX/EDX registers, canonical relative call and EAX use. Finite 1,792 witnesses each (all256 byte values x7 count bit-patterns incl high bytes/words/sign bit), exact old/new argument witness hash `9f7e9cab3c13584b32bf6cc70c453a514e422d963f60359cbbb1cb3bdcc0843e`; actual frozen post SHA-256 `4aa92f444f12f6754e3a8ed7c8f16f8f45b3a08428567a9ca06c8d639ca27ae2`, independently byte-identical replay. The exact current full object equations independently verified: x86 1853 9975 to9763 bytes SHA-256 `5d6fd1f6195a990704e050f79188edf0c79dc0bde3aee75ea7bcbfce3fff545d` (body220 to216, new sec18+63 kind20 slot69), 2880 230450 to230449 bytes `75c9531a487038bec6d49daf797f4b2dd9c4b0f891a6ce5804bd85d138d46585` (body43 to42, sec444+31 slot1344 kind20). x64 1853 15532 to15318 `1d57ce34d63de770a4a099296da707449bc30de0d62ecaf45965ac340c238ae0` (body308 to300, sec18+98 kind4 slot69), 2880 379047 to379046 `85203f2cfdf4685fafc33ef7ee11b0d53824b80823af4351b6f7bc8cf462bbf1` (body45 to44, sec446+35 slot1348 kind4). All four REL32 addends zero. 1853 sole now-unused old enum conversion MOVZX leaf sec14 removed only after proving one original incoming GetSection call, no other inbound/outgoing/weak or associated section. Exact old anchor/aux/primary records34/35/60 and one removed long string57/58 bytes, exact later section/primary/weak/association reindexes, canonical stale record72 to69, long table total −73/−74 bytes; 2880 only canonical name substitution same width and exact narrowed-load removal (mode already int). x86 2880 eight retained SafeSEH handler records byte unchanged; x64 existing unwind bytes unchanged, 1853 own shifted .pdata extent308 to300 and 2880 .pdata45 to44. Every other section/primary/aux/weak/relocation and retained symbol name, exact changed digest/time/CodeView metadata reconstructed without any blanket tolerance. Ten exact whole unchanged neighbor controls including genuine retained1855 (only actual timestamp/path/checksum), independent current selected owner/ref graph: 1855 sole slot9/sec3 canonical, exactly the two new caller relocations per ABI and no obsolete external/enum converter symbol remains in any of 3,020 selected objects. New source/object geometry and actual current candidate proof accepted by independent review.

**Actual ordinary strict stock results.** One unchanged serial stock run against accepted `j24run`, both2,989/2,989 compiled, 2,979 retained recipe objects +41 support per ABI with 10 repeated recipes omitted, exact ordered RSP/94 existing aliases/28 libraries. All 6,060 freshly compiled recipe and native support object files (including20 omitted recipes) exact native-machine/geometry/timestamp/physical ID custody. Outer stock exit0 exact expected unique map; both strict commands exit1 with LINK1120, no game image. x86 unique unresolved122,883 to122,881 / occurrences159,157 to159,155; x64 122,967 to122,965 /159,374 to159,372. Duplicate names603 each /occurrences1,108/1,109 unchanged. Exactly removed `?hkMeshPrimitiveUtil_calculateNumIndices@@YAHW4PrimitiveType@@H@Z` from 1853 and `?hkMeshPrimitiveUtil_calculateNumIndices@@YAHEH@Z` from2880 on each ABI (two LNK2019 raw rows and their two exact adjacent heading/canonical-provider suggestion blocks, which are not diagnostic occurrences); fatal LNK1120 count−2 and seven independently attributed private referrer-only raw row pairs each (two1060, four2333, one actual selected native Havok support, identical caller machine code/slot/relocation graph with precise token). No other raw/category/name/occurrence/duplicate difference. All three startup artifacts and full replay of selected depth-six frontier unchanged (x86 7148/2098/1458, x64 13536/2095/1459). Actual stock summary/terminal SHA-256 `323cc136cb9abd08f6e8f2bd535f186c7096d70d97aa94a766a7bc790dc8b2d7`.

The first frozen actual caller semantic verification remains successful. A separate supplemental proof draft subset stopped on a typed-in previous x64 neighbor2881 SHA literal digit4 instead of observed0; the original draft and observation retained. Exact independent read-only whole-neighbor checks confirmed all10, corrected V2 only the one literal, no other tolerance or reclassification acceptance. Separate completed actual-only whole proof script `f4dc823215c0915d13e0070f48db9a39d7403a450aa5d83c051d3ececb95383c`, actual proof50182 bytes SHA-256 `cd9cb8c3f7072edfdb7b2f68906023882f540f2a797954508ebee0c08ec00fb5`, independent whole actual audit PASS. No native rerun or old-history recovery claim. Ordinary coordination released by stock runner. Previous missing historical custody remains incomplete; earlier surviving evidence unchanged.

**Remaining limits and next lane.** This binds the two already existing scalar call boundaries only; no claim of actual mesh object lifetime, allocator/buffer count range, undefined signed-overflow behavior, complete pathfinding or game execution. Unknown QEndian backing data and unchecked VATS string-table owner/domain remain held pending explicit scope and evidence, no synthesis or broad retyping; blocked whole VATS/FloatEQ donors unchanged. Next current-index review: favor authentic small whole-object providers or independently proven ownership corrections; avoid treating shared-address folded names as equal, pre-screen all direct object dependencies, no forced/stub/replacement/re-extraction or remote push. No installed files/saves touched.


## Native HRESULT name scalar caller boundaries (l24; verified December 24, 2026)

**Existing provider and exact original identity.** Recipe1314 `src/gamebryo2.2/corelibs/niconsolerenderer/niconsoleerror.cpp`, original PC `0x00E89D50`, 380-byte function including its original switch tables, original authenticated SHA-256 `8716b0da2bf3a10e5d8e24393a4425860c04b8118a1589e987f25efdf8432c8d`. Original has 220-byte code/padding region (one trailing NOP), 19 DWORD switch entries and 84-byte range-index table; the cdecl argument is one unsigned status dword and the full EAX result is a borrowed pointer to NUL-terminated read-only literal text. The five individual direct cases and 18 named cases in the 84-value range `0x88760819..0x8876086C` reproduce all23 existing source cases; remaining range holes and other values return `UNKNOWN!`. It does not allocate, free or mutate these strings or invoke other functions. Current actual native whole1314 sole canonical strong definition is `const char* __cdecl GetHResultName(unsigned int)` (x86 `?GetHResultName@@YAPBDI@Z`, x64 `?GetHResultName@@YAPEBDI@Z`), slot35/sec4 in both retained 3,020 selected input rosters, with zero canonical caller references before this cycle. Actual whole x86 3248 bytes SHA-256 `a4d7431f19cc4c54f6e1534b7f9c5d68800913e2d72308f185692c6dbcdea9c7`, code472 bytes /45 internal DIR32 edges and read-only literal payload589 bytes; x64 3754 `f11db621710d5abff950f2d7edd6c02f262064fa6c071c67b01c200f988f31ed`, code536 /46 edges (24 relative string labels,21 internal ADDR32NB table fields and one normal ImageBase relative edge), read-only payload633 bytes and own unwind/Pdata. Both actual 84-byte index tables SHA-256 `4ab45579f5e69cca257288e065dbfbda47b1c5cc92253ecd2e872c11d335302d`; all24 exact named/default literal offsets and content verified. No other whole donor engine external or weak provider dependency; normal CRT/OS only.

**Verified genuine whole-provider standalone fixture.** One reviewed, serial whole-object ordinary MSVC /MT, /W4 /WX, /OPT:REF /OPT:NOICF /MAP diagnostic fixture per ABI, no extraction, alternative provider, force-link, engine objects/data or sink invocation. Actual compiler/link and synthetic executable both exit0 on x86 and x64, exact four identical milestone logs327 bytes SHA-256 `b17f601b3d5fcb3e6a2ce5c5351d4f83cec17f7a77ab7363d76d4a3f78637808`; 196 cases each twice through the typed volatile native pointer: all23 exact NUL strings, all84 range values (18 named/66 default holes),46 adjacent probes,23 signed HRESULT-to-unsigned dword bit-pattern conversions,20 full-width default boundary probes. Each returned pointer must equal the actual image-relative donor label, repeat identically, belong to the committed read-only image region, and match bounded exact NUL contents. x64 actual runtime both relocated provider and payload addresses must exceed `UINT32_MAX`; linked machine code checks both and actual test exit0, not merely preferred PE base proof. Actual MAP and complete linked PE/RX code/rdata ownership independently reconstructed: x86 full code472 SHA-256 `6b6aa6d8c18a98d35764a92d81ff9c4bd58e6db4b50316a8a998164117bfa9af`, all45 actual donor HIGHLOW fields, read-only589 SHA-256 `b9c875914d1073c3fc77ec95b9f31d46a7b6161cb26fd3b732c29806c61a071f`; x64 full code536 `d097c6098ae2b785306fca75fcf15d181e4de14f679b88a4028c705061db9e57`, all46 own relocation fields and no body base relocs, own runtime function extent and unwind `0108010008220000`, read-only633 `63d3bbdb962316a4c97bbbaa8e6e6bbdde8551706b571e82ff4e350b40a3f7ac`. Actual linked volatile pointer storage is the genuine provider address via DWORD/HIGHLOW or QWORD/DIR64, harness native external slot7 with one writable pointer relocation, two actual linked indirect calls through it with dword input and full native pointer return, only KERNEL32 imported. V3 runner SHA-256 `2445bda0682c765acc9d799a0071efe0b5bac93d10f1a456f2fdbd008862f000` includes exact permission/VirtualSize/SizeOfImage/raw bounds and no W+X acceptance; pre proof `704257a4953925c8ab7a8686c86e065e3b2e36712cbf8b081b950e418583cdf8`; actual result17528 bytes `f2ad7a44b1a98a30cd9575cbaab74b518ab3f57121e6d9898f1670ff1ad8fa30` and terminal52 bytes `ae4e49bd352c01a360c64d9d005bc89954315772c4c5aa67b8018005aa560bcd`. This proves only the existing standalone scalar classifier and its returned strings/pointer presentation, not a renderer, diagnostic sink, ownership beyond the borrowed literals, or game runtime.

**Native exact caller reconciliation.** Original PC direct calls `0x00E9042D` and `0x00E90485` in `0x00E90340` (the current source splits the former shared failure-label path into three physical sites); `0x00E68125` in `0x00E68010`, `0x00E7D2EC` in `0x00E7D250`, and `0x00E7D3FB` in `0x00E7D390`. Authenticated original status dword stack argument, borrowed full EAX pointer returned and immediately passed with a format pointer to original A29680 (a single RET; not a verified formatter). Current both ABIs actual six physical caller relocations with exact status dword and full native pointer return/forwarding. Three stale const-return external spellings per architecture: recipe1318 `src/gamebryo2.2/corelibs/niconsolerenderer/niconsolepersistentsrctexturerendererdata.cpp` `GetD3DErrorString(long)` (x86 `?GetD3DErrorString@@YAPBDJ@Z`, x64 `?GetD3DErrorString@@YAPEBDJ@Z`, three physical sites), recipe2891 `src/staging/blk_00e60000_o2.cpp` `NiDX9ErrorString(long)` (x86 `?NiDX9ErrorString@@YAPBDJ@Z`, x64 `?NiDX9ErrorString@@YAPEBDJ@Z`, two physical sites) and namespaced `fnv_00e68010::GetErrorString(HRESULT)` (x86 `?GetErrorString@fnv_00e68010@@YAPBDJ@Z`, x64 `?GetErrorString@fnv_00e68010@@YAPEBDJ@Z`, one physical site). Native-only exact four hash-fenced source scopes within two TUs, each uses existing global canonical `::GetHResultName(static_cast<unsigned int>(hr/status))`, explicit modulo conversion preserves the native signed long/HRESULT 32-bit bit pattern, no pointer cast. Replace only obsolete const declaration at the scoped global positions and blank the sole obsolete local E68010 declaration line. Existing matching raw source, canonical provider, headers, layouts, branches, sinks, C-linkage/int/long/mutable/truncated alternatives and other callers unchanged. Existing later unqualified 2891 `GetHResultName(result)` still matches exact retained long overload. Actual source-only commit `dc2320c7`, emitter blob `33f0298e666b9a5e6ed20ec9518ff8df41da1a00`, exact diff4165 bytes SHA-256 `b8b7a61afe93c5555fce9bd05434313655de0cba2406bf6eb6731eb220bcd1d5`; pure source pre13047 bytes `312ad608b92b608727055551db18e34ce38658053a66b58d455496b324dae0c3` with32 refusal guards and24 protected pins. Original matching files untouched. Existing E68010 source branch divergence and unresolved diagnostic sink names remain held; no branch/sink repair or inferred runtime safety.

**Actual complete native COFF/evidence.** Exact full scoped caller code bodies byte-identical, no emitted arithmetic/conversion instruction change. x86 full dword status load/push, direct REL32, caller stack cleanup, full EAX push and existing sink; x64 ECX dword, direct REL32, returned RAX moved full width to RDX for same sink. Former 1318 slot468/460 renamed, 2891 old primary815/791 and namespace967/943 merged into one canonical external primary targeting the existing provider in each actual TU; exact retained slot/order/long-table, all raw sections, aux/weak records, associations, relocation targets, SafeSEH and digest/time/CodeView metadata independently reconstructed. x86 1318 actual57227 bytes `1ad65691138c701fbc688d90fb0b697f089631ee155f421ac024da12cf57b7df` (sec32+264/377/486 kind20); 2891 actual133702 `686efbc8f82cb637656d94640f7304b050281088f1805de6fcffb28ab6c84fbd` (sec112+171, sec115+467, sec117+226 kind20). x64 1318 actual97824 `67d0ab394b6cd2de85df1d901f2cd8996d2a190088ef5af660cb337b62c7866f` (sec31+422/598/773 kind4); 2891 actual230593 `a18a435f934199162d38c4903f053915b6b4c425250507fd933941c0629fd604` (sec103+259, sec106+705, sec108+351 kind4). All six REL32 addends zero per ABI. Exact one external record removed in2891, every retained weak/relocation index remapped; x86 2891 14 SafeSEH slot reindexes and exact corresponding CRC, x86 1318 retained3 handlers unchanged, x64 associated complete unwind edges unchanged. Sole actual selected canonical provider1314 slot35/sec4 retained; six new canonical refs each and all21/22 other held-family refs exact, no stale symbol in selected inputs. Ten whole unchanged neighbor/provider controls independently exact apart from actual path/time/checksum, including actual1314.

Frozen conservative full raw model predicted exact rename/merge and all body/metadata, but first actual comparison returned HOLD solely on compiler internal label spellings (actual first receipt5420 bytes SHA-256 `140453a612b87506ae638629268a4182dd470bada07c98ceaf326ba9c68fa292`, remains false). Every actual byte before the long-name table already matched that full model. Independently observed precisely5 and8 local long `$SG` names in each respective TU per architecture (7/14 changed string bytes x86;7/10 x64), exact same-width per-offset names/slots/value/type/storage3 in read-only section3, one individually attributed incoming retained code relocation type6/4 with zero addend per label, identical whole code/read-only data and no weak edge or other owner. Separate actual-only complete raw equation substitutes only those exact named records, not a general ordinal/metadata allowance. Exact supplement script `5503063ebf12e89479e8c107283423c0cb276368367695e0dc7e87f6680efa0f` / actual proof80977 bytes `9113ea816631b906ba0389433a9541811c035c268d1848fbbdbb74383a901eaf`; independent reconstruction and full actual proof PASS. No native rerun, source changes after reviewed patch or broad waiver. Original historical coordination-record custody remains incomplete; no old recovery claim.

**Actual ordinary strict stock results.** One unchanged serial stock comparison against accepted `k24run`; both2,989/2,989 compiled, exact2,979 retained recipe +41 native support inputs per ABI,10 repeated recipe omissions, ordered3,020 RSP including94 existing aliases and28 libraries. All6,060 freshly compiled recipe/support files (including20 omitted recipe objects) native machine/geometry/time/identity and complete current/old rosters, all6840 generated files per architecture only two intended source projections different. Outer stock exit0 actual exact expected name deltas; both strict script exit1/LINK1120, no game image. x86 unique unresolved122,881 to122,878 / occurrences159,155 to159,152; x64 122,965 to122,962 /159,372 to159,369, duplicate names603 each /1,108 and1,109 rows unchanged. Exactly three scoped LNK2019 rows removed per ABI, one per obsolete name (six physical caller refs now bound), no linker suggestion blocks/category change. Actual fatal LNK1120 count decreased3 and seven individually matched private referrer token pairs per ABI on unchanged caller code/primary/relocation graphs; no other raw, name, occurrence or duplicate difference. All three complete startup artifacts byte-exact and actual replay of depth-six selected frontier unchanged: x86 7,148 visited sections/2,098 stops/1,458 unique unresolved names in frontier; x64 13,536/2,095/1,459. Actual ordinary stock summary/terminal SHA-256 `b4e894d45daa9e59d564f0b9c743f3ebc88e9892d1f6c13eeec0f676c63ddf52`. This is a bounded scalar reconciliation only, not a successful full link, a renderer path, diagnostic sink behavior, or gameplay qualification. No push or installed game/saves modification in this cycle.

**Separate remaining holds.** Other HRESULT overloads, mutable returns, C/int and truncated shells lack the same caller/sink proof and were not touched. Original missing QEndian backing flag and unchecked VATS string table ownership/domain remain held pending evidence and explicit scope; no invented data, broad aliases/retypes or prior whole-donor retry. Continue current-index ranking and verified existing providers, full direct dependency and caller ABI proof, exact independent review/normal stock comparison. Preserve current accepted raw proof and earlier surviving historical artifacts, no remote publication without approval.


### Dec 24, 2026 - Native copied Havok self/RPM member ownership (local; 1797,1798,2544)

**Accepted prior reference and original ownership.** The fresh provider-family index against the accepted local l24 baseline (docs `b7f0d179`, source `dc2320c7`) reproduced both complete strict maps and every indexed current diagnostic. Index summary/terminal SHA-256 `6991df4ca718cadf2b5f51131b401984db2ffea7f24a54c740ab6d7c98e74d15`, queue3,238,798 bytes `ddf1f95c2271b5e86be75f3b426bdf5bf893cb5761671b9cc1970ff7a480e028` (25,328 ranked, unvetted review packets, not proof of aliases). Independent current original/source/actual selected COFF review authenticated the same previously verified backup PE32 with 16/16 original image probes, SHA-256 `b00a0cb84e6445ece5d344a0f08a33439bcbb0ae517a5c719bbc665f9ffe4dbc`. Original PC E0F700 (5 bytes `8bc1c20400`) returns the incoming ECX/this pointer in EAX and pops the unused int argument; the separately decorated void-return declaration/call in recipe2856 is not reconciled by this ownership patch. Original PC E370A0 (7 bytes `d981b8000000c3`) returns float directly from [ECX+0xB8] via x87, no other effects. Manifest unique original-address ownership belongs to 1796 `hkmonitorstreamanalyzer.cpp` and 2539 `hkpvehicleinstance.cpp` respectively; copies 1797/1798 and2544 do not own separate original recipes at those addresses. Exact source body hashes including marker through six-line closing brace: self134 bytes `8cf14fd4721dfb9d2dbeefc2c613e363e54fc1179e944c574fc5e0df5c1ed2b3`, RPM116 bytes `5301d2a47833f21586a86d644c22869708bacca2f0b4e0b4693c1018e7e737da`; corresponding class views unchanged, including RPM class float member +0xB8. No new calling-convention wrapper, broader vehicle layout, Havok lifetime or float-return behavioral claim.

**Exact selected native owners.** Prior actual ordered 3,020 inputs per ABI have precisely the five strong definitions, no incoming name/section edges, no weak alias, directive root, associated child, SafeSEH entry or outgoing relocations in the copied leaves. Self x86 slots/sections 1796(465/57),1797(463/62),1798(389/71), exact 16-byte native body SHA-256 `08591b9c945863c4a421e0123378c589f44fe525fd590f731e33703824d80440`; x64 1796(467/57),1797(465/62),1798(383/66), 15-byte body `1a2fd01fef52b79cce9b106d19e67fb3f25aed121287d4e51ec321d335c58332`, full RAX this return. RPM x86 2539(241/75),2544(257/83), 20-byte native body `38bd4b7d52816d819ddbff329b034098d0422b8677681c6563931c8437c5e4a6`; x64 2539(237/73),2544(255/81), 19-byte body `fd7cb9f56cbe5c91bbc51e393f1f09f73e7f9cc46c7de2fad4713018afedb5a6`, native full-width this load plus MOVSS from +0xB8. All three copied leaf sections exact NODUPLICATES and only section anchor + own external definition. No matching raw/source/catalog/other method/typed field/class change; no alias or provider replacement. Actual selected canonical owners retained with no references to either scoped native member before or after. This verifies duplicate ownership and ABI return shape, not a dynamic invocation test.

**Correction and source scope.** Source-only local commit `9fef8f26f239f82ad86ff57697b06d855700e7b6` (parent `b7f0d179`), sole native emitter `tools/x64_sources.py` blob `2fc011add64b678620e64d30bce1e04981d3d490`, exact3,628-byte diff SHA-256 `8f804406803393f941f8397d228ad780576a0e218df562e838acbf1d181cc25e`. Hash-fenced helper scopes exactly three paths, replaces only each exact copied six-line body with six newlines, preserves all declarations, owners, neighbors, remaining code and matching raw source. All 7,082 tracked paths and 14,164 disjoint physical old/new file identities verified; 24 exact guard refusal controls. Actual both emitted trees each 6,840 source/header files, only three projections changed, same raw/LF results on both architectures: 1797 raw135175 bytes SHA-256 `de21f722036ce6d9cc273201408a80a6ec93f18f3e3fb6721aae6d9d5da2bd24` / LF `adc6c8c2506e01d853cfe84f137d3fe375b6f2c720e80a971f9f78e6270d8dc4`; 1798 raw99330 `a37cc407a2bb520bef6aed552823270e01f6ff09b118021ed1e9d9b5e199d6d4` / LF `d9461fb7817216d9e7ba666f99be45cbfde951afbee0ff198784594f47c3f6b7`; 2544 raw95083 `0c836572ad688f111ae39fd5d87d6a7c6726546227b122155c4627fd9ec17856` / LF `81215dcb377c04d6395fcad0e5333da63697be2db0ad9af6681ff0e6a86d78b0`. Frozen scope pre14807 bytes `1a0a81d47a8adb84904792dbe4c642084b469bb09a6b95b828dc68a80d893eb9` and whole raw pre94374 bytes `1d5e58cb9cf06eb8d58634e5563504e7543e4ec9414ef4b4111dba7737c64950`, each independently byte-identical replay.

**Complete actual whole COFF and compiler metadata.** Full original reconstruction for all ten prior objects, conservative prediction removed one code section with exact section anchor+aux and one external definition primary/one long string from each of the six copies; retained all section data, symbol/aux type/storage/value, reloc/addends, weak targets, associative x64 unwind data and precise reindexing of SafeSEH plus corresponding CRC, exact per-section digest table, native float marker retained in each affected TU because other floating instructions still exist. Actual x86 1797 81535 to81367 bytes SHA-256 `98e276c2b2bf22ea41a63d7d444d71d9e7bf8e982c5425638dff3b040323b916`, 1798 65270 to65102 `9818e50329864cb53cbd9a97359db69a81510c4bed8687d124be99a722d5fb81`, 2544 44184 to44010 `b0e55e25fce5bd5b78206847dd11700d50c7022a47a3d8af50619f95f0dc4210`; x64 1797 134278 to134109 `9cb611518638c98a4d622172e40e3d9e994be5bf47a3b036f03ed2e011668b65`, 1798 111010 to110841 `2c000f36cf8868e5fda72e3f47f429eb6dd1d0b5f8a97c92ab9a043f04d537ad`, 2544 82498 to82324 `34143af7f81e1ddf5a6be1c3f7fa03339d6cca627f4712f0f73d9f535363f713`. Both canonical owner objects per ABI matched whole native prediction exactly (ordinary actual timestamp/object-name/checksum only), and 12 additional whole neighboring objects matched independently. All freshly compiled recipe/support objects (2,989 +41 per architecture, 6,060 total including20 omitted repeated recipe objects) verified full geometry/native target/time and physical identity, paired with all previous accepted 3,030 files per architecture; selected ordered RSP is3,020 per architecture, exactly2,979 retained recipe +41 support,94 pre-existing aliases and28 libraries.

The first frozen actual whole raw model stopped with HOLD, preserved as103043-byte receipt SHA-256 `1a41e9b509430770efca0e44d0e3ec03ddfa5a007fe252481df79557d84141d6`. All six copied object lengths matched exactly; full raw header/section data/relocations/aux/long-string table already matched the conservative model. Independent actual-byte reconstruction attributes only232 individually pinned inline local static `$SG` names, 80/34/2 per respective copy per architecture; observed ordinal shift -4 for the monitor variants and -3 for RPM; differing bytes114/48/3 x86 and115/48/4 x64. Each same slot/value/type/storage3/readonly section3, exact unique old/new names and identical every other record byte, with exactly one retained zero-addend code relocation type6 (x86) or4 (x64); no weak/SafeSEH or embedded name use. Independently decoded operand fields: x86 1797 77 PUSH and3 MOV,1798 32 PUSH and2 MOV,2544 2 MOV; x64 80/34/2 LEA respectively. Full unchanged code/readonly data/typed referring function (including internal static owners) and exact relocation index/site proven for each record. No blanket compiler label or metadata masking. Sealed actual observation packet 200549 bytes `2525e8d83fd7a58da5ccf4afbc95e251896c5359cf768391b41f4276567e8c1f`, actual-only script `f2ccff41c0abc34f9f1063654031c7cbf3951eab6b72a1ca618be5e2a380fffe` and actual complete38413-byte proof `3e26911a28832417eb8fea6b56cf5d4b078696d58a6d9907345ccfe4055df38e`; independent whole actual equations and full proof exact byte-identical replay PASS. Original frozen HOLD stays false; no native rerun or source changes after the reviewed candidate.

**Actual ordinary strict stock results.** One unchanged serial stock comparison against accepted `l24run` completed 2,989/2,989 recipes on both architectures (x86 00:32:25 to00:39:31 UTC, x64 00:39:31 to00:46:26 UTC, Dec25). Outer stock exit0 exact unique name deltas; both strict driver exit1/LINK1120, no executable image. x86 unique unresolved122,878 / diagnostic occurrences159,152 unchanged; x64 122,962/159,369 unchanged. Duplicate names603 to601 per ABI, duplicate diagnostic rows1,108 to1,105 x86 and1,109 to1,106 x64. Exactly two LNK2005 rows for copied 1797/1798 self member `?GetSelf_00e0f700@FUN_00e0f700_s@@QAEPAXH@Z` (x86) / `?GetSelf_00e0f700@FUN_00e0f700_s@@QEAAPEAXH@Z` (x64), already defined in1796, and one 2544 RPM member row `?hkpVehicleInstance_calcRPM@CpuObject@@QAEMXZ` / `?hkpVehicleInstance_calcRPM@CpuObject@@QEAAMXZ`, already defined in2539, disappeared in each architecture. Fatal unresolved count/other diagnostic categories and full unresolved/duplicate occurrence maps exact except only those three intended duplicate rows; seven actual individually paired private referrer name tokens per ABI on unchanged function code/slots and exact relocation graphs (two1060, four2333, one actual selected Havok support), no additional raw row differences or reclassification. All three startup artifacts byte-exact with complete current selected depth-six replay (x86 7,148 visited/2,098 stops/1,458 unique unresolved names in frontier; x64 13,536/2,095/1,459). Actual stock summary/terminal1703 bytes SHA-256 `f8063c60b388426aeadd33ee83218230a20846da27a0f999ce610b976340c9fd`, ordinary coordination released. This is ownership-only correction, not a successful full link or renderer/Havok/gameplay runtime verification. No game image, installed files/saves modification, push or production diagnostic stubs/force.

**Remaining separate review lanes.** Other copied-owner groups (D4B160 and HeightFieldAgent wrappers) need their own complete original and native graph review; do not remove otherwise-needed variant definitions or alias a missing storage owner. The remaining signed const HRESULT caller scopes require separate reviewed argument/return evidence and actual native correction; retain all C/int/mutable/truncated/sink holds. Missing QEndian backing and VATS string table/action-domain ownership and pathfinding array/allocator/dtor remain held, no synthetic data or replacement implementation. Continue bounded current provider family ranking. Current published main and website still describe the separately verified published `0e6a80a3` checkpoint pending approval. Earlier surviving historical artifacts unchanged; missing historical coordination-record custody remains incomplete, no recovery claim.


### Dec 24, 2026 - Remaining verified signed const HRESULT caller boundaries (local; 1318,1322,1340,2891)

**Accepted reference, original evidence and genuine existing provider.** Use verified `m24run` (local docs `d897bad3`, source `9fef8f26`) as comparison, not a new implementation or alias. Independent original read-only review authenticated the previously verified PE32 backup SHA-256 `b00a0cb84e6445ece5d344a0f08a33439bcbb0ae517a5c719bbc665f9ffe4dbc`, 16/16 image probes, all eight exact original caller spans and eleven direct calls to original E89D50. E89D50 existing unsigned-dword cdecl borrowed const-char pointer provider, 23 literal names/default as previously proved. Exact original direct call sites: recipe1318 E9015C (E900C0 span211 bytes SHA-256 `ad2ff06b870f69315393d5e1cd1883e5d3203d8a67b76cc104ecd73559302187`) and E8FF1F (E8FE10 span327 `30cf1117f362dc4daf4df83901678b1ec86e7c229d978594137cad1032d39996`); recipe1322 E6DEDC/E6DF25 (E6DE70 span230 `30322d17038a7100e0a6e9cc256ecb1598a1d66e21c1c1df4746d6041e3656cc`) and E6F7D8 (E6F6E0 span350 `c8ab1a7e500b15eafeba84a7e3d262af134dbf86b8b08e8f7a468bb30dc2373b`); recipe1340 E7D018 (E7CF50 span324 incl trailing table bytes `79855abea8f5576cf6d50a7fe1d6b2db9a758c92a07c87aba92613009241edde`); recipe2891 E6816A/E68198 (E68150 span344 `3ecbb2bde183bffefda4894a4bc994d3b606051dd3a2824402f44ec2213e66ac`), E683AB (E682B0 span288 `795ac67181f3d7c6bd6fcf9be1f99f9a289456d25d95f6e8ab51df7c50ef5b8e`), E683EA/E68418 (E683D0 span344 `cf55b3cd154f6df3a230531135868a098204b49a231401a594f8915aadb04525`). Original arguments are existing signed status DWORDs, EAX full pointer immediately pushed with format pointer and forwarded to A29680 (single RET, not a verified formatter), caller stack cleanup 0xC (0x10 for E683AB's additional int). Original E8FE10 signed failure branch uses the full combined status OR, and E682B0 signed failure and nullable result branches converge to the same direct call; exact current bounded status and native-width pointer forwarding checked, not a general renderer control-flow or success-path equivalence claim.

The genuine prior whole1314 standalone fixture already passed in both ABIs (196 cases twice per architecture, exact linked PE/MAP/actual relocated high addresses, stable borrowed read-only names, no renderer execution; see l24 verification). Current m24 native whole provider1314 (x86 3248 bytes SHA-256 `f37bfb385ce7b9c23792757765444c0cf4891d7d195f0d326fd3ec2600e26f94`, x64 3754 `59d3dc0be3826e3eb1cedf5e4979ec11fc4aaafd4ef2f4139ade7af81140a952`) is exactly that prior k24 fixture-proven native object apart from ordinary actual timestamp/S_OBJNAME/checksum. Existing selected canonical `?GetHResultName@@YAPBDI@Z` / `?GetHResultName@@YAPEBDI@Z` sole strong slot35/sec4. No repeated fixture, replacement provider or inferred sink behavior.

**Narrow source scope and preserved preparation holds.** Source-only local commit `c9da386359ef92ef312d778c50fb8797842e45f8` (parent `d897bad3`), sole native emitter `tools/x64_sources.py` blob `653e16816ce3a065b630f0a2b1ab1bc3907cf8b5`; exact6,941-byte reviewed diff SHA-256 `203e33329085c72eee0d0feafdf9e87c6a7b873c4aba75f37d122905e76a6109`. Only eleven existing call tokens in eight exact signature/address/body hash/length scopes: 1318 CubeData::CreateSurface(hr) and OwnerProxy::NiDX9RenderedTextureData_CreateSurf(hr), 1322 UnLockDynamicTexture(r,r3) and FastCopy(hr), 1340 Recreate(result), 2891 CopyDataToSurfaceLevel(hr twice), CreateTextureFromInput(hr), CopyRendererDataToSurfaceLevel(result twice). Preserve every prior signed declaration; add exact global const-char* cdecl unsigned-int prototype earlier on the original declaration line in each scoped TU, explicitly qualify each call `::GetHResultName(static_cast<unsigned int>(status))` using the actual existing signed int/long/HRESULT variable. Windows native 32-bit argument bits and full returned const pointer unchanged. No cast of return or object pointer, no signed guard/OR/null/success/error-return/format/sink change; old C-linkage and namespaced int-return in recipe2891 and other mutable/truncated spellings retained, no underlying renderer layout/lifetime/ownership change or game execution. Matching raw/source/catalog/header unchanged (all 7,082 tracked paths and 14,164 disjoint tracked-file identities; 53 source refusal controls).

Initial prospective source-order draft correctly failed the pre-existing full-source atomic renderer1322 hash gate (the new helper was before it); original draft and pure HOLD receipt814 bytes SHA-256 `ad39f28f1d4be942145904b287fd1ad165d40bcf245bc871e1be4452dd80a01f` preserved. V2 moved only the new helper after the completely unchanged prior atomic pass and pinned exact post-atomic1322 stage SHA-256 `e914f328db02f060fb74a83e0cd9c9c8572eba550df03ab4d768a022a60a5d33`; prior atomic behavior and source gate remain intact. Independent original verification found the E6DE70 evidence digest literal mistakenly omitted two characters in V2; exact scope evidence-only V3 corrected it (230-byte original above), no emitter/manifests/model changes and exact reverse recovers V2 bytes. V3 pure pre scope35551 bytes SHA-256 `acedc5791df11b10b6e922ead0ae2d4191ab4017ec622184616000119cb9c626` independently replayed exact; conservative COFF pre54865 `354a05d24d4fbb8fcb18c1a02ca725537c84a2285b14a65e0a32d687885e1990` unchanged. All32 prior evidence pins exact, both genuine prior provider and held references preserved. Actual emitted 6,840 source/header files per architecture only four projected paths different, exact expected raw SHA-256 x86 1318 `cd4a9d317274f029a2403ffde5c72407afcb5c12c1744377c7f43d3cb745c4e4`,1322 `19094aea70c37bafa763e4ae47a040b4d9602688613da249ffc89293e29c866b`,1340 `14f27d29bd2c47d301d420467b80fbc32ae77fc683397454553e47c5b2af7803`,2891 `a6698a900628c0dfe45d275ff3091691bfa1f10175a32059bae2cf3e00842d43`; x64 respectively `347ad13bbcf9b948664796fc6ff4fb320fead474c59162df7081fe2e124d390e`, `1093d14d57ac995055e28ac290a10b3506e8cefd96c24f43680b06bcc0c5b60b`, `1a5918930a074efc5faa614bc8788523224d5a8472254376a8f46abbbbdf63bb`, `f30df648d6ec98cf79ef7586072b5bea19f5bd24704e884acea72fdc82a2afba`.

**Exact actual current body and reference graph.** Each x86 old/current scoped machine body unchanged full code: signed status full DWORD pushed, one cdecl status arg and caller cleanup, EAX pointer pushed to original existing diagnostic sink args; extra int in E682B0 retained. x64 exact ECX dword status and full RAX returned pointer passed RDX or R8 (E682B0 extra int); all 17 canonical current edges (11 new +6 prior) REL32 zero addend type20/4. Previously signed H3/J8 phys refs: x86 1318 sec33+237 /86+418,1322 sec304+181/+300 and257+386,1340 sec138+273,2891 sec116+455,187+48/+110,189+48/+110; x64 1318 sec32+371/83+710,1322 sec324+219/+354 and277+575,1340 sec128+505,2891 sec107+684,176+87/+161,178+87/+161. Exact earliest external primary kept x86 slots460/1114/604/753, removed slots465/468 in1318,1327 in1322, none in1340,815 in2891; x64 kept452/1165/577/729, removed457/460,1378,none,791. Retained all sections and codes, weak reindexes, x86 exact SafeSEH slot adjustments 3/6/0/14 per respective TU and CRC, x64 unwind bytes/associated graph unchanged, all relocation slots/long-table/metadata reconstructed; no arbitrary extra alias. All current selected old held family refs10 x86/11 x64 exact (other C/int/mutable/truncated etc.), both canonical owner and prior six canonical callers retained, one canonical strong provider1314 and exactly four current external primaries. Actual whole raw outputs x86 1318 57227 to57135 bytes SHA-256 `70ba7a6b11d8ef5b6cf3198d052ddc11608f6acbf8bb197e92dd076786f8bac9`,1322 275096 to275050 `38b6c9dd16b86fa14605383337cbc43dfbfe25dc6eef0e1969041706d858f07a`,1340 98868 unchanged size `bf3a607bd4a79d8ac7cade79f7bf60f47b5727959dab3f9fcebb445a60097a22`,2891 133702 to133656 `febfe57c2060167c189d77574730c2aa3e513795900af92e6cd2571d2761c357`; x64 1318 97824 to97730 `4a239517f491cbf80785b4479425645fc6ccf2715255cd86c2657335d33eef5b`,1322 462967 to462920 `37209b172a160997bdee113715101234b4d5051974b7dbed8d2c0d766194e44e`,1340 156459 unchanged size `11f739cd172da7e03a0a1182b89096f02158d01100a4f01407656d6cf24718f9`,2891 230593 to230546 `e0ed687a3e8902df138ec77f3c281e4800d0ead86c52e75150cd2cb41433d14c`. Eighteen exact whole unaffected neighbor/provider checks, complete actual source/ownership and graph independently replayed.

**Original frozen actual HOLD and narrowly attributed final whole proof.** The first frozen actual raw model reported HOLD across all eight affected objects, with full predicted extents and exact header/section/code/data/relocation/aux record bytes but differing local names; original60617-byte receipt SHA-256 `bd4456d3959e192be8f922c81b6d39f2377ad16b33b8f2c20002459d29cbae9d` remains false. Separate exact packet attributes 94 individually pinned local storage records, 47 per ABI: 7 long `$SG` labels in1318,23 inline in1322,1 long `$SG` plus3 long private anonymous namespace tokens in1340,13 long `$SG` in2891. Actual per-TU differing bytes x86 9/40/22/16 and x64 10/40/22/20; exact same local record slot/value/type/storage3 and read-only payload, 44 unchanged sole-address references per ABI (44 x86 PUSH imm32 and44 x64 native-width LEA, exact relocation/addend and referring code). The three existing native-renderer private data slots in1340 (`passRenderer`, `passDevice`, `passRenderState`) retain logical BSS sec5 96/128 bytes, pointer slots4/8/12 x86 and8/16/24 x64 without overlap, no raw data or section-anchor relocation, exact typed anonymous declarations and complete SetD3DRenderer/PassDevice/PassState source and machine code unchanged. Exact observed native compiler namespace-name tokens only (x86 `?A0x123d0e86` to `?A0xfc39efd7`, x64 `?A0xc93d5b68` to `?A0x2739ba39`), each old/new token exactly three occurrences in sole 1340 object across all 3,020 selected prior/current objects per ABI, opposite token absent elsewhere, only internal storage3 no export/cross-TU/weak/anchor alias. Independently decoded each of 17 incoming memory instructions per ABI (11 MOV,6 CMP,14 pointer reads/3 writes; 6 read+1 write,7+1,1+1 respectively), exact DWORD absolute DIR32 x86 and QWORD RIP REL32/REL32_1 x64, zero addends, same pointer slot and owner, exact data/write/read code. No BSS creation, layout/lifetime change or runtime behavior claim. Entire actual byte equation differs from initial conservative model only finite sealed name fields; actual packet157786 bytes SHA-256 `0e5a5cd9368dcd2fda108593b068749711a368ad4eaa726fb8be7ab8c1d26740` (122 individually decoded operand edges total).

Separate first actual-only supplement V2 stopped on Python in-memory tuple vs JSON-loaded list equality despite exact canonical serialized observation (empty stdout, preserved stderr1061 SHA-256 `f640dd9e92ff251f79a1b196cd250c913ad066886fcd2641a40f6d4b7d26632b`). V3 only compares exact canonical JSON serialization of the complete observation packet (byte-exact same data, no compiler name normalization or wider allowance), keeps prior failed proofs and pins. Actual-only final V3 script SHA-256 `e4678ec42696d867c5e2d84ea7e17a644d4931e5c1cdef71b43751d21377e7f3`, completed54772-byte proof `edce10117981081fa4f1c66fb3b8e41468b1773b156013ef3f60577f3c6363b7`, independent exact full replay PASS and separately independently reconstructed eight whole raw images. No native rerun, source changes since verified candidate, or retrospective acceptance of failed proof.

**Actual ordinary strict stock results.** One unchanged serial stock comparison against `m24run`, all 2,989/2,989 recipes compiled per architecture (01:12:21 to01:19:22 UTC x86, then01:19:22 to01:26:25 UTC x64, Dec25); exact 2,979 selected recipe +41 support, 10 repeated recipes omitted, ordered 3,020 inputs,94 existing aliases/28 libraries. Both complete 3,030 freshly compiled native files incl10 omitted recipes per ABI and paired prior objects (6,060 old/new identities per ABI) verified full native machine/geometry/clock. Outer stock exit0 exact name-set delta; actual both strict script exit1/LINK1120 and no game image. x86 unresolved unique122,878 to122,876 / occurrences159,152 to159,146; x64 122,962 to122,960 /159,369 to159,363. Duplicate601 names both /1,105 x86 and1,106 x64 rows unchanged. Exact signed const raw names `?GetHResultName@@YAPBDH@Z` and `?GetHResultName@@YAPBDJ@Z` (x64 `?GetHResultName@@YAPEBDH@Z` /`?GetHResultName@@YAPEBDJ@Z`), per ABI H: 1318 LNK2019 plus1322 LNK2001; J: 1318 LNK2019 plus1322/1340/2891 LNK2001. Exactly6 removed diagnostics (2 LNK2019,4 LNK2001) and two adjacent two-line existing canonical unsigned-provider suggestion blocks (not diagnostic occurrences); fatal LNK1120 count-2,7 individually paired private caller-only tokens per ABI on exact unchanged referring function code/owner/relocs (two1060, four2333, one actual selected Havok support). No other raw/category/name/occurrence/duplicate change. All three startup artifacts byte-exact and actual complete depth-six replay unchanged (x86 7,148 visited/2,098 stops/1,458 unique unresolved names; x64 13,536/2,095/1,459). Actual stock terminal1626 bytes SHA-256 `57450e2515abda0ba16c1582df36cf349f088f309286e88e463e7abec00783e0`; ordinary coordination released. This establishes signed const scalar caller ownership only, not a successful game link or any renderer/COM/lifetime/diagnostic sink or gameplay runtime verification.

**Remaining constraints.** Separate remaining HRESULT mutable/C/int/truncated provider or sink concerns, copied owners D4B160/HeightFieldAgent, broader pathfinding array/allocator/dtor and VATS table/action domain/QEndian backing storage remain held, no fabricated data or replacement providers/forced/stub linking. Preserve earlier surviving evidence and incomplete historical coordination-record custody. No installed game/saves change or push. Published main and website stay at verified public `0e6a80a3` until authorized separately.


### Dec 24, 2026 - Copied native mesh material address getter ownership (local; 2818/2820)

**Accepted reference and precise original ownership evidence.** Compare against verified `n24run` (source `c9da3863`, docs `44fecfb8`). Independent read-only review of the authorized original PE32 backup (SHA-256 `b00a0cb84e6445ece5d344a0f08a33439bcbb0ae517a5c719bbc665f9ffe4dbc`, all16 image probes) authenticated the single original D4B160 six-byte function `b88c8c2601c3`: MOV EAX,0x01268C8C; RET. It returns the address itself, not a read of the storage value, and does not establish original storage type, native layout or a safe alias. Owner recipe2818 has the original catalog address; copied recipe2820 repeats precisely the same six-line body, no separate original owner. Both previously selected native strong definitions verified across the entire ordered3,020-input graph per architecture: x86 2818 slot832/sec346 and2820 slot96/sec42, both exact10-byte code `558becb8000000005dc3` SHA-256 `a1b89aa097e14e43cd35a16a9a4d8b57a0b68cd2b1ab74da2647e3eecadc202a`, sole DIR32 zero-addend reloc+4 to plain C undefined storage slot1521/168 respectively; x64 2818 slot838/sec349 and2820 slot96/sec42, exact8-byte full-width address code `488d0500000000c3` SHA-256 `42bf2fe8994233d2e2eaf9d217f425ee1530fb5e5d6924672ca17f13bdf43411`, sole REL32 zero-addend reloc+3 to plain C undefined slot3099/335. No native selected inbound getter reference, local anchor reference, weak fallback, forced directive, associated child or SafeSEH dependency on the copied getter. The genuine canonical native getter body and its still-unresolved plain C storage edge remain; this is deletion of copied ownership only, not storage recovery, replacement, retargeting or a proven complete getter call.

**Separate storage types and unchanged graph.** Keep plain C `_hkpStorageExtendedMeshShapeMaterialClass` (x86) / `hkpStorageExtendedMeshShapeMaterialClass` (x64), existing typed `?hkpStorageExtendedMeshShapeMaterialClass@@3VGlobalObjectO2_00d472a0@@A`, and separate const-hkClass `?hkpStorageExtendedMeshShapeMaterialClass@@3VhkClass@@B` distinct. The actual existing typed storage definition in1681 slot5134/sec901 (x86) or10522/sec2697 (x64), value268 both, has its exact existing dynamic initializer incoming relocation sec774+39/+114. Recipe2150 has its own typed undefined primary slot142/317, single edge sec33+2390/+3221; recipe2149 has its own const-hkClass undefined primary949/1937, edge sec189+707 or173+1035. These three corresponding actual typed object images match the unchanged whole-object model exactly on both architectures, including every initializer/declaration/other code/relocation. Full selected family graph five prior physical relocations to four actual, only 2820's plain C edge disappears; the 2818 plain C edge remains unresolved. No inferred typed or raw storage equivalence, no alias or modified initialization.

**Scoped source correction.** Separate source-only local commit `55269bd0557ab68697dce0066b6d542e411d7ced` (parent `44fecfb8`), sole native emitter `tools/x64_sources.py` blob `e148eae667de11a62545a4a340fd1d7018fe4b85`; exact2,642-byte diff SHA-256 `b2edd2a6a0bc4b543a5a4af5598540aef12b634af23cb0f4998f075ee9c810ec`. Hash-fenced native-only exact path `src/staging/blk_00d40000_o2_rtm_variant.cpp`: raw matching LF SHA-256 `88b992523f4fa1a0bf84a754e49253f7f5893b4ace015b573cd5a35dc38b2395`, unique original marker and exact186-byte/six-line body SHA-256 `0bbe4bae3fd7e0aa0d411e223b25858cfc34f8f06f5985cbcaacd83229ed2073`, immediate preceding plain C extern and next S_00d4b170 declaration retained. Replace just these six copied lines with six newlines; all pre-existing emitter passes, owner and typed objects unaffected, original raw matching/header/catalog files unchanged. 7,082 tracks /14,164 disjoint tracked old/new physical identities, eight deliberate source mutation refusals; all21 accepted protected pins exact. Actual emitted6,840 source/header files per ABI, only recipe2820 differs; both raw94363 bytes SHA-256 `fbd2379544341a1e2f3e21f0049cb4f82e99a0cc61d7ca59deb763de96fbd83b`, LF `b5936855ca626afc9b9c1f4efb7e8d2e02d5c11ef02fab4a4a314509ebf9ddba`; old emitted raw SHA-256 `74a026367966c241fdb2155f5b429cde75fb07a4b6d119c8a808bb731025197b`. Frozen pure scope receipt17779 bytes SHA-256 `fb098bcba23a9a5d39604df3004467cd3636767f7013d56bb9ee91b8ed2ae756`, COFF pre7237 bytes `b4fbcec5ccad76a342c23bb5c5c176deb48a8ecb63994c20cb4151def1c75e0a`, ten whole reconstruction/forecast object pairs and88 deliberate refusals, independently byte-exact replay.

**Exact first complete actual object model PASS.** No second model, compiler-name allowance or post hoc attribution required for this packet. Model old actual copied BIGOBJ section42 and anchor85+aux, strong function primary96 and sole undefined plain external168 (x86)/335 (x64) removed, precisely one actual outbound zero-addend relocation and two unshared long-name strings removed. x86 actual section count74 to73, symbol record slots251 to247, string extent3899 to3817, object18299 to18069 bytes SHA-256 `758ddab5cf305f35ce180d2badbb19ec2e50e32901104569e5e2d97b575d267a`; exact unrelated SafeSEH record sec43[148] to sec42[145], corresponding section aux CRC, and per-section checksum table. x64 actual sections123 to122, slots421 to417, long table6980 to6900, object29252 to29026 bytes SHA-256 `1b48ee95674d45545f3dc125bd7ce0f2a88c00330750c554600dd59127a7571e`; exact retained associative unwind and all other metadata. Every retained section raw/data/code and relocation, symbol primary/aux/type/storage/value, weak fallback/associated metadata and whole native headers/strings reconstructed exactly with ordinary new compiler timestamp/object path and exact checksums. Canonical2818 current x86 152475 bytes SHA-256 `3f04dc09352ab007da9055edffb0c92af979181fc687f7599e1bdde02e096312` and x64 253505 bytes `99d8cf93f10a20c2e3aad348efb9fc831b08779b2d01bfdb9a965b39fc03a7e4`, exact complete unchanged owner model. All ten family object reconstructions (five per architecture including the three distinct typed storage controls) and ten additional neighboring whole-object controls match every actual byte. Frozen actual first complete proof48301 bytes SHA-256 `789e0ef3d6a698ef36b6253a46f25b9ffecf395955bd2d04fa290c49f016626a`, script14799 `b8b622b75c469cc9af8bcf36aaf44a1a31e1f0e59cdde32e7afc276834852f9c`, independent complete byte-exact replay exit0 and empty stderr.

**Actual ordinary strict diagnostics.** One unchanged stock serial comparison against accepted `n24run` completed both2,989/2,989 recipes, x86 01:50:38 to01:57:24 UTC then x64 01:57:24 to02:04:06 UTC Dec25. Each architecture 3,030 actual freshly compiled native object files incl41 support and ten omitted recipe objects, paired with all3,030 prior physical objects, verified exact native architecture/full geometry/actual clocks and distinct identity. Selected actual ordered RSP3,020 includes2,979 retained recipes +41 support,94 existing aliases and28 libraries. Actual x86 geometry 94,556,131 bytes/281,701 sections/1,150,697 symbol record slots/949,153 relocations; x64 156,814,166/555,439/2,060,988/1,329,656. Stock outer exit0 exact expected unique name-set changes; both strict script exit1/LINK1120 with no game image. Unique unresolved unchanged122,876 x86/122,960 x64; unresolved occurrences159,146 to159,145 /159,363 to159,362. Duplicate names601 to600 each, duplicate diagnostic occurrences1,105 to1,104 x86/1,106 to1,105 x64. Exact one LNK2005 row from2820 for the copied `_Object_GetGlobalObjectAddress_00d4b160` (x86)/`Object_GetGlobalObjectAddress_00d4b160` (x64) already defined in2818 and one LNK2001 plain C material name from2820 disappear per ABI; exact canonical2818 LNK2019 and shared existing two-line typed suggestion block remain. All other diagnostic name/occurrence/category maps, fatal unresolved summary unchanged; seven individually paired private referrer-only tokens each ABI with exact unchanged owner/body/relocation graph (two1060, four2333, one selected Havok support object), no other raw row difference. All three startup artifacts unchanged byte-exact with full actual selected depth-six replay (x86 7,148 visited/2,098 stops/1,458 unique unresolved names; x64 13,536/2,095/1,459). Actual strict report SHA-256 x86 `92402f8f12d3c9aeea4744a776ab85be6a09840704a62ddc661f42b91f02f861` / x64 `0a1d43df25d3ac9ebe6fc8892754fe09290a2869aae708a83a1a70431df42054`; stock summary/terminal1571 bytes SHA-256 `0da08bff04b62610b00703bb1bd410268d17ee8d94f0edd8ebf3fdde40ce90fc`, ordinary coordination released. No game image, getter runtime, inferred material/storage/layout behavior, forced link or diagnostic replacement.

**Next isolated ownership lane.** HeightFieldAgent wrapper ownership remains separate: prove each original and native retained edge/owner first, preserve any unique provider in those variants, no physics/runtime or storage alias inference. Continue bounded reviewed existing providers, leave VATS table/action domain/QEndian flag and broader pathfinding array/producer/scratch/dtor/ownership and held HRESULT calls independent. Earlier surviving historical evidence unchanged and missing historical coordination-record custody remains incomplete. No installed game/save changes or push; published main/Portboard stay at last verified public `0e6a80a3` until separate publication authorization.


### Dec 24, 2026 - Copied native HeightField wrapper ownership (local; 2053/2054/2055)

**Original calls and native owner boundaries.** Compare against accepted `o24run` (source `55269bd0`, docs `126ac55c`). Independent authenticated original PE32 backup SHA-256 `b00a0cb84e6445ece5d344a0f08a33439bcbb0ae517a5c719bbc665f9ffe4dbc`, 16/16 image probes. Original D32030 is36 bytes `8b4424148b4c24108b54240c508b44240c518b4c240c525051e8e2fcffff83c414c21400`, five original stack DWORD arguments forwarded unchanged, direct call D32049 to D31D30, caller cleans0x14 then stdcall RET0x14. D32150 is31 bytes `8b4424108b4c240c8b542408508b442408515250e867f6ffff83c410c21000`, four original stack DWORD arguments forwarded unchanged, direct call D32164 to D317D0, caller cleans0x10 then stdcall RET0x10. Sole original manifest owner2053 for both wrapper addresses. Native previously selected three strong definitions of each exact C wrapper name, no selected caller to the wrapper names themselves; 2053/2054/2055 linearCast sec35/19/24 slot121/49/63, getPenetrations sec34/18/23 slot123/51/65, both architectures. Actual identical x86 each35/31 bytes with one cdecl REL32 call zero addend at+24/+20, original argument-forwarding and callee-pop widths, body SHA-256 `06e7586d40cd02fd505101a40f23c54011e6ecc3b4331c2b6a6be17fe979b28b` / `aaa19adeb2994658bb58a88578ad62120faa96c0e990f003407a2e99f8c350ca`. Actual native x64 each65/55 bytes, four full-width register arguments and when applicable fifth stack argument forwarded through the actual native frame, one zero-addend REL32+55/+45, body SHA-256 `735b921bff13bec54a84f233ca4a1a7a2994df77b78d182eca294724728a6e14` / `05c1179fab6e6167fa18f88becfb310a4f169c4df82c43c10010fdbf41ebf472`. Each x64 wrapper root owns only its exact associated .xdata/.pdata and local begin label, no retained external/local/weak/associated/SafeSEH dependency into copied closure.

D31D30 genuine plain C ProcessSphereQueries definition in2054 must remain; actual sec17 slot48 prior to section/symbol reindex, sole selected strong definition, five actual C physical reference sites before and three after (2053 sec13+250/+281 and sec35+24 x86; sec13+363/+410 and sec35+55 x64). D317D0 is separate C++ int-signature owner2053 slot124/sec26 `?hkpHeightFieldAgent_staticGetPenetrations@@YAXHHHPAX@Z` or x64 `?hkpHeightFieldAgent_staticGetPenetrations@@YAXHHHPEAX@Z`, one actual distinct retained direct edge sec27+40/+66; plain C `_hkpHeightFieldAgent_staticGetPenetrations` / `hkpHeightFieldAgent_staticGetPenetrations` remains unresolved from canonical2053 getPenetrations. No C/C++ alias, signature rewrite, pointer truncation fix, scratch/allocator/lifetime or physics/runtime qualification. Other no-argument spellings and differently decorated member shapes in2810 stay held (same actual three physical held alternate method references per ABI), all unchanged.

**Narrow native source scope.** Separate source-only local commit `109988336de2a743c9b816ae46e391692c584aa9` (parent `126ac55c`), sole native emitter `tools/x64_sources.py` blob `8c0c0c6402de24d75004a63f8934ea193c4cf65e`, exact3,819-byte diff SHA-256 `21b592e5c226a8b46a3547eba20f06b6d4f340a1ac534e558440b1fb782a7db4`. Only four copied six-line native definitions in `hkpheightfieldagent_gs_ehsc_nogs_noehsc_variant.cpp` (2054) and `hkpheightfieldagent_rtm_variant.cpp` (2055), exact original marker/body245 bytes SHA-256 `e2a6def4a6f603029189e5d27b5dd7f673a88b70253ac6c50106a3edb4992f07` and233 bytes `283901578b330eecf43b5de0b996428cff31f6b775185cd82916cfdd979a3327`, line-preserving six-newline omission for each. Hash-fenced matching raw LF2054 `fbe4f49ba828e6cdf64e3f0dbae5962047c6a56ea803db8ad46b8eb9ee01d214`,2055 `62fa223f094c0447a64a4f6c98e09febffffb3907965d5bea8443bea85b5c000`; preserve preceding plain cdecl externs, neighboring declarations, all other raw matching/catalog/header and emitted code, canonical2053 unchanged. Genuine2054 ProcessSphereQueries emitted full D31D30 source span3470 LF bytes SHA-256 `718cd903d9e17d9f9e97c5d828cbcc6399da27e04157c5ddc015670dafe4f28f` unchanged. 7,082 tracked paths,14,164 disjoint tracked identities,21 protected accepted evidence pins,32 source refusal controls; actual6,840 source/header files each only the two intended native paths changed, 2054 raw17257 bytes SHA-256 `f1665efb08f6146a57041bffd317f278bfacf729cb6db688a392f251573cf028` / LF `9399de612b165be2e8a07b3720ba3959b751f950d2f08651b9b1d8e92f335482`,2055 raw19881 `4a13eebea85198e9e68a8cd97b1407ca4460ff09cf40a5347b21f894a8cd327a` / LF `5e50cc755ad60da513f6a0043df59747de9560066ca52f4ca19e406fbf3838f4` both ABI. Frozen pre scope31497 SHA-256 `52275d36217144c05042fa81fb9415c3ea20cbe2cc95a572cb6491750420715d`, exact six original whole reconstructions/forecasts COFF pre29957 `190ec1e9a83ce54c124ebbbdcb95d6dd8a039bf243b39ff48fa1ac9c1bb49c6d`,50 deliberate COFF refusals, independent exact replay both.

**Native copied closures and retained provider.** x86 copied 2054 only sec18/19 removed,25 to23 sections,94 to87 symbol slots,1296 to1178 long string bytes,9149 to8709 actual SHA-256 `7b5b39e2e8fc7b6e3f71a34448d256c4848c82f9c254d2b431ac7387104f1bca`;2055 only sec23/24 removed,28 to26 sections,99 to91 slots,1551 to1391 long bytes,9205 to8703 `903fd3fe30396e8d5f8d8ddc38badd146ab32a056e23ee8686e7a9dd6c75cb8f`. Only copied root anchors/aux, strong wrapper primaries, exclusively dead plain C externals and their two code call relocations removed in each. The 2054 genuine ProcessSphereQueries is not a removed external. x64 2054 remove only18/19 and associated23/24/25/26;55 to49 sections,194 to173 slots,2929 to2656 string bytes,15958 to14737 actual `ed5c5b1f36e7bdb642288bfc7e6461a7422be1068b2e10a399fa85426e1b280d`;2055 remove only23/24 and32/33/34/35,62 to56 sections,215 to193 slots,3698 to3384 string bytes,16820 to15538 `ec0fb8624979d6b6c02f85dbfa95a7f160891a66521781019caa18d1394f8fe7`. Each x64 removed closure includes two own code call edges and six own .pdata ADDR32NB edges, local begin/end size addend0x41/0x37 and own unwind edge, respective .xdata bytes `0118010018620000` and `0118010018420000`, .pdata bytes `000000004100000000000000` and `000000003700000000000000`. All retained symbols/aux/weak/associations, exact per-section checksums and away-from-scope floats evidence unchanged (retained scalar MOVSS actual witnesses and original float markers, all three objects have no SafeSEH table). Canonical2053 whole unchanged except exact new compiler timestamp/S_OBJNAME/checksum; current x86 14258 bytes `282c2279fa2e8a5c88b884c6633f0f421820caf992d0a763ea9e715455d1b151`, x64 25163 `739f59c569379fff39e2e0bac17fe0e2b4132984fa0c170205d805185aeba310`;2055 complete conservative actual both matched first.

The first frozen whole raw actual receipt32098 bytes SHA-256 `fc336c67277162eb50b8cba824bf2d02f8776543495ea4a91edbd792804781f0` stopped with HOLD, preserved false; both 2054 lengths exact but other retained local static name fields changed. Exact observed differences: five inline primaries slots9–13 per architecture, 10 differing bytes each ABI, numeric ordinal -13. x86 `$SG6089/6090/6092/6093/6095` to `$SG6076/6077/6079/6080/6082`, x64 `$SG5686/5687/5689/5690/5692` to `$SG5673/5674/5676/5677/5679`. Each exact retained storage3/type0 and value0/16/32/48/64 in unchanged read-only sec3 67-byte monitor payload SHA-256 `863905edd98a542183c6cef37c90ef42cabfd2e6acb7a724dfb6c951c8d2a86f` (LtHeightField, StClosestPoints, StGetSpheres, StCastSpheres, lt and original padding). One exact incoming unchanged native code edge each, no weak or embedded name use, exact zero addends, x86 DIR32 kind6 at96/109/212/957/1377 independently decoded two MOV immediates and three PUSH imm32, x64 REL32 kind4 at102/117/271/1079/1550 five LEA full native pointer-width RIP displacement fields. All other record bytes, complete long string table, section data, aux records, relocation fields, headers, and raw bodies already exactly matched the first prediction; patch only these ten individually sealed actual symbol-name fields in an in-memory whole-byte equation, no broad label or metadata waiver.

Genuine ProcessSphereQueries2054 exact actual root sec17, old strong slot48/current44, x86 complete1420 bytes SHA-256 `52cfe1a32cbb3ee2ef9674c47b9ef4c8d144efe758748663c59d6c200851ea18`, x64 complete1589 `0df661598065150419b0ed9c659184acbcff95c7d0e9b8026f11b73d6fe103dd`; all26 retained code relocation fields and typed owners exact under reindex, full actual decode of unchanged providers. Its independent x86 original .voltbl20 currently18 raw `23007b05`; x64 original child sec20/21/22 now18/19/20 retained .xdata raw `192f04001d017100167015600000000070030000` and ADDR32NB+12 to __GSHandlerCheck, .pdata `000000003506000000000000` relocs to own local begin/end and own unwind, .voltbl `27001b06`. All original provider association parents and retained bytes intact, no dropped provider/GS/volatile metadata or invented behavior. Actual sealed observation packet16195 SHA-256 `fdb03ed63fd7a150ea3e0555a021980e5a07b962adc17e89950024eacfc2d513`, independent precise script8479 `fe35a86e262275d43a5c4328325ce2e413b55dd0cca520e733f4e546ba2d31c4`, full actual comparison exact all six target whole objects and six additional whole neighbor/held alternate2810 controls.

**Separate pure proof failures preserved.** No native rerun or source edits after approved build. Actual-only V1 stopped comparing exact Windows serialized CRLF observation bytes against constructed LF (empty stdout and stderr1016 SHA-256 `71e9a054af2df33571337888f201e9354e500a94c2a76a63187b65fb5a79f012`); direct exact 15443 LF bytes plus752 CR characters reconstruct sealed16195 bytes exactly, same complete parsed observation. V2 corrected only exact Windows CRLF serialization and added prior failure pins, then stopped on integer-key numeric sort versus JSON-loaded string-key lexical sort of per-arm conservative object record data (empty stdout/stderr782 SHA-256 `d0e3f820ba953acb72ce51ece08fb642c1ca4763dae7af25ae2269ba031b9ece`). Demonstrated complete original first HOLD raw32098 bytes reconstruct exactly with original numeric-key/CRLF serialization, no data tolerance. V3 only requires exact entire original frozen first receipt bytes and added V2 failure pins; exact reverse restores V2. Actual-only V3 script4422 bytes SHA-256 `66dae8e626e6df15222871594b51df5c15a20c23ddc9a59d036aada79cd63251`, complete125340 receipt `a87f402cdb5dfde9ee448df6f103621d3dc7ff4bb54ae6fbac302ebfde5bed41`, independent full byte-identical replay exit0, empty stderr. Original frozen check remains false; no reinterpretation or broadened model.

**Actual ordinary strict diagnostic results.** One unchanged serialized stock comparison against accepted `o24run` (x86 02:19:57 to02:27:08 UTC, x64 then to02:34:26 UTC Dec25), both2,989/2,989 recipes. Per ABI all3,030 actual freshly compiled files incl41 support and ten omitted repeated recipes, paired previous3,030 identities, full geometry and clocks verified; ordered actual RSP3,020 =2,979 retained recipes +41 support,94 existing aliases/28 libs. Actual x86 bytes94,555,189/281,697 sections/1,150,682 record slots/949,149 relocs, x64 156,811,663/555,427/2,060,945/1,329,640. Complete selected family primaries and edges including held variants/own unwind x8620 to13/15 to11, x6438 to23/24 to16, all retained exact native section/primary/operand mapping. Stock outer exit0 exact unique name-set delta, both strict script exit1/LINK1120, no game image. Unique unresolved unchanged122,876 x86/122,960 x64; diagnostic occurrences159,145 to159,143 /159,362 to159,360. Duplicate names600 to598 each, duplicate rows1,104 to1,100 x86 /1,105 to1,101 x64. Exact four copied LNK2005 rows (two variants each names `_hkpHeightFieldAgent_linearCast@20` / `_hkpHeightFieldAgent_getPenetrations@16` or undecorated x64) and two copied C staticGetPenetrations LNK2001 rows removed each ABI. Canonical2053 plain C LNK2019 and its existing shared two-line C++ int suggestion block remain, only those six rows disappear; actual seven individually paired private caller-only name tokens per ABI on unchanged exact owner/function code/ref graph (two1060, four2333, one selected Havok support), fatal summary and all other categories/maps unchanged. Three startup artifacts byte-exact and actual complete selected depth-six replay (x86 7,148 visited/2,098 stops/1,458 unique unresolved names, x64 13,536/2,095/1,459). Actual reports SHA-256 x86 `15e830c4166e0548adae2490ec4500a4b768d22c2ccb256c4d875a5ea59db797` / x64 `c2f9e159b103eb7ca14f356ebc6404814e20f4e0ad0661750551b96375e80cc5`; stock summary/terminal1662 bytes `e216ecee01a19a65428dd81f4a422c52d4beacc1072d06d5a1ea6a3eac0823fa`, ordinary coordination released.

**Remaining independent holds.** This packet verifies native copied-owner reconciliation only, not valid runtime of the wrappers, existing pointer-truncating paths, scratch memory/allocator/lifetime/physics or full game behavior. Native C unresolved vs C++ int and alternate2810 member variants remain distinct, no automatic ABI mapping. Continue bounded reviewed existing providers, with QEndian backing/VATS table and action-domain ownership, pathfinding array/producer/scratch/dtor and held overloads unchanged. No new storage, replacement implementation, stubs/force, installed game or saves changed. Earlier surviving historical evidence unchanged and missing historical coordination-record custody remains incomplete. No push; published main and Portboard stay last verified public `0e6a80a3` until separately approved.

### Dec 25, 2026 - Verified local upstream naming/catalog integration (q24)

**Bounded merge scope and custody.** Ordinary two-parent local merge 0398179cdf40c60801e3f3b4f79c50d8edebff43 (accepted first parent 896c145de2af567fb23f875f47d3b554bf8a1c1a, exact upstream main second parent 9b5571ae87237612ecf9f84b9de5b4f12fe0d106, tree ea4f96c0c2e15f0724e39699094082e1c85804a7). Upstream previous merge base 3cbfabe4a0a56b8ca9ef1bd27999be712988df9a, new upstream tree eebf7d52a46776a7c40d5ab1223e3af1bab23f97, four intervening commits. PR15 historical matching CI passed with its historical compiler/Wine, not modern native qualification. Fresh isolated ordinary no-commit merge had exactly one conflict, src/fallout/misc/saveload/bgssaveformbuffer.cpp: stage1 0b164ae9443d2390473d3f078b6c4d69fed2962f, stage2 3a3b622bf249330b48add24b84789524138fee78, stage3 3b27e0497c35debda27c9f29d07fd0f1ab64b6bd. Incoming change was an old descriptive comment incompatible with the already adopted canonical GetSize/GetOverhead implementation and comment. Retained accepted stage2 exactly, including its comment and code; no additional save-buffer or save/runtime change. Original conflict status, unmerged blobs and conflict text retained; exact staged first-parent diff19,306 bytes SHA-256 f577d244aa6ad5cb48a63bbf0b7471f86beb750298a24e30fe5315b6952e93d3. Twelve staged paths, all other raw sources/header/native emitter/stock runner unchanged; all7,082 tracked paths/14,164 disjoint physical tracked identities checked. Prior accepted p24 preserved; only independently reviewed staged tree merged after completed actual proof. No push.

**Catalog and source projection.** Exactly12 ordered symbol-key migrations at7 original addresses: recipe499 SetEnabled at0x007D7BD0 (2 keys),846 SetAt at0x006C6920 (4),1017 Scale at0x005321D0 (1),1277 SetTransformData at0x00A3F930 (1),1434 NiPoint2_LoadBinary at0x00A67AA0 (1),1599 Reallocate at0x00C1BEB0 (2),1622 AddFirstEmpty at0x00C1F360 (1). All recipe/function records, flags, addresses, sizes, order and other manifest fields unchanged (2,989 recipes,2,979 distinct paths,68,667 function entries/68,657 distinct original function addresses,259,617 symbol keys). Current canonical return-reference NiColorA operator, TransformDataAssignment provider, distinct NiPoint2 reader, FloatSetOperations::Reallocate remain separate; the new labels do not prove equivalent ABI/provider. Existing native projection omits the ObsMap call (the raw alias declaration rename survives); no new native alias or provider. Actual6,840 generated source/header files per architecture differ in exactly11 reviewed source paths (abstractheap, actor, listbox, startmenu, main, bgssaveloadhistory, bgsexplosion, navmeshobstaclemanager, nigeometrydata, nipsysmeshemitter, staging blk_007c0000_od). Selected StartMenu recipe498 and duplicate compiled but omitted499 both verified; manifest key migration names499, not an additional selected caller. Three catalog-only recipe controls1017/1277/1599 and all other generated paths unchanged. Exact prior/new raw source-tree SHA-256 x86 74fada6c45d55ba374da6c0987ae0ba8140826b0fce38cd534396d54fc5dd358 / 7053fe7476df31cfb80be9469134b738c77e95fbb3315aa38e195947ca80417c, x64 8ad0db4f9dd5ea91aed6c9979c0b5928625be8ab193d1eb922a2dd752853750b / 2222db460b319d700cc0f20a305c35a1d2f611aacfea251676070c46c2c1ff42. Full LF maps checked against frozen projections; no underlying pathfinding/other ABI, data ownership, or save behavior claimed.

**Exact unresolved-name substitutions (seven/ABI, no resolution).** All selected old/new external primaries remain undefined, one direct zero-addend REL32 call each (x86 kind20, x64 kind4), same incoming section, slot, complete caller body and signature shape; no alias or new definition in selected inputs. Seven corresponding old and new raw LNK2019 rows independently checked, no suggestion block for these rows. Raw decorations below are exact separate link inventories, not aliases:

- **x86:** recipe498 `?FUN_007d7bd0@LBInt@fnv_007ce9b0@@QAEXH@Z` to `?SetEnabled@LBInt@fnv_007ce9b0@@QAEXH@Z` (slot1299, sec212+472); recipe498 `?FUN_007d7bd0@ListBox4bc0@@QAEX_N@Z` to `?SetEnabled@ListBox4bc0@@QAEX_N@Z` (slot1634, sec238+69); recipe846 `?FUN_006c6920@Map6920@fnv_006c4fb0@@QAEXIV?$NiPointer@VObstacleData@@@@@Z` to `?SetAt@Map6920@fnv_006c4fb0@@QAEXIV?$NiPointer@VObstacleData@@@@@Z` (slot785, sec173+351); recipe846 `?FUN_006c6920@HolderMap_c1190@@QAEXIV?$NiPointer@UHolder_c1190@@@@@Z` to `?SetAt@HolderMap_c1190@@QAEXIV?$NiPointer@UHolder_c1190@@@@@Z` (slot937, sec200+216); recipe846 `?FUN_006c6920@M110@fnv_006c5190@@QAEXHV?$NiPointer@UElemX@fnv_006c5190@@@@@Z` to `?SetAt@M110@fnv_006c5190@@QAEXHV?$NiPointer@UElemX@fnv_006c5190@@@@@Z` (slot1125, sec169+641); recipe1434 `?FUN_00a67aa0@fnv_00a67ea0@@YAXAAUNiStream@@PAXH@Z` to `?NiPoint2_LoadBinary@fnv_00a67ea0@@YAXAAUNiStream@@PAXH@Z` (slot334, sec78+2071); recipe1622 `?FUN_00c1f360@NiSkinSlot790@@QAEXPAPAVNiGeometry@@@Z` to `?AddFirstEmpty@NiSkinSlot790@@QAEXPAPAVNiGeometry@@@Z` (slot314, sec57+54).
- **x64:** recipe498 `?FUN_007d7bd0@LBInt@fnv_007ce9b0@@QEAAXH@Z` to `?SetEnabled@LBInt@fnv_007ce9b0@@QEAAXH@Z` (slot1289, sec207+688); recipe498 `?FUN_007d7bd0@ListBox4bc0@@QEAAX_N@Z` to `?SetEnabled@ListBox4bc0@@QEAAX_N@Z` (slot1624, sec233+99); recipe846 `?FUN_006c6920@Map6920@fnv_006c4fb0@@QEAAXIV?$NiPointer@VObstacleData@@@@@Z` to `?SetAt@Map6920@fnv_006c4fb0@@QEAAXIV?$NiPointer@VObstacleData@@@@@Z` (slot847, sec189+455); recipe846 `?FUN_006c6920@HolderMap_c1190@@QEAAXIV?$NiPointer@UHolder_c1190@@@@@Z` to `?SetAt@HolderMap_c1190@@QEAAXIV?$NiPointer@UHolder_c1190@@@@@Z` (slot999, sec219+254); recipe846 `?FUN_006c6920@M110@fnv_006c5190@@QEAAXHV?$NiPointer@UElemX@fnv_006c5190@@@@@Z` to `?SetAt@M110@fnv_006c5190@@QEAAXHV?$NiPointer@UElemX@fnv_006c5190@@@@@Z` (slot1187, sec180+753); recipe1434 `?FUN_00a67aa0@fnv_00a67ea0@@YAXAEAUNiStream@@PEAXH@Z` to `?NiPoint2_LoadBinary@fnv_00a67ea0@@YAXAEAUNiStream@@PEAXH@Z` (slot332, sec76+3070); recipe1622 `?FUN_00c1f360@NiSkinSlot790@@QEAAXPEAPEAVNiGeometry@@@Z` to `?AddFirstEmpty@NiSkinSlot790@@QEAAXPEAPEAVNiGeometry@@@Z` (slot307, sec55+76).

**Proof custody.** Original COFF forecast31565 bytes SHA-256 13fa2a4950fa03b99eb26b53e0457e23a3a3d497f410a0b1dd8827955829df0a, all30 whole affected models (15/ABI including omitted499) and180 mutation refusals. Frozen scope verifier18523 3439b1a4260037a1d35a25ea8e4742ddc07d14ebfffc7b08d14cb0930461f45c first interrupted by host transport, original output/error pair empty and no completion inferred; after read-only custody verification a single separately authorized exact invocation succeeded, distinct resumed receipt55002 7936073d0bfae04d1fb6514652a4de02b92ddbc0b4f008b71d8e398dc1825af1, stderr empty. Frozen full prospective verifier19081 3031d85a7090310a62347de7adbbfb6e906892b386e99bb5187e5fa14088799a, pure receipt11074 739584f14bbc9d35b437a711a6089f291ec4e1a97df3ab96ed2f3ab95859d196,22 strict-row refusal controls/ABI. Resource gate initially held without starting native work; resumed only in restored previously observed ordinary build envelope. One ordinary six-job serialized comparison against p24; no rebuild or retry. First frozen post stopped on exact three-value tuple versus list type comparison (empty JSON and1990-byte stderr SHA-256 6dc2042e6e3bc5c2121b37ad170c378d22eecb0926fe788d3ba240afc18e0ddb); V2 19088 704a5a7739f4875ddbccc731aa07fa1a3c32fdb1e4ade958bcbf59c695666252 changes only exact tuple equality. V2 actual conservative raw HOLD28211 d772d5ab15bc85d7cebbb2d533182c05939e93731d7ced12faec8a3a2cffa510 (stderr empty) matched28/30 affected whole images; only main.cpp577 both architectures differed at precisely private compiler-generated names. V2 remains false and entire original raw receipt independently reconstructed byte-exact, not reclassified as pass.

**Precise actual private-name attribution (577 and847).** Main.cpp577 changed only the upstream comment FindIndexedValue naming. Existing anonymous-namespace NiPointer<NiRefObject> backgroundSceneReference and its reader scope (366 LF bytes SHA-256 0f31f9753cabd7787def1cd5451e8d433f599161462194254f8fd7dd40046fd7) remain exact. x86 private names ?A0x6582432a to ?A0x1b5af36b in slots2260/2261/2906/2957,28 raw differing bytes, five exact incoming operand fields; x64 ?A0xfc763fff to ?A0x82ae8fbe in slots2328/2329/4127/4130/4133/4136/4491/4539,56 raw differing bytes, eleven exact incoming operand fields. Same static primary records/long-string offsets, all payload/relocs, native BSS extents56/104, final pointer offsets52/96 width4/8, exact initializer/dtor/reader and own CRT/associated x64 unwind/code ranges36/22. Every changed byte individually reconstructed at exact recorded names; no weak/alias/SafeSEH or cross-selected name use. Actual whole577 x86282426 SHA-256 0322f0eb373db57d45b03482f277ea2989f2361554a1cdb3dfc473881f5b531c, x64390509 58aaecffb18e73d784a0bc867071fb52f4a8bbc4c2471f699cc136f62d343c40. Native private storage/compiler-name evidence only, not original storage equivalence.

Actual-only V3 draft13427 68464ec97b66efc2631fa945526b57707806a3268edb5839e50d1aa88bd2f9b1 not executed. V4 13445 56a0b770f16e87d5d8723c6ee6f8558ee6073ac258c0abb99bc0a0025f95c159 narrows uniqueness to exact delimited long entries (not suffix of unwind/pdata name), exact577 both pass, but conservative neighboring object847 comparison stopped (empty stdout,1970-byte stderr 05c3d6d9f9e2c86524d49892cfeccf217998944cd0c2a785db4d2bef72089d46); preserve failure,18/20 neighboring whole controls otherwise exact. Subsequent bounded read-only exact attribution of847, not mask. Generated navmeshobstaclemanager_h_unit.cpp (37 bytes 0b7d2b0bf36ec53457a8f91ffd38f4b0b4b9cf5e6962eccd8195d91f249a4f7e) and fnv_native_obstacles.inl (11788 bytes fe5889370f951970b5e80db7377d9e6105ecb35deb2366288c811c3bd7cfe15c) byte-identical in prior/current x86/x64. Existing anonymous-namespace SetMesh, Body, RemovalListener and two Register listener instantiations, their generated templates, RTTI and associated metadata have exactly31/69 changed private storage3 long-name records (60/136 exact token occurrences),50/108 incoming relocation fields with exact kinds/addends and same owner slots,46/84 relevant sections. Only other changes beyond ordinary object path/clock are a private RTTI type-descriptor spelling in .data$rs sec1039/2229 (seven payload characters per ABI) and its derived CRC4/digest8; unchanged code bytes, layout, relocation, unwind, vtable and other retained graph. x86 tokens ?A0x0983fbaf to ?A0x1999d89e,439 exact differing bytes, full373490-byte actual SHA-256 e4319a73834f776d235d92d3e9a5719b063d8754ffea0cb046e96ebd06108736; x64 ?A0x101144a4 to ?A0x000b6795,971 exact differing bytes, full785716 b0d2d47ab503b220d4f94b28405240cb5216769a1ea33dfdbceedd0d07e6ea8a. RTTI payload SHA changes x86 231ae167f0a2df9f60e9b8f1526c251d5127ec7a3be572048dbb0b1577ce9c3a to a8474a403c266054ddf02d8ea7535d3d2e7644a3a6305f7e43c3309baafcf259, x64 a57854d097d619f7993bd167664d564747007590197e1fc62013f19cb74f10f9 to e211cedb5a049d99a410077c05c15a6c6674a23f37e27bddd0596728256b7c11. Full selected3020/ABI old/current private-token census no other matching object or weak, SafeSEH, explicit alias or directive; all54 unrelated x86 SafeSEH entries preserved. Precise read-only847 script draft11240 38bc73a2f326b0e6ca34524855d48f075315cdd23f5eba19febd07c0068051ce unexecuted; V2 11850 9d45a46646a9a25cdb9d981d4336b2afd5e4338d794a4dcffea8ce0755f1d6e0 explicitly also includes two exact observed local Register template names and their own x64 unwind/pdata. Actual observation379229 bytes SHA-256 e814e1a2b37f6a0bd13041a85a1c4e8e869d237416eddc100be9ea003d477b60, exact replay exit0 stderr empty. No general compiler name normalization.

**Private RTTI limitation, explicitly retained.** Independent historical ordinary unrelated o24 to p24 control had the same unchanged generated h-unit/include in o24, p24 and q24 and exactly the same 31/69 symbol slots,60/136 long-name token groups and same private RTTI descriptor/checksum mechanism. Independent whole equation in that already accepted unrelated comparison: x86 ?A0x23c73ee1 to ?A0x0983fbaf, eight payload characters / 500 raw differing bytes; x64 ?A0x3a5581ea to ?A0x101144a4, eight payload characters / 1,108 raw differing bytes. Actual evidence of isolated-build/path-dependent private compiler output, not a q24 architecture or source behavior edit. Current exact source contains five static typeid uses (TES/Tile classes), actual selected graph zero direct __RTtypeid, __std_type_info_name or type_info::name/raw_name references; dynamic cast edges exist, no RemovalListener/hkpEntityListener name-observing consumer surfaced in reviewed selected inputs. **This does not establish stable private type-name or runtime equivalence.** Existing anonymous RemovalListener is owned by State::removal and its hkpEntityListener base pointer escapes via TrackObstacle/Register into shared entity m_extendedListeners->m_entityListeners. An indirect or future runtime observer could read path-dependent RTTI text through that object; explicitly a changed compiler-generated type-name payload, not a byte-identical descriptor. Accept only bounded static upstream rename merge, not proof of complete game, RTTI textual stability, pathfinding, allocator, object lifecycle, or other runtime safety.

**Actual strict link and verification.** Ordinary stock outer exit0, summary/terminal3468 bytes SHA-256 ab4e5fa171dbafc8e45e7db0a0cb9d9b9b419a6b5b11dc99c85124861aa4b501 (Dec25 x86 03:45:16 to03:51:59 UTC then x64 to03:58:53 UTC). Each2,989/2,989 compiled; link script exit1, strict LINK1120/no game image, not successful game link. Actual full V5 script3915 SHA-256 affc71f547b45b9a937fc95fd8208e8dcac030a24ec58a133c50426ab0aa9689, complete607962 b0ba5de64766fb50939e0fac48ba292751197b84789ef45c8462b9338658a5cd, actual terminal0 stderr empty and byte-identical independent read-only replay, all prior failure/draft/observation pins preserved. All15 affected and10 neighbor controls per ABI including separately exact577/847 reconstructions, full3,030 old/3,030 fresh compiled recipe/support files per ABI identities/clocks/geometry, ordered selected3,020 inputs (2,979 retained recipe +41 support,10 omitted including499),94 existing aliases/28 libs. New total x86 bytes94,555,168 /281,697 sections /1,150,682 record slots /949,149 relocs, x64 156,811,642 /555,427 /2,060,945 /1,329,640, exactly21 bytes smaller each across entire compiled roster, all other total geometry identical. All seven old LNK2019 rows substituted by exact seven new unresolved LNK2019 rows per ABI, none resolved; all other raw map entries/counts and LINK categories unchanged except seven individually attributed ordinary private caller-name row pairs (two1060, four2333, one selected Havok support); fatal summary and all three startup artifacts byte exact, actual selected depth-six replay (x86 7,148 visited/2,098 stops/1,458 unique unresolved names; x64 13,536/2,095/1,459). x86 **122,876 unique unresolved/159,143 occurrences/598 duplicate names/1,100 duplicate rows**, x64 **122,960/159,360/598/1,101** unchanged from p24. Strict report SHA-256 x86 83263f2a72ea527e200368393c97d9351140d43570c0237fb630831f51f7b984, x64 21ecf8cacb29e9bbd179097eaf63e1c3deedc172419ee1dc6a2ecc81b0c1387b. Ordinary guard released. Separate local merge and append-only docs, no push. Existing missing-data, ABI/ownership and engine/runtime holds unchanged. Older incomplete historical coordination-record custody not reconstructed.

## 2026-12-25: native monitor thread-height arithmetic duplicate ownership (r24)

**Original address and bounded ownership only.** Authenticated original PE backup SHA-256 b00a0cb84e6445ece5d344a0f08a33439bcbb0ae517a5c719bbc665f9ffe4dbc with all16 prior image probes. Catalog owner recipe1796, E0C2C0, 23 bytes 8b44240499f77c24082b44241099f77c240c2b442414c3. Independently decoded two signed 32-bit IDIV operations and intervening subtractions, first five stack DWORD arguments used as (arg1 / arg2 - arg4) / arg3 - arg5, sixth formal argument of the existing native signature unused, EAX scalar result and plain RET. Ownership of existing body only, no signed arithmetic domain proof: no divide-by-zero, signed overflow/quotient-exception, out-of-domain or production/runtime qualification. No new arithmetic implementation or signature edit. Exact same decorated native strong name on both architectures, ?hkMonitorStreamAnalyzer_ThreadDrawInput_computePerThreadHeightToFit@@YAHHHHHHH@Z, int __cdecl(int,int,int,int,int,int).

**Exact source scope.** Local source-only commit 9dc8670ca9f438de85acfe2078a0803094830228, parent accepted q24 docs f551031693b794acb4d4ecb8a49e25d3b660bb80; sole emitter tools/x64_sources.py blob e698bd38c2353132f6450ec4130019ab436ea4cb, exact ordinary diff2869 bytes SHA-256 d24a7f70dccd0b0784712e751a5f61902ad4c9cc032900dba9df1086b766cd53. Only two native copied definition spans in recipes1797 hkmonitorstreamanalyzer_ehsc_noehsc_full_variant.cpp and1798 hkmonitorstreamanalyzer_ehsc_noehsc_variant.cpp (src/havok/common/base/monitor/monitorstreamanalyzer/). Retain canonical1796 hkmonitorstreamanalyzer.cpp, earlier GetSelf omission, every other definition/declaration, original matching/raw files/catalog. Each final emitted anchor/body275 LF bytes/6 lines SHA-256 6befad5ede138e0b3ede8a59228e24ce33706d5f3f79d6a205212e4c1ff58cb2 replaced with exactly six LF, no line count shift; exact full emitted-unit LF pins, unique anchor/body and surrounding context checks, no general matching-name suppression. Raw LF source pins1796 8417dcb006ae47ba109817aacedab021fa41ed54e7538dd14944afae1114a530;1797 73428bfdb0df4d0b3a469e08555e590b593b11975700c540d8f7e715af06865e;1798 a0a9265003734fbdb037f6fee632366ffb482871c3fdb8ecbf40013c0d03ce33. Old emitted LF identical per ABI 1796 572d0eba36c4959209126c0383f7a430f2c9220c4d760b70aa59ede2cf304253 /1797 adc6c8c2506e01d853cfe84f137d3fe375b6f2c720e80a971f9f78e6270d8dc4 /1798 d9461fb7817216d9e7ba666f99be45cbfde951afbee0ff198784594f47c3f6b7. New copied-unit LF b9be909410fa38f854cdc79026196ed72b0e69f065315a9ee968005a6cfcc445 and 0de026fefedd60f405d32958092167736b0cc99715f593fc2526889c19178326; owner unchanged. No other generated-file byte change across all6,840 per ABI.

**Preparation refusal, preserved.** First draft prematurely placed the new full-final-source guard directly after the existing GetSelf transform; intermediate emitted text did not yet equal the final projected source. Exact initial-emitter.diff3087 SHA-256 fb005ad523b10b020fb9a68ecf3574524441acd33b0c4b2bf33eac32d547d12f, initial-emitter.py63409 4bce112200b97ba3cbc1f02dc0eb491f4135f81b9b94c2d2bf90e512d86fee43 and initial-source-refusal.json873 7990fee355390e049275a47c2c2dc1a3fe31f0d8e83f73edf62bd9ca04a23a65 archived. All four copied-unit/ABI draft projections refused prior to native work. Original scope_pre.py13926 040af551a9799387c742e902e1df3607564145ca2428dd103f4846de88f2c17a unexecuted. Reviewed ordering correction only: move new helper invocation to final port_source result just before original return, preserve prior transforms/guard exactly; no widened matching or changed copied span. Actual scope_pre-v2.py14009 ac89419c00b16cad8256335aa7a04c6cb52975530207bfd0d8dbc7b22e3c82f8, receipt11873 0632c12d4997331030b2a57f4d538a734287235d53cded9b2358fbb4b8ab8199, exit0 stderr empty; all7,082 tracked files/14,164 distinct physical IDs across the two checkouts, sole scoped emitter,24 protected input pins,22 source controls. Prior q24 accepted source/output unchanged.

**Actual ownership graph and conservative forecast.** Complete prior selected3,020 inputs per ABI, exact RSP order, three old strong definitions only, no selected name/local-section incoming or outbound target relocations, weak fallback, associative parent/child, directive or SafeSEH root. Native x86 target code22 SHA-256 493a923b72ceac834ecbb2bb7129274f9b3283eaf69c92ca176a3331e2553d01 and x64 target code41 5f0c6819c643201a664a70b0ce1cd1283bad7803716ceeb23204e82124018cf9 equal in all three prior definitions within each ABI. x86 owner/copies primary slots412/410/346, sections108/108/109; x64 slots414/412/340 sections108/108/104. Own code anchor aux selection1 NODUPLICATES, flags0x60501020. No x64 associated unwind on these leaf bodies. Earlier GetSelf suppression and other monitor code/float markers retained. Pure exact conservative coff_model.py12093 SHA-256 f4cf61e07198edd24bd49b679ac6ad7e907fb569d054659f441f87f605e164ac and pre receipt50872 7b301041c7a32d1b627b32a04a96f8f2935a311da10e198d0f250be7d3c72b41 exit0, all old six complete raw reconstructions/forecasts and refusal controls. Copy-only forecast remove one code section, three symbol record slots and one 82-byte long-name entry per copy, no relocations removed; retain all other primaries, section anchors, associations/weak and relocation identities with exact reindex, x86 unrelated two/five/eight SafeSEH entries on owner/copies retained (copy slots reindexed, exact derived CRC/digest), unrelated float code/markers unchanged. Exact expected unique name-set map543 d015818be19b21422d12aa5b2a722f548e8488cde9c6114312f9380bac2246f8 removes only one duplicate name per ABI, no unresolved map delta. Frozen prospective post_full.py17798 9c6bf8d25089b9b0b0a8bc8fd93f47dc47277c1cca30241a31d249c278b406d8 and pre2916 235340ce20532309a1e84ce136a740a23273256aa4d564f09fad133a481d074f, exit0 stderr empty, five raw refusal controls per ABI.

**Actual stock and first exact HOLD, preserved.** Normal ordinary serial stock comparison r24run vs q24run, six jobs, actual stock outer exit0, summary/terminal1656 SHA-256 a9d420e5f3ad2ac20daf309f90378e86fb5b1ccf97778035804c010c7e46f6e9, x86 Dec25 04:29:44.188305 to04:36:38.076746 UTC, then x64 04:36:38.079746 to04:43:27.536599 UTC. Both compiled2,989/2,989, strict-link script exit1 LINK1120/no game image. First frozen actual raw comparator exit1, actual-first-post.json55791 739b277c105314c3fccef39b2e749cce64339e36fd04c24a82d0437101b08cde, stderr empty; both canonical1796 whole models exact, all four copy actual byte images have expected sizes but differ precisely in individually identified inline local symbol-name records. Frozen HOLD remains false, no general waiver or native retry. Separate approved read-only actual-only attribution follows, not retroactive prospective success.

| ABI / copied unit | Old bytes | Actual bytes | Actual SHA-256 |
|---|---:|---:|---|
| x86 1797 | 81,367 | 81,155 | 5294f7c0e995af82a8c3da7ef5006e0bd7bb8068e0513e57e8973ebaca15f957 |
| x86 1798 | 65,102 | 64,890 | f46865c652af25a60bd07daccec2a0327a1079fa4e44d4fd5d101b5f996d9029 |
| x64 1797 | 134,109 | 133,878 | fd414511526b1e4085556de59cee1d52a88b6faef3d62580527667a4030b7ae8 |
| x64 1798 | 110,841 | 110,610 | bac15d48531e96b0e218f719127c36712f0e71cb5ea4f43615a8a92372c02ecc |

**Exact actual-only byte attribution.** 256 individually enumerated local inline $SG name records across four copied images (87 slots9-95 for1797 and41 slots9-49 for1798 each ABI; exact ordinal -8), differing from the frozen predicted images at exactly 163/84 x86 bytes and162/78 x64 bytes, 487 total. Each same record slot/value/section3/type0/storage3, readonly payload whole byte exact; no external/weak/association alias. Readonly section size and complete SHA-256 x86 1797 1776 ffa1eabfa0c9ceb91a28ace2a440af4aa3742a9028cfb829e185fbce877ad7cb /1798 739 9f58c20b49bcbe1092861b2b95c10b8cb5cf5f176b0df05f3f586f8c788d6e5a; x64 1797 1908 9d03f6fd0bbe2e96e99ef1992ab9117cd8bd4e16923736471c54a86d06f55482 /1798 807 adc1ed1a6aef93434caecf4eeb9069e3a31e7af9038aca6efb1091efdb650658. Every specific old/new record, each changed byte offset/value, unchanged readonly value and incoming single code relocation independently pinned with exact addend0, native instruction/operand field, same unmodified referrer code body and function primary. x86 1797 83 PUSH +4 MOV imm32 (DIR32),1798 38 PUSH +3 MOV imm32; x64 1797 87 full-width RIP-relative LEA,1798 41 LEA (REL32); nine/six incoming sections per ABI respectively. No other differences from frozen whole-byte forecast: exact retained code/data/section/header/path/checksum/reloc/anchor/aux/weak/SafeSEH/long-name table. No generalized local-name acceptance. actual_local_observe.py6950 SHA-256 f1184a0f1ab07165e0a7e161e342dc5446c0a1c7d6ccba65306459101f901f5a and sealed actual-local-observations.json259463 8a2aed1cfd30cc9a054870540dd58462fc9677e9ce3d3674e1fba615677e3cf1, exit0 empty stderr. Actual-only post_actual.py3362 SHA-256 541f8270cc10fbf596dd53e4716bed48526b0ffe1b17d7857d1b97cde022cf1a, full actual-full-proof.json385874 35b953841c51412fa86d322d3dd9f2287e43038af46e2725f29e876182e63679, exit0 stderr empty; reconstruct entire original frozen false receipt byte-for-byte, exact sealed observation byte-for-byte, current full actual image each; independent read-only replay all three receipts exact including frozen exit1.

**Complete actual strict and retained closure.** All six target whole equations/12 neighboring whole controls (1794,1795,1799,1800,2539,2544 each ABI), complete old/new6,840 generated files and physical disjointness/clock/geometry of all3,030 old and3,030 freshly compiled recipe/support object files per ABI (including ten omitted recipe objects); exact ordered selected3,020 inputs each (2,979 retained recipe+41 support),94 existing aliases/28 libraries. New aggregate compiled roster x86 94,554,744 bytes/281,695 sections/1,150,676 record slots/949,149 relocs, x64 156,811,180/555,425/2,060,939/1,329,640; exact -424/-462 bytes, -2 sections/-6 slots per ABI, no relocation count change. Only surviving intended canonical native strong definition recipe1796, actual whole owner model exact; no selected references. Actual strict only two exact copied LNK2005 rows removed per ABI, old recipes1797/1798 already defined in1796 (old x86 log lines279/318, x64 278/317). All unresolved raw names/occurrence counts unchanged, no category reassignment; seven individually attributed unchanged-code private caller-name pairs (two1060, four2333, one selected Havok support) as prior, exact fatal summary and all three startup artifacts byte-exact and selected depth-six graph independently replayed x86 7,148 visited/2,098 stops/1,458 unique unresolved names, x64 13,536/2,095/1,459. Both actual strict LINK1120/no image. x86 **122,876 unique unresolved/159,143 occurrences/597 duplicate names/1,098 duplicate rows**; x64 **122,960/159,360/597/1,099**. Strict report SHA-256 x86 c0ab9f8edc0735313e2a59d3b8aea4a3711449d809c6572eecd5d57207e36008, x64 15934e7eb3c891eb6ea98dcb95eb97220560631f0b1fe70df5b5255fc519d19d. Ordinary lock released, previous accepted q24 retained untouched including prior RTTI/name-observation caveat. Ownership-only correction, no engine arithmetic domain/runtime qualification, no whole-object fixture or full game link claim. Separate local source/docs commits; no push or historical missing custody reconstruction.

## 2026-12-25: native solver byte-copy duplicate ownership (s24)

**Original address and distinct signatures.** Authenticated original PE SHA-256 b00a0cb84e6445ece5d344a0f08a33439bcbb0ae517a5c719bbc665f9ffe4dbc,16 prior image probes verified. Original catalog owner recipe2236 at D921C0,13 bytes 8b4424088a088b4424048808c3: one byte loaded from second pointer argument, stored through first pointer argument, returns the first pointer in EAX and plain RET. Existing global C++-decorated cdecl char* Object_ComputeValue_00d921c0(char*, const char*) native definition; no C-linkage conversion or other overload/ABI change. Native exact x86 ?Object_ComputeValue_00d921c0@@YAPADPADPBD@Z, x64 ?Object_ComputeValue_00d921c0@@YAPEADPEADPEBD@Z. No buffer extent, null, overlap/domain/lifetime, whole-object fixture, solver or game runtime claim. Unrelated canonical and variant dependencies remain held.

**Exact source-only scope.** Source commit53175b96c49d36a2e9e8585e8de697777aa1651b, parent accepted r24 docs493f2b32a24f00d34b3a9f6df48ff0a13ea85424, sole tools/x64_sources.py blob6f27ed3c2546e9dba939b06ff79e5b0af0bc296b, ordinary diff2278 SHA-256 8232f5b513396cce5d33c6adb094b3a443e9099d7f978291dddfbf26c3724edb. Only copied global byte-copy definition in native emitted recipe2239 src/havok/physics/constraintsolver/solve/hkpsolver_od_noo2_variant.cpp blanked, final emitted text after earlier scalar helper and all other transforms. Canonical2236 hkpsolver.cpp untouched. Exact marker/body170 LF bytes/seven LF SHA-256 3023e8193b3585975c9a998a583e779ac9f591f8f0da7a0aa56551e5c39d9edc, copied final span at1074 with608-byte tail, exact full source/body/unique marker/neighbor guards, replace exactly with seven LF. Existing matching raw source/header/catalog and line count retained. Raw LF owner04932f2c4be08d322437f99e905cafb62485f1c2dc8782e88165a197e142dd5c and copydf5e0c07503d063e0970a34ae1db59e256238c10bf015c7eb4c4084fb62b0f93, prior full actual emitted LF owner same as its raw LF and copyb76c4aff0fede50fd87c54de044c6f549fdf96b0ee08819bd544f7d5b4fc43b1, new copy252e5c67ab2fed7c50c6aabb8de5ee7548a40c83e39bc6d118aae10f8dc803f8. All prior accepted scalar helper source edits intact. Actual sole changed generated path among6,840 per ABI, held2237/2238 complete generated files unchanged.

**Separate actual same-stem controls (not aliases).** Complete selected3,020 input graph both ABI, exactly two prior native strong global byte-copy definitions only, owner slot19/sec4 and copy slot11/sec3, each unique target primary and section anchor NODUPLICATES COMDAT selection1/flags0x60501020, no inbound name or section edges, no outbound relocs/associated closure/weak fallback/directive/SafeSEH root; native code18 bytes x86 and31 bytes x64, exact same body per ABI including full returned native pointer. Distinct 2237 JSchema static enum-return member, sec44 slot504 x86/501 x64 and20 actual incoming code refs each, separate x64 own unwind348 slot1249/pdata349 slot1252. Distinct 2238 global and ConstraintStepImplementation one-argument enum-return undefined names slots843/1085 x86,840/1082 x64; each six actual refs and one LNK2019 row, not interchangeable with canonical byte-copy or JSchema. Retain both complete held objects, all code and metadata, precise primaries/target/referrer bodies and relocation kinds/addends, both raw LNK2019 rows and both existing overload suggestion lines (canonical char-pointer function and distinct JSchema) verbatim. The suggestions do not prove ABI equivalence or resolution. Old x86 raw log 142948/142986 held unresolved rows and142950/142951 suggestions, old x64 143147/143185 held unresolved and143149/143150 suggestions. No stem in depth-six startup stops. No generic same-stem suppression, no enum storage or return ABI repair.

**Prospective exact controls.** Actual pure scope_pre.py19074 SHA-256 2b59f3143a544fd6f669c7e6f77db5f7246df6bc5aea0862ab0ed669690a6d7c and scope-pre.json309140 5b3ac445951f14b72f623be8fe4aa09e9218455ac6f33099f4b879fbe7a3f5d5, all7,082 tracked files/14,164 distinct physical IDs across isolated source checkouts,27 protected input pins,11 source mutation refusals plus held/owner source controls, exact selected source/strong and held graphs. Independent 12/18 x86/x64 held graph mutation controls. Conservative coff_model.py11645 bf09d995ee8e35018d500ba5c2efeeb2bdebeb6b6c9246edfa71d5e47fca6f14 and coff-pre.json4137 5a2663cf49df7f9363417829314888993319d2b3ca7e456fbc6b4ad5d57116b2,19 refusal controls each ABI and four exact complete target reconstructions with owner retained, one section/three slots/one long-name entry removed in copy only (no relocation count delta). Exact expected map446 SHA-256 4fdb1a9dd19148feafe6b49fc9d24b1d5e0eb6e341370ce07f8a0ceeebe535bf. Frozen post_full.py19155 d1f7151ecf870a45eb21123abac651583ce620edc5198e7dbad6cd192b993e80 pre5498 fa42b44a737b50e5cab1e0af77d84fc67fca13bb4d8f0df5d4da881df7743225, six independently bounded whole control predictions per ABI and exact11 raw row refusal controls each (held row/suggestion omission or mutation included). All three pure pre receipts exit0 empty stderr and reproduced independently.

**Actual stock and first frozen HOLD.** Ordinary serial six-job comparison s24run vs r24run, both2,989/2,989 compiled, link script exit1 strict LINK1120/no game image, outer stock exit0 expected exact unique-set change only. Actual stock summary/terminal1585 SHA-256 e207330c483df27efbad608ef3067ea1b27bef61d3f7a6d6b5407ca424fa9222, Dec25 x86 05:06:12.046943 to05:13:10.230795 UTC then x64 05:13:10.233795 to05:20:02.406673 UTC. All four frozen target whole-image predictions matched; canonical owner unchanged in native body/graph, exact whole current object forecasts accounting for ordinary timestamp/path/digest. Yet original frozen actual post exit1 at aggregate object-geometry equality, actual-first-post.json empty, stderr1656 SHA-256 921485147a9b0e16e2bf48bf8b46e06935a9c760da37489fc0a4f544aee636d0. Preserve original exact refusal; no broad waiver, native retry or retroactive prospective pass. Actual copy2239 x86 1206 to1035 SHA-256 bbd0d6092c1a3ca3a4c04a0632466f6a883d1cb097ed5c659d5ce838152601f1; x64 1687 to1500 c22d13e0ee426b66172a0225bf281e3fcd21758085f7f0ebff6ef18a79163ba3. Actual owner2236 x86 1511 SHA-256 10589b112115c8e7ce1b774a2b73aaa09df2b857fc84980d687bb493d97443c8, x64 2200 c7f6d34488ad01191a9564d91efc853ee1a6c68cad2bc63ed5a9025614f1a0d1. Whole four exact frozen targets plus twelve whole unchanged neighboring control models including both held overload TUs ultimately passed.

**Exact separately attributed x86 1060 geometry, not solver source behavior.** Full actual per-file geometry census identified exactly one additional deviation: TESObjectCELL unit1060 old888271 SHA-256 69a3a69f3996c26550b1d22d20dac91736b8e8f6145997fb896f9d2f5ac30522 to888270 4e175b86459ba51ddc457ab97685ba7f927164ec54e81b13e09d179f8b5765ae, identical2,296 sections/9,268 slots/8,045 relocs and symbol table start369549. Original conservative whole neighbor path/timestamp/checksum prediction SHA-256 7faea38070db86dc81bbe5cc9e556852a2bf3fed76a2d457c9263d69d5dc6f7a. Exact current complete raw reconstruction from accepted old image: 94 specific local anonymous-namespace long names ?A0x273a66ee to ?A0xa80f4b7b; seven specific lambda/template/EH names (eight occurrences, lambda_0573b44aecb50c5546f0f210ac729d8f to lambda_effbf2108d7c7288044fa1228a25e74b); one external COMDAT file-path literal decoration, slot8392/sec2011, exact complement CRC32 of complete NUL-terminated actual source-path payload and nibble encoding HCEOCPAP to PIDGCDA shortens that one long string by one byte, exact all following offsets. Explicit thirteen-section order old764..774,762,763 at new762..774, moving lambda code and its EH block to the end of this group; same exact section payloads/owners in their mapped places apart from the five source path literal bytes below and derived section checksum table. Rebuild exact section headers/physical layout, mapped anchor record slots/section indices and associations, all primary/aux records, long string table, precise CRC/digests, all ordered relocation edges. Current337 enumerated primary/aux record edits/moves (as opposed to name-table payload-only changes),221 affected relocation operand identities (133 REL32,88 DIR32) with retained code, typed target slot/section/value/storage, kind and exact addend. Entire exact actual raw byte equation, no masking. Complete selected3,020 token census: each old/new anonymous and lambda token and literal exact decorated name appears only in its respective 1060 object,94/8/1 incidences, no other selected alias/explicit RSP reference.

**Source-observable path and placement limitation.** Existing generated tesobjectcell.cpp SHA-256 328d95052ded690a85ca22d89c0667a04968e72e7062d35ab411909cc76d93be and generated fnv_native_tes_land.inl 7e1cf10c13499cd01556df9a7e4cd0b8b9d2ad3f0f17e9dd88cdbcee731d3d40, fnv_native_tes_cell.inl 53f18598cc25ed0443b9324ec6a452de6afff4fc7a763dde6858e5b9ae570222, fnv_native_tes_cell_scene.inl bb469e375e2ba5bc9a9454b3827758fa4d71689bead3b3466c1fd984a2c2af53, fnv_native_cell_world.inl 64b94a6a78de012c904e4d45120f19cf2cd63928952368267f01550647eb1ceb unchanged across q24/r24/s24; actual emitted file paths differ by a single isolated build-root character in five __FILE__ string arguments to AutoMemContext. x86 .rdata3 offsets57/177/1297/2609 and .rdata2011 offset57, exactly four inline local string slots9/10/40/76 and one literal primary8392, corresponding source lines93/119 in land,222 in cell,238 in cell scene and64 in cell world. Each literal pointer is explicitly forwarded via actual same zero-addend DIR32 operand and verified constructor call in full retained code, not just a debug record. Current genuine selected fnv_native_allocator.obj slot779/sec44 exactly same constructor body and four TLS edges in all three controls; actual machine code loads only first context argument and TLS, does not read track/file/line, matching unchanged tools/x64/fnv_native_allocator.cpp SHA-256 619630f6fafa82df662950cd100967c6714997d84aacaba1b36bcb8cb41fb918. A future or indirect observer could observe changed file-path text; code and metadata placement changes may change addresses. No guarantee of stable private type/name, file-path text, section placement, address or complete runtime equivalence, allocator behavior or solver correctness. The prior q24 private RTTI/listener escape caveat remains in force.

**Independent historical ordinary isolated-path control.** Already accepted unrelated q24 to r24 same generated source/includes and same exact private-name/path-literal and section reordering mechanism (no solver copy change there). Complete actual old888271 SHA-256 940f83345bbb1267f9d3eabc18836fb41783cb1a4185f22c4f34bb54d1c1f1ae to current prior888271 69a3a69f3996c26550b1d22d20dac91736b8e8f6145997fb896f9d2f5ac30522, conservative prior path/timestamp/digest model ba182eef815d3a60f2392b1c992e629dbdb1210e58b5a3424cee5a89437d7bc8. All94 anonymous plus seven lambda/EH names and one file literal, exact former section sequence [767,768,762,763,764,765,766,769,770,771,772,773,774] at762..774,20 edited/moved primary/aux records and201 exact associated operand identities (113 REL32,88 DIR32), all five exact changed root-path bytes and current genuine context constructor same. Literal encoded CRC was same length in this earlier ordinary comparison. Separate whole raw equation independently reproduced, demonstrates preexisting isolated compile path mechanism, not a s24 architectural/solver source edit, no generalized acceptance.

**Actual-only proof and report-field correction.** First geometry1060_actual.py17433 SHA-256 907139e0e42f574b9eb00ad573c2aac8d9c46e0a4c00e417906b60a2a359b277 generated actual observation530083 baa1448578401e8e47b5e3d816c9bd1426b9838a8e8255292e49eca26c2e4062 exit0 stderr empty, exact current and historical whole raw equality. First complete post_actual.py8659 b520aaf5babb723e278bf3018156e145625c0464678d6c04437622de7c695161 completed model checks but failed final JSON serialization: actual-full-proof.json empty, stderr1469 daccc7dcd12374711aecd0ab40c77bc8e1d391b4a965095cc6c9fa3d55ff7e0a, a header temporary shadowed the returned new_SHA256 field in the observation, not the prior exact hash checks or model values. Preserve both initial HOLDs and original observation. Reviewed pure V2 geometry1060_actual-v2.py17448 a6376b2898b2e2fb131b266d5083d1bc00925cc52fc06e4b19756427e529e202 renames only that temporary (three references, exact reversal to V1), corrected observation529829 9d27562f019bcd35a498431976ec8fa52dbc1cc2636eaf5f3489b515aab359c9 exit0 stderr empty. Exactly two new_SHA256 output fields now contain the already validated current/historical 64-hex object digests; reverting those two fields reconstructs the entire first serialized observation byte-for-byte, all other data unchanged. New actual-only post_actual-v2.py10237 e994fb0cce9842f7b9ec6d3912f385b245c30cb628ed4caae1418c6b997ad151, full actual-full-v2-proof.json715688 SHA-256 06152a2cfb7e7da1af597a37fc5597c50d1cca42ba1cfedcf415395b951a1a04 exit0 stderr empty, exact independent replay of both frozen and V1 errors, both original/corrected observation receipts and complete V2 proof. Explicit per-file geometry only x86 intended2239 -171 bytes/-1 section/-3 slots and separately proven1060 -1 byte, x64 intended2239 -187 bytes/-1 section/-3 slots, all unchanged relocation counts. No blanket path/ordinal, metadata or geometry allowance and no native retry.

**Complete strict result.** Both actual6,840 source file maps exact one changed2239; all3,030 prior and3,030 fresh compiled recipe/support files per ABI physical/clock/geometry incl ten omitted recipe objects, selected3,020 ordered (2,979 retained +41 support),94 existing aliases/28 libraries. Actual new aggregate x86 94,554,572 bytes/281,694 sections/1,150,673 record slots/949,149 relocations; x64 156,810,993/555,424/2,060,936/1,329,640. Actual only one exact copied2239 LNK2005 row removed per ABI (old raw x86 line488/x64 487), already defined in2236; one duplicate name removed, exact held JSchema and two enum-return diagnostic rows + two suggestion lines preserved. Seven individually attributed ordinary private caller-name pairs only (two1060, four2333, one selected Havok support), no unresolved name/category/count change, fatal summary unchanged; three startup artifacts byte-identical and actual selected depth-six replay x86 7,148 visited/2,098 stops/1,458 unique unresolved names; x64 13,536/2,095/1,459. Actual x86 **122,876 unique unresolved/159,143 occurrences/596 duplicate names/1,097 duplicate rows**, x64 **122,960/159,360/596/1,098**, both strict LINK1120/no game executable. Strict report SHA-256 x86 ed1737840fed795c92a1bca707997bc8e4f72c322614ce0d686bf02d16fcb43b, x64 d4eebe00cb5641bf2f9af28c25161d7327310c0586f1772cf8a3aaf9201ff773. Ordinary guard released. Separate bounded static/local ownership source and append-only docs, no broader ABI/lifetime/runtime qualification, no recovery of missing historical custody and no push.

## 2026-12-25: native AabbTree copied forwarding-wrapper ownership (u24)

**Original-address evidence, not an ABI repair.** Authenticated original PE SHA-256 b00a0cb84e6445ece5d344a0f08a33439bcbb0ae517a5c719bbc665f9ffe4dbc,16 prior image probes verified. Sole original catalog D1D530 recipe1866,5 bytes e9cbf4ffff SHA-256 8f1671b612836b2cf2d6b03b3c315e1783cc8e539b29774c4e621f466c3a09b7, direct tail JMP D1CA00, never a new native implementation. Original target585 bytes SHA-256 aa97b612b6f5d2a06b3437c9738f59b240e5d8893c75fc44a25b2295e4091e45 uses existing six stack arguments, including sixth pointer [EBP+1C] and plain RET; neither original thunk nor actual typed target proves a no-argument boundary. Existing native C-linkage void cdecl AabbTree_ForwardCall_00d1d530() calls plain unresolved Object_ProcessEntries_00d1ca00(); preserve canonical owner and unresolved call, do not bind to any typed six-argument declaration, alter signature, introduce an implementation, recover backing storage or assert allocator/layout/physics/game runtime equivalence.

**Exact isolated source-only scope.** Source commit acbb46a0fe61ee44aa5723113b86ad249b7ffdaf tree37b003349702d93ea3636b704b12b27348cacd70, parent accepted s24 docs563bd2cccf9eff546732f4aa2d37b2b07f26adef; sole tools/x64_sources.py blob a92bd3f093a8f9fe5a53f74dae234d17402d10ef, ordinary diff2699 SHA-256 2bb11e6e8aaa2ad32a1002498531862e34c8e0bc2fbe0ec29abcbcf74699c2bf. Canonical1866 src/havok/common/internal/collide/tree/aabbtree/queryutils/hkaabbtreequeryutils.cpp retained, copy-only blank final native body in recipes1867 _ehsc_noehsc_variant.cpp,1868 _gs_ehsc_nogs_noehsc_variant.cpp,1869 _gs_nogs_variant.cpp. Both actual architecture source projections exact same LF bytes: owner e17723b535add0021adafbc2cfa5778ab7a58aa6b70134925e0e30fabbc4a89b; copies3e879b84b06dc8ef9b3852035f69afa2f54db9702295b92712b93bf7d84465d3 /414aaaa1198bcb5364239b5b408667db48fbc2ab3c456f47c29f92180cd65961 /c0c29f195c40f46937132e8f70596f782ac847b8d50a6bb0b85f4db31ec858c8 with exact prefix/tail bytes3632/5140,3284/12671,3079/3752. Body marker through closing brace/newline160 LF bytes/six LF SHA-256 caa0c5e8762da0bf7a0b8f7cc16ecf6fbc8efec4d971bea772d9345500a21eaa, replaced by exactly six LF in each copy only. New projected LF hashes4a2d8ad996019c82e8b81a8cd43a57bbfee5f15d551bb1c229ea5077d1de3701 /47c746afc6145efecb7cb26bd6b4db64a61554822858d583070ee207a8b71343 /ab258d615e7db62defaec969cfa9723ab8c689fd6e01cc5ccb9aa8b5d2b3ae7d. Retain standalone plain extern C declaration and all neighboring bodies, all previous emitter transforms/guards and every raw source, header, recipe, catalog/address and line count. Never omit canonical owner or distinct typed provider. Source isolated from accepted s24, not from the separate held t24 candidate.

**Actual exact native wrapper closure.** Prior selected3,020 inputs per ABI, exactly four strong noarg native definitions and their sole copied plain external per wrapper; no exact inbound name/local section/weak/retained association/directive/SafeSEH root. x86 _AabbTree_ForwardCall_00d1d530, 11 bytes 558bece800000000905dc3 SHA-256 059b60d0a54e7235ce70499776df7213b388c4481f68037d0e4348feaf64731c, NODUPLICATES code section flags0x60501020 and selection1; one zero-addend REL32 relocation at+4 (type20) to _Object_ProcessEntries_00d1ca00. Owner sec118 anchor239 strong295 plain294; copied sections18/27/5 anchors37/55/11 strong52/76/23 plain51/75/22. Actual exact copy removal of one section, four record slots and one relocation each. All independent x86 .sxdata entries remain,1867 sec21 [68,71] to sec20 [64,67],1868 sec30 [95,98,100] to sec29 [91,94,96] with exact reindex, CRC and .chks64 digests. x64 undecorated C wrapper,15 bytes 4883ec28e800000000904883c428c3 SHA-256 b650a12ae986fb6ace0ecf5b7af874dd54bfc560faa3dcf3abb21e67aa0d16f5, one zero-addend REL32 at+5 (type4), own associated xdata0104010004420000 and pdata000000000f00000000000000 with exact three ADDR32NB relocations, begin/end local $LN3 addends0 and15, own unwind zero addend. Owner closure[118,174,175], strong295/plain294; copied closures[17,24,25], [26,39,40], [5,12,13] strong50/74/23 and plain49/73/22; own local begin and associated unwind/pdata records only. Actual exactly three sections, eleven record slots and four relocation edges removed per x64 copy. No retained inbound/weak/handler link into any removed closure, no external aliases or shared name-table removal, all retained raw sections, BSS, aux/associations, checksum/string tables and actual relocation targets exact.

**Distinct held typed declarations/owners.** Native1866 separate typed FilterRays six-argument unresolved Object_ProcessEntries_00d1ca00 slot390 sec0: actual one code ref sec75+1670 x86/+2365 x64. Genuine native1869 typed six-pointer provider sec4 slot25, original marker D1CA00 and full genuine emitted body unchanged, actual code x861414 bytes SHA-256 d55985c4eaa1bb832ae94d12fa3393a16950acc2ecab8600dd7feadcfce44d3f and nine edges plus associated .voltbl8; x641673 SHA-256 02c177b7c358f86f4499796b1e16a6f54cca7b473e05238d32958b330988031a and nine code edges plus own GS/unwind/pdata/voltbl children14/15/16 (one GS + three pdata edges, thirteen total closure edges, no copied overlap). Preserve actual typed kZero, kActiveMasks and kBitMasks LNK2019 rows. Separately decorated six-argument AabbTree caller recipe2870 undefined slot176 at sec48+730 x86 and slot182 sec51+938 x64, one actual ref each, no equivalence to noarg C wrapper. Preserve whole typed graph, actual selected unresolved edges and all three complete same-stem two-line hints (canonical and FilterRays hints point to typed provider; distinct2870 hints the canonical noarg wrapper). These are not verified provider matches. No actual whole-object fixture, no signature repair or new physics/lifetime/backend implementation.

**Prospective freeze and preserved refusal.** First pure coff_model.py10888 SHA-256 f899c36a88affc9f3181cf752a76f4630bdde66a21bf39d346c9c498c9d930b6 pre exit1 with empty output and stderr1490 c7a1c8cfed4f4a20df35f92419bfab9b5ac01cdaf8b66e5c90ed7e74603c4ed7: conflated nine actual genuine x64 code edges with thirteen closure edges. Approved narrowly versioned V2 assertion exact nine code + four unwind/pdata, no changed source or body model, coff_model-v2.py10940 2370759cc07432563c50254ee59b219496778dbcd70c8ec520e5a39db2ba4938, coff-pre-v2.json61398 2603b4fbc711b3f63dd26cd71ef2cdda2183b782f15314b70b57ff8f107bd738 exit0 empty stderr, exact whole old reconstruction and complete prospective copy/owner/held forecasts. Nonexecuted source template assembly draft retained separately, actual final scope AST/guards complete. scope_pre.py23904 413d65b56d5f717dbc4b0d6e452e4e0b433a087efb1ab0fa55ebff29864a7ca4 and scope-pre.json132810 b3e54f8b6fcaad5724656c2f575e1b7cc6aab773dc3e754812a62c0f6b65016c exit0 empty stderr; 7,082 tracked paths/14,164 independent physical IDs across isolated checkouts,42 protected inputs including preserved t24 HOLD,76 source refusals and nine exact held graph refusals each ABI. Expected unique-set map414 SHA-256 f6fb79a14bc5531335501ade9d63346319cdc63859657dd94c6551fec245d36c. Frozen post_full.py20391 247db14f6fbd98aa73af328effe35a1ffdf07985cc0a2b364979da2145c35b9d and post-pre.json7215 5f04637c9f4252e94d3b3234cf9de31afd9412f6b3519a6ad238b5b9ed1d63a2 exit0 empty stderr, actual selected whole graph plus exact six raw row drops/37 raw row refusals and six full neighbor controls each ABI. Independently exact pure replays; no blanket exception or inferred signature match.

**Actual ordinary stock run and immutable first post HOLD.** Read-only first prelaunch vendor Path lookup stopped before native process or terminal creation; narrowly corrected case-insensitive Path lookup only, official same MSVC14.44.35207/SDK10.0.26100.0 hashes and no overrides, fresh normal gate and no competing native role. Single actual ordinary serial six-job u24run vs accepted s24run, Dec25 x86 06:36:36.736486 to06:43:35.052305 UTC then x64 06:43:35.055853 to06:50:31.142946 UTC. Both2,989/2,989 compile, strict script exit1 LINK1120/no image, outer stock exit0 exact forecast unique-set change, summary/terminal1553 SHA-256 735a03711cb28449f862d50929d636a1539818569f0b6306e56aa40025ce147c. All ten whole frozen target predictions passed, but first actual frozen post exited1 at exact per-file geometry assertion; actual-first-post.json empty, stderr1603 SHA-256 626df31835062c96db06ba8310bccda3cbe26cd6f84dc85424dab70dc116deb1. Do not claim first pass, do not rerun native. Actual copies x86: 1867 7166 to6954 SHA5907ae53f4e79b655b8cc62418840003bac3bd007597963dd08bdf711ce27efe,1868 12253 to12041 8923fddf002e4087f1ca6aa928dfc9c03ac4cc60bd3b9556f7be76b9ce51e9ee,1869 3728 to3516 32cdb15829e633db26aac76dd6e63462fab73ea2011b36264dc96b535afff30a. x64 1867 11543 to10968 c2ed8b2c0808d5694cb788ce898a600e34bd6a1f7ce08b5a53185bd7a1640bed,1868 20508 to19933 f867f62358e6bceb3303d3cef3d32508e709f9bfd832c517d54790f63f984f0e,1869 5778 to5203 cb3e0119c903f41f1a3f39de337364bcc094fb1664db8ee6b32f231061357ff3. Exact ordinary whole models for canonical1866 and separate2870, all six copy images, all twelve ordinary neighboring whole controls1864/1865/1870/1871/2869/2871 each ABI.

**Exact separately attributed x86 1060, no BSS placement movement.** Complete per-file census isolated exactly one additional geometry difference x861060 888270 SHA-256 4e175b86459ba51ddc457ab97685ba7f927164ec54e81b13e09d179f8b5765ae to888271 8b899d266b3005e804ee0865ab96b6e614c1d39af0e91145eb169dcb35d371d3, identical2,296 sections/9,268 record slots/8,045 relocations and symbol-table start369549. Original conservative path/time/checksum-only prediction7b96b3643e8df27a92754b5ed887044b811f61851fb1d0e188657d9a666431af. Exact actual image reconstruction:94 individual private anonymous long-name token changes ?A0xa80f4b7b to ?A0x3c53aa87, seven specific lambda/template/EH records with eight token occurrences lambda_effbf2108d7c7288044fa1228a25e74b to lambda_6cebdaa55db160327f08aa9507c2172b, one external COMDAT literal slot8392/sec2011 name PIDGCDA to NIFNMKPD, exact complement CRC32 encoding of complete NUL-terminated actual __FILE__ source-path payload increases one long string by one byte. Exact explicit new section order [762,763,764,765,773,774,766,767,768,769,770,771,772] across old/new762..774, same mapped actual code and data payloads except five visible path argument bytes and derived checksum table. 102 exact named records,329 primary/aux edits (including nine moved section-anchor records),197 individually attributed relocation operand identities (112 REL32,85 DIR32), exact mapped retained section/owner/value/storage/addends, all associated/weak/headers/offsets/CRC/digests and ordered long-name table; complete selected3,020 old/new private token and literal census only current respective1060,94/8/1 incidences and no external aliases/RSP roots. No generalized path/name/geometry mask.

**Explicit actual BSS ranges, selected graph and limits.** All19 BSS sections,19 anchors,33 named storage-owner records exact same sections/flags/ranges before/after, no raw BSS data; 15 owner intervals exactly cover section4 92 bytes, six prefix slots26/27/29/49/51/81 at0/4/8/12/16/20, public NiPointer<bhkWorld> g_011ca0d8 slot8106 at56 (four-byte native x86 pointer), eight private two-pointer NiRTTI slots8418..8425 at32/48/76/84/24/60/68/40 respectively, all exact same offsets, no overlap. Other18 BSS sections each one zero-offset named owner with exact compiler storage extent. Exact unchanged generated NiPointer.h SHA-256 f2789d01a0beb35affe5c8b32e5401b2abb76276b3c7251d55d89b39f190d9fe, NiRTTI.h 4f6f9e43b4ee0543a4b3fad99752b200a1d0703712324070bafcad087899907c and private owners/accessors fnv_native_cell_bounds.inl 37acda2bffc95427fcc2fb1e2bd6cac4585da443e9b5e55999158b68c6f8bea5, actual selected NiRTTI ctor recipe1490 slot11/sec3 33 bytes SHA-256 a4c2790fdaf199ff4e31b497c6a8936ca8cb078931e51630345f521f6530e805 same pointer fields and actual edge graph. Exact112 actual own BSS DIR32 relocation edges/operand fields after explicit section/slot mapping; public g seven exact own zero-addend references, private eight typed names rename at fixed same owner slots/offsets, no section4 anchor/interior alias. Full selected section4 public/private name census: four actual cross-object public symbol records total11 relocation edges, 2634 slot1762 g_011ca0d8 one direct typed read sec252+4, slot1767 DAT_011ca08c six edges; 2650 slot661 DAT_011ca080 two edges and slot662 DAT_011c7a60 two edges, all exact old/new referrer code/operands and records; no cross-object private name owner/edge. The incompatible current 005546A0 GlobalManager member/TargetObj unresolved shell remains held unchanged (g address forwarded to unknown member, original559450 single pointer load and original554720 receives position argument; current803 x64 int getter loads and returns only a dword, not a safe full-width pointer getter; no canonical downstream repair). Do not claim receiver/storage/lifetime/runtime safety or stable final linked placement. Separate t24 actual material HOLD is unchanged/uncommitted, not integrated: x861060 public g56 to24 and five actual private RTTI slot movements with unresolved potentially observable adjacent storage, not repaired or accepted by this u24 static comparison. No repeat native trials or intermediate source/guard manipulation to obtain layout.

**Source-observable paths and historical control.** The generated tesobjectcell.cpp and four direct native includes remain byte-exact to accepted s24 and prior independently checked q24 to r24 and r24 to s24 path controls. Five actual source-observable __FILE__ argument paths to AutoMemContext change exactly one isolated build-root character (s to u), section3 offsets57/177/1297/2609 and section2011 offset57, genuine zero-addend DIR32 and retained call in same actual lexical owners. Actual selected fnv_native_allocator.obj ctor slot779/sec44 same full code/4 TLS edges, actual code consumes first context parameter and TLS, not track/file/line; unchanged canonical tools/x64/fnv_native_allocator.cpp SHA-256 619630f6fafa82df662950cd100967c6714997d84aacaba1b36bcb8cb41fb918. Future or indirect file-path observer possible; private NiRTTI pointers can escape through actual GetRTTI returns, prior q24 anonymous RemovalListener base-pointer escape/RTTI descriptor text caveat remains. No guarantee of stable private names, file paths, section/address placement, downstream receiver behavior, allocator/game or complete runtime equivalence; prior accepted exact historical path-control proof SHA-256 06152a2cfb7e7da1af597a37fc5597c50d1cca42ba1cfedcf415395b951a1a04 is evidence of earlier mechanism only, not a waiver of new geometry.

**Actual-only sealed proof and complete strict result.** geometry1060_actual.py24600 SHA-256 73175b9b63254f3c00843c994ddc85ee214c8ab76fc16fe79e3b09d953d657ce; actual geometry1060-observed.json352445 b45850d95290c01b34564959260bec80b16b48152e724fcea5d746752f4c461c exit0 stderr empty, exact complete observed image/BSS/graph equation. New post_actual.py8481 b1c85cf07a803a2eef79674ad131b8bf1a509876f14eac3b90445d907543ad2c and final actual-full-proof.json598132 de5c469203269310cf5189c2c48286c84a509aaf9a2cc67f6005d705e46e8905 exit0 stderr empty, independently replayed exact complete serialized observed and full proof bytes, pinned original frozen HOLD. Only specific x86 1060 plus one byte and exact intended copy geometry accepted, no placement normalization. Actual6,840 generated paths each ABI only three exact copied paths differ; all3,030 old and3,030 fresh recipe/support object files per ABI physical identity/clock/geometry including ten omitted, ordered selected3,020 (2,979 retained+41 support),94 existing aliases/28 libraries. Actual new aggregate x86 94,553,937 bytes/281,691 sections/1,150,661 record slots/949,146 relocations, x64 156,809,268/555,415/2,060,903/1,329,628. Exact old x86 LNK2005 copied rows338/341/344 and LNK2001 plain copied rows135970/135971/135972 gone; x64 rows337/340/343 and136165/136166/136167 gone. One duplicate name and three duplicate occurrences removed per ABI; plain undefined canonical name remains one occurrence, three copied unresolved occurrences removed, no unique unresolved count change. Exactly twelve retained raw family lines (six diagnostic rows, three complete two-line suggestion blocks), all other raw diagnostics unchanged except seven individually verified ordinary private caller-name pairs (two1060, four2333, one selected Havok support); exact fatal and all three startup reports byte-identical with complete selected depth-six replay x86 7,148 visited/2,098 stops/1,458 unique unresolved names, x64 13,536/2,095/1,459. Both strict LINK1120/no image; x86 **122,876 unique unresolved/159,140 occurrences/595 duplicate names/1,094 duplicate rows**, x64 **122,960/159,357/595/1,095**. Actual strict report SHA-256 x86 b151c9224fc837a6114edeabe68a20fdbbc083096699c782df03e959f3c4ac42, x64 2f07f862a363ff193bc12d1911d6db839ef6d640fa1fce0201b4c0ebc302ab1e. Ordinary guard released; bounded local static ownership correction only, separate reviewed docs and no push, no runtime or historical missing custody recovery.


## Retrospective storage-placement audit (after u24; no new accepted build)

**Status and measured baseline.** The accepted integrated source/docs checkpoint remains `c04de3b4` (u24). Both native builds compiled all 2,989 recipes, retained 2,979 distinct recipe inputs plus 41 native-support objects per architecture, and stopped with strict LNK1120 and no game image. x86: **122,876 unique unresolved names / 159,140 unresolved occurrences / 595 duplicate names / 1,094 duplicate occurrences**; x64: **122,960 / 159,357 / 595 / 1,095**. The depth-six startup diagnostic frontier remains 1,458/1,459 unique unresolved names respectively, not a runtime startup measurement. Against published `0e6a80a3`, that is five fewer unique unresolved names, 15 fewer unresolved occurrences and eight fewer duplicate names per architecture. These are measured scoped static improvements, not a game completion percentage.

**New evidence, not retrospective acceptance.** A read-only streaming storage-owner census compared actual preserved q24→r24, r24→s24, s24→u24 and u24→v24 objects, including BSS/writable/TLS/common storage screening. It identified 337 transition-paired BSS owner-offset movement records (252 in the three earlier accepted transitions and 85 in the held u24→v24 transition). These are occurrences across comparisons, not 337 distinct objects or storage owners. The observed moved records had the same raw local relocation sites/operand identities and same direct selected cross-object reference sites, which is useful structural evidence but does not establish lifetime, adjacency, address/identity observation, or runtime equivalence. Earlier independently accepted target-specific source/whole-object and diagnostic proofs remain valid within their defined scope. The additional unrelated placement differences, including the previously unqualified x64 recipe1060 BSS reorder in s24→u24, are explicit audit holds. Neither unchanged aggregate geometry nor unchanged relocation sites alone is an adequate whole-storage gate. This screen is not proof of runtime defects, and no prior accepted sources were undone or requalified as a result.

**Isolated candidates remain held.** t24 (DF64C0 ownership-only candidate) and v24 (E392F0 ownership-only candidate) are uncommitted, unintegrated and retained with their actual scoped receipts; they are not accepted comparison baselines or part of this source publication. In t24 the unrelated x86 recipe1060 world pointer and five RTTI owner offsets moved. In v24 the same-geometry x64 recipe1060 public world pointer moved 32→96 and five private RTTI offsets changed, with other BSS movements in 0075, 0604, 2590 and archive support. The v24 census found eight architecture/file pairs and 85 named-owner movements (67 public, 18 private); a positive target-specific frozen proof does not qualify these unrelated changes. Current incompatible 005546A0 receivers/argument transfer, original559450 pointer and original554720 position argument, x64 pointer truncation in the current getter shell, other downstream provider and lifetime questions remain held. No forced link, broad normalization, source/guard manipulation or repeated native trial to obtain a preferred placement.

**Bounded storage families.** Independent read-only 0075 evidence confirms 205 separate typed Setting ranges and all 968 observed canonical relocation references per ABI, exact ctor/fini/CRT and catalog registration graph, and 13 direct dword interior-field reads to five moved x86 owners (corresponding x64 field offsets preserved). Fifty-nine canonical x86 Setting starts move four bytes; the small private registrar alignment gap changes, while the x64 canonical starts remain stable. Registration and typed getters expose borrowed Setting and value-subobject addresses. Direct reference/field bounds evidence is encouraging, but original-address/interior names remain distinct unqualified aliases; the independent broader bounded name screen identified 39 unresolved candidate spellings, not linked ownership edges. The four representative SafeZone owners remain stationary. No general Settings storage/identity/lifetime qualification or alias repair. For 0604, the private scene/camera NiPointer wrapper relocation has been independently qualified only for its known complete local one-pointer structural graph. Pointee lifetime and escapes through public adapters, moved public RTTI descriptors and old separate scene/camera/descriptor names remain held; the actual virtual getters expose descriptor addresses. No inferred absence of indirect observers.

**Additional read-only evidence awaiting independent qualification.** The unchanged 2590 shader emission has four disjoint native NiRTTI ranges (8 bytes x86, 16 bytes x64), ten own zero-addend edges, four ordered CRT constructor roots and actual virtual descriptor-return paths. The separate original-address global initializer shells remain unresolved and are not aliases of these typed descriptors. Archive support has the typed 2×9 NiPointer array and distinct private string: array extent is 72/144 bytes, observed initializer/fini element count, row/element strides and clear loops are unchanged; actual string size/capacity/SSO field use supports its 24/32-byte range. Observed complete same-section named-owner relocation census for these two units was 124 references per ABI, all zero-addend and unchanged; the moved array/string has six own references each. String data escapes through the public invalidation filename pointer, and typed array operations retain reference-counting edges; six unresolved separate archive array lookup/row spellings remain, including an x64 false-width shell. These are bounded structural observations, not general placement, original identity, arbitrary-index, allocation, refcount, string lifetime or renderer/archive runtime qualification. Keep v24 held.

**Remaining provider and naming policy.** NI2HK's authenticated scalar uses runtime-initialized writable state in the original, whereas its current native emission folds a literal. Initialization/order, pre-init use, x87 versus SSE rounding/environment and genuine whole-donor linking remain distinct holds; no broad type/ABI binding or replacement implementation. Preserve the exact reviewed q24 upstream merge `0398179c`: twelve key-only catalog migrations at seven addresses, seven old→new still-unresolved LNK2019 rows per ABI with no numerical resolution claim, accepted SaveFormBuffer implementation/comment retained. Upstream names are retained where the exact reviewed source/address evidence supports them; do not merge incompatible same-address signatures, storage owners or differently typed spellings on names alone. Future native work requires fail-closed per-file storage-owner/range/relocation and selected cross-object graph checks, with explicit independent attribution and qualification of any changes. Scoped target acceptance and whole-program/runtime qualification remain separate; no engine runtime or installed-game/saves were exercised by this audit. Preserve prior incomplete historical coordination-record custody and all held evidence.


## Standalone existing-provider evidence (after the u24 audit; no new integrated build)

**Scope.** The measured native checkpoint remains `c04de3b4` (u24), with integrated source/docs published at `01278fa1` before these diagnostics. Both architectures previously compiled 2,989/2,989 recipes, retained 2,979 distinct recipe objects plus 41 support objects, and stopped at strict LNK1120 with no game image. x86 remains **122,876 unique unresolved / 159,140 unresolved occurrences / 595 duplicate names / 1,094 duplicate occurrences**; x64 remains **122,960 / 159,357 / 595 / 1,095**. Depth-six startup unique unresolved names remain 1,458/1,459 (not measured runtime startup). No source binding, production emission, full-project native build, or game execution was attempted in these standalone tests. Existing source proofs remain scoped; the preceding storage audit, 1060 receiver/argument-width concerns, NI2HK original runtime scalar/FP/dependency concerns, isolated t24/v24 material holds and incomplete historical custody all remain. No retry to obtain a preferred storage placement.

**Existing TickCount provider identity.** In the authenticated original static image (16/16 image checks), PC 00457FE0 is an 11-byte cdecl zero-argument bridge, SHA-256 5e4824e5ed9950d9b5514f9386e5a301635ad8a3330ab2bfce9621121b37efad, calling the actual KERNEL32 GetTickCount import and returning its full EAX DWORD. Selected native recipe2940 `src/unmapped/gettickcount.cpp` has one canonical unsigned-long Cmd_GetSessionTime_Execute and one existing unsigned-int gm_GetTickCount forwarding function, slots12/sec3 and13/sec4 on both ABIs. Windows unsigned long, unsigned int and DWORD are all 32 bits in the reviewed fixture. The exact real whole x86 donor1019 bytes SHA-256 de4909df05a22a555c0f2c916f6e5e21c644843c4d3cdea454284c95c4cb0317 and x641744 bytes a3e6fdaba921e3d20273091f1ee81ec79c7b16f2ddc2ba3178f0c7b981369812 were directly linked with ordinary MSVC14.44.35207/SDK10.0.26100.0 and genuine CRT/OS libraries. Only the real SDK import is externally required by the whole donor, with one direct forwarding edge and both genuine x64 own unwind/pdata extents. Exact original selected and actual mapped whole bodies, unique MAP owners, genuine named import/IAT, native pointer fields, actual relocations, and fixture data/code/control were independently checked; no extracted or replacement object, alternative clock, diagnostic stub, forced link or engine input.

**TickCount actual tests and first HOLD.** The original ordinary serial diagnostic compiled/linked both architectures. Actual x86 passed 15 synthetic unsigned modular arithmetic controls, then 256 direct-before/provider/direct-after DWORD brackets for each of the two existing canonical providers. The actual x64 image linked but its frozen pre-execution own-harness-unwind/pdata proof stopped on additional .voltbl metadata; it was not executed in that sequence. Preserve the first combined HOLD, actual results29306 SHA-256 755d9055f726de352970e2926b5df749c32cd43a3f717b8b096c42fa962f1429 and terminal127 5beeb930b3a28d85383fbb7ae8ae53f49a3d9c7093ff007047c7fd155d32d9a1. Separate pure actual-only proof100539 8b433688b3173048b19e10505bbb1b2dd8e0d9810d673643a64d395cf1967c7e independently accounts for the exact LNK_REMOVE local volatility records, associations, single instruction-offset bytes and actual native full-pointer MOV/CALL sites; the x64 metadata is discarded and does not replace own unwind/pdata. Whole mapped donor, fixture, data and IAT proofs remain exact. Only after this independent review, one separate first execution of the already-linked exact x64 image (not copied, rebuilt or relinked) passed the same 15 synthetic controls and 512 actual bounded brackets. Separate x64 result35537 SHA-256 32093e00522ec136a7ee6139a46410275acc5884609fe92eb756e9f1eca5c5a1; actual x86 and x64 stdout182 each SHA-256 90a68fcb806f58f46190cff6958463b8205a95031a51b0beb6e77a6abaff03aa, zero exits, exact prior physical pins preserved. Each bracket used genuine SDK measurements on both sides of the individual provider call, unsigned modular offset within the measured interval and a 1,000 ms maximum span; a longer span is inconclusive/failure, not relaxed. This is actual bounded single-call clock evidence, not observed time wrap, equality of calls/clocks, global monotonicity, game timer state or scheduling behavior. No caller/source integration follows from the standalone tests alone.

**Existing BSstricmp provider identity.** Original authenticated PC 00404DC0 is a 21-byte C++ cdecl int(const char*,const char*) bridge SHA-256 2aa153ec7264b4dd684a3947cc33420afcf6bc7057a7ad3f1683fe94870d5741, forwarding the two stack pointers in original order to PC EC68E4 and returning full signed EAX. The original CRT locale/invalid-parameter environment is not established by address or body identity. The exact accepted native whole recipe1655 `src/gamebryo2.2/corelibs/nisystem/console/nisystem_copies_038.cpp` has sole canonical slot10/sec3 `BSstricmp`, x86 body21 bytes and x64 body34 bytes, one genuine `__stricmp` / `_stricmp` CRT edge respectively and own x64 unwind/pdata. Native full x86 donor814 SHA-256 da597da904100430f92db89d1c2a73851b3349daf60e71c9563ec6f398d57f26, x641165 SHA-256 84fd96d3bad48d18af0dfa568f81ae608ae671ececdb815ecc10938bf0e652ed; no extraction or replacement. Actual official libucrt archive dual linker-index member proof identifies the actual genuine stricmp.obj members (x86 70,964 bytes SHA-256 7c28b96631f899302bb2c8ad0989046363d5922e11edddfaca3b55548190f12c, x64 72,013 bytes c99e0e6443b2791a6df3f4884e00f6d3d4d7bea83cbce914c7ccd3db3681ca17). Exact full linked genuine CRT bodies120/106 bytes, three own code relocations each including actual locale-state data reference and x64 REL32_1, canonical validation/lower-level owners, actual named SDK imports, MAP and native pointer bindings independently qualified within this standalone fixture only. Current CRT's runtime locale state is not an alias for the original CRT environment.

**String fixture preparation and immutable HOLDs.** The fixture uses three truly flat char arrays with explicit bounded NUL row payloads (256/219/648 bytes), one typed volatile pointer to the canonical existing donor, independent ASCII sign/equality oracle, actual setlocale(LC_ALL,"C") result verified as C before comparisons. Pure preparation retained the original SDK archive-directory refusal and exact V2 correction for the observed official SDK's two linker indexes with inline names, preserving strict libucrt provenance. Independent pure-model counterexamples drove versioned corrections for flat array-object bounds, live stack/home/argument ranges, Win64 shadow/alignment and clobber, nonvolatile preservation, unknown volatile entry/upper-int bits, condition flags, and stale cdecl argument/return-slot reads. V4 controls retained, all 22,442 source oracle pair results checked independently, and actual mapped harness controls remained fail-closed. The first separately authorized V4 serial sequence linked x86 but stopped before its execution on an unanticipated native memory-indirect volatile call (x64 not compiled). Preserve first combined HOLD results37863 SHA-256 9c0b3db486557cbc9b3e7e3a8811dae131f3c19b7d5b2fad0213f29267d0ead6. Separate pure x86 proof105960 SHA-256 84ce9cfe3cfe2ccba132b5a8ac94badfd9c967352addce940e799f033edfefff explicitly attributes the exact native full-pointer EDX load, owned EBP spill, original cdecl pointer arguments and exact indirect call, discarded volatility record, plus two exact observed dummy stack allocations in locale/main: allocate uninitialized only, require actual explicit overwrite before read. All whole raw/linked bodies, code/data/metadata/native relocations, CRT and PE/IAT/MAP and actual bounded matrix order/failure checks independently passed; no arbitrary unknown stack or call-form tolerance. Only after review, separate first execution of the already-linked x86 image passed (result78981 SHA-256 6844faa6bdab2cb0015577dd1637164a0720934b432180433773c3ba5e61abc7). No original combined receipt or native compiler outputs rewritten.

**Separate x64 string evidence and scope.** The never-compiled x64 arm was then prepared separately with the unchanged flat fixture, exact genuine whole 1655 object and unmodified V4 x64 typed model; no x86 repeat. Its single ordinary x64 compile/link passed, but the frozen call-register proof stopped before execution on the actual full QWORD memory-indirect call. Preserve separate first x64 HOLD results45126 SHA-256 a8e5879c96145c4eb4b066643a313572a8f712fe220e44a6d2c72f976966735c. Separate pure proof127245 SHA-256 a7c0555098a014698116bef393ae3025bcf6b72d815a095ec3d6378349e76062 reverses exactly to the original frozen whole harness proof with only the single call-register assertion attributed: full RAX provider load, one owned QWORD spill outside 32-byte shadow, full original RCX/RDX reloads, sole same-slot indirect call and DWORD EAX result, exact volatility metadata discarded, own xdata/pdata and full mapped code/data/pointer/relocations. Five explicit negative spill/load/argument controls refused. Unchanged V4 x64 model proves actual matrix order, first/last failure, locale and main success/rejection and signed result boundary across three unknown-upper-bit poison patterns. Then one separately approved first execution of that exact existing x64 image (no copy/recompile/relink) passed, result92660 SHA-256 9b6ea3303c8243ff99b1ca4041a5dfab778334ffa8806696ca4162cec19bf087. Actual genuine linked x86 PE131,584 SHA-256 e3497cc6b12773a82b21419d876baaaa316d06784dfb5c09675399d610435ac4 and x64 PE154,112 85b38ec0e231d1e2fef3f08cad01378a215c6a06d5b2193a70d689c3562b786c each executed exactly once after their separate static attribution, with four exact success milestones, zero exit and empty stderr. Output225 bytes each SHA-256 3107bdbf07aee5376c7b50ccc1b8cf85250567809062d4a5dc32024ae15d4c82: verified isolated C locale, 16,384 single ASCII byte or empty-string pairs, 5,329 bounded short ASCII pairs, 729 pairs among variants of the five public literals, total **22,442 valid NUL-terminated ASCII sign/equality cases per architecture**. No claim of exact comparison magnitude, original locale state or locale-sensitive parity, non-ASCII, null/invalid/unterminated input, game caller buffer/lifetime or engine behavior. All three historical HOLDs for these clock/string sequences remain separate immutable evidence; the later accepted standalone executions did not retroactively turn them into successful combined runs.

**Prospective caller queue, not a measured resolution.** Re-pin exact current u24 provider/consumer graph if the production lane later reopens. Timer recipe461 DoClick PC00757F70 and DoIdle PC00758470 have four authenticated original calls and full DWORD use; native actual one plus three references per architecture to namespace-local unsigned-int declarations corresponding to Cmd_GetSessionTime_Execute and gm_GetTickCount. Candidate is limited to these two stale declarations/call scopes and the existing typed global gm_GetTickCount, with exact current one-count LNK2019 each; forecast two unique unresolved names, two diagnostic occurrences and four physical references per ABI, not resolved. Other timer spellings and game state remain held. String recipe433 Interface_FindTextReplacementString PC007070C0 has five original/current comparison edges to the five exact literals (PCName, PCRace, PCSex, PCSexPronoun, PCSexPossessive), full native char pointers and equality use; the candidate CompareInterfaceStringsIgnoreCase would remove one unique unresolved LNK2019 occurrence and five physical edges each ABI. Its guard checks non-null/non-empty input and output/size; input lifetime, NUL termination and locale contract still require care. Conditional later recipe2637 IsStringEqualIgnoreCase PC00486B50 has one original/current full pointer comparison to the distinct CompareIgnoreCase namespace name (one LNK2019 and one reference per ABI), not an unconditional alias; valid input/lifetime contract remains held. No other same-address name, signature, FP or storage family is automatically bound.

**Compatibility and next gate.** Read-only original/native assessment places recipe26 BSReadWriteLock::UnlockRead at PC00AA62C0 first among narrow Windows SDK compatibility candidates: actual direct 32-bit count decrement at receiver+0 with ignored result, current x86 existing typed FnvWin32InterlockedDecrement wrapper (emitted locked DWORD decrement) and exactly one x64 stale plain InterlockedDecrement diagnostic occurrence in the broader still-unresolved family. Forecast one x64 occurrence only (no unique name reduction, no broader synchronization/lock/runtime claim). Recipe593's raw file-time fields overlap the current distinct x64 layout, and recipe2635's raw file-list allocation/record/import-pointer shells differ from the separate genuine typed native implementation; both remain held, no blanket import-header/cast/alias correction. The separate diagnostic-only storage-gate prototype V6 passed 29 prepared synthetic checks and five independent supplemental synthetic checks; this is not qualification of real selected native COFF objects, production storage ownership, aliases or a held candidate. Future work should use bounded, exact actual per-file storage-owner/section/relocation/auxiliary and selected cross-reference extraction, with explicit unsupported cases and independent evidence; no general name/path/offset normalization or inferred runtime safety. Exact source/graph/diagnostic and storage qualification remains a prerequisite for any further integrated native correction. No production source, installed game or saves modified by the standalone work.


## Timer461 isolated caller evidence and partial metadata census (2026-12-25; not integrated)

**Measured baseline and disposition.** The integrated measured build is still u24, `c04de3b4` (source/audit publication `01278fa1`). Both architectures compiled 2,989/2,989 recipes; 2,979 retained recipe inputs plus 41 support objects are selected per ABI. Strict LNK1120 stopped both without a game image. x86 remains **122,876 unique unresolved names / 159,140 occurrences / 595 duplicate names / 1,094 duplicate occurrences**, x64 **122,960 / 159,357 / 595 / 1,095**. Startup depth-six reported 1,458/1,459 unique unresolved names, not runtime startup. This entry records isolated evidence only: no new full native build, strict link, game executable, runtime, source integration or publication. All previous scoped acceptance limits, the t24/v24 placement HOLDs, NI2HK/1060 receiver/lifetime questions and incomplete historical coordination-record custody remain.

**Read-only x86 object custody and partial metadata coverage.** Two separate ordered raw-only inventories each read the same 3,030 preserved u24 recipe/support objects (3,020 selected, including 41 support; 10 omitted recipe copies) and 94,553,937 raw bytes. The ordered basename, NUL and object-SHA-256 commitment exactly matches the historical measured map f97a4c7d402890e79bb33ceefda1ff8b1d3db6713e3645513be80d58cc1b8b54. Independent receipt review recovered identical 4,606,539-byte ordered observed-identity records on both reads, SHA-256 c01d3a9e40c8e01ce4f78fd15b7ea370bd1b5d3de42efe9ee537867320f9e5be. The 25 genuinely retained earlier object pin rows (only two with complete prior physical fields) were distinguished from newly observed physical tuples; the recorded pathname/descriptor views and finite final inventory are evidence for the current observation window only, not fabricated historical physical custody or an atomic snapshot. These raw reads did not parse or qualify storage or ABI.

The subsequent bounded V4 diagnostic metadata census independently cross-checked the same verified byte buffers with the existing COFF reader. The first pass produced 1,656 supported-format summaries (1,646 selected and 10 omitted) and stopped at ordinal 1657. The separately scoped, disjoint suffix contributed 180 selected summaries before stopping at ordinal 1838. In total this is **1,836 descriptive summaries (1,826 selected, 10 omitted)**, not a complete selected roster or linker/storage graph. Both stops were the same diagnostic reader's strict SafeSEH target-form refusal. A separate exact one-object reason-only read proved the first object, recipe1657 `nithread_console.obj`, contains a four-byte .sxdata slot index 11 naming the actual external undefined `__except_handler4` primary (section 0, value 0, type 0x20, storage class 2, no auxiliary record). It is not a defined executable primary in that object's declared section range; the bounded reader therefore still refuses it. This is an observed format/reader limit, not proof of a security defect, invalid linked handler, failure of a mitigation, or linker selection. No mitigation/parser acceptance rule was changed. The ordinal1838 `hkcpujobthreadpool_gs_nogs_variant.obj` target was not attributed; do not transfer the first explanation to it. Both incomplete receipts remain HOLD (first result 4,374 bytes SHA-256 73d9f9e192e7ec3fc3ea00e7a11a8d498eef8c4a2a66385f122f2fac08d34fd2; disjoint result 4,560 bytes d5b4d61815601fd24dca5e7cc302a5a9dc54b46084b429d2aec4299f0d8f1b78). No repeated suffix splits, normalization, guessed ownership or global completeness claim.

**Timer identity and exact source proposal (recipe461).** The authenticated original PC 0x00457FE0 is the existing unsigned DWORD, no-argument GetTickCount bridge. The prior independent standalone whole recipe2940 evidence established the existing genuine SDK provider under bounded clock brackets on both architectures; it is not game timer, observed wrap, global monotonicity or caller/runtime proof. The native emitter already provides the typed global `unsigned int __cdecl gm_GetTickCount()` forwarding to `Cmd_GetSessionTime_Execute()`; leave that provider and emitter unchanged. Original ComputersMenu::DoIdle PC 0x00758470 and DoClick PC 0x00757F70 have three and one scoped original calls respectively. In the separate unintegrated proposal for `src/fallout/interface/menus/computersmenu.cpp`, blank only the two stale namespace declarations at source lines 861 and 2305 and route four exact calls at 881, 886, 896 and 2387 to explicit `::gm_GetTickCount()`. Preserve source line count, the existing global typed declaration at 569 and all four previously global call sites at 578, 581, 1224 and 1233, all other calls and control/data flow. Exact source blob 7247df597b882bb7cbe6c21c553060120b862853 to 2c4ab1a62599245ee1d2565e27e34df0d1bcabbd, proposal diff 2,461 bytes SHA-256 31e0e7aa36b1ad7433d88a8d23515ccbf0186affd90484e0038c47d17f479c09; both generated source projections independently match the six-line scope. The actual stale names are `?gm_GetTickCount@fnv_00758470@@YAIXZ` and `?Cmd_GetSessionTime_Execute@fnv_00757f70@@YAIXZ`; the exact target is `?gm_GetTickCount@@YAIXZ`. Of the 19 observed timer-family unresolved names and 24 rows per architecture, only the two one-count LNK2019 names (four direct relocation sites) are proposed. No other spelling or same-address signature is aliased. Forecast **two unique unresolved names and two diagnostic occurrences per ABI**, conditional on eventual independent whole-storage and strict-link qualification; no measured reduction or accepted binding.

**Actual compile-only trials and immutable dependency-control HOLD.** Under the exact existing ordinary MSVC14.44.35207/SDK10.0.26100.0 per-unit options, the first isolated x86 control compiled successfully but the frozen effective-dependency gate refused duplicate canonical paths. It stopped before the candidate and before persisting the old consumed-header/per-file physical gate. The raw compiler report had 325 ordered occurrences, 251 distinct known paths and nine repeated groups (74 additional occurrences); repeated spellings, packing-header sequence and multiplicities are evidence, not reasons to deduplicate or claim semantic packing equivalence. Preserve that combined attempt's HOLD. The fresh x86 control terminal recorded 77,482 bytes SHA-256 473e6119a9ca6043e6452b92a88e9c2b240725a4d6f57a81ebe9ad2c4ab5c56c, different from the earlier observed measured u24 unit461 77,454 bytes cd4845a522ea4a6c2b19230a694450a349450fa15b62558aa558fd38d9a023f9; no historical byte or physical equivalence. After separate exact report attribution and a new observed active source/header custody check, the sole x86 candidate compiled without a control repeat, changing only the active scratch target. Its dependency JSON is byte-identical to the original control (36,866 bytes, SHA-256 82463060190d985b497e7eab7176a6926e905b332a5155bb006ba0d77c83abb6), including all 325 ordered raw/canonical paths. The 251 newly observed header identities matched the candidate report, not an invented historical physical digest for the first control.

The separate fresh x64 control then candidate compiled once each using one active target pathname, exact generated/vendor inputs and unchanged ordinary flags except distinct output/report paths; only the target source bytes changed between roles. Both compiler reports are byte-identical (36,497 bytes SHA-256 8383eb0e5f1e917f922c4ab19e53c939a04262a0d587121ddfef628050eb1ba3), all 323 ordered occurrences, 251 known distinct paths and nine repeated groups (72 additional occurrences); complete current header physical/content pin map agrees between the two roles. Historical x64 unit461 raw/physical identity was unavailable and was not bootstrapped. No compiler role was repeated for either architecture, no unknown path/width/duplicate allowance generalized, and no linker or executable was produced by these per-unit trials.

**Actual fresh caller evidence, still whole-object HOLD.** Separate read-only, exact one-read-per-fresh-object comparisons used the unchanged V4 metadata reader plus existing independent COFF reference decoder. x86 control/candidate 77,482/77,353 bytes, 176/176 sections, 935/933 record slots and 1,005/1,005 relocations; x64 111,259/111,126 bytes, 346/346 sections, 1,453/1,451 slots and 1,182/1,182 relocations. All four fresh objects have supported-format metadata and matched their terminal-recorded raw and own-view pins, with no new raw identity enrollment. The two scoped stale primaries disappear in each fresh candidate, and the existing global target's four direct references become eight, precisely the three DoIdle and one DoClick transfers. Each scoped site is a zero-addend 32-bit direct relative call relocation (x86 kind 20, AMD64 kind 4, PC bias 4), not a pointer-width conversion. Whole caller code bytes are identical old/new (x86 DoIdle 307 bytes, DoClick 1,095; x64 364 and 1,519). Independent decoding of the saved full caller bodies, without another object read or execution, confirms DWORD EAX return usage, +2,000 timeout arithmetic and unsigned branches, and DoClick's actual Setting_Int pointer read, multiply by 1,000, 32-bit add and result store. x64 retains the full-width receiver/argument register and stack handling and the native 32-bit result. Exact x64 own associated .pdata/.xdata closure and raw relocation/payload evidence were retained, including DoIdle's 0..364 range, DoClick's 0..1,519 main range and associated 0..24-byte cleanup-child range. These are scoped static caller and unwind-record observations, not linked unwind registration or gameplay tests.

The literal complete-object equation nevertheless fails for **both architectures**. The conservative two-primary/two-uniquely-owned-string removal and exact relocation/derived-record model predicts x86 77,357 bytes instead of 77,353 and x64 111,134 instead of 111,126. There are 234 and 404 differing ordered expected/actual records respectively; .debug$S section 2 is 212 to 208 bytes x86 and 212 to 204 bytes x64, with subsequent observed header offsets changed. The precise changed debug payload is not wholly established. Among 127 x86 and 295 x64 named storage candidates, the raw coordinate multiset remains the same, but 32 name/coordinate records on each side of each comparison differ (observed local $SG names). Independent caller review also saw one unrelated DoClick local read-only relocation target name change per architecture: x86 $SG113541 to $SG113539 at the same section 3 offset 552, x64 $SG114172 to $SG114170 at section 3 offset 616. Each recorded readonly section raw payload and site agree apart from the changed target name; this is not a blanket label alias or proof of stable storage identity. Full raw pair result x86 1,149,497 bytes SHA-256 493b139006ec586296bedae2abf68bc24e3264baa427d951affea3ff395dc742; x64 1,781,026 bytes 5afc140ccd594253a03a4657aae8b44d9e9686cefeabe37edeb2ed29ebfac208. Preserve both actual whole-model HOLDs, not a broad debug/path/name normalization, and do not repeat native or object reads just to obtain a favorable representation. The isolated proposal is **not integrated**. No accepted source, measured linker count, mitigation, installed game or saves changed; no row-resolution, historical equivalence, ABI/lifetime/runtime or security-defect assertion follows from these scoped diagnostics.


## Isolated signed scalar caller evidence (after u24; no integrated change)

**Measured status and limits.** The measured integrated u24 checkpoint remains `c04de3b4`: 2,989 recipes compiled per architecture; 2,979 retained recipe objects plus 41 native-support inputs selected; strict LNK1120, no image. x86 **122,876 unique unresolved / 159,140 occurrences / 595 duplicate names / 1,094 duplicate occurrences**, depth-six frontier 1,458 unresolved names; x64 **122,960 / 159,357 / 595 / 1,095**, frontier 1,459. The following three proposals remain separate, uncommitted and unintegrated. None was linked or run. The previous full-storage diagnostic census, t24/v24 and timer HOLDs are unchanged. No same-address alias, replacement engine implementation, forced link, stable placement or production qualification is inferred.

### Signed MinInt provider and one-call gameplay formula (recipes 679 / 748)

The authenticated original PC 0x004A8F20 is the 33-byte signed two-DWORD Min routine (signed JGE branch and ordinary return), SHA-256 255ba651b2d6b9221870610cdc13dc706de8928793b7e165c2136bf2967f37ab. Independently observed existing x86 recipe679 `?MinInt@@YAHHH@Z` has the exact same complete body; the whole object is mixed (191 undefined external candidates, one weak fallback, writable/uninitialized section candidates and SafeSEH slot records), so this is not a clean standalone provider or whole-donor link qualification. The original PC 0x00648D30 caller has one scoped direct Min call (offset 34), then a distinct outer signed BSMAX call. Current x86 native caller recipe748 contains the same scoped signed two-DWORD call/cleanup/EAX usage, with stale namespace `?MinInt@fnv_00648d30@@YAHHH@Z` distinct from the existing global Min references and outer Max. Original upstream x87 conversion and current native CVTTSS2SI are not treated as equivalent; the setting, FP conversion, overflow/domain and outer Max remain held. Scoped prior native metadata receipt SHA-256 4f1f4d9f3408596c493cb4935b45246bc117c9a12aa05ed8e8e500d148149c0e. No new donor code or proof by spelling alone.

The isolated `src/fallout_shared/gameplayformulas.cpp` proposal blanks only stale local declaration line 363 and qualifies the single call at 371 as `::MinInt`; preserve existing global declaration line 344 and usage at 356, all other arithmetic and calls. Raw source blob 2c658ca03296a6ef07dd29fb008bf4c909d0be55 to aaa9e0373a06cc36a6eb337056ca3a615c3dd572, diff 1,016 bytes SHA-256 85d86a16593e15d7ea343c3cf2778342d574be7ecbf9f9080d13777c480e4ad6. Both independently verified source-only projections changed only these lines: 25,930 to 25,903 emitted bytes; every other generated source/header matched the accepted corresponding bytes (2,660 of 2,661), donor unchanged. Prior accepted diagnostic rows x86 86,226 / x64 86,479, one LNK2019 each, no startup frontier membership. Conditional forecast **one unique unresolved name and one occurrence per ABI**, not measured.

Ordinary isolated per-unit control/candidate compilation once on each ABI with exact source/header/vendor inputs and unchanged stock semantic flags plus effective dependency reporting: x86 both dependency JSON files byte-identical (35,718 bytes SHA-256 b501c81130d875e918355ea8ff47e86f54c6c8735ed90aa360c593aa1b96db50), 317 ordered occurrences / 243 distinct header paths / nine repeated groups; x64 byte-identical (35,517 bytes eb25c5eb8109622c5cf3440201451caa4f294c185b2719738aff7a7125e59b6d), 315 / 243 / nine. Exact same consumed header maps within each fresh pair; repeated occurrences retained, no deduplication/packing inference. The x86 fresh control 22,243 bytes SHA-256 341e1db5eb32211ae07fb8ee79bef4b87919e63e4b1412333aa0f3aa8f76ddef differs from the earlier measured unit748 22,215 bytes a090302ee1364516369ba2ac440826c269af5fc4b87c7ff720953f09043aef10; historical raw comparison remains HOLD. x64 prior individual raw/physical identity is unavailable, not bootstrapped. The fresh x86 candidate 22,185 bytes SHA-256 d2e38aeb966a8b56f5e76af0e7d87dde4b5fe1d8d6eaf5f302bba48e2632b517; x64 fresh control 32,220 bytes 67b4b6c702f5513bc3329be1d0ef1df456d66a06ee94e29b4de9461b737d3c6b and candidate 32,162 bytes fd6ed82c361d8ddd2a01b580506a7e78206689e9293af1e2da3f0b1ab5df663a. No game link or fresh historical equivalence claimed.

**Captured literal byte relationships, not a general normalization.** Separate exact raw comparisons of the two fresh pairs using the unchanged V4 reader and independent COFF reference decoder preserve the first attempted literal-model failures. x86 43 sections, 231 to 230 record slots, 311 relocations; same complete scoped caller body (51 bytes), one zero-addend E8 REL32 kind20 (operand offset 32) retargeted to the existing global signed symbol; existing global call and separate outer Max retained. First whole prediction 22,193 bytes SHA-256 81dfd7fdce6a9922bc3488d016c11f596817d70c8c58d03024bc6c05f5ce27bb refused the actual candidate (45 typed mismatch records, 2,560 raw runs/15,886 differing offsets). First HOLD receipt SHA-256 d36f1d33166632426d9a5b840f30d9bd5db59a4459580628c39e94eaf02235e2. Subsequent distinct bounded debug/checksum receipt and one final fresh-control-only literal equation, with no candidate reread in the final role, independently established the exact role-specific CodeView C13 F1 OBJNAME path-string change, full COMPILE3 record unchanged, section 2 length 216 to 208, exact record/subsection lengths and zero padding. The exact observed empirical 43-by-eight-byte section checksum table changed only its section-2 entry. Explicit derived changes to nonzero post-debug raw/relocation pointers, symbol-table pointer, debug section length and sole debug anchor aux length, plus the exact literal debug payload and checksum entry, account for all 45 original typed witnesses and all initial raw offset differences. Final prediction 22,185 bytes equals the previously recorded actual candidate SHA exactly; 72 explicit literal patches and 21,689 other bytes copied verbatim from the prior predicted image. Sealed final receipt SHA-256 b3afd5ca597977623b57cfcdcc87a3df0f04e13ff972e02f4786b7dc3c8687ff. The original HOLD is preserved, not rewritten.

Distinct x64 fresh pair: 85 sections, 360 to 359 record slots, 356 relocations. Same complete 78-byte native caller body; sole scoped E8 REL32 kind4 zero-addend operand offset 60, existing global call at 72 in its separate root and outer Max preserved. Exact own associated .pdata/.xdata raw ranges, relocation/anchor records and unwind payloads retained. First conservative whole prediction 32,170 bytes SHA-256 96e08dc4260b5d6d62cc59b38a6125ea9c0ea35702c61ee7b2307b7f6002d0b8 refused the observed 32,162-byte candidate (87 typed records, 3,140 raw runs / 22,948 differing offsets). Only within the same once-read verified buffers, the strict actual separate OBJNAME/COMPILE3/zero-padding record evidence and empirical full 85-by-eight-byte table established its own exact role-specific path-string reflow (actual section 2 length 216 to 208, not assumed from x86). The derived pointer, section-length, anchor-aux length, symbol-table pointer and slot-2-only checksum changes are 135 explicit patches; 31,414 other bytes copied verbatim from the first predicted image. Reparse and full literal candidate SHA match exactly, reproducing every original typed and raw mismatch witness. Receipt SHA-256 31c8c31f34813f3136b688f8176557a7cc239a413a6bee7fa19cac37fc25f824. Independent saved-code review confirmed scoped x86/x64 signed argument and 32-bit EAX/result handling and retained local instruction, relocation and x64 unwind evidence; no historical, FP/domain, stable storage placement, selected provider, runtime, ABI or linker qualification. Exact path literals and empirical checksum handling are not a general metadata mask or license to ignore new changes. No repeat input/build to optimize representation.

### Three-call page defaults (recipe 433)

Original PC 0x00705B70 (208 bytes, SHA-256 a8fad89da1bc528a7cd1281289808ad1dd75f988eae0b81d3cce751b4657d03d) contains three scoped Min calls at offsets 57, 96, 135. A separate single read of the previously twice raw-observed current x86 recipe433 (159,717 bytes SHA-256 076d35e46247423d88f5da95b6d5ada968b733a1490b0fc2ce25a3a3da9e7f1f) reproduced the exact prior Format Complete diagnostic summary: 331 sections, 1,874 record slots, 2,097 relocations, 4,358 typed records SHA-256 e266fa6022c1e42644be46839e9e5631d17df84a42aadb51e957415550594836. Current native root `?Interface_SetMainMenuDefaults@fnv_00705b70@@YAXDDDH@Z` section169 owner905, complete 210-byte body SHA-256 529a1f395ffe811b8b556061e305027a080c17fd71deeec9caf1425cf8064580, 17 root relocations. Exact signed stale `?MinInt@fnv_00705b70@@YAHHH@Z` slot903 has three direct zero-addend REL32 operands at 58, 97, 136. Distinct held `?_max@fnv_00705b70@@YAHHD@Z` slot904 has three at 47, 86, 125. Existing distinct global Min slot835 has three other references; no change proposed for them. The independent saved instruction review confirms both original and current native code zero-extend the incoming bytes (MOVZX, not MOVSX) before the separate held `_max(int, char)` helper, and transfer signed DWORD Min args/result at the scoped calls. The helper, byte/character domain, manager and page/Tile setter receivers and ownership/narrowing/result use outside the scalar transfer remain unqualified; do not retype or repair them based on the names. Caller receipt SHA-256 c9ad7334edd145b1e4da5d37fa5171cb8749a6276ac849673a3e911d79cf27d2. Existing Min679 native/original evidence was reused without rereading donor or original.

Separate source-only `src/fallout/interface/interface.cpp` proposal qualifies exactly the three calls at source lines 2047–2049 as `::MinInt`; preserves the existing signed global prototype at 1392, stale local declaration at 2036 now unused by these calls, separate `_max(0, char)` helper, page setters/manager/receiver and all other calls. Isolated raw blob 8eb53fc41a80e30ea5dc160de6282bde41c790fb to be8e1419d86e56ed4a06be0aa5d7e7341d1ad470, diff 1,496 bytes SHA-256 b1203fbe4a04a0242affeabd04ef24a825b16b4a9572127cf5aaf8ad1d37d71b. Both exact source-only emitted projections 251,354 to 251,360 bytes change lines 2030–2032 only. The original projection expected the preceding selected source closure count and refused the extra two source-specific generated interface support headers; subsequently verified an exact closure list with those named headers byte-identical to accepted corresponding sources. Neither x86 source generation nor native compilation was repeated; the x86 scratch was verified and the previously ungenerated x64 source overlay was prepared once. Each exact selected projection has 2,663 files including target, every other 2,662 source/header byte-identical, donor unchanged. Source-only projection receipt SHA-256 123d7509dfd92f3002b49ad94a10b0e131ee4bb6535feaf936c8c0d5467a7095. Existing accepted normalized diagnostic index row 56,185 x86 / 56,464 x64 is one unresolved occurrence each, no startup frontier membership. Conditional forecast **one name and one diagnostic row per ABI**, not three rows for the three native x86 physical references; no measured change. This proposal has not been compiled or integrated.

### Signed BSMAX page-count caller (recipes 782 / 449)

Authenticated original PC 0x00647B70 has a 33-byte signed two-DWORD Max body (signed JLE), SHA-256 8945d85ddcedff51d572ce94c845d1f6ba6318c54957040fe8a99e24149405e7, exact body in current x86 canonical existing recipe782. Mixed whole donor (108 undefined candidates plus one weak fallback, TLS-named external references, writable/uninitialized section candidates and SafeSEH slot records) remains unqualified as standalone. Original PC 0x00726530 contains one scoped direct scalar Max call at offset 176; native recipe449 current local root complete body 322 bytes SHA-256 d4a8f6507e42f536f7bb85f8bdf732d5bc0d343917e984806a1708c1a8084787, section80 owner401, stale signed namespace `?BSMAX_00647b70@fnv_00726530@@YAHHH@Z` slot400, one direct E8 REL32 operand at 202. Canonical `?BSMAX_00647b70@@YAHHH@Z` absent as a primary in that caller evidence. Original and current scoped signed scalar argument/result transfer and local metadata receipt SHA-256 b7ec33a7bd2a2d9c3c20250027c2154c1495d8b37b927b201f9948b9fa59f8bb; no FP/div/nested helper/receiver/Tile/setting/lifetime/domain or linker-selected behavior claim.

Separate source-only `src/fallout/interface/menumanager.cpp` proposal inserts the typed global signed two-int declaration in the unused blank at line646 and qualifies the sole Max call at684; existing local declaration at649 retained inert and all other source unchanged. Old blob b12061663f6345d4d2075ca6d82f65ed150662a7 to d28088205d4f4368b091c92847257605c489422c, diff978 SHA-256 c0391b9840a5b11496e25d99947fdbbe2684a5b4ea15fe9d76de42969022d0b0. Both source-only projections 39,172 to 39,211 emitted bytes, every other 2,660 of 2,661 generated source/header files unchanged and donor unchanged. Prior accepted diagnostic row 58,831 x86 / 59,103 x64, one LNK2019 each and no startup frontier membership; forecast one unique name/one occurrence each conditional on later qualification, not measured.

Isolated ordinary fresh x86 /c-only control then candidate captured byte-identical effective dependency JSON (41,243 bytes SHA-256 83955f65aee1c344c06a60c160844840a21b332a5c6cf481359bbf08547353f0), 356 ordered occurrences, 282 distinct consumed header identities, nine repeat groups; no generic dependency deduplication. Historical measured x86 unit449 79,604 bytes c9558320cc24ede79a2ce361a4136a096f47162ddcdbb1f8cf2240b003828538 differs from fresh control 79,628 bytes 1d467fbfad19e74bd47489a3ce17c8c736b5ad520d8c631973de5f7cd5ef807c; historical raw HOLD. Fresh candidate 79,607 bytes SHA-256 9dac0a348168516d593324e9031f89815660d608d551a63a59b7a7837b67f68c, no x64 compilation. Subsequent fresh pair read-only comparison has exact 227 sections, 1,037 record slots, 1,034 relocations each and unchanged complete scoped root body and association. Intended E8 points to new signed canonical undefined name but the declared same-slot rename condition fails: stale400 becomes global399, a separate `FUN_004e4430` reference at178 changes slot399 to400 while retaining its name, two unrelated root targets at254 and293 change local $SG literal names at unchanged slots11 and12. Whole same-slot model not reached; optional CodeView attribution not attempted. Raw owner record digests differ, which alone is not proof of moved owner placement. The comparison remains material **HOLD**, receipt SHA-256 7c788140afd2a30601d8bca0e330f93337e4daa25b976abd3cf6e4a984faf706; no fallback slot ordering/label alias, no reread/retry/model normalization or integration. Do not claim a measured row reduction, historical equivalence, actual canonical global selection, caller domain/storage/ABI or runtime qualification.


## Ordinary full control diagnostic and string-buffer identity follow-up (2026-12-25)

**Fresh ordinary full control, not a new integrated checkpoint.** After the isolated link-only option was found unsupported by the existing coordinated runner, a separately approved ordinary stock control cycle ran from the clean accepted source/audit worktree at 013becc9, without the isolated Min748 proposal. The existing tracked runner held its normal exclusive guard, used six compiler jobs, rebuilt every recipe and genuine native support input serially by architecture, and returned normally in about 14 minutes 6 seconds. No overrides, mock providers, forced links, game assets, executable launch or source modifications were used. Both architectures compiled 2,989/2,989 recipes with zero failures, retained the same 2,979 recipes and omitted the same 10 equivalent repeats; 41 native support inputs were included (3,020 selected objects). The complete compile and strict report comparisons matched after the explicit own-output pathname substitutions only. All 3,150 response-file lines per architecture were accounted for by the exact ordered object-root substitution, with the other lines literal: 94 existing alternate-name lines, 28 explicit library lines and the same strict options. No historical per-file object identity or fixed-roster replay is claimed.

| Fresh ordinary control (diagnostic only) | Unique unresolved names | Unresolved occurrences | Duplicate names | Duplicate occurrences | Depth-six unresolved frontier |
| --- | ---: | ---: | ---: | ---: | ---: |
| Win32 (x86) | 122,876 | 159,140 | 595 | 1,094 | 1,458 |
| x64 | 122,960 | 159,357 | 595 | 1,095 | 1,459 |

The actual complete name-and-occurrence maps and diagnostic code-count maps matched the measured u24 reports, not merely their totals. Both strict links stopped at LNK1120 with no game image. The full depth-six frontier reports, including site records, matched byte-for-byte (7,148 / 13,536 visited sections, 2,098 / 2,095 stops respectively); the raw startup and adapter-symbol lists also matched. The exact scoped Min748 stale row remains at x86 86,226 / x64 86,479. The terminal and summary are identical 1,446-byte records SHA-256 fc58ed439cdedc40452e760cc6835abc826b937956fa44def9e18a390bb9270d.

**Comparability HOLD.** The complete raw linker logs are not identical to measured u24. Independent ordered line/byte review accounts for exactly six same-length LNK2019 rows and 42 changed character bytes in each architecture (seven within a single referring function's anonymous-namespace decoration per row). All other ordered lines, all unresolved target spellings, diagnostic hints, counts and the footer are literal: x86 179,942 of 179,948 lines and x64 180,160 of 180,166. Exact changed line positions are x86 54,727 / 105,569 / 144,857 / 144,860 / 144,864 / 144,869 and x64 55,006 / 105,789 / 145,056 / 145,059 / 145,063 / 145,068. The two unrelated recipe1060 ResolveCellForm<BGSEncounterZone> rows (BSstrlen and Warning) have x86 caller decoration ?A0x3c53aa87 to ?A0x54feaf22, x64 ?A0x55fbb624 to ?A0x3d56b381. Four recipe2333 rows have x86 ?A0x691a61e2 to ?A0x4d1297bc, x64 ?A0xc4983834 to ?A0xe090ce6a: EntityPair::Add (hkpWorldAgentUtil_addAgent), EntityPair::Remove (FindEntryValue and hkpWorldAgentUtil_removeAgent), and SetupContactMgrFactories (CreateNullContactMgrFactory). None is a scoped Min748 row. The old/fresh raw x86 logs remain the same size 52,247,533 bytes but SHA-256 changes from 283a6f0665b6f0b7c646772958cfb8f3699ece02f6fc4455443a5e2dee434713 to 552635d04604806b30cfcdace8cd915002bc588fb465217225077516f344b97a; x64 52,224,935 bytes, ab1bdec2e614ed9ccec378835df4c4fe550a3a9f8a1cdec130ebe87db9c07cdb to 78128ceb5f25f45de57b2db2742890d2f265873893d67f473c991e4d5deb4e60. Actual comparison receipt 29,644 bytes SHA-256 7501ac94962af4e4ee7994067e598cdb5b9bff8727cb74ebb56bd3d7c4ad3ed2, HOLD. These are observed caller spelling differences, not proven path salt, owner identity, interchangeable code or storage. Do not normalize anonymous labels or accept a count-only match. The full candidate cycle did not launch. The integrated measured u24 checkpoint remains c04de3b4; the separate Min748, Min433, Max449 and timer proposals remain uncommitted and unintegrated.

**Current ordinary vendor observations.** The initial prelaunch check refused an existing vendor file's two-link metadata, and a subsequent metadata parser refused the multi-record vendor package control file; both earlier prelaunch HOLDs remain. No guard, permission, SDK or package content was changed. Independent review enumerated the exact selected 89 ordinary vendor paths, of which 74 are single-link and 15 have two independently accounted installed/package names. Strict paragraph-local package metadata, rather than duplicate-field flattening, established the selected package records. The successful current-epoch preflight used the ordinary selected MSVC14.44.35207 / SDK10.0.26100.0 environments and FFmpeg arch-specific dependencies. Each of the 89 selected files was hashed in one bounded read (95,761,464 bytes plus 89 EOF checks), with exact own pathname/descriptor views, named-link sets and 54 directory views. Current vendor metadata map SHA-256 86b76f6ddffb8dc78032e30eba4a1571d5ffc2d2f05489c911a82d205daf87e1, current raw path-to-content map b3e0d5309ac2af90ac701fb49889b392337ee83c0222a339bb31248bc838d281; preflight 270,013 bytes SHA-256 8397a2be602302c4a1aa3fc7d830b158e20d8f672f6c0942aa42661425e19f76. Immediate prelaunch and post-return checks independently reproduced these current selected vendor hashes and own views (115,273-byte SHA-256 a09b0783766b90838a6b81f0cacef2ce25523af23dab12febf3ccedc941f7b89; 115,268-byte c7391716307d47c260fcd6fd1679359d120bb14c93294cc7970d0fe7a077d916). All 40 protected historical metadata files remained unchanged. This does not establish historical vendor-byte equivalence, exhaustive actual linker library selection, an atomic snapshot, whole native object/storage qualification or ABI/runtime behavior. All earlier placement and incomplete metadata HOLDs remain.

### Existing string data-pointer routine, original PC 0x0044A970 (recipe 2634)

The user supplied a Ghidra library-match-conflict listing for the 45-byte x86 function at 0x0044A970: receiver in ECX, unsigned DWORD capacity test at receiver+0x18 against 16, returns the inline-address receiver+0x04 below 16, otherwise the loaded pointer from that position; EAX result and ordinary return. This is supplied listing evidence, not a fresh independently authenticated original-byte read or proof of the FID match's precise class or const qualifier. Accepted build/units.json (SHA-256 96e3b99f052037648cab6c0a0c59aeafa1c47e69c573a6a9972817e49ec68139) independently identifies the sole function record at that address and exact size: recipe2634 src/staging/blk_00440000_od.cpp, ?std_string__Myptr@FUN_0044a970_Cls@@QAEPADXZ. Existing source blob 6913142938275c14b7106c806b96cdff122e5fdf, lines 1934-1954, defines a class shell with an int prefix, pointer/16-character-array union, int size and unsigned capacity. Its existing char* member returns the pointer when capacity is at least 16 and otherwise the inline array. The source body agrees locally with the supplied listing; a nearby medium-confidence PDB comment naming _Xout_of_range is not identity evidence. No replacement routine is needed for that observed body, but the distinct receiver/storage/return types must be proven before reconciliation. Predicted ordinary widened pointer alignment would change the provider shell's offsets from x86 +4/+0x14/+0x18 to x64 +8/+0x18/+0x1c (union/size/capacity); this is a source-based prediction, not independently measured actual native layout or proof that any caller has that object.

The original-address catalog has **11 reference records, 10 distinct reference spellings** mapped to 0x0044A970. Recipe738 and recipe805 share the canonical old mutable declaration ?_Myptr@?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@QAEPADXZ: src/fallout_shared/facegen/bsfacegenmanager.cpp lines 213-228 (c_str-like pointer-returning wrapper at PC 0x0044A560) and src/fallout_shared/modelloader_decls.h / modelloader.h (declaration and pointer subtraction/copy in assign at PC 0x0044A7F0). Both recipes are selected in the prior strict response files, as is recipe2634. Neither the canonical global old declaration nor the sole original-owner spelling appears in the unresolved or multiply-defined name maps. Selection of a translation unit and absence of a name from a LINK diagnostic do not establish that particular symbol's actual native definition, resolution, owning library or call edge. The native startup frontier's three distinct modern std::_String_val helpers are different class/signature candidates (const char 34 providers/2 sites, mutable wchar_t 2/3, const wchar_t 3/1); the frontier's "multiple native providers" classification is not a LINK duplicate-definition diagnostic. Do not equate these by the substring _Myptr.

Actual accepted u24 strict diagnostic family: exactly **10 unresolved names / 10 LNK2019 rows / 10 diagnostic occurrences per ABI**, no corresponding duplicate names/rows. Nine names have the exact PC mapping above; recipe1051 StringAssignmentOps is the unaddressed lookalike and remains unqualified. The row numbers below refer to the raw accepted logs, not a count of physical call instructions.

| Recipe / referring function | x86 row / exact unresolved spelling | x64 row / exact unresolved spelling |
| --- | --- | --- |
| 483 GetCharacterPointerChecked | 65497 / `?std_string__Myptr@FUN_007aafb0_Class@@QAEHXZ` | 65769 / `?std_string__Myptr@FUN_007aafb0_Class@@QEAAHXZ` |
| 1048 AssignSubstring | 103621 / `?_Myptr@?$basic_string@DU?$char_traits@D@std@fnv_0044a580@@V?$allocator@D@23@@std@fnv_0044a580@@QAEPADXZ` | 103844 / `?_Myptr@?$basic_string@DU?$char_traits@D@std@fnv_0044a580@@V?$allocator@D@23@@std@fnv_0044a580@@QEAAPEADXZ` |
| 1048 ResizeString | 103627 / `?_Myptr@?$basic_string@DU?$char_traits@D@std@fnv_0044a880@@V?$allocator@D@23@@std@fnv_0044a880@@QAEPADXZ` | 103850 / `?_Myptr@?$basic_string@DU?$char_traits@D@std@fnv_0044a880@@V?$allocator@D@23@@std@fnv_0044a880@@QEAAPEADXZ` |
| 1048 StdString::Replace | 103792 / `?_Myptr@StdString@@QAEPADXZ` | 104015 / `?_Myptr@StdString@@QEAAPEADXZ` |
| 1048 GrowString::ResizeBuffer (x86 catch-labelled reference) | 103816 / `?std_string__Myptr@GrowString@@QAEPADXZ` | 104039 / `?std_string__Myptr@GrowString@@QEAAPEADXZ` |
| 1048 ReplaceSubstring | 103823 / `?_Myptr@?$basic_string@DU?$char_traits@D@std@fnv_007ab0a0@@V?$allocator@D@23@@std@fnv_007ab0a0@@QAEPADXZ` | 104046 / `?_Myptr@?$basic_string@DU?$char_traits@D@std@fnv_007ab0a0@@V?$allocator@D@23@@std@fnv_007ab0a0@@QEAAPEADXZ` |
| 1051 InsertText::assign (unaddressed) | 104000 / `?std_string__Myptr@StringAssignmentOps@@QAEPADXZ` | 104223 / `?std_string__Myptr@StringAssignmentOps@@QEAAPEADXZ` |
| 2634 ContainsPointer | 151373 / `?_Myptr@?$basic_string@DU?$char_traits@D@std@fnv_0044ab90@@V?$allocator@D@23@@std@fnv_0044ab90@@QAEPADXZ` | 151574 / `?_Myptr@?$basic_string@DU?$char_traits@D@std@fnv_0044ab90@@V?$allocator@D@23@@std@fnv_0044ab90@@QEAAPEADXZ` |
| 2634 EraseRange | 151418 / `?PtrAt@FUN_0044a690_cls@@QAEPADXZ` | 151619 / `?PtrAt@FUN_0044a690_cls@@QEAAPEADXZ` |
| 2645 FindSubstring | 153166 / `?GetBase@FUN_005103d0_cls@@QAEIXZ` | 153364 / `?GetBase@FUN_005103d0_cls@@QEAAIXZ` |

None of these ten unresolved family names is a depth-six unresolved frontier stop. Source/catalog anchors at 0x0044A600/0x0044A613 are within AssignSubstring (PC 0x0044A580, 182 bytes), 0x0044A6D9 within EraseRange (0x0044A690, 148 bytes), 0x0044A89D within ResizeString (0x0044A880, 52 bytes), 0x0051042A within FindSubstring (0x005103D0, 212 bytes). Containment is not native call-site or original receiver ABI authentication.

**Reconciliation remains held.** Recipe1048 src/fallout_shared/tesobject.cpp lines 3089-3147, namespace fnv_007ab0a0 ReplaceSubstring, is the strongest source-level candidate for a focused next investigation: it has a typed container-proxy pointer, pointer/inline-buffer union and unsigned size/capacity fields rather than the other raw fixed-offset shells. The source-predicted natural layout can be compared against the existing provider; the actual selected owner, caller and receiver storage, allocator/lifetime, pointer bounds and nested string helpers still need proof. No binding or proposed code change yet. Other specific holds: AssignSubstring uses a padded pointer shell and unrelated AnimIdle/GetSection cast (predicted widened capacity differs), ResizeString writes a hardcoded receiver+0x14, EraseRange uses seven raw ints, ContainsPointer lacks an established capacity field, StdString uses a raw character buffer without a declared typed pointer union, and GrowString has separately widened pointer/padding and allocation/exception-sensitive behavior. Recipe483's GetCharacterPointerChecked and recipe2645's GetBase/FindSubstring carry a 32-bit integer pointer-shaped result and arithmetic even on x64; do not silently rebind/truncate or retype the caller. Recipe1051 src/fallout_shared/tesobject_ob1_variant.cpp lines 4305-4311 and 4358-4379 casts InsertText receivers to a distinct StringAssignmentOps interface with no exact 0x0044A970 catalog mapping; its existing data() has typed threshold behavior but does not prove that this unresolved edge is address-identical. The apparent mutable declaration is not by itself proof of the original function's const qualification or full object layout. Next verification, if separately scoped, should examine the actual selected recipe2634 member/provider metadata and one true owned typed caller, with exact original/source call/receiver/width and lifetime evidence. No alias, new implementation, object/original reread, compilation, source integration, row reduction, security-defect, ABI or runtime claim follows from this source/catalog/link-text inspection.


#### Further receiver provenance for ReplaceSubstring (PC 0x007AB0A0)

The exact accepted tracked source/catalog investigation narrows, but does not resolve, the receiver question. Recipe1048 owns the sole function record at 0x007AB0A0 (392 bytes). Its local fnv_007ab0a0 specialization in src/fallout_shared/tesobject.cpp lines 3079-3148 has empty modeled char_traits and allocator templates, a void* proxy, pointer/16-byte-inline-array union and two unsigned DWORD size/reserve fields. There is no tracked named construction, destructor/allocator ownership definition or other use of that exact specialization outside this local definition in the bounded search. ReplaceSubstring itself neither establishes the active union member nor reads or initializes the proxy. Its non-const char* _Myptr declaration has no local implementation. The six written _Myptr expressions are one internal const-source offset subtraction narrowed to unsigned int (3124), two mutable-pointer expressions for the move before growth (3134), two further mutable-pointer expressions for the move after successful _Grow (3141), and one mutable copy destination (3142). The latter copy still consumes const char* src; _Eos follows successful growth/copy and the ordinary path returns this, whereas the internal-source path returns the separate Replace result. These are source expressions, not authenticated original or native call counts, evaluation order, reallocating storage lifetime, pointer-domain or actual ABI proof.

The sole outside catalog reference to 0x007AB0A0 is recipe483 ?ReplaceSubstring@MessageMenuHandler@@QAEXPAX00I@Z. Its caller at original PC 0x007AAF80 (46 bytes), src/fallout/interface/menus/messagemenu.cpp lines 483-499, is the separate empty MessageMenuHandler shell with three void* parameters and a void result. It forwards those arguments plus BSstrlen(_Ptr) and discards the source-level return. This differs from the typed recipe1048 unsigned position/count, const char* source, unsigned source count and pointer return. BSstrlen itself has the separate original catalog address 0x0044A670 (17 bytes, recipe782); the wrapper declares BSstrlen(void*) while the existing mapped function has a const char* input. No genuine constructed receiver of MessageMenuHandler is shown in the bounded exact-name source search. The void/pointer source shell cannot establish the original argument or return semantics by itself. The user subsequently supplied the full original listing at 0x007AAF80-0x007AAFAD inclusive (46 bytes): the wrapper saves ECX at 0x007AAF84, loads the third stack DWORD [EBP+0x10] and pushes it for the length call at 0x007AAF8B to 0x0044A670, then adds 4 to ESP. It pushes EAX length and the third, second and first arguments at 0x007AAF93/0x007AAF97/0x007AAF9B/0x007AAF9F, restores the saved ECX at 0x007AAFA0 and directly calls 0x007AB0A0 at 0x007AAFA3. The epilogue resets the frame with MOV ESP,EBP and POP EBP, then RET 0xC at 0x007AAFAB, with no instruction overwriting EAX after the target call. Thus the original listing mechanically preserves the target's EAX through this wrapper, unlike the void source declaration's discarded result; it does not establish what the target's EAX semantically represents, whether the first two DWORDs represent scalar values, or the target's own stack cleanup (the wrapper restores its frame). These are user-supplied original listing observations, not an independently reopened or authenticated original file. Actual receiver owner/lifetime and native argument/return representation remain unresolved. The supplied original wrapper XREFs are FUN_007a8e60:0x007A90B7 and FUN_007aa720:0x007AA9BB/0x007AAD4F.

Two distinct recipe483 reference spellings at 0x007AAF80 add useful upstream anchors, not proof of a shared native owner: ?std_basic_string_char_std_char_traits_char_std_allocator_char_replace@Text@MessageCreation@@QAEXIIPBD@Z and ?std_basic_string_char_std_char_traits_char_std_allocator_char_replace@ActionMenuText@@QAEXIIPBD@Z, each taking unsigned, unsigned, const char* in the tracked source. In the same file (blob b5b07fe9d220aa55cc0f3716e1b7b519b1363593), MessageCreation::Text at 538-549 models an unsigned allocator field, raw 16-character array, unsigned length/capacity, and const-char-pointer constructor/destructor declarations; the local object at 626 has a find/substr/hotkey replacement call at 627-631. ActionMenuText at 824-834 instead has a char* and six unsigned DWORD fields, with separate constructor/destructor declarations; modeled local objects at 938 and 989 have analogous calls at 943 and 994. These are distinct source-modeled local constructions/calls, not construction of the typed 0x007AB0A0 specialization or proof that their owners, allocator field, size/alignment, heap-versus-inline layout or lifetimes are interchangeable. In particular, predicted normal pointer widening of the ActionMenuText shell and the typed proxy/union specialization is different from the fixed unsigned/raw-array Text shell.

The exact local reference maps also retain separate nested helper holds. _Inside(const char*) maps to 0x0044AB90, whose existing ContainsPointer(char*) source shell shows a raw 20-byte fill and size, not proven capacity storage. _Grow(unsigned,bool) maps to 0x0044A8D0, whose separate owner at lines 1049-1077 uses hardcoded receiver+0x18 reserve and +0x14 size and distinct ResizeBuffer/_Tidy/_Eos calls. _Eos maps to 0x0044A880, whose existing ResizeString writes the fixed receiver+0x14. The local _Tidy is a declaration, not a use in this body or an exact local catalog mapping. Local pointer-returning Replace(unsigned,unsigned,basic_string*,unsigned,unsigned) maps to 0x007AB250 (821 bytes), represented by StdString::Replace returning a reference and taking a distinct StdString& with a raw character-buffer shell. The local move signature void(char*,unsigned,const char*,unsigned) maps to 0x0044D580 (45 bytes), whose existing forwarder uses four void* arguments; the local void copy signature maps to 0x0044CCD0 (45 bytes), whose existing function returns char*. None is an authenticated binding. GrowString::ResizeBuffer at 0x0044AA10 and fopen_0044a730 have separate padded pointer/string shells and allocation, exception and teardown behavior. Matching address or two apparent scalar/pointer fields cannot establish equivalent receiver storage or allocator ownership, particularly with x64 natural widening.

The supplied 0x007AAF80 listing now establishes the mechanical receiver/argument forwarding and EAX preservation described above; its upstream XREFs remain useful original checks for the true receiver, position/count semantics and caller result use. Separately, the user initially supplied decompilation for FUN_007AAFB0 suggesting a pointer-shaped return, then supplied the complete original 44-byte listing and its caller listing described below. These establish the local original pointer-shaped result and normal stack-local lifetime sequence, but not an actual selected native provider or complete ownership/lifetime of the corresponding native caller or nested helpers on either architecture. No original or object reread, native trial, source edit, implementation, alias, new binding, linker reduction, ABI/runtime or security conclusion follows. The previous string-family and ordinary control HOLDs and integrated measured table remain unchanged.


#### Checked-character return and normal local lifetime (PC 0x007AAFB0)

The user subsequently supplied the complete original 44-byte listing at 0x007AAFB0-0x007AAFDB inclusive. It saves ECX, uses an unsigned comparison of index with the DWORD at receiver+0x14 (JBE bypasses the 0x00EC7C56 call), calls 0x0044A970 directly at 0x007AAFCE, adds the stack index to EAX at 0x007AAFD3, and returns with RET 4. This is pointer-shaped arithmetic and one argument cleanup, not a conclusion about the error helper's semantics or a newly independently authenticated original file. The supplied complete original caller listing at 0x007AA110 is stronger evidence for use and normal lifetime: LEA ECX for the same local at EBP-0x30 (0x007AA1EA), constructor call 0x007AA1ED to 0x0044A4C0 with the result of a separate input helper, same local receiver at the bound call 0x007AA20E to 0x00825C00, push index at 0x007AA21B and same local LEA ECX at 0x007AA21C, direct call 0x007AA21F to 0x007AAFB0, immediately MOVSX EAX,byte ptr[EAX] at 0x007AA224 and push for _toupper at 0x007AA228. On the observed normal path the same local is passed in ECX at 0x007AA278 to the destructor call 0x007AA27B targeting 0x0044A540; the outer routine returns a separate AL flag. This supplies a normal stack-local construction/use/destruction sequence and immediate signed character dereference of the returned address in the original x86 listing. It does not prove exceptional cleanup, actual heap/inline storage or allocator behavior, the bound helper's meaning, or native object identity.

The exact accepted catalog agrees with the caller address and size: recipe483 ?HandleKeyInput@KeyMenu@@QAE_NH@Z at 0x007AA110, 399 bytes; sole catalog owner at 0x007AAFB0 is ?GetCharacterPointerChecked@FUN_007aafb0_Class@@QAEHI@Z, 44 bytes. Its scoped caller reference is instead ?GetCharacterPointerChecked@KeyString@@QAEAADI@Z at that address. The same source src/fallout/interface/menus/messagemenu.cpp lines 676-689 has a KeyString shell with int allocator field, typed 16-character-array/pointer union, unsigned length/capacity, constructor(const char*), destructor, unsigned bound method and char& GetCharacterPointerChecked(unsigned int). At 712-745 KeyMenu::HandleKeyInput constructs scoped KeyString text from a separate input helper at 733, tests its unsigned bound at 734, uses toupper(text.GetCharacterPointerChecked(index)) at 736, and lets the local lifetime end before returning the bool handled. This is a specific modeled local construction and source-level reference-return use consistent with the supplied original lifetime and pointer/byte transfer. The distinct original-owner shell at 503-532 instead stores six raw ints, declares an int std_string__Myptr() and returns the pointer-shaped sum as int. A 32-bit integer result in the native x64 source declaration cannot represent a full pointer. The predicted ordinary KeyString union/length/capacity offsets (+4/+0x14/+0x18 x86, +8/+0x18/+0x1c x64) would align with the typed existing 0x0044A970 provider shell; these are source predictions, not measured native layout or proof of the same constructed object.

The existing strict u24 reports have five exact scoped one-count LNK2019 names/rows per architecture for this lane and its local lifetime/bound dependencies, no duplicate names among those five and no corresponding depth-six unresolved frontier stop:

| Scoped recipe483 name | x86 diagnostic row / spelling | x64 diagnostic row / spelling |
| --- | --- | --- |
| Stale integer _Myptr | 65497 / ?std_string__Myptr@FUN_007aafb0_Class@@QAEHXZ | 65769 / ?std_string__Myptr@FUN_007aafb0_Class@@QEAAHXZ |
| KeyString constructor | 65518 / ??0KeyString@@QAE@PBD@Z | 65790 / ??0KeyString@@QEAA@PEBD@Z |
| KeyString destructor | 65519 / ??1KeyString@@QAE@XZ | 65791 / ??1KeyString@@QEAA@XZ |
| KeyString bound | 65520 / ?FUN_00825c00@KeyString@@QAEIXZ | 65792 / ?FUN_00825c00@KeyString@@QEAAIXZ |
| KeyString checked-character reference return | 65521 / ?GetCharacterPointerChecked@KeyString@@QAEAADI@Z | 65793 / ?GetCharacterPointerChecked@KeyString@@QEAAAEADI@Z |

The first names the separate int-returning FUN_007aafb0_Class::GetCharacterPointerChecked as referrer; the last four name KeyMenu::HandleKeyInput. The first row is already included in the ten-name string family above; the five-row scope is not five additional global names or physical call counts.

The exact KeyString constructor map is 0x0044A4C0 (58-byte sole catalog owner recipe2634 ??0FUN_0044a4c0@@QAE@PBD@Z). Its existing tracked source at 6488-6516 constructs a different StringBase125(Allocator125()) and calls existing fopen_0044a730(false,0) and AssignCString. The canonical constructor itself has a material strict duplicate owner: x86 LNK2005 row652 / x64 row651, recipe2634 already defined in recipe1051 tesobject_ob1_variant (??0FUN_0044a4c0@@QAE@PBD@Z / ??0FUN_0044a4c0@@QEAA@PEBD@Z). The recipe1051 source at 4669-4699 uses a distinct BxStringVal base, typed storage and reinterpret-cast BxString assignment. Their actual selected ownership and allocator/construction behavior must not be collapsed by the name. The KeyString destructor map is 0x0044A540 (23-byte sole catalog owner recipe1048 std_string_destroy), whose existing fastcall pointer-root source at 249-264 calls a separately declared _Tidy(true,0), not a proven native KeyString destructor or matching allocator. The bound map is 0x00825C00 (17-byte sole catalog owner recipe613 GameTimerRecord::GetTime in src/fallout_shared/animation.cpp 2369-2373, returning iLastTime); the catalog has 280 reference records/211 distinct spellings for that address. Do not identify the string's bound behavior or alias the timer-class native method because the original caller uses this address. Likewise the constructor address has 54 mapped records/41 distinct spellings, the destructor 14/12; neither is authority for blanket aliasing.

This checked-character lane now ranks ahead of the broader ReplaceSubstring shell as a possible narrow future reconciliation: the existing 0x007AAFB0 body could be reviewed for ownership on the existing KeyString::GetCharacterPointerChecked(unsigned int) char& declaration, preserving its bounds condition, actual existing _Myptr data-pointer transfer and full-width return, rather than a new replacement implementation or integer reinterpretation. No change is proposed or applied here. Actual unique selected provider metadata, constructed native KeyString receiver layout, signed-byte caller use, constructor duplicate ownership, destructor/allocator/lifetime and separate bound helper evidence still need independent qualification before any binding. Do not retype other aliases, use the duplicate constructor as a shortcut or assume the original function's const qualifier. All ordinary control, string, object/storage and prior candidate HOLDs remain. Measured integrated u24 counts are unchanged; work is paused without any revised native trial, source integration or runtime claim.

### Isolated native candidate: ReplaceSubstring buffer access (recipe 1048)

Based on ba68fa3d, with getter checkpoint 97ede84c. Native-only member definitions
for fnv_007ab0a0 use its own proxy, 16-byte union, unsigned size and capacity.
No global string alias or change to the matching recipe. The six getter calls in
PC 0x007AB0A0 and each retained caller agree. The x86 getter matches all 45 PC
bytes at 0x0044A970. The inside test (0x0044AB90), size/terminator write
(0x0044A880) and single-character assignment (0x0044A8C0) match after accounting
for the verified call relocations. Both native callers retain their original
instructions and references. Run `py -3 -B tools/test_replace_string.py` for
the isolated x86/x64 /Od and /O2 storage, range and terminator tests.

Strict local relinks replacing only 1048 in each u24 response file removed
_Myptr, _Inside, _Eos (fnv_007ab0a0) and std_char_traits_char_assign
(fnv_0044a880). No additions or other count changes: x86 122876 -> 122872,
x64 122960 -> 122956 unresolved, 595 duplicate names each. Neither link
produced a game. None of these symbols was a u24 depth-six stop. This is not
a fresh integrated build or proof of the surrounding allocation, growth or
replacement operations. The separate global c_str wrapper (0x0044A560) was
not missing under this name and remains unchanged.

### Isolated native candidate: hkArrayUtil reserve methods

The Content Tools metadata supplied a type-name lead only. The signatures
come from include/hkArray.h. The PC bodies and recipe 1742 identify _reserve
(0x00C908C0) and _reserveMore (0x00C90940, also labeled ResizeAudioStream).
The native memory provider handles the two exact class methods only. No
legacy free-function aliases, external libraries or SDK code were added.
Both targets call allocator slots 3 and 5, copy only live elements from
borrowed storage, and use the allocator-adjusted byte count for capacity.
The allocator smoke test passed for both targets including empty, borrowed,
rounded and owned growth. The compiled calls were counted from relocation
sites (54 + 32 per target, including local sections), not runtime invocations.

Replacing only the native Havok memory object in each prior substring
candidate response file cleared two names (29 + 21 occurrences) per target:
x86 122872 -> 122870, x64 122956 -> 122954. No other diagnostic name or
occurrence changes, 595 duplicate names per target, both still LNK1120.
Neither class method was a u24 depth-six stop. This is a local strict
relink using retained inputs, not a clean rebuild or game startup test.

### Win32 shader viewer: source texture name

The shade viewer already resolves (0142 to 1571). In recipe 0918, match
the const char* (void*) call expected by 0127, 0129 and 0139. PC 0x00C4BB40
queries virtual slot +8, walks the RTTI parent chain (+4) for NiSourceTexture
(0x011F444C), and borrows the platform handle (+0x34) or returns null.
Use the existing descriptor in 1519. The staging integer-return variant
in 2760 remains separate pending caller review.

The x86 renderer-targets smoke passed for direct and derived sources, a
rendered texture, null, distinct filenames, reference counts and D3D9/9Ex
readbacks. The strict retained-input relink replacing only 0918 after the
array checkpoint removed the getter and private descriptor (3 + 1 mentions):
122870 -> 122868 unresolved, 595 duplicates unchanged, no other name or
occurrence changes. Still LNK1120; not a clean build or gameplay test.

### Win32 collision shapes: convexity and single-child access

PC shape vtable slot 5 is false (0047C850) on the base and true (00B606E0)
on hkpConvexShape. RTTI ancestry matched that distinction across 32 PC
types and 34 preview plug-in types. No plug-in code or data is linked.
All 18 affected units compiled. COFF comparison found 32 base and 16
convex references across their tables (including repeated tables), all
in slot 5; other entries are unchanged. Win32 allocator smoke including
collision dispatch passed. Strict retained-input link: 122868 -> 122867
unresolved (-18 mentions).

PC single-container table 010C6FD0 slots 1/2/3/5 return one, key zero,
the invalid key and the borrowed child at +4 respectively. Recompiled
2152, 2172, 2207 and 2819; each table now overrides the count and the
three getters resolve. Checked field offset and argument cleanup (ret 4
and ret 8) in the Win32 output. The general container remains separate.
Strict retained-input link: 122867 -> 122864 (-12 mentions); no other
name or occurrence changes in either pass, duplicates 595, still LNK1120.
Next: radio list ownership and shutdown; defer general container methods
until their collection overrides have been checked.

### Win32 radio shutdown and conversation lists

PC 00832010 refreshes receivers (008329A0), destroys station contents
and clears the station, receiver and ID lists in order. 00470470 owns
list nodes, not pointed-to objects. The receiver handle destructors do
not stop playback; refresh explicitly stops and releases the sound.
00836030 distinguishes equal conversation pointers during direct station
destruction. Shutdown separately deletes and clears the current conversation
first, as in the PC code. Conversation cleanup (0083B930) deletes items
before promoting the next node. The globals retain their initializer order.

Rebuilt 11 Win32 units. tools/test_radio_shutdown.py passed /Od and /O2
with isolated playback and dialogue counters, including duplicate receiver
references, list aliasing and repeated shutdown. Not a playback test.
Strict retained-input link: 122864 -> 122807 (-57 names, -80 mentions);
no additions or changes to surviving counts, 595 duplicates, still LNK1120.
Depth-six WinMain unresolved set: 1458 -> 1431, no additions.
All 128 BSCore combinations rechecked, no duplicates. Eight libraries
5644 -> 5630; with the 14 Gamebryo providers 5537 -> 5523. The seven
new dependencies outside BSCore have compiled providers in Fallout units
0413 (refresh and two destructors), 0418 (dialogue item destructor) and
1680 (three lists). Next: inspect response destruction inside 0418.

### Win32 Havok direction rotation

The two typed hkVector4_setRotatedDir forms have 22 calls across 12
units, matched to PC 00C7F700. Unit 1776 now uses the three-column
hkRotation (offsets 0/16/32) and writes all four lanes in the original
(Y + X) + Z order. Both entries use ret 8. No quaternion or untyped
overloads changed. tools/x64/havok_rotate_smoke.cpp passed /Od and /O2
for a non-symmetric matrix, in-place operation and cancellation order.
Strict retained-input link: 122807 -> 122805 (-12 mentions), no other
name or occurrence changes, 595 duplicate names, still LNK1120.

### Win32 dialogue lifetime and save-stream methods

* 0030, 0363, 0418, 0419, 0420, 0590 and 2688: share the response layout,
  typed response lists and the default constructors. PC 0083D1E0 leaves
  +24 untouched, unlike the null-source branch of 0083D280. 0083C750
  destroys voice then text. Both actors and conversations call 0083CF40
  to read an item and 0083D0D0 later to resolve the speaker form.
* 0083D490/0083D550 truncate each length to a byte in the legacy stream.
  The 0083D740 form-buffer reader instead uses 16-bit lengths and
  restores the flag and three forms. The game LoadString method is now
  declared before Windows headers in this unit; both COFF calls reach
  the 0585 provider. 008579B0/008579E0 use overlap-safe copies through
  the cursor at +14; 00857BD0 advances it, 00825C00 returns it.
* tools/test_dialogue_response.py passed /Od and /O2, including lengths
  0, 255, 256 and 257, both copy directions, response selection and a
  form-buffer record with test-only ID decoding and registry. Radio
  cleanup reran cleanly. This is not a real save or game startup test.
* Strict retained-input link: 122805 -> 122776 -> 122770 -> 122765
  (-40 names, -123 mentions), no additions, 595 duplicates unchanged,
  still LNK1120. Depth-six startup set unchanged at 1431. All 128
  BSCore combinations remained duplicate-free; eight-library count
  5630, 5523 including the Gamebryo providers. The five-argument
  response constructor is one consolidation, not an implementation:
  its two callers now request the same unresolved name. Its string
  transformation and voice-path builder still need independent checks.

### Win32 Havok matrix multiplication

PC 00C7F750 is a separate entry from 00C7F700 but uses the same SIMD
lane operations. Matched four solver packet calls in 2242 (00D9F6F0)
and one each in 2418 (00D4D860) and 2425 (00CACF80). Both new methods
in 1776 return with ret 8. /Od and /O2 rotation tests passed extended
to in-place matrix multiply and consecutive 48-byte packet matrices.
Strict retained-input link: 122765 -> 122763 (-2 names, -3 mentions),
no other count changes, 595 duplicate names, still LNK1120.

### Win32 conversation and response list navigation

PC 0083B9A0 / 0083B9F0 check for an item, whereas 0083C7E0 advances
on a non-null node even if its item is null. 0083C820 borrows the
item and 0083C8A0 preserves the cursor on a miss. Connected the
radio, mobile, companion and map callers without transferring ownership.
Dialogue and radio tests passed /Od and /O2, including a shared read
through a null-valued node and repeated end-of-list advances.
Six rebuilt units on the same 3020-object strict input: 122763 ->
122750 (-13 unresolved, -18 mentions), no additions, 595 duplicates
and 1431 depth-six blockers unchanged. Still LNK1120. Next: verify
the topic-info, topic and quest field reads on DialogueItem.

### Win32 topic and info reads

* Seven rebuilt units. The four emitted getters match the PC bytes
  for 0084E3A0, 0044EDB0, 00825C00 and 009611E0. NPC activation at
  00608365 reads the info, not a topic or a deallocation. 00762860
  uses the selected topic (+28, 0045CD60), not the original (+1C).
* 00619DF0 reads mask 1 at +25 for both info goodbye and topic rumor
  remapping; 00579200 reads mask 8 there on info for script timing.
  The compiled predicates match those offsets and masks, not all
  instruction encodings. Win32 /Od and /O2 tests covered all 256
  values with opposite topic/info flags in isolated fixtures, the
  three item pointers and radio cleanup. Not an in-game script test.
* Strict retained link 122750 -> 122739 (-11 names, -18 mentions).
  No additions, 595 duplicate names, 1431 depth-six blockers, LNK1120.
  Next: separate the duplicate actor and mobile header definitions.

### Win32 actor and mobile header ownership

* Native units 0255 and 0382 own the eight actor routines and the one
  mobile position routine respectively. 0254 keeps the list accessor.
  0258, 0259 and 0264 no longer emit the same ten definitions through
  case-insensitive local header includes. All 22 mapped routines outside
  0382 kept their instruction bytes, relocation offsets and targets
  (nine changed compiler-generated string labels had identical data).
* 008AE4C0 uses 00436AA0 three times for the position at +30. Read
  data.Location directly instead of casting the mobile to TESTopicInfo.
  tools/test_mobile_position.py passed /Od and /O2 with isolated inputs
  for walking, missing water, rotating scratch storage and height limits.
* Strict retained link: 595 -> 585 duplicate names (-33 occurrences);
  same 122739 missing names with 130 fewer mentions. Depth-six set
  unchanged (1431). Still LNK1120. Next: Actor movement mode slot 8.

### Win32 actor move modes

* PC 008846E0 returns zero without a mover (+190), otherwise dispatches
  slot 8. ActorMover uses 009DDB70 (cached +3C, or +34 masked by FF00
  via 009DD130 when +70 is set). PlayerMover uses 009185E0 (+94).
  Retain the nonvirtual player getter for folded non-mover callers.
  Checked 20 actor reads and 13 preference reads against PC calls.
* Rebuilt 13 units. The first generator pass skipped existing AI task
  normalization and introduced eight names. Rejected that pass. The
  corrected object references one global queue predicate. Explosion,
  container and talking activator code and relocation targets unchanged.
  tools/test_mobile_position.py passed /Od and /O2 including null mover,
  path failure and the player override using isolated receivers.
* Strict retained link 122739 -> 122735 (-4 names, -11 mentions),
  no additions, 585 duplicate names and 1431 depth-six blockers
  unchanged. Still LNK1120. Next: Havok entity reference ownership.

### Win32 Havok entity and character-state references

* 2245, 2365, 2520, 2521, 2530: two retains (00C90510) and eight
  releases (00C905B0) use inherited hkReferencedObject methods. The
  corresponding object code stayed unchanged except for relocation
  targets. Remove the separate forwarding definition from native 2774.
* 00C6DA50 lazily assigns the zero-filled 01267BB8, registers seven
  states and holds a reference. 00C6D340 releases without clearing.
  RefPtr retains before release, including self-assignment. Its code
  bytes stayed identical with typed targets. The state constructors,
  registration and two external method tables still need work.
* Win32 allocator smoke passed. tools/test_havok_state_refs.py --build
  <native-x86-build> passed /Od and /O2 using generated RefPtr, the
  allocator, router and native reference service. Covered unowned
  storage, replacement, sole-owner reassignment, null and last release.
  Not a live controller test. No extracted tools or assets linked.
* Strict retained link 122735 -> 122730 (-5 names, -9 mentions),
  duplicates 585 -> 584, no additions. Depth-six set unchanged (1431).
  Still LNK1120. Next: inspect construction at 00CBC460 and registration at 00CBC4E0.

### Win32: character state manager and context transitions

* PC 00CBC460/4A0 initialize and release eleven slots at +08 (size 34 hex).
  Use the native referenced base, keep 00CBC4E0 registration (retain
  before release), and use the allocation header and thread heap for
  deletion (00CBC520). No external 010C9194 table. 00CBC510 borrows a
  slot. 00CA9610 looks up the old and new states separately around the
  transition. Seven registrations and seven caller releases in 2774.
* Rebuilt 2428, 2430, 2774, 2786. tools/test_havok_state_refs.py --build
  <native-x86-build> passed /Od and /O2, including all eleven slots,
  sole-owner reassignment, shared states and one 52-byte manager free.
* Strict retained Win32 link: 122730 -> 122725 (-5 names, -7 mentions);
  no additions, 584 duplicates and the 1431 depth-six set unchanged.
  Still LNK1120. Next: controller calls to 00CBC510 and 00933810.

### Win32: borrowed current character state

* 00933810 reads controller +3EC and +3F0; 009337B0 checks the result
  and calls slot 3 on a second lookup. The controller update calls at
  C73233, C73A7B, CD4877 and CD449D use state slot 8 with the complete
  controller. The five CA9600 calls from C73170 use context +3E0.
* Rebuilt 0385, 2704, 2796, 2799 with offset assertions. The Move
  instructions were unchanged with all eight references redirected.
  Verified lookup offsets in the compiled helper. Not a gameplay test.
* Strict retained Win32 link 122725 -> 122718 (-7), no additions,
  584 duplicates unchanged, same 1431 depth-six blockers. LNK1120.
  Next: CA96A0 context update and remaining CA9600 state-ID reads.

### Win32: context ID, state update and embedded lifetime

* 00926490, 00928880, 005C0880, 00C6D120 and 00C70B60 read the state
  ID through context +3E0, 00C711D0 via listener -30. CA96A0 looks up
  the state twice if IDs still agree, not a reference time step. Five
  rebuilt units, no caller instruction changes. 122718 -> 122714 (-4).
* PC CA9580, CA95E0 and CA9810: retain and release the manager once,
  return standalone context memory to the thread heap. Controller views
  at C741E0 and C705C0 now use that base. Verified both secondary delete
  adjustments (-3E0) and controller-specific aligned game deallocation.
  MSVC reused 8 bytes of tail padding; reserve it explicitly to preserve
  +410 listener, +480 surface field and +594 reference. Other controller
  bases, full constructor and destructor still incomplete.
* Rebuilt 33 Win32 entries. tools/test_havok_state_refs.py --build
  <native-x86-build> passed /Od and /O2 with the generated context and
  manager, checking defaults, transitions, changed-state early out and
  same-slot replacement. Velocity filter and gameplay not exercised.
  122714 -> 122708 (-6). Neither strict link added errors; same 584
  duplicate names and final depth-six set of 1431. Still LNK1120.
  Next: climbing and flying state dispatch and C6CBA0 pending state.

### Win32: climbing and flying character states

* PC RTTI and all nine slots at 010C4944/010C496C identify climbing and
  flying (IDs 3/4). Both allocate eight bytes and return through the
  thread heap. Climbing dispatches CD3C20; A89AF0 returns immediately.
  Ten C6CBA0 calls verified across six routines, all preserved in COFF.
  Seven registrations remain. No executable data or external tables used
  for these two states.
* 12 rebuilt entries, strict 122708 -> 122702 (-6), no new missing names
  or changes to the 584 duplicates or 1431 depth-six blockers. LNK1120.
  Generated manager,
  context and controller-state smoke passed /Od and /O2 for pending
  state zero, sentinel 11, climbing flags/vertical velocity and an
  unchanged flying controller. No gameplay or world simulation tested.
  Next: remaining five state constructors and update dispatch.

### Win32: seven native character-state registrations

* 00C6DA50 now constructs all seven in PC order (0,5,1,2,3,4,6).
  Ground and air use distinct +8 fields (true and 2000.0f). Their
  member updates and the three controller-only updates replace the
  remaining table initializers from the CC staging variants. No new
  runtime dependencies on the game image or Content Tools.
* Checking emitted code caught value-initialization overwriting the
  heap size at +4, including for climbing and flying. User-provided
  constructors preserve the allocation header in all seven cases.
  tools/test_havok_state_refs.py --build out/states8/x86 --check-dispatch
  verified all seven nine-slot tables and registration handoffs; /Od
  and /O2 ran the reference, transition, climbing/flying and sized-free
  checks. The other five updates were not run in a simulated world.
* Seven units rebuilt; strict 122702 -> 122691 (-11), no new names,
  unchanged 584 duplicates and 1431 depth-six blockers. Still LNK1120.
  Next: the full-controller state ID getter at 005C0880.

### Win32: character controller state ID

* All 23 calls to 005C0880 pass the full controller. The getter calls
  00CA9600 on its +3E0 context and reads the current ID at +3F0. Nine
  Win32 objects preserve all 23 call offsets and the getter body.
  No changes to movement conditions, previous state or reference counts.
* Strict link 122691 -> 122680 (-11), no additions, same 584 duplicate
  names and 1431 depth-six blockers. Still LNK1120. Rebuilt BSSystem
  (23 members), checked all 128 combinations containing it and the
  combined Gamebryo probe. Only the external getter spelling changes
  there: 5630 / 5523 unresolved, no duplicates. The 14-provider
  Gamebryo base still links independently.
* tools/test_havok_state_refs.py --build out/states8/x86 --check-dispatch
  --controller-build out/controllerid1/x86 passed /Od and /O2 on IDs
  0 through 11, including zero and the pending sentinel. Not gameplay.
  Next: distinguish elapsed fall time from fall distance and start height.

### Win32: fall timer

* 0088B0F0 reads elapsed time at +548; 00C6E2E0 adds the +4E8 step.
  Three readers (actor update, animation and detailed path handling)
  and the in-air update now use the same view. +544 is start height,
  not elapsed time. 005471E0 reads cell water data and is unrelated.
* Four objects rebuilt, strict 122680 -> 122676 (-4), no new names,
  584 duplicates and 1431 depth-six blockers unchanged; still LNK1120.
  Added --fall-build out/fall1/x86 to the previous state test. /Od and
  /O2 passed including zero and negative steps and byte checks outside
  the timer. Next: 00C70550 needs the controller for the SIMD position
  query at 00C6E300 before converting to game coordinates.

### Win32: controller position callers

* 13 PC calls to 00C6E300: 11 now go through a size/alignment checked
  adapter, two remain direct in hkvector4.cpp. 00C70550 previously
  passed only the output buffer and lost the controller. The corrected
  object passes this in ECX, then converts the four-lane result with
  00458620. Verified the -410h adjustments in both listener callbacks.
* Eight objects rebuilt, strict 122676 -> 122663 (-13); no new names
  or changes to the 584 duplicates or 1431 depth-six blockers. LNK1120.
  COFF check only: runtime position requires the rotation, borrowed
  proxy position, slot 37 and zero fallback to be connected next.

### Win32: controller position implementation

* 00C6E300 uses the existing 00C7F700 rotation, two 00C89720 slot-37
  dispatches around 00CAC910 and the borrowed transform translation.
  Startup 00FBD560 copies the 16 zero bytes at 010C7160 to 01267E30.
  Defined only the verified writable SIMD symbol, not its other aliases.
* Six units rebuilt. Strict 122663 -> 122653 (-10, 22 mentions), no
  additions; 584 duplicates and 1431 depth-six stops unchanged. LNK1120.
  tools/test_havok_position.py --build out/proxy1/x86 passed /Od and /O2:
  pointer identity, real rotation, four-lane subtraction, callback order,
  zero fallback and aliased output. Synthetic controller, not gameplay.
  Next: remaining 00CAC910 aliases in the movement and Havok units.

### Win32: borrowed proxy position and shape phantom

* Six units rebuilt for 00CAC910: five more position reads, four
  slot-37 calls and the shared zero vector. 00C6D3F0 discards the
  result without copying the vector. Strict 122653 -> 122647 (-6).
* Five units rebuilt for 00CAC980: all 11 calls (1/1/2/2/5 in units
  2333/2663/2774/2777/2786) now borrow the proxy's +30h pointer.
  No reference or null-policy changes. Kept 00CAC990 separate.
  Strict 122647 -> 122640 (-7, nine mentions). Both passes: no new
  names, 584 duplicates and 1431 depth-six stops unchanged, LNK1120.
* tools/test_havok_position.py --build out/proxy1/x86 --shape-build
  out/phantom1/x86 passed /Od and /O2 with populated and null fields.
  Next: distinguish 00620B80 physics pointers from collection lengths.

### Win32: 00620B80 receiver split

* Follows 0044DDC0 to +8. Ten physics reads borrow a pointer. The two
  cell loops use NavMeshCollection::meshes.iSize (checked at +8), not
  reference flags. 004AE750 remains a nullable word read. No broad
  replacement of 0044DDC0 or unrelated nullable wrappers.
* Nine units rebuilt. Strict 122640 -> 122634 (-6, 13 mentions); no
  additions, same 584 duplicates and 1431 startup blockers, LNK1120.
  Added --object-build out/wrapped1/x86 to the previous position test:
  /Od and /O2 pass pointer identity, null, count vs capacity and high bit.
  Next: 00CAC950 returns an embedded velocity, not a pointer field.

### Win32: proxy velocity and vector components

* 00CAC950 returns proxy +10h. Eight calls in seven rebuilt units.
  0066CA00 leaves output alone on null, 00807080 returns the zero
  vector. Both use the wrapper's slot 37 around the successful read.
  Strict 122634 -> 122630 (-4); two other names lost one caller each.
* 00458700 copies all four lanes at index 0 and broadcasts Y, Z or
  (default) W otherwise. Six units rebuilt; ten calls across five
  unchanged caller objects now have providers for both signatures.
  Strict 122630 -> 122628 (-2); no additions, unchanged 584 duplicates
  and 1431 depth-six blockers. Still LNK1120. 0059 caller unchanged;
  new provider in staging, outside standalone Bethesda library scope.
* Added --velocity-build out/vel1/x86 --scale-build out/proxy2/x86 to
  the preceding test; /Od and /O2 passed all lanes, null behaviors,
  read ordering and a three-coordinate write with adjacent guard.
  F38070 initializes the scale from 010120E8 / 01017820, yielding
  0x40DFF8D6 like the generated HK2NI. Next: 008E5670 box half-extents
  and the separate 00C65EF0 rigid-body velocity conversion.

### Win32: box dimensions and rigid-body velocity

* 008E5620 uses 008E5670: nullable 004AE750, then box +20h or the
  shared 00458B20 zero vector. Not TESFile::GetName. 00C65EF0 keeps
  body +1B0 and its separate outer NiPoint3::ZERO fallback. Unit 58
  preserved code bytes with corrected conversion and vector references.
* Two units rebuilt. Strict 122628 -> 122624 (-4); no new names,
  584 duplicates and 1431 depth-six blockers unchanged. LNK1120.
  Added --box-build out/box1/x86 to the position test; /Od and /O2
  distinguished the two zero fallbacks, vector offsets and output guard.
* BSHavok rebuilt with all 14 objects. All 128 affected combinations
  lose only the mismatched conversion name, no duplicates. Eight modules
  5630 -> 5629; with Gamebryo 5523 -> 5522. Fourteen Gamebryo providers
  alone still link cleanly. Next: typed zero-vector reads in units 61/63.

### Win32: shared Havok zero and identity rotation

* 19 units, 67 zero reads: bind the verified SIMD uses of 01267E30
  to the aligned zero provider, not independent scalar globals. Strict
  122624 -> 122621. Eight further units use 012683B0 (0,0,0,1 from
  00FBDE20), including both arrow callers of 0062AAD0, convex hull and
  the four fields of 00CC4500. One aligned identity definition in 63.
* Strict 122621 -> 122611. Neither pass added names; 584 duplicate names
  and 1431 depth-six blockers unchanged. Still LNK1120. Tests /Od and
  /O2 with --identity-build out/quat1/x86 added to the position test:
  getter address, alignment, exact bits, separation from zero and dashpot
  constructor (distinct lane sentinels and untouched +0C).
* Rebuilt BSHavok twice. Each of the 128 affected module combinations
  loses one name per pass with no duplicates. Eight 5629 -> 5627; with
  Gamebryo 5522 -> 5520. Standalone Gamebryo still clean. Next: review
  004B4DB0 destinations for four writable floats, including unaligned ones.

### Win32: 004B4DB0 bhkVector4 assignment

* 13 units including the former private SIMD implementation. All 39
  COFF call sites across 12 callers retained. Read and write each lane
  in order; return destination. Capsule +10/+20 include fourth floats
  at +1C/+2C, not independent NiPoint3 outputs. CC3A50 writes +10 twice.
* Strict 122611 -> 122595 (-16), none added. One further char zero
  reference removed, three remain. 584 duplicate names and 1431 startup
  blockers unchanged; LNK1120. Win32 position tests /Od and /O2 pass
  with guarded unaligned destination, self-copy, overlap and signed zero.
* Rebuilt BSHavok; 128 affected combinations each clear the hinge
  assignment without duplicates. Eight 5627 -> 5626; with Gamebryo
  5520 -> 5519. Standalone Gamebryo clean. Next: C84E20 and C9FB70.

### Win32: shape construction info

* C84E20 copies native +8 into the leading word, or zero. C9FB70
  calls it, reloads the native pointer and writes +10 to output +4,
  defaulting to 0.1f. Both allow a null receiver. Shared BSHavok code
  retains ECX, one stack argument and ret 4. Nine compiled calls each.
* 010C72BC is a read-only 3DCCCCCD with 24 scalar reads. Seven former
  names now use one const float (23 external references; the helper
  itself uses the compiler literal). Do not conflate 010C72C0.
* 13 Win32 units. Strict 122595 -> 122573 (-22), none added; 584
  duplicates, 1431 startup blockers unchanged. LNK1120. Position tests
  /Od and /O2 verify null wrapper, absent native, live shape, and guards.
  All 128 affected combinations clear only the old no-argument declaration,
  no duplicates. Eight 5626 -> 5625; with Gamebryo 5519 -> 5518.
  Standalone Gamebryo clean. Next: capsule factory CAB000 -> CAADE0.

### Win32: capsule construction and remaining byte-view zero references

* CAB0B9 passes a capsule and 0x30-byte record to CAADE0. Replaced
  the untyped function-pointer union and unrelated hinge receiver with a
  nullable capsule copy. Reload after convex prefix and each endpoint;
  native +20/+30 to +10/+20, or shared zero. Both /Od and /O2 position
  tests passed with eight distinct endpoint lanes and padding guards.
* D84CA0/D84D30 and DCD270 use addresses, D97440/D974F0 load vectors,
  D99570 uses the packet zero. The dispatch and packet/record instructions
  stayed intact. Both math loads now use MOVAPS as on PC.
* Five units; strict 122573 -> 122571 (-2), none added. 584 duplicates
  and 1431 startup blockers unchanged. LNK1120. BSHavok rebuilt; all 128
  affected sets identical, no duplicates; eight 5625, with Gamebryo 5518,
  standalone Gamebryo 0/0. Next: verify typed SIMD zero reads in the AABB
  tree, collision and solver code.

### Win32: zero-vector packet views

* Verified 24 units including D9C110/D9C610 AABB copies and clipping,
  the E370B0 vehicle variants, solver and contact code, and C8D200/240.
  Read one aligned zero object. Keep address-taking and local packet methods,
  guard packet widths, and leave nearby globals in their original namespaces.
* Strict 122571 -> 122555 (-16, 27 mentions); no additions, 584 duplicate
  names and 1431 depth-six stops unchanged. Full game still LNK1120.
  No modular members changed. Win32 /Od and /O2 position smoke tests passed,
  including shared address and four distinct test values through a typed view.
* Next: 560D80/E10 wrapper reads and 560DC0/E50 native velocities. Do
  not reuse the weighted sum in unit 57 or the probe array in unit 2779.

### Win32: borrowed rigid-body velocities and comparison masks

* PC 560D80/E10 use the shared zero vector only for missing wrappers
  or bodies. 560DC0/E50 return addresses at native +1B0/+1C0. Replaced
  the weighted sum and probe array. 561730 compares four lanes, 458900
  compares XYZ. Checked motion dispatch +E0 then slots +40/+44 in COFF.
* 14 units compiled, 25 getter references (including two internal calls)
  and four comparison calls. Strict 122555 -> 122516 (-39 names, -41
  mentions), no additions, unchanged 584 duplicates and 1431 depth-six
  stops. All 128 BSHavok combinations and both Gamebryo probes passed
  set comparisons without duplicates. Eight libraries 5623, with 14
  providers 5516; those providers alone 0/0. Game still LNK1120.
* Position and state tests passed /Od and /O2, including fallback address,
  zero-valued native storage, tolerance boundaries and differing W.
  Next: velocity conversions and activation. Keep linear scaling separate
  from angular XYZ; do not merge activation with island bookkeeping.

### Win32: rigid-body velocity records

* Both save paths (560A10, 563220) read scaled linear XYZ then unscaled
  angular XYZ. 62E970 and 9A4A10 use the scaled read. PC 4A3970 returns
  its destination and leaves W out; also verified 11 calls in 9C6490,
  CC7090 and CC8AD0. Both setters now reach hkpEntity::activate_00c9c1d0.
* Four non-modular units rebuilt. Strict 122516 -> 122509 (-7 names,
  -9 mentions), no additions, unchanged 584 duplicates and 1431 startup
  names. Still LNK1120. /Od and /O2 tests passed with separate input
  vectors, adjacent records, a guard word and both missing-body paths.
* Next: markIslandActive (CB5500) and markIslandInactive (CB5420) use
  the dirty-island list and C90940, not an audio stream.

### Win32: simulation island activation

* CB5500, CB5420 and CB5480 share a dirty-list append; the MT path
  clears flag bits before locking and unlocks even for an existing index.
  Matched six PC calls including CF916B and D93C07. Checked router heap,
  world list and critical section, island flags, index and world offsets;
  compiled MT calls surround queueDirty with Enter/LeaveCriticalSection.
* Win32 allocator suite passed, including all 256 flag inputs, repeated
  indices, borrowed capacity, growth and preservation of prior entries.
  The test covers the shared list logic, not a running physics simulation.
  Three non-modular units rebuilt; strict 122509 -> 122501 (-8 names,
  -9 mentions), no additions, 584 duplicates and 1431 startup stops
  unchanged. Still LNK1120. Next: pointer growth in CB4790/5000/5100,
  CB4640/5310/5DD0; check the exact allocator slot and stride.

### Win32: world pointer lists and regrouping

* Rebuilt non-modular unit 2365. Checked 10 reserve-more sites and five
  explicit reserves in the PC instructions, including CB4C60 and CB55D0.
  COFF retained ten growth references and four explicit reserves (shared
  template bodies); no legacy resize imports remain in this object.
  CB4640 uses heap blockAlloc, CB5DD0 frees owned scratch via bufFree,
  and D282C0 keeps temp (+0C) separate from the persistent heap (+10).
* Strict 122501 -> 122494 (-7 names, -12 mentions), no additions or
  duplicate changes (584), same 1431 startup stops. Still LNK1120.
  Win32 allocator suite passed, including growth and deactivation checks.
  Next: data dictionary vector counts and element widths (unit 1939).

### Win32: Havok data dictionary arrays

* Rebuilt non-modular unit 1939. DC9B20/DC9B60 scale the count by vector
  width. DC9CD0 and DC9D70 reserve one and eight bytes per element;
  DCA4E0 widens signed integers to eight bytes. DCA5F0 moves four-byte
  elements with overlap support (CB1260 jumps to EC44D0). The six entry
  points retain their stack cleanup. DC9C20 grows by eight-byte entries
  with reserveMore; its object factory remains unresolved.
* Win32 allocator suite passed, including borrowed buffers, shrink then
  zero-fill, exact requests before pool rounding, signed widening and
  overlapping float copies. Strict growworld1 -> dictgrow1 (3020 objects):
  122494 -> 122479 (-15 names, -15 mentions), none added, 584 duplicates
  unchanged. Depth-six startup stops unchanged at 1431 (7180 visited).
  Still LNK1120. Next: mesh pools and array growth (unit 1893).

### Win32: mesh block allocation and growth

* Unit 1893, outside the modular probes. Checked PC E12640/C0 and E12890
  explicit reserves (16-byte vectors/triangles and 4-byte pointers);
  E15830/E1A7A0 grow eight-byte edges, and E1A7A0 calls E23530. PC
  E23530/E235D0/E23670/E23710 chain 32 slots at 80/28/20/36 bytes.
  Kept all prior COFF entry points. Five typed pool instantiations call
  the shared heap router and reserveMore, not audio.
* Win32 allocator suite passed, including all 32 links for three pools
  of each size, borrowed list growth and front/last swap. Strict dictgrow1
  -> meshgrow1: 122479 -> 122462 (-17 names and mentions), no additions,
  same 584 duplicates, identical 1431 unresolved depth-six stops (7180
  visited). Still LNK1120. Next: mesh list reset vs owned storage release.

### Win32: mesh reset and destruction

* Rebuilt non-modular unit 1893. Reset at E238E0/E24A80 releases blocks
  in array order and keeps pointer storage; E23B50/E24DE0 destroy the
  +20 member before +08, including the +10 list count. Verified PC heap
  calls in E234E0, E23860, E239C0, E23A10 and E23AF0 through E23D70.
  E23C70 retains its base cleanup. E23A60 pointer assignment has no
  separate emitted provider in this unit; no credit for that edit.
* All prior object entry points retained. Allocator tests passed with
  observed block sizes, borrowed reuse, owned release and second cleanup.
  Strict meshgrow1 -> meshfree1: 122462 -> 122443 (-19 names/mentions),
  no additions, unchanged 584 duplicates and 1431 unresolved depth-six
  stops (7180 visited). Still LNK1120. Next: mesh reset E157F0, its
  subobject release at E114C0 and the four lanes of 01267E30.

### Win32: common mesh reset and zero vector

* Rebuilt unit 1893. PC E1B750 and E18A50 both call E157F0. The three
  compiled entry points now use the same reset, with E114C0 slot-zero
  release before clearing +E4, four shared lanes at +F0, list resets
  at +08/+20 and two false bytes at +100/+101. Verified packet reads
  including E22CA0 (three copies), E144D0 and E11A60 against PC code.
* Allocator suite passed: observed attachment lifetime and flags,
  distinct lanes, preserved adjacent fields, no repeat release. Strict
  meshfree1 -> meshstate1: 122443 -> 122431 (-12 names, -13 mentions),
  none added, same 584 duplicates, same 1431 unresolved depth-six stops
  (7180 visited). Still LNK1120. Next: six E114C0 callers in unit 1893.

### Win32: mesh attachments in geometry operations

* Verified E114C0 calls from E11A90, E13750, E14A90, E17F40, E1BD30
  and E1CE10. COFF checks: five calls pass the +E4 field to the tested
  release method; the typed hull builder uses virtual delete (slot 0,
  flag 1) before clearing +E4. No prior external definitions dropped.
* Win32 allocator regression passed. Strict meshstate1 -> meshattach1
  (3020 objects): 122431 -> 122425 (-6 names/mentions), none added,
  same 584 duplicates, same 1431 depth-six stops (7180 visited).
  Still LNK1120. Next: E22F90 pool release and E14A90 orphan removal.

### Win32: hkgpMesh item lifetime

* PC E22F90: 32 x 80-byte slots, inclusive last slot start, no free-list
  insertion. Decrement +A04, free 0xA08 on zero, fill gap from array tail.
  Connected E12BC0, E12E10, E14A90, E15AB0, E1BD30, E1CE10 and E1F4E0.
  The last two pool types used by cut and append also allocate via E23530.
  Retained E22F90 and its foreign-item report; the four retired ArrAB
  and MemCpyOneAB template methods were private to this implementation.
* Win32 allocator suite passed including null, foreign, last and past-end
  items, partial release, unchanged free pointer, and swap removal. The
  foreign-item return was tested; the in-game report remains unexecuted.
  Strict meshattach1 -> meshitems1 (3020 objects): 122425 -> 122416
  (-9 names/mentions), none added; same 584 duplicates, 1431 unresolved
  depth-six stops (7180 visited). Still LNK1120. Next: E14A90 and five
  callers (E17F40, E1BD30, E1CE10, E1DE00, E21100).

### Win32: remove orphan vertices

* PC E14A90 and the five callers above use one mark, unlink and release
  operation. Verified head/count, face head and attachment offsets in
  each generated view; retained the direct entry and three subsequent
  E114C0 calls. Only the former private E14a90List::remove helper is no
  longer emitted. All five new references resolve inside unit 1893.
* Win32 allocator suite passed: head, middle and tail removal, repeated
  corners, neighbor preservation, unchanged second pass, last block
  release, attachment timing, empty mesh and repeated release.
* Strict meshitems1 -> meshorphan1 (3020 objects): 122416 -> 122411
  (-5 names/mentions), none added, unchanged 584 duplicate names and
  1431 depth-six unresolved stops (7180 visited). Still LNK1120.
  Next: E12640 position reads in hull building and empty-space sampling.

### Win32: mesh position buffers

* Verified E12640 and calls E137B8/E14658. Shared position append reads
  +14/+18, follows +00 and copies all four lanes at +10. Kept both local
  packet types. Cell sampling uses _reserveMore on its bounds and sample
  arrays. The caller frees owned buffers via bufFree. E13750 and E1D960
  allocate 20 and 272 bytes respectively and initialize the size word
  before construction. COFF confirms three append references, both size
  preparations, three CellArray growth paths and the retained E12640 entry.
* Allocator smoke passed: empty and two-element lists, preserved prefix
  and fourth lane, exact fit, borrowed-to-owned growth, fresh storage,
  both allocation size words. Verified generated unit against source.
* Strict meshorphan1 -> meshpos2 (3020 objects): 122411 -> 122409
  (-2 names/mentions), none added; same 584 duplicates, 1431 depth-six
  unresolved stops (7180 visited). Still LNK1120. Next: E11530 in unit
  2866 and E14717 in 1893; E13660 and E13210 distance/locate calls.

### Win32: four-lane bounds for point sampling

* Verified PC calls DEDBC4 and E14717 to E11530. Rebuilt units 1891,
  1893 and 2866 share the owner prefix, position node and aligned output
  argument. COFF retains all prior external definitions and confirms both
  references to the staging provider. DEDBB0 uses the shared zero vector
  and C85750/C90940 heap-growth pair, not an audio routine.
* tools/test_mesh_bounds.py passed /Od and /O2 for the generated provider:
  single and linked vertices, output identity, signed zeros and NaNs.
  Strict meshpos2 -> meshbounds1 (3020 objects): 122409 -> 122405
  (-4 names/mentions), no additions, same 584 duplicates and 1431
  depth-six unresolved stops (7180 visited). Still LNK1120. Next:
  D5D660 four-lane generators, then E13660 distance queries.

### Win32: share the four-lane random generator

* D5C305 seeds both words from the vertex count; DEDC53 uses caller
  state. Both COFF references now target the unchanged D5D660 code.
  The centroid array uses the router heap and typed reserve/free pair;
  one fewer reference to hkArrayUtil__reserve, still needed elsewhere.
* tools/test_mesh_bounds.py passed /Od and /O2: two consecutive draws,
  state preservation, endpoint rounding, and bounds regression checks.
  Strict meshbounds1 -> meshrandom1 (3020 objects): 122405 -> 122403
  (-2 names, -3 mentions), no additions, same 584 duplicates and 1431
  depth-six unresolved stops (7180 visited). Still LNK1120. Next:
  E22CA0 result initialization and E13660 distance queries.

### Win32: share the empty mesh edge

* E1C860, E19BAD and E22D31 initialize two words at 0126EBE8 and
  0126EBEC, guarded by bit zero at 0126EBF0. Units 1893, 1894 and
  2866 use one storage object instead of unrelated scalar declarations.
  The two local accessors return values, avoiding placement construction
  or reading an eight-byte object over a four-byte variable.
* tools/test_mesh_bounds.py passed /Od and /O2: all three edge slots,
  reciprocal connection, first-use flag preservation and reused storage.
  Strict meshrandom1 -> meshedge1 (3020 objects): 122403 -> 122397
  (-6 names, -8 mentions), no additions, 584 duplicates unchanged.
  Same 1431 depth-six unresolved stops (7180 visited). Still LNK1120.
  Next: E22CA0 calls at E132E6, E1359A, E13670 and E15090.

### Win32: shared mesh hit initialization, location and distance

* E22CA0 leaves packet +30 untouched; +40 is 7F7FFFEE, not FLT_MAX.
  Rebuilt 1891 and 1893 retain all external definitions. Four MeshResult
  constructions use that initializer. Classification and distance both
  call E13210. All seven distance calls reach E13660: DEDC7E, E141CA,
  E14284, E14551, E1480E, E16EE3, E16FA6. Output is packet zero;
  only the byte flag is optional. Tree +40, normal flag +101.
* tools/test_mesh_query.py passed Win32 /Od and /O2: untouched packet,
  misses, opposite normals, direction vs squared distance, aligned input,
  null flag and aliased output. Controlled closest-hit fixture only; not
  actual tree traversal or error reporting. Strict meshedge1 -> meshquery1
  (3020 objects): 122397 -> 122387 (-10 names/mentions), none added,
  same 584 duplicates and 1431 unresolved stops at depth six (7180
  visited). Still LNK1120. Next: D1DBB0, D9A4C0, D1BAD0 and the
  collector at E221E0 (slot +4 of 010EADC8).

### Win32: AABB node indexing and point-to-box distance

* D9A4C0 uses a 48-byte stride even where the caller only describes
  bounds or a payload. Confirmed 56 PC calls across units 1862-64,
  1866-68 and 1893, including the mesh's embedded pool at +5C. Unit
  2831 provides the shared index method. The 16-bit tree is separate.
  D1DCAB and D1DCBD now use aligned copies with D1BAD0 from unit 2807.
* COFF retained all previously defined externals and their code bytes;
  both distance call relocations changed to the aligned input adapter.
  tools/test_aabb_index.py passed /Od and /O2: three nodes through both
  32- and 48-byte views, boundary and outside points, ignored W lane.
  Strict meshquery1 -> meshindex1 (3020 objects): 122387 -> 122375
  (-12 names, -14 mentions), none added, same 584 duplicates and 1431
  unresolved stops at depth six (7180 visited). Still LNK1120.
  Next: D1DBB0 stack growth via C85750/C90940 and heap release, then
  connect the E221E0 collector and exercise real tree traversal.

### Win32: Havok traversal stack, compressed and full AABB queries

* D1DBB0, D1D5A0 and D1D890 use the real heap and array growth
  providers (C85750, C908C0, C90940). D1DBB0 has 128 in-place
  pointers, a pure leaf callback and initial limit 0x7F7FFFEE.
  D1D540/D1D570 are defined only by unit 1866; removed exact copies
  from the three variants after verifying each copied body.
* DF6850 now threads one local cursor through successive queries.
  D1D4A0/D1D4D0/D1D500 call D1C560, D1D540 calls D1CE50.
  COFF confirms the ordered calls and retention of D1B930. The
  D9A4D0 and D1BB40 pools use 20- and 48-byte strides respectively.
* tools/test_aabb_index.py passed Win32 /Od and /O2: 130-level
  traversal, early exit, heap growth/release, command stride, two
  AABB passes, skip indices, no-hit and append behavior. At capacity
  D1C848/D1CFB2 check after writing; preserved, tested with padding.
  Does not exercise TLS profiling, job completion or the kd-tree pass.
* Strict meshindex1 -> meshstack3 (3020 objects): 122375 -> 122361
  (-14 names, -21 mentions), 584 -> 582 duplicate names, no new
  names in either set. Same 1431 unresolved stops at depth six
  (7180 visited). Still LNK1120. Next: D1B930/D1B4D0's cursor and
  router stack, then the E221E0 concrete closest-leaf collector.

### Win32: Havok kd-tree jobs and closest-point searches

* Connected DF6850 and DF6950 to the count-returning D1B930. C97A70
  and DF6D3A now use D1B850 (temporary hit list) and D1B9B0 (visitor).
  All three paths use D1B4D0. PC 010DB92C and rebuilt COFF agree on
  the +4 visitor call with a hidden hkBool result. 011B3810 matches
  the PC's four 0x37800080 lanes, with no retail data dependency.
* tools/test_aabb_index.py passed /Od and /O2 testing left/right,
  equality at the split, zero/one limit, high and low ID halves,
  128-byte stack rounding and restoration, list growth via temp,
  visitor stop, the real monitor timer pairs and both job loops.
  No whole-world or scheduler execution; closest-point callbacks
  still have independent unresolved methods.
* Strict meshstack3 -> meshkd4 (3020 objects, units 1866/2130/2333/
  2807/2856 rebuilt): 122361 -> 122352 (-9 names, -12 mentions),
  no additions, same 582 duplicate names and same 1431 unresolved
  startup stops at depth six (7180 visited). Still LNK1120.
  Next: reconcile verified monitor TLS index reads (0126835C).

### Win32: shared Havok monitor slot

* The existing native monitor owns the TLS index at PC 0126835C.
  Reconciled scoped and typed references across 62 manifest units,
  including the shape viewer and its unused helper copy. The three
  private index wrappers read a DWORD at +0 and now use TlsGetValue
  directly. Kept the independent router index separate. Fixed header
  placement for the CC RTM variant so CD44E0 keeps its global SIMD zero.
* Compared COFF code and relocations against meshkd4: 301 monitored
  references before and after, now using the same index. Only units
  2012/2333/2347 needed wrapper code changes. Win32 allocator smoke
  passed main/worker slot isolation, detach and allocation checks.
  AABB tests passed /Od and /O2. The final viewer edit was checked
  by COFF and strict link, not a running debug viewer.
* Strict meshkd4 -> monitorslot1 -> monitorslot2 (3020 objects):
  122352 -> 122321 -> 122320 (-32 names, -74 mentions), none added,
  identical 582 duplicate names and 1431 depth-six startup stops
  (7180 visited). Still LNK1120. Next: E221E0 triangle collector,
  DE9F10 point/triangle distance and its DE9E10 edge helper.

### Win32: closest mesh triangle through the AABB tree

* E13210 now runs D1DBB0 with the concrete E221E0 visitor, not a
  pointer into the PC's 010EADC8 table. The +20 leaf payload borrows
  the triangle. Keep the first equally close hit. E22DB0's scalar
  deletion checks bit zero, then frees 0x60 bytes via router heap +8.
  COFF confirms destructor/visitor order, ret 4, heap dispatch and
  all three DE9F10 -> DE9E10 calls. Read-only 010C7160 is distinct
  from the runtime zero vector. No change to the matching VC9 units.
* tools/test_mesh_query.py now uses real traversal and geometry in
  place of a supplied hit. Win32 /Od and /O2 passed: empty tree,
  face, three edges and vertices, tagged neighbor normal, ties,
  input/output alias, optional weights, collapsed segment NaN and
  allocator-backed deletion. The missing-normal diagnostic path is
  excluded from the test only. tools/test_aabb_index.py also passed
  both modes. No in-game collision test.
* Strict monitorslot2 -> triangle1 (3020 objects; 1867, 1887, 1892,
  1893 rebuilt): 122320 -> 122312 (-8 names, -10 mentions), none
  added. Same 582 duplicate names and same 1431 unresolved startup
  stops at depth six (7180 visited). Still LNK1120. Next: inspect
  DEDF10's vertex-normal provider and the mesh tree build calls.

### Win32: shared clamped angle for mesh normals, IK and physics

* Retained C74A70 in unit 2774. PC CE0800 inlines the same clamp;
  CE0AD1, CDC58A/CDC59A, CEEE96, D2AF5D, E11F99 and E20DBE call
  it directly. COFF has 8 references across five objects to one
  provider. The interior path uses double acos then rounds to float,
  with +0 and 0x40490FDB at the positive and negative limits.
* tools/test_mesh_query.py passed Win32 /Od and /O2 for the angle
  limits, interior values, signed zero, infinities, NaN and the
  integrated mesh queries. Not a gameplay or animation test.
* Strict triangle1 -> meshangle1: 122312 -> 122310 (-2 unresolved
  names, -3 mentions); 582 -> 581 duplicate names (-2 diagnostics).
  No additions. Same 1431 startup stops at depth six (7180 visited).
  Still LNK1120. Next: C7F4A0 finite check feeding C7F520 / C7F5B0,
  then E11E10 vertex normals and DEDF10.

### Win32: Havok vector finite and unit-length tests

* C7F4E0 / C7F500 read three / four coordinates via C7F4A0. Keep the
  one-byte result buffer on the stack and the vector in ECX. COFF
  confirms ret 4, and ret 8 for C7F520 / C7F5B0 with epsilon. Both
  normalization paths subtract double 1.0 and use strict tolerance.
* Twelve PC C7F520 calls (2 hull, 9 mesh, 1 clipping) and all twelve
  rebuilt call sites pass through typed adapters. Fixed the undersized
  ZPlane view without moving ZNode's index at +40 hex. CD4AF0 tests
  three columns. CE4442, CE4601 and CE4668 reach CE2A00, which checks
  the quaternion (all four lanes), then translation and scale (XYZ).
* tools/test_vector_checks.py, test_mesh_query.py and test_aabb_index.py
  passed Win32 /Od and /O2 including NaNs, infinities, epsilon boundaries,
  adjacent result bytes and mapper transforms. Isolated tests, not gameplay.
* Strict meshangle1 -> finite1: 10 rebuilt units, 3020 inputs, 122310 ->
  122292 unresolved (-18 names, -19 mentions), no additions. Unchanged
  581 duplicate names and 1431 depth-six startup stops (7180 visited).
  LNK1120, no game image. Next: CB2110 -> CB2D70 -> CD4AF0 rotation
  forwarding and the E11E10 vertex-normal callers.

### Win32: rotation and transform validation

* PC CB212D and D7403C both reach CB2D70. That routine passes the
  three rotation columns to CD4AF0, distinct from CB2E70. The compiled
  shape collapse still checks orthonormality before finiteness. The
  transform checks XYZ at +30 hex before rotation. Both validation
  methods pop one four-byte result pointer, as in the PC executable.
* Extended tools/test_vector_checks.py passed /Od and /O2 with finite
  non-orthogonal columns, invalid coordinates and ignored fourth lanes
  on translation and every column. No in-game physics test.
* Strict finite1 -> rotationcheck1 (1762, 2433, 2786 rebuilt): 122292
  -> 122289 unresolved (-3 names, -3 mentions); no additions, same
  581 duplicates. Same 1431 depth-six startup stops (7180 visited,
  3020 inputs). LNK1120. Next: DEDF94 and E1C97C both need E11E10.
  The latter is between E11A60 and E11D80; its current substitute
  writes an unrelated count and a fifth-index value. Review those
  adjacent methods together before enabling the offset path.

### Win32: mesh planes, angle-weighted normals and offset fields

* E11710 rejects squared edge lengths <= the threshold at +104 hex
  and cross lengths strictly below +108. E11910 changes the plane only
  on success; E11A60 first clears each old plane. E11E10 uses C74A70
  for corner weights and C7F520 for XYZ checks. DEDF94 and E1C97C now
  reach that same normal routine. The rebuilt E1C940 calls refresh,
  normals, four E11D80 writes (+30..+3C), refresh and E13750 after
  cloning. E11B00 refreshes before releasing the attachment at +E4.
* Mesh normals, vector checks, mesh query, AABB index and mesh bounds
  tests passed /Od and /O2. Coverage includes threshold equality,
  sticky failure, unequal 90/45-degree weights, isolated vertices and
  neighboring offset fields. Not a full offset/hull or in-game test.
* Strict rotationcheck1 -> normals1 (1888, 1893, 1895, 2862, 2866):
  122289 -> 122273 unresolved (-16 names, -17 mentions), no additions,
  same 581 duplicates and 1431 depth-six startup stops (7180 visited,
  3020 inputs). LNK1120. Next: trace the E11CA0/E11A90 position
  transforms and E13FA0 caller. Clone, tree and hull work remains.

### Win32: mesh transform, translation, rotation, scale and normalization

* FBDDE0 initializes 01268370 from the four identity columns at
  011B1C50. E11B40 retains the last column (W=1); E11CA0 replaces it.
  Both call E11A90, now using the existing C7F640 implementation
  (Y + X contributions, then Z + translation). E11B00 multiplies
  all four lanes. Both changes refresh planes before E114C0 release.
* E13FA0 uses the largest XYZ extent, not the smallest as labeled.
  Verified in rebuilt objects: translate -> scale -> refresh -> optional
  hull rebuild and PC stack cleanup (4/8/12 bytes as appropriate).
  tools/test_mesh_normals.py now uses the project default language mode.
  It, test_mesh_query.py and test_vector_checks.py passed /Od and /O2
  including empty mesh, unequal extents, W handling and release order.
  No attached-hull rebuild or in-game physics was exercised.
* Strict normals1 -> meshtransform1 (1776, 1888, 1893, 1895, 2862,
  2866): 122273 -> 122266 unresolved (-7 names, -9 mentions), none
  added. Same 581 duplicates and same 1431 depth-six startup stops
  (7180 visited, 3020 inputs), LNK1120. Next: E11BA0 calls CB2D90
  before E11A90. Check the rotation conversion and remaining C7F640
  receivers at C6ECF7, E15087 and in E160F0 independently.

### Win32: quaternion to rotation (CB2D90)

* The PC conversion reads one 16-byte quaternion, writes three
  16-byte columns and leaves translation alone. E11C7C then E11C88
  convert into the identity transform before applying it to the mesh.
  Reused the conversion in hkrotation.cpp, including its shuffle order;
  checked all three compiled constants against 010C7180/010C8770/010C8780.
  Column W lanes preserve column 2 Y, column 2 X and positive zero.
* PC scan: 57 direct calls, 47 routines across 34 units. COFF comparison
  accounted for 38 redirected calls including the second D558B0 build.
  The two typed hkRotation methods now use the same conversion. The PC
  count and compiled call count are not interchangeable.
* Win32 /Od and /O2: test_mesh_normals.py (typed setters, overlapping
  buffers, non-unit input, spare lanes, translation and mesh rotation),
  test_vector_checks.py and test_mesh_query.py passed. No gameplay test.
* Strict meshtransform1 -> quatmatrix1 (28 units) -> quatmatrix2 (2144):
  122266 -> 122241 -> 122240 (-26 unresolved, -45 mentions). No added
  names, same 581 duplicates, 1431 depth-six stops (7180 visited, 3020
  inputs). Still LNK1120. Next: CB2E30 calls CB2450 with an axis pointer
  and angle, not an integer axis index. CB2FC0 instead uses CB2830.

### Win32: Havok axis-angle conversions

* PC CB2450 (37 direct calls) multiplies the axis by sine of the
  float half-angle and replaces W with cosine. No axis normalization.
  CB2E30 (six direct calls) uses CB2450 followed by CB2D90. Both
  public Win32 method forms pop eight argument bytes. The new internal
  bridge functions take explicit destination pointers.
* Reused unit 1770's conversion. Retained distinct wheel-local and
  world axes, including wheel offsets +90 and +C4 hex, stride E0.
  The three additional P064 copies are variants of C755E0. COFF call
  counts outside the two providers were preserved (44 before/after,
  including local forwarding, not a count of distinct PC calls).
* test_mesh_normals.py (non-unit axis, aliasing, negative angle, W,
  canary, typed quaternion and rotation), test_vector_checks.py and
  test_mesh_query.py passed /Od and /O2. No in-game tests.
* Strict quatmatrix2 -> axisangle1 (27 units): 122240 -> 122220
  unresolved (-20 names, -26 mentions), none added; unchanged 581
  duplicates and 1431 depth-six startup stops (7180 visited, 3020
  inputs), LNK1120. Next: CB2830 must use the actual CB2550 matrix
  conversion, not cb2550_clobber; verify 5611C0/5611E0 normalization.

### Win32: quaternion normalization and rotation repair

* 5611C0 -> 5611E0 uses all four lanes. Reuse 5612A0 (inverse
  length, zero mask and reciprocal-square-root refinement), 561440
  (dot product) and 561240 (broadcast). Removed five duplicate dot
  definitions and one duplicate normalization in the native build.
* CB2FC0 -> CB2830 uses the real CB2550 trace / largest diagonal
  conversion, normalizes the result, then calls CB2D90. The C8BF50
  hinge temporary now holds three contiguous SIMD columns. 6815C0
  returns its receiver in the missile path. Checked the compiled
  normalization and rotation provider calls, including dot4 ret 8.
* test_mesh_normals.py, test_vector_checks.py and test_mesh_query.py
  passed /Od and /O2: zero, W contribution, all three half-turn axes,
  distorted input, and unchanged translation. Not gameplay tests.
* BSHavok (14 objects): 128 affected combinations and the combined
  Gamebryo probe exchange one private dependency for normalizeQuaternion
  outside these modules, counts unchanged and no duplicates. Gamebryo
  alone still links. Strict axisangle1 -> quatnorm1 -> quatnorm2
  (26 + 1 units): 122220 -> 122195 unresolved, 581 -> 579 duplicates,
  no additions, LNK1120. Same 1431 depth-six stops (7180 visited,
  3020 inputs). Next: inverse position C7F690 versus inverse
  direction 4B4AB0 -> 4B4AD0; do not conflate with C7F840.

### Win32: inverse directions, character queries and constraint pivots

* 4B4AB0 -> 4B4AD0 reads columns via 4B4CF0 (index times 16).
  C7F690 subtracts column three before the transpose product. Preserve
  PC operand order and all four output lanes. The Win32 vector unit
  owns both methods; removed incompatible shell definitions in staging,
  retaining the independent VectorR2 inline body in D60000.
* COFF checks: three hkVector4 entry points and both character wrappers
  pop eight bytes. C6FA20/C6EB00 retain four/two calls. CBE240 emits
  direction x3 then pivot, twice; all five hinge offset checks compiled.
  E5B3A0 and E5B440 retain two adjacent 16-byte outputs each, with
  transforms at +F0. No changes to the separate C7F840 path.
* test_havok_inverse.py --build out/inverse2/x86 passes /Od and /O2
  including in-place writes, W, nonzero translations, two distinct
  hinge bases/pivots and atom canaries. Mesh normals and query passed
  on inverse1, proxy position regression on proxy1. Not gameplay.
* Strict quatnorm2 -> inverse1 -> inverse2 (3 + 2 units outside
  module folders): 122195 -> 122188 -> 122184 unresolved (-11 names,
  -23 mentions), 579 -> 578 duplicate names, no additions. Same 1431
  depth-six stops (7180 visited, 3020 inputs), still LNK1120.
  Next: D6C080 reads rotation at +50 hex but its local Obj4 view
  ends at +60; establish 48-byte rotation storage before connecting.

### Win32: solver, ray and GSK inverse callers

* D6C080 now uses the shared 0x80 hkpVelocityAccumulator instead
  of the 0x60 placeholder. Verified angular velocity +20, center +40,
  columns +50/+60/+70 and both inverse calls. No direct E8 caller
  found in the PC image; this is isolated arithmetic, not evidence
  for the compiler-private calling convention at an external boundary.
* Confirmed direct PC calls and COFF references: 8CFBC0 x2, D3C440,
  D203F0, C711D0 x2 (positions), E4C730, DB4B50 and D6AEF0
  (directions, including in-place). The movement output still has
  a suspect float declaration, not addressed by this change.
* test_havok_inverse.py --build out/inverse3/x86 passed /Od and /O2,
  including distinct solver matrices and nonzero angular velocities.
  Strict inverse2 -> inverse3 (8 non-module units): 122184 -> 122178
  (-6 names, -8 mentions), no additions, 578 duplicates, 1431 stops
  unchanged (7180 visited, 3020 inputs), LNK1120. Next: separate
  opposite SetTransformedPosition definitions in 2060 and 2113.

### Win32: separate forward rays from inverse positions

* The COMDATs for SetTransformedPosition performed opposite operations.
  Multiray D37010 now keeps its forward point calculation private (three
  calls). CBF710 and six other units use inverse positions (14 calls).
  D847C0 also uses two inverse positions and one inverse direction in
  the column selected by +A2. Checked generated layouts and COFF calls.
* test_havok_inverse.py /Od and /O2 passed: multiray round trip with
  rotation and translation, all three point-to-plane axes, solver and
  hinge tests. Strict inverse3 -> inverse4: 9 non-module units, 122178
  -> 122176 unresolved, none added, 578 duplicates unchanged, same
  1431 startup stops (7180 visited, 3020 inputs), LNK1120. Next:
  CE9E90's private ragdoll copies ignore the CE9C40/CE9CF0 tables.

### Win32: ragdoll pivot tables and child alignment

* CE9BA0, CE9C40 and CE9CF0 use the actual constraint data (+0C,
  virtual slot +20). Checked both PC selector tables. CE9E90 copies
  the first body's translation before clearing A; stiff springs share
  A and B. CE9DB0 calls the CE9880 body mover above the XYZ squared
  threshold. MSVC layout dump confirmed Body +10/E8/F0/140 (hex).
* Kept the manifest's CEA030 and CEA7C0 owners in 1735. COFF confirms
  reorder, align children, align spaces in order. Error formatting still
  requires hkOstream::WriteInt (CC0280) and the error-stream lifecycle.
* test_ragdoll_pivots.py passed /Od and /O2 with the generated loops,
  test-only warning sink and move observer, including invalid types,
  both pivot offsets per supported type and the shared-slot case.
  test_havok_inverse.py and test_mesh_query.py also passed both modes.
  No live physics world exercised. Strict inverse4 -> ragpivot2, five
  non-module units: 122176 -> 122164 unresolved, 578 -> 576 duplicates,
  no new names in either set. Same 1431 startup stops (7180 visited,
  3020 inputs); still LNK1120. Next: verify CC0280's writer chain.

### Win32: Havok decimal output and bounded formatting

* CC0280 formats %i into 0x2728 bytes and uses the same CC0080 writer
  as CC01C0 and CC0410, not the private length-prefixed stream. Checked
  PC calls from CEA030, DA30D0, CD0D00, D73430 and rebuilt COFF: +08
  writer, +10 virtual write, ret 4 for the chainable methods. Scoped
  the local mesh result enum to keep it distinct from hkResult.
* Restored the global CB10D0 byte length and the signed CB0F50 return;
  D61D00, CB0C70 and D62420 branch on negative. Both CB0F50 and CB0F60
  use the legacy bounded CRT formatter corresponding to ECDDF1.
* test_hk_text.py --build out/hktext3/x86 passed /Od and /O2 with a
  recording vtable: signed limits, null/empty/embedded NUL, one write
  per call, chaining, exact capacity, truncation and length-only queries.
  Mesh bounds, mesh query and ragdoll pivot tests passed both modes.
  Strict ragpivot2 -> hktext3 (five non-module units): 122164 -> 122158
  unresolved (-25 mentions), no additions, 576 duplicates unchanged,
  identical 1431 startup stops (7180 visited, 3020 inputs), LNK1120.
  Next: DBDA20 version writer, its 16-byte DBC860 destination, and the
  remaining CB0F60 callers with conflicting size and linkage declarations.

### Win32: binary packfile version field

* DBC860 passes a 16-byte field at +28h to DBDA20, or copies an override
  from writer +0C with CB10B0. PC strings 010D6628/010D663C and the
  CB0F60 arguments produce Havok-7.1.0-r1. The default leaves byte 15
  at FF; the override pads or truncates like ECC7B0. Routed CB1260 and
  CB1280 to the overlap-safe move and fill operations seen in the PC.
* test_hk_pack.py --build out/hkpack1/x86 passed /Od and /O2: full
  header bytes, empty/short/long overrides, initial fixup arrays, zero
  count and overlapping moves. Recording sink and frame cleanup only;
  no disk save. test_hk_text.py also passed both modes. COFF checked
  all five header calls and CRT references. Strict hktext3 -> hkpack1
  (7 non-module units): 122158 -> 122157 unresolved (-9 mentions),
  no additions, 576 duplicates and the same 1431 startup stops (7180
  visited, 3020 inputs), LNK1120. Next: remaining CB0F60 declarations
  and the unsigned CC02D0 writer requested by convex hull diagnostics.

### Win32: scalar writers and CB0F60 callers

* CC0120/0170/01E0/0230/02D0/0320/0370/03C0 return their stream and
  call CC0080. Replaced local slot-zero pointer and bool writers; all
  eight now reach the +10h write slot. Confirmed ret 4 vs ret 8, signed
  and unsigned extension, PC format literals, 12 unsigned references in
  unit 1881, and 29 typed formatter calls in the eight affected objects
  including all three monitor variants. No callers of the retired private
  signed CC02D0 spelling were found.
* test_hk_text.py and test_hk_pack.py --build out/hkwrites1/x86 passed
  /Od and /O2 including unsigned and signed extremes, pointer, bool, float,
  one dispatch per value, and the complete binary header. Strict hkpack1
  -> hkwrites1 (15 non-module units rebuilt): 122157 -> 122149 unresolved,
  -17 mentions, no additions, 576 duplicates unchanged, same 1431 stops
  (7180 visited, 3020 inputs), LNK1120. Next: ten 1885 hull diagnostics
  with CC01C0 -> CC02D0 -> CC01C0 and type-specific data at +1B0.

### Win32: hull diagnostics and text insertion

* All 17 hkOstream and four hkErrStream manifest mappings for the char*
  insertion target CC01C0. Return the original stream after writing;
  the derived overload preserves its derived reference.
* Replaced 10 local message-building sequences in 1885. PC and compiled
  Win32 callers load +1B0 after the same two +1B4 mass and eight +1B5
  index checks. Saved PC arguments belong to three calls, not one
  variadic call. Verified COFF order: CB1600 constructor, text, unsigned,
  text, error report, CC00E0 teardown. Preserved 79F9D887/334 and
  79F9D886/328 diagnostics and the conditional debug break.
* test_hk_text.py --build out/hkhull1/x86 passed /Od and /O2 including
  both strings, U32_MAX, zero, chaining, IDs, path, lines and dispatch
  counts with fixture-only sink/lifetime. Pack and ragdoll tests also
  passed both modes. Strict hkwrites1 -> hkhull1: 15 non-module units,
  122149 -> 122102 unresolved (-68 mentions), none added; 576 duplicate
  names unchanged. Same 1431 startup stops (7180 visited, 3020 inputs),
  LNK1120. Only existing hkErrStream ctor/dtor gained a mention each.
  Next: CB1600 constructs D274C0 at buffer end minus 32; verify lifetime
  and the D27260/D27210 short-write path before connecting it.

### Win32: Havok error streams and buffered writers

* CB1600 embeds a 28-byte writer in a 32-byte tail. D274C0 borrows
  the remaining area, reserving a NUL for text. Preserve allocation
  flags; C903A0 adds (not removes) the balancing reference. CC0500
  separately allocates the writer, not its buffer. D27460 owns its
  aligned buffer via C85620/60. Use the PC's two parentless class
  descriptors FBE250/FBEA70 and native virtual dispatch.
* Removed a stale constructor reference exposed by the first relink.
  PC CE61C0 and unit 1719 agree on 20 error streams, 95 text writes
  and five name writes; CC9F60 has one allocated writer, five text
  writes and destruction. No change to the matching VC9 sources.
* test_hk_text.py --build out/hkbuf1/x86 now runs the hull messages
  through production stream lifetime, allocation and writes. /Od and
  /O2 passed, including 479-byte limit, spare bytes, both flag states,
  short and repeated writes, seek, reference counts and sized frees.
  Pack and ragdoll tests passed both modes.
* Strict hkhull1 -> hkbuf2 (22 Win32 objects from hkbuf1): 122102 ->
  122069 unresolved (-33 names, -87 mentions), none added. Same 576
  duplicate names and 1431 startup stops (7180 visited, 3020 inputs).
  LNK1120 remains. Next: CC05A0 tagged string insertion; the mapper
  now requests hkOstream::WriteName along with units 1716 and 1950.

### Win32: tagged name insertion and attribute diagnostics

* CC05A0 masks the low ownership bit via hkStringPtr::cString(), then
  uses the shared writer (six bytes for null). COFF counts agree with
  PC calls for CE2AE0/CE5840/CE61C0/CEA810/E2E790 (2/4/5/1/2).
  Keep the void-pointer formatter distinct. E5CC00 passes the group's
  first field as its name after the matrix key, not another char pointer.
* test_hk_text.py --build out/hkbuf1/x86 passed /Od and /O2 with
  tagged, borrowed, percent-containing and null inputs, verbose/quiet
  missing matrices, exact text, ID, path and line. Packfile and
  ragdoll checks passed both modes. Six objects rebuilt; hkbuf2 ->
  hktag1: 122069 -> 122058 (-11 unresolved, -15 mentions), no additions.
  Same 576 duplicates, 1431 startup stops (7180 visited, 3020 inputs).
  LNK1120 remains. Next: inspect the remaining MessageBuilder teardown
  in unit 2352 against D02E70 before changing the event diagnostic.

### Win32: full time-of-impact queue warning

* D02E70 compares count against the low 30 bits of capacity and returns
  after CB1600, CC01C0, the +0C diagnostic and CC00E0. Preserve the
  PC text, source, line 1015 and F0323454. Between EnterCriticalSection
  and LeaveCriticalSection all 52 decoded instructions match the previous
  object after accounting for a 16-byte shift in local stack offsets.
* test_hk_text.py --build out/hkbuf1/x86 passed /Od and /O2 including
  full and non-full branches with both high flags set. This checks the
  warning and early exit, not simulation scheduling. Unit 2352 rebuilt;
  strict hktag1 -> hktoi1: 122058 -> 122055 (-3 names, -3 mentions),
  no additions, same 576 duplicates and same 1431 startup stops (7180
  visited, 3020 inputs), LNK1120. Next: CB1660 and the separate
  _hkErrorMessage stream wrappers in 1811.

### Win32: reference-count diagnostics and animation track reports

* CB1660/CB1750 use the native hkError slot (+0C), 512-byte stream,
  signed count at +6, conditional int3 and CC00E0 teardown. CB17B0
  is deleting destruction (not construction): free the stream through
  the current heap only in the deleting arm, with the stored byte size.
* E4E660 uses the same slot, +1C/20 begin/end section, ID -1, 12 unsigned
  rows then one float. Verified all labels against the PC; the dynamic
  float count label is 010EC630, not the malformed 010EC6F40.
* test_hk_text.py --build out/hkerr1/x86 passed /Od and /O2 with the
  native default error callback. Verified filtered and enabled reports,
  break requests (intercepted only in fixture), signed limits, unchanged
  object bytes, sized destruction, exact 13 rows and parent section
  restoration. Pack and ragdoll tests passed both modes.
* Strict hktoi1 -> hkerr1 (60 objects including stream header users)
  -> hktrack1 (1704): 122055 -> 122043 -> 122021 (-34 names, -35
  mentions). No added names; same 576 duplicates, same 1431 startup
  stops (7180 visited, 3020 inputs). LNK1120 remains. Next: the five
  PC resource-handle warnings using three views of the same slot.

### Win32: resource link cleanup and child ownership

* E2E3F0 belongs to 1952. Removed the competing 1953 copy that freed
  field addresses instead of destructing each pair of tagged strings.
  E2E0B0/E2E4C0/E2EDB0/E2E790 share hkError +0C. Checked output, byte
  and child slot widths (16/1/4), parent +0C, child array +1C, and
  C90510/C905B0 locked references while moving a child.
* test_hk_text.py --build out/hkerr1/x86 passed /Od and /O2: borrowed
  and owned links, repeat clear, cycle rejection with a real report,
  transfer between parents with unchanged count and final removal.
  Pack and ragdoll regressions passed both modes.
* Strict hktrack1 -> hkres1 (1952/1953): 122021 -> 122009 (-12 names,
  -12 mentions); duplicates 576 -> 575, no new names, same 1431
  startup stops. LNK1120 remains. Next: verify the resource-database
  string comparison and character search against CB0FA0/CB1140.

### Win32: Havok name comparison and character search

* CB1140 jumps to EC7690. The D48440 quote parser, E2E0B0 dotted
  names and D86C00/D86D70 array brackets all borrow the first match.
  Use the const result and actual CRT declaration, not __strchr.
* CB0FA0 uses unsigned byte ordering and normalizes the mismatch sign.
  Made the existing reflection implementation public; removed private
  declarations from the E0CB80/E0CBE0 monitor copies, D48F00 version
  check and E2EDB0 handle lookup. Kept integer and C-linkage forms
  separate. Named caller instruction bytes and call counts in changed
  objects stayed intact. test_hk_text.py --build out/hkerr1/x86 passed
  /Od and /O2 including high bytes, first hit, missing and zero bytes,
  exact comparison signs, prefixes and embedded terminators.
* Strict hkres1 -> hkchr1 (1744) -> hkcmp1 (1796/1797/1803/1953/1964):
  122009 -> 122007 -> 122003 (-6 names, -25 mentions). No additions,
  same 575 duplicates and 1431 startup stops (7180 visited). LNK1120.
  Remaining __strchr caller: C43DA0, which calls EC7690 directly.

### Win32: CRT declarations in the INI and Gamebryo staging units

* C43DA0 calls EC7690 for the first colon and EC65A6 for the 64-byte
  copy. A57500 and A47BD0 use EC65A6 with 260 bytes and strlen+1
  respectively. Use CRT header declarations directly; no linker aliases.
  Rebuilt 2726/2769: no changes to named caller instruction bytes.
* python tools/test_win32_main_key.py passed /Od and /O2 with null
  output, null path, MAIN fallback, multiple separators, empty key
  and the 63-character boundary with guards on both sides.
* Strict hkcmp1 -> inicrt1: 122003 -> 122001 (-2 names, -3 mentions),
  no additions; same 575 duplicates and 1431 startup stops (7180
  visited). LNK1120. Next: D46D80 reflection ancestry checks.

### Win32: hkClass ancestry and resource lookup

* D46D80 walks the candidate's parents, comparing names, not class
  addresses. Restored hkClass ownership, one-byte hkBool, name +0 and
  parent +4. Observed both D46D40 reads, CB0FA0, D46D50 and ret 8 in
  the rebuilt method. E055F0/E05030 check for a missing candidate
  before forming the C++ reference, after both registry lookups.
* test_hk_text.py --build out/hkerr1/x86 passed /Od and /O2 with the
  production comparison, class methods and object lookup. The isolated
  registry records lookup order and traps unrelated dispatch. Checked
  self, different records with matching names, multiple levels, case
  mismatch, absent candidate and no requested type. Pack and ragdoll
  smoke tests passed both modes.
* Strict inicrt1 -> hktype1 (1948/1951): 122001 -> 121998 (-3 names,
  -6 mentions), no additions, same 575 duplicates and 1431 startup
  stops (7180 visited). LNK1120 remains. Next: the resource destructor
  at E04F80 also calls D46D80, but uses a global class at 01268748;
  investigate that object's type and initialization independently.

### Win32: hkReferencedObject and hkBaseObject reflection

* FBE770/FBF6D0 call D472A0 for 01268748/012691C8. These are 48-byte
  hkClass records, not the four-byte generated placeholder. The first
  stores the address of the second. Verified both CRT entries in 1681
  (offset 1616 then 1792 of 857 entries), typed InitializeClass ret 34h,
  and the D470F0 root interface test (hkBool, ret 4).
* 010CC488 has two 24-byte members: unsigned memSizeAndFlags at +4,
  signed referenceCount at +6; both SERIALIZE_IGNORED. Reconciled
  statistics, copier, resource cleanup, version comparisons and the
  address getter. C90360 now uses CF6170 from the real native method.
  The class record selects the reference-release vs sized-free path
  in E04F80; that routine still needs its two original vtables.
* Win32 test_hk_text.py --build out/hkerr1/x86 passed Od/O2 with
  native reference support and a recording CF6920 sink. Tested parent
  identity, member names/flags/offsets, root-only interface count,
  skipped reference fields, empty descendants and nonempty selection.
  Pack and ragdoll regressions passed both modes. No full loader run.
* Strict hktype1 -> hkroot1 -> hkroot2 -> hkroot3 (1681, 1682, 1754,
  1803, 1946, 1951, 1971, 2781, 2800 and native ref): 121998 -> 121978
  (-20 names, -24 mentions), no additions, same 575 duplicates and
  1431 startup stops (7180 visited, 3020 inputs). LNK1120 remains.
  Next: verify the other D472A0 argument records before sharing storage.

### Win32: 24 additional Havok descriptors without local member arrays

* Checked all 13 D472A0 arguments and pointed-to names against the PC
  for the 24 entries in SIMPLE. Seventeen inherit hkReferencedObject,
  five are independent interfaces, two are standalone with no interfaces.
  hkWorldMemoryAvailableWatchDog has version 1. Rebuilt 1681/1682,
  2251, 2332, 2411 and 2856-59. All 857 CRT entries kept the same
  offsets and order; each new symbol has hkClass storage, not an int.
* test_hk_text.py --build out/hkerr1/x86 passed /Od and /O2 including
  all 24 descriptors, root flag, version and address getters CFDAD0,
  D078D0, D9FC60, DFB4F0. Strict hkroot3 -> hksimple1: 121978 ->
  121933 (-45 names and mentions: 24 names, 17 parents, 4 typed data
  references), no additions, same 575 duplicates and 1431 stops (7180
  visited). LNK1120 remains. Next: records with plain member tables,
  excluding unverified class/enum pointers, defaults and attributes.

### Win32: 96 Havok records, 338 member fields and 81 getters

* x64_hk_plain_records.py holds the typed facts, not executable bytes.
  Verified the 13 PC arguments per D472A0 call and 96 descriptor names.
  Compared the compiled field names via COFF relocations and the other
  20 bytes of each member against all 338 PC entries. The 857 startup
  records in 1681 kept identical CRT slot ordering and symbol names.
* Verified each of 81 PC mov eax, address / ret getters and each rebuilt
  getter's one relocation to the matching hkClass. Checked all declarations
  including alternate units. Rebuilt 23 Win32 units (1681/82, 2185/89
  and 17 staging units). These are not changes to the modular probes.
* test_hk_text.py --build out/hkerr1/x86 passed /Od and /O2 covering
  96 initialized types, 338 members, shape ancestry, bone and AABB
  address/field checks. Pack and ragdoll regressions passed both modes.
* Strict hksimple1 -> hkplain1: 121933 -> 121625 (-308 names and
  mentions). No added names; same 575 duplicates and 1431 startup
  stops (7180 visited). LNK1120 remains. Total hktype1 -> hkplain1:
  -373 unresolved, -377 mentions. Next: review remaining plain records
  with packfile and mesh-material consumers separately.

### Win32: packfile headers, mesh material classes and convex pieces

* PC DBC860 and DBC960 use distinct 64/48-byte records. The header
  smoke test now passes the real descriptor to the recording sink and
  checks field offsets, array lengths and the separate section metadata.
  D49DC0 and D4A2B0 compare different material identities sharing
  the same parent (DCCB30); DFD2D0 returns the convex piece class.
* Checked 101 descriptors, 368 member records, 87 getters against the
  PC, and all 857 initializer slots against hkplain1. Rebuilt 17 units
  including writer, both mesh sources and staging variants. Pack, text
  and ragdoll tests passed /Od and /O2 on out/hkerr1/x86.
* Strict hkplain1 -> hkpmeta1: 121625 -> 121607 (-18 names, -20
  mentions), no additions, 575 duplicates and 1431 startup stops
  unchanged (7180 visited, 3020 inputs). LNK1120 remains. Next:
  member tables with verified references to other class records.

### Win32: 34 records with 40 class links, 110 fields and 31 getters

* Verified the PC's CC0BC0 snapshot uses the root container record.
  Nested references are native class addresses (no executable data
  dependency). Checked COFF names/field bytes and class relocations
  for 135 descriptors, 478 fields and 40 links, unchanged 857 startup
  slots. All 31 new getters reference their PC-matched descriptors.
* Rejected hkgraph1: the DFC240 tire-mark wheel getter requested a
  private copy of the global. Corrected the declaration scope, rebuilt
  all 17 units and repeated pack, text and ragdoll /Od and /O2 tests
  including root variant and skeleton links. All passed.
* Strict hkpmeta1 -> hkgraph2: 121607 -> 121488 (-119), none added;
  575 duplicates and 1431 startup stops unchanged (7180 visited).
  LNK1120 remains. Next: circular track and collision-body metadata.

### Win32: reciprocal track and self-referencing collision records

* DFC370 returns the subtrack record: its parent owns a subtrack array
  whose element metadata points back. hkpCdBody's parent member at +12
  refers to its own class, with SERIALIZE_IGNORED. DDC593 and DFDF10
  use the same hkMonitorStreamStringMap record. No executable imports.
* Checked 139 records / 487 member entries / 45 nested class links and
  120 mapped getters against the PC, with the original 857 initializer
  positions intact. Both new compiled getters have the right relocations.
  Text, pack and ragdoll tests passed /Od and /O2 (out/hkerr1/x86).
* Rebuilt 1681-82, 1986, 2856-59. Strict hkgraph2 -> hkcyc1: 121488
  -> 121476 (-12), no additions. Same 575 duplicates, 1431 startup
  stops, 7180 visited / 3020 inputs. LNK1120 remains.
* Next: hkxAttributeGroup. E5C490 masks the low tag bit and compares
  names via CB0FE0. E5C540 checks the object's runtime class through
  D477A0 and releases its temporary reference on both outcomes. Verify
  the ECX receiver and return value for E5C5B0..E5C690 before connecting
  the queued animation records; several declarations lose both.

### Win32: scene attributes, typed samples and group ownership

* E3E7E0..E3E8E0 and E5C490..E5C540 now walk the holder and groups
  with the PC strides, mask tagged names, compare via CB0FE0 and use
  the real registry via D477A0. Variant lookup retains; object lookup
  borrows. E5C5B0..E5C690 take the group in ECX and return the typed
  sample object. Restored conversion and warning paths through E5CC00,
  including E63E80's untouched output for an unknown enumeration.
* Verified 146 records, 499 members and 126 mapped getters against the
  PC. Checked the six new getter relocations and all 857 initializer
  positions. Rejected hkatt3: the array destructor error changed names.
  E3EAA0 and DFD840 now destroy the elements of both borrowed and owned
  arrays, freeing only owned storage by masked capacity, inner first.
* Rebuilt 27 units. Text / attributes (including release counts, buffer
  order and sizes), pack and ragdoll passed /Od and /O2 in hkerr1/x86.
  Strict hkcyc1 -> hkatt4: 121476 -> 121372 (-104 names, -113 mentions),
  none added. Identical 575 duplicate names and 1431 startup blockers
  (7180 visited, 3020 inputs). LNK1120 remains. Next: verify attribute
  copying and replacement (E3E950, E5CCE0), including aliasing.

### Win32: attribute copies and overlapping array moves

* E3E950 starts the holder with one reference and copies its groups into
  fresh storage. E5CCE0 assigns the name, clears entries, then reads the
  source size. Self-assignment thus clears the entries but keeps capacity.
  E5CEC0 inserts via E5CDB0 with zero deletions. Moved tails have no
  refcount traffic; inserted names are copied, objects retained.
* Rebuilt 16 inputs. /Od and /O2 tests exercised holder copy, independent
  names, shared variants, shifting left/right, buffer reuse, self-copy
  and destruction. Pack and ragdoll also passed.
* Strict hkatt4 -> hkcopy2: 121372 -> 121358 (-14 names, -15 mentions);
  no additions. Same 575 duplicates, 1431 startup blockers, 7180 visited
  and 3020 input objects. Game still blocked at LNK1120. Next: check
  node ownership at DFD900 and E3ED80 before replacing the scalar delete.

### Win32: finish-loaded scene node cleanup

* E3ED80 destroys user text, annotations, child references, matrices,
  object and name before releasing attribute groups. Confirmed the seven
  reflected fields against the PC class record and checked compiled COFF
  member teardown order. Both scalar wrappers (DFD900, DFD8D0) are now
  emitted by MSVC and use the shared router blockFree with the stored
  16-bit size at +4. No change to unrelated hkReferencedObject classes.
* /Od and /O2 passed: DFD800 vtable identity, repeated child references,
  borrowed slots cleared, owned frees 8/128/16/72 bytes in order, explicit
  destruction without freeing the child. Text, pack, ragdoll passed.
* Rebuilt 17 units. Strict hkcopy2 -> hknode1: 121358 -> 121353 (-5,
  -6 mentions), none added; 575 duplicates, 1431 startup blockers and
  7180 visited unchanged. LNK1120 remains. Next: node descriptor graph
  depends on the hkxAttribute Hint enum; preserve the enum and all links.

### Win32: node, holder, group and attribute descriptors

* Connected the four PC pointer getters DFD7B0, DFDD20, DFDD80 and
  E024F0. Verified all 150 descriptors and 511 fields, 52 class links
  and 130 mapped getters. The 857 startup initializer positions are
  unchanged. COFF values and name relocations for all six Hint entries
  match 010E3618. No class defaults or field enum pointers invented.
* Rebuilt 1681-82, 2856-59, 2862-65. Pack, text (including cyclic child
  metadata and the holder chain), ragdoll passed /Od and /O2.
  Strict hknode1 -> hknmeta1: 121353 -> 121338 (-15 names), none added.
  575 duplicate names and 1431 startup blockers remain (7180 visited).
  No executable. Next: inspect the remaining single-enum descriptors
  and node selection / mesh user channel dependencies.

### Win32: typed Havok scene, mapping and physics records

* Added 16 verified records (14 with a single declared enumeration).
  Checked the complete 166 records, 572 fields, 59 links, 146 mapped
  getters and 62 values across 15 enum tables. Compiled objects retain
  the 857 initializer positions and all 16 new getter relocations.
  The HLSL filename entries in shader and effect data are distinct.
* Rebuilt 1681-82, 2838-41, 2856-59 and 2862-66. /Od and /O2 text,
  descriptor, ownership, ragdoll and pack tests passed. Strict hknmeta1
  -> hkenum1: 121338 -> 121268 (-70), no additions. Same 575 duplicate
  names and 1431 startup blockers (7180 visited). No game image.
  Link log SHA256: 4a8eb0e76af3487e8119297c723bf4f1f250dcaad0f2a6e77874c04ff927bb18.
* Hold 0126CA88 until the packfile writer is checked, 0126C860 until
  verifying the statistics serializer, and 01268940 pending convex
  statistics calls. Next: follow nested class links unlocked by these
  records, preserving the explicit enum and default-data exclusions.

### Win32: Havok multi-enum and cross-descriptor member references

* 13 more classes including welding, animation, vertex and frame data.
  DDBFD1 passes the frame descriptor to E0BD40. FC38F0 connects the
  timer enum to field 3. The raw member tables alone miss 27 runtime
  links: emit those as native relocations, including FC3270 (vertex),
  FC1530 (four quantization fields) and FBEF60 (two mesh fields).
  Only the extended mesh enum tables are included, not its defaults.
* Checked 179 records, 603 fields, 63 member class references, 35 enums
  and 311 items including mesh tables. All 12 new address getters
  target the expected symbols. Same 857 initializer positions. Text,
  descriptors, packfile, ragdoll /Od and /O2 passed. Rebuilt 18 units.
* Strict hkenum1 -> hkmulti1: 121268 -> 121219 (-49 names, -50
  mentions), none added, same 575 duplicates, 1431 startup blockers
  (7180 visited). No executable. Next: derived constraint atoms.
  Link log SHA256: 77a9cd120e5ed5241144b45d679c415cb50392e885dbc8a3cd69eb8119da9ba0.

### Win32: derived constraint atoms, atom groups and vertex buffer

* 26 records, 58 fields and 12 class links added. Verified all 26
  PC address returns, including DE8250 (translations, not E02530).
  COFF checks cover 205 descriptors, 661 fields, 184 getter mappings,
  all 26 new getter references and unchanged 857 initializer entries.
* Rebuilt 1681-82 and 2856-59. Text/descriptor, ragdoll and packfile
  tests passed /Od and /O2. Strict hkmulti1 -> hkatoms2: 121219 ->
  121122 (-97), none added. Same 575 duplicates and 1431 startup
  blockers, 7180 visited. No game image. Both link logs match after
  removing redundant generator entries. Next: packfile reflection
  descriptors CA58, CA88, CAB8, CAE8; keep CA88 distinct from EE20.
  Link log SHA256: 4d40957ab1c2305c4395f898d76d8ffa4d19aaa013620b421ff0815ca4d727f9.

### Win32: packfile writer and reflection class descriptors

* Native CAE8/CA58/CAB8/CA88 used in that order at DBC670 and DBCEA0.
  COFF also confirms CAB8/CA58/CAE8 at DBE4D0. CA88 is distinct from
  EE20 even with the same name and fields. DBDF30 gets the descriptor
  name, not the descriptor address, for the map key. FC3B30/BB0/BF0
  supply the five member enum references. Verified all 209 records,
  686 fields, 188 mapped getters and unchanged 857 initializer positions.
* /Od and /O2 pack, text/reflection and ragdoll tests passed including
  E04CC0's subtype edit (byte 13, declared member 2); not a test of
  the entire legacy update traversal or of writing a complete packfile.
  Rebuilt 14 units. Strict hkatoms2 -> hkmetapack3: 121122 -> 121093
  (-29 names, -30 mentions), none added. Still 575 duplicates, 1431
  startup blockers (7180 visited) and no game image. Next: writer
  section tags and DBDEF0 forwarding to DBDD40.
  Link log SHA256: db6e918cc8e3f84594189a1cee5fe8fefef58c8833b9a197bddc9667de4a9e3f.

### Win32: packfile section string allocation and release

* CB1410 returns CB1160's duplicate using the TLS heap. CB1190 passes
  that heap first to C856C0. C85690 stores heap and byte count in a
  16-byte header. DBDF60 releases the section tag copies at writer+64.
  Verified empty, high-byte and section strings, terminator, header,
  cleared owner on release, supplied allocation size and null cleanup.
* Rebuilt 1744/1747/1787/1949. Win32 text, pack and ragdoll /Od and
  /O2 passed. Strict hkmetapack3 -> hkstrdup1: 121093 -> 121087
  (-6 names, -8 mentions), no additions, same 575 duplicates and
  1431 startup blockers (7180 visited). Ten C linkage mentions remain.
  Next: join the section maps and tag lookup. No game executable.
  Link log SHA256: 3a2fa7fd8a845663bd570bb701b4ed724a46365a9a0270fab9c892664a881f60.

### Win32: cached string map, registry and relocation pool

* D87410-D87860 use three parallel lanes (hash, borrowed key, value).
  The TLS heap owns the table, not its keys. E02800 duplicates new pool
  names, D47AA0 falls back to the class name, and D478E0 uses type info.
  Preserve the distinct +8 and +C registry maps and the one-byte validity
  output. The unrelated DC8080 container is unchanged.
* Rebuilt 1960/2581/2831. Win32 text (including signed bytes, colliding
  keys, growth before replacement, wrap-around removal, iteration, clear
  and release), pack and ragdoll passed /Od and /O2. Strict hkstrdup1 ->
  hkmap1: 121087 -> 121067 (-20 names, -25 mentions), no additions, same
  575 duplicates and 1431 startup blockers (7180 visited). No executable.
  Next: connect the section tag and class maps on the packfile writer.
  Link log SHA256: 72ecf12f4c16c2ba2d01d861abe9a586dff2274a0afbf467fb2692161586eb52.

### Win32: packfile sections and pending writes

* DBDD40, DBDEF0, DBDF30, DBDDC0 and DBDE40 share one prefix view.
  The pointer table at +9c is distinct from the class-name map at +a8.
  Section selection uses the original object, then its class and parents,
  then the tag. The resolved class controls whether +94 or +98 advances.
  DBC670 uses the three real section strings across the writer pair;
  neither missing constructor dependencies nor table entries were stubbed.
* Rebuilt 1744/1827/1947/1949/1953/2579/2581. Win32 /Od and /O2 text,
  pack and ragdoll passed, including tag ownership, uniqueness, precedence,
  pending record layout and counters. Strict hkmap1 -> hksec3: 121067 ->
  121050 (-17 names, -20 mentions), no additions, same 575 duplicates
  and 1431 startup blockers (7180 visited). Full game still blocked.
  Next: C90940 growth of eight-byte pairs at DBD847, DBD2F1 and DBE4A2.
  Link log SHA256: ba9875cbb23875ddb86b3740aea9198dc421c658a5658f661c181f6e97536245.

### Win32: binary writer header array, alignment and pair growth

* DBD620 calls DBC7A0, DBC860 and DBD720. The retail save call passes
  options, the stream at context+1c, the section count at +8 and the sink
  at +20. Restore the actual header call in place of the arithmetic helper.
  DBD847, DBD2F1 and DBE4A2 reserve eight-byte records via C90940.
* Win32 /Od and /O2 text, pack and ragdoll checks passed: compared all 48
  bytes per section including the 19-byte copy limit, growth and shrink,
  tested borrowed and owned pair arrays and 4/16/32/64/128-byte padding.
  This is not an end-to-end save. Rebuilt 1947/1949; strict hksec3 ->
  hkpacktags26: 121050 -> 121045 (-5 names, -7 mentions), no additions,
  same 575 duplicates and 1431 startup blockers (7180 visited).
  Next: reconcile the context lifetime at DBD8A0/DBD910 before joining
  the object and deferred write paths. No executable yet.
  Link log SHA256: 127aa8c30ca199401eaf72914273a9f3d09a71a87b7695196486ee1f32e10a0f.

### Win32: initialized Havok host rules and packfile version

* 011B7B88 on disk is 04 00 00 01. The initializer FBFFC0 referenced
  at 01010048 sets byte 1 from the DWORD at 010D6AE4 (1). Use the
  resulting 04 01 00 01 for Win32 only. Keep the explicit conversion
  target 010D6AE8 distinct. DC1670 and DC1680 copy one four-byte value.
  DC0FB0 returns the same Havok-7.1.0-r1 string referenced directly at
  D47DAD, DB79FA and D49142. DC0640 checks each host byte separately.
* Rebuilt 15 Win32 objects. Text, pack and ragdoll tests passed /Od
  and /O2, including the generated validator for a constructed matching
  header, four layout errors, invalid magic, null and version failures.
  Strict hkpacktags26 -> hkhostrules26b: 121045 -> 121025 (-20 names,
  -27 mentions), no additions, unchanged 575 duplicates and 1431 startup
  blockers (7180 visited). This does not establish game startup or a
  complete save/load. Next: relocation cleanup E028E0 and E029D0.
  Link log SHA256: f34e6b6f27b5a40799789e213287e4a8596a551e556bb45b511ec86dd3329ac5.

### Win32: Havok packfile relocation ownership

* DBD870 initializes four empty lanes and a null pool. E029D0 releases
  copied strings before clearing the table. E028E0 destroys that optional
  pool then releases owned lanes in reverse order (8/8/16/8 byte strides),
  clearing counts before callbacks. This is not an idempotent reset.
  E2F1E6 releases only the table: its keys are borrowed. Keep 8-byte
  in-memory finish records distinct from 12-byte serialized records.
* Six objects rebuilt. Packfile, text/allocator and ragdoll checks passed
  /Od and /O2, including an allocated header fixup, colliding pooled names,
  release order, masked capacities and preservation of borrowed storage.
  Strict hkhostrules26b -> hkrelocs26a: 121025 -> 121009 (-16 names,
  -17 mentions), no additions, same 575 duplicates and 1431 startup
  blockers (7180 visited). Next: borrowed class-name maps in DBCEA0 and
  DBC960. Neither the full game nor end-to-end serialization is working yet.
  Link log SHA256: 3441cb7763d63cd0a0d41f95917ecdfe8299cf427c7a89eb82710dc36a6766cc.

### Win32: Havok binary packfile class names

* DBCEA0 uses a temporary borrowed-key set in addition to the writer's
  +30 offset map. DBC6F0 writes a signature (byte-reversed if requested)
  and tag 9 before recording the relative name offset and writing the
  terminated name. DBCBBF and DBCD98 query that map with fallback -1;
  ordinary types are at entry +4 while the indexed root class is at +0.
* Rebuilt the binary writer. Text, packfile and ragdoll checks passed
  /Od and /O2. Exercised the generated name loop with four built-ins,
  repeated names in distinct storage, collisions, both byte orders and
  a nonzero origin. The isolated test supplies a fixed signature and
  recording stream, not a CRC calculation or a complete save.
* Strict hkrelocs26a -> hkbinmaps26a: 121009 -> 120997 (-12 names,
  -13 mentions), no additions, same 575 duplicates and 1431 startup
  blockers (7180 visited). The full link still fails. Next: reconcile
  DBD8A0/DBD910 context lifetime and platform writer methods.
  Link log SHA256: 6b1df9026484d0afed0440ea0866b98e961e876b9b82d23de0398f0dd1626ffa.

### Win32: Havok offset-only stream and platform writer

* Recovered all six offset-only methods from 010EA388 and the PC code.
  E02E90 subtracts end-relative offsets. The cursor wraps at 32 bits;
  the high-water comparison is signed. E02A80 emits converted hkClass
  data to the real sink with temporary relocations, releases those via
  E028E0, then counts the original data from the original stream position
  with the caller's relocations. Status belongs to the final stream.
* Rebuilt both units. Pack, text and ragdoll tests passed /Od and /O2.
  The focused E02A80 test supplies a recording cache and copier; no-cache,
  ordinary and converted hkClass paths covered, not full serialization.
  Strict hkbinmaps26a -> hkoffset26a: 120997 -> 120991 (-6 names,
  -6 mentions), no additions, same 575 duplicates and 1431 startup
  blockers (7180 visited). Next: verify E02CB0 cache hit/miss and the
  CB1980 pointer lookup. The full game remains unlinked.
  Link log SHA256: f69e5faa4927bfad950d1376d9b68bf9d6ebc863769931c401fd09b836bb548f.

### Win32: platform and tree pointer-map reads

* CB1980 calls CB18F0 and writes the paired value only for a live slot.
  E02CB0 reads it at cache +0; D08940 reads it at manager +50, then
  calls C85750 and requests insertion only on a miss. Neither key is
  text. The activation method still needs the CB1870 insertion provider.
* Three objects rebuilt. Text/activation, pack and ragdoll checks passed
  /Od and /O2 (pack rerun after temporary executable cleanup hit WinError 5).
  The lookup and activation test used a recording insertion sink: empty
  map, zero value, wraparound collision, untouched miss output and exactly
  one insert request. Cache creation on miss is not yet tested.
  Strict hkoffset26a -> hkptrcache26a: 120991 -> 120987 (-4 names,
  -4 mentions), no additions, same 575 duplicates and 1431 startup
  blockers (7180 visited). Full link still fails. Next: check CB1870
  growth before binding insertion and the E02CB0 deep-copy dependency.
  Link log SHA256: 918dd7cc693b5c34db553a2519b33b9195f4cb3f489591a86a1fbc5997a369c9.

### Win32: pointer table growth, tree insert and monitor record reader

* CB1870 grows before probing if twice the count exceeds the mask.
  CB1AC0 uses at least eight slots, reinserts live pairs in index order
  and respects the old borrowed flag. CB1A90 clears keys before releasing
  owned storage. D08940 now inserts through the real allocator.
* All three E0CD20 reader bodies were identical. Keep unit 1796 as
  provider, verifying each body before removing the duplicate variants.
  DDC44D passes the same pointer table; DDC41E reserves eight slots for
  zero requested items and DDC61F releases it before A29680 (ret).
* Rebuilt six units. Text, packfile and ragdoll checks passed /Od and
  /O2. Covered borrowed and owned growth, repeated key replacement,
  real tree writes, all ten monitor tags, extra keys for L/O, skipped
  small words and the unknown-tag stop. No full statistics capture yet.
  Strict hkptrcache26a -> hkptrgrowth26a: 120987 -> 120981 (-6 names,
  -10 mentions), duplicates 575 -> 574, no additions. Same 1431 startup
  blockers (7180 visited). Next: E02CB0 cache copy and layout conversion;
  the full game remains unlinked.
  Link log SHA256: 710434d64a0d0392fa94cb6ca0fc94805891cc7234abc1b03722a21ab2dfff67.

### Win32 Havok array output stream (2026-12-26)

* CC0630 adopts a new writer's first reference. CC06F0 starts at the
  payload length and keeps a trailing zero outside it. CC0780 releases
  the array and its 12-byte header only for ownership zero. D46B30 is
  the seek slot (end minus offset), not an unrelated capital-S method.
  Connect the inspector and snapshot callers to the same typed array.
* Rebuilt five units. /Od and /O2 text, packfile and ragdoll tests passed.
  Tested virtual writes, overwrite, zero-filled growth, negative seek,
  append/reset, borrowed inline storage, owned header and writer release.
  No full asset conversion or viewer session tested.
* Strict hkptrgrowth26a -> hkarraywriter26a: 120981 -> 120973 (-8 names,
  -12 mentions), same 574 duplicates, no additions. Unchanged 1431
  startup blockers (7180 visited). Next: E4AFE0 graph copy storage.
  Link log SHA256: 2be35f953ac0a389d522bd33c1572b72afc67981c455056c71357dd9de7499d7.

### Win32 Havok object graph storage (2026-12-26)

* E4AFE0 uses the shared stream, typed relocation lanes, pointer tables,
  host layout and easy allocator. Publish all previous copies before the
  loaded callbacks. Pending duplicate objects remain distinct; the final
  table entry supplies the target even for an untyped global fixup.
* E03120 preserves both layouts, 32-bit flags and byte-order mismatch.
  E04920 now constructs the actual D60830 archive with a writer reference
  and releases it via D60590. E03360 tells at +20 and writes at +10,
  restoring the router stack after both aligned and unaligned positions.
* Four compiled units. /Od and /O2 text, packfile and ragdoll tests
  passed. Graph fixture supplies only field serializers for this path:
  empty output, repeated child, cycle to offset zero, prior copy, local
  fixups, zero padding and notification order. Production saveBody and
  saveExtras remain unresolved; not a complete asset round trip.
* Strict hkarraywriter26a -> hkdeepcopy26c: 120973 -> 120950 (-23 names,
  -29 mentions), same 574 duplicates and 1431 startup blockers (7180
  visited), no additions. Next: platform cache E02CB0 / E02D40.
  Link log SHA256: 7663d2c8344b511845cb235e4c8d7d541d24f0bf557a2588a6a6edb9cbb05660.

### Win32 Havok platform conversion cache (2026-12-26)

* DBDB10 uses the four-byte host layout and offset writer. E02BB0
  allocates a 24-byte copier with flags 2; only a different destination
  needs the 36-byte cache. E02CB0 distinguishes a cached null from a
  miss and passes the processed table at +12 to DC1BB0. E02D40 frees
  only root allocations, not interior addresses in the copies table.
* Connected E02A80's two-pass writer, E02A40 short-write result, and
  DBE150 / DC9EC0 pointer lookups and inserts. Rebuilt 1949/1955/1969.
  Text, packfile and ragdoll tests passed /Od and /O2. Tested host path,
  real cache hits and misses, two roots, visited gate and cleanup. The
  isolated tests supply field serialization, the inner retarget routine,
  and a recording copier for the two-pass case, not a full conversion.
* Strict hkdeepcopy26c -> hkplatform26b: 120950 -> 120924 (-26 names,
  -28 mentions). No additions, same 574 duplicates, 1431 startup blockers
  (7180 visited). Next: DC1960 member hierarchy and alignment dependencies.
  Link log SHA256: dfe39c571361404916c5859fd0cf03820e9afef02ef72bc10b8b019ade2e6766.

### Win32 Havok reflection layout (2026-12-26)

* Verified 35 records against PC 011B6AB0 including id, text, signed
  size and alignment. D868A0 returns a 12-byte record; checked the six
  +8 reads in CF61C0, D47490, D476E0, DBBD90 and DBC150. D476E0 calls
  CB1260 only for an unsigned width <=64. D86A90 and DC1850 apply
  different rules for explicit alignment; preserve the distinction.
* DC1960 uses a heap visited map, temp hierarchy array and verified
  inherited member lookup. Replaced the test's layout stand-in with
  production code. Five units rebuilt; /Od and /O2 text, packfile and
  ragdoll suites passed: visited cycle, nested tuple, base padding,
  empty base, 64-byte copy limit, sentinel widths, element sizes.
  Field serializers still use test-only fixtures for graph traversal.
* Strict hkplatform26b -> hkmlayout26c: 120924 -> 120895 (-29 names,
  -30 mentions). Across four batches since hkptrgrowth26a: -86 names,
  -101 mentions, no additions, same 574 duplicates and 1431 startup
  blockers (7180 visited). Next: D86BC0 enum setter receiver.
  Link log SHA256: 3e07c5a0d0883374249bd6e5f12a36a846c9f51c290ca940bd03a94dada104b5.

### Win32 Havok native enum writes (2026-12-26)

* PC DC30F8 passes the copier in ECX to DC1BF0. Both enum and flags
  branches check the descriptor at +8 before reading the source via
  DBA990 (handle +4, virtual slot 12). D86BC0 passes the same member
  receiver to D86980. Restore both member calls without function casts;
  stride uses D86940 and D86980 as at DC2E13 and DC2E2A.
* Four units rebuilt. Win32 /Od and /O2 text, pack and ragdoll checks
  passed, including enum and flags, missing descriptor, invalid kind,
  unaligned 1/2/4-byte writes with sentinels and unsupported width 8.
* Strict hkmlayout26c -> hkenum26a: 120895 -> 120890 (-5 names and
  mentions), none added; 574 duplicates and 1431 startup blockers
  unchanged (7180 visited). Full game still fails to link. Next:
  verify the remaining DBA990 readers separately from array indexing.
  Link log SHA256: 80baf742dc6a41dd50a9f1d0c72443507ab2f16263f7bd1b5f77c225e44dd819.

### Win32 Havok data values (2026-12-26)

* DBA990 and DBAA00 read the same object and handle via slots +30 and
  +3C (hex); the second returns a real, not void. DBAA30 sign extends
  its int before +40. Checked DCAF70, DC4FA0, DC5AB0, DC6720, DBE980,
  DBFEF0. The PC switch at DC53B4 shares 2/4, 7/30 and 9/10, explaining
  11 integer arms with eight PC call sites. Rebuilt objects use the
  three verified slots and six float reads consume x87 results.
* Seven units rebuilt. Both Win32 /Od and /O2 suites passed (text,
  pack, ragdoll), including handle identity, negative float, signed
  integer extension and unrelated-slot checks. Full serialization
  remains untested. Next: value string and vector dispatch.
* Strict hkenum26a -> hkvalue26a: 120890 -> 120878 (-12 names and
  mentions), none added. Same 574 duplicates and 1431 startup blockers
  (7180 visited). No runnable game yet.
  Link log SHA256: 30744978d54d39a6a5b38588052cdd05ae8340a2fb33142e8798a93b4b6a0c7a.

### Win32 Havok value dispatch and matrix copies (2026-12-26)

* Matched ten DBA9A0 and eight DBA9C0 reads to handle-based slots
  +38/+2C (hex). DBAA90 preserves both integer limbs, DBAAB0 writes
  a real, DBAB10/DBAB30 forward vectors/strings. The rebuilt objects
  carry all seven writes. DC0043 and DC007A use D60B00 and DBED30.
* DC1D30/DC4A80 still use array indices, DC4FA0 member handles. All
  three now call the four shared column copies in PC order: C6CD00,
  C6CD30 twice, DC3710 and C6CD60. Checked all fifteen relocations.
  Seven Win32 units compiled. /Od and /O2 text, pack and ragdoll passed,
  including null vs empty strings, vector widths, a wide negative value,
  exact 48/64-byte copies, self copies and adjacent sentinel bytes.
* Strict hkvalue26a -> hkvectors26b: 120878 -> 120846 (-32 names and
  mentions), none added, same 574 duplicates and 1431 startup blockers
  (7180 visited). Full serialization not exercised; the game does not
  link. Next: reconcile the C declarations for CB1410 with the native
  heap-backed C++ implementation.
  Link log SHA256: fd93da7a2e72409ef45fc319bb53c82ec956f8ded02cc6e9570fea580e8dca2b.

### Win32 Havok common string calls (2026-12-26)

* Verified CB10D0 byte counts and CB1410 heap copies across serialization,
  skeletons, debug streams and string buffers. The two actor variants
  use the same string assignment at C7E64F. D61A50 passes a byte count
  to CB1260, not a pointer. CB0AA0/CB0AD0 use the router heap; CB11B0
  takes the caller's allocator. Shared the bounded copy and retained
  the low-bit ownership tag in the assignment callers.
* Rebuilt 25 units; checked COFF references and passed /Od and /O2
  text, pack and ragdoll tests. Zero, short, exact and excess limits
  produced independently owned, terminated data of the right allocation
  size; all test allocations released. No in-game execution.
* Strict hkvectors26b -> hkstrcalls26a: 120846 -> 120831 (-15 names,
  -43 mentions), no additions, same 574 duplicates and 1431 startup
  blockers (7180 visited). Still unresolved: three names for the
  CB0B10 default slot and the RTM type-name copy at 2834.
  Link log SHA256: 5d67543146e03bad83660b7c48cc7bbd40914de31008fba09788e238cdf8d136.

### Win32 Havok tagged strings (2026-12-26)

* CB0B10 tests the untagged address before doing any work. The low bit
  denotes ownership; only owned strings go through C856C0. CB0AA0 and
  CB0AD0 duplicate with the router heap. The empty slot at 01268358
  is zero-initialized. CB0BD0 duplicates the source, not its end pointer.
* Rebuilt eight units including both statistics collectors, the class
  registry, HKX scene/texture/animation teardown and RTM type-name copy.
  COFF references reach the shared implementation. Kept the visual
  debugger separate pending review of its compatibility allocator.
* Win32 /Od and /O2 text, packfile and ragdoll tests passed. Checked
  borrowed storage, same-pointer assignment with a changed limit,
  replacement, double cleanup and a monitor name surviving its temporary.
* Strict hkstrcalls26a -> hktagged26a: 120831 -> 120817 (-14 names,
  -21 mentions), no additions, same 574 duplicates and 1431 startup
  blockers (7180 visited, 3020 objects). No executable or gameplay test.
  Link log SHA256: 38e91e7f33f3ae39dedb88fcfd618e495e9de1fd7be06a5f58c70c92a10a077d.

### Win32 Havok case-sensitive string comparison (2026-12-26)

* Matched the monitor, DDF070 collector, serialized class/resource,
  debugger, singleton, trace and process factory comparisons to CB0FA0.
  Preserved caller-side masks and null checks. D61680 returns the signed
  comparison; D616C0 writes a single less-than byte to the hidden result.
  Rebuilt 17 units. COFF shows 26 old calls replaced one for one by
  calls to the existing const char* comparison, no other external changes.
* Win32 /Od and /O2 text, packfile and ragdoll passed. The buffer
  regression checks both return forms, 25 pairs including high bytes
  and prefixes, the returned output address and its neighboring byte.
* Strict hktagged26a -> hkcmp26a: 120817 -> 120810 (-7 names,
  -22 mentions), no additions, same 574 duplicates and 1431 startup
  blockers (7180 visited, 3020 objects). Still no executable. Review
  remaining tagged cleanup sites by creator and heap, not name alone.
  Link log SHA256: 002870cc12c830fb9c0bff42b1fffb3b86a736a1c5c48f6a83bae884e4b41f72.

### Win32 Havok statistics collector and monitor node (2026-12-26)

* Verified DDF070, DDF680, DDF740, DDF970, DDEFF0 and E0D000/E0D0A0
  against the PC instructions. Units 1752, 1753, 1796 and 2852 now
  share the 88-byte monitor node, 6-byte command and tagged name table.
  The alternate 1797 analyzer no longer emits the primary unit's two
  node bodies. DDEFF0 is a deleting destructor, not an empty constructor.
  DDF970 forwards its receiver to makeTree, then destroys roots. Children
  are released in order even with a borrowed array; names belong to the
  input stream or external table. The primary collector's reserve, copy
  and heap calls use the verified router and array helpers.
* Five Win32 units compiled. COFF checked cross-unit calls. /Od and /O2
  generated-method tests passed including nested P/C/p, duplicate and
  missing names, byte swapping, unsigned sizes, self-first aggregation,
  reuse, unknown command, non-owning slots, copy lifetime and zero live
  allocations. Text, pack and ragdoll checks passed. Not an in-game test.
* Strict hkcmp26a -> hkstats26b: 120810 -> 120790 (-20 unresolved names,
  -33 mentions), 574 -> 572 duplicates, none added. Same 1431 startup
  names (7180 visited, 3020 objects). Next: collector map ownership and
  lifetime at DDF170/DDF240/DDFB40; vtable 010D8040 remains unresolved.
  Link log SHA256: 147466488e726f1073792af3e7f3cadccbc595a7a866525b5a4627e226528c0a.

### Win32 Havok allocation accounting and visited objects (2026-12-26)

* Verified D06F80 against the PC allocator call at +2C and null fallback.
  27 Win32 COFF calls retained (45 PC calls: 17 world arrays and three
  convex-piece arrays each use one compiled wrapper). The byte count
  is an integer, not an address. D06E60 retains all six padded labels.
  D06D90/D06E10 and DDFAB0 use the class size read at D470D0.
* DDF170/DDF240 initialize and release the +20 pointer map shared by
  DDFA10/DDFAB0. Both walks check CB1930 and insert before descending.
  Four layout assertions compiled. /Od and /O2 tests passed for size
  fallback and heap dispatch, labels, map growth, repeat visits, release,
  monitor tree, text, pack and ragdoll. No runtime game test.
* Strict hkstats26b -> hksizes26a: 120790 -> 120768 (-22 unresolved,
  -37 mentions), 572 duplicates unchanged, none added. 18 units rebuilt,
  same 1431 startup names (7180 visited, 3020 objects). Next inspect
  stream object begin/end calls and base lifetime; 010D8040 still open.
  Link log SHA256: e282749599be9850d97d31c4224b5dcc4952fd19aa18fae4bedc7f226d9506e4.

### Win32 Havok collector lifecycle and object walks (2026-12-26)

* Replaced the reconstructed receiver views with one abstract base (0x14)
  and stream (0x2c). COFF verifies all eight slots against 010CCE98 and
  010D8040, including the inherited class/contents slots and five pure
  base slots. MSVC emits the deleting destructors; the release uses the
  raw unsigned +4 word. The map goes before the stream and base.
* DDFA10/DDFAB0 visit once before recursion. D06D50 consults object then
  registry; D06D90 masks the size and, when enabled, uses registry only.
  DDF420 starts a padded record; DDF020 ends via +1C. Verified +0C
  referenced calls versus +18 directory calls and +14 chunk calls,
  including the generated writer and collision includes. D06FB0 is now
  shared by the sweep and contact manager. No borrowed PC vtable.
* Rebuilt 41 units; /Od and /O2 text/collector tests passed including
  recursive visit, flags, 70-byte boundary, class/size disagreement,
  P/C/p bytes, allocator rounding and ordered release. CF6920 remains
  a recording fixture only in the isolated test. Pack, AABB/kd and
  ragdoll regressions passed. Strict hksizes26a -> hkwalk26b: 120768 ->
  120754 (-14 unresolved, -16 mentions), 572 duplicates, none added;
  1431 startup names unchanged (7180 visited, 3020 objects). No EXE.
  Next: embedded collector at D63280/D63340 and resets at DDF030..50;
  reflected field enumeration in 1754 still needs its own treatment.
  Link log SHA256: 75285f1035258ddaecc0a508257fe6a98c513c2c2c5f98d70c77d7f29f907524.

### Win32 Havok pointer-map removal and world statistics (2026-12-26)

* CB19B0 takes a slot, not a key. CB1FB0 wraps it with key lookup and
  a status result. CB1A60 clears keys and retains the storage bit; CB1A90
  releases owned pairs only. Dictionary, packfile, display and two
  simulation paths now use that layout. DCB4B0 writes the value at +4.
* DDF030/40 clear only the seen map; DDF050 also resets stream length.
  D63370 uses the collector at process +20 (complete viewer +28),
  D63340 destroys that collector. This does not prove viewer startup:
  D63280 still needs the real construction path and base initialization.
* Rebuilt 15 units. /Od and /O2 passed wrapped-cluster removal, missing
  key, borrowed release, stream retention and revisiting the same object,
  plus pack and ragdoll checks. Strict hkwalk26b -> hkreset26b:
  120754 -> 120744 (-10 names, -13 mentions), none added; 572 duplicate
  names and 1431 startup names unchanged (7180 visited, 3020 objects).
  No EXE. Next: default error and HavokError map clears at +8 and +14.
  Link log SHA256: d09a06877cf20ffcc787551e6670e8170db01d1224b9b62f3ed9e31dd589dc22.

### Win32 Havok diagnostic filters (2026-12-26)

* The game handler has a pointer map at +14, not +08 (the latter is the
  default handler). 6265C0/626600 call 4A4840 for the router heap, then
  forward the original arguments to CB1870/CB1FE0. CB1FE0 selects at
  least eight slots, not a D3DX bitset. 625BD0 -> 6264F0 -> CB1A90
  releases owned pairs after file/line processing. 626630 is the
  three-word base initialization, folded into the map constructor.
* D2B3B0 writes one byte. D2B600 appends a 32-bit section ID; D2B6B0
  frees owned sections before filters. 010CE5D4 and 0102E388 remain
  unresolved on unit 1810 in the strict game link. The isolated test
  supplies address markers for table stores only; no virtual dispatch.
* Rebuilt 4 units. /Od and /O2 filter, section, ownership, statistics,
  packfile and ragdoll tests passed. Strict hkreset26b -> hkfilter26a:
  120744 -> 120718 (-26 names, -28 mentions), no additions; 572
  duplicate names and 1431 startup names unchanged (7180 visited,
  3020 objects). No EXE. Next: verify diagnostic message dispatch,
  callback signature, and stack tracing before unifying the two views.
  Link log SHA256: 4f50917c4f2b670c32ce5729e77ba04c4dcc5f29f52421cf81c4562926a1f3d5.

### Win32 Havok diagnostic dispatch and stack traces (2026-12-26)

* 010CE5D4 and 010D4DE4 now have compiler-built tables, verified via
  COFF (9 and 3 slots). Production Win32 CreateDefaultError uses that
  0x28-byte handler, not the alternate capture used by x64/standalone
  base smoke. D2B3B0 still returns a single-byte hkBool via the hidden
  result pointer and ret 8. Removed both table markers from text tests.
* DA2BC0 constructs in zeroed storage (01269A90); slot 01269A84 is
  published lazily and registered for reverse shutdown without startup
  creation. DA2840 resolves Windows DbgHelp APIs (system directory only).
  DA2B20 returns zero in the PC release; it does not walk the stack.
  D5F0A0 still inserts the root with no frames; DA2D20 skips insertion.
  DA2990 handles supplied frames and stops at WinMain.
* Rebuilt 1742/1779/1810/1832/2838/2841 and services/base/boot. Initial
  link exposed a missing singleton ctor; fixed by sharing the existing
  specialization. Strict hkfilter26a -> hktrace26c 120718 -> 120677
  (-41 unresolved, -44 mentions), 572 duplicates, no new names; startup
  identical (1431 names, 7180 visited, 3020 objects). No executable.
* /Od and /O2 tests: production service factory, sections/filter, no
  spurious stack heading, real symbol API initialization and cleanup,
  deterministic symbol/line callbacks for success, repeated missing
  symbol and WinMain, shared call paths/limits. Pack and ragdoll passed.
  Base-wide startup/shutdown is not proven. Next: leak allocator quit,
  pointer-map storage and release (D5F640 is not the call tree itself).
  Link log SHA256: d84a9237353ee4111770c377a1abd31d39e08294dc2b754235ebc5ba8396850b.

### Win32 Havok leak detector and debug snapshots (2026-12-26)

* PC 010CAD3C / CD0A60: embedded 0x48 allocator, critical section at
  +18h. Checked all 13 slots in the emitted object, including block vs.
  buffer wrappers. D5F640 clears the 16-byte allocation records via
  DC3980 and releases only owned storage. D5F320 separately releases
  trace nodes, table data, table header, then the tracer reference.
* D5EF20 and DD6EC0 use router debug (+14h) for snapshot storage and
  heap (+10h) for size queries. D2CAA0 and CB1260 both jump to EC44D0.
  /Od and /O2 covered wraparound removal, replacement, borrowed/owned
  growth, reallocation, bytes in use, separate heaps, snapshots and
  release order. Packfile and ragdoll regressions passed.
* Rebuilt units 1779/1793. Strict hktrace26c -> hkleak26b: 120677 ->
  120657 (-20 unresolved, -21 mentions), no additions; 572 duplicate
  names unchanged. Same 1431 startup blockers (7180 visited), 3020
  objects. No executable. Embedded owner integration remains separate.
  Next: snapshot sort DD6F20 and its DD6EA0 hidden-result comparator.
  Link log SHA256: 54f329ed581e233b600bcc318ca3455aa8db1dfcd376ba4e22332bd221d84762.

### Win32 Havok free-list and snapshot ordering (2026-12-26)

* DD7680/DD78F0/DD7B40/D600C0 (six sorts) pass DD70F0 for raw
  unsigned addresses. DD6F20 passes DD6EA0 for dereferenced unsigned
  values. Both return a pointer to a one-byte result, not a native bool.
  Use the two actual staged definitions with typed DD7D00 partitions;
  CB55D0's island-specific callback stays distinct.
* Rebuilt 1780/1781/1793. Strict hkleak26b -> hksort26a 120657 ->
  120649 (-8 names, -10 mentions), none added, 572 duplicate names
  unchanged. Same startup set (1431 names, 7180 visited, 3020 objects).
  No executable. /Od and /O2 passed unsigned high addresses, duplicate
  keys, callback result guards, metadata pairing, subtraction and free,
  diagnostic, packfile and ragdoll tests. Free-list allocator startup
  remains untested; next: reconcile its embedded FreeList with hkFreeList.
  Link log SHA256: 3e761cac7aa848f6984142e04bef35dc3be273f73c1d5657aa581f73107211f7.

### Win32 Havok embedded size classes (2026-12-26)

* PC D60270, D60020, D5FC70: 41 slots from +240h, size 34h each.
  DD7110 leaves +08h untouched, DD7650 calls DD74B0 directly, and
  equal aligned sizes release the duplicate via DD7200 and rewind only
  the most recent slot. 34 attempts register 20 unique classes. Shared
  table +ECh, registered prefix +190h; server counter +E8h is separate
  from both. Connected block/buffer requests, statistics, validation,
  walks, collection and teardown to the same list implementation.
* Rebuilt 1780/1781/1782/2845. Strict hksort26a -> hkfl26a 120649 ->
  120630 (-19 names, -21 mentions), no new names; 572 duplicates and
  1431 startup names unchanged (7180 visited, 3020 objects). No image.
  /Od and /O2 passed with reused and fresh generated headers: all 41
  mappings, slot guards, block reuse, validation, statistics, release
  ordering via recording server. Diagnostics, pack and ragdoll passed.
  Next: large-block server, including iterator/cleanup. Full allocator
  construction still blocked by the server and allocator virtual table.
  Link log SHA256: c435237909068515bcab23548d827970c206a7e7ddee5aaf74282568360c5d8b.

### Win32 Havok large-block server (2026-12-26)

* DD8D40 constructs 0xC4 bytes at owner +28h; +E8h is the server's
  used counter. The owner's table begins at +ECh. DD7F10 is shared by
  construction and DD7FC0 after page release. Removed duplicate reset
  bodies from the six DC staging inputs. Confirmed all eight compiled
  virtual slots against PC 010D7C34, including the non-deallocating
  DD8DF0 entry for embedded storage. No imported server vtables.
* DD8480 probes DD8180 before DD83C0 with a strict >256 byte remainder.
  DD8010/DD80D0 use the same tree layout as free and garbage collection.
  DD8A80 excludes 16 bytes; DD8A90 includes the header.
* Strict hkfl26a -> hklg26c: 1780-1782 and 2845-2850 rebuilt; 3020 objects.
  120630 -> 120606 unresolved (-24 names, -25 mentions), 572 -> 571
  duplicates, no new names or increased mentions. Startup unchanged:
  1431 names, 7180 visited. No game image. Both /Od and /O2 passed:
  tools/test_hk_large.py and test_hk_free_lists.py (fresh and reused),
  diagnostics, pack and ragdoll. Real free list + server over a recording
  page provider: 32 bin indices, split/coalescing, retained page reuse,
  critical allocations, release and embedded destruction. The outer
  allocator still lacks its own table. Next: memory walk and statistics.
  Link log SHA256: 00657234cce57682b0e3fe329dcd87ad2809d78edddbf4a9a8958e44969a76cd.

### Win32 Havok server walk and collection (2026-12-26)

* D600C0 uses DD8B20/DD8B60: current chunk, page, footer. Step by
  head & ~3, payload +16, in-use flag bit 1. DD8D70 uses DD8C20 page
  totals, +C0h payload bytes and DD8350; leaves output +8 untouched.
  D5FAC0 calls DD8790 on the same embedded server.
* hklg26c -> hklgiter26b: 1780-1782 and 2845-2850, 3020 strict inputs,
  120606 -> 120602 (-4 names/mentions), no additions. 571 duplicates,
  1431 startup blockers unchanged (7180 visited). No executable.
  /Od and /O2 passed fresh and reused large-server tests: empty and
  two-page iteration, exact sizes, retained statistic, selective purge
  and last-page release. Free lists, diagnostics, pack and ragdoll passed.
* This does not exercise the entire owner walk: PC D601DE compares the
  current sorted block pointer without a separate end check. Keep this
  separate from iterator validation. Next: reconcile the outer 24 slots,
  especially D5F970 passing a local size by reference to slot 3.
  Link log SHA256: 32de5f5c3950908a5c6e2c3e1940b20dbdce159a83461285d33e10f4458e5d72.

### Win32 Havok free-list owner and page provider (2026-12-26)

* CD0A60 embeds the 0x14 provider at +8, the 0xA9C allocator at +1C
  and the next table at +AB8. The cursor is +A98 inside the allocator.
  Reconciled the 24 allocator slots (010D1464), including inherited
  4/5/8, and 11 page slots (010D14C8). D60540 restores 010CAD0C;
  checked the emitted destructor writes the native base table. D88040
  and simulation callers share one 32-bit state word (01269200).
* hklgiter26b -> hkown26d, 23 rebuilt objects in 3020 strict inputs:
  120602 -> 120588 (-14 names, -18 mentions), no additions, 571 duplicate
  names unchanged. Startup unchanged: 1431 stops, 7180 visited. No EXE.
  Additional header consumers 2846-48 compiled with identical external
  references and unchanged named function bodies.
* /Od and /O2: fresh and reused owner and large-server tests passed;
  page rounding, hard limits, failed parent accounting, critical bypass,
  batch allocation/free, soft limits, statistics, guards and teardown.
  Free lists, text, packfile and ragdoll regression tests passed.
  The owner test supplies the backing allocator, not the full system.
  Next: CD06C0 parent binding and 012686CC publication/cleanup. The
  D601DE walk caveat above still applies.
  Link log SHA256: 5dfe287b90ecab7e09c762eb446f1f60ebc99b228d723b9db8bedcfe45b7d4af.

### Win32 Havok embedded frame and allocator publication (2026-12-26)

* C68230 calls CD0A60 then CD06C0. Constructor uses CBBFA0 frame
  defaults at +B00/+B04 and publishes +1C to 012686CC and +B08.
  Both mapped code references to 012686CC are writes. CD09D0 clears
  it before DeleteCriticalSection. CD06C0 writes the distinct backing
  allocator at +4/+18. Verified compiled stores, order and ret 4.
* hkown26d -> hkframe26a (1789/1790, 3020 strict inputs): 120588 ->
  120586 (-2 names, -3 mentions), no additions. 571 duplicates and
  1431 startup stops unchanged (7180 visited). No executable.
  Fresh/reused test_hk_owner.py passed /Od and /O2 including the
  native FrameInfo constructor and actual publication helper.
* This is not startup execution. NiStream uses FnvHavok::StartMemorySystem
  rather than the reconstructed system. Check the remaining thread cache,
  solver and critical-section dependencies before switching that path.
  Link log SHA256: cb801991b068515b9da35310525ee4bd88464f5216fec15994cfc03cc624abbd.

### Win32 Havok spin-count locks and broad-phase lifetime (2026-12-26)

* CF6DA0 initializes exactly 24 bytes via InitializeCriticalSectionAndSpinCount.
  Shared explicit lifetime for the memory-system locks, solver (+124, size
  13C), queue, reference lock, simulation (+78/+9C/+100/+140), display and
  broad-phase callers. Distinguish embedded cleanup from heap release.
  CF6B10..CF6D60 use one pointer at 01268794. D87A40 zero-extends the
  GetCurrentThreadId result. CF6D20 disables; CF6D30 resets only if disabled.
* D97010..D97100: checked 29 table slots at 010D3F7C, including A29680
  (ret) at slot 13. Correct lock at +10 and sweep arrays at +20/+A0.
  Inspected generated base and sweep scalar deleting destructors, preserving
  separate lock release and router free using the unsigned size at +4.
* hkframe26a -> hklock26c, 20 rebuilt of 3020 strict inputs: 120586 ->
  120553 (-33 names, -37 mentions), no new names or duplicate changes.
  571 duplicates, 1431 startup stops unchanged (7180 visited). No EXE.
  Fresh and reused test_hk_locks.py /Od and /O2 passed recursive exclusion
  across threads, mark ownership, reset, allocation failure, retry, reuse
  and release. Free-list owner, large blocks, lists, text, pack and ragdoll
  regressions passed. Collision dispatch not exercised by the lock test.
* Still unresolved: the D13BD0 sweep constructor has a separate base view,
  incorrect router names and reserve helpers. Check its arrays and allocator
  before connecting it to D97010. No x64, Gamebryo or Bethesda module edits.
  Link log SHA256: 18acc6aaffb6bf6929b35fd910159914a0769ab8161fd299eb37db435a385226.

### 2026-12-26: Win32 Havok 16-bit sweep lifecycle

* D182A0, D13BD0 and D182E0 now use the actual 0xe0-byte derived object,
  broad-phase base, router and reserve routines. C95CB5 uses the pointer
  at 011B37A0. Shared checked C linkage across the packed world and class
  vector views; only the world object's factory reference changed.
* Default marker request 0 at C90C38 produces one root. PC correction
  BB800400 uses a wide final midpoint. D14058 retains a root address
  across potential growth: use index zero in native code, not a write
  through an expired pointer if a 256+ request relocates the buffer.
  No claim of matching invalid storage access or invalid marker inputs.
* hklock26c -> hksweep26c: rebuilt 2091/2333 of 3020 strict objects;
  120553 -> 120544 (-9 names, -10 mentions), none added; 571 duplicates
  and 1431 startup stops unchanged (7180 visited). Still no executable.
  Fresh test_hk_sweep.py /Od and /O2 passed counts 0/1/3/8/256, rounded
  buffers, marker headers, sentinels, borrowed and owned overlap arrays,
  reverse axis release and deleting destructor. Lock, free-list owner,
  packfile, ragdoll and text checks passed. Collision methods not exercised.
  Next: distinct virtual type and count slots on the derived sweep.
  Link log SHA256: 283c3e263462a8d1ffa84174ca06aad04bf82bf7126e4a4c71b2a6dbc2df4665.

### 2026-12-26: Win32 sweep virtual queries and quantization

* Verified PC 010CD5CC vs rebuilt COFF dispatch: slots 3/9/13/16/22/24/28
  are D10AC0/D11620/D10FF0/D10E10/D1A2A0/D11630/D11020. Slot 9 returns
  count minus the root; only slot 3 returns the type. D10FF0 is a bare
  return. Preserve all four input lanes at +70/+80/+90, mask W for the
  narrow representation and refine the reciprocal for the output bounds.
  Retained both bit and both search helpers from 2093.
* hksweep26c -> hksweepvt26a, 2091 and 2093 of 3020 strict inputs rebuilt.
  120544 -> 120534 (-10 names, -12 mentions), nothing added; all 571
  duplicates and 1431 startup stops unchanged (7180 visited). No EXE.
  test_hk_sweep.py /Od and /O2 with fresh and staged sources passed all
  seven calls via hkpBroadPhase, plus the allocation and release cases.
  Not a world simulation. Next: handle-to-node AABB, slots 15 and 19.
  Link log SHA256: b5c747e5e701c5147019248d65501144843348d62cb170a816134dca41bfec95.

### 2026-12-26: Win32 sweep box queries

* D119C0 tail-forwards the node selected by handle ID to D11650, leaving
  the second argument (output box) intact. D11FA0 calls that same member
  directly for every non-marker, including the root. D11470 checks both
  directions and preserves the packed Y/Z sign-bit tests.
* hksweepvt26a -> hkbox26b, 2091 rebuilt of 3020. Strict 120534 -> 120531
  (-3 names, -3 mentions), no additions, 571 duplicate names unchanged,
  same 1431 startup stops (7180 visited). Full game still does not link.
  Fresh and staged test_hk_sweep.py /Od and /O2 passed individual corners,
  touching and disjoint boxes on each axis, root and marker selection,
  exact-size borrowed output and growth into a 96-byte owned buffer.
  No in-game simulation. Next check D119E0 statistics and the D14100
  re-query path before connecting any further virtuals.
  Link log SHA256: 1a0a3e0b6255b37077ec8062d7b88ad0e7bb1d7b5e7bae8b30e90d273ccf8521.

### 2026-12-26: Win32 sweep interval and single-object requery

* PC D1418B, D14478, D1469F all call D112C0. Verified three matching
  COFF call relocations and D14100 at virtual slot 18. Node X indices
  are +8/+A even in the remove view that calls them lowZ/highZ. The
  shared eight-byte pair matches the existing phantom declaration.
* hkbox26b -> hkinterval26a: 2091/2092/2093/2130/2323 rebuilt of 3020
  strict inputs. 120531 -> 120527 (-4 names, -4 mentions), none added.
  Same 571 duplicate names, 1431 startup stops (7180 visited). No EXE.
  Fresh and staged test_hk_sweep.py /Od and /O2 passed 127/128-bit
  padding, marker overlap and repeated IDs, order, append, separate
  scratch/heap lifetimes and partial-word rounding. Lock and ragdoll
  regressions passed. No in-game simulation or live insertion/removal
  test yet. Next: D11DA0 insertion and D11960 removal plus node repair.
  Link log SHA256: 19abc7c95ad0df156ca46bb590b8f0f9f0e4accd9243ca8d04d9648bf9194d43.

### 2026-12-26: Win32 sweep insertion, removal and index repair

* PC D114E0 quantizes both corners and forwards to D142B0. Confirmed
  the compiled float and packed overloads, D14600 removal and D14100
  requery occupy slots 4, 5, 7 and 18. D11DA0/D11960 shift endpoints;
  D10B30/D10D10 relocate six signed word indices per node. Preserve
  the handle payload, marker lists and tie ordering after moving a node.
* hkinterval26a -> hksweepedit26a: rebuilt 2091/2092/2093/2130/2323,
  3020 strict inputs, 120527 -> 120519 (-8 names, -8 mentions), none
  added. Same 571 duplicate names and 1431 startup stops (7180 visited).
  Fresh and staged test_hk_sweep.py passed /Od and /O2: both entry
  points via hkpBroadPhase, pair order, marker updates, requery after
  relocation, signed index boundary and 260 inserts/removals beyond
  initial capacity. Isolated Win32 only; still no game executable.
  Next: verify D14EF0 pair lookup and its caller/collector contract.
  Link log SHA256: 288da71458a7e8168e8aa65fa2cf8a1cc4101a21187c7ad6c8cc70505865de25.

### 2026-12-26: Win32 Havok endpoint lower bound and shared bit operations

* Four PC callers (D14EF0, D154A0, D159A0, D18400) search Y/Z
  minima and maxima via D10EA0. Preserve its unsigned first word,
  four-byte stride, upper sentinel and ret 0xC. Both local entry views
  have layout checks. D10AD0 toggles and D10AF0 clears; both variants
  now use the existing providers. COFF verified the shared references.
* hksweepedit26a -> hksearch26b: five rebuilt of 3020 strict objects.
  120519 -> 120518 missing names, 571 -> 567 duplicates; none added.
  1431 startup stops unchanged (7180 visited). Still no executable.
  Fresh and staged Win32 /Od and /O2 sweep tests passed empty, repeated,
  unsigned and sentinel keys, including both sides of the search cutoff.
  Lock and ragdoll checks passed. Next: D14EF0 pair output; the virtual
  method itself is not yet connected. No in-game simulation.
  Link log SHA256: ffd89d00e7f8fe7dae4f20b1e49819e85301f11b87a432988f5782cf54b0eb57.

### 2026-12-26: Win32 box query results and collector callbacks

* D14EF0 returns pairs with a null first handle; D154A0 invokes slot
  one with (handle, 0) and discards its float. Both scan by node ID,
  seed from markers and perform four D10EA0 bounds searches. Verified
  compiled sweep slots 17/29 against the PC table at 010CD5CC.
  Both 16-byte constants at 011B3770 and 011B3790 match the compiled
  data; eight PC readers including ray cast use those aligned vectors.
* hksearch26b -> hkquery26b: rebuilt 2091-2094, 2130, 2323 of 3020.
  120518 -> 120506 (-12 names, -13 mentions), none added. Same 567
  duplicate names, 1431 startup stops (7180 visited). Still no EXE.
  Fresh and staged Win32 sweep /Od and /O2 passed 130-object queries
  with/without markers, empty and clipped ranges, signed boundary,
  append/growth, axis separation, callback order and nonpositive
  callback results. No game simulation. Next: D159A0 AABB cache layout.
  Link log SHA256: 5d31ac7adf1c9624b1a65691f26c061fd9dc95bf22333338fb56eaae9aebb4f2.

### 2026-12-26: Win32 Havok box and collidable cache builders

* Verified emitted slots 25 (D15F10, collidable list) and 26 (D159A0,
  box). The list reads IDs at +14h and restores the 128-byte rounded
  stack allocation; the box stores matching node pointers in temp memory.
  D13950 writes three borrowed arrays with a 0xfffc high sentinel.
  Cache and batch insertion now call the existing D19FA0 sorter using
  coordinate first and ID second. Removed unused RTM cache copy.
* hkquery26b -> hkcache26a: 2091-2095, 2130 and 2323 rebuilt of 3020
  strict inputs. 120506 -> 120500 (-6 names, -7 mentions), none added.
  Unchanged 567 duplicates and 1431 startup stops (7180 visited).
  Fresh and staged test_hk_sweep.py /Od and /O2 passed empty and
  populated cache comparisons with and without markers, out-of-order
  inputs, tied keys, sentinels, stack restoration and output guards.
  Lock and ragdoll regressions passed. No game EXE or simulation yet.
  Next: verify D1A040/D1A0E0/D1A180 remaps and 011B37A4 word offsets.
  Link log SHA256: 1a97bdf2e7688dc8783dd7a792abdbbc85151e33de34f69d84ee31d9762f71a1.

### 2026-12-26: Win32 sweep batch axis remapping

* D193E0 calls D1A040/D1A0E0/D1A180 with node storage and the ID
  remap. The only non-branch difference between the three bodies is
  the pair of offsets selected from 011B37A4. Verified all 24 table
  bytes and COFF relocation addends 0/8/16 for both the remaps and the
  three merge readers. Superseded hkremap26a before acceptance because
  its generated index mask applied to the whole offset expression.
* hkcache26a -> hkremap26b: 2091-2095, 2130, 2323 of 3020 rebuilt.
  120500 -> 120489 (-11 names, -12 mentions), none added. No change
  to 567 duplicate names or 1431 startup stops (7180 visited). No EXE.
  Staged/fresh Win32 /Od and /O2 sweep tests passed signed deletion
  IDs, stable compaction, per-axis writes, payload guards and zero size.
  Vector /Od and /O2 passed after adding bounded WinError 5 retries
  to test-image cleanup. Full RemoveObjectBatch remains unresolved:
  check the one-list collision helper, 16-bit radix sort and allocator
  ownership before enabling the virtual. Next: batch merge callers.
  Link log SHA256: 4e770674ebb557999cf7daddc5ba289656111943a6411db47a6bef21d8fad67c.

### 2026-12-26: Win32 batch insertion tail and backward merge

* PC D18400 calls D11E80 at D18DB3 then D19D90, D19E40 and D19EF0
  at D18DDD/D18DF4/D18E0B. The last three differ only by branches
  and position offsets. Use one 12-byte Axis, shifting the upper
  sentinel unconditionally and moving the new endpoint first on a
  backwards tie. D18400 reserves candidate pointers through temp (+C)
  and nodes through heap (+10); D11E80 uses heap for four-byte entries.
* hkremap26b -> hkmerge26a: rebuilt 2091-2095, 2130, 2323; COFF shows
  the four matching methods and four real reserve references. Strict
  link 120489 -> 120485 (-4 names, -6 mentions), none added. Same 567
  duplicates, same 1431 startup stops (7180 visited). No game EXE.
  Staged and freshly generated /Od and /O2 sweep tests passed: three
  axes, borrowed and rounded growth, payload guards, equal keys and
  equal upper sentinel. Locks and ragdoll pivots also passed both modes.
  This tests the helpers, not the entire UpdatePairs virtual. Check
  D9FCF0 radix sort and both pair emitters before wiring that slot.
  Link log SHA256: 0ce90a284c3d82d3c3aa16776eda0382367e760e611d9630f09ee6167b3a8824.

### 2026-12-26: Win32 packed sweep keys and 32-bit record sort

* D18F7F/D1917A and D19600/D19A60 call D9FCF0 with padded four-byte
  keys. Both COFF callers retain two calls through the typed helper.
  DB077D instead calls DA0010 with eight-byte key/value records and
  four stable byte passes. DB06C0 uses the temp allocator (C85750 +C)
  for keys, scratch and output; the last buffer counts whole 32-byte
  records (176 bytes returned by test allocator, 160 reported on free).
* hkmerge26a -> hkradix26b: 1741, 2091-2093, 2095 and 2838 rebuilt.
  120485 -> 120483 (-2 names, -3 mentions), none added. Same 567
  duplicates and 1431 startup stops (7180 visited). No EXE. Fresh
  and staged Win32 /Od and /O2 sweep tests passed: stable ties,
  low-byte scratch order, unsigned keys, padding, guards, record copies
  and free order. Next: D138A0 single-list pairs and D13620 two-list pairs.
  Link log SHA256: 0073b8ccea7aba1f4604c25c57725634a804419150d8b4bec231f8928a1d75db.

### 2026-12-26: Win32 single-list and cross-list pair emission

* D18400 and D193E0 each call D138A0 (__cdecl) then D13620
  (__thiscall, ret 18h); the rebuilt objects have both calls and
  matching stack cleanup. Keep A/B order when B starts earlier. B's
  tagged handle is a marker byte offset; mode 0 adds, 1 skips and
  other values swap-remove the ID. Single-list pairs skip tagged
  candidates. Grow pair/marker storage via C90940 with stride 8/2.
* hkradix26b -> hkpairs26a: 2091-2095, 2130, 2323 rebuilt; strict
  120483 -> 120480 (-3 names, -3 mentions), no additions, unchanged
  567 duplicate names and 1431 startup stops (7180 visited). No EXE.
  Staged and fresh /Od and /O2 sweep tests passed: equal starts, X
  boundary exclusion, Y separation, empty B sentinel, pair order and
  marker add/skip/remove from both scan directions. UpdatePairs and
  RemoveObjectBatch remain open. Check D18400 quantization and bounds
  (0104DA48/0104E148 are +/-3.40282e38f), D193E0 allocator ownership
  and D11790 unsigned node fixup before exposing those virtuals.
  Link log SHA256: 6f8d8922e374bf110335c46145d2549f0d0501ffe0e232f0c6de8b7ff15d1684.

### 2026-12-26: Win32 sweep batch insertion and removal

* D18400 UpdatePairs (batch insertion) and D193E0 RemoveObjectBatch
  now occupy offsets 18h and 20h in the compiled sweep table, ret 0Ch
  and ret 8 like the PC. Query before merging the new endpoints; emit
  internal pairs before external pairs. Removal accepts distinct live
  handles, moves surviving tails into holes and remaps the three axes
  and marker lists. Use D11790 with unsigned node ID in both callers.
* hkpairs26a -> hkbatch26a: 2091-2095, 2130 and 2323 rebuilt; strict
  120480 -> 120476 (-4 names, -6 mentions), no additions, unchanged
  567 duplicates and 1431 startup stops (7180 visited). No EXE.
  Staged and fresh /Od and /O2 sweep tests passed through both virtuals:
  equal endpoints, separated Y, marker compaction, 260-object growth,
  259 overlaps, alternating removals, rounded allocations, guards and
  scratch free order. Locks and ragdoll tests passed both modes.
  Next: compare D15FC0 defragmentation with the sweep virtual table
  and check endpoint renumbering and scratch lifetimes.
  Link log SHA256: 56824513c7c600b691b88b5b3f0ffbaa4897a7bf6223367454d0836f90455ea3.

### 2026-12-26: Win32 sweep node defragmentation

* Slot 12 (30h) now reaches D15FC0. Keep node zero, use the existing
  D1A220 unsigned low-word sort on X endpoint indices, then remap
  handles, tagged markers, overlap lists and all three endpoint arrays.
  PC D16273 calls D11790 for every non-root node, including markers:
  their Y/Z writes assign the boundary IDs too. Stop at index zero
  before comparing the preceding endpoint outside native storage.
* hkbatch26a -> hkdefrag26b: 2091-2095, 2130 and 2323 rebuilt. Strict
  120476 -> 120474 (-2 names, -2 mentions), no additions, unchanged
  567 duplicates and 1431 startup stops (7180 visited). No EXE.
  COFF confirms slot, sort and unsigned fixup. Fresh and staged Win32
  /Od and /O2 sweep tests passed including empty, marker-only, repeated
  compaction, tied endpoints, live marker overlaps, removal, rounded
  scratch and reverse frees. Lock regression passed in both modes.
  Next: D12040, D12B80 and D175F0 use the same four crossing helpers
  D11C60/D11D00 (X), D11BC0/D11C10 (Y/Z). Verify their marker handling
  and pair order separately before connecting the three callers.
  Link log SHA256: eaf98574c4f0767e43a65866755893dcf803d7e5809517645cc179c7d8df790f.

### 2026-12-26: Win32 sweep crossings and world shifts

* D12040/D12B80 and D175F0 share 36 crossing sites. Per axis expand
  low then high, contract high then low. Equal keys reorder by ID
  without events. X uses packed Y/Z subtraction and D11C60/D11D00
  marker lists, Y and Z use 16-bit signs and D11BC0/D11C10 pairs.
  Preserve moving handle first, including both events on a full crossing.
  D10F00 calls slot 20 with a sign flip and updates both offset sets
  using the applied displacement. COFF slots 10/11/20/21, ret 14h/0Ch
  and marker/ordinary cleanup 0Ch/4 match PC.
* hkdefrag26b -> hkcross26c: 2091-2095, 2130, 2323 rebuilt. Strict
  120474 -> 120457 (-17 names, -19 mentions), no new names, unchanged
  567 duplicates and 1431 startup stops (7180 visited). No EXE.
  Staged and fresh /Od and /O2 sweep tests passed: both box types,
  separated axes, marker crossings, shifts to either boundary and
  aliased output. D17722 reorders only 0 and FFFD; 1 and FFFC retain
  scan order. Use native array teardown, not fixture specializations.
  Locks and ragdoll tests passed. No gameplay test. Large shifts that
  push tagged markers to the boundary are outside the tested inputs.
  Next: D16C50 swept box and D16300 ray slots; check collector ABI,
  cache source and the local DAT_010162c0 reference against PC.
  Link log SHA256: b4c1b31d1890e66722df32af1762dce4964c94274ce2f10ad4bbc2b406ec3ab1.

### 2026-12-26: Win32 16-bit broad-phase ray batches and swept boxes

* D16300/D16C50 now occupy the shared sweep slots +5C/+6C; COFF
  confirms ret 0Ch/8. DF89B0 supplies a single endpoint at stride 16.
  Use offset +40 for both corners, D19D10 axis ties, collector +4 and
  010162C0 = 2.f to retire a cursor. Keep marker handles out of results.
  The cached FFFC sentinel can equal the clip limit; preserve the cursor
  on that marker rather than reading the following axis.
* hkcross26c -> hkcast26a: rebuilt 2091-2095, 2130, 2323. Strict
  120457 -> 120454 (two virtuals and the constant); no new names,
  567 duplicates and 1431 startup stops unchanged (7180 visited).
  No EXE. Staged and fresh /Od and /O2 sweep tests now link without
  any test-only virtual definitions, including the statistics method.
  Checked initial order, strided and shared collectors, reverse casts,
  equal keys, exact vs next-lower hit limit, cache subset, upper bound
  and stack restoration. Lock and ragdoll regressions passed. No gameplay
  or exhaustive floating-point equivalence claim.
* Next: D14A60's remaining audio-named router and array growth calls.
  Link log SHA256: 2309bb71375a0de41a6b26ddeb37a26db4e00ec4ae5b76d855abd5936ca6bd2d.

### 2026-12-26: Win32 Havok router callers, stack / temporary / heap

* PC C85750 returns the thread-local pointer. Use getInstancePtr, not
  the throwing reference getter. Checked 19 units including tag writers,
  height field, world queues, mesh and staging variants. Keep stack top
  at +0, temporary at +0C (even for DBEFC0/DBF1A0 local "heap"), heap
  at +10. Do not change unrelated constructor signatures. C908C0 uses
  explicit counts for strings and geometry; D14A60 calls C90940 for
  two-byte IDs and eight-byte pairs.
* hkcast26a -> hkrouter26b: all 98 router relocations retained under
  the shared getter. Router-containing code bytes agree in 17 objects;
  inspected the direct temporary reads/indirect call in 1958 and the
  heap growth sites in 2091 separately. Strict 120454 -> 120440
  (-14 names, -35 mentions), no additions, same 567 duplicates,
  1431 startup stops and 7180 visited. No EXE.
* Staged and regenerated Win32 /Od and /O2 sweeps passed, including
  D61D00 growth from a 128-byte inline buffer via temp and D14A60
  growth past 256 inline IDs via heap, plus cleanup. Pack and text
  regressions passed on the initial router pass. Display geometry
  reserve calls checked in COFF, not a runtime archive read.
* Next: remaining C908C0/C90940 users and DD8FE0 input archive
  owner, swap byte and reader slot. No claim of game startup.
  Link log SHA256: 4cf2b12ff731b0a69f26fc12c77ae1d5363c0d841ed8cf170c3c5c9bdbcabcfa.

### 2026-12-26: Win32 Havok input archive and display geometry

* DD9130/DD9110/DD91F0 retain the reader at +8, replace it add-first,
  and release on destruction. DD9210 passes the unsigned size word
  to the router heap. DD8FE0 reads before swapping 2/4/8-byte values;
  DD90D0 is a raw byte read. DDABE0 sets swap off. Use the reader
  status and read slots (+0C/+10), not invented per-caller classes.
* DDACD0 appends 16-byte records. DDAC60 zeroes W; DDAC00 reads three
  indices without changing material. DDAC80 takes a transform pointer.
  CCE530 releases triangles then vertices, respecting borrowed buffers.
  Changed the shared array heap lookup to the C85750 pointer getter;
  checked the six affected objects for the corresponding relocation.
* hkrouter26b -> hkarchive26c: 15 Win32 objects rebuilt. Router,
  server, inspection and picking calls now use the shared methods.
  Strict 120440 -> 120424 (-16 names, -18 mentions); none added,
  same 567 duplicate names. 3020 inputs, 7180 visited and identical
  1431 startup stops. No game EXE.
* test_hk_archive (fresh and staged), test_hk_large, test_hk_sweep,
  test_hk_text and test_hk_pack passed /Od and /O2. Real file reader,
  self-replacement, EOF, byte order, geometry growth, borrowed storage
  and size-word cleanup tested; not an end-to-end debugger session.
* Next: DD91A0 constructs the memory-backed reader (E05B40) in borrowed
  mode; keep DD9160 file-factory ownership and tag reader separate.
  Link log SHA256: fcd9cf1b6f26ff1a322a2b9622d1e2395d78934691def3350757bbc9d0548901.

### 2026-12-26: Win32 Havok memory reader and input stream owners

* 010EA540 confirms the twelve slots of the 28-byte reader. E05B40
  copies via easyAlloc in mode 0; E05BB0 frees only modes 0 and 1.
  E05A80 uses CB1260 -> EC44D0 including its backward overlap path.
  E05A10 seeks backwards from the end. E059A0 fails at size + 1,
  not at size; E05AF0 and E05A80 set that sentinel on a nonzero
  request that made no progress.
* DCC6A0 and DD91A0 adopt the initial reader reference in mode 2.
  DCC130 retains the supplied reader. DCC670 and DD9160 use slot
  +0C on the shared file system. D48EC0/D48F00 pass the stream
  to D48D30; D491B0/D491F0 use D48FC0. Checked constructor and
  cleanup references in both rebuilt objects. Leave DCC6F0 alone:
  that constructor uses a different 20-byte reader.
* hkarchive26c -> hkmemread26a: 13 rebuilt Win32 objects, strict
  120424 -> 120401 (-23 names, -29 mentions), no new names or
  duplicate changes (567); 3020 inputs and identical 1431 startup
  stops, 7180 visited. No EXE. Staged and fresh test_hk_archive
  passed /Od and /O2 using the real allocator, file system and easy
  helpers. test_hk_pack also passed both modes. Not a full world load.
* Next: CC04D0 uses the file-system writer slot in C67430. Verify
  the snapshot invocation independently of the input stream work.
  Link log SHA256: 3cc5e4e27d55ab4a36bdc169c5a9bbd98f84d465eca06f0194b4908b435b83b3.

### 2026-12-26: Win32 Havok world snapshot entry and file writer

* 456B10 passes the .hkx path to C67430. CC04D0 opens the file
  through the existing 01268364 service (+10 writer slot), adopting
  the writer. C67430 calls the world's +94 method, then CC0D60 with
  binary off, null layout, contacts off. D63040 uses an array writer,
  binary on and its selected layout. Checked the shared decorated
  target, one-byte result storage and 0x18 stack cleanup in both
  rebuilt callers, and +94 / +10 virtual slots.
* hkmemread26a -> hksnap26b: six Win32 units rebuilt. Strict
  120401 -> 120395 (-6 names, -6 mentions), no new names or duplicate
  changes (567). 3020 inputs, 7180 visited, same 1431 startup stops.
  No EXE. test_hk_text passed /Od and /O2 including writer ownership
  and exact file readback. Not a working snapshot serializer.
* Next: verify 24-byte hkpPhysicsData D4C220/D4C2D0/D4C250 lifecycle
  and CC0D30 -> CC0BC0 root-level call. The apparent 8-byte result
  on the existing lower declaration does not match the PC byte read;
  that inner call remains unresolved. CC0550 is a separate writer.
  Link log SHA256: 1023e5c6777de821869e65b591c7c42243c710e2659e1c86c531620dc4d069a7.

### 2026-12-26: Win32 Havok snapshot ownership and root searches

* D4C220/D4C250/D48370: 24-byte owner, release configuration then systems
  then owned array and optionally the block (full size word). D4C2D0 reuses
  the F0 configuration; 553540 releases +6C, +5C, +58. Contact and ordinary
  systems remain distinct. World export and contact construction still open.
* CC0D60 -> CC0D30 -> CC0BC0 -> CC0B50: one-byte hkBool results;
  CC0850 passes a null previous object to D48080, not to D46D40. D48150
  searches entry names instead of reflected types. D47770 retains first.
* hksnap26b -> hkphys26b: 13 units rebuilt, 3020 strict inputs. 120395
  -> 120381 (-14 net); 15 names removed, one reviewed spelling added.
  At 01268B9C, the two DAT_01268b9c reads and one g_CC0D30DefaultRegistry
  now request hkpPhysicsDataClass. Still unresolved: four bytes of old
  initializer storage cannot supply a 48-byte descriptor. Same 567 duplicate
  names, 7180 visited and identical 1431 startup stops. No EXE.
* test_hk_physics_data passed /Od and /O2 with fresh and staged sources;
  test_hk_text passed both modes with registered variants, fallback names,
  duplicate searches and ownership. No end-to-end snapshot test yet.
* Next: finish-loaded physics-data vtable, reflection dependencies including
  hkpWorldObject and hkpPhantom, conversion listener and world export.
  Link log SHA256: 372c1adf4004546519ea35e5b7a4e9ac4985abd9c11afa9b25813fbff0441db4.

### 2026-12-26: Win32 physics snapshot type registration

* FBEC50 initializes the six words at 01268B84: name, finish (D48350),
  cleanup (D48330), compiler vtable (D48360), RTTI, and 24-byte size.
  Distinct from the reflection descriptor at 01268B9C. Finish preserves
  all 20 non-vptr bytes. Cleanup calls virtual slot zero with flag zero.
  Registration needs no TLS router or runtime data from the PC image.
* test_hk_physics_data, staged and fresh, /Od and /O2: verified raw RTTI,
  null finish, loaded reference and array bytes, borrowed system cleanup
  and no object deallocation for in-place destruction.
* hkphys26b -> hkinfo26a: six units, 3020 inputs. Strict 120381 -> 120375
  (-6 names, no additions); duplicate set unchanged at 567. Same startup
  frontier (7180 visited, 1431 stops). No EXE. Next: verified leaf
  descriptors for the world object and phantom; world export remains open.
  Link log SHA256: 735b57acd81a673079684014524df74b1198da5adf9e547a8b85732e603134ca.

### 2026-12-26: Win32 world-object and phantom reflection and statistics

* FBE880/FBF430: 140/164-byte objects. Replaced initializer argument
  placeholders with eight plus two fields, two enums, seven items and
  native parent and nested-class links. Both listener lists are ignored
  by serialization. Tests cover 211 plain records and 696 fields.
* CF2AE0/D4CD60/D1F620 call D07CF0, then CD2B00 on the base. Restored
  D06F80 heap size queries and D06FB0 for both child buffers. Collision
  entries use stride 8 despite byte storage, properties 16, listeners 4.
* hkinfo26a -> hkph26d: seven compiled units. Reviewed both early const
  mismatches; all three consumers now refer to the mutable descriptor.
  Strict 120375 -> 120361 (-14, no additions); same 567 duplicates,
  3020 inputs, 7180 visited, same 1431 startup stops. No EXE.
* test_hk_text /Od and /O2 passed including heap rounding, capacity flags,
  borrowed array exclusion and normal chunks. Not a world simulation test.
  Next descriptor dependencies: constraint data, collision and convex list
  filters; world configuration also requires its defaults table.
  Link log SHA256: 90fe9d0adc04f9fc82b48def570e77cf1121c452d5dcd85de2351f1057d816ac.

### 2026-12-26: Win32 constraint data and collision filter descriptors

* FC0850/FC08C0/FC0900: hkpConstraintData, hkpConvexListFilter and
  hkpCollisionFilter. Preserved sparse type IDs and both aliases for 100.
  FC08F0 installs hkpFilterType at member 1, enum field at 011B9198.
  Compared names, nested links, parent, offsets, flags, sizes, interfaces,
  versions, enum items against PC tables for all five new descriptors.
* hkph26d -> hkfclass26a: rebuilt 1681, strict 3020 inputs, 120361 ->
  120350 unresolved (-11, no additions), identical 567 duplicate names.
  Same 7180 visited and 1431 startup stops. No EXE. test_hk_text passed
  /Od and /O2 including 214 plain descriptors and 700 fields.
* Next: FBF5B0 hkpWorldCinfo version 8. Its 54-member table needs 31
  explicit defaults, with packed booleans at 332 and 333. Do not treat
  a missing default (-1) as a zero or assume all fields have defaults.
  Link log SHA256: b269a2bd490525dd558a274412e6ecf6632a7b3d7fcad121abd4bb954fc98f68.

### 2026-12-26: Win32 Havok world configuration and default writers

* FBF5B0 / 01269104: verified version 8 hkpWorldCinfo, all 54 members,
  five enums, links and all 348 bytes at 010D2CB8. The table supplies
  maxEntriesPerToiCollideTask = 1; construction at C90CD3 uses 8 instead.
  No runtime dependency on the PC binary. D6AEE0 and CD22F0 use the same
  descriptor; the latter calls hkVisualDebugger::addTrackedObject.
* D47180 and D471C0 call D47130 with a member index, including inherited
  members. Tested absence, untouched outputs, declared and inherited
  writes, packed fields, and short writes. test_hk_text and
  test_hk_physics_data passed Win32 /Od and /O2.
* hkfclass26a -> hkwcfg26a: ten units, strict 3020 inputs, 120350 ->
  120339 unresolved (-11, no additions), identical 567 duplicate names,
  7180 visited and identical 1431 startup stops. No EXE.
* Next: verify five CD10A0 debugger removal callers and CD1330 array growth.
  Link log SHA256: 51d694de8a7406a63ed5d4e79c682920b7bde6d3470d00f5a813ac7856f1ffb3.

### 2026-12-26: Win32 Havok visual debugger tracking

* CD1F60/CD1FA0/CD1FF0/CD2040 and CD2080 call CD10A0; four listener
  adjustments -50/-54/-58/-5C hex, type 11 exclusion and 240-byte stride
  retained. CD1F70 passes the existing phantom descriptor, "Phantoms"
  and object address + 16 to CD1330, not a statistics collector.
* COFF counts: five removals, one additional tracked object call, seven
  C90940 growth calls replacing audio labels. test_hk_text passed /Od and
  /O2 using isolated generated method bodies, production array cleanup
  and allocator: two observers, duplicate and unknown keys, swap removal,
  order and tag checks. No live server or network test.
* hkwcfg26a -> hkvdb26b: rebuilt 1980 and 2464, strict 3020 inputs,
  120339 -> 120332 unresolved (-7, none added), same 567 duplicate
  names and 1431 startup stops (7180 visited). No EXE.
* Next: CD27F0 process context stream arrays and CD2900 block release.
  Link log SHA256: 84884ae55b11fcc01e8b28ad9e8fcfd9b10df8270b943bc2fbe0a7cb378b290b.

### 2026-12-26: Win32 physics context allocator cleanup

* CD27F0 clears end then start streams (+2C then +08), fetching the
  thread heap separately. Verified buffer slot +10, high-bit ownership
  and masked capacity times four. CD2690 uses the same heap for member
  arrays. CD2900 calls blockFree (+08) only when flags & 1, with the
  unsigned size at +04. Its separate destructor target remains unresolved.
* test_hk_text passed /Od and /O2 including inline/borrowed buffers,
  repeated cleanup and owned streams with unequal capacities. The test
  isolates stream cleanup; it doesn't construct the full debugger.
* hkvdb26b -> hkctx26a: rebuilt 2464, strict 3020 inputs, 120332 ->
  120329 unresolved, only three obsolete router spellings removed. Same
  567 duplicate names, 7180 visited and 1431 startup stops. No EXE.
* Next: verify process context virtual slots and the derived owner setter
  before connecting its incomplete constructor or destructor.
  Link log SHA256: 97670eee29df34bbbf3cdd822b582a564c26ecf9450f1a5b3462e7b9606a1a3c.

### 2026-12-26: Win32 Havok physics context name

* The derived process context table at 010CB2A4 has entries CD28E0,
  CD2890 (type string), CD24D0 (owner change). CD2890 returns 010CB2C0,
  the same "Physics" string stored at analyzer +20 by E0F800 and passed
  to E0D980 by E0F340 with color FF404040. Verified one const definition
  and four object references including both analyzer variants.
* hkctx26a -> hkname26a: rebuilt 1796/1797/2464/2862/2864. Strict 3020
  inputs, 120329 -> 120326 unresolved (-3 with none added), same 567
  duplicates and same 1431 startup stops (7180 visited). No EXE.
  test_hk_text passed /Od and /O2 including type string and identity.
* Next: reconcile CD24D0, CD2530 and CD2260 against CD2080/CD22F0.
  The owner setter receives the process subobject at +8, while the other
  two use full context addresses. Keep the distinct receivers.
  Link log SHA256: 1149bdb9693dc608b17dd8d3eefe3035efe47091ae7aaae170e775867006b86c.

### 2026-12-26: Win32 world listener arrays and nested locking

* C91180/C91190 bracket the +BC nesting counter with the shared reference
  lock. C937A0-C93860 and C93A60 append even for duplicate registrations.
  C91700-C917F0 and C91A70 clear the first matching slot, not the count.
  As on PC, removal requires an existing registration. The dispatcher
  compacts afterward. CD2530 and CD2260 pass the +58 deletion listener.
* hkname26a -> hkwl26a: rebuilt 2333 and 2464. Strict 3020 inputs,
  120326 -> 120311 unresolved (-15, none added); same 567 duplicates
  and 1431 startup stops (7180 visited). No game EXE. No Bethesda or
  Gamebryo library inputs changed.
* test_hk_context and test_hk_text passed /Od and /O2. The isolated
  world fixture tests all five arrays, nested locks, self-removal and
  reverse dispatch, not a running world. Next: context owner transitions
  and the deletion callback into CD2260.
  Link log SHA256: 09b39478cc34287cdcfa44100abac8737d9621bf72d627aaf43295ee2d36bdb7.

### 2026-12-26: Win32 physics context world transitions

* CD2050, CD2210, CD2260, CD2460, CD2470, CD24D0, CD2530 use a
  common non-owning layout. CD2460 subtracts 58 hex and CD24D0 receives
  the process view at +8. CD2690 removes in reverse via CD2260.
  Notifications use the project's hkpPhysicsContextWorldListener and
  reread the count after each callback. Replacing even the same owner
  detaches every world before reattaching them in forward order.
* test_hk_context /Od and /O2 passed from freshly generated input,
  including observers added during dispatch, duplicate/unknown worlds,
  swap removal and receiver adjustments. Inspection endpoints recorded
  by this isolated test; no live viewer, full snapshot or startup claim.
* hkwl26a -> hkow26b: rebuilt 2464. Strict 3020 inputs, 120311 ->
  120305 unresolved (-6, none added), 567 duplicates unchanged, 1431
  startup stops unchanged (7180 visited). No game EXE. Next: verify
  C929E0 snapshot consumption and C905B0 reference release.
  Link log SHA256: 16dddf05acc0f93c39fc28e7ecf91d8ac536745b04f6926a4a62660806dec905.

### 2026-12-26: Win32 system inspection and release

* CD2080 / CD22F0 dispatch rigid bodies, phantoms, actions and constraints
  (+08/+2C/+20/+14) via slots +8 / +4, then call C905B0. Both release
  sites now use removeReference. C929E0 creates a 44h system; its two
  former names consolidate under the still-unresolved const hkpWorld
  getter used by 2483 and 2518. This is not a working snapshot builder.
* hkow26b -> hkins26a: rebuilt 2464. Strict 3020 inputs, 120305 ->
  120301 missing (-4, no additions; two resolved, two consolidated).
  Same 567 duplicates and 1431 startup stops (7180 visited). No EXE.
  test_hk_context /Od and /O2 passed including populated and empty
  reference-counted fixtures with an extra outstanding owner. Next:
  verify C91C50 configuration stores and C90B80 construction.
  Link log SHA256: c68f5b709046b9ede7453b1039ab6d6db3d98ab1915a9c036a55677c8c864e14.

### 2026-12-26: Win32 inspector and serializer world configuration

* CD22F0 and D4C2D0 both call C91C50. Route through the existing
  implementation with layout checks on the input/output views. Preserve
  both PC writes to +90 (from +CC and +D0), not +94. C687B0 also calls
  this routine, but its secondary pointer adjustment needs separate work.
* hkins26a -> hkcc26a: only 2333, 2461 and 2464 changed. Strict 3020
  inputs: 120301 -> 120299 (-2, no additions), 567 duplicates and 1431
  startup stops unchanged (7180 visited). No EXE. test_hk_context and
  test_hk_physics_data passed /Od and /O2: repeated assignments retain
  the same references; clearing releases three. Checked +94 and border
  fallback. Next: C90B80 construction in the debugger configuration array.
  Link log SHA256: fe9dde1125f6de7e4c26573fadfbc2eb4d098ad52bbd1a4a72069441ebd6b6e5.

### 2026-12-26: Win32 in-place debugger snapshot lifetime

* CD22F0 constructs a C90B80 configuration in each F0-byte array slot.
  Reuse the serializer's SnapshotConfig, including CD2080 / CD2690
  destruction of the three held references. The serializer still owns
  individually allocated blocks; array destruction does not free slots.
* hkcc26a -> hksc26a: rebuilt 2463 and 2464; strict 3020 inputs,
  120299 -> 120298 (-1, none added), unchanged 567 duplicates and 1431
  startup stops (7180 visited). No EXE. Fresh test_hk_context and
  test_hk_physics_data /Od and /O2 passed, including canary, allocation
  size, defaults and reference counts. Next: C687B0's +F0 view and
  C681C0 game-specific defaults, separate from C90B80.
  Link log SHA256: 03a7c7e27862d94683f874882dd19f5c66097776eff65bb7f8e65643dc5012da.

### 2026-12-26: Win32 game configuration, cache and max time

* C681C0 starts with C90B80 then applies game gravity, timing, simulation
  mode and border settings (not CELL bounds). C687B0 tags context 10h,
  stores the +F0 handle in +0C and copies to the base via C91C50 only
  for a newly created active owner with a non-null +94 world lookup.
  C66760, C66A00 and C6AE70 use the same +4 value of fMaxTime:HAVOK.
* hksc26a -> hkgc26a: rebuilt 1524/2333/2463/2464/2774. Strict 3020
  inputs: 120298 -> 120288 (-10, none added); 567 duplicates and 1431
  startup stops unchanged (7180 visited). No EXE. Fresh generated inputs
  matched the compile. test_hk_context and test_hk_physics_data passed
  /Od and /O2 with native settings, allocation context restoration,
  inactive, null and populated world fixtures, repeated lookup and release.
* Re-linked the 14 manifest Gamebryo providers: valid x86 DLL, zero
  missing and duplicate names. An extra probe with NiRangeLODData also
  needs FnvNif::RemainingBlockBytes (native stream loader, not base).
  Next: C929E0 physics system construction. No game startup claimed.
  Link log SHA256: 265104bb29ebd81b8954beda2fbb046291f650ce4f4802b11e974e846d571d3a.

### 2026-12-26: Win32 Havok physics system ownership and cloning

* D065E0/D06640/D06C00 share 44h construction, reference ownership and
  sized deallocation. D06090 retains array buffers and clears in body,
  phantom, constraint, action order. D06130..D061F0 swap the last item;
  D064A0..D06590 retain non-null inputs. World and split constructors
  now use this implementation. Vtables 010CCE28/010D07F4 distinguish
  D06720 remapping from DCEB80 null clone and opposite contact results.
* hkgc26a -> hksy26c: rebuilt 2331/2333/2335/2450/2461-64/2483/2518.
  Strict 3020 inputs: 120288 -> 120265 (-23, none added), 567 duplicate
  names unchanged, startup 1431 unchanged (7180 visited). No EXE.
  Corrected old constructor references and unrelated listener decoration
  caught by the first comparison. 14-provider Gamebryo probe clean.
* py -3 -B tools/test_hk_system.py passed /Od and /O2 using production
  allocator, reference counting, system and contact code. Test-only
  member fixtures exercise duplicate ownership, removal, release order,
  copied names, remapped endpoints/actions and world constraints. Not a
  simulation test; deeper constraint cloning still has dependencies.
  Next: single and split world collection (C929E0 / C93B30).
  Link log SHA256: 93bc77544d2daf0ff1e5a52431b7c866d7af7b6d6715ef5e545a448032924137.

### 2026-12-26: Win32 Havok world collection

* C929E0 replaces the staging volatile sinks. C927C0 records active
  island presence. C93B30 transfers one or two initial references, with
  an always-active final system. Both skip only a shapeless first fixed
  entity, ignore the six border phantoms, traverse active before inactive
  for actions and master constraints and unwrap modifier atoms before
  filtering type 22. D4C2D0 now uses the split path.
* hksy26c -> hkwc26b: rebuilt 2333, 2461 and 2781. Strict 3020 inputs:
  120265 -> 120253 (-12, none added); 567 duplicate names, 1431 startup
  stops unchanged (7180 visited). 14-provider Gamebryo link clean. No EXE.
* test_hk_system.py, test_hk_context.py and test_hk_physics_data.py passed
  /Od and /O2. Offset fixtures feed the production collector, debugger
  traversal and system cleanup. No simulated gameplay. Next: optional
  contact serialization still installs the retail vtable at 010D07F4.
* After verifying and pushing, refresh_native_board.py SITE DELTA --commit
  FULL_SHA --sha256 LOG_DIGEST --change SUMMARY --publish checks the
  remote branch, both queues and exact Pages blobs, then pushes gh-pages.
  Plain source pushes without accepted results never update the counts.
  Link log SHA256: 7c618c392fa0c8f7fd476cdf2faf6009cd1d6817b88b308215e29c48a39c41c5.

### 2026-12-26: Win32 contact systems and load registration

* D4C2D0 builds a real 50h contact system when requested, collects via
  DCDA40 with both input fields zero, then deactivates and transfers it.
  DCDC00 / DCDD80 / DCDA40 call DCEC70 before C905B0 on success; the
  temporary entry is released in both cases. No retail system vptrs.
* 01269B58 / 0126D2E0 use native type names, RTTI, sizes and callbacks.
  DB7C20 / DFF1F0 install the table only (CB0A70 preserves the name).
  DB7C40 / DFF220 probe without a thread allocator. DB7C00 / DFF1D0
  destroy in place without deleting storage.
* hkwc26b -> hkct26d: rebuilt 1672, 2331, 2450, 2452-53, 2461, 2838,
  2843, 2856 and 2861. Strict 3020 inputs: 120253 -> 120233 (-20,
  none added), 567 duplicate names and 1431 startup stops unchanged
  (7180 visited). 14-provider Gamebryo link clean. No EXE.
* test_hk_system.py and test_hk_physics_data.py passed /Od and /O2:
  registration before heap setup, both flags, all non-vptr bytes,
  cleanup, optional append and reference lifetime. Test observers replace
  the config copy and record serializer only in the system smoke test.
  Next: DCE930 entry initialization and DCD720 serialization, not yet
  verified as a working save/load path.
  Link log SHA256: cd92d47065ea90975bfa53873ee8b6a8a3dc27922f27ca3045ea41a16e3dc28e.

### 2026-12-26: Win32 serialized contact entry

* DCE930 / DCE9E0 / E05D10 now share the reflected 140h entry with
  DFC380 / DFC3E0 / DFC400. The load flag gates the stride update at
  +2A; the probe preserves data. E05C20 releases owned sectors, then
  recursive children, then both owned buffers. Inline track size 18h;
  children 20h. No imported vtable or executable data required.
* DCD720 and its three save paths share one entry and use DCD550.
  Copy only active points; locate their properties after reserved
  points. The input byte selects body-ID callbacks or two retained
  references. The entry releases those references before its arrays.
* hkct26d -> hken26b: rebuilt 1672, 2450, 2452-54, 2461, 2856, 2861-62.
  Strict 3020 inputs: 120233 -> 120209 (-24, none added), 567 duplicate
  names and 1431 startup stops unchanged (7180 visited). 14-provider
  Gamebryo link clean. No EXE.
* test_hk_entry.py and test_hk_system.py passed /Od and /O2: native
  initialization, finish flag and byte overflow, nested owned/borrowed
  cleanup, manager/point/command rejection, pointer vs. ID saves, and
  system clone/remap. The isolated entry test traps unused deep-agent
  calls. Next: D32AD0 and DCDF70 nested track serialization. No full
  save/load round trip claimed.
  Link log SHA256: 4ec845cfa4c14584ac0b27e17044ca64116f9848e090031afd844ec6ea3c8e95.

### 2026-12-26: Win32 recursive contact track save

* DCD550 / DCDF70 share the entry decoder and 18h track. D32AD0 is
  the existing C++ helper returning the second argument +10h. The
  0126C308 sector layout uses a 10h prefix and 1F0h payload. Walk
  the allocated bytes only, copy all 200h bytes and record offsets
  relative to the payload. An empty or rejected child is released.
* hken26b -> hktr26a: rebuilt 2452. Strict 3020 inputs: 120209 ->
  120205 (-4, none added), same 567 duplicates, same 1431 startup
  stops (7180 visited). 14-provider Gamebryo link clean. No EXE.
* test_hk_entry.py /Od and /O2 passed for direct and convex-list
  nesting, second-sector offsets, tail copies and failure cleanup.
  The isolated dispatcher supplies agent keys, not real game physics.
  Next: DCDE10 and nested track restore; round trip not yet tested.
  Link log SHA256: 759590217df9c2dc7fbfcce36e23e71beb3cd7cd727c4f914f6824c2d766eee6.

### 2026-12-26: Win32 nested contact track restore

* DCDE10 accepts live commands 2 and 4 only. Check the dispatcher key,
  copy 68h bytes from +8Ch to +18h and restore bytes 2-3 for types
  1-5 only. The convex-list flag can skip relocation; otherwise D32AC0
  selects the nested header. DCD950 copies sectors before reconstructing
  child arrays at saved offsets; no saved addresses are reused as live
  array buffers.
* hktr26a -> hkrs26a: rebuilt 2452. Strict 3020 inputs, 120205 ->
  120201 (-4, none added); 567 duplicate names and 1431 startup stops
  unchanged (7180 visited). Gamebryo
  14-provider probe clean. No game executable.
* test_hk_entry.py /Od and /O2 passed nested track save/restore,
  buffer independence, agent mismatch, both payload offsets, selective
  header restore and copy bounds. Synthetic dispatcher keys, not a game
  save test. Next: validate the outer DCE180 call and destroyOldEntry.
  Link log SHA256: 1150edfd46ffbe6ddc7878b539a984b2583213c5b2ba328012ae5013572cc1ac.

### 2026-12-26: Win32 contact agent lookup and destruction

* DCE180 calls DCD6A0 with the signed byte at +19h and the live entry.
  DCD6A0, DCD550 and DCDE10 all use DCD4D0; share the existing nine
  code-address comparisons. The dispatcher key and callback are at
  +16DCh and +16B4h respectively, with an 80-byte stride.
* hkrs26a -> hkag26b: rebuilt 2452-53. The object diff removed the nine
  synthetic DCD6A0Agent names and the C destroyOldEntry import. Strict
  3020 inputs: 120201 -> 120191 (-10, no additions); 567 duplicates,
  1431 startup stops unchanged (7180 visited). Gamebryo 14-provider
  link clean. No EXE.
* test_hk_entry.py /Od and /O2 passed using the production lookup with
  distinct, non-executing test keys. Verified all nine identities,
  mismatched and zero IDs, unsupported commands, both payload offsets,
  callback arguments and counts. This does not implement the underlying
  collision agents. Next: DCEA10 to DCE180 input and body views.
  Link log SHA256: e99b3c902c09a58336522ddb4c2dac13e1c76309dd7e070be4628317e38cf32a.

### 2026-12-26: Win32 contact loading, conversion and pending dispatch

* D4C0C0 -> DCE7B0 / DCE7E0 -> DCEA10 now share the options, contact
  system and entity fields. DCE840/DCE8D0/DCE8F0 use a pointer map and
  a native selector table. CFDD70 searches the shorter collidable list.
  A skipped record survives; on a failed DCE180 restore the remove flag
  permits releasing it before filling its slot with the last entry.
* E062A0 passes separate int and bool outputs to E06070. E061C0 recurses
  over child sectors. Match the PC's two words per A-side user datum,
  not the sum of both sides. C91120 / C91140 clear the corresponding
  counters before calling CF7C10 / CF7AE0. The loader checks lock depth
  and the pending operation block byte before dispatching.
* hkag26b -> hkld26b: rebuilt 2079, 2333, 2364, 2451-53, 2461-62, 2862.
  Strict 3020 inputs: 120191 -> 120152 (-39, none added); 567 duplicate
  names, 1431 startup stops unchanged (7180 visited); 14-provider
  Gamebryo link clean. No EXE.
* test_hk_system.py, test_hk_endian.py, test_hk_pending.py, test_hk_entry.py
  and test_hk_physics_data.py passed /Od and /O2. Loader observes restore,
  conversion and drain boundaries; separate tests exercise conversion
  and queue dispatch, not a live physics simulation. Next: DCDA40 island
  arrays and DCE180 allocator/copy calls.
  Link log SHA256: 797f77c7b7bb1309211ab956744054c0c2d75b38d18b314993d8aa3865fa85ba.

### 2026-12-26: Win32 contact sector traversal and heap ownership

* DCDA40 takes a copy of active island pointers, then appends inactive
  pointers with the CD1E20/CD1D80 end-insertion growth rule. Full sectors
  span 512 bytes; only the last uses the occupied length. Each record's
  byte at +3 advances the cursor. Release the temporary entry after DCD720,
  with the system retaining only successful entries. DCE180 now uses
  the actual heap and byte-stride reserve rather than an audio-shaped router.
* hkld26b -> hkis26b, unit 2452. Strict 3020 inputs: 120152 -> 120150
  (-2, none added), 567 duplicate names unchanged. Startup set unchanged
  (1431 unresolved, 7180 visited). Standalone Gamebryo 14 providers 0/0.
  No EXE. Next: D92510 contact atom allocation and DCE180 copies.
* test_hk_system.py /Od and /O2 exercised the real save walk with a
  serializer observer: changing the source pointers after traversal starts
  does not lose the inactive island, six of seven records retained, all
  seven freed. test_hk_entry.py passed the separate payload/lifecycle
  checks in both modes. Not a live world save or gameplay test.
  Link log SHA256: b5af1c1e0e64dcd044aebbc099596f123444bdc1273a404b594edec9a82463e1.

### 2026-12-26: Win32 simple contact atoms

* D92510 stores aligned bytes at +2 but allocates the D92440 bucket,
  not the identity overload. D925B0 copies the 32-byte info region,
  the live points, and the property words after the respective reserved
  point counts. D92690 and D92740 share the atom type and one-byte
  reallocation result. DCE180 uses that same allocator, bucket and
  layout (assertions now on the shared 0x30 atom) and calls CB1260
  using the existing unsigned-length declaration.
* CFD9F0, D92FD0 and D93140 call C90940 with strides 2, 4 and 1,
  respectively. These are array growth, not audio stream operations.
* hkis26b -> hkat26b: rebuilt 2251, 2254, 2281, 2452 and 2836.
  Strict 3020 inputs: 120150 -> 120141 (-9, none added). Duplicate
  names 567 unchanged; 7180 visited, identical 1431 startup stops.
  Gamebryo 14-provider standalone 0/0. Not a linked game.
* test_hk_atom.py, test_hk_system.py and test_hk_entry.py passed
  /Od and /O2. Verified bucket boundaries, untouched padding, per-point
  streams after expansion/shrink, matching free sizes, and ownership.
  Next: confirm CFDBE0 agent TIM invalidation and its collision input
  at the end of DCE180 before connecting that remaining call.
  Link log SHA256: ed9d856706c463953a2dd7a005ce417683a7a723e67f8f7f2d8d4fea7f214997.

### 2026-12-26: Win32 collision agent cache invalidation

* CFDBE0 has distinct payload offsets: commands 2/6/10/14 pass +0x20;
  4/12 set time to -1 (01012054), zero the four lanes at +0x20 and
  pass +0x30. The method at (agentType + 0x49) * 0x50 is optional.
  PC calls CF87AA, CF95A0, CF9979, CF9AB5, CF9B40, CF9B91, CC0EBA,
  DCE767 agree with COFF counts 6/1/1 across simulation, world agent
  and contact restore. One typed definition now serves all eight.
* hkat26b -> hkti26b: rebuilt 2343, 2360, 2452 and 2804. Strict 3020
  inputs: 120141 -> 120139 (-2, no additions). Duplicate names still
  567, same 1431 startup blockers (7180 visited). Standalone Gamebryo
  14-provider link 0/0. No EXE. Next: compare CFDD70 collidable-pair
  lookup callers in the broadphase and simulation units.
* test_hk_tim.py exercised 256 command bytes, three agent indices and
  both callback states; test_hk_system.py and test_hk_entry.py also
  passed /Od and /O2. These are isolated tests, not game startup.
  Link log SHA256: 2270902f2e066382ed674753bfdddeb35591b08ecfc58c2bd667b6eb7b4bae15.

### 2026-12-26: Win32 linked collidables and island ownership

* CFDD70 searches the shorter list, choosing the first on ties. Seven
  PC sites (C9142E, D02858, D0363D, D10877, D87DCB, DCEAA6, E46E52)
  plus the native world-shift copy of D10860 now share one typed lookup.
  D081E0 returns the array at +50, also matching 2341's D081D0 read
  at D0DF2A. CC0E20 checks the entire 512-byte sector, not the used
  length; verified CC1106, DCE1C8 and CB3F48.
* CC1160 removes pending events through simulation slot +28 before
  CC10B0. Ordinary pair removal skips that step. CC10B0 preserves the
  original contact manager across CFEA30 and calls slot +24 afterwards.
* hkti26b -> hkpa26a, units 2079,2249,2333,2352,2359,2360,2365,2431,
  2452,2807. Strict 3020 inputs: 120139 -> 120119 (-20, none added).
  Same 567 duplicates and 1431 startup stops (7180 visited). Standalone
  Gamebryo 14-provider link 0/0. No game executable.
* test_hk_pair.py, test_hk_system.py and test_hk_tim.py passed /Od and
  /O2. Checked ties, misses, sector boundaries, fixed bodies, island
  flags, and removal order. The pair test observes destruction at CFEA30;
  next connect CFE020 deallocation and test real compaction.
  Link log SHA256: b6f4e4e5368dde52cd2259bf1e2c117e844912d18dfe095215791b7fa2d975c9.

### 2026-12-26: Win32 collision-agent sector ownership

* CFE820 allocates 512-byte sectors with 128-byte records. CFECA0
  copies a record to a new track and repoints both collidable keys.
  CFE020 fills a gap from the tail, unless the removed entry was already
  last. CFEA30 repairs key indices after swap-removing each endpoint;
  callback payload offsets are +20/+30 hex, table slot +16B4 + 80*type.
  CFED90 walks backwards until the sector list is empty. CFF290 fills
  the last partial sector before transferring remaining sector pointers.
  C909D0 reduces owned arrays. Verified CB3F1F/CB3F69/CB3F74 and
  CB4D16/CB7253 consumers. The RTM split implementation is separate.
* hkpa26a -> hknnt26a rebuilt 2079 and 2365. Strict 3020 inputs:
  120119 -> 120111 (-8, no additions); same 567 duplicate names and
  1431 startup stops (7180 visited). Standalone Gamebryo 14 providers
  0/0. Still no linked game.
* test_hk_agent_track.py, test_hk_pair.py and test_hk_system.py passed
  /Od and /O2. Eight-agent fixture used real allocation, typed dispatch
  with observed callbacks, compaction, sector transfer and teardown.
  Checked distinct array/sector tails, both owners and no live sectors.
  Next: check CB6060 split at CB6BE1/CB6BE8 vs CB6D0C (whole sector).
  Link log SHA256: 01293877e13dc7c5f3a3b968d26872bc5f61a62e6768ec8be8e6c2050c002c49.

### 2026-12-26: Win32 Havok island agent redistribution

* CB6060 uses group zero and original entity count at CB6799/CB679F.
  CB6BE1/CB6BE8 move and compact in place, retrying a replaced slot;
  CB6D0C redistributes detached sectors and releases each after copying.
  PC chooses the second body only for first island index FFFF. CB7460
  returns the used bytes for the final sector and 512 otherwise.
* D9EC10 swaps all three array words at CB68ED and CB6C9D. The single
  sector branch retains the source buffer. Reused C85750 stack/heap,
  C908C0 reserve, C90940 growth and CB1280 unsigned-count memset in
  the RTM split unit. No changes to the x64 split implementation.
* hknnt26a -> hkspl26b, 2079/2333/2365/2366, strict 3020 inputs:
  120111 -> 120110 (-1, five fewer mentions, no added names), same
  567 duplicate names, 1431 startup stops (7180 visited). Standalone
  Gamebryo 14 providers 0/0. No game executable.
* test_hk_agent_track.py, test_hk_pair.py and test_hk_system.py passed
  /Od and /O2. Empty, retained single-sector and three-sector split
  fixtures checked both endpoint keys, order, occupancy and teardown.
  This tests the redistribution helper, not the whole CB6060 routine.
  Next: check D27F70/D28120/D281B0/D282C0 union-find group handling.
  Link log SHA256: e42effd1699ab73c628ffda47628a69ea3b3a4cf7047311c1443c0f260ad617e.

### 2026-12-26: Win32 Havok split constraint lock

* The PC split passes the world in ECX and pushes the island at CB6B4D
  and CB6D7C. C911F0/C91230 both read world +B8, skip null or replace
  the stack argument with that lock. Verified PE import slots FDF05C
  and FDF100 as EnterCriticalSection/LeaveCriticalSection. Native COFF
  now calls lock, split, unlock in order (2366), with matching Win32
  imports, +B8 and ret 4 on the world side (2333).
* hkspl26b -> hkilk26a rebuilt 2333/2366, strict 3020 inputs:
  120110 -> 120108 (-2, no new names); unchanged 567 duplicate names,
  1431 startup stops (7180 visited). Gamebryo 14 providers 0/0.
  test_hk_locks.py and test_hk_agent_track.py passed /Od and /O2,
  including null lock, real cross-thread exclusion and reacquisition.
  Full game still unlinked. Next: group remap and island connectivity.
  Link log SHA256: e8cc70335774997b2279f87d2e40d26284728ae12e6ed5fd94f761594193da78.

### 2026-12-26: Win32 Havok connectivity and subgroup assignment

* PC D077D0 uses 128-byte-rounded stack scratch for a D27F70 parent
  array, not a bit field. D074C0 unions nonfixed collision partners,
  constraint endpoints and action members (virtual +10, ten inline
  entries). D01C77 and CB60A4 now reach the two typed checks.
* D28030 keeps the lower root; D280E0 compresses before D28120 assigns
  IDs. D281B0 moves the first largest group to zero. D282C0 accepts
  a reference to a map pointer, not an owning array. Both CB4890 and
  CB49E0 and the split's classify/combine calls share the provider.
  Sizes use heap growth; sums and permutations use the temp allocator.
  The split unit owns the typed checks to preserve D07830's original
  struct tags. D07720 pointer cleanup agrees with the shared destructor.
* hkilk26a -> hkuf26c rebuilt 2332/2363/2365/2366/2810. Strict 3020
  inputs: 120108 -> 120093 (-15, none added); 567 duplicate names,
  1431 startup stops (7180 visited), no change. Standalone Gamebryo
  14 providers 0/0. The full game does not link yet.
* test_hk_union_find.py, test_hk_agent_track.py, test_hk_system.py
  passed /Od and /O2. Exercised all three connectivity passes, early
  and normal returns with grown action scratch, borrowed/owned arrays,
  group ties, root compression, remap growth and allocator rounding.
  Next: verify CB6060 callers and the old-entity transfer contract.
  Link log SHA256: 5ddb90f229f53b553b059d9b32829d2ccad5f5b7952da0a4a93e93d948dd3d1b.

### 2026-12-26: Win32 Havok island split jobs and world callers

* D94384 calls D942F0 with the island and the output list at job data
  +5c. The low two flags clear before D07120 (bare return). CB6E70
  uses the active or inactive world array, passing no old-entity list.
  Both paths now reach CB6060. D01C22 now calls the typed CB6E70.
* CB68CC exchanges the complete entity descriptor only for a non-null
  output. Restored CB6D81 after the unlock: spare capacity rounds up
  to a power of two; borrowed storage is not shrunk.
* hkuf26c -> hkjs26a, units 2332/2350/2363/2365/2366/2831. Strict
  3020 inputs: 120093 -> 120087 (-6, none added), duplicates 567,
  startup stops 1431 (7180 visited), no changes to either set.
  Standalone 14-provider Gamebryo link 0/0. No game executable yet.
* test_hk_agent_track.py (including descriptor exchange, in-place
  reuse and 0/1/4/5/12 sectors), test_hk_union_find.py and
  test_hk_system.py passed /Od and /O2. These exercise pieces of the
  split, not the entire job. Next: island constraint-owner virtuals,
  currently preventing an isolated test with real child construction.
  Link log SHA256: 9bf04b0111a63ace6a471c3bca989b16f1db6029c4dd3960d74c50d7358bf14d.

### 2026-12-26: Win32 Havok constraint owners and world notifications

* PC RTTI tables 010CCEBC, 010CCF28 and 010D3DF8 distinguish concrete
  owner, simulation island and deferred owner. The base's last four
  slots return immediately (A89AF0 twice, D070A0, A29680). The island
  overrides +0C/+10/+14 with D070C0/D070E0/D07100; the object files
  confirm those slots and inherited +18. Deferred handling is separate.
* CB3C80/CB3CA0 insert before notifying; CB3DA0/CB3DD0 notify before
  removal. Verified C97DCB, CB71AE, DD047E, DF2619, DF262C/DF25D2.
  Listeners use slots +4/+8. Both immediate and locked paths now use
  the typed callbacks and existing D27AC0 and D27820 operations.
* hkjs26a -> hkco26a rebuilt 19 units. Strict 3020 inputs:
  120087 -> 120068 (-19, none added), 567 duplicates, startup set
  unchanged (1431 stops, 7180 visited); standalone Gamebryo 14/14
  linked with zero unresolved or duplicates. No game executable yet.
* test_hk_constraint_owner.py checks OR at internal +12, adjacent
  bytes, reverse notification order and stable null removal using
  the native monitor. Passed /Od and /O2, as did test_hk_agent_track,
  test_hk_union_find and test_hk_system. Not a full constraint test:
  D27AC0/D27820 still need storage and modifier operations. Next:
  CB1270 overlapping moves and the 010CB7A8 runtime-size table.
  Link log SHA256: d649c71aa5e996c673ccbd75cc31b62cff25499108ffea8ea516f6fcc5f1e176.

### 2026-12-26: Win32 constraint runtime storage and buffered moves

* CB1270 jumps to EC7230 (overlap-aware CRT memmove). D278DE,
  D27DF3 and D2B95E move runtime records or marked reader bytes.
  Removal moves the remaining byte count, not a third pointer; it
  repairs the surviving runtime pointers and internal back-references.
  D27D7C and D27E9B reserve bytes and grow the slave pointer list.
* One unsigned-word array for D27771/D27A12/D27C0F. All 16 bytes
  compared equal between the final object and PC 010CB7A8.
* hkco26a -> hkcrt26b rebuilt 1744/1819/2362/2810. Strict 3020 inputs:
  120068 -> 120059 (-9, none added), 567 duplicates and 1431 startup
  stops unchanged (7180 visited). Standalone Gamebryo 14 providers
  0/0. The full link still fails.
* test_hk_constraint_owner.py /Od and /O2 exercised actual removal
  with and without runtime storage, record slide, slot and reference
  updates, all eight sizes and marked compaction in both directions.
  test_hk_union_find.py and test_hk_entry.py passed in both modes.
  Next: D27F50 -> D27EC0 constraint-record insertion and ownership.
  Link log SHA256: 155d97e86532da901b268941b294e0967e5186fd95a5f451da956ff3568c7d05.

### 2026-12-26: Win32 constraint-record insertion

* D27CE3 -> D27F50 passes one 48-byte record to D27EC0. Shift the
  tail backwards first, then copy the new records (both D2CB70).
  D06C30 uses block allocation, preserves bit 14, and releases only
  owned storage. The shared array descriptor is eight bytes.
* hkcrt26b -> hkcia26a, units 1794/2362/2807/2810. Strict 3020
  inputs: 120059 -> 120056 (-3, none added); _FUN_00ec44d0 also
  lost one mention but remains unresolved. No change to duplicate
  names (567) or startup (1431 stops/7180 visited). Standalone
  Gamebryo 14-provider link 0/0. The game still does not link.
* test_hk_constraint_owner.py /Od and /O2 checked empty, borrowed,
  reused and grown storage; front and middle insertion; retention
  of bit 14 and all nine record positions. test_hk_union_find.py and
  test_hk_entry.py also passed both modes. Next: CB74D0 statistics
  across the constraint owner and internal record.
  Link log SHA256: ec15d743167b7fe95e877e5c4e0edb38a7ba651808e1ad3a49a00eeca26dce71.

### 2026-12-26: Win32 constraint owner totals

* D92ED2, D279EB, D27C40 and CB69E4 all call CB74D0. Contact,
  modifier, insertion and island transfer now share addConstraintInfo.
  Null internal records skip all updates. The last maximum compares
  against the truncated 16-bit schema count, not the 32-bit sum.
* hkcia26a -> hkcst26a, units 2281/2362/2365/2366. Four COFF calls,
  3020 strict inputs: 120056 -> 120054 (-2 names, three mentions,
  none added); duplicates 567 and startup 1431/7180 unchanged.
  Gamebryo 14-provider link 0/0. No full game image yet.
* Owner totals, overflow, guard bytes, agent tracks, union-find and
  physics-system tests passed /Od and /O2. Next: modifier chain,
  distinguishing the 16-byte counters from 24-byte atom details.
  Link log SHA256: 3d416cb818f0a5b18037bdb332ba838d9a9e736bbd037aff8d5d3efe90824da8.

### 2026-12-26: Win32 modifier chains and removal

* D2797A -> D277F0 checks the child tag before advancing. D27BE0 ->
  D22120 checks the current tag. D22090 only updates four counters;
  ignore (D22030) needs a separate 24-byte D21A60 output. CDFE57
  and CE006C remove types 1A and 1B via D27690. Reconnect the child
  before accounting, apply 010CB7A8, debit via CB7480 (also inlined
  at CFD2A5), then free the removed modifier using its +10 size.
* hkcst26a -> hkmod26a, units 2251-53/2282/2362/2365-66/2793/2800/2810.
  Strict 3020 inputs: 120054 -> 120047 (-7, none added), duplicates
  567 and startup 1431/7180 unchanged. Gamebryo 14-provider link
  stayed 0/0. The game does not link.
* test_hk_constraint_owner.py /Od and /O2 exercised terminal tags,
  ignored atoms, real schema calculation, guard words, masked flags,
  missing, inner and head removal, allocator sizes and free counts.
  Agent track, union-find and system regressions passed both modes.
  Next: D21A30 and other callers still miss hkString_memSet despite
  a CB1280 provider with different linkage and count type.
  Link log SHA256: d798b4ed7ad3537e3e63d963942dec628df74715bf4c07866b0d2d100ba67ebe.

### 2026-12-26: Win32 Havok memory fill

* CB1280 jumps to EC61C0. Reuse hkString.cpp's unsigned-byte-count
  provider. No caller here consumes EAX. Keep the shared prototype
  separate from memCpy, notably for the socket and actor variants.
  All 26 COFF references (including repeat monitor builds) retained
  their containing code bytes and offsets, replacing 22 C and four
  signed-int C++ references with the existing C++ definition.
* hkmod26a -> hkfill26b, 20 rebuilt units incl. declarations. Strict
  3020 inputs: 120047 -> 120045 (-2 names, 18 mentions, none added);
  duplicates 567, startup 1431/7180 unchanged. Standalone Gamebryo
  14-provider link 0/0. The game still does not link.
* /Od and /O2 test_hk_constraint_owner.py now links the complete
  hkpConstraintData unit. Checked unaligned fills, zero size,
  truncation and both guards. Pack and text tests passed both modes.
  Next: inspect CB1260 copy callers for overlap and return use
  separately; do not assume the CB1270 move contract.
  Link log SHA256: 254e1b311d2ff8d25a8635d57701ec7e4a27e73ebb9a9f7d3c92076098f3eee0.

### 2026-12-26: Win32 Havok pose, world and clone copy calls

* CB1260 jumps to EC44D0, whose overlap check includes the backwards
  path at EC4694. Retain the existing overlap-safe implementation.
  CDA127, C93C61, five CF7690 queue copies, CD9F2B/CD9F7B, and twelve
  D85360-D856B0 clone sites use it. D85475 copies 12 bytes at +0xc;
  D85698 copies 0x84 at +0x10. The old AllocateFillBlock label was
  an array copy, not a byte fill. All 21 COFF calls remain; 20 have
  unchanged code bytes and SetModelPose computes count * 48 directly
  rather than multiplying by three and shifting left four.
* hkfill26b -> hkcpy26a, units 261/1744/2333/2364/2793/2831.
  Strict 3020 inputs: 120045 -> 120031 (-14 names, none added),
  duplicates 567, startup 1431/7180 unchanged. _hkString_memCpy
  also lost two mentions but still has six. Gamebryo 14-provider
  link 0/0. No full game executable.
* test_hk_pose_copy.py passed /Od and /O2 for three-bone local/model
  copies, invalidation flags, guard bytes, overlap both ways and
  return value. Owner, pack and text regressions passed both modes.
  Next: six remaining C-name mentions and signed-size declarations;
  keep the separate 16-byte-aligned copy helper out of that change.
  Link log SHA256: 4613ff648d6cde2c1c83b7b28b26f0aaf77e3bee3b79b5f0ba441cc4211d356a.

### 2026-12-26: Win32 archive, socket, job, version and MOPP copies

* The six remaining _hkString_memCpy mentions represent eleven COFF
  calls. PC sites D606B4, DA2F2A, D04BAD, D04C57, D05731/40/55,
  DC1034, DC145C, E064C5 and E065B8 all call CB1260. The eight
  outside job-queue growth retain the same code bytes. D056D0 now
  uses the C85750 router for both allocation and release with sizes
  shifted by seven (128-byte slots); keep distinct head/tail copies.
* hkcpy26a -> hkjob26a, units 1815/1823/1839/1971/1972/2387.
  Strict 3020 inputs: 120031 -> 120030 (-1, none added). No changes
  to duplicates (567) or startup (1431/7180); 14-provider Gamebryo
  0/0. The full executable still does not link.
* test_hk_constraint_owner.py verified every byte of empty, linear,
  wrapped and full ring growth with unchanged, doubled and larger
  requested capacities. Both modes passed, as did pose and text.
  Next: compare D056D0 queue receivers (Bucket and S_00d05020_Queue)
  to the five-word queue, including first allocation and full rings.
  Link log SHA256: a06269a8c43f18ed0638807b85a94ab21b84211200a505ce076da4d303a07da7.

### 2026-12-26: Win32 job queue capacity receivers

* PC D04A80, D04BD0, D04E80 and D05020 reach D056D0. The queue
  array starts at +2c, stride 20, and each front/back copy moves
  32 dwords. Preserve the external job argument type. Twelve COFF
  capacity references (10 Bucket, two S_00d05020_Queue) now reach
  the single in-object hkQueue128 provider. Leave other pools apart.
* hkjob26a -> hkring26a, unit 1839. Strict link with 3020 inputs:
  120030 -> 120028 (-2 names, none added); 567 duplicates unchanged,
  1431 startup stops/7180 visited unchanged. Gamebryo 14-provider
  link 0/0. The full game remains unlinked.
* test_hk_constraint_owner.py /Od and /O2 checked queue ordering
  on every insertion from either end, including initial capacity
  eight and doubling at the ninth job, plus prior growth and owner
  checks. Next: verify D057A0/D057F0 enqueue and D05490 initial
  allocation separately before connecting further job pool callers.
  Link log SHA256: a7b759259f4a941dae02b32c99e3c39f37f570b2c0512b96e186d8771f7e1816.

### 2026-12-26: Win32 Havok job pool creation and insertion

* D05490 allocates 0x170 bytes; E46E80 clears five words per queue
  before the separate reserve pass (16 rings at +2c, 128 entries each).
  D04B00 and D04D80 use D057F0 for priority zero and D057A0 otherwise.
  D04DD2 passes one callback output at ESP+10. D04DE8 selects its
  payload at ESP+20, not an unrelated stack local.
* hkring26a -> hkentry26a, unit 1839: strict full link 120028 ->
  120022 (-6; no new names), 567 duplicates and 1431 startup stops
  unchanged (7180 reached, 3020 inputs). Gamebryo base 14 providers
  0/0. No game image. No Bethesda library source changed.
* Win32 /Od and /O2 constraint-owner test covered nonzero storage,
  initialization boundaries, distinct backing allocations, both payload
  types and front/back insertion. Agent-track and union-find passed in
  both modes. Next: D055C0 reverse teardown and D04890 selection.
  Link log SHA256: 0b163f52fad7d9a2fcf377b9c6ca87e733fae9104f6017b15ba56f3ea2415277.

### 2026-12-26: Win32 job queue shutdown

* PC D055C0 walks the 16 rings in reverse, D056A0 releases capacity
  times 128 bytes, then the heap frees the 0x170 pool. D04370 closes
  non-null owned handles only. CBF490 clears nested arrays in forward
  order via bufFree; borrowed storage is reset but not freed. CBF34E
  calls shutdown before the separate 0x1c0 free and C905B0 releases
  the CPU pool by reference. Keep the outer free out of shutdown.
* hkentry26a -> hkclose26a, units 1839/1842/2786. Strict link:
  120022 -> 120015 (-7, none added). Same 567 duplicate names,
  1431 startup stops and 7180 reached from 3020 inputs. Standalone
  Gamebryo 14 providers 0/0. Game still does not link.
* Win32 constraint-owner /Od and /O2 exercise ordered frees through
  the game allocator, owned/borrowed semaphores and nested arrays;
  physics-system lifecycle/contact tests passed both modes. These
  are isolated shutdown checks, not execution of QuitMTSystem or
  the still incomplete constructor. Next: D04890 queue selection.
  Link log SHA256: 541586263575507909083827d36f67cc46c064fe4b66dbbee09a5bae9c133cb7.

### 2026-12-26: Win32 Havok job routing

* PC D04B0B, D04C66, D04DEF, D04F0A and D05090 call D04890.
  The first matching type/subtype pair at +38/+3c (stride eight)
  selects unsigned byte +3d. Otherwise add the unsigned type to
  +30. Keep the queue receiver unchanged across the five callers.
  Rebuilt 1839 has five selectQueue references and no old requests;
  shared-header user 2786 has no external-reference delta.
* hkclose26a -> hkroute26a, strict 3020 inputs: 120015 -> 120010
  (-5, no additions), duplicate set 567 unchanged. Same 1431 startup
  stops, 7180 reached. Gamebryo 14-provider standalone 0/0. Win32
  /Od and /O2 test_hk_constraint_owner.py checked negative/zero
  counts, first match, second match, unsigned and fallback cases and
  pool lifecycle. Game unlinked; next: D04990 and its D048E0
  fallback, keeping waiter words separate from active-job counts.
  Link log SHA256: 38566a492d6161870d6f4b35f97bb9e66c9c65b6d004d07d36c9e78ba878ac0c.

### 2026-12-26: Win32 Havok job wait and notification

* D04990 directly wakes an indexed waiter or falls through to D048E0.
  Match ready work first, else search the eligible workers only when
  work exists. D044F0 clears each unsigned pending word (+22) before
  signalling once per waiter. The +00 active-job words are separate.
  D043C0 forwards to D04390 ReleaseSemaphore, not wait. D043B0 jumps
  to D04380 (one ECX receiver, infinite WaitForSingleObject). Verified
  CPU pool, job queue, three world queries and DF7A60/DF9840 callers.
* hkroute26a -> hkwake26a, rebuilt 1837/1839/1841/1842/2333/2786/
  2807/2856, strict 3020 inputs: 120010 -> 119996 (-14, no additions).
  Same 567 duplicates and 1431 startup stops, 7180 visited. Gamebryo
  14 providers 0/0. Game does not link. No Bethesda library edits.
* Win32 /Od and /O2 test_hk_constraint_owner.py checked direct,
  preferred, general, idle and drain paths, high unsigned counts,
  capacity failure and both wait paths with real Windows semaphores.
  test_hk_system.py passed both modes. No in-game threading claim.
  Next: split D05450 from unrelated particle SubObj; verify D05B50
  nested setup assignment and D04400/D04420 lock ownership.
  Link log SHA256: 16e7b5afe41c27ab840b548fa4846c0a29ad11e8cbf4f036da413c4803ae3970.

### 2026-12-26: Win32 Havok job setup and defaults

* D05490 calls D05450 at +58 before setting up the indexed array.
  The old ??0SubObj@@QAE@XZ request could resolve to unit 2780's
  particle emitter. COFF confirms it is gone. Initialize via CBB960,
  keeping the +4 byte distinct from padding. D0551F calls D05B50
  (deep assignment): use C908C0 for outer growth and allocator slots
  +0c/+10 for inner buffers. Preserve PC copy vs assignment behavior
  for allocator-adjusted lengths. D043D0/E0 return 0/1; D04550/70
  dispatch via +f8/+fc. Bind the four original providers by signature.
* hkwake26a -> hksetup26b, 1839/1841/2786/2807. Strict 3020-input
  link 119996 -> 119989 (-7 and one fewer shared router mention,
  none added), same 567 duplicates, 1431 startup stops/7180 reached.
  Gamebryo base 14 providers 0/0. No game image.
* Win32 /Od and /O2 constraint-owner and agent-track tests passed:
  processor cap and padding, callback results, independent nested
  storage, reuse, growth, shrink, self-copy and teardown. Constructor
  still needs the configuration rules and TLS slot. Next: lock transfer
  to D05840 and D049D0 vs D04450 wait-policy and flag paths.
  Link log SHA256: 663a7eeb8bf02e4917d49dd62989bc1c4df4f9535729d10be75e42a83fd58a80.

### 2026-12-26: Win32 job queue lock transfer and wait policy

* D04400 enters the queue's critical section and returns its +18
  pointer, ignoring scratch; D04420 leaves without freeing either.
  D04E80 and D05020 transfer ownership to D05840, which leaves before
  D05B01 waits. D04440 reads table +18 without locking; D04450 only
  wakes the master. D049D0 writes +1c and drains when policy is zero.
  Verified the separate DF8398/DF83E8 and D9611E/D9618D pairs too.
* hksetup26b -> hkjlock26a, units 1839/1841/2134/2347/2352/2786/2807.
  Strict 3020 inputs: 119989 -> 119967 (-22; no new names), same 567
  duplicate names and 1431 startup stops/7180 reached. Gamebryo
  14-provider standalone 0/0. No game image or gameplay test.
* Win32 /Od and /O2 constraint-owner, locks and union-find passed.
  Test probes cross-thread exclusion and release, untouched scratch,
  independent fields, no master fallback, and drain on policy zero.
  FindJobInternal still requires worker TLS and requeue work. Keep
  short packet addJobQueueLocked requests distinct until payload
  extents are verified; two still use the original Win32 int ABI.
  Link log SHA256: b704881e59e4864a81579ad3710affa9f60a48d2af0eb9cf20cc83bda28148e6.

### 2026-12-26: Havok worker number and job wait marker (Win32)

* PC FBE810 / FDE270 own TLS index 012687C8. D054BE clears it,
  D2CFC2 publishes the worker, D05840 reads the number for routing,
  D95D51..D95D80 save, temporarily set 1, and restore. Keep this
  separate from the monitor and memory router. Restored the PC
  010CCD70 no-job marker; removed the misdeclared TLS imports.
* hkjlock26a -> hkjthread26a, units 1837/1839/1841/1842/2347.
  Strict 3020 inputs: 119967 -> 119960 (-7, no additions); unchanged
  567 duplicates, 1431 startup stops / 7180 reached. Gamebryo 0/0.
  Both Win32 optimization modes passed: constraint-owner including
  two actual threads and preserved monitor, system, agent-track,
  union-find. Still no game image. Next: D05840 and its four-argument
  pop dispatcher; D04550 tail-jumps and must preserve jobOut.
  Link log SHA256: 326c0a337023fe8267bd247006bc2102cd4debb5acdc05e6d30219c039f30ac5.

### 2026-12-26: Win32 job search, pop dispatch and front requeue

* D04FD5 and D05144 both hand the lock to D05840. Use the same
  128-byte ring, queue and dynamic data as insertion and shutdown.
  D05924 passes four arguments via +1c; D04550 tail-jumps through
  +f8 + type*16 with the output pointer still on the stack. A result
  of 1 requeues the modified aligned copy via D057F0 and D04990.
  Preserve the signed active-count test, worker/master distinction,
  lock handoff and the D05AC7 unlock before the D05B01 wait.
* hkjthread26a -> hkjfind26a, 1839/1841/2134/2347/2352/2786/2807.
  Strict 3020 inputs: 119960 -> 119957 (-3, no additions), unchanged
  567 duplicates, 1431 startup stops / 7180 reached. Et has one fewer
  mention but is still unresolved elsewhere. Gamebryo base 0/0.
* /Od and /O2 passed: actual finder plus dispatcher, aligned callback
  output vs modified requeue, one-entry wrap, all four return codes,
  a second thread acquiring the lock to signal, both monitor markers,
  system, union-find, agent-track. No game image. Next: trace queue
  FinishInit and query-rule construction; verify short packet callers
  separately before connecting them to full-size queue operations.
  Link log SHA256: 00fd679fe7b4daf2242a44f087271c0d20f68d441e7ad27218fa6d0785bf6428.

### 2026-12-26: Win32 Havok job query order and semaphore allocation

* D055A8 calls D04590. Reuse queue fields +28/+2c, 18-byte order
  rows at +90, thread map at +ea, and the +1a0 route array. Copy
  the full type word but compare the low byte as in D04890. Capture
  the original master row at +54 before assigning a separate wake
  slot if needed. Replace owned semaphores via D04370 and 4-byte
  heap free; allocate via D04350 (initial 0, max 1000).
* hkjfind26a -> hkjrules26a, 1837/1839-1842/2134/2347/2352/2786/2807.
  Strict 3020 inputs: 119957 -> 119954 (-3 with none added);
  unchanged 567 duplicates, 1431 startup stops / 7180 reached.
  Gamebryo standalone 0/0. Win32 /Od and /O2 passed for shared and
  separate caches, dedicated subtype priority, master wake split,
  borrowed handle, 10 owned frees, semaphore limits, job search,
  union-find, agent-track and system. No launch or game image.
  Next: verify other four-byte semaphore constructors by call site,
  including the AABB tree and worker pool. Keep short packets separate.
  Link log SHA256: 8ea48b2020d5fe9fdd66315504ed383867279f53d7ecd24ec67d4070e9da19c6.

### 2026-12-26: Havok semaphore users and thread handle (Win32)

* D08DB5, D0A962, E429E7, D2CD8A and D2CDB2 all call D04350.
  Preserve the original allocator and limits (1000, 6 shared, 1 per
  worker). AABB ctor/wait/dtor use +6c, KD and E2A390 wait through
  the +10 job field; the vehicle job uses aligned four-byte storage.
  D87910 only zeroes the handle and D87A70 jumps to D87920 with
  ECX intact. D87920 closes, then clears, without joining.
* hkjrules26a -> hksem26b, 1843/2354/2367/2810/2831/2875/2880.
  Strict 3020 inputs: 119954 -> 119940 (-14, no new names); 567
  duplicate names (placement-new mentions 7 -> 6), same 1431
  startup stops / 7180 reached. Gamebryo 0/0. Inspected COFF targets.
* Constraint-owner and system /Od and /O2 passed. Worker initializers
  preserve adjacent bytes; verified one/six-signal bounds and cleanup
  of a real thread handle via both methods. No game image. Next:
  D2CDE0 dispatch and D2CF00 shutdown need six records at +8 with
  0x30 stride and separate completion storage at +12c.
  Link log SHA256: 664ec38745e5e2558323b2017b295cfd4615a8b3e4c908d5085fe61e2e77ee1d.

### 2026-12-26: Win32 job dispatch and finish/retry path

* PC D051B0 calls D05190 then D04E80. D04570 tail-jumps through
  +fc + type*16 and must preserve the fourth argument (the replacement
  record). D04FB0 decrements the original type exactly once; D04FDF
  retries after a wake without repeating finish. Checked all 11 jump
  table entries (8 uses the default) and marker strings in the PC image.
* Matched D2D0AD/C93B0D/D02AC5/D0312D/D09756/D0AAB9/E42A29,
  D95D79 and D96510 with rebuilt objects. DF87BC needs a separate
  buffer extent check. hksem26b -> hkdispatch26a, 13 units:
  strict 3020 inputs 119940 -> 119928 (-12, none added, one fewer
  Et mention); same 567 duplicates, 1431 stops / 7180 reached.
  Standalone Gamebryo 0/0. No executable or gameplay claim.
* /Od and /O2: real queue dispatch, replacement via fourth argument,
  wait and retry released by a second thread without double-finishing,
  agent-track and union-find passed. Next: CPU pool lifecycle and
  six-way dispatch via its native vtable, preserving thread conventions.
  Link log SHA256: 0bbe1b4622c030bc0f34d0779297e61a1073c4faff6eebf1a09a5fa33ed7f157.

### 2026-12-26: Win32 CPU pool and worker lifetime

* PC D2CD80..D2D3B0, D87940: one 0x148 pool, six 0x30 records at
  +8, shared queue at +128. Compared all ten COFF vtable entries to
  010CE774. Retained the cdecl worker with a WINAPI entry adapter.
  Constructor requests over six become five; resize caps at six.
  Shared completion is distinct from each worker's wake semaphore.
* /Od and /O2: actual Windows worker creation, shutdown of all six,
  shrink to zero, restart, job replacement, timer growth/reset, four
  rounds with five workers and distinct monitor buffers, deletion during
  pending work. Six-worker dispatch is NOT verified: +EA..EF contains
  the master and five worker slots; +F0 starts the handler table.
  Check production processor counts before exercising that case.
* hkdispatch26a -> hkpool26a, units 1837/1838/2810, 3020 strict inputs:
  119928 -> 119912 (-16, none new), unchanged 567 duplicates and
  1431 startup stops / 7180 reached. Gamebryo standalone 0/0; physics
  system, agent track and union-find tests passed both modes. No game
  image yet. Next: DF87BC queue job buffer and pool construction sites.
  Link log SHA256: fefffc997727138e38cf6ad3e71e1400a44cdcb8cb065097142a3a3b2275ced8.

### 2026-12-26: Win32 Havok MT ownership, queue construction and dynamics

* CBF400/45CFE0/404920: iNumThreads:HAVOK defaults to one at +4.
  CBF6B0 compares the current Windows thread with +C. CBF540 quits
  first, stores the new owner, creates the 0x148 pool and 0x1C0 queue
  (ten types), then registers jobs. CBF2F0 uses the allocator context,
  releases queue storage before dropping the pool reference. Removed
  an invalid +2B4 read relative to a four-byte TLS surrogate.
* D05490 allocates its own 16 rings. D2CCA0 sets two handlers with the
  same 17-entry run table. D04A20 writes one byte (12, not bool) at +4
  of a 12-byte route; D044C0 takes a 16-byte handler by value.
* hkpool26a -> hkmtsys26b (15 units; 3020 strict inputs): 119912 ->
  119892 (-20, no additions; one fewer ResizeAudioStream mention);
  567 duplicates and 1431 startup stops / 7180 reached unchanged.
  Standalone Gamebryo 0/0. /Od and /O2: queue creation + replacement
  on a real worker, owned/borrowed routing, byte preservation, repeated
  quit and context restoration. System, agent and union-find checks pass.
  This does not run full MT startup: DA3400 and DA3480 remain unresolved.
  Next: connect those two query registrations, checking the callback
  return status and the full 128-byte job extent. No game image yet.
  Link log SHA256: bf6dccf8fd573dc61d4c9706b750ca8ac15c26b311342222d3339a1b2239daec.

### 2026-12-26: Win32 collision and ray-query job tables

* PC DA3400 and DA3480 fill 01269AF0 (7 collision jobs) and 01269AD0
  (8 ray jobs). Each table now registers an actual four-word handler.
  Checked COFF registration order and all 15 finish calls against D04E80.
  Use the original 128-byte input/output slot, including DF87BC; do not
  copy the short input view or discard the queue status on return.
* hkmtsys26b -> hkqueries26a (10 units, 3020 strict inputs): 119892 ->
  119854 (-38, none added); same 567 duplicates, same 1431 startup
  stops / 7180 reached. Standalone Gamebryo 0/0. /Od and /O2: DF7AD0
  and DF9880 collision and ray split tests at counts 1/2/3 with limit 2,
  all seven strides, guard bytes and ray reset. Pool/queue, agent-track,
  union-find and system regressions passed. Not a full query simulation.
* Next: D04B00 registration of jobs while locked. D057F0/D057A0 copy
  128 bytes but DF8570 uses 0x70-stride records: verify the surrounding
  storage and copy extent before changing those calls. No game image yet.
  Link log SHA256: 70e2454568e7d5bfda2f4ada9935e63c146eea8860f186dbca02b1ac6dc69736.

### 2026-12-26: Win32 Havok job insertion and solver return

* D04B00 selects the queue, inserts at front for priority zero or at
  tail otherwise, then wakes a waiter. D04B50 takes the lock; D04B90
  first copies the unsigned length at +4 into an aligned 128-byte slot.
  Checked 25 PC call sites including both internal forwarding calls.
  Preserve 0x60/0x70 distributed array strides, including overlapping
  windows, without reading past the last record. Zero-fill unused tails
  beyond producer storage, not unrelated stack bytes. D96181 uses the
  updated motion header. D947E0 forwards D04E80 status to D01E50.
* hkqueries26a -> hkadd26a (13 units, 3020 strict inputs): 119854 ->
  119832 (-22, none added), unchanged 567 duplicates and 1431 startup
  stops / 7180 reached. Standalone Gamebryo 0/0. /Od and /O2 passed
  compact/whole-slot copies, front wrap, tail priority, worker routing,
  wakeup, both packed strides, real CPU pool dispatch, system, agent
  tracks and union-find. No full simulation or game image yet.
* Next: D04A80 capacity on the default and registered queues, and the
  vehicle/ray pre-submission calls. Keep the x64 checkpoint separate.
  Link log SHA256: 858247960d18802ee967b7b50bdaa2e07c7eb2ab9c4d1b86bc10657edcc50762.

### 2026-12-26: Win32 Havok job completion and capacity

* D04A80 reserves the default queue and every worker route, including
  nonmatching types. D04D80 finishes via +20 and optionally retains the
  count. D05020 submits once, then D05840 consumes the lock and chooses
  whether to wake another worker. D96198 returns status; D9635C returns
  zero. D01E50 dispatches 0/12 to D95CF0/D93BA0 with the original slot.
  C92359/E432B6/E42D33 call existing one-instruction PC providers at
  D05DE0/D05DB0/E5CEE0, not the actual collision/raycast computation.
* hkadd26a -> hkfinish26a (14 units, 3020 inputs) strict 119832 -> 119822
  unresolved (-10, no additions). Same 567 duplicate names, same 1431
  startup stops and 7180 reached. Standalone Gamebryo 0/0. /Od and /O2
  queue tests cover wrapped growth, both priorities, nonmatching worker,
  finish counts and replacement slots; CPU pool, system, agent track and
  union-find passed. No full simulation, startup or linked game image.
* Next: verify remaining monitor TLS spellings and D01E50 dispatch cases.
  Link log SHA256: 0b8792c5f79a9a29965a4e8255f36b82f607ace3a5d10bf6938dc2a394f5c819.

### 2026-12-26: Win32 collision and Jacobian monitor key

* Nine checked units read PC 0126835C and pass it to TlsGetValue,
  including the cached import in DAC0B0 and D0AF60. Point only the
  named timer reads at the existing native DWORD key, not a global
  stream pointer. All 169 COFF text sections kept identical bytes;
  12 relocations now use the shared index. Compiler-local string label
  renumbering checked against the actual referenced string contents.
* hkfinish26a -> hkmarkers26a (9 units, 3020 strict inputs) 119822 ->
  119819 (-3, no additions); same 567 duplicates and 1431 startup stops
  / 7180 reached. Gamebryo 0/0. /Od and /O2 queue/worker, constraint
  and system regressions passed. No runtime collision scene or game image.
* Next: D01E50 remaining dynamics callbacks, especially D94C40. Check
  return propagation through D04E80 and keep full-width in/out slots.
  Link log SHA256: 879c0e0f30aa2a8ed9ed9680747ae054a556016cdf772a5738f2679fc8e0afe2.

### 2026-12-26: Win32 Havok dynamics dispatch

* D01E50 passes the +1C context, queue, and original in/out job to
  14 distinct handlers. Connected the remaining 11 to D04E80. Retain
  return status across D93380's scratch cleanup, and preserve D931A0's
  null-queue return of 2 for the two short direct calls (D02BC1/D03211).
  Checked all 16 compiled entries including 2 (default) and 13/15
  (same agent job) with tools/check_hk_dynamics.py on the strict rsp.
* hkmarkers26a -> hkdynamics26a (7 units, 3020 inputs) 119819 -> 119797
  unresolved (-22, none added). Unchanged 567 duplicates, 1431 startup
  stops / 7180 reached. Gamebryo 0/0. /Od and /O2 queue, CPU pool,
  constraints, system, agent-track and union-find passed. Not a runtime
  simulation of all cases: several downstream operations still unresolved.
* Next: D96530/D965B0 variable-size agent sector allocation and release,
  including both null-queue callers. No linked game image yet.
  Link log SHA256: 77f7102f5fb62eeb03a8fe4a0459555531793794727ba6027763590f7f5e44a2.

### 2026-12-26: Win32 agent sector result storage

* D96530/D965B0 share the thread heap and signed-short header allocation
  calculation. The pointer table at +0C has one entry per task. The
  command descriptor at result +10 points at +20. Connect D941BE,
  D02A71 and D030F8 to this allocator, D93380 to the variable output,
  and D931A0 to the same results, TLS stream, PC markers and release.
* hkdynamics26a -> hksector26a (5 units, 3020 inputs): 119797 -> 119787
  unresolved (-10, none added), 567 duplicate names, unchanged 1431
  startup stops / 7180 reached. Gamebryo 0/0. Dispatch object checks
  passed. /Od and /O2 verified 0/1/8/9/17 task headers, null task
  storage at allocation and release, untouched bytes, actual worker
  copies and free order, plus queue, system, agent and island tests.
  This does not exercise a null task in a running collision job.
* Next: C911D0/C91210 island lock pair and DF25F0 command processing.
  No linked game image yet.
  Link log SHA256: 498f90dac6571018b19784918e589edef7431efaa60cde81e68830fcaa342b52.

### 2026-12-26: Win32 world constraint update locks

* C911D0/C91210 use the optional world critical section at +B8, ignoring
  the island argument. Preserved distinct C911F0/C91230 split entries.
  D0D3F0, D93380, D93BA0 and D931A0 now use the shared world methods.
  Four enter and six leave relocations remain: two reconstructed exits
  in each broad-phase path converge in PC code. Continuous simulation
  keeps its existing SIMD declarations before the world include.
* hksector26a -> hkislock26b (5 units, 3020 inputs): 119787 -> 119779
  unresolved (-8, none added), unchanged 567 duplicates, 1431 startup
  stops / 7180 reached. Gamebryo 0/0. Compiled dispatch check passed.
  /Od and /O2 actual two-thread exclusion, nested locks, optional null
  lock, system, queue, worker, sector, island and agent tests passed.
* Next: DF25F0 collision command machine and D93310 fixed queue.
  Full game remains unlinked.
  Link log SHA256: d6e90d99bcb967f8513169306fac3baf7d50fdd8c59761f745576e74aee548b0.

### 2026-12-26: Win32 collision command machine

* D93402 initializes the fixed 256-byte command queue via D93310.
  D93737 and D9328C pass world, begin and byte length to DF25F0.
  Both ignore EAX, caller pops 12 bytes. DF25D0 sets the low flags
  byte at +12 after CB3C80 attaches the internal record at +30.
* hkislock26b -> hkcmd26a (4 units, 3020 inputs): 119779 -> 119776
  unresolved (-3, none added), 567 duplicates, 1431 startup stops /
  7180 reached unchanged. Gamebryo 0/0. Dynamics dispatch checks and
  /Od and /O2 sector, queue, island, system and agent tests passed.
  Isolated queue test uses the compiled initializer, flush and processor
  with test-only observers for the two external constraint operations.
  Verified 0/16/32/64 byte inputs, add before flag write, removal and
  early return at an unknown tag. Not a live physics simulation.
* Next: CFA7D0 collision input copy and D93807 scratch cleanup.
  Full Win32 game does not link.
  Link log SHA256: 1baf8253e80f4602ff2589a278e4802771bf7cc26f8bde73aba3b409a8f5988a.

### 2026-12-26: Win32 process collision input and spare sectors

* CFA7D0 copies [0,18), [20,64), [68,6E) and [70,74) (hex) with a
  second read of +04. Preserve each caller's pre-copy and leave the
  spare pointer +64 alone. Checked six PC calls: D4CF94, CFA623,
  D933BC, D02B6B, D031B1 and D0250E. Only the first five release
  temporary 512-byte sectors via the thread heap, not an audio method.
* hkcmd26a -> hkinput26a (5 units, 3020 inputs): 119776 -> 119768
  unresolved (-8, none added), unchanged 567 duplicates, 1431 startup
  stops / 7180 reached. Gamebryo 0/0. Dynamics object checks and /Od
  and /O2 agent, island, system and queue tests passed. Compared every
  byte of a 128-byte destination, checked distinct source and target
  spare storage and verified the free sizes and null case.
* Next: trace D02E70 and CFEDD0 across collision workers. No game image.
  Link log SHA256: 78f8cf0ebbc2147138977619197f75cfb3feb812a2e6b7eb0518452fc03007ea.

### 2026-12-26: Win32 time-of-impact events

* D935BE, D93972 and D035B9 call D02E70 with the simulation's +100
  lock, agent and contact output. Assert output time at +3030 and
  event size 70 hex. Use hkError::message for the warning at capacity;
  retain PC ordering (capacity test, locked reservation, unlocked fill).
* hkinput26a -> hktoi26a (2 units, 3020 inputs): 119768 -> 119766
  unresolved (-2, none added), unchanged 567 duplicates, 1431 startup
  stops / 7180 reached. One remaining Logger mention in skeleton utils.
  Gamebryo 0/0, compiled dispatch and /Od and /O2 system, queue, agent,
  island and text tests passed. The isolated D02E70 test uses a real
  Win32 critical section, observes diagnostics and trace calls, checks
  the full queue and a successful append, including signed owner offsets,
  property bytes and unchanged preceding events. No gameplay test.
* Next: skeleton warning and CFEDD0 agent processing. Still unlinked.
  Link log SHA256: 498a5d82d0af7a0a0f3be4e591bf5762e1f7cb6ac21ffb31e0f31462d08e6734.

### 2026-12-26: Win32 skeleton binding warnings

* CDD880 uses the real error stream and hkError warning slot for four
  early exits. CDD9EB calls CC0280 with a bone index, CDDA50 calls
  CC01C0 again with an untagged name. Preserved the original text
  including "initiialized", warning IDs, file and line numbers.
* hktoi26a -> hkbind26a (1 unit, 3020 inputs): 119766 -> 119759
  unresolved (-7, none added), 567 duplicates, unchanged 1431 startup
  stops / 7180 reached. Gamebryo 0/0 and dynamics object checks passed.
  /Od and /O2 text tests exercised all four warnings with a test
  receiver, tagged names, literal %s, incomplete mapping, success
  and last-match behavior. No game image.
* Next: CFEDD0 agent processor, verify all four argument slots across
  the continuous and multithreaded calls before changing declarations.
  Link log SHA256: 2e52f562c3ced9acaea6c0a62ce084fb2ba1b8c86ac0ebc50a4ab7a6379def63.

### 2026-12-26: Win32 Havok narrow-phase processor

* The nine PC CFEDD0 calls pass entry, input, output and entry+8's
  contact manager. The callee reads the manager from the entry. Kept
  partial caller views and original addresses; one C call previously
  linked despite declaring a different argument count from the body.
* hkbind26a -> hkagent26a (8 units, 3020 inputs): 119759 -> 119754
  unresolved (-5, none added), 567 duplicates, unchanged 1431 startup
  stops / 7180 reached. Caller and processor code sections identical;
  check_hk_dynamics.py checks nine calls and 16-byte caller cleanup.
  Gamebryo 0/0; /Od and /O2 queue/constraint, agent track, union-find
  and system tests passed. Not an end-to-end collision test or game image.
* Next: transformed shapes CFE1D0, inverse transform CB22F0 and sweep
  interpolation CF1510. Verify previous-body shape keys under optimization.
  Link log SHA256: 77e238fbf946122149e3afdab852f4f8cc4610b6fe7daf03de97db854b2da1d2.

### 2026-12-26: Win32 transformed collision bodies

* CFE1D0: verified 19 direct PC calls across five caller units,
  including the two Q43 sites. Shared the existing walker with a typed
  five-word signature. Caller code bytes unchanged, all 19 references
  now point to the same definition. Preserved borrowed results, byte
  flag and original lack of a slot limit check. The world utility's
  0x2B4 bytes end exactly after the fourth radius; no widening needed.
* hkagent26a -> hkshape26a (6 units, 3020 inputs): 119754 -> 119749
  unresolved (-5, none added), 567 duplicates, 1431 startup stops /
  7180 reached unchanged. Gamebryo 0/0; dynamics and agent track passed.
  test_hk_transformed.py /Od and /O2 exercised the real walker and
  quaternion multiply, nested parents, noncommuting rotations, inverse
  position, shared flag and final padding. No game image.
* Next: CB22F0 inverse multiply and CF1510 sweep interpolation.
  Link log SHA256: c6c63738d84655d078fa96cd66e57545513014cd55cd0bd4374803c6221981b3.

### 2026-12-26: Win32 relative transforms and interpolated poses

* CB22F0 now uses hkTransform's two-reference member; the local CB22
  layout remains for CB2160. CF1510 interpolates into hkTransform,
  using the PC polynomial, normalization and blend constants directly.
  No changes to CF1710's separate high-accuracy path or x64.
* hkshape26a -> hkpose26b (2 units, 3020 inputs): 119749 -> 119747
  unresolved (-2, none added), 567 duplicates unchanged. Six other
  names had fewer mentions but remain unresolved. 1431 startup stops /
  7180 reached unchanged. Gamebryo 0/0; dynamics checks passed.
  /Od and /O2 vector and test_hk_relative.py checks passed, including
  CB2D90, endpoints, midpoint, rotated offset and both operand orders.
  No game image or in-game physics test.
* Next: verify remaining untyped inverse callers individually, then
  run the processor with transformed bodies and previous-frame data.
  Link log SHA256: 2152203b21e723de745225c2f765162bbbbef72e0139bd5f1321ff0f8b36ae62.

### 2026-12-26: Win32 inverse transform operands

* Confirmed all twelve untyped calls use CB22F0. Preserved B/A for
  height fields and multi-ray checks, A/B for box, GSK and convex
  lists, and world A / computed frame for the path constraint.
  All twelve caller code sections retain identical instruction bytes.
* hkpose26b -> hkinv26a (8 units, 3020 inputs): 119747 -> 119746
  unresolved (-1, eight mentions, none added), unchanged 567 duplicates
  and 1431 startup stops / 7180 reached. Gamebryo 0/0, dynamics COFF
  and /Od and /O2 relative transform tests passed. No game image.
* Next: test CFEDD0 with actual CFE1D0, CB22F0 and CF1510 implementations.
  Link log SHA256: f82d3240547d56f9bb008f36288ddc01054acc7799c645af6d2948beb4758e01.

### 2026-12-26: Win32 previous-frame bodies and processor integration

* CFE370, CFF3C0 and CFEDD0 write shape/key, new motion and original
  parent on the two live scratch bodies. Avoid placement construction
  over the newly assigned fields. All three helpers retain two shape
  writes each; the out-of-line parent/transform constructor remains in
  2034 and 2081 no longer emits a competing definition.
* hkinv26a -> hkprev26a (1 unit, 3020 inputs): exact same 119746
  unresolved, 567 -> 566 duplicates (only that constructor removed),
  1431 startup stops / 7180 reached unchanged. Gamebryo 0/0, dynamics
  COFF and /Od and /O2 transformed-body and relative-pose tests passed.
  The latter runs CFEDD0 with CFE1D0, CF1510, CB22F0 and CB2D90,
  observing process, normal and cleanup slots with test callbacks.
  Covers transformed child, prior shape keys, stale/cached time and
  exact threshold with and without contacts. Not a game startup test.
* Next: predictive GSK interpolation calls at D420DE and D420FC.
  Link log SHA256: cab6dc355720240463dc925e1166f5fe6daff396801f9b055e680d3f07436d69.

### 2026-12-26: Win32 predictive and continuous sweep callers

* D42020, DA49B0, CFDE10 and D0E4B0 use CF1510 for a five-vector
  sweep and four-vector output. DA49B0 only replaces the second body's
  parent and motion; CFDE10 copies both keys. Confirmed the continuous
  path writes at entity+F0 and reads at entity+130, including the local
  center. All fourteen calls in the rebuilt objects pop twelve bytes.
* hkprev26a -> hkswept26a (6 units, 3020 inputs): 119746 -> 119741
  unresolved (-5, none added), unchanged 566 duplicates and 1431 startup
  stops / 7180 reached. Gamebryo 0/0 and dynamics COFF checks passed.
  /Od and /O2 agent track and processor tests passed, including the
  DA49B0 partial write, local mass offset and repeat activation guard.
  No game image.
* Next: distinguish the other child-agent helpers from the two PC
  pre-step functions before connecting the Q28/AgentTransform forms.
  Link log SHA256: e5cf4cd414330ce8cfcb007f39cbd5f29b844bb9661b3a65069e08417364f211.

### 2026-12-26: Win32 child agent previous-frame input

* DA5293, DA557C, DA6561 and DA68E0 call DA49B0. Use the single
  tested provider with checked current, previous and scratch layouts.
  One reconstruction ended after writing only the first output pointer.
  The four post-transform relative calls now use CB22F0 in A/B order.
* hkswept26a -> hkchild26a (2 units, 3020 inputs): 119741 -> 119737
  unresolved (-4, none added). 566 duplicate names unchanged; one
  fewer getShapeKey duplicate mention. 1431 startup stops / 7180
  reached unchanged. Gamebryo 0/0, dynamics COFF checks passed.
  /Od and /O2 relative and transformed tests verified both body pointers,
  manager and input, and preserved second shape and key in DA49B0.
  Neither complete agent loop nor a game image has run.
* Next: DA4AA0 and DA5B80 call C908C0 with four-byte array elements.
  Check Q184 allocator and monitor accesses before reconnecting.
  Link log SHA256: ed2996b32e0431fa2b3b9164697d588efceec56b1ef050d39a1b8550e0669c1a.

### 2026-12-26: Win32 child-sector allocation

* Ten C85750 calls in DA4AA0/DA5B80 read the heap at router+10 for
  sector allocation, release and pointer-array growth. Four C908C0
  calls use stride 4. Compiled helpers now make four router and two
  reserve calls while preserving two distinct profiling references.
* hkchild26a -> hksectorheap26a (1 unit, 3020 inputs): 119737 -> 119734
  unresolved (-3, none added), unchanged 566 duplicates and 1431 startup
  stops / 7180 reached. Gamebryo 0/0 and dynamics COFF checks passed.
  /Od and /O2 processor and agent track tests passed, including 512-byte
  sector allocation and release, borrowed slot reuse and heap growth.
  No game image.
* Next: verify both out-of-memory reads and the two byte-range copies.
  Link log SHA256: 70a933f7cc7dc20fc50324ad029bc4e50edc472a089cf900d23c00b94489165c.

### 2026-12-26: Win32 sector moves and collision memory-state checks

* DA587E/DA6BDE use D2CC70 for four-byte right shifts. Restore the
  D2CAA0 forward path through the CRT (EC44D0); retain D2CB70 backward
  and the equal-address no-op. DA4D90, DA5E9F and D0E0FD compare the
  01269200 word with 1. Other nonzero values are not equivalent.
* hksectorheap26a -> hkmove26b (5 units, 3020 inputs): 119734 -> 119727
  unresolved (-7, none added), unchanged 566 duplicates and 1431 startup
  stops / 7180 reached. Gamebryo 0/0; dynamics COFF checks passed.
  /Od and /O2 passed 18785 move cases each, repeated sector insertion,
  five state values, processor, allocator and constraint tests. Updated
  the allocator test to use the current size method without the obsolete
  archive declaration. No full-game image.
* Next: verify D2EB50 feature cache layout at both contact flips.
  Link log SHA256: b1c57973391cc6cb3a79c58a3fd9383c1a4cbac0d7ea75bbe39c3951351b7226.

### 2026-12-26: Win32 time-of-impact feature cache

* DA5155 and DA63C5 both call D2EB50 at output+3040 after negating
  xyz of the separating normal at +3020. Both compiled calls address
  the same +30 cache within the +3010 record. Keep the 16-byte slot
  aligned while sharing a four-index payload and the nibble exchange.
* hkmove26b -> hkfeature26a (2 units, 3020 inputs): 119727 -> 119725
  unresolved (-2, none added); 566 duplicates, 1431 startup stops /
  7180 reached unchanged. Gamebryo 0/0 and dynamics COFF checks passed.
  /Od and /O2 processor and track tests passed, including all 1536
  count/packed-byte cases, guards and double flip. No game image.
* Next: compare DA4920 and both transform inversion paths.
  Link log SHA256: 491ccfbb6b8a9fd28a8d4b7b588112d8977d5ba484d88b009f3fccdce436d2d3.

### 2026-12-26: Win32 input flip, inverse pose and shared transpose

* DA4920: all six calls from DA4AA0/DA5B80 now exchange bodies, copy
  context and manager, negate xyz only and invert the pose via CB21E0.
  D2E0D9, D35954, 62A960 and 62AC9C also reach CB21E0. Retain the
  matrix owner's CD4BA0 transpose, including its zero fourth lanes;
  remove the chain unit's duplicate. The two sign masks differ in w.
* hkfeature26a -> hkflip26a (5 units, 3020 inputs): 119725 -> 119719
  unresolved (-6), 566 -> 565 duplicates (-1), no additions. Same
  1431 startup stops / 7180 reached. Gamebryo 0/0 and dynamics COFF
  checks passed. /Od and /O2 tests passed for rigid inverse, pointer
  exchange, unchanged source and destination gaps, velocity w, processor,
  track, constraints and queue. The game does not link.
* Next: check the other CB21E0 calls in AABB and box queries.
  Link log SHA256: 4953aac3b5f496956f0c3f5c878c79c7072cf157b1196db1b910cff3a85cecca.

### 2026-12-26: Win32 box, swept motion and tree inverse; sweep build repair

* CBECAB uses motion+0 and samples+160; D5CFE3 and D5D0AD invert in
  opposite directions; D2D8F1 reads input+20. Four compiled calls now
  use CB21E0. D7321E already used the shared method. The rigid transform
  round trip and adjacent guard passed /Od and /O2.
* The sweep test uncovered an independent stale-object problem. Restore
  the two-handle class from before cae278c3 under its own header, separate
  from the agent pair helpers. Preserve the world struct spelling: using
  the class there changed DispatchPairs decoration. Fresh sweep, phantom
  and world objects now have identical code bytes and external references
  to their previous objects. Sweep lifecycle, query, cast, mutation and
  ownership checks passed /Od and /O2.
* hkflip26a -> hkboxinv26b -> hkbroadpair26b (3+3 units, 3020 inputs):
  119719 -> 119716 unresolved (-3, none added); last two logs identical.
  Same 565 duplicates and 1431 startup stops / 7180 reached. Dynamics
  COFF checks and Gamebryo 0/0 passed. No game image.
* Next: D2D890 stack scratch and D2D4F0 query signatures.
  Link log SHA256: 9712cb2a54029ce13d34de241581756f519bf5be7dd6263447eaa4a0c75f7ac0.

### 2026-12-26: Win32 tree-agent query and shape access

* D2D890 is a five-argument cdecl processor. Invert the pose, use the
  thread stack for 4096 keys, query D2D4F0, ask body B for the container,
  pass the hit range to DA4AA0 and restore the stack. Keep the four
  monitor labels and the 16-byte agent advance. A negative query result
  passes null; zero hits instead passes a terminated empty range.
* D2D4B0 calls the shape's +10 virtual method. D2D4C0 is a different
  collection lookup (kind 8 with flag 1, or kind 10). Preserve both
  for D35770; use the container getter in the group filter. Retire
  duplicate D2D460 and D2DA70 bodies from the query variant.
* test_hk_bvtree.py passed /Od and /O2: actual generated query, sorter,
  transform and processor, with test virtual shapes and a receiver at
  DA4AA0. Checked cached containment, empty, one, repeated and unsigned
  keys, over-capacity clamp, terminator, guard, timing records and stack
  restoration. Agent-track and relative-transform regressions passed.
* hkbroadpair26b -> hkbvagent26b (9 units, 3020 inputs): 119716 ->
  119704 unresolved (-12), 565 -> 563 duplicate names (-2), none added.
  Same 1431 startup stops / 7180 reached. Dynamics COFF checks and
  Gamebryo 0/0 passed. No game image. Next: verify remaining DA4AA0
  callers and both D35770 queries against their individual arguments.
  Link log SHA256: 02ff249884ae03265278065d0ed03009c7c763a587c1d0f99bb733616fa9c65e.

### 2026-12-26: Win32 list and collection collision processors

* D2E521 (hit list or null), D36AE8, D34395, D36217, D330E1 and DA6F4A
  use DA4AA0. Keep the container base adjustments of +10 for lists and
  +14 for convex lists, and the original track offsets. D36171 instead
  uses DA5B80 with both containers. D3597F and D359D9 reuse D2D4F0
  with different body order and relative motion. Checked the C85750
  stack calls and DA6EB0 timer strings against the PC executable.
* The first rebuild exposed a changed WorldOperationEntry decoration
  at the stream vtable. Scope the pair declaration to its two units;
  the compiled 2014 import and 2016 definition agree again. Seven
  five-argument calls, one pair call and two tree queries verified.
* test_hk_bvtree.py /Od and /O2 passed: added the production list
  processor through a controlled downstream receiver, including
  empty, 31/32, 255/256, trailing enabled children, terminator,
  adjusted container pointer, stack reservation/release and markers.
* hkbvagent26b -> hkkeyproc26b (10 units, 3020 inputs): 119704 ->
  119695 unresolved (-9, none added). Same 563 duplicates, 1431
  startup stops / 7180 reached. Dynamics COFF and Gamebryo 0/0 passed.
  No game image. Next: agent registration and saved-contact identity.
  Link log SHA256: f5047a6b5e73c29facb06750c48c2eb8bb2bfc77d66e538c462ae29c3c784e13.

### 2026-12-26: Win32 saved-contact agent identities

* DCD4D0 compares the processors for IDs 5-9 to D32CD0, DA6EB0, D2D890,
  D35770 and D365D0. Register those same addresses at +2C in D33140,
  DA6FD0, D2D9D0, D36270 and D367B0. The last initializes from DA6FD0
  before replacing that slot and calls D35770 at D3671D with modified
  input plus all four remaining arguments. Preserve 128-byte input.
* check_hk_agent_entries.py on the strict response checks the actual
  /Od relocations, saved IDs, registration slots, delegation and cleanup.
  Dynamics COFF, Gamebryo 0/0 and test_hk_bvtree.py /Od and /O2 passed.
  This is not a save-game round trip. No additional Bethesda library
  members changed. Next: compare agent track creation and destruction.
* hkkeyproc26b -> hklistid26a (6 units, 3020 inputs): 119695 -> 119687
  unresolved (-8, none added), same 563 duplicates and 1431 startup
  stops / 7180 reached. No game image.
  Link log SHA256: 57e2aab1e25e893c149de53563f4e8d9f080e4bbf8b46178b379b800d9518621.

### 2026-12-26: Win32 one-to-many sector creation and cleanup

* DA4430 uses C85750 heap+10, C908C0 reserve, C90940 reserveMore,
  allocator +4 for 512 bytes. DA42B0 uses +8 for each block and +10
  for owned pointer storage, never frees borrowed storage. Preserve
  the 16/32 byte payload split and destroy table 16B4 + 50 * type.
* Matched five create calls and seven destroy sites (eight compiled
  calls with both D33890 variants). Preserve the manifold branch,
  +30 track in the legacy convex and stream agents, +10 in list and
  new convex agents. Share DA6FA0 and DA6DC0 with all three tables.
* test_hk_child_track.py /Od and /O2: real allocator and callbacks,
  rounded capacity, guard bytes, two sectors, ten command variants,
  ignored record, end marker, free order and ownership. MSVC warns
  about the existing placement new with no matching placement delete.
  test_hk_agent_track.py, saved-contact and dynamics COFF checks and
  Gamebryo 0/0 passed. No Bethesda library member changes.
* hklistid26a -> hkchildpool26a (10 units, 3020 inputs): 119687 ->
  119675 unresolved (-12, none added). Same 563 duplicates and 1431
  startup stops / 7180 reached. No game image. Next: DA3510 / DA35F0.
  Link log SHA256: df03e094ce19f3a701437d2cac5208d75afca70a9b913a704a5b299e07edaef1.

### 2026-12-26: Win32 Havok child collision timing

* DA3510 invalidates timed child records and clears all four normal
  lanes. DA35F0 replaces a matching time only; a mismatch stores -1
  without changing the normal. Keep callback offsets 16D0/16D4,
  payload offsets 10/20 and the convex skip bit in D32B40 (hex).
* Checked seven compiled calls per method against the PC callers,
  including stack cleanup and table targets. Child-track and tree
  tests passed /Od and /O2: matching and stale clocks, two sectors,
  skip flag, null callback, payload and normal preservation. Saved
  contact and dynamics checks passed, Gamebryo 0/0, Bethesda unchanged.
* hkchildpool26a -> hkchildtime26b (11 units, 3020 inputs): 119675 ->
  119663 unresolved (-12, none added), same 563 duplicates and same
  1431 startup stops / 7180 reached. No game image. Next: verify the
  collection-filter visitor and its child-record movement.
  Link log SHA256: fe2bbf53d14f1c7c566d4c7aa2628477501bf2f020e534573b66e7e52cbc540e.

### 2026-12-26: Win32 Havok collection filter visitors

* Six DA48E0 callers select DA3F90. D34DB0 instead calls DA4900
  selecting DA40E0. Both supply a three-argument visitor to DA44D0.
  COFF confirms distinct targets, filter vtables at +0C, slots +4/0,
  and 12-byte caller cleanup. Keep transformed bodies alive through
  dispatch. Use D2CC70 for the sector pointer shift at DA473F.
* The first link exposed the staged DA4900 wrapper still requesting
  the old walker signature; included that wrapper and its caller in
  the final run. test_hk_child_track.py /Od and /O2 exercise both
  filters, record compaction, reversal, transformed child lifetime,
  destruction and release order. BV tree / list, dynamics and saved
  IDs passed. Gamebryo base 0/0; no Bethesda library members touched.
* hkchildtime26b -> hkchildvisit26b (9 units, 3020 strict inputs):
  119663 -> 119657 unresolved (-6, none added), same 563 duplicates,
  same 1431 startup stops / 7180 reached. No game image. Four other
  units still request the const-source unsigned memMove spelling;
  verify each against D2CC70 before consolidating.
  Link log SHA256: 269de2145632d12b3b52c4787a55dfc9cf4858066cb0240e866f9d3ac25d624c.

### 2026-12-27: Win32 Havok overlapping splice moves

* Ten PC D2CC70 call sites (eleven object calls with the E5C370
  variant) shift tails in mutable arrays. Use the existing Win32
  direction-aware mover and its shared byte-count declaration.
  Before/after COFF comparison found identical caller section bytes,
  relocation positions and all non-move targets for the eleven calls.
* test_hk_agent_track.py /Od and /O2 includes 18785 memmove comparisons
  per mode (same pointer, overlapping, unaligned, zero-length). Child
  track and BV tree regressions passed in both modes. Saved-contact
  and dynamics checks passed, Gamebryo 0/0, Bethesda unchanged.
* hkchildvisit26b -> hksplice27a (10 units, 3020 strict inputs):
  119657 -> 119654 unresolved (-3, none added), same 563 duplicates,
  same 1431 startup stops / 7180 reached. No game image. Next: classify
  remaining ResizeAudioStream uses against the PC array growth code.
  Link log SHA256: 04b0692774fa0245c561023347a4716eb09f0dccdf17725fa9da27747ecb3056.

### 2026-12-27: Win32 C90940 allocator reference callers

* Verified E31D50, DBF450, DDBAE0 and E5BA30 against PC growth calls.
  Preserve DBF52C's temporary allocator (+0C vs heap +10), 4/24/8/4
  byte strides, and layout checks on each array. Five compiled calls
  use hkArrayUtil::_reserveMore with unchanged caller bytes, relocation
  positions and other targets.
* Native Win32 allocator smoke passed (including borrowed array growth,
  scratch and 16384 threaded allocations), union find /Od and /O2,
  dynamics and standalone Gamebryo 0/0 passed. No Bethesda members.
* hksplice27a -> hkgrowref27a (4 units, 3020 strict inputs): 119654 ->
  119653 unresolved (-1, none added), 563 duplicate names and 1431
  startup stops / 7180 reached unchanged. No game image. Next: verify
  the namespaced allocator-pointer calls in version patching (1970).
  Link log SHA256: 6ef22fea6de68df78b5749e51b5dbcf4a6922403f9b40c38322ee7aebab85736.

### 2026-12-27: Win32 version patch arrays

* PC calls DB7DA1, DB7F23, DB840B, DB849F, DB9996, DBA52E and DBE744
  all use C90940. Six compiled calls (shared integer push) retain the
  same instruction bytes and relocation positions. Verified all nine
  renumbered diagnostic labels reference identical text. The DBE710
  free list has state beyond the array prefix; assert only prefix
  offsets and element size, not a 12-byte total object size.
* Native Win32 allocator smoke, dynamics and Gamebryo 0/0 passed;
  no Bethesda member changes. hkgrowref27a -> hkpatchgrow27a (unit
  1970, 3020 strict inputs): 119653 -> 119649 unresolved (-4, none
  added), same 563 duplicates and 1431 startup stops / 7180 reached.
  No game image. The unsigned allocator pointer name remains in units
  2124 and 2332. Verify both against C90940 before routing them.
  Link log SHA256: c68fccab537005da4b67e431000563c8fe02911b885e7a80b42ed83bb8df108b.

### 2026-12-27: Win32 ray hits and simulation island growth

* C85548, D07491 and D07454 call C90940 using the router heap.
  Guard 96-byte ray hits at +10 and pointer lists at +38 and +48
  (hex). All three compiled calls preserve the complete caller byte
  sequences, call offsets and unrelated relocations.
* Win32 native allocator, island connectivity /Od and /O2, dynamics
  and Gamebryo 0/0 passed. No Bethesda member changes. hkpatchgrow27a
  -> hkraygrow27a (2 units, 3020 inputs): 119649 -> 119648 unresolved
  (-1, none added), same 563 duplicates and 1431 startup stops /
  7180 reached. No game image. Next: isolate signed allocator-pointer
  growth requests from the void-pointer groups, beginning with 2393.
  Link log SHA256: 6f2a02e58260b2e4f2e280a8f7b079dd906f97a2b436c4e86ee7ef076b9d863d.

### 2026-12-27: Win32 typed array-growth pointers

* C90940 replaces 21 signed allocator-pointer calls plus six sibling
  calls in eight object files. Checked PC growth branches and element
  strides: monitor records 36/4/8/12, debug buffer 1 (router +14,
  not heap +10), inspect 8, spring list 4, MOPP pairs 8, indices 4,
  cached shapes 108, viewer pointers 4, registry 8, job pointers 4.
  Keep both E08320 views' argument order. Do not count the uncalled
  S00e0e4e0_push as E0D056; the node ctor owns that PC call.
* Compared all 27 changed COFF calls: identical code bytes, call
  offsets and other relocations. Native allocator smoke, dynamics and
  standalone Gamebryo 0/0 passed. No Bethesda members changed.
* hkraygrow27a -> hksigned27a (8 units, 3020 inputs): 119648 ->
  119645 unresolved (-3, none added), same 563 duplicate names,
  1431 startup stops / 7180 reached. No image. Next: E108B0 debug
  buffer constructor and 3 monitor variants.
  Link log SHA256: 14155cba33ac74640e36b949f369f4b61737cced3ac02613574e8c468244717d.

### 2026-12-27: Win32 Havok statistics indentation

* E0EF06 calls E108B0, a 12-byte buffer on the debug allocator.
  Reserve 64 bytes, append NUL, and release owned storage at the
  common E0F2B0 exit. All three generated E0EEF0 writers now use
  the same constructor and each has ten typed CC0410 print calls.
* Od/O2 Win32 text tests passed: real writer with 33 nested timers,
  64 -> 128 byte growth, matched ends and early unknown-tag cleanup.
  Dynamics checks passed, standalone Gamebryo 0/0. No Bethesda
  library members changed.
* hksigned27a -> hkindent27b (4 units, 3020 inputs): 119645 ->
  119644 unresolved (-1 constructor, none added), same 563 duplicate
  names, 1431 startup stops / 7180 reached. No image. Next: review
  remaining analyzer output calls against CC0410.
  Link log SHA256: e40d792b01c832fb3d2233800b496458f79a44b599f36f8d391a6761715b2c0f.

### 2026-12-27: Win32 Havok monitor aggregation and thread reports

* E0FEC0: both compiled report variants now call E0D000, E0D880,
  E0C8E0 and E0D0A0 three times each and E0D640 once, checked via
  COFF. Keep one provider of the shared summary routines in 1796.
  Replaced the 4-byte ext_init/merge/show/free paths with 88-byte
  nodes. The emitted stack array-base destructor does not free again.
* Verified PC child matching (CB0FA0 through E0CB80, no fallback),
  eight float/ushort pairs, options, partial traversal, PC format
  strings, CC01A0 one-byte write, CC01C0 text and CC0410 format calls.
  E0D880 assumes successful node allocation just like the original.
* Win32 Od/O2 text tests: duplicate names with distinct storage,
  nested matches, count wrap, source preservation, zero/scaled
  columns, padding, partial trees and CPU/SPU averages. Dynamics
  passed; 14 Gamebryo providers 0/0; no Bethesda members touched.
* hkindent27b -> hksummary27e (three analyzer variants, 3020 inputs):
  unresolved 119644 -> 119626 (-18), duplicates 563 -> 553 (-10),
  no additions. Unchanged startup 1431 / 7180 reached. No image.
  This supersedes intermediate hksummary27c; do not add its delta.
  Next: E0D280 and its reduction/merge helpers. The complete E0FEC0
  report is not runnable yet; these tests exercise its components.
  Link log SHA256: 7265ef233705b4b6abac844c0c2e9b00f5b05c3165bb1d736003b41da89304d5.

### 2026-12-27: Win32 Havok thread tree merging

* E10348 -> E0D280 -> E0C700/E0D180. Only the merge phase
  clamps destination > 6 to 6. Preserve reduction of the requested
  column first. E0D1E0 supplies the parent in EDI to E0C690, not
  a global. No PC or source caller of the synthetic two-arg wrapper.
  Use one implementation and the heap-backed E0D000 node ctor.
* Both report variants have one COFF reference each to mergeTrees.
  Od/O2: duplicate-name hint selection, absent nodes, nested children,
  separate source/destination, smoothing, column 7 and release passed.
  Dynamics and 14-provider Gamebryo 0/0 passed. No Bethesda changes.
* hksummary27e -> hkmerge27a (3 analyzer units, 3020 inputs):
  119626 -> 119622 unresolved (-4), 553 -> 549 duplicate names (-4).
  No additions. Startup unchanged 1431 / 7180 reached. No image.
  Next: verify E0FC50 per-type report and E0BFE0 row writer.
  Link log SHA256: db17e5f8f30ee9eb8e9ce766e5ce1f5a728997b293c5ea855fc42ca31396189a.

### 2026-12-27: Win32 Havok per-type reports

* E10396 / E10507 -> E0FC50: two calls in each full analyzer object.
  One native implementation replaces both sets of report declarations
  and the artificial reportCaller. E0F880 uses FnvHkStringMap, borrowed
  names, 0x70 debug totals, 0x58 rows; temporary pointer storage.
  E0BFE0 prints parent/total/children; E10930 releases even filtered rows.
* E10760 keeps middle-pivot tie order. Use separate E10740 float +4
  and D0B5D0 unsigned +D4 comparisons for report and D0B630 entities.
* Win32 Od/O2 tests passed: hash collision, duplicate names, unsigned
  count wrap, percentages, strict cutoff, allocator balance, sort ties
  and high-bit IDs. COFF checked both sorts and both report callers.
  Dynamics and standalone Gamebryo 14 providers 0/0 passed. No
  Bethesda library members changed. E0FEC0 outer writer still open.
* hkmerge27a -> hktype27a (1796-8, 2328, 2862; 3020 link inputs):
  119622 -> 119594 unresolved (-28), 549 -> 545 duplicates (-4),
  none added. Startup unchanged 1431 / 7180 reached. No image.
  Link log SHA256: 73f1b3c479a21911a7405b6d8def3f599fd10e950eb7c5695f7b34dae8c586a1.

### 2026-12-27: Win32 Havok timer details

* E10630 now calls one seven-argument E0FEC0 writer. Share the typed
  timer tree, stream formatter, router, array growth and cleanup paths.
  COFF confirms 28 formatter references (the PC thread/SPU captions
  share a final call at E105BD), two per-type calls and one merge.
* MSVC Win32 Od/O2 passed: header, missing-key fallback, ASCII chart,
  individual and combined CPU/SPU reports, stack restoration and
  input preservation. Dynamics and standalone Gamebryo (14 providers,
  0 unresolved / 0 duplicate) passed. No Bethesda library members changed.
* hktype27a -> hkdetails27a (1796-8; 3020 link inputs): 119594 ->
  119590 unresolved (-4), 545 -> 543 duplicates (-2), none added.
  Startup unchanged 1431 / 7180 reached. No image. Next: E0EE00
  multiple-frame tree construction and E0E630 record parsing.
  Link log SHA256: c2b6af42f4c27584c50fdab0d3382fadb501a52890ba004bfc91a42e7a840f77.

### 2026-12-27: Win32 monitor frame capture through text output

* E0C320 initializes 36-byte frame metadata; E0CE00 captures into the
  stream. E10630 and E0F5E0 share E0EE00 (independent 0x58 frame
  roots under "/") and the E0E630 parser. Keep two 16-record local
  stacks, name-only reuse at E0D100 and unsigned E0C5E0 differences.
  PC tag F rechecks the cursor without advancing; preserved, not run.
* COFF: seven node requests, both multi-frame callers, E0E470 TGA
  dispatch, cdecl trees, capture ret 10h and both reports ret 8.
  Od/O2 passed capture through text, capacity refusal, two threads,
  18-deep spills and mismatch release, repeated names, timer wrap,
  disabled channels, lists, object events, metrics and directories.
  TGA output not exercised. Next: E0F800 / E0F710 analyzer lifecycle.
* hkdetails27a -> hkframes27a (1796-8, 3020 inputs): 119590 ->
  119580 unresolved (-10), 543 -> 536 duplicates (-7), none added.
  Startup unchanged 1431 / 7180 reached. No game image. Dynamics and
  Gamebryo 14 providers 0/0 passed. No Bethesda library member changed.
  Link log SHA256: a01ef4839da823beb59fadba39b76831699e64dc351463709047902041ceffcb.

### 2026-12-27: Win32 monitor constructor and reset

* E0F800 reserves the stream on debug (+14), sets "Physics" and
  restores the PC initial frame time (010EAA58 and 011BDD84 both
  16666.6f). All three timer-limit variants use one writable value.
  E0F710 uses heap (+10) for 12-byte thread arrays and owned 36-byte
  frames. E0CCF0 resets counts without dropping capacity. COFF verifies
  one provider and x86 stack cleanup 0Ch / 8 / 0 respectively.
* Od/O2 tests exercised construction through capture and output with
  separate allocators; reset, grow, shrink, borrowed frame preservation.
  No in-game execution. TGA texture generation E0E0C0 remains separate.
* hkframes27a -> hklife27a (1796-8, 3020 inputs): 119580 -> 119573
  unresolved (-7), 536 -> 533 duplicates (-3), none added. Startup
  unchanged 1431 / 7180 reached. Gamebryo 14 providers 0/0 and dynamics
  passed. No Bethesda library members changed. No game image.
  Next: check the outstanding NiObject::PostLinkObject signature and
  NiAVObject update callers on the startup frontier.
  Link log SHA256: 5fffd6ea640e05e3879e5499bdfaca9b3d4e2b6d1132129922ef85c7efa62048.

### 2026-12-27: Win32 NiStream signatures and scene post-link

* hklife27a -> nistream27a: normalize standalone forward declarations
  to match struct NiStream in native Win32 inputs. Rebuilt 75 objects;
  instruction bytes unchanged. 60 missing names reach compiled providers,
  20 redundant spellings collapse into existing unresolved dependencies.
  Another 32 change spelling only (identical counts and affected files).
  Link log SHA256: a4a1d27de449e8f9508f031256b776c7595d9b3cc5beb07a6c5ea25ee5069fc5.
* nipost27a: PC scene graph slot 27 is 00A5C6A0, not the empty
  NiObject hook 00A89AF0. Restore the NiObjectNET override, replace
  legacy borrowed links with counted entries, and drop the exact
  NiVertWeightsExtraData type (RTTI 011F5B78, initializer 00FB6010).
  Rebuilt 148 game objects + 5 support objects referencing the base.
  59 vtable entries across 51 types changed to NiObjectNET; base
  and string extra data retain NiObject. No diagnostic set/count change
  versus nistream27a. Old NIF parsing below 0500000B remains unsupported;
  the test supplies the legacy chain at post-link, not an old file.
* Win32 /Od and /O2 scene/Tile, ownership, sky and combat passed; zero
  net live objects. /Od sky fixture needed the same NiRefObject increment
  used by watershader.cpp. Renderer-only probe still aborts on unsupported
  NIF calls; D3D9/9Ex target, texture and buffer checks passed. Blend
  stream checks passed on the tag change. No game launch or scene render.
* Strict link, 3020 inputs including reused objects, LNK1120: 119573 ->
  119493 unresolved, 533 duplicate names unchanged, 1431 -> 1426 startup
  unresolved (7180 sections, depth 6), 16 startup duplicates unchanged.
  Four NiNode stream methods and NiObject post-link left the trace and
  full unresolved set. Board requires exact reviewed removals, not just
  demotions out of the trace. Five negative publishing checks passed.
* Re-archived the actual strict inputs for both endpoints (excludes
  declaration-only shader companion). 255 BS combinations duplicate-free,
  eight-way 5623 -> 5619. With 14 base providers 5516 -> 5512, no
  duplicates. Base alone 0/0. Other probes see corrected stream tags
  and the scene override; the latter is supplied by fnv_native_scene_stream
  outside these archives. Next: NiAVObject startup update paths.
  Link log SHA256: 15c78eec8badc9200f402e9fd5c7199b899d9cf029f2a8cfca25920199bb8d94.

### 2026-12-27: Win32 normal and selective scene updates

* PC 00A59C60 calls downward slot 41 and 00A59C90 calls selected slot
  42. Both pass zero flags, read the parent at +18 after the pass,
  and call parent slot 63 when present. Native objects confirm A4/A8
  then FC and ret 4. The 43 previously bound calls needed regular
  traversal too. Kept the original matching recipes independent.
* Rebuilt 64 game objects plus native scene support. COFF retained
  all 163 typed call sites. Now 170 normal and four selected calls:
  005602C8, 005642A2 and both builds of tree 0066A5D1 use selected.
  Cell 0045383A and screen elements 0086E3BB use normal. The VC9
  stand-ins for other receivers (e.g. NiAVObjV) remain separate.
* Win32 scene /Od and /O2 passed normal vs selected dispatch, original
  record, zero flags, changed parent, detachment and reference cleanup.
  255 strict member combinations: no additions or duplicates. Eight-way
  5619 -> 5616, with 14 base providers 5512 -> 5509; base alone 0/0.
* nipost27a -> nigr27a, 3020 inputs: 119493 -> 119472 unresolved (-21),
  no additions, duplicates identical (533). Depth six 1426 -> 1421,
  no additions, 7180 sections. LNK1120, no game image. Next: NiNode
  upward dispatch and NiAVObject material flags on the startup path.
  Link log SHA256: 5848b174e85c53dfd3643510acf162920131f25ad7f7d2728ff7070f88798108.

### 2026-12-27: Win32 upward scene bounds and base material/effect slots

* PC 00A5DB30 snapshots the parent at +18 before dispatching bounds
  (+BC), then uses the saved parent for +FC. BSMultiBoundNode C3A5E0
  enters this routine directly before its own bounds dispatch. PC
  NiAVObject, NiNode, NiGeometry and NiTriShape tables point slots
  37, 38 and 45 at 00A89AF0 (ret 4); all three base bodies match.
* Removed four Win32 test substitutes. Scene /Od and /O2 passed parent
  capture across reparenting, state preservation and lifetime checks.
  Rebuilt native scene support only; archive inputs unchanged.
* nigr27a -> niup27a, 3020 inputs: 119472 -> 119468 unresolved (-4,
  88 mentions), none added, duplicates identical (533). Depth six
  1421 -> 1417, none added, 7180 sections. LNK1120, no game image.
  Next: check property propagation and downward scene passes.
  Link log SHA256: 35bac024c1ceb9dd7c8797bc98a0111ce1d64b2da6e24627b8004df7b6f3a40e.

### 2026-12-27: Win32 scene bounds and switch-node fallback

* PC 00A7F3F0 tests squared containment, then adjusts center only
  above 011AB3C0 (1e-6f). 00A5E2D0 seeds from the first nonzero
  child then merges the rest; no eligible child leaves it untouched.
  Win32 uses NiBound and NiNode rather than duplicate Sphere / Node2
  recipes. Kept matching source and x64 behavior separate.
* PC switch 00A93FED and transfer 00C5FA6D call the base directly.
  Four switch paths load the same 011F4288 bound, including +C radius.
  COFF retains morph, particle, LOD, node, and staged merge references
  with the typed method, including both calls from 00C39D50.
* Rebuilt eight units plus scene support, outside the base archives.
  Scene /Od and /O2 passed both containment directions, self-merge,
  below/at/above cutoff, sparse children, flag gate, no valid children,
  merged xyz/radius and cleanup. niup27a -> nibnd27a (3020 objects):
  119468 -> 119457 unresolved (-11; 16 mentions), none added, duplicates
  identical (533). Depth six identical (1417, 7180 sections). LNK1120,
  no game image. Next: verify remaining 011F4288 views by receiver.
  Link log SHA256: f17a1d225c737b70793c76c30c4c5d75349653f4046bdcc6ebd91275ac44aa9f.

### 2026-12-27: Win32 shared world-bound fallback across 15 objects

* Verified PC 0043D450 and inlined loads of the address 011F4288 (not
  an indirect pointer) when the scene object's +20 is empty. Fixed the
  extra LineColorA (E70C1A) and distance (C6D6B0) views as well. Preserve
  pointer identity for renderer/shader passes including E71220, E712EB,
  E71347, BD4BBD and C0440B. Copy four words for local value records;
  B641EA only needs center.z. Matching VC9 and x64 recipes unchanged.
* All 15 rebuilt Win32 objects reference the class NiBound global, no
  legacy fallbacks. Outside the Bethesda and independent base archives.
  python tools/test_scene_bounds.py /Od and /O2 passed shared and local
  pointer identity, nonzero/live fallback, distance clamp, ray and null
  owner checks. nibnd27a -> nidef27a: 3020 objects, 119457 -> 119440
  unresolved (-17, 18 mentions), no additions, 533 duplicates unchanged.
  Depth six unchanged (1417 in 7180 sections). LNK1120, no game image.
  Next: NiAVObject bound getter and NiBound center/radius consumers.
  Link log SHA256: c67aed85b0f2e9b25162e2ff2a1db6036ffece86057b970b55ae1bec42ae8b07.

### 2026-12-27: Win32 scene bound, center and radius accessors

* Matched all 68 COFF caller references across 25 units to their
  address records and enclosing PC functions: 26 at 0043D450, 10 at
  006815C0 and 32 at 0084D030. Other receiver classes remain separate.
  Native Win32 scene support reads +20 or the address of 011F4288;
  center returns ECX in EAX; radius uses fld [ecx+0C]. No allocations.
* Scene /Od and /O2 passed real NiNode with absent/attached/detached
  bounds, exact reference identity, live center, positive/negative/zero
  radius and cleanup. Only the scene support object changed; archive
  members unchanged. nidef27a -> niget27a: 3020 objects, 119440 ->
  119432 unresolved (-8, 37 mentions), no new names, duplicates
  identical (533). Depth six unchanged (1417, 7180 sections).
  LNK1120, no game image. Next: private cell and geometry getter views.
  Link log SHA256: 35c939ef0824d9ae5ad7516786ca53cb8c43511ec1e561a8058f108e3476218c.

### 2026-12-27: Win32 world-bound reads in combat, menus and cells

* 0043D450 borrows the attached NiBound or the shared default. Retained
  five typed NiNode caller references; 30 calls on local scene views now
  share the native getter. 0087CE50 calls 0043D450 then 0084D030, used
  by task, actor and visual code. Love Tester calls the existing game
  buffer copy at 00796324 and 0079633C with five-byte destinations.
* Rejected niread27a: the early header import prevented cell inline
  NiPointer definitions. Guarded include order, rebuilt unit 1060, and
  verified unchanged smart-pointer and reference-count call totals.
  Scene /Od and /O2, buffer checks and standalone Gamebryo probe passed.
  No base or Bethesda archive members changed. 17 replacement objects
  in the 3020-object niget27a -> niread27b strict link: 119432 -> 119395
  unresolved (-37, 43 mentions), none added; identical 533 duplicates
  and depth-six set (1417 in 7180 sections). LNK1120, no executable.
  Next: confirm remaining actor/decal receiver types before changing calls.
  Link log SHA256: d1b3ff2ccde7a7958297769fc1d8267d881c68c03ac48bb44d60bbaa433a723f.

### 2026-12-27: Win32 actor, player and decal bounds

* PC 008B5C75, 008B6758, 008BCFA2 and 00964499 copy the whole sphere;
  008BDCC5 uses only xyz. Matched both AddDecal copies (004A13A1,
  004A14FB) in the generator's renamed DecalAdd helper. Player head
  fallback uses 32; auto-aim's zero-radius spread uses 16. Verified all
  seven 00965620 reads in COFF, retaining two const and three mutable
  vector subtraction calls, plus the void-pointer call at 0095486C.
* Scene /Od and /O2 passed borrowed vs copied center, neighbor guard,
  actor and decal snapshot lifetime after detach, and cleanup checks.
  Four units rebuilt, no archive members changed. niread27b -> niaim27a
  (3020 objects) 119395 -> 119369 unresolved (-26, 27 mentions), none
  added or increased. Same 533 duplicates, 1417 depth-six unresolved
  in 7180 sections. LNK1120, no executable. Next: reference, terrain,
  magic and other remaining 0043D450 data consumers.
  Link log SHA256: 9b3d3575dae15c166f715ca3cf35a9e88ce8fe638c22db173c3a00233fca5271.

### 2026-12-27: Win32 reference, magic and terrain sphere reads

* 009608DC, 0081D020, 005A2738, 00558108, 0056B9DB and 0057C081 use
  center coordinates, including the mouse spring's misleading Get3D.
  00577594, 0057D81E, 00476550, 0088FFF2 copy four words; 0095E101
  instead borrows center and radius. Checked nine COFF files for
  original smart pointer, subtraction and default constructor calls.
  Used the scene helpers tested at /Od and /O2. Base 14-provider
  probe clean; no archive members altered. Remaining mapped unresolved
  0043D450 call: BSFadeNodeCuller 00BC2B58.
* niaim27a -> niref27a (3020 objects): 119369 -> 119346 unresolved
  (-23, 24 mentions), no new names or increases. Same 533 duplicates
  and 1417 depth-six names in 7180 sections. LNK1120, no executable.
  Link log SHA256: 084d325fb09b3df242ac9170dc2e79d9cf4e5bd59f5a9edd08866c556db6eb1a.

### 2026-12-27: Win32 BSFadeNodeCuller scene lookup

* PC 00BC2B58: read the target's +20 bound or shared 011F4288 before
  testing each of six planes. Compiled target getter slot +10, flags
  +30 and both masks verified. Win32 test_scene_bounds.py /Od and /O2
  passed no target, shared vs local bound, all six equal/inside cases,
  live center change and unrelated bits. Test-only source fixture.
* Re-archived eight modules from strict response members before and
  after replacing unit 117. All 255 combinations duplicate-free; every
  BSShader combination lost exactly the one expected name, no other
  changes. Eight-way 5616 -> 5615, plus 14 base providers 5509 -> 5508.
  Gamebryo base standalone clean. niref27a -> nicull27a (3020 objects):
  119346 -> 119345 unresolved, only SpawnedObject::GetBoundingVolume
  removed. No remaining mapped 0043D450 unresolved entries. Identical
  533 duplicates and 1417 depth-six names in 7180 sections. LNK1120,
  no game image. Next: verified NiAVObject world and local accessors.
  Link log SHA256: 4b81a4580bb4057761b0f10d281b6523199c3d900a55cd1a8096ee93e22420d2.

### 2026-12-27: Win32 NiAVObject transform accessors

* 52 typed COFF references: 25 world translation (0045BB80), 14 world
  transform (00461130), 12 local matrix (006A9540) and one VATS light
  xyz write (004F00E0). Checked enclosing PC calls including the other
  views in 00874C10 and 00524DB0, which stay separate. All six public
  additions match the queued methods; no lost definitions. Getter LEAs
  at +8C, +68 and +34. Setter writes 12 bytes at +8C then ret 4.
* Win32 scene /Od and /O2 verified live references, independent world
  and local values, source-independent xyz copy, preserved scale, matrix
  and flags, cleanup. Scene support only; no archive changes. Strict
  nicull27a -> nixform27a (3020 objects) 119345 -> 119339 (-6, 26
  mentions), no additions. Same 533 duplicates, 1417 depth-six names
  in 7180 sections. LNK1120, no game image. Next: private translation
  readers and the NiPoint3 zero-vector storage at 011F426C.
  Link log SHA256: 3b526a538454a1569f2a130c542d9c3c1d3f19a71730b6c6f985d87268dfd6b5.

### 2026-12-27: Win32 zero vector and sphere initialization

* 011F426C/70/74 are the three words of the existing NiPoint3::ZERO.
  Keep the point address at 0086D381, and copy all three words in the
  inventory, cell, scene, particle and collision records. Ten rebuilt
  units. PC EA7746, E9C81D, E9DB80 and E9DC7D use EAB8A0: ECX result,
  ret 8, table/center/radius at +0/+4/+16. Two local names for the
  010F1854 table consolidated; the real table is still unresolved.
* Win32 test_point_zero, test_scene_bounds and test_havok_position
  passed /Od and /O2. Guard bytes, signed zero, nonzero centers and
  returned storage tested with a test-only table marker. No archive
  changes. Standalone Gamebryo 14 providers: 0 unresolved, 0 duplicates.
* Strict nixform27a -> nizero27a (3020 objects) 119339 -> 119325
  (-14, 27 mentions), no additions or increased counts, identical 533
  duplicates. Depth-six 1417 -> 1414 in 7180 sections: zeroPoint,
  integer _NiPoint3_ZERO and Obj::InitFromParams removed. LNK1120,
  no game image. Next: remaining typed zero-point readers.
  Link log SHA256: b64cb649df7c337f79b9b4594ae47d4d27e798c44ee71f7bf9be098e5705670c.

### 2026-12-27: Win32 const NiPoint3 readers

* 34 units, 46 functions and 175 COFF references to 23 const spellings
  of 011F426C now use the definition in 1478-nipoint3. Checked PC uses
  including 006A92E0 (flee), 00E750E0 (local transform), 00BC39F0
  (three points) and 00439090 -> 004390C0 (read-only xyz compare).
  Preserve distinct mutable declarations and other record types.
* All 6822 code sections retain their instruction bytes. Same external
  definitions; compared relocation targets accounting for corrected point
  references, generated names and literal contents. Three diagnostic
  include paths changed build directories. Pathing LOS passed three
  cycles, 2049 handles and zero live objects. Scene and point tests
  passed /Od and /O2. Unchanged archives, standalone Gamebryo 0/0.
* Strict nizero27a -> nizread27a: 3020 objects, 119325 -> 119302
  (-23, 41 mentions), no additions, identical duplicate set (533) and
  startup set (1414, 7180 sections). LNK1120, no game image. Next:
  inspect non-const declarations independently before sharing storage.
  Link log SHA256: 7932090030a200a3bfbc7e6072cae8ff3869598c99f2bbcb7789b9bee7f208df.

### 2026-12-27: Win32 zero-point copies and linked door position

* Ten units, 19 functions, 79 relocations. PC sun normals and position
  (00640810, 00641830), save position fallbacks (008591B0, 0085A520),
  combat, lighting, collision and six scoped TESObjectREFR reads use
  NiPoint3::ZERO. Door position 00568FA0 borrows the fallback; leave
  00569000's void* and unverified physics inputs separate.
* 2595 code sections identical after relocation target normalization;
  2990 external definitions retained. Isolated Win32 door body tested
  with data records for three missing-link branches and a live target
  (address identity). Point, scene and mobile tests passed /Od and /O2.
  No archive changes. Standalone Gamebryo still links 14 providers 0/0.
* Strict nizread27a -> nizcopy27a, 3020 objects: 119302 -> 119284
  (-18, 19 mentions); no additions or duplicate changes (533). Same
  1414 startup names in 7180 sections. LNK1120, no image. Next: trace
  the remaining mixed-type zero point users and door rotation consumers.
  Link log SHA256: 5279390b1b0dd29702771716aeeb06ae55b457e144fc4c3c52b85023100f4816.

### 2026-12-27: Win32 door teleport data and linked-door getters

* PC 00568E50 -> 005D43C0 (+44) -> 00418460 (type 2B, pointer
  at +C). Distinct from 004182E0 (type 68, inline data at +C).
  Reused the 32-byte teleport record. 00568FA0 and 00569000 borrow
  position +4 and rotation +10 from the linked door, with ZERO as the
  missing-data fallback. 00575CA0 chooses cell/world or the persistent
  world only. Preserved all 11 teleport reads in 006F36D0.
* 14 Win32 objects, including 0368 (not the omitted 0369 LowProcess
  variant). Verified call targets, type byte, offsets and ret conventions.
  test_point_zero /Od and /O2 used isolated records with production lookup
  bodies for both extra types, missing links, target identity and spaces.
  Mobile tests /Od and /O2 passed; pathing LOS passed three cycles.
* Rebuilt BSSystem; 255 Bethesda combinations duplicate-free. Only
  BSSystem groups changed one dependency from GetExtraRadioData to
  GetTeleport on ExtraDataList, provided by 0722 in the full link.
  Same 5615 eight-library and 5508 with Gamebryo. Standalone 14 providers
  0/0. Strict nizcopy27a -> ndoor27b (3020 objects): 119284 -> 119262
  (-22, 30 mentions), no additions, identical 533 duplicates and 1414
  startup blockers in 7180 sections. LNK1120, no image. Next: remaining
  position consumers, including two misgrouped calls in 0091F6C0.
  AddTeleport allocation and setter still need separate work.
  Link log SHA256: 5e7f797f0d143c6ad2d13ea58e26f6712a74c15a18feab5397a0a79142c95783.

### 2026-12-27: Win32 linked-door destination consumers

* Verified the other 19 PC calls to 00568FA0 in ten routines: HighProcess
  7, MiddleHighProcess 6, PathBuilder 3, script 1 and staged path 2.
  With the prior four sites this accounts for 23 direct retail reads.
  Six generated objects including the alternate activation unit now
  have 21 direct relocations to the borrowed point getter (19 + 2).
* 0091F6C0 subtracts the actor position with 00439EF0 then measures
  with 00457990. The other branch passes actor, 12-byte point by value,
  cell and world through slot +824. Checked compiled argument setup.
  006CC560 calls the existing SetLocationSimple. Kept private point
  layouts separate; checked the three staged map memset calls did not
  change linkage. Win32 point/door and mobile tests /Od and /O2 passed;
  pathing LOS passed 3 cycles, 2049 handles, zero live objects.
* No Bethesda or Gamebryo archive members changed. Standalone 14 providers
  still 0/0. Strict ndoor27b -> ndooruse27d, 3020 objects, 119262 -> 119244
  (-18, 22 mentions), none added, identical 533 duplicates and 1414
  startup blockers in 7180 sections. LNK1120, no game image. Next check
  the remaining departure-record consumers and AddTeleport separately.
  Link log SHA256: 8d1364712aeec1191126f8e8013da8f9b528d8b083332ca370406dbffceb8656.

### 2026-12-27: Win32 departure records and map labels

* 006C94C0 and 006D4F70 copy position at +4 of the departure record.
  008DDDF0 follows the +0 reference and reads the destination record
  twice; retained the original guard and the two distinct reads.
  Shared the 00568E50 lookup for processes, map waypoints, low path,
  lock and unlock. Only owner operations set access at 0043A210, first
  the linked cell then the source, checking ownership separately.
* 0079D410 -> 0043A2E0 -> 00578870: interior full name, exterior
  position (slot +1F4) passed by value to world +138, or empty string
  (01011584). Verified compiled slots, point copy and ret 4. The existing
  TESFullName::GetFullName link dependency remains; the isolated test
  supplies the cell name and instruments the world slot, not a UI render.
* test_point_zero (including actual temporary public flag body) and
  test_mobile_position passed /Od and /O2; pathing LOS three cycles
  with zero live objects. 14-provider Gamebryo 0/0. No archive unit
  changed; added nonvirtual declarations only. Strict ndooruse27d ->
  ndoorread27b (8 replacements, 3020 objects): 119244 -> 119216
  (-28 names and mentions), no additions; same 533 duplicates and
  1414 startup blockers in 7180 sections. LNK1120, no image.
  Next: verify full-name storage separately; 00568E70 AddTeleport
  needs allocation, replacement ownership and change notifications.
  Link log SHA256: 455c33588eb25e7abf8ea42033c8e07c6aef324f5b2e66a365c6d08fb0635aa7.

### 2026-12-27: Win32 TESFullName and component interface

* PC 00408DA0 borrows the text at +4, else the empty literal at
  01011584. 100 relocations in 38 strict objects, including 007D3470
  and 00578870. Static 00482720 cross-casts TESForm to TESFullName
  (15 calls in 7 objects); retained the free-function spelling too.
  The two getters and 0048CEE0 matched PC instructions after masking
  COFF relocations. Do not apply this to unrelated FNStub types.
* Constructor 00402D00 installs 01011D54: 0048CE80 Set(null,0),
  00483710 empty Free (not destruction), 004870F0 copy, 00487140
  compare. Checked slot order, RTTI, call targets and stack cleanup.
  00487050 uses the existing const setter. Length calls at 0075D0E3
  and 0057964C use the component rather than a model.
* test_full_name /Od and /O2: isolated polymorphic form and CRT
  boundaries, real string storage and component bodies. Verified cross
  casts, borrowed storage, independent copy, comparison, both empty,
  init/free and 65536-byte length. test_point_zero passed both modes.
  No archive unit changed; standalone Gamebryo 14 providers 0/0.
* Strict ndoorread27b -> nfull27a (3 replacements, 3020 objects):
  119216 -> 119204 (-12, 271 mentions), none added, same 533 duplicates.
  Startup 1414 -> 1413 (only ?GetFullName@TESFullName@@QAEPADXZ at
  depth 6; 7180 sections). LNK1120, no image. Remaining: destructor,
  mutable setter callers, unrelated local FNStub declarations.
  Link log SHA256: 4cfaef51e9edc6a974cfc94800b3a6962d1d363f9759de37d67922da3669ba08.

### 2026-12-27: Win32 full-name destruction and cell load

* 47 objects, 90 destructor references (43 destructors and 47 exception
  cleanup calls). All 34 directly mapped sites reach 00591300, which
  destroys the +4 BSStringT at 004037D0. Default destruction emits
  the MSVC table write and one member destructor call; not a byte match.
  00555740 passes the stack buffer at cell +18 to const setter 00489100.
* test_full_name /Od and /O2 counted one array release on scope exit
  and one on throwing construction. No release from the Free slot.
  Isolated harness only. Unchanged archives, 14-provider probe 0/0.
  Strict nfull27a -> nfull27b: 3020 objects, 119204 -> 119202 (-2,
  48 mentions), no new names, identical 533 duplicates, 1413 startup
  blockers / 7180 sections. LNK1120, no image. Next: signed result of
  00EC6DA0 beneath BSstrcmp and the remaining AddTeleport ownership path.
  Link log SHA256: 14fd5c0a920548d43f18999d8d94967bcd75dea75d72ebd5cf1da70f91ab8c26.

### 2026-12-27: Win32 signed comparison result under BSstrcmp

* 00EC6DA0 compares unsigned bytes, stops at NUL and returns exactly
  -1, 0 or 1. All ten references in seven objects match calls from
  the mapped PC routines. The native implementation walks by byte,
  not by aligned words like the PC CRT. No wider string layout changes.
* test_full_name exercises the generated BSstrcmp wrapper and real
  helper, all 65,536 byte pairs at four offsets, including NUL with
  different suffixes, /Od and /O2. Unchanged archives, 14-provider
  Gamebryo link 0/0. Strict nfull27b -> ncmp27a: 3020 objects, one
  replacement, 119202 -> 119201 (-1, 7 mentions), no additions.
  Same 533 duplicates, 1413 startup blockers / 7180 sections.
  LNK1120, no image. Next: verify the type 2B door record lifetime.
  Link log SHA256: 7e50be6a958991809b28262e56f7c7aa0fc8e830e3c9c696d2ca60f897a887e7.

### 2026-12-27: Win32 random teleport pairs and marker reads

* 00519810 checks existing type 2B records at 00519891/A1 before
  attempting either allocation. Preserve separate allocation calls.
  00537E90, 006F4ED0 and 0043A280 store the linked reference and two
  12-byte points at +0/+4/+10h. Use the shared record and the +24h
  angle reference from 00430830 for the four rotation reads.
* 0051992D, 00519A18 and 0055BAC6 -> 00569B20 -> 0041E220:
  borrow type 3B's marker pointer, not type 2B's teleport data.
  Generated assertions check 10h size and +Ch member offset.
* test_point_zero /Od and /O2: paired links, marker on either side,
  no overwrite of existing links, failure of second allocation,
  automatic and regular distances, unchanged flags and list links.
  Uses real generated pair and marker routines with isolated allocation,
  direction, form and setting fixtures; no in-game activation claim.
* Strict ncmp27a -> b -> c: 3020 objects, 119201 -> 119195 -> 119191
  (-10 names and mentions), none added. Same 533 duplicates, 1413
  startup blockers / 7180 sections. No archive changes, 14-provider
  link 0/0. LNK1120, no image. Next: 00572500 needs normalization at
  004A0C10 and Z rotation; 00568E70 allocation remains separate.
  Link log SHA256: cbdea5b997b262c1681484c7940badd3b740e7511b52fe7f36190ecf65ba70d3.

### 2026-12-27: Win32 NiPoint3 normalization and square root

* 004A0C10 is the void normalization routine. 23 calls in 14 objects,
  including two in SetFromSphere inlined in PC 00EB3D90. Bind the
  particle variant's body to NiPoint3 and call const ComputeMagnitude
  (00457990). 01017CF8 is 3EB0C6F7A0000000; the compiled cutoff agrees.
  Modern SSE arithmetic need not reproduce x87 intermediate precision.
* 0671 and 2634 both emitted the same 24 bytes for 004579E0 with the
  same 004019B0 relocation. Keep the standalone body in 2634.
  test_point_zero /Od and /O2 used native square root through the
  generated CRT wrappers: exact cutoff, adjacent floats, NaN, signs
  and bounds passed. 14-provider probe 0/0; no archive changes.
* Strict ncmp27c -> d: 3020 objects, 119191 -> 119190 (-1 name,
  -14 Unitize mentions and one fewer reference to the unresolved
  mutable threshold), 533 -> 532 duplicates, no new names. Same 1413
  startup blockers / 7180 sections. LNK1120, no image. Next: route
  00572500 through the validated direction calculation and test yaw.
  Link log SHA256: 1f562b754dd9655c732b8fc5da8f17e114e13e6cda62f2869eaf2efa81ce9bfd.

### 2026-12-27: Win32 reference yaw and Gamebryo matrix providers

* 00572500 is a TESObjectREFR direction query, not a TESRecipe data
  read. Confirmed calls at 00519978, 00519A63 and 008E18E3: this in
  ECX, angle pushed before the hidden output, three DWORD stores, EAX
  returns that buffer and ret 8. Use heading + angle, WrapAngle, rotate
  +Y and Unitize. The follow caller still scales the result by 250.
* Keep 004A0C90 in tesnpc and 004B4500 in globalfunc. PC 00A485E0
  inlines the same Z rotation rows. All four old matrix/point bodies
  have the same 345 bytes and relocation at +332. test_point_zero
  /Od and /O2 compared all 36 bytes for 1025 roll angles, checked
  quarter turns, wrap and paired door placement using the native
  direction routines. Allocation remains a fixture. Native trig is
  not a bit-exact x87 claim. Mobile position passed both modes; LOS
  passed 3 cycles, 2049 handles and no live objects. Base probe 0/0.
* Strict ncmp27d -> e -> f (3020 objects; 6 then 1 replacements):
  119190 -> 119186 (-4 names, -5 mentions), 532 -> 530 duplicates,
  none added. Same 1413 startup blockers / 7180 sections. LNK1120.
  Next: inspect 00565580 list iteration and 0056861F heading; they
  share the +24h getter but not its type. Allocation remains open.
  Link log SHA256: 45ccbe2d5cd19b1d8344088a33031fd7fa20a941fc5fed59c9527d73a45570b2.

### 2026-12-27: Win32 scene controller presence and reference angles

* PC 004A849F and 0054920C both call 00565580. Check the object's
  controller, then attached properties even if updates are disabled,
  then IsSceneNode (+0C) and the snapshot of child slots (+A6).
  00430830 yields a property list here, but the reference angles in
  0056861F; neither use is TESRecipe data. Checked the compiled loads,
  recursion, method slot and caller relocations in 679/1060/1083.
* Rebuilt eight Win32 libraries (246 entries); 255 combinations with
  no duplicates, 5615 unresolved in the eight alone. Gamebryo base 0/0.
  test_menu passed default and /O2: real sparse nodes, null list entry,
  controller presence tokens only, and stable reference counts.
* Strict ncmp27f -> g, 3020 objects: 119186 -> 119180 (-6), no additions,
  unchanged 530 duplicates and 1413 startup blockers / 7180 sections.
  LNK1120 remains. Next: distinguish live slot count and occupied count
  during add-on walks; verify controller phase updates separately.
  Link log SHA256: 229ef300dd50c0a35d7d561c59394cb0f4a19de9569d228eec2ccf5afd6aa793.

### 2026-12-27: Win32 sparse add-on and sound traversal

* 00577E20 (twice), 00578060, 00578170, 00578250, 00578300 and
  00578400 reread 0043B480 and borrow the child via 0043B4A0. Only
  the two add-on prechecks use 00453470. Confirmed all eight pairs
  including the prior controller snapshot, both prechecks, and the
  +A6/+A0/+A8 fields in the rebuilt object. Sound checks +30 bit
  0x20000 per 00570EA0; the external playback call remains separate.
* Win32 test_menu default and /O2 passed on a vacant array and a
  single live child at index four. This tests traversal primitives,
  not add-on rendering or sound output. Base link still 0/0.
* Strict ncmp27g -> h: 1083 replaced among 3020, 119180 -> 119165
  (-15 names), no additions, 530 duplicates and 1413 startup names
  unchanged / 7180 sections. LNK1120. Next: 005784F0 phase chains.
  Link log SHA256: e9b25eb78d204956cb7fda430a1645f0477fc9a5a392dc951e886b68b242a7c7.

### 2026-12-27: Win32 add-on controller phases

* 0056B8B7, 00577FA7 and recursive 005785CC call 005784F0. Each
  object receives the supplied phase, not another random draw. Check
  the first property 5 via NiAVObject::GetProperty then visit all child
  slots. Verified +0C head, +30 next and +10 float write in the PC
  helpers and compiled code, plus all three caller relocations.
* test_menu default and /O2 passed using the actual property getter
  and the controller fixture: two-link chains, negative and >1 phases,
  sparse children, duplicate properties, untouched frequency, reference
  counts and cleanup. Not an in-game animation test. Base link 0/0.
* Strict ncmp27h -> i: 1083 replaced among 3020, 119165 -> 119157
  (-8), no additions, same 530 duplicates and 1413 startup names /
  7180 sections. LNK1120 remains. Next: 00569410 shade lookup,
  check flag index 29 and the recursive child fallback independently.
  Link log SHA256: 3fc7e2fa5bc0740ca894579ba1a0a4c11b6e4efb064a3cd93b2ab253199d1318.

### 2026-12-27: Win32 shader flag, emittance and decal walks

* 004A2020 reads +20h DWORDs by index, not a pass-array operation.
  Moved the native definition from the decal stand-in to BSShaderProperty
  in 142; retired the BSPPL redirect. PC lighting sites in B6F5C0,
  B67BE0 and B68880 have 11/6/9 calls (the first retains 13 source
  checks in our object). Shadow B9F533 uses index 12 and biped 4AF38A
  uses 10. No claim of byte-identical shader selection.
* 00569528 preserves both +1D0 calls, then 00569410 queries attached
  type 3 and flag 29, with a sparse child snapshot on failure. Decals
  at 0056A8D0 reread size, clear +18 per 0050F5A0 then dispatch +F8.
  Verified these fields/slots, reader +20, ret 4 and COFF references.
* test_scene_bounds /Od and /O2: 64x64 flags, sparse recursion and
  first hit in a fixture. test_menu passed both modes. All 246 module
  entries rebuilt; 128 of 255 combinations lost exactly three names,
  none added, no duplicates; eight alone 5615 -> 5612. Base link 0/0.
* Strict ncmp27i -> j: 129/139/142/629/694/1083 replaced among 3020,
  119157 -> 119150 (-7 names, -9 mentions), no additions. Same 530
  duplicates, 1413 startup names / 7180 sections. LNK1120. Next:
  separate unsigned NiShadeProperty_GetType and void* PropHelper
  references from differently typed overloads in the other callers.
  Link log SHA256: 2fd52169084fbb11e19fe846b67577b6739555ebd945cbf10d94d9182847cf36.

### 2026-12-27: Win32 shade type identity

* Share the declaration of the provider in 1400 with 424/426/440/480/728.
  All 11 PC calls to 00438220 feed 00A59D30, sometimes after obtaining the
  receiver. The getter in 1400 matches the original ten bytes exactly.
  The first review (k) selected the signed NiGeometry overload four times;
  discard it and keep unsigned overload selection in 424/426. Compared
  all 11 caller sections in j and l: identical bytes, same relocation sites
  and targets except for the intended getter names (compiler-generated
  string labels compared by contents). No new UI runtime claim.
* Strict ncmp27j -> l, six replacements among 3020: 119150 -> 119148
  (-2 names, -6 mentions), none added. Same 530 duplicates and 1413
  startup names / 7180 sections, base 0/0. No eight-library units touched.
  LNK1120. Next: check the receiver types that still hide NiAVObject's
  property lookup, including NiGeometry and the PropHelper variants.
  Link log SHA256: f3a157f256a940139619828e11bd8fa0464c322f365df88e4c491b10fd7f53dd.

### 2026-12-27: Win32 geometry property reads

* Verified 21 calls to 00A59D30 in the PC Pip-Boy, rendered and loading
  menus, sphere, terrain, clouds, stars, LOD water and biped shader paths.
  Select the inherited list lookup, not either hidden geometry overload.
  Compared all 11 COFF caller sections with l: equal instruction bytes,
  relocation sites and other targets (local strings by contents).
* Win32 test_menu passed default and /O2 with the actual list lookup:
  first matching shade, null head, absent material and unchanged ownership.
  Base link 0/0. No change to the eight library inputs.
* Strict ncmp27l -> m: 424/426/476/669/696/712/920/928/1139 replaced
  among 3020, 119148 -> 119146 (-2 names, -10 mentions), no additions,
  same 530 duplicates and 1413 startup names / 7180 sections. LNK1120.
  Next: PropHelper readers, keeping distinct return types separate.
  Link log SHA256: 6d862ab575f22954c342d00bd40845683898037a49b7405f435b29202fb11d99.

### 2026-12-27: Win32 private property readers

* Matched 20 PC calls to 00A59D30 in 17 routines. Use the shared
  NiAVObject search in tiles, grass, shader manager, actor, sky and
  menu opacity. Retain the discarded result at 00B5537A, the owning
  material temporary at 00B57C97 and all sky RTTI checks. Rejected
  n (early include changed NiPointer emission). In o all 17 caller
  sections match m in bytes and other relocation targets after local
  string comparison. The unrelated C++ symbol changes are gone.
* 246 Win32 entries rebuilt, 192 of 255 combinations improved, no
  additions or duplicates. Eight alone 5612 -> 5606. Gamebryo base
  0/0. test_menu default and /O2 passed including list lookup, sparse
  children, properties and controller cleanup. Not a rendering test.
* Strict ncmp27m -> o: 89/91/97/131/206/254/2663/2665/2680 of 3020
  replaced. 119146 -> 119139 (-7 names, -13 mentions); no additions,
  same 530 duplicates, 1413 startup names / 7180 sections. LNK1120.
  Next: signed 8..12 shader checks and repeated reads in 457 and 496.
  Link log SHA256: 804bb135b16cdb2f61e740502e46f31ba51e1ec698611dfd49cffd2ddf629e1c.

### 2026-12-27: Win32 Caravan and Slot Machine shader selection

* Matched 29 checks at 0073D850, 0074D190, 0074D730, 0074DF90,
  0074E220, 0074E6D0, 007C40B0 and 007C4D70. Preserve all four
  00A59D30 lookups on success, the two signed 00441110 reads at
  +1C, and the final borrowed result. The objects call the shared
  helper 15 and 14 times; its comparisons accept 8 through 12.
* test_scene_bounds passed /Od and /O2 with distinct successive
  pointers and 1/2/3/4 reads for early exits and success. No in-game
  rendering claim. Neither unit belongs to the eight libraries.
* Strict ncmp27o -> p: replaced 457 and 496 of 3020. 119139 ->
  119126 (-13 names, -14 mentions; another ShaderProperty user
  remains). No additions, same 530 duplicates, 1413 startup names /
  7180 sections. Gamebryo base 0/0. LNK1120. Next: typed property IDs.
  Link log SHA256: f5648733bc7526e8de1dfe721c2494279a282923e893dd4837d594c2847554f4.

### 2026-12-27: Win32 property IDs and attached-property consumers

* Match existing free providers 004AF350 (material 2), 00438220
  (shade 3), 005D9660 (stencil 4) and 0043B290 (Z-buffer 11).
  Correct scope and return types for material, shade and Z-buffer.
  Eight reads use NiAVObject::GetProperty instead of private
  declarations; preserve receiver evaluation and local return views.
  Water removal and its stencil caller remain separate for ownership
  review. No change to the 7-slot search range.
* 17 ID calls in 12 sections incl. two already-correct references:
  same bytes and relocation targets after mapping the audited names
  and local strings. test_scene_bounds passed /Od and /O2 using all
  four reconstructed definitions and their common declarations.
* Strict ncmp27p -> q: 476/708/709/738/803/949/951/1118/2639 of 3020
  replaced, outside the eight libraries. 119126 -> 119110 (-16 names,
  -17 mentions); no additions, unchanged 530 duplicates and 1413
  startup names / 7180 sections. Gamebryo base 0/0. LNK1120.
  Next: material writes and revision increments.
  Link log SHA256: 1a2a806b79fd89d217c1660c60f39d78a617c02e7b87c304fa8655474fad9212.

### 2026-12-27: Win32 Gamebryo material writes and revision tracking

* 31 alpha (0068C9F0), 13 emittance (004BC450) and three shine
  (00654700) calls across the rebuilt objects match PC counts. Include
  the decal's mislabeled shine call at 0068BF35. Face checks read +38
  via 009A9350, decal fade reads +3C via 00598040. RGB writes at +28
  do not change +34. All setters call 004BC480 with one stack word and
  increment the unsigned +44 revision even for an identical value.
* Strict ncmp27q -> r: 20/3020 replaced; 119110 -> 119084 (-26 names,
  -27 occurrences), no additions, same 530 duplicates. 1413 -> 1411
  startup names / 7182 sections: depth-four input emittance now defined;
  input integer consolidated into the still-missing 011A9B7C NiColor.
  Four of 26 names consolidate RGB spellings; 011F4998 also still open.
  LNK1120. Not evidence of a running game.
* 246 module entries rebuilt. Identical unresolved sets in all 255
  probes, zero duplicates. Gamebryo base 0/0. Win32 test_material
  (parent fixture, production setters and overlay declaration) passed
  /Od and /O2: repeated writes, RGB, negative zero, wrap, neighbors.
  Scene bounds and both menu tests passed. Next: color storage, then
  correct the unrelated Material constructor binding in 131 and 949.
  Link log SHA256: 114d1dfb004155ce3088f2e6ca6ffe26780d282a68d523010dc64c942ae25e12.

### 2026-12-27: Win32 static Gamebryo RGB defaults

* PC 011A9B7C contains three 1.0f values. 011F4998 lies in zero-fill;
  00F415D0 copies each of its three channels. Use the existing global
  NiColor names, replacing five local three-argument constructor copies
  with a single constexpr header definition. Rebuilt 1414 contains 12
  bytes in .data (3F800000 three times), 12 in .bss, no CRT initializer.
  Checked component fixups at 0/4/8 and the projectile address at 0.
* Strict ncmp27r -> s: 20/3020 replaced, 119084 -> 119070 (-14 names,
  -30 occurrences); same 530 duplicates. 1411 -> 1409 startup names /
  7184 sections. Both NiColor globals removed from depth-six trace,
  no additions. Still LNK1120. No executable or gameplay test.
* Win32 material and menu tests passed both modes. 246 module entries
  compiled; 128/255 sets improved, none gained names or duplicates,
  eight 5606 -> 5601. Gamebryo base 0/0. Next: remaining staged RGB
  comparison sites (00439090 negates 004390C0); material lifetime open.
  Link log SHA256: a89ab518cc6143c27be95b0e40039252d6651ed6a456467245c19ee7d8721fde.

### 2026-12-27: Win32 lighting-pass RGB comparisons

* 00BDB380, 00BDB4A0, 00BDE1D0, 00BDE9B0 and 00BDF790 use 16
  calls to 00439090 (different), five to 004390C0 (ordered equal).
  Preserve the inline equal path at 00BDEF40 and material external
  color preference. 00BDB4A0 uses +F8 then +D4 ten times and +E0
  once. The PC 0050DD50 setter identifies +E0 as specular, not
  ambient. Replaced byte placeholders with whole RGB records; the
  final naming pass left all 619 code sections and relocations intact.
* test_material /Od and /O2: signed zero, unequal channels, infinity
  and NaN checked for each component. Strict ncmp27s -> u: 2762 of
  3020 replaced, outside the eight libraries. 119070 -> 119057 (-13
  names and occurrences), no additions, same 530 duplicates and
  1409 startup names / 7184 sections. Gamebryo base 0/0. LNK1120.
  Next: light color writes at C8/D4/E0 and their +A8 revision.
  Link log SHA256: 29de7748d544b877fc3fd2756ded93c440779285a8fbd54c7e2c5b311b3a7e6d.

### 2026-12-27: Win32 NiLight color writes

* 004BC280/004BC2E0/0050DD50 write three floats at +C8/+D4/+E0
  respectively, then 004BC2C0 increments the revision at +A8.
  All 12 ambient, 19 diffuse and 14 specular calls agree by unit
  between the PC instructions and rebuilt direct call relocations.
  Separate 00C6FF7C white argument remains a virtual call. Retained
  node and string header order; no reference count call changes.
* test_material and menu /Od and /O2 passed, including repeated
  specular, revision wrap, and byte comparison outside each write.
  Strict ncmp27u -> x: 17 replacements in 3020, 119057 -> 119036
  (-21), no additions, unchanged 530 duplicates and 1409 startup
  blockers / 7184 sections. LNK1120. Gamebryo base 0/0. mod27w:
  246 built, all 255 unresolved sets unchanged vs mod27s, zero
  duplicates, eight together 5601. Next: 0050DD20 dimmer calls.
  Link log SHA256: 99b8e9e2e3d8934f8fd08657fbb1cf73a60834b94fe3bcb3d9341619c684780f.

### 2026-12-27: Win32 NiLight dimmer

* 0050DD20 stores the float at +C4, then calls 004BC2C0 with
  unchanged this. All 16 calls across 11 caller units now resolve
  to the base light method, including the 009B1320 fade call. No
  change to caller-side clamping, pointer retrieval or revision rules.
* test_material /Od and /O2 passed, including signed zero, negative,
  above-one and repeated dimmer values with adjacent bytes unchanged.
  Strict ncmp27x -> y: 13 objects replaced, 119036 -> 119028 (-8),
  no additions, same 530 duplicates and same 1409 startup names /
  7184 sections. Gamebryo base 0/0. LNK1120. Next: pair attenuation
  reads and writes in 0050DE60 with their actual point-light fields.
  Link log SHA256: aea2d9ea21870e2f69859d1001ff6c13734244664d9c90c2f0432705c6299fc1.

### 2026-12-27: Win32 point attenuation

* 0050DE60 reads F0/F4/F8 via 004E4600/006447D0/004E4620, then
  writes the same three floats via 0050C630/60/90. 00644A50 reads
  C4 on a separate path. No projectile, weather, weapon or combat
  getter change elsewhere. Win32 emitted 5 constant, 8 linear and
  8 quadratic writes as in the PC code, each setter calling 004BC2C0.
  Named storage preserves the PC clone, stream and viewer order;
  the 12 point and 31 spot symbol sections compared byte-identical.
* test_material /Od and /O2 passed per-field reads, writes, repeated
  revision change and neighboring bytes. ncmp27y -> za: 15 objects
  in 3020, 119028 -> 119015 (-13); no additions, unchanged 530
  duplicates and 1409 startup names / 7184 sections. LNK1120. Base
  0/0. mod27za: 246 built, 255 sets unchanged vs mod27w, zero
  duplicates, all eight 5601. Next: 00A7D730 parent comparison.
  Link log SHA256: 1541cd705182b4e98401668614b739c0c26b682bce0a125df9ed9305dd1b022a.

### 2026-12-27: Win32 point and spot light comparisons

* Direct calls in 00A94C80 -> 00A7D730 -> 00A72160 -> 00A68D80
  match rebuilt objects. Removed the hiding non-const overload.
  Preserved spot +108/+110/+10C order, point +F0/+F4/+F8 and
  the base dimmer and three 00439090 RGB comparisons.
* test_material /Od and /O2 used the three production comparisons
  with a controlled parent verdict. Checked individual floats, NaN,
  signed zero, ignored revision and direction, and parent rejection.
  ncmp27za -> zb: 15 objects in 3020, 119015 -> 119014 (-1),
  only the non-const point IsEqual removed. 530 duplicates and 1409
  startup names / 7184 sections unchanged. Gamebryo base 0/0.
  LNK1120. Next: verify NiDynamicEffect's parent comparison at
  00A5A260, especially its NET and local transform dependencies.
  Link log SHA256: ee5b521cd6d0869600295bf55bfd7abcceb52d940d1d5d4c9a307757dd6f5bc5.

### 2026-12-27: Win32 scene object comparisons

* PC 00A5C820 / 00A5A260 / 00A5E600: use the shared NET, AV and
  node overrides. Compare selected extra data in order (including
  index zero), controller lengths before values, local transforms,
  ordered properties, collision links and child slots including holes.
  Reconnected the 00A62140 parent calls and ten node callers. Camera
  00A6FF20 retains its frustum, port and LOD checks (layout and compile
  verified, not a runtime camera test).
* Win32 menu tests passed /Od and /O2 with real nodes and controlled
  leaf objects, including collision ownership in both directions.
  Also passed the compiled NiObject suite. Fresh 14-provider base 0/0.
  All 255 combinations duplicate-free, eight libraries 5601 -> 5601:
  128 sets trade AV and the fade-node shell for NET and node calls.
  Adding scene support provides both; 5430 -> 5429 with no additions.
* Strict ncmp27zb -> ncmp27se, 49 objects replaced in 3020:
  119014 -> 118990 (-24), no additions, 530 duplicates and 1409
  startup names / 7184 sections unchanged. LNK1120. Next: distinguish
  the BSP model plane from the ordered node's optional static bound.
  Link log SHA256: 3766defbc14c141385d0f0b2ff490766de6b6952124520e7b799c56a52d3a94e.

### 2026-12-27: Win32 plane, bound and rotation comparisons

* PC 00A92660 and inverse 00A926B0 compare four floats, including
  unordered rejection. 00A9ACB0 tests the BSP model plane after its
  parent, 00BC2D20 only compares the bound for matching nonzero flags.
  00A80710 compares the current geometry bound with the prior copy.
  Rotation keys use time + four floats (00A28A80), with intermediate
  +14 (00A28EA0) or two rotations at +20/+30 (00A2BDE0).
* 00FB5530 passes 01015F5C four times to 00A6DB50 for 011F4208.
  Path, blend and quaternion interpolators share this invalid quaternion
  (four FF7FFFFF words), not the scene bound. Checked generated field
  offsets and all eight COFF units for preserved external entries.
* test_equal_four passed /Od and /O2 (controlled parent verdict and
  pose fixture, actual comparison bodies); not an interpolation/render
  test. No Bethesda or standalone provider units changed. Base 0/0.
  Strict ncmp27se -> ncmp27sh: eight replacements in 3020, 118990 ->
  118975 unresolved (-15), no additions. Unchanged 530 duplicates and
  1409 startup names / 7184 sections. LNK1120. Next: remaining
  00A3D520 key-time callers (position, float, Boolean, color).
  Link log SHA256: 1ef8d1375e5794f3a5f9e9e503357def7c248e2598b293f8755f528f3f30dbcd.

### 2026-12-27: Win32 animation key comparison registrations

* Reuse 00A3D520 time equality. Distinguish the Boolean byte (+4)
  from color RGBA (+4..10), and position and float record prefixes.
  Verified direct jumps at 00A2CC30, 00A2A1A0, 00A2A7E0, 00A2D1D0,
  00A2D680. The last takes 20-byte rotation records, not 36-byte
  Bezier keys. Nine registration relocations now resolve to their
  specific function types before callback erasure (011F3AE0).
* test_equal_four /Od and /O2 exercised the actual nine registration
  statements in isolation, including alpha, byte 1 vs 2, NaN and
  the shorter key. CRT object checks: 10926 output owners, 6925
  relocations, 21 handlers and NiFloatData. Not runtime CRT startup.
* Strict ncmp27sh -> ncmp27sj: 5/3020 objects, 118975 -> 118959
  (-16), no additions. Unchanged 530 duplicates, 1409 startup names
  / 7184 sections; LNK1120. No module sources changed, base 0/0.
  Next: 00A27BD0 / 00A2AE90 position comparison callbacks.
  Link log SHA256: 0e71a99a83979952aa3ed2917673ae380daf4cbbe8cf654f98e4a4da96f1f41b.

### 2026-12-27: Win32 position equality, slots 8 and 9

* PC 00A28680 and 00A2BB90 register 64- and 76-byte position
  records. Their 00A28620 and 00A2BAA0 tables select 00A27BD0 and
  00A2AE90. The latter was named as a light. Both compare the time
  and XYZ prefix at 00A27760. Only the first 40 bytes participate
  for Bezier; the TCB comparison includes all four trailing vectors.
* test_equal_four /Od and /O2 checked both selection statements
  and values, including unequal derived vectors and NaN. Verified
  COFF registrations and CRT output owners. Not playback or rendering.
  Strict ncmp27sj -> ncmp27sk: five objects in 3020, 118959 ->
  118953 (-6), no additions. 530 duplicate names and 1409 startup
  names / 7184 sections unchanged. Base 0/0, no module changes.
  LNK1120. Next: position interpolation and derivative registrations
  at 00A28620 / 00A2BAA0, separating the two key strides.
  Link log SHA256: bc77a346c77dfe843dd38e7e7bac48d77ea4fa5bcc1f580408e78864dacc0e73.

### 2026-12-27: Win32 cubic position callbacks and sampled curvature

* PC slots 8 and 9 (00A28620 / 00A2BAA0): four cdecl arguments,
  current key coefficients at +1C/+28/+34 or +28/+34/+40. The six
  value/D1/D2 routines read no second key. Verified scalar constants
  01011590, 01021928, 01034208 = 2, 3, 6. Curvature 00A28060 /
  00A2B6D0 uses 011A7ED4 = 20 and 00FB49D0 reciprocal, both endpoints.
* Win32 COFF: eight registrations and four direct derivatives resolved.
  test_position_curves /Od and /O2 passed with separate providers,
  including stationary, nonfinite and between-sample maxima. Key
  regressions and CRT owner and registration checks also passed.
  This tests callbacks, not in-game animation or bit-exact x87 output.
* Strict ncmp27sk -> ncmp27sm: two of 3020 inputs rebuilt; 118953 ->
  118938 (-15), no new names or increased mentions. Unchanged 530
  duplicate names, 1409 startup names / 7184 sections. Base 0/0,
  no module changes. LNK1120. Next: 00A2B410 tangent preparation.
  Link log SHA256: 3cdfd3c6bf8825483eea3650dfecf3690cc903801e4fd252fa2505318d156d0c.

### 2026-12-27: Win32 TCB position tangent preparation

* PC 00A2B410 (slot 9) and 00A2B1D0 now use the full 76-byte key.
  The fill callback takes the registry size byte but steps at fixed
  stride. Endpoint neighbors are extrapolated with unit intervals;
  interior keys use the actual time deltas. Only segments get cubic
  coefficients. As on PC the caller must provide at least one key.
* Checked one COFF registration and three member calls. Win32 /Od
  and /O2 position and key tests passed, including singletons, uneven
  times, nonzero T/C/B, endpoint values and derivatives, and untouched
  final coefficients. CRT owner and registration checks passed.
* Strict ncmp27sm -> ncmp27sn: six of 3020 inputs rebuilt; 118938 ->
  118936 (-2), no new names. Unchanged 530 duplicates, 1409 startup
  names / 7184 sections, Gamebryo base 0/0, no module changes. Still
  LNK1120. Next: linear and step position callbacks, slots 7 and 11.
  Link log SHA256: 020bfb8e6790bc5828484d7b423aadf8294051545129d86cd2471460b2209990.

### 2026-12-27: Win32 base, linear and step position callbacks

* PC 00A27AA0, 00A2AA50, 00A2D5B0: five slots read NiPoint3::ZERO
  via 00A27470. Bezier insertion (00A282A0) copies that vector twice.
  Linear and step D1 subtract in opposite orders (00A2A890/00A2D420).
  Step chooses the second key at 1 or unordered; linear uses both
  weighted operands. Reuse the PC float-zero and empty callbacks,
  00A291E0/00A29680 (also verified for the Boolean registration).
* Checked COFF registrations, CRT ownership and handler relocations.
  Win32 /Od and /O2 position, key and zero-vector regressions passed:
  boundary, NaN, extrapolation, derivative signs and output guards.
* Strict ncmp27sn -> ncmp27so: two of 3020 inputs rebuilt, 118936 ->
  118928 (-8, 11 fewer mentions, no additions). Unchanged 530 duplicate
  names, 1409 startup names / 7184 sections. Gamebryo base 0/0, no
  module changes. LNK1120. Next: verify linear/step position insertion
  and shared key search before changing the ownership of key arrays.
  Link log SHA256: 085cbb1aeec95e52d1cf3fa0756657327e634f43b91d5acac49aad7fab0061b3.

### 2026-12-27: Win32 Gamebryo animation insertion search

* PC 00A3D5D0 reads only the first float of each key, using an unsigned
  byte stride. Route 00A27080/282A0/2A620/2A940/2B850/2D260/2D4A0
  through NiAnimationKey::FindKeyIndex. Verified all seven COFF calls
  and stride immediates against PC, including 8 for 00A2A620 despite the
  pointer label. No allocation or ownership changes in this step.
* test_position_curves /Od and /O2 passed for 8/16/64/76-byte arrays,
  empty input, interior/boundary indices, duplicate times and unordered
  comparisons. Checked CRT owners and registration relocations.
* Strict ncmp27so -> ncmp27sp: one of 3020 inputs rebuilt, 118928 ->
  118926 (-2, three fewer mentions, no additions). Duplicate names 530,
  startup 1409 names / 7184 sections unchanged. Base 0/0. LNK1120.
  Next: 00A276A0 sampling and remaining search imports outside 2718.
  Link log SHA256: 5f875370a2ac39a13eff2b7e3b405e0445f462c0f9f848d4bc2e9f4b5a9df172.

### 2026-12-27: Win32 Boolean, color, rotation and float key searches

* Eight more PC calls to 00A3D5D0, in unit 2722. Eight size assertions
  survived source generation. COFF strides match all eight immediates;
  same external definitions, only the eight search references changed.
  Test /Od and /O2 now exercises all seven key strides. CRT checks passed.
* Strict ncmp27sp -> ncmp27sq: one of 3020 inputs rebuilt, 118926 ->
  118924 (-2, no additions). Both prior free-function imports are gone.
  530 duplicate names, 1409 startup names / 7184 sections unchanged.
  Gamebryo base 0/0. Still LNK1120. Next: 00A276A0 and the position
  interpolator's default value at 011F365C, distinct from NiPoint3::ZERO.
  Link log SHA256: caca5c3843291f22530afc322b55950863e0a129743b824bf1b0845964e99fc9.

### 2026-12-27: Win32 position sampling and track defaults

* PC 00A276A0 receives a hidden result pointer, the old keys, mode
  and byte stride. Verified mode/stride 1/16, 2/64, 3/76 and 5/16 in
  the rebuilt insertion callers; all clean up 24 bytes. Use 00A27490
  for in-range samples and the controller call at 00A43BD9. Controller
  code bytes unchanged; the position index is still a word at +30.
  CRT 0100F684 -> 00FB49F0 copies NiPoint3::ZERO into 011F365C.
  Confirmed the new object's .CRT$XCU initializer and all three loads.
  010241B0 is exactly -FLT_MAX represented as a double.
* Win32 /Od and /O2 sampling and key regressions passed: empty, single,
  clamp, sentinel, forward and backward cached intervals, all four
  interpolation modes. CRT owner and callback checks passed.
* Strict ncmp27sq -> ncmp27sr: three of 3020 inputs rebuilt, 118924 ->
  118919 (-5, six fewer mentions, none added), unchanged 530 duplicates
  and 1409 startup names / 7184 sections. Base 0/0, still LNK1120.
  Next: insertion registry and storage, preserving PC count cookies.
  Link log SHA256: 2bca721d584191e1d0ac7e10c5ee37df2240cae3bfec503cbbf20d2b559f94b2.

### 2026-12-27: Win32 position insertion and Bezier subdivision

* 00A2A940, 00A2D4A0, 00A282A0, 00A2B850: typed registry inserts
  share key search, a DWORD allocation count, prefix and suffix moves,
  and sampling from the original array. Increment count, free the old
  block and publish the replacement before the two cubic fills. TCB
  zeros T/C/B; Bezier splits tangents using 00A420E0 on each axis.
  00A27EE0 is the 64-byte Bezier fill, not the 76-byte TCB fill.
* Checked COFF order for four instantiations. Both /Od and /O2 passed
  with the native allocator and real sampler, tangents and scalar split:
  empty, append, prepend, interior, unchanged duplicate, count/size and
  curve samples on either side of the Bezier split. Key tests and CRT
  checks passed. Not a playback test or an allocation-failure test.
* Strict ncmp27sr -> ncmp27ss: 2718 rebuilt among 3020 objects, 118919 ->
  118914 (-5, none added); same 530 duplicate names, 1409 startup names
  / 7184 sections, base 0/0. Still LNK1120. Next: key-array copy and
  deletion callbacks, and the remaining CRT move imports.
  Link log SHA256: e0a0980b4eca52c921f02d7119e6898c38f182efc4f1f544bd6d69c0839b2f0d.

### 2026-12-27: Win32 Gamebryo buffer moves and image masks

* 59 direct calls in 36 routines (17 units) use the overlap-safe CRT
  move. PC 00EC44D0 has a backward path at 00EC4694. Restricted to
  verified pointer operands and byte counts; no alias or reinterpretation
  of integer-address variants. Both 260-byte filename copies target
  00EC65A6; use the CRT strcpy_s declaration. Compared compiled bodies
  and relocation targets before the mask changes.
* PC 00A7903D, 00A7A16F, 00A7A1FF, 00A77126 and 00A77471 compare
  against the immediate red mask 0x00FF0000, not either DAT symbol.
  Both units needed correction to remove the last references. /Od and
  /O2 passed overlapping moves in both directions, BGR swapping, invalid
  green mask, RGB/RGBA round trips in both orders and boundary guards.
  CRT output ownership and registration checks passed; no render claimed.
* Strict ncmp27ss -> su -> sv -> sw: 118914 -> 118909 -> 118909 ->
  118907 (-7, none added), same 530 duplicate names, 1409 startup names
  / 7184 sections, 3020 inputs, base 0/0. Still LNK1120. Next: check
  remaining Gamebryo move calls against their original enclosing routines.
  Link log SHA256: d0ea9469504c5f3690514c81fd28ef06902ddc339347ae41c66e02f53cc34cae.

### 2026-12-27: Win32 shader and vertex-buffer copies

* 1228/1332/1340/1352/1360: 11 move relocations including SetEntryData
  (PC 00E82314) and NiMemcpy (00E96203, 00E9643C, 00E965C3). Lock
  stages from the out pointer to +40; unlock copies +40 to +48 for
  +4C bytes, clears +48/+4C then releases the lock before the callback.
* Six HLSL copies: four setters call 00EC65A6, while two diagnostics call
  00404D80 and discard the destination it returns after calling 00EC65A6.
  Caller instruction bytes and other targets preserved. /Od and /O2
  passed strided, zero-count and release tests with real critical section
  and instrumented unlock, including negative, zero and positive results.
* Strict ncmp27sw -> sx -> sy: 153151 -> 153140 unresolved mentions.
  Same 118907 unresolved names, 530 duplicate names, 1409 startup names
  / 7184 sections, 3020 inputs. CRT checks passed, base 0/0. No EXE.
  Next: trace remaining typed move callers in staging and Havok.
  Link log SHA256: 7baf32db8e62f4bfcdb7ea4f9dce3927e95a97d29dde9e8a19b08ba39a211a8d.

### 2026-12-27: Win32 wide names and shader data

* Eight moves in 2714/2760/2771. PC 009FC96A and 009F9F11 take twice
  the character count. 00BA1AC0 uses two different resolutions in bytes
  (x2 and x256), 00BB222D and 00BB28DA copy 300h each, 00C42A29 takes
  four bytes per element, and 00C5A747 copies 30h from 010C2D10.
  Checked identical caller instructions and other relocations. Only new
  import is CRT memmove. /Od and /O2 vertex and image tests passed,
  as did CRT output and callback checks. Not a shader rendering test.
* Strict ncmp27sy -> ncmp27sz: 118907 -> 118904 (-3, none added);
  153133 unresolved mentions; same 530 duplicate names, 1409 startup
  names / 7184 sections, 3020 inputs and Gamebryo 0/0. Still LNK1120.
* After a tested push: python tools/refresh_native_board.py SITE DELTA
  --from-git --publish uses the new Win32 ledger digest and Git subject.
  No automatic publication from unmeasured commits. Next: 00C908C0
  array storage and the SpeedTree copies at 00B288F0 and 00B044A0.
  Link log SHA256: 054012ed72638f87282751b348e3ffc61736c05f5acf52171524acce26fbaa6b.

### 2026-12-27: Win32 Havok mesh, shape and agent array growth

* 13 units now call hkArrayUtil::_reserve (00C908C0) and _reserveMore
  (00C90940), preserving each heap, element stride and growth predicate.
  42 compiled call relocations switched. Both MakeConvex and weldVertices
  use the thread router's heap at +10h, not a debug allocator. Retired the
  unreferenced local SpawnedArray and AudioStream growth bodies in 1742;
  the shared native implementation already handles both. No generic alias.
* test_hk_mesh_growth.py /Od and /O2 passed on the native allocator:
  18 -> 36 vectors, spare capacity, untouched borrowed storage, indices,
  triangles, 4 inline collision records moving to heap and pair removal.
  Seven allocations and releases. Mesh query and CRT checks also passed.
* Strict ncmp27sz -> ta -> tb: 118904 -> 118902 -> 118902. 25 fewer
  unresolved mentions, no added names. 530 duplicate names, 1409 startup
  names / 7184 sections unchanged; 3020 inputs, Gamebryo base 0/0. No EXE.
  Next: SpeedTree bounds, leaf vectors and remaining erased reserve calls.
  Link log SHA256: 7e0d48f90adba5b2f1c894836d6add035b0101eeef2b4de51cde4b39ae32853c.

### 2026-12-27: Win32 SpeedTree bounds, instance, wind and leaf copies

* Both units (2608, 2623) match 11 direct PC calls to 00EC44D0.
  00B0483F and 00B04866 share CopyV in the rebuilt object, for 10
  changed relocations. B2935F was labeled leafwind::memcpy but also
  calls the overlap-aware move. Preserved all six compiled caller
  bodies, other relocation targets and exports. /Od and /O2 move
  tests passed for 12-byte reads from 24-byte bounds and untouched
  fourth components of leaf matrix rows. No wind rendering claimed.
* Strict ncmp27tb -> ncmp27td: 118902 -> 118899 (-3, no new names).
  153103 unresolved mentions, same 530 duplicate names, 1409 startup
  names / 7184 sections, 3020 inputs. Gamebryo base 0/0. CRT checked.
  Still LNK1120. Next: remaining typed hkArray reserve users by stride.
  Link log SHA256: 9b3852fc591f69b5fb501b81fd093d258db18cc4feab0a195028ba15e1afc876.

### 2026-12-27: Win32 typed Havok reserve callers

* 21 units / 40 COFF calls: route the hkMemoryAllocator& overload
  to the existing hkArrayUtil::_reserve. No pointer or integer overload
  changes. Compared strides against the PC calls to 00C908C0 including
  the 32-byte constraint splice at 00E5C3B2 and 224-byte wheel records.
  Verified unchanged compiled caller bytes, other targets, string
  payloads and external entry points.
* Extended test_hk_mesh_growth.py with the vertex-buffer growth methods.
  /Od and /O2 passed at 1, 2, 4, 16 and 224 bytes per element, including
  borrowed storage, rounded capacity and requests above doubled capacity.
  CRT checks passed. This does not exercise vehicles in gameplay.
* Strict ncmp27td -> ncmp27te: 118899 -> 118898 (-1, none added);
  153082 unresolved mentions (-21), same 530 duplicate names, 1409
  startup names / 7184 sections, 3020 inputs, base 0/0. Still LNK1120.
  Next: separate the remaining void-pointer reserve and grow callers.
  Link log SHA256: 1030f27fddcc457f5b0de99a5a922bcb412684672b470b55f8ae1df6b1de61c6.

### 2026-12-27: Win32 erased reserve calls with recovered heap types

* Units 1881/1956/1990/2796/2810 now use the reference API on 11
  compiled calls. Only the erased reserve relocation changed. Preserved
  both masked capacity < 0 branches (including PC 00D3674F); these are
  not expected to execute. No guessed allocator type for the other 11
  units requesting this symbol.
* test_hk_mesh_growth.py now covers byte and float TagArray growth:
  live elements preserved, unused third element not copied, no release
  of borrowed storage. /Od and /O2 passed, 19 allocations and 19 frees.
  CRT checks passed. Not a complete tag reader test.
* Strict ncmp27te -> ncmp27tf: 153082 -> 153077 unresolved mentions;
  same 118898 unresolved names, 530 duplicate names, 1409 startup names
  / 7184 sections, 3020 inputs, Gamebryo 0/0. No game executable.
  Next: follow array owners in 1743 (weld) and 1893 (mesh) back to
  the heap router; check 2793's template users individually.
  Link log SHA256: 18c334c32ea217e2b841130e3709a3f084e9ec108e957bf76a9c2f635fc263a2.

### 2026-12-27: Win32 weld vertices, sweep records and triangle remaps

* DA1318 passes the mesh's first array, output vertices, index map and
  tolerance to DA0F10. Share the array types, heap at router+10h, four
  extra sort records and DB0060 / DB06C0 two-quad layout across units
  1742/1743/2838. The old audio name was a 16-byte vertex append.
  Outer weld, bounds setter and sort object code bytes stayed identical;
  the inner worker is tested for behavior, not instruction identity.
* test_hk_mesh_growth.py /Od and /O2: empty and singleton arrays, exact
  and just-outside thresholds, fourth component ignored but retained,
  both ordering modes, triangle collapse and material, balanced heap and
  temp frees. test_hk_sweep.py passed both modes. CRT checks passed.
* Strict ncmp27tf -> ncmp27th: 118898 -> 118895 (-3, no added names);
  153071 unresolved mentions (-6); same 530 duplicates, 1409 startup
  names / 7184 sections, 3020 inputs. Gamebryo base 0/0. Still LNK1120.
  Next: verify the remaining erased heap users in 1893 and 2793.
  Link log SHA256: 7b55ef7b6ff687183a979a562da225886f3952f2472af9d724ccc3cb15c97d43.

### 2026-12-27: Win32 array splices, bone chains and convex display buffers

* CD1D80/CD1E20 and CDE880/CDE920 splice 4- and 2-byte entries.
  CDE940 inserts one. Rebuilt objects use C908C0 and D2CC70 with the
  PC's 14h/10h/0Ch stack cleanup. Connected CD1710 and E084F0 to range
  insertion, not search. CDE435 passes the current short, not a second
  uninitialized local. CDFD7F uses blockAlloc, CCE600 uses two arrays
  on the same heap with bufFree. No retail dependencies introduced.
* test_hk_mesh_growth.py /Od /O2: both overlap directions, borrowed
  buffers and growth, visual debugger entries, assembler merge, convex
  buffers, limit/root/negative parent and balanced heap checks passed.
  These are isolated callers, not an animation or physics scene. CRT
  ownership / callbacks passed. No Bethesda library inputs changed.
* Strict ncmp27th -> ncmp27tj: 118895 -> 118886 (-9, none added);
  153061 unresolved mentions (-10), same 530 duplicate names, 1409
  startup names / 7184 sections, 3020 inputs, Gamebryo base 0/0. Still
  LNK1120. Next: mesh geometry (1893), CPU job temporary storage (2347).
  Link log SHA256: f4c0fd77849a2b1b9da5565b65c08cceb62d5760c09224bb1d31eefe7e738eae.

### 2026-12-27: Win32 geometry-processing arrays and edge table

* In 1893, E14D10, E1CE10 and E211xx use the heap at router +10h.
  E22640 and E22970 take an allocator from the caller (8/48-byte items).
  E237B0 appends pointers. E25BA0 allocates a 16-byte block and reserves
  1031 12-byte slots. Nine reserve and six reserveMore relocations now
  reach the typed API. Kept native weld and geometry arrays separate.
* test_hk_mesh_growth.py /Od and /O2 passed real pair/item appends,
  borrowed collector growth, all 1031 slot initializers and a nested
  8192-bucket allocation. Counted both direct and buffer allocations
  at block level; all releases balanced. No full triangulation claim.
* Strict ncmp27tj -> ncmp27tk: 118886 -> 118883 (-3, no additions),
  153055 unresolved mentions (-6). Unchanged 530 duplicates, 1409 startup
  names / 7184 sections, 3020 inputs. CRT passed, Gamebryo 0/0, LNK1120.
  Next: separate viewer and CPU job allocator calls.
  Link log SHA256: 7c618e32de4685a14d19c478433f9b75da773bfe427f35ea09ffb68a8d681233.

### 2026-12-27: Win32 CPU probe and convex radius array allocators

* D951CE/D95211 reserve normal and high priority 8-byte probes from
  router +0Ch. Heap policy uses +10h. Kept the legacy stack and map
  paths separate. DE3248/DE33FA/DE3BD6 reserve 16-byte planes; output
  append sites use 4-byte pointers. All ten viewer router relocations
  in 2474 now reach the shared router; D68B58 retains the volatile +10h
  load followed by a 3fffffffh mask before clearing the count.
* test_hk_mesh_growth.py /Od /O2 passed with separate temp and heap
  counters, borrowed plane growth, shape pointers and two ordered
  remove callbacks with no repeat or buffer replacement. Display sink
  exists only in this isolated test. CRT checks passed.
* Strict ncmp27tk -> ncmp27tl: 118883 -> 118879 (-4, none added);
  153046 unresolved mentions (-9); 530 duplicate names, 1409 startup
  names / 7184 sections, 3020 inputs and Gamebryo 0/0 unchanged.
  Still LNK1120. Next: erased array calls in 1856, 1947, 2866, 2885.
  Link log SHA256: 706490d587c42c6755a311e63df2d43198011630eba27805ae0cfe7075d550a5.

### 2026-12-27: Win32 capsule, edge, knot, packfile and hull arrays

* DA1A25 reserves exactly the requested capsule vertices, and DA2190
  allocates a 24-byte geometry block. DA21E6/DA21FF use the buffer slots
  instead. E19621/E19655 and E55C62/E55CD3 use doubled capacity when
  larger than the request, with item sizes 8/4 and 16/4 respectively.
* DB8E13/DB8EB0 and DBC9FD/DBCB7A use the heap for patch indices and
  deferred fixups. CDB46D/CDB57A/CDB630/CDB6C1/CCFF2B use 48/2/2/64/4
  byte strides. CDE64B marks bytes, CDE6D3 appends shorts; CD3739 through
  CD38C4 grow 4-byte items and 112-byte collision records separately.
* ncmp27tm compiled five units (1856/1947/2793/2866/2885), removing
  eleven untyped reserve references. The last four in 1885 (ncmp27tn)
  cover D78720 planes, D79AB0 Voronoi vectors, D82AD0 edges and vertices.
  Preserve exact 12-byte edge reservation versus doubled vertex capacity.
* test_hk_mesh_growth.py /Od /O2 passed, including borrowed and owned
  storage, growth at capacity, fill values, stack restoration, collision
  tails, exact versus doubled reserves and balanced frees. These are
  isolated array and caller checks, not complete physics or loading.
* Strict ncmp27tl -> ncmp27tm -> ncmp27tn: 118879 -> 118876 -> 118875
  (-4 names, none added); 153035 unresolved mentions (-11). Same 530
  duplicates, 1409 startup names / 7184 sections and 3020 inputs. CRT
  checks passed; 14-provider Gamebryo 0/0. No Bethesda inputs changed.
  Still LNK1120. Next: PlanePointArray in 1885 and D76250 in 1882/1885.
  Link log SHA256: 596182474c497b737468b365791a6d1942cc4ddff5d864dd9d670375148d7c09.

### 2026-12-27: Win32 compound, plane and hull output storage

* D78CEA/D78DA4 and D78E63 use the temporary allocator at +0C. The
  20-byte object at D78E02 and D78F53 compound vectors use +10 heap.
  Connected 15 reserve, 12 reserveMore and 45 router calls in units
  1882/1885. D77520/D77707 use 16-byte plane points. D7DF60 polygon
  buffers use 4-byte items; D7E740 export storage uses 1/2/4 bytes.
  D78420 sets ESI to 16 before D78462, D7EAFA sets EDI to 1 before
  D7EB20. The two paths do not share their element width.
* test_hk_mesh_growth.py passed /Od and /O2 with separate temp and heap
  counters, borrowed export arrays, expansion, plane append and release.
  Kept unrelated viewer and hull PlaneVector types in separate scopes in
  this test. No claim of a complete convex-hull or in-game physics run.
* Strict ncmp27tn -> ncmp27to: 118875 -> 118873 (-2, none added);
  153032 unresolved mentions (-3), same 530 duplicates and same 1409
  startup names / 7184 sections. CRT ownership and callbacks passed.
  All 3020 inputs, Gamebryo 0/0, Bethesda inputs unchanged. LNK1120.
  Next: 1885 geometry, projection, split and bevel (D76410, D77380,
  D7D2A0 and D83F30); distinguish temporary arrays from heap buffers.
  Link log SHA256: ccd43dcd8ccafdee21af79a82def3a2d15d7319bf4f1591ddf2f296e1a234419.

### 2026-12-27: Win32 hull geometry, index maps and face helpers

* Unit 1885: D76410/D77380/D7D2A0 scratch uses router +0C, persistent
  planes use heap +10. D81510/D83F30 buffers keep their individual
  element widths. Preserve the null checks before 64-byte construction
  (D81996/D8216E/D82397). Bind index maps to the existing reserve,
  insert, lookup and release routines; missing vertex returns -1.
* D75B92/D75BA5/D75BBB/D78598 call D752C0 (triangle/index, ret 8).
  D7D46E calls D7B270 with four stack words. The rebuilt 1885 calls
  those helpers in 1881 instead of supplying copies. Other sort copies
  remain in 1882/1883/1884/1886; check those variants next.
* test_hk_mesh_growth.py passed /Od and /O2 with fresh headers, including
  colliding map keys, rehash, output prefix, transformed vertices, null
  placement, tied areas, three indices and allocator balance. Agent track
  shrink/transfer and compaction tests also passed. CRT checks passed.
* Strict ncmp27to -> ncmp27tt: 118873 -> 118854 unresolved (-19),
  153032 -> 153011 mentions, 530 -> 529 duplicate names (-1, two fewer
  reports). No new names. Same 1409 startup names / 7184 sections.
  All 3020 inputs retained; Gamebryo 0/0, Bethesda inputs unchanged.
  LNK1120 persists. This is not a complete physics or gameplay test.
  Link log SHA256: 1be2fcfe0e522478d1cff0af4fcef7cce698c4fc7bd9bd54f2128b7a304cbd89.

### 2026-12-27: Win32 single definition for the face-area sort

* D7B270 is mapped to 1881. Units 1882/1883/1884/1886 repeated its
  identical sort and only called it recursively. Require that exact
  function marker and call count before omitting each repeated body.
  The one independent call in 1885 still resolves to the tested 1881
  implementation. All 54 other public function bodies in the four
  rebuilt objects match, including relocation targets after comparing
  six renumbered string labels by contents. CRT ownership and callback
  checks passed.
* Strict ncmp27tt -> ncmp27tu: 529 -> 528 duplicate names, 966 -> 962
  duplicate reports. Same 118854 unresolved names (153011 mentions),
  1409 startup names / 7184 sections. No additions, all 3020 inputs.
  Gamebryo 0/0; Bethesda inputs unchanged. Still LNK1120. Next: check
  D78ea0Item reads D74E00 and D75050 against the original 1881 accessors.
  Link log SHA256: 4244edfa7243e9fb8bb04b7b743d314c76290c4c795abc6d7c028c2fb3710247.

### 2026-12-27: Win32 convex hull state and list reads

* PC D74E00 returns the implementation at +8. D74E10 reads signed
  dimension at +1A8; D75050/D75060 read the vertex count/head at
  +28/+24 and D75130/D75140 the face count/head at +40/+3C.
  The rebuilt COFFs have 5/15/5/3/1/1 calls respectively in units
  1881/1882/1885/1893/2444; 1883 no longer repeats both D78EA0 reads.
  D7596D gets the head once before the coordinate branch. D77BE0
  uses separate one-stack-argument node helpers for payload and next.
* Rebuilt six Win32 inputs with fresh headers. Mesh growth /Od and
  /O2 passed including empty and cached boxes, both coordinate paths,
  unchanged links, negative dimension and separate vertex/face reads.
  CRT owners and registrations passed. Strict ncmp27tu -> ncmp27tv:
  118854 -> 118841 unresolved (-13, -14 mentions), 528 -> 526 duplicate
  names, no additions. Same 1409 startup names / 7184 sections, 3020
  link inputs. Gamebryo 0/0, Bethesda unchanged, still LNK1120.
  Next: D752D0 forwards to D7A180, returning a cached centroid, not void.
  Link log SHA256: fa3fd305715a8ab8fc7c9b156d776cdf1cd213e149449bc8fdb1f2c0acf4487f.

### 2026-12-27: Win32 raw hull centroid and shared invalid marker

* D752D0 loads the implementation and tail-calls D7A180. D7829B,
  D787BE and E116FB consume the returned pointer. Now three COFF
  calls reach one wrapper and the original cache computation. The
  returned address is impl+70h, not the transformed centroid (+80h)
  or center of mass (+150h). Preserve the separate conditional branch.
* 0104E138: 21 PC text references, all qword loads or comparisons.
  One read-only double (000000c0fdffef47, little endian) for both old
  spellings, verified in the object. The two same-unit comparisons
  use the compiler literal, with six external references elsewhere.
* Mesh growth /Od and /O2 passed: distinguish max float from invalid
  marker, recompute mean, clear W, reuse same address and cached value,
  empty result, no list mutation. Rebuilt eleven inputs; CRT checks
  passed. Strict ncmp27tv -> ncmp27tw: 118841 -> 118835 unresolved,
  152997 -> 152987 mentions, same 526 duplicates and 1409 startup names
  across 7184 sections. No additions. 3020 inputs, Gamebryo 0/0,
  Bethesda unchanged. Still LNK1120. Next: D75600 and D752E0, including
  their diagnostics and the real return type of volume in inertia code.
  Link log SHA256: 0727b351da1e565674425842b99631cf3ab3e88491be5eb6b5cad385069f7df7.

### 2026-12-27: Win32 hull mass properties, sphericity and mesh wrapper

* D752E0 and D75390 return floats at impl+1A0/+1A4 (the Track and
  sphericity double declarations were misleading). D75600 borrows
  impl+150. Each checks +1B4 and reloads the implementation after
  reporting ID +1B0. Same message slot +0C and PC breakpoint request.
  D79850 instead reports missing indices, preserving ID and line 328.
* D75440 keeps the two exact PC double constants and the float rounding
  after pow. E114A0 reads mesh+E4. E114B0 receives ECX and tail-calls
  D752E0; no direct callers identified, so its name remains provisional.
  Checked COFF calls: 9 volume, 2 area, 3 center, 1 sphericity, 3 mesh
  getters. Both constant byte sequences and field displacements match.
* Rebuilt 12 inputs. test_hk_text passed /Od and /O2 with production
  default error handler, recording debug-break requests, unsigned ID,
  mass text and values, sphericity bits and the mesh wrapper. Mesh growth
  and CRT checks passed. Strict ncmp27tw -> ncmp27ty: 118835 -> 118810
  (-25), 152987 -> 152962 mentions. No additions, same 526 duplicates,
  1409 startup names / 7184 sections, all 3020 inputs. Gamebryo 0/0.
  Bethesda inputs unchanged. LNK1120 persists. Next: D74F10, D74FB0
  and D75560 use private names for the same error service.
  Link log SHA256: 87449fa2343ecfbf73122fbbcc94622c3b34074fdc20e11c175135274d041e8f.

### 2026-12-27: Win32 indexed hull planes and world inertia

* D74F10 reads the count at impl+58 and D74FB0 borrows impl+54 data
  at stride 16 (ret 4). Both check +1B5, not +1B4. D75560 checks
  +1B4 and returns the three inertia rows at +170. Confirmed 11 count,
  4 plane and 1 inertia calls across the same six PC and COFF callers.
* D76250 appends planes, not vertices. D76320 still walks vertices;
  both use the router heap and 16-byte reserve. Win32 test_hk_text /Od
  and /O2 exercised two planes vs seven vertices, borrowed-prefix growth,
  signed count, row addresses, independent flags and both error paths.
  Mesh growth and CRT registration checks passed.
* Recompiled 12 inputs. Strict ncmp27ty -> ncmp27tz: 118810 -> 118788
  (-22), 152962 -> 152939 mentions, none added. Same 526 duplicates,
  1409 startup names / 7184 sections, all 3020 inputs. Gamebryo 0/0.
  Bethesda inputs unchanged. LNK1120 persists. Next: verify D75880's
  starting value and all users before sharing the DAT_0104e148 constant.
  Link log SHA256: 0958c24e3fa2cf501545f99845a6a5481ba9286d63524514dee8fd193a117eaa.

### 2026-12-27: Win32 finite lower bound and hull plane distance

* PC 0104E148 is FF7FFFEE, not -FLT_MAX. All 69 direct references
  are float loads (31 fld, 38 movss). Use one external const definition
  in unit 2831, including the previously private names in fnv_00dea810
  and ClosestPointUtilities. Leave the other values in grouped declarations
  alone. Checked sole COFF owner and bytes, 27 importing objects and
  5064 unchanged external function bodies across 42 recompiled units.
  Two old __real@ff7fffee relocations now target the named constant.
* test_hk_text /Od and /O2: actual D75880 returned the exact finite bits
  on zero planes and the greater signed distance on two planes, ignoring
  point.w. Mesh growth and CRT checks passed. Strict ncmp27tz -> ncmp27ua
  cleared exactly three names (118788 -> 118785), 152939 -> 152917
  mentions. No additions; 526 duplicates, 1409 startup names / 7184
  sections and 3020 inputs unchanged. Gamebryo 0/0. LNK1120 persists.
  Next: audit the separate positive bound at 0104DA48 before sharing.
  Link log SHA256: 67d34a7366ff63fe0c3b891c8259d62233533f5e22d5a7085b65bf5911a92980.

### 2026-12-27: Win32 Havok upper bound and minimum scan

* 0104DA48 is read-only 7F7FFFEE, not FLT_MAX. 162 fld and 46 movss
  loads including the unmapped FC02C5 initializer. E405C0 directly loads
  this address despite the extra underscore. Use one const definition in
  unit 2831 for all 130 affected inputs; keep other grouped values intact.
* 81 COFF importers, one owner (EE FF 7F 7F). All 13264 external code
  bodies retained their bytes and relocation offsets; verified renumbered
  string text and anonymous namespaces separately. Win32 /Od and /O2
  minimum scan tested empty and 1-8 elements. Mesh, system lifecycle,
  clone remapping, contact save/load and CRT checks passed.
* Strict ncmp27ua -> ncmp27ub reduced 118785 -> 118770 (-15),
  152917 -> 152838 mentions. No new names; identical 526 duplicates,
  1409 startup names / 7184 sections and 3020 inputs. Gamebryo 0/0.
  LNK1120 persists. Next: check whether earlier Win32 warning work
  survived in this native build; the two startup names reappear here.
  Link log SHA256: 5391945148074ee4db5e03454037f43415515cde5e6333e006431fc16b0e2874.

### 2026-12-27: Win32 restore PC warning service from integration E371

* Adapted 352c8929 from win32/gamebryo-integration-20261219 to the
  native x86 generator. The matching tree, x64 and the separate no-arg
  counter are untouched. PC 005B5E40 returns zero without reading inputs.
  Verified 23 contexts at 011AC320 and all four local message strings.
  Prior objects had 415 Warning and 113 FNV_Warning calls. Missing unit
  maps checked directly: 008D0BA6 and 007D345B both call 005B5E40.
  Seven numeric calls including both dialogue cases now pass context
  separately. Existing external function bytes retained in all five units.
* Default object has no debug output dependency. Also compiled the full
  owner with /DFNV_TRACE_WARNINGS=1. test_warning_trace passed /Od and
  /O2 with tracing off and on, literal percent text, truncation and saved
  last error. CRT checks and 14-provider Gamebryo (0/0) passed.
* Strict ncmp27ub -> ncmp27uc: 118770 -> 118761 (-9), 152838 -> 152658
  mentions, no additions, same 526 duplicates and 3020 inputs. Startup
  1409 -> 1407 (only FNV_Warning and Warning at depths 4 and 5), 7186
  sections. Still LNK1120. Next: verify the base-form type getter and
  the bound-object declarations on this native branch.
  Link log SHA256: 40a6502d0a894ac881f1c330a437ee3555a9d6bd5ef1f29f8a18021d597e3105.

### 2026-12-27: Win32 inherited form type and disabled reads

* Adapt E404 (9629d2b6) to the x86 generator. 00401170 zero-extends
  byte +4; both base type overloads match those instruction bytes.
  00440DA0 tests flags +8 & 0x800. Removed hiding declarations, and
  routed 28 additional verified member expressions to the base getters.
  Leave private views and unrelated free functions alone. Checked the
  unmapped LowProcess and cell placement call sites against PC code.
* Rebuilt 55 units: 87 type calls, 42 disabled calls. No instruction
  changes across 10973 external bodies, both local CellScripted and
  IsFixedWorldReference calls or the renumbered cell physics lambda.
  test_form_type /Od and /O2 passed mutable and const views, 256 type
  bytes, isolated flag and neighboring bits, no writes. CRT passed.
* Strict ncmp27uc -> ncmp27ud: 118761 -> 118753 (-8), 152658 -> 152598
  mentions; no additions, same 526 duplicates. Startup 1407 -> 1404:
  TESBoundObject/TESObject GetFormType and TESForm GetDisabled removed.
  Same 7186 sections / 3020 inputs. Gamebryo 0/0. Still LNK1120.
  Next: compare setting value addresses with the earlier Win32 branch,
  especially the null fallback at 0045CF30.
  Link log SHA256: 0ef1fd27bfde61e53514f5102a056711378608b8da3013481718e85dc6588dab.

### 2026-12-27: Win32 Boolean settings and FaceGen texturing

* Restore E403 (7fc7fb75) in the Win32 overlay. Correction to prior
  note: 0045CF30 registers Main; 00408D60 returns +4 or resets the
  writable fallback byte. Checked all 15 keys, defaults and collections
  against PC constructors (12 Main, 2 Prefs, 1 Renderer). Replace 14
  synthetic CRT owners. Keep other typed fallback views separate.
* 26 compiled units. Verified 53 setting reads against PC callers;
  both shader calls at 00605C47/00605CB1 consume AL from 00605D50.
  Use one bool declaration; MSVC zero-extends the same byte.
  test_settings /Od and /O2 passed writable storage, repeated null
  reset, conflicting temporary INIs, collection identity, scoped save.
  CRT owners/registrations passed. Gamebryo base 14 providers 0/0.
* Strict ncmp27ud -> ncmp27ug: 118753 -> 118709 (-44), mentions
  152598 -> 152530. No additions, identical 526 duplicate names.
  Startup 1404 -> 1402 (Bool and bPreemptivelyUnloadCells), no
  additions, 7188 sections / 3020 inputs. Still LNK1120.
  Re-archived all 8 libraries: all 255 combinations unchanged,
  zero duplicates. 5601 unresolved, 5494 with Gamebryo.
  Next: verify remaining bDebugSaveBuffer aliases in save routines.
  Link log SHA256: 222f277d912396e1d37102d427027026d0ef275e040bbf8696ca8f35fa942b6b.

### 2026-12-27: Win32 save buffer debug flag readers

* Migrated 63 more bDebugSaveBuffer conditions in 21 files. Verified
  all 66 compiled reads across 42 routines (including three previously
  migrated reads) against PC 011DE4E8 -> 00408D60 -> byte [eax].
  HighProcess 008FAA84 and 008FB22E test the returned byte, not the
  pointer. No new or lost external functions among 5124 bodies. Only
  BoundItemEffect::GetSaveSize changed instructions: direct byte load
  like PC 00809AD2 instead of multiplying index zero.
* Strict ncmp27ug -> ncmp27uh: 118709 -> 118644 (-65), 152530 ->
  152463 mentions. No additions; no 011de4e8 names left unresolved.
  Same 526 duplicates and 1402 startup names / 7188 sections / 3020
  inputs. CRT owners and callbacks and test_settings /Od and /O2
  passed. Gamebryo standalone 0/0;
  no eight-library inputs changed. Full game still LNK1120.
  Next: audit remaining bDisableAllGore and bTrueIronSights callers.
  Link log SHA256: 2f4ecd96ca48ae29f13776b6880768389d52ad0dec605c0a3bf14b017f25ebc2.

### 2026-12-27: Win32 Boolean settings in actor and interface code

* 16 PC reads at 00408D60 across seven callers' units; 008B4D67
  reads bDisableAllGore while 008B4FFC and 008B5166 check the distinct
  bDismemberOneLimb:Combat (Main, false). 00614469 copies the FaceGen
  setting byte to +D4. All 1292 external caller bodies kept their
  instruction bytes. One native owner for 011DF858 replaces the CRT
  placeholder. Nine units compiled. test_settings /Od and /O2 passed
  independent flags and preferences. CRT ownership and callbacks passed.
* Strict ncmp27uh -> ncmp27ui: 118644 -> 118623 (-21), mentions
  152463 -> 152442; no additions, identical 526 duplicate names.
  Same 1402 startup names / 7188 sections / 3020 inputs. Gamebryo
  standalone 0/0. All 255 library combinations unchanged and duplicate-free,
  5601 unresolved in eight-way link, 5494 with 14 Gamebryo providers.
  Still LNK1120. Next: Main::SetActive and starting cell INI keys.
  Link log SHA256: f5da7cd713ae712fed4bc6d5b7b55acbcf81d6034f189fc05fb0ac037ea9f803.

### 2026-12-27: Win32 activation and starting cell

* 00871C97 checks the existing bAlwaysActive setting; 00876DD0 reads
  22 strings, plus three LoadingMenu reads of the same sStartingCell.
  Checked four 0045CFE0 constructors (Main INI, empty defaults), PC
  identity 00464F30, decimal strtol wrapper 00ECA6D3, BSstricmp
  00404DC0 and four double 2048 additions (01016968). Four rebuilt
  units. Activation and menu bodies unchanged except for relocations.
* test_settings /Od and /O2 with isolated world services passed INI
  separation, forced cell, named exterior, mixed-case world lookup,
  negative decimal grid and missing-cell fallback using the generated
  Main_InitStartCell. Not a live world load. CRT passed. 255 library
  combinations unchanged, zero duplicates, 5601 unresolved or 5494
  with Gamebryo. Base 14 providers clean.
* Strict ncmp27ui -> ncmp27uj: 118623 -> 118604 (-19), mentions
  152442 -> 152422, no new names, same 526 duplicates. Startup
  1402 -> 1392 (-10), no additions, 7190 sections / 3020 inputs.
  Still LNK1120. Next: fAnimationMult in timer and scene updates.
  Link log SHA256: e3adf0c474bb7315d797c632e65b079d01890b7059bbf93641730f351664d1aa.

### 2026-12-27: Win32 animation time and blend settings

* Checked PC 0044F440 -> Main, four keys and float defaults, and 16
  reads via 00403E20. Auto-fire uses the same fAnimationMult as the
  timer, aiming, face morph, weather and cell updates. Distinguish
  the two blend times and the aim multiplier. Do not route constant
  0101DF44 reads through the mutable default-blend setting.
* Seven rebuilt units. All 951 caller bodies retained instruction bytes;
  native settings owns the four values. CRT and test_settings /Od and
  /O2 passed, including conflicting preferences, independent overrides
  and start-cell selection. Base 0/0. All 255 combinations unchanged
  and duplicate-free; 5601 unresolved, or 5494 with Gamebryo.
* Strict ncmp27uj -> ncmp27uk: 118604 -> 118587 (-17), mentions
  152422 -> 152403. No additions; same 526 duplicates. Startup 1392
  -> 1391 (Setting g_011c5724) / 7190 sections / 3020 inputs.
  Still LNK1120. Next: verified fixed 0.2f reads at 0101DF44.
  Link log SHA256: cc855cb3799d5c756340a7108067e3fa7a1f6eb84f84e37266f2e4ba063b5f3b.

### 2026-12-27: Win32 fixed float reads and Havok MOPP split parameters

* PC read-only data 0101DF44 (0.2f), 0101E2BC (0.1f), 010181BC
  (0.05f). Keep the first distinct from mutable fAnimationDefaultBlend,
  even for callers named g_011c56fc_arg1. Verified the 14 direct
  0.2f reads in ten units, including the SpeedTree leaf constructor.
  00DD50F0 uses 0.1f by default, 0.2f in mode 0, 0.05f in mode 1.
* All 2469 external function bodies kept their instruction bytes;
  inspected the new constant targets in COFF. test_float_literals.py
  passed /Od and /O2 (00CD8A10 defaults and MOPP modes -1 to 2).
  CRT checks passed, Gamebryo base 0/0. No modular units affected.
* Strict ncmp27uk -> ncmp27um: 118587 -> 118581 (-6), mentions
  152403 -> 152391. No additions; identical 526 duplicates and 1391
  startup names / 7190 sections / 3020 inputs. Still LNK1120.
  Next: check the remaining 0101E2BC and 010181BC users individually.
  Link log SHA256: 8642ded431bb5284a0698fe4b5fc14df49bb9108fc2e405f1d37cfdaa672aa77.

### 2026-12-27: Win32 fixed 0.1f and 0.05f consumers

* Verified 30 PC FLD reads at 0101E2BC and eight at 010181BC,
  including six impact volume variations. These are literals, not
  settings. Scoped the substitutions to the 25 verified units.
* All 3232 external function bodies retained their instruction bytes;
  all 38 COFF loads point to matching float bytes. The 128 remaining
  label changes were renumbered strings with identical content. CRT
  checks and test_float_literals /Od and /O2 passed, including actual
  BGSCameraShot::InitItem with isolated form and warning services.
* Gamebryo base 0/0. All 255 combinations duplicate-free, no additions;
  Bethesda 5601 -> 5599, with base 5494 -> 5492.
* Strict ncmp27um -> ncmp27un: 118581 -> 118572 (-9), mentions
  152391 -> 152363. No additions. Same 526 duplicates and 1391
  startup names / 7190 sections / 3020 inputs. Still LNK1120.
  Next: separate the four navigation key reads from two-argument
  text identities at 00464F30 before connecting the startup name.
  Link log SHA256: 3a3db0235a9cf8673ad0032aef81a11745abadca19669b825e53135ce60ae300.

### 2026-12-27: Win32 00464F30 text and navigation identities

* PC returns the first argument, without dereferencing it. Separate
  81 borrowed text/Boolean calls (including 004B4A75, 004633FF)
  from four one-word key calls (006B7884/78DD/7B49/7B5C). Both
  helpers emit the original 558BEC8B45085DC3. Keep the integer
  provider; eleven calls with other signatures remain for review.
* 006B77E0 selects 006B78B0 for interiors and 006B7850 otherwise.
  Use TESObjectCELL* and TESWorldSpace*, not a script string and
  void* overload. Checked world key zero, packed key at +0C,
  interior pointer identity, both map miss levels and null text
  with isolated services in test_x86_identity.py /Od and /O2.
* 29 units rebuilt. Compared 5503 existing external function bodies:
  no instruction changes; all 85 COFF calls retain +8/+4 cleanup,
  and both outer navigation calls now target their implementations.
  CRT ownership/callback checks passed. Gamebryo base 0/0.
* Strict ncmp27un -> ncmp27uo: 118572 -> 118556 (-16), mentions
  152363 -> 152329. No additions, same 526 duplicates. Startup
  1391 -> 1390 (PrepareScriptMessage, depth 3), 7191 sections,
  3020 inputs. Still LNK1120. Next: remaining ConvertFromUni call
  shapes, especially animation arguments and mutable text.
  Link log SHA256: 46db46dbdf9be26c2bc8ff21cf21963d964fabdba8aae9eed9455e1eedc5395f.

### 2026-12-27: Win32 signed TESPackage type and package names

* PC 0041CA90 reads a signed byte at +20. Verified the 18-byte getter
  and 251 calls (174 canonical, 71 address-named and six MiddleLowProcess).
  Keep the field unsigned for other reads. No remap of PTYPE_NONE (-1).
* Verified all 41 entries at 0119BCB0 against the linked input object,
  including shared Find pointer at indices 0 and 17, padded warnings
  and slot 40. Three package name reads now use borrowed text, not
  integer arguments. ActorPackage's separate virtual call is unchanged.
* All 613 prior external bodies in five rebuilt units retained instruction
  bytes; only the intended call/data targets changed. test_x86_package
  /Od and /O2 passed all 256 bytes and table tests. CRT passed; base 0/0.
* Strict ncmp27uo -> ncmp27up: 118556 -> 118550 (-6), mentions
  152329 -> 152296. No additions, same 526 duplicates and 1390
  startup names / 7191 sections / 3020 inputs. Still LNK1120.
  Next: distinguish other private package views at 0041CA90.
  Link log SHA256: 0d763e6004b8c06b13c5fcf9ce28c8569959b8a103e1857a5cc3215d12143aa3.

### 2026-12-27: Win32 AI private package views

* 149 more 0041CA90 calls in 15 units use the checked signed getter.
  MiddleHighProcess includes TESPackage inside shared_types; compile
  the same implementation there with its own size and offset guards.
  Its 41 reads use that scoped class; the other 108 use ::TESPackage.
* All 4390 existing external bodies kept instruction bytes and all
  non-package targets. Scoped getter matches PC bytes. The actor name
  reader (0088B7F0) now passes both null paths and 41 live name slots
  in isolated test_x86_package /Od and /O2. CRT passed; base 0/0.
* Strict ncmp27up -> ncmp27ur: 118550 -> 118482 (-68), mentions
  152296 -> 152225. No additions; same 526 duplicates, 1390 startup
  names / 7191 sections / 3020 inputs. Still LNK1120. Next: alternate
  process units 368/373, then remaining 0041CA90 package consumers.
  Link log SHA256: 8823bd2feafd090d65310410df82b3c771357bb878f32fcf144b2bc4f219572f.

### 2026-12-27: Win32 remaining package-type reads and alternate units

* 39 calls in 17 units, including 368 and 373. Reviewed PC ECX input
  at 008C0050, unsigned switch ranges (008A40E0 and 00980AE0) and
  the AL-only save in 004235E0. Only the package read changes.
* All 3141 prior external bodies retained instruction bytes and
  non-package targets. Across the strict response, 398 audited calls
  use the global class and 41 the scoped class. No other audited
  getter name remains. test_x86_package /Od and /O2, CRT checks and
  standalone Gamebryo base (0/0) passed.
* Strict ncmp27ur -> ncmp27us: 118482 -> 118453 (-29), mentions
  152225 -> 152196, no additions, same 526 duplicates, 1390 startup
  names / 7191 sections / 3020 inputs. Still LNK1120. Next: compare
  the related current-package accessors and their underlying calls.
  Link log SHA256: f79dc62a66e197438ee2fdcd6cb922e7ae25f032a5f4f6a1ab10d61912155b96.

### 2026-12-27: Win32 MobileObject current AI package

* 009344A0: use the existing nonvirtual MobileObject method for 126
  calls across 29 units. Preserve local result views and the separate
  process methods. PC reads +0x68 or returns null, then calls +0x27C.
  Verified the offset assertion in the generated actor unit. The two
  mixed HighProcess callers retain 6 and 2 reads respectively.
* All 5690 existing external bodies retained their instructions. Exactly
  126 calls redirected; the five other changed relocation spellings are
  the same private ValidLevel body (identical code, no relocations).
  test_x86_package /Od and /O2 passed missing process, null and live
  package, virtual dispatch, unchanged actor, dialogue, signed type and
  table tests. CRT checks and standalone Gamebryo base (0/0) passed.
* Strict ncmp27us -> ncmp27ut: 118453 -> 118398 (-55), mentions
  152196 -> 152130, no additions. Same 526 duplicates, 1390 startup
  names / 7191 sections / 3020 inputs. Still LNK1120. Next: check the
  actor process readers separately from other +0x68 fields.
  Link log SHA256: 4b58d30eba385c902468f9ce73445a10011c383f2285f01badbc04e745a12399.

### 2026-12-27: Win32 actor process readers

* 008D8520: only the eight existing Actor and MobileObject declarations
  returning BaseProcess*. Both layouts assert +0x68. Each compiled read
  matches the PC's 17 bytes, including null handling by simply returning
  the field. All 877 existing external functions and relocations unchanged.
* 718 compiled references. Reviewed alternate names in 006047C0 and
  00606540, the local helper in 009344D0 (16 calls) and the process
  check before removal in 00970D50. No texture or calendar changes.
  test_x86_package /Od and /O2 includes both const and mutable calls
  with null and live pointers. CRT checks and Gamebryo base 0/0 passed.
* Strict ncmp27ut -> ncmp27uu: 118398 -> 118390 (-8), mentions
  152130 -> 152013, no additions. Same 526 duplicates, startup 1390
  -> 1389 (Actor::FUN_008d8520 at depth 3), 7192 sections / 3020 inputs.
  Still LNK1120. Next: package greeting and completion checks.
  Link log SHA256: 3f62154e2877166b97dccba4b2e3b4dd8b5667f4cef63c688ae0f09af1108923.

### 2026-12-27: Win32 package greeting and completion checks

* Redirect 32 greeting and 34 completion calls to TESPackage methods.
  Reuse both existing package.cpp definitions for the scoped declaration
  in MiddleHighProcess. Both compiled dispatch tables agree with the PC
  0067865C mapping: types 18..36 except 26 and 30. Both completion reads
  match all 33 bytes at 00674D40. Guard PackData offset +1C.
* All 14 units built; 4089 prior external bodies unchanged, no other
  relocation changes. test_x86_package /Od and /O2 passed all 256 type
  bytes, 32 one-hot flags and their complements. CRT checks passed and
  Gamebryo standalone base retained 0 unresolved / 0 duplicates.
* Strict ncmp27uu -> ncmp27uv: 118390 -> 118352 (-38), mentions
  152013 -> 151972. No additions. Same 526 duplicates, 1389 startup
  names / 7192 sections / 3020 inputs. Still LNK1120. Next: inspect
  package flag writes including the form-registration check at 00674D70.
  Link log SHA256: f3ab350d9281f56b6911320e6086cfb18136632c021909e71a282102e7f134c3.

### 2026-12-27: Win32 form-ID threshold, save/load and grid reads

* 00469860 corrects the previous interpretation: no registration lookup.
  Unsigned id >= FF000000, AL result and ret 4. The existing name is
  retained. 27 prior calls plus 14 redirected. The object-placement call
  uses this; global reads use the 011C3F2C handler. The 0084E3A0 free
  helper split into 11 TESForm reads and two GridArray dimensions in
  0045C840. Two other form IDs no longer use pointer-typed getters.
* All 11 units built. 3011 prior external bodies retained instruction
  bytes, checked string literals and relocation targets. Actual package
  setter and ID test passed /Od and /O2 across all 256 high bytes with
  lows 0, 1 and FFFFFF, including FEFFFFFF/FF000000. CRT and standalone
  Gamebryo (0/0) passed.
* Strict ncmp27uv -> ncmp27uw: 118352 -> 118331 (-21), mentions
  151972 -> 151940. No additions, same 526 duplicates and 1389 startup
  names / 7192 sections / 3020 inputs. Still LNK1120. Next: private
  data handler views in extra data, scripts, HUD and world shutdown.
  Link log SHA256: 4690278a587d17cd2c8a2925dab5a54ca73c555afcc9ef33c0c7817c81c4dd19.

### 2026-12-27: Win32 remaining 00469860 data-handler views

* All 64 calls now use TESDataHandler::FormIDExists. Matched counts
  by PC caller: 63 use 011C3F2C, object placement uses its own handler.
  The other +0x0C helpers called to supply some IDs are still separate.
* Verified 00450770 uses the same handler on four reads then clears the
  slot; preserved the destructor, clearing order, and byte temporary at
  00426A30. All 13 files rebuilt. 4801 external bodies retained their
  instructions. 23 method and 34 handler references changed; checked the
  original address on each and retained unrelated class tags. Four old
  global spellings lost some but not all mentions.
* Strict ncmp27uw -> ncmp27uy: 118331 -> 118296 (-35), mentions
  151940 -> 151897. No additions. Same 526 duplicates and 1389 startup
  names / 7192 sections / 3020 inputs. CRT and Gamebryo standalone 0/0
  passed. Still LNK1120. Next: 00671D10 package target vs script data,
  00680020 target kind, then conditional package flag writes.
  Link log SHA256: 5c66bb0c16369c51b4944a2589d6730f7a268d2a38209e5c10eb29f21960e123.

### 2026-12-27: Win32 AI package target getter

* 00671D10: return the borrowed target at +30. The PC and rebuilt
  getter match for all 17 bytes. Checked both 16-byte target views,
  including offsets for kind, union, value and radius. Keep script
  data separate. 76 existing direct calls plus 26 HighProcess reads
  match PC counts, including the mixed pair in 009026C0.
* Both Win32 units compiled with all 533 prior external bodies unchanged,
  only 26 calls redirected. test_x86_package /Od and /O2 exercised null
  and live targets, all 256 kind bytes and the three real union readers.
  CRT and Gamebryo base (0/0) passed.
* Strict ncmp27uy -> ncmp27uz: 118296 -> 118294 (-2), mentions
  151897 -> 151891. Same 526 duplicates, 1389 startup names, 7192
  sections / 3020 inputs. Still LNK1120. Next: split six 00826B90
  flag-4 calls from the 00674D70 flag-800 call in 00912150.
  Link log SHA256: efffacc0ae51aaebab99b0ef18da2e84729bed003cebd7ffced414db3dfc0a81.

### 2026-12-27: Win32 AI package flag setters

* PC 00826B40/00826B90 unconditionally write masks 2/4 at +1C.
  00674D70 gates mask 800 on dynamic form ID. Correct six previously
  linked calls to the wrong mask, keeping 00912150 on the gated path.
  Use the existing 00826B90 declaration for the flag-4 definition.
  Checked the order of all 59 calls to the three setters in 33 rebuilt
  routines against PC instructions (25/26/8). 50 redirects, no caller
  byte changes. No global name substitution or alias.
* 18 Win32 units compiled. test_x86_package /Od and /O2 passed set
  and clear, other-bit and neighboring-field checks across all form
  ID high bytes. CRT ownership and callbacks, Gamebryo base (0/0) pass.
* Strict ncmp27uz -> ncmp27va: 118294 -> 118252 (-42), mentions
  151891 -> 151849. No added names; 526 duplicates, 1389 startup names,
  7192 sections / 3020 inputs unchanged. Still LNK1120. Next: 0092AC10
  calls 00559450 with no argument, then 00674D70(true) on that package.
  Link log SHA256: c896bb38488c636634874a01da4240cee98e669c305eec83c24a64246efbab49.

### 2026-12-27: Win32 actor stop and path failure reset

* All 42 actor stops at 008B3AB0 now reach Actor::StopMoving and
  pActorMover (+190) -> 009DD0A0. Preserve separate face animation and
  ForceStopMoving calls. Checked 91 calls against PC targets including
  seven 009DD150 clears, 17 Boolean 009DE490 writes, 24 empty 00483710
  notifications, both mover stops and PathingLocation::SetUnused at
  006D2C00. The empty notification matches all 11 bytes of the PC method.
* 12 units rebuilt; 53 redirects, unchanged caller instructions and
  all eight layout assertions present. test_x86_actor_stop /Od and /O2:
  each ran 24576 cases twice (state, null and live handlers, virtual
  slot +34, failure and pending flags, all destination flags). Isolates
  the false branch only; no world or navmesh simulation. CRT/GB (0/0) pass.
* Strict ncmp27va -> ncmp27vc: 118252 -> 118231 (-21), mentions
  151849 -> 151817. No additions. Same 526 duplicates, 1389 startup
  names, 7192 sections / 3020 inputs. LNK1120 remains. Next: other
  006D2C00 consumers and the 009DAD00 mover initialization.
  Link log SHA256: d15ce973c244baad33a0881ed7b5a4b1a3dcaee73104a8fd353137929ab44ab5.

### 2026-12-27: Win32 request destination and hide factory

* 008DF000 calls 006D2C00 on Destination (+34); all seven calls in
  five PC routines now use the base request. Both 006E5510/006E5640
  constructors mark that location unused after initializing the threat
  (+B0) and distance (+D8). The default is 128.0f (0101E704).
  Remove the false BaseEmpty/SubB0 hierarchy; the real base and location
  constructors already exist. Both compiled constructors install the
  same table; its +8 slot now contains the 006E56F0 copy override,
  matching PC table 0106D32C.
* Seven units compiled with six layout checks active. test_x86_destination
  /Od and /O2 passed 256 destination flags, repeated marking, default
  distance and virtual copy with a base-call spy. No navigation service
  or complete base copy tested. CRT and Gamebryo base (0/0) pass.
* Strict ncmp27vc -> ncmp27vd: 118231 -> 118219 (-12), mentions
  151817 -> 151801. No new names, same 526 duplicates and 1389 startup
  names (7192 sections / 3020 inputs). Still LNK1120. Inspect 008DB810's
  private hide request separately; do not assume 009DB090 takes an actor.
  Link log SHA256: 28d8770b4a1507b1897d72e663feef1f2e7320f40b4f639d27b13e52694063bc.

### 2026-12-27: Win32 movement request copying and destruction

* 009DB090 passes its input request (not an actor) to 006E26A0,
  006E5400 and 006E5640, allocating B0/B4/DC via NiMemObject. Copy
  common fields nonvirtually from the source before the derived fields.
  Type slot +10 matches the three PC tables at 0106D030/0106D300/
  0106D32C: 0, 3 and 4. All three getters and the 00540720 actor-data
  initializer match instruction bytes. Explicitly initialize the +5C
  union in both constructors. 006E2620 destroys +94, +34, +0C, then
  NiRefObject. Verified +10 adjustments on avoidance list refcounts.
* Ten units compiled. test_x86_destination /Od and /O2: standard,
  flee and hide type dispatch, derived copies and 256 flag combinations
  pass. Uses a base copy spy, not a full world or save/load test.
  CRT and Gamebryo (0/0) pass. No modular-library input changed.
* Strict ncmp27vd -> ncmp27vf: 118219 -> 118189 (-30), mentions
  151801 -> 151748. No additions. Same 526 duplicates, 1389 startup
  names, 7192 sections / 3020 inputs. Still LNK1120. Next: verify the
  remaining save routine 006E3230 and 008DB810 private hide construction.
  Link log SHA256: bf594694bc4de375cda621031539b7d8eb9982f24ed69307f86f697303452eff.

### 2026-12-27: Win32 request and avoidance record saves

* 006E3230 keeps the two virtual location saves, 24 delimited writes and
  variable-length count. 006A1400 -> 006A1490 borrows buffer + index*36.
  006DC890 stores the low byte but checks the entire type for 1 before
  writing the second point. 008D73B0 saves this prefix before its form
  fields. 006E4FD0 uses the base save and two embedded arrays at E4/F4
  (key stride 4; target stride 12). 006E51A0 uses the base load. The
  remaining covered-move load helpers are separate unresolved work.
* 12 Win32 entries rebuilt, including five writer units. Verified COFF
  call counts (24/5/11 fixed write sites). test_x86_path_save.py SOURCES
  passed /Od and /O2: null, empty, 4, 63/64 and 16383/16384 nodes, type
  257 vs 1, cover keys, points, output bytes and simulated sizes. Real
  buffer writer/allocator; fixture manager, marker locations, no disk
  save. DAT_011de134 is still unresolved. Destination regression, CRT
  and Gamebryo (0/0) passed. No modular-library input changed.
* Strict ncmp27vf -> ncmp27vh: 118189 -> 118176 (-13), mentions
  151748 -> 151728. No additions. Same 526 duplicate names, 1389 startup
  names, 7192 sections / 3020 inputs. Still LNK1120. Next: 008DB810
  observe-combat hide request construction and its field setters.
  Link log SHA256: eb99ab235d92d7278e773a4a267ef9213e26cb368ab8c5ea680ee836a467af18.

### 2026-12-27: Win32 actor lock data on path requests

* 006E2B20 builds a temporary from Actor* via 00502670 and passes it
  to 00502630 at request +5C. 006E29B0 takes an existing record
  instead. The former was misdeclared as a 12-byte record's assignment
  operator. Both old assignment callers and seven more actor updates
  match PC calls in 006E29F0, 009DB090, 009DBDC0, 009DD2D0, 009DE8B0,
  009DF3D0 and 009DF8C0. All seven rebuilt caller bodies retain their
  instruction bytes, with updated relocations. The real record copy
  and const accessor match all 50 and 17 bytes at 00502630 and 006C9900.
* Six entries rebuilt. test_x86_actor_lock /Od and /O2 verified the
  two getters, eight input combinations, self-assignment, adjacent
  fields and trailing padding. Actor queries are fixtures; XActor
  dependencies remain. Path save tests, CRT and Gamebryo (0/0) passed.
  No modular-library input changed.
* Strict ncmp27vh -> ncmp27vi: 118176 -> 118169 (-7), mentions
  151728 -> 151721. No additions. Same 526 duplicate names, 1389 startup
  names, 7192 sections / 3020 inputs. Still LNK1120. Next: 006E29F0
  radius, door/swim/fly and heading writes for 008DB810 hide requests.
  Link log SHA256: 9d7626a82a8310c500cfae480542b700412dd5926b52c67002798e0246fa5b0c.

### 2026-12-27: Win32 request origins and the combat observer

* 0069EF80 reads radius +68, not the +6C field called GetActorRadius.
  Both getters match all 17 PC bytes; verified 42 mutable and four
  const calls across 12 units. Checked 45 movement calls in 12 PC
  routines against the rebuilt targets/order. 006E29F0 uses the double
  promotion of 0.6f (010290B8), virtual offsets 21C/28/2BC, door +
  swim/fly bytes 98/9D/9E, heading +90 and enable byte A0. Kept the
  unrelated folded Caravan writer separate. Float stores use SSE, not
  identical instructions. The three flag setters match PC bytes.
* 008DB810 builds a DC-byte hide request. 009F8300 copies the event
  center from +94. Store the threat at B0, distance + 128 at D8 and
  64 at +74. 009F8570 returns a raw pointer, not an integer mode;
  006D61E0 assigns the owning smart pointer. 008BB630 forwards the
  mover's Boolean result; both normal exits destroy the request.
* Nine units compiled. test_x86_request_origin /Od and /O2: 64 flag,
  creature, actor-base and accept/reject combinations. Uses isolated
  actor queries, array and mover fixtures. Save, destination and lock
  tests passed in both modes, CRT and Gamebryo 0/0 passed. No modular
  input changed. Not an in-game path or physics test.
* Strict ncmp27vi -> ncmp27vk: 118169 -> 118124 (-45), mentions
  151721 -> 151658. No additions. Same 526 duplicate names, 1389 startup
  names, 7192 sections / 3020 inputs. Still LNK1120. Next: 009F8570
  threat enumeration, array construction and 008BE280 cache helpers.
  Link log SHA256: 3bcf7944450375b0db94beac9cc1ba645f497c1e271ee667a5e5e127a712a78f.

### 2026-12-27: Win32 process cache, pathing width and paralysis

* Verified PC targets for the cache calls in units 254/316/1083/2695.
  00884920 tests process+2C; 00884940 forwards to 00884970 to clear
  validity bits at +44, 008848C0 sets them and 00884E90 tests for
  no overlap. The four apparent drowning probes invalidate speeds.
* 008BE280/2F0 width: mask 2, field and owner slot +04. 008BE4F0/5A0
  paralysis: mask 20, field and slot +1C, compare to zero (01012060).
  Confirmed both rebuilt outer methods use process +68 and owner +A8;
  the previous generated paralysis fallback used +68 for both.
* All four files built. 95 redirected flag calls in otherwise byte-stable
  callers. test_x86_actor_cache and test_x86_request_origin passed /Od
  and /O2, including all 32 bits and isolated virtual owner fallbacks.
  CRT checks and Gamebryo base 0/0 passed. No modular inputs changed.
* Strict ncmp27vk -> ncmp27vl: 118124 -> 118039 (-85), 151658 -> 151572
  mentions. No additions. Unchanged 526 duplicate names and 1389 startup
  names (7192 sections / 3020 inputs). Still LNK1120. Next: 008BE1B0
  and the remaining actor value wrappers with incorrect return types.
  Link log SHA256: 7c083c6f4500d7bc9f39ebf86677159281d5d2394c4bd9f475389633e28cf080.

### 2026-12-27: Actor radius, Win32

* PC 008BE1B0 gets radius, not a void CombatState callback. 008BE220
  checks bit 1, reads cache+0 or calls owner slot 0; owner is actor+A8,
  process is actor+68. Kept the request's separate radius getter.
* Eleven rebuilt units: 46 call relocations in 23 functions point to the
  shared Actor method. PC call counts agree per caller. All surviving
  function bodies retained their instructions. Checked cache+2C pointer
  read on the process, field 0, slot 0 and callee pop 4 on the inner call.
* Cache, observer, destination, path save and actor stop checks passed
  /Od and /O2. CRT checks and Gamebryo 0/0 passed. No modular inputs
  changed. These fixtures do not demonstrate navigation in-game.
* Strict ncmp27vl -> ncmp27vm: 118039 -> 118023 (-16), 151572 -> 151552
  mentions. No additions. Same 526 duplicate names and 1389 startup
  names, 7192 sections / 3020 inputs. Still LNK1120. Next: 008BE420
  forward length and 008BEAE0 integer owner query versus float siblings.
  Link log SHA256: 1402ba092995d0e1b62f2d9d8f0fe16e2a6166dae36f51b4c04252c318d14052.

### 2026-12-27: Win32 forward length, assistance and effect multipliers

* PC outer/inner, validity, field/owner slot (hex): 008BE420/490 8000
  +0C, 008BEAE0/B50 800 +34 (integer), 008BEBB0/C20 10 +14 and
  008BEC80/CF0 80000000 +18. The menu at 00406620 uses a double
  conversion of magnitude in its product before storing a float.
* Seven units compiled. Nine direct calls in six PC callers, same
  count per rebuilt caller, no other instruction changes in retained
  functions. Verified owner +A8, process +68, masks, returns and stack
  cleanup. /Od and /O2 cache test passed with seven queries including
  integer -120000001 and independent medicine and survival flags. CRT
  and Gamebryo 0/0 passed. No modular input changes or game launch.
* Strict ncmp27vm -> ncmp27vn: 118023 -> 118011 (-12), 151552 -> 151540
  mentions. No additions. Same 526 duplicate names, 1389 startup names,
  7192 sections / 3020 inputs. Still LNK1120. Next: 008BE600 through
  008BEA80, especially the 008BE940 eye level and 008BE7A0 fatigue
  callers with camera and breath labels.
  Link log SHA256: e91162113a50f3d56b9b88e0534ba0d8d454fbc3682f2e8b72df3fbe9a87ce62.

### 2026-12-27: Win32 cached endurance, healing, fatigue and breath

* PC 008BE6D0/740 and 008BE7A0/810 use separate cache fields +20/+24
  and bits 40/80. Four PC vtables agree on slots 8/9. Both 008B9E10
  and 008B9FF0 push 15 (HealRate per 0066F260) to actor-value slot +C,
  even though 008B9EA0 registered for 7 (Endurance) clears 80. Keep
  this PC behavior. Rebuilt owner callbacks access -4 and -40 and
  setters 008B9E70/008BA050 store and validate only their own value.
* Rebuilt 0087F660, 00888B50 and 0077E4F0 call GetEndurance, ftol2_sse
  and 00648A10 in sequence. 0088B5A0 passes float to 00648050 instead.
  Restored wider intermediates and 01012640 = 3600.0 for 00648B00.
  Isolated cache/formula tests passed /Od and /O2 with different
  stats, independent invalidation, fractional values, sleeping and
  a breath rounding boundary. Fixture settings, not an in-game test.
* Four units compiled. CRT and Gamebryo 0/0 passed. No modular inputs
  changed. Strict ncmp27vn -> ncmp27vo: 118011 -> 117996 (-15), 151540
  -> 151525 mentions. No additions, same 526 duplicates, 1389 startup
  names, 7192 sections / 3020 inputs. Still LNK1120. Next: 008BE940
  eye level, 008BE600 DPS, 008BE870 perception and 008BEA10 aggression.
  Link log SHA256: be5130c045bd92c5e70ca2c563e6608e17ecfd00605e577779e911c52059a617.

### 2026-12-27: Eye level, weapon DPS, perception and aggression

* PC 008BE600/670, 008BE870/8E0, 008BE940/9B0, 008BEA10/A80: fields
  and fallback slots 10/28/2C/30, masks 8/100/200/400 (hex). The last
  returns an integer. Checked PC call targets, compiled offsets and
  stack cleanup. The camera uses eye level and hostility uses aggression;
  the separate disposition virtual with arguments remains distinct.
* Nine units built. 12 eye, 3 DPS, 1 perception and 3 aggression calls.
  15 redirected, 4 already correctly named. All retained functions
  kept the same instructions. /Od and /O2 isolated tests passed with
  13 actor queries, including owner slot selection, null inner cache
  and a large integer aggression sentinel. No in-game verification.
* CRT checks and Gamebryo 0/0 passed. No modular inputs changed. Strict
  ncmp27vo -> ncmp27vp: 117996 -> 117976 (-20), 151525 -> 151504
  mentions. No additions. Same 526 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. Still LNK1120. Next: cache-owner slots
  7, 10, 12 and 13 and their process setters.
  Link log SHA256: bbf3448b73591e055d4df32d8e909e5c8c7a851431d6b8d2112f211f09d18870.

### 2026-12-27: Win32 actor cache refills

* Bound four more real owner overrides and setters. 008B9D20 / 008B9790
  ask ActorValueOwner slot +C for 47 / 25. 008BBE20 / 008BBEB0 ask
  slot +8 for 0 / 57 as integers. Rebuilt code confirms owner -4,
  process -40, setter destinations and masks. No other body changes.
* Three files compiled. /Od and /O2 cache tests exercise real refill
  bodies with fixture actor values, exact integer sentinels and distinct
  flags. Repeated queries reuse each stored value. CRT and Gamebryo
  0/0 passed. No modular inputs changed.
* Strict ncmp27vp -> ncmp27vq: 117976 -> 117972 (-4), 151504 -> 151500
  mentions. No additions. Same 526 duplicate names, 1389 startup names,
  7192 sections / 3020 inputs. Still LNK1120. Next: owners 5 and 6
  call 00649530 / 00649580 for Medicine and Survival.
  Link log SHA256: 799a5730537cabe6da73c40054058bbcd7824090ebc53a845c5a20d4c3e6b210.

### 2026-12-27: Skill effectiveness owner slots and formulas

* PC 008B9B70/BE0 and 008B9C10/C80 supply slots 5/6. 00649530/580
  both use 0066EF50 (clamped enum overload) with Medicine 37 / Survival
  44. Verified 01017A40 = 100.0, normalized float store, base and
  multiplier setting pairs, separate +14/+18 stores and masks 10 and
  80000000. PC default pairs are both 1.0 and 0.5.
* Three files compiled. /Od and /O2 tests used actual clamped reader,
  clamp, formulas, callbacks and setters with fixture settings, flags
  and min/max helpers. Tested -5 / 125, 25 / 50, separate invalidation
  and cache hits. ActorValue::GetFlag still unresolved in real build.
* Strict ncmp27vq -> ncmp27vs: 117972 -> 117967 (-5), 151500 -> 151494
  mentions. No additions, same 526 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 pass, no modular
  inputs changed. Still LNK1120. Next: 00406D70 and table 011D61C8.
  Link log SHA256: 94d55362a33ac245db4fe0c2668e5b3a3a98c97892aa3dd545f790e002affedb.

### 2026-12-27: Win32 actor value table lifetime and flag reads

* F839B0 constructs 011D61C8 with 0066EF90 and registers FD72E0,
  which reaches 0066EFD0 -> 0066F110. The CRT object had just four
  bytes before its neighbor. Both units now share 77 pointers (308
  bytes verified in COFF). Preserve virtual deletion at +10 before
  clearing each slot and reset 011D6154 after the loop. The same byte
  is checked and set by 0066F260; only three PC references found.
* 00406D70 reads +44 without a bounds check. Retain the int,int
  signature for existing users and use the enum implementation for
  ClampValue and 0066EEA0. Verified callers including 009072D0/380
  and both copies of 005FA180 and 00603BE0. Four units compiled,
  retained bodies unchanged except intended relocations. Win32 /Od
  and /O2 tests exercised all slots, high and combined masks, range
  checks on 0066E920, repeated cleanup with counting fixture records,
  and the existing actor queries. Not full registration or startup.
* Strict ncmp27vs -> ncmp27vt: 117967 -> 117962 (-5), 151494 -> 151481
  mentions. No added names, same 526 duplicates, 1389 startup names,
  7192 sections / 3020 inputs. CRT checks and Gamebryo 0/0 passed.
  No modular inputs changed. Still LNK1120. Next: typed 0066E920
  callers and remaining int,unsigned flag reads in player and scripts.
  Link log SHA256: 8cd0fa302b1578983754e0626071f02258ba7bd964471d95a5e9ad8bf1becfd9.

### 2026-12-27: Win32 actor value lookup and fast modifier mapping

* All 17 lookup calls in five units agree with PC 0066E920. Replaced
  the void* provider with ActorValue::GetActorValueInfo(Index); all 43
  bytes match after relocating 011D61C8. Actor reads +98, modifier
  paths +44. Verified seven flag calls including the enum overloads
  in 0093B0F0/0093B3A0 and the local actor view at 00880700.
* 00937FD0 assigns dense indices to records with flag 1 and sentinel
  77 otherwise. Matched all 24 references to 011E0618 (array), 011E074C
  (initialized byte), 011E0750 (count), including 0093795C in save.
  Win32 /Od and /O2 actor tests passed null, bounds, sparse, full,
  repeated mapping and cleanup. 14 entries rebuilt; retained machine
  code and literals unchanged, with verified target relocations.
* Strict ncmp27vt -> ncmp27vu: 117962 -> 117951 (-11), 151481 -> 151465
  mentions. No additions; 526 duplicates, 1389 startup names, 7192
  sections / 3020 inputs unchanged. CRT and Gamebryo 0/0 passed;
  255 Bethesda combinations and combined probe identical unresolved
  sets and zero duplicates vs ncmp27un. Still LNK1120. Next: remaining
  00406D70 flag reads in AI, menus and script commands.
  Link log SHA256: c0a528841e7efa5594817c4335b654be5c69b9f17709b0b76a84cfaa62bb878a.

### 2026-12-27: Win32 actor value flags across AI, menus and scripts

* Checked 00406D70 at PC callers by mask, parameter and call count.
  31 relocations now go to the enum reader; the int,int helper has no
  remaining consumers and is retired. 11 entries rebuilt. All retained
  function bytes and string literals unchanged. Includes 0092CF30,
  005BDF20 (paired checks), both StatsMenu 0x2000 filters and the
  EffectItemList 0x200 test. /Od and /O2 actor tests passed single
  bits, inverse masks and high-bit, table, mapping and cache cases.
* Strict ncmp27vu -> ncmp27vv: 117951 -> 117938 (-13), 151465 -> 151446
  mentions. No additions. Same 526 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed, no modular
  inputs changed. Still LNK1120. Next: 0066EE10 and 0066EE50 paired
  checks/notifications at 16 actor and player sites (owner +A4).
  Link log SHA256: fd2d560811f823d80839125463c31a7d1e81a5be703b976a07e784147434faef.

### 2026-12-27: Win32 actor change notification and derivation callbacks

* Verified 16 paired checks 0066EE10 / notifications 0066EE50 (+54)
  across actor, character and player, preserving owner and nullable
  source conversions (+A4). Both 0066ED60 (+4C) callers pass writable
  float output. /Od and /O2 actor tests passed handler presence,
  separate derived and modified callbacks, old value, negative delta,
  source identity, null source and missing records.
* Five entries rebuilt, 2400 retained function bodies compared, 34
  intentional call changes with no instruction or literal differences.
  Character's stale cache table also picked up eight Actor overrides
  from previous batches. PC RTTI identifies 0108695C as Character;
  slots 5-10 and 12-13 match Actor, Creature and PlayerCharacter.
* Strict ncmp27vv -> ncmp27vw: 117938 -> 117914 (-24), 151446 -> 151411
  mentions including those cache updates. No added names, same 526
  duplicates and 1389 startup names, 7192 sections / 3020 inputs.
  CRT and Gamebryo 0/0 pass; no modular inputs changed. Still LNK1120.
  Next: derivation registrations at 00643A50/00643BD0, skill 00643C90.
  Link log SHA256: 57f755237c3166ab5e3620732d92e8b26c752c5d4079332b7f4e489d1400ecfb.

### 2026-12-27: Win32 skill, class and body part providers

* PC registration 0066F260 has 13 skill callbacks (00643BD0), seven
  body-part reads (00643A50), six condition handlers (008B9240).
  Preserved all three bodies including condition strings and callees.
  0093AD60 passes true, 007DFB00 passes false then true, all with
  owner +A4. 00643C90 now uses enum clamp reads, 00643C20 and const
  005A5F40. Actor class getter PC 00884350 and caller 008ECF20 agree;
  checked slot 218 and reads +20 / +130 in rebuilt object.
* Five units rebuilt. Actor and skill tests /Od and /O2 passed with
  fixture state, attribute inputs and settings; covered rounding,
  32..45 and excluded neighbors, both derivation modes, all four tag
  positions and absent/non-character cases. Not a gameplay test.
* Strict ncmp27vw -> ncmp27vx: 117914 -> 117903 (-11), 151411 -> 151398
  mentions. No additions, same 526 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed; no modular
  inputs changed. Still LNK1120. Next: 00643BF0 primary attributes
  and base settings, indexed 32..45 from 0119B144 / 0119B17C.
  Link log SHA256: 798a4dd4f2627755eba482f9a2dd8a1441b7de8d6cf83c9ce5db85e4eb8ed121.

### 2026-12-27: Win32 skill attributes and base settings

* PC 00643BF0 indexes 0119B144 and 0119B17C by 32..45. The actual
  arrays start at 0119B1C4 / 0119B1FC; use slot skill minus 32. Matched
  all 14 attributes, setting addresses and names to fnv_game_floats,
  including zero defaults 1539/1540/1541. COFF table has all 14
  pointers in order. 00643C90 and both 00603BE0 copies use the enum
  signature. Both NPC copies check 0047F060 and const 005A5F40.
* Five entries rebuilt, retained instructions unchanged. /Od and /O2
  skill tests passed with distinct fixture settings for each skill,
  live Medicine value change, bounds, modes, tag and condition cases.
* Strict ncmp27vx -> ncmp27vy: 117903 -> 117900 (-3), 151398 -> 151393
  mentions. No additions, same 526 duplicates, 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed, no modular
  inputs changed. Still LNK1120. Next: 0047F060 and 005A5F40 remaining
  enum and menu callers, including both 0047F020 training copies.
  Link log SHA256: ad3854a12f183a6633fc9afb3fc7e871e40521840f774c26c717817193bcfe69.

### 2026-12-27: Win32 skill classification and player tag checks

* Moved the 0047F060 implementation to ActorValue::IsSkill(Index).
  Signed [32,46) check, 22 calls in the checked objects, including the
  two source copies each of 0047F020 and 00603BE0. PC 00753B10,
  00753EA0, 007543C0, 00785AA0, 005A5E90, 005D9670 pass the index
  by value, load 011DEA3C, call 00884350 then const 005A5F40. Kept
  each existing global reference; this does not resolve player storage.
* Eight units, 1615 old COFF bodies including the renamed predicate.
  Unchanged instructions and literals; five predicate, six class and
  six tag call relocations changed. /Od and /O2 skills and actor cache
  tests passed including indexes -1..77 and all four tag slots.
* Strict ncmp27vy -> ncmp27vz: 117900 -> 117892 (-8), 151393 -> 151372
  mentions. No additions, same 526 duplicates, 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed, no modular
  inputs changed. Still LNK1120. Next: verify remaining PC7d::GetClass
  callers in LowProcess and CharGenMenu, including class skill writes.
  Link log SHA256: 6b2efe4b33d0fc033d2d2459470e460a495a180c1e9ac08a7c46e6cf84ad46de.

### 2026-12-27: Win32 actor class reads and tagged skill writes

* PC 0090D240 uses the supplied Actor for 00884350 then 005F6E60
  (guard bit 2 at +54). 00754530, 007537B0 and 005D95D0 call
  00884350 and 005F6E80. Menu close retains the unused class read
  before 005D9660 (returns 4) and passes slot and -1 to the setter,
  not the class getter. Left the shared constant's graphics uses alone.
* Three Win32 entries: 1173 COFF functions, no instruction or literal
  changes, five class getter and two setter call targets corrected.
  Checked setter writes +44 + 4*slot, marks change 2 via slot +48,
  returns with 8 bytes popped. /Od and /O2 extracted-method tests
  cover each slot, untouched neighbors, rejected 46, and clearing.
* Strict ncmp27vz -> ncmp27wa: 117892 -> 117886 (-6), 151372 -> 151365
  mentions. No additions, same 526 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed, no modular
  inputs changed. Still LNK1120. Next: 005F6E60 callers at 008ECF20,
  0091DED0, 008BED50 and 0055D760. Do not conflate the actor-base
  class read in 005A10B0 with Actor::Actor_GetClass.
  Link log SHA256: 871c5ea3f5d8d1afed0e649b0801b332cf0755998a2b1fdc23aa3e83a2865818.

### 2026-12-27: Win32 guard checks on live actors

* PC 008ECF20, 0091DED0, 008BED50 and 0055D760 call 00884350
  then 005F6E60. Preserve the class null check in the last routine.
  Ingredient header was emitting IsGuard in 788/789/790; moved its
  body to the manifest owner (789). Seven rebuilt units, 1217 prior
  bodies, only those two extra copies removed. Retained instructions
  and literals unchanged, three getter and four guard targets changed.
* Win32 /Od and /O2 skill tests exercised the real IsGuard method
  against all 256 flag bytes through the actor fixture. The compiled
  owner still reads +54 and masks 2. No in-game test.
* Strict ncmp27wa -> ncmp27wc: 117886 -> 117879 (-7), 151365 -> 151358
  mentions. Duplicates 526 -> 525 (960 -> 958 mentions), no additions.
  Same 1389 startup names, 7192 sections / 3020 inputs. CRT and
  Gamebryo 0/0 passed; no modular inputs changed. Still LNK1120.
  Next: NPC record +130 read 00502430 and paired 00601C70 writes.
  Link log SHA256: 492e17b8003305db08de7bbeef9025fc9af638fa9165f739d2a308fb856303c5.

### 2026-12-27: Win32 NPC class slot, scripts and player persistence

* PC 00502430 returns the +130 pointer; new TESNPC getter matches all
  20 bytes. No change to the unrelated MiddleHighProcess getter or
  00884350. Aligned 14 NPC class reads, including both 00603BE0 copies,
  the door NPC check and both reads at 005A10B0. Class condition callers
  0059F730, 005C7730 and 005C7A30 target 0059F180 with TESObjectREFR.
* Matched player save-size/save/load 00954D40/00955620/00956F70 to
  004181E0 -> 007AF430, preserving version 2C checks. Template and
  load writes call 00601C70 (store before virtual +48 with 400).
  Generated +130 and template adjustment 30 checks active. Seven
  units, 1787 retained bodies unchanged, 31 intended call relocations.
* Isolated skill tests caught uninitialized flags in the second class
  fixture under /O2; initialized the fixture, repeated /Od and /O2 twice.
  Passed including class identity/type, null and repeated writes, flag
  and change-order checks. Actor cache tests passed both modes. No
  in-game save/load test.
* Strict ncmp27wc -> ncmp27wd: 117879 -> 117867 (-12), 151358 -> 151340
  mentions. No additions, same 525 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed; no modular
  inputs changed. Still LNK1120. Next: remaining player class ID,
  size and save/load helpers around the 2C branch.
  Link log SHA256: 0c037d7e41e072f1b591feb940dfc91dbaf216fdede647061ef56fee0bc7dd66.

### 2026-12-27: Win32 player custom class IDs and numeric form reads

* PC save-size, save and load (00955514, 00956D6F, 009586AE) each
  access 011D0A9C via 0043D4D0, read a dword, then call 004615A0.
  Generic Get() had become String() even for iPlayerCustomClass.
  Select by catalog type. Checked the catalog against the supplied PC
  image (350 integers, 1317 strings, 285 indexed strings). All three
  call the existing TESDataHandler class lookup now. Routed 17 load
  and 10 additional verified 004839C0 reads to the numeric registry.
* Eight Win32 units, 1118 bodies retained. One load changed movsx byte
  to mov dword. All 1659 instructions checked by position including
  branch targets, 355 relocations still in order. /Od and /O2 tests
  exercised all three generated ID reads plus native lookup bodies
  against a fixture map, including absent, wrong-type and same-low-byte
  cases (141379 / 141635). Not an end-to-end save test.
* Strict ncmp27wd -> ncmp27we: 117867 -> 117862 (-5), 151340 -> 151331
  mentions. No additions, same 525 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed, no modular
  inputs changed. Still LNK1120. Next: 005F6ED0, 005F6F70 and 005F7050
  size, save and load operations for the class payload.
  Link log SHA256: 9077434ff1546e275919a9337d38d2061d7b7438269cec7a9fa41706e1011bcd.

### 2026-12-27: Win32 player class legacy record

* 005F6ED0, 005F6F70 and 005F7050 now operate on TESClass. Use the
  28 bytes at +44h and the name and texture strings at +1Ch and +30h.
  PC size counts full lengths; writing narrows each length to one byte.
  Loading a zero length leaves that component alone.
* Five units compiled. Of 675 original bodies, three detached providers
  were replaced. Other bytes unchanged, only the three caller targets
  redirected. Class record tests passed 30 cases per mode (/Od and /O2)
  with real cursor and string code, including 255/256, wire bytes, cursor
  position and sentinels. Class ID and actor skill regressions passed.
  This does not establish a complete save/load cycle in game.
* Strict ncmp27we -> ncmp27wf: 117862 -> 117858 (-4), 151331 -> 151322
  mentions. No additions, same 525 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed, no modular
  inputs changed. Still LNK1120. Next: verify the 0084E3A0 form ID
  calls in the player writer separately from other +0Ch fields.
  Link log SHA256: 6c8c795c473a20072be5ab93d856de53dc18cabede356d89b3ed217456eea9ac.

### 2026-12-27: Win32 player save form IDs and version 6F map

* 00955620 has 24 calls to 0084E3A0. Route 23 pointer reads to
  TESForm::GetFormID. The other receiver and the count in 00954D40
  are the map embedded at +854h. 009383D3 calls 0096A280, RTTI at
  the 0108B474 table confirms NiTMap<unsigned int, unsigned char>.
  Use its count at +0Ch, not the old local count at +0.
* Both units compiled, 353 bodies retained. Checked caller relocations:
  23 real form reads, two count loads and the shared Gamebryo iterators.
  First position matches all 75 PC bytes. Next has the same 60
  instructions accounting for two swapped stack slots. /Od and /O2
  passed class ID checks and the generated map writer with captured
  stream calls: empty, colliding, updated, repeated and cleared entries.
  Does not exercise form-ID remapping inside the stream.
* Strict ncmp27wf -> ncmp27wg: 117858 -> 117853 (-5), 151322 -> 151317
  mentions. No additions, same 525 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed, no modular
  inputs changed. Still LNK1120. Next: 0095813A and 009581C9 map
  clear and insertion during load.
  Link log SHA256: 8b6acdd61582cfefde2bd7b43648ca85afe6e997d08d0617c81610290eb3871f.

### 2026-12-27: Win32 version 6F player map load

* Reuse the same map on load. PC 0095813A / 009581C9 clear it and
  consume each remapped unsigned ID and byte, ignoring ID zero. Check
  +854h and +878h separately and keep the intervening tail untouched.
  Checked 00438AF0 clear/delete and 0084D310 hash/equal/new/set slots,
  count and byte assignment. 350 existing bodies retained byte-for-byte
  with just two redirected calls in the rebuilt unit.
* /Od and /O2 passed both generated loops with fixture ID streams,
  including repeated keys, zero-ID alignment and clearing prior entries.
  These tests do not implement or validate the missing ID remapper.
* Strict ncmp27wg -> ncmp27wh: 117853 -> 117851 (-2), 151317 -> 151315
  mentions. No additions, same 525 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed, no modular
  inputs changed. Still LNK1120. Next: the 008DF040 version byte and
  00484CE0 / 00484D00 raw transfers, separate from the ID remapper.
  Link log SHA256: 84be3fffa28742614553bca7767eaf81990607550fadff7892bc01e4401a2f57.

### 2026-12-27: Win32 player save version and block predicate

* PC 008DF040 reads the unsigned byte at +80h. 00862110 checks the
  singleton for [31,90), not a generic loading flag. Reuse the getters
  for 25/25/40/4 version reads and 2/4/4/0 block checks across size,
  save, load and init. Six 0085A520 writes use the same singleton and
  raw transfer method 008579B0. Preserved 0047C850 as a distinct call.
* Four units, 733 bodies with identical code bytes and relocation
  positions before binding, including the moved block predicate. First
  trial exposed two 004FD3E0 receivers still using a private declaration.
  Rebuilt with those on the same slot. Tested all 256 versions with a
  different receiver, class payload, map loops, ID and skill checks in
  /Od and /O2. Not a full save or startup run.
* Strict ncmp27wh -> ncmp27wj: 117851 -> 117842 (-9), 151315 -> 151284
  mentions. No additions, same 525 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed, no modular
  inputs changed. Still LNK1120. Next: 00484CE0 / 00484D00 raw form
  transfers; keep 00484D20 / 00484D40 ID remapping separate.
  Link log SHA256: a0006c4f7eef89899391a32422d8bbb3f5ab294b9f7836d8ce4c7cbbe531c0d0.

### 2026-12-27: Win32 TESForm raw stream transfers

* 00484CE0 / 00484D00 forward to 008579B0 / 008579E0 using 011DE45C.
  Replaced detached owners with TESForm methods. The PC and generated
  player routines agree on the order of 70 writes, 73 reads, six direct
  transfers each way and 25 ID calls each way. Left ID remapping separate.
* Three units, 534 bodies with code and relocation positions preserved
  including both moved wrappers. Map loops now use the real raw wrappers
  and cursor, with test-only identity ID streams. Map, class ID, version
  and class record tests passed /Od and /O2. Not an in-game save test.
* Strict ncmp27wj -> ncmp27wk: 117842 -> 117835 (-7), 151284 -> 151276
  mentions. No additions, same 525 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed, no modular
  inputs changed. Still LNK1120. Next: numeric ID array growth and
  00857A10 / 00857AA0 stream operations.
  Link log SHA256: 517498636ec7bfadc8f8f0ef5917bea361a556e8fa3e01a77a69410243e703d6.

### 2026-12-27: Win32 remapped save IDs and large scalar array

* TESForm 00484D20 / 00484D40 now forward to 00857A10 / 00857AA0.
  Keep generated IDs intact, map table entries through 00861B70 / 00861C00,
  and distinguish whole-word saves from loads that copy partial tails and
  report lost nonzero IDs. Preserve the PC index > size check. The unsigned
  array now uses the Gamebryo allocator and effective element counts.
* Rejected ncmp27wl: two old wrapper names still had consumers. Traced
  those 19 calls in six additional files. Across 13 rebuilt units, 1143
  retained external bodies have unchanged code bytes. The replacements
  cover 35 reads, 34 writes and 11 location lookups. Player map, real ID
  remapping, growth, lost IDs and stream boundary tests passed /Od and /O2
  with fixture manager setup. Not an in-game save test.
* Strict ncmp27wk -> ncmp27wm: 117835 -> 117823 (-12), 151276 -> 151260
  mentions. No additions, same 525 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: trace numeric array construction, ownership and initial zero slot
  in the save manager before replacing its detached views.
  Link log SHA256: a4c4d3518cce70224ef0d71dc864700bb3de97b59de6b78bdd8889b4604dea77.

### 2026-12-27: Win32 save manager ID table lifetime

* 00856380 publishes the manager at 011DE45C, then constructs separate
  100/50 and 5/1 unsigned tables, seeding both with zero. 00856870 clears
  each before virtual deletion. 00863DB0 matches all 80 PC bytes; this
  is not the reference-releasing RemoveAll at 00A64250.
* 188 prior function bodies preserved across two units. Five offsets
  checked. Player map /Od and /O2 ran the generated table setup/teardown
  snippets and verified capacity, untouched slack and reuse. Other save
  manager dependencies remain; no complete manager or game startup test.
* Strict ncmp27wm -> ncmp27wn: 117823 -> 117819 (-4), 151260 -> 151256
  mentions. No additions, same 525 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: 00861C60 / 00861CD0 world-space indices.
  Link log SHA256: 798e67a7be3780f376088f2dba56adc3407a6daa2da9c2d2098dc3da4b427245.

### 2026-12-27: Win32 world-space ID table

* 00861C60 / 00861CD0 read the second large scalar array (+7C).
  Store whole IDs even in the FF range. Use unsigned short indices for
  both record formats. Preserve the PC greater-than guard and truncation.
  Matched two calls in 0085A520 and two in 008627B0. Across two rebuilt
  units the other 216 bodies retained their code bytes.
* Player map /Od and /O2 passed repeated IDs, independent storage,
  growth from five to six, equality with spare storage, rejection above
  size, index 65535 and truncation at 65536. Not an in-game save test.
* Strict ncmp27wn -> ncmp27wo: 117819 -> 117814 (-5), 151256 -> 151250
  mentions. No additions, same 525 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: 00861D10 writes both ID arrays via 00857B50; check simulation
  mode and the file writer before replacing the detached declarations.
  Link log SHA256: bea9bd7b95a8bf1769c69c6eb4483e9664e4054b25d60e8118e54c7b244cabfe.

### 2026-12-27: Win32 save file and buffer writes

* Moved 00857B50 and 008586A0 to TESSaveLoadGame's existing untyped
  WriteFile and SaveBuffer. Matched 54 writes in eight PC routines and
  nine buffer forwards in four, retaining the two singleton reads in
  SaveGame. 00861D10 now reads both arrays directly. 166 unchanged
  bodies in unit 1110 apart from relocations; both moved methods and
  the table writer checked separately. 0047C850 returns false on PC.
* /Od and /O2 used BSFile in a temporary directory with the game
  allocator. Confirmed file bytes, table statistics via test observer
  and callback short-write result/position. Not a whole save game.
* Strict ncmp27wo -> ncmp27wp: 117814 -> 117802 (-12), 151250 -> 151238
  mentions. No additions, same 525 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: 008586D0 thumbnail buffer and 00860E20 header file reads.
  Link log SHA256: 92063998aa173468a3c6621b1aa7fb760ab090cef9f54ef79c776879959f6458.

### 2026-12-27: Win32 save header and thumbnail input

* 00860E20 uses the shared ReadFile for seven calls. Replaced an empty
  private reader and its thunk with 008586D0 LoadBuffer -> 00857BA0.
  00860390 uses the current receiver for 13 raw reads and four advances,
  and 011DE45C for seven version checks; the header uses two more.
  All 255 retained bodies match in both rebuilt objects except targets.
* test_x86_save_files passed /Od and /O2 with the rebuilt headers,
  including BSFile short transfers, EOF, untouched adjacent bytes and
  the table bytes read back from disk. Not a complete thumbnail decode.
* Strict ncmp27wp -> ncmp27wq: 117802 -> 117795 (-7), 151238 -> 151231
  mentions. No additions, same 525 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: reset version fields at 008620F0 and 00856850.
  Link log SHA256: 31a4ebe7de0040a0af3bfd7df6e5efff6ad678bc4d4aa3802b95c6ee92c0cb93.

### 2026-12-27: Win32 save version initialization and reset

* 008620F0 sets the major and minor fields (0, 125); 00856850 copies
  the minor byte into the current version. Exact PC matches (25 and 26
  bytes). Six copy and four initialization calls in six routines; the
  remaining 167 bodies in unit 1110 retained code bytes. SaveGame reads
  the version from this, Interface_GetSaveSize from 011DE45C.
* test_x86_save_files /Od and /O2 passed 256 version cases, adjacent
  flag preservation and the BSFile regression, using generated headers.
* Strict ncmp27wq -> ncmp27wr: 117795 -> 117787 (-8), 151231 -> 151223
  mentions. No additions, same 525 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: shared raw cursor read at 008579E0 across 20 more units.
  Link log SHA256: 2212696b173814f327519d0176eee8be4f4fad7be2367896b335a285d89be1c3.

### 2026-12-27: Win32 legacy typed read callers

* Traced 49 ReadTypedData calls to PC 008579E0 in 23 functions. 48
  load the singleton at 011DE45C; 0085EFC0 uses this. Preserved the
  always-false attribute branch at 00480240. Book TESFile reads and
  BGSLoadGameBuffer overloads remain separate. All 799 prior bodies
  match across 20 units; only the 49 method and 13 global targets differ.
* /Od and /O2 tests ran the AI and value readers over all 16 low flag
  combinations, verifying destination bytes and cursor movement along
  with the version and BSFile regressions. Not full save restoration.
* Strict ncmp27wr -> ncmp27ws: 117787 -> 117781 (-6), 151223 -> 151198
  mentions. No additions, same 525 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: distinguish remaining 008DF040 version checks from raw transfers
  and verify queued buffer ownership.
  Link log SHA256: f69df9e391e8c759459c95add9e6b96737576b5b80d4acf0fa7c2d1354685546.

### 2026-12-27: Win32 version reads in legacy save records

* 184 reads across 29 units call 008DF040 on 011DE45C, verified per
  containing PC function, including both LowProcess routines in 0368.
  1962 retained bodies match; only those calls and 143 singleton targets
  changed. Preserved the distinct 0055F5B0 check in 00926000.
* test_x86_save_files /Od and /O2 checked the generated inactive sequence
  size/save/load methods on all 256 versions. Below 113 the second offset
  wins (24 bytes); at 113 and above there is one offset (20 bytes).
  Both runs included BSFile, reset and raw flag regressions. Not playback.
* Strict ncmp27ws -> ncmp27wt: 117781 -> 117759 (-22), 151198 -> 151146
  mentions. No additions, same 525 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: 0055F5B0 reads revert state +48, distinct from the loading flag.
  Link log SHA256: 1b2bac4d68105175b40b4bc7f738c5d2486a1faf2c9db40078e49e0adc6d6002.

### 2026-12-27: Win32 save revert state and actor access

* Verified 16 calls to 0055F5B0 separately from 0047C850 (loading)
  and 008DF040 (version). The revert test uses the full word at +48h
  on 011DE45C, returning a bool in AL. Actor initialization at 008AA4C0,
  not its short 008D3380 wrapper, accounts for four of the version reads.
  Across 12 objects, 5027 retained bodies match; changes are to relocation
  targets for the singleton, 16 revert, 5 loading and 4 version calls.
* Win32 /Od and /O2 save tests checked zero, 1, 100h, 80000000h and
  FFFFFFFFh with unchanged state, plus AI, value, version and BSFile
  regressions. This is not an in-game load.
* Strict ncmp27wt -> ncmp27wu: 117759 -> 117736 (-23), 151146 -> 151119
  mentions. No additions, same 525 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: verify ownership at 00858600 and 00858700 separately from
  the size-prefixed queued buffers at 0085EF80.
  Link log SHA256: 7f2ed25009fa02fcc0422777f88e055c179fe32a92facc5146a414893e9cf590.

### 2026-12-27: Win32 temporary save buffer lifetime

* 00858600 and 00858700 now belong to TESSaveLoadGame. Seven PC
  routines use 11 allocations and 11 releases, not necessarily paired
  in each routine. All 167 other bodies retained their bytes, changing
  only these 22 call targets. The two moved bodies also retained their
  bytes, with the release now calling the native unsized delete for
  00401030. The PC create routine uses different stack-local positions.
* test_x86_save_files /Od and /O2 with native global operators checked
  1, 37 and 65536 bytes, previous context restoration and release of
  the original block after a real cursor read. The harness traps error
  reporting; allocation failure and full saves were not tested.
* Strict ncmp27wu -> ncmp27wv: 117736 -> 117724 (-12), 151119 -> 151107
  mentions. No additions, same 525 duplicates and 1389 startup names,
  7192 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: verify the save diagnostics and 0040FBE0 separately. Queued
  buffers at 0085EF80 do not publish the temporary cursor.
  Link log SHA256: 2cf5530017b7db3923b2a2a7df0075718769501e8a73ca9ffdda1312bae53826.

### 2026-12-27: Win32 retail ProgramFlow and folded operations

* PC 0040FBE0 returns immediately (55 8B EC 5D C3). Checked 130
  previously unresolved calls in their containing PC routines, including
  the lock at 0040FC6D reached through 00A5A040, the two spell-list
  messages and both overloads in the startup trace. No caller consumes
  a result. Keep fixed-width path and byte operations distinct from
  text varargs: 006D5490 passes single floats, 00540860 a trivial tag.
* 48 objects (47 in ncmp27ww, spell list in ncmp27wx) retained all
  9919 external function bodies byte-for-byte. 117 message calls,
  39 no-argument calls (32 already bound), four path and two byte-range
  calls. Six emitted implementations match the five PC bytes. Checked
  relocation changes separately from compiler-generated names and paths.
* test_x86_save_files /Od and /O2 compiled the real overloads separately,
  exercised 1024 rounds with side effects and ran save regressions. All
  255 Bethesda combinations remained duplicate-free. Only groups with
  BSMenu changed, replacing three imports with two provided by interface
  unit 433 outside the modules. Eight: 5599 -> 5598; with Gamebryo:
  5492 -> 5491. Standalone Gamebryo 0/0, CRT passed.
* Strict ncmp27wv -> ncmp27wx: 117724 -> 117683 (-41), 151107 -> 151042
  mentions. No additions, same 525 duplicates. Six-hop startup 1389 ->
  1387 (message and game reset, depth four), 7193 sections / 3020 inputs.
  Still LNK1120. Next: verify the four save message formats and the
  DebugPrint and SaveLog callers in alarm package and player saves.
  Link log SHA256: 16f541082433cb025b410e48ff8426638c1cb698aa5b1e4889b021bb289c95f5.

### 2026-12-27: Win32 save message arrays and diagnostic callers

* 42 PC references push 01012CB0, 01012C78, 010153A0 or 0101536C
  directly before 0040FBE0. The save manager now owns four read-only
  arrays (82/49/79/46 bytes including NUL), checked against the PC data.
  Eleven calls labeled DebugPrint, SaveLog, VDebugPrint or SaveSizeDebugPrint
  target that same PC routine, including 0080049F in VATS.
* 19 units, 2769 existing bodies byte-identical, only those 53 references
  changed. No module inputs changed. test_x86_save_files /Od and /O2
  exercised both format variants and repeated the allocator/file tests.
* Strict ncmp27wx -> ncmp27wy: 117683 -> 117651 (-32), 151042 -> 151001
  mentions. No additions, same 525 duplicates and 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: 01015318 is a distinct save block warning; verify its calls to
  005B5E40 instead of treating it as ProgramFlow.
  Link log SHA256: 29b3e989e634a9127404e17df863cfe45f6d1ea1d8be0c6dcba14a2475c227b0.

### 2026-12-27: Win32 oversized save block warnings

* Ten PC calls pass the 83-byte 01015318 message to 005B5E40 along
  with the source file and line. Verified all ten triples. Three other
  HighProcess calls (008D9942, 008F7AC1, 008F7D62) pass one string
  without consuming a result; use the shared header there as well.
* Ten units, 1133 existing bodies unchanged, compiled string verified
  through the NUL byte. test_warning_trace passed /Od and /O2 with
  trace off and on: silent by default, optional literal message with
  percent placeholders intact. No module inputs changed.
* Strict ncmp27wy -> ncmp27wz: 117651 -> 117642 (-9), 151001 -> 150986
  mentions. No additions, same 525 duplicates and 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: distinguish save cursor reads at 00825C00 from other +14h
  getters and verify 00857AA0 numeric ID loads against the existing stream.
  Link log SHA256: c74da9a1554850bfb7e4b8818872005f34fa62a8245a1ff2964fbe3a2b875d5f.

### 2026-12-27: Win32 save cursor reads

* Matched 77 PC calls to 00825C00 on the manager at 011DE45C across
  13 units. Read m_pBuffer at +14h via GetCurrentPosition; preserve
  the callers' typed pointer views and Win32 record-length subtraction.
  Other receivers sharing the same offset are not save cursors.
* All 2608 existing bodies retained their instruction bytes. Only the
  77 call and 63 manager relocations changed targets. test_x86_save_files
  passed /Od and /O2 including repeated reads, advance and cleanup.
  No modular inputs changed.
* Strict ncmp27wz -> ncmp27xa: 117642 -> 117636 (-6), 150986 -> 150970
  mentions. No additions, same 525 duplicates and 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: 00857AA0 numeric ID reads separately from raw transfers.
  Link log SHA256: 072b32291c5b32bfc9dfde93a6bcc80e3e0e353d1d5f1f3df6b0aa2a3b04b7ab.

### 2026-12-27: Win32 remapped numeric IDs and loading form headers

* ncmp27xb: 63 calls to 00857AA0 in 21 units use the manager from
  011DE45C. Preserve AL (nonzero ID lost) in actor packages, summoned
  creatures and idle animation. Also verified all 37 manager accesses
  in 004972A0 and 0049A1C0, including the sequence skip at 00857BD0.
  No instruction byte changes in 3325 existing bodies. Cleared 22 names
  but moved one header reference onto an existing unresolved getter.
* ncmp27xc: 31 PC reads at 004FD3C0 with that same manager. Borrow the
  loading header at +84h, not the saving header at +88h. The Win32
  implementation matched all 20 bytes. Fourteen rebuilt units, 963
  existing bodies unchanged, three further names gone. No module inputs
  changed. test_x86_player_map and test_x86_save_files passed /Od and /O2,
  including remap loss and distinct null/non-null header slots.
* Strict ncmp27xa -> ncmp27xc: 117636 -> 117611 (-25), 150970 -> 150923
  mentions. No additions, same 525 duplicates and 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: check remaining typed header readers individually; actor,
  HighProcess and idle animation also use 011DE45C, unlike projectile code.
  Link log SHA256: 5dce0c3f7ab4cef02532f2dc34387f8f6cb8f6933235ad9cf6b2801ae6d31326.

### 2026-12-27: Win32 typed header readers and quest save stream

* 20 further PC calls to 004FD3C0 in ten units use 011DE45C; kept
  other receivers separate. BaseProcess's 008D0BC0 entry was checked
  directly at 008D0C10 and 008D0D04. Quest 0060DBA0/0060DD50 use the
  same manager for 16 accesses but read the saving header at 004FD3E0.
* Both borrowed getters match the original 20 bytes each. The 4491
  existing bodies in 11 rebuilt units retained their instruction bytes.
  test_x86_save_files passed /Od and /O2 with independent live and
  cleared load/write slots. No Bethesda or Gamebryo module input changes.
* Strict ncmp27xc -> ncmp27xd: 117611 -> 117596 (-15), 150923 -> 150906
  mentions. No additions, same 525 duplicates and 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: 16 more 004FD3E0 save-manager calls, including LowProcess
  0090F9E1 and 0090FC9C. Do not combine world-space or audio receivers.
  Link log SHA256: 9297faa49971e0f61b4a425803479266f73567785e647094fb71ad43e6c73456.

### 2026-12-27: Win32 saving diagnostics and reaction records

* 40 calls in 25 units use 004FD3E0 on 011DE45C. Keep TES world-space
  and unrelated receivers untouched. Verified the two LowProcess entries
  directly and compared each PC call count with rebuilt object references.
* 0048C640: replaced the conflicting reaction stream view. All 14 calls
  match PC order, including four raw transfers and one remapped ID.
  All 5471 existing bodies retained their instruction bytes; 47 manager
  references changed targets. test_x86_save_files and test_x86_player_map
  passed /Od and /O2. No module inputs changed.
* Strict ncmp27xd -> ncmp27xe: 117596 -> 117569 (-27), 150906 -> 150869
  mentions. No additions, same 525 duplicates and 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: 00857A10 ID writes. Check integer-typed source pointers and
  preserve the instance receiver at 00858508 rather than using the global.
  Link log SHA256: 571d62136d5468f53a2ab69937b75772a05603874608bc83df1adcbbefe70703.

### 2026-12-27: Win32 numeric ID writers

* PC 00857A10: 33 destination calls across 16 rebuilt units. Pass the
  source address and unsigned size, not an integer data value. 00858508
  reads the incoming instance saved at [ebp-20h]; other calls use the
  global manager. Verified LowProcess directly at 0090FB86, 0090FBE5,
  0090FC14, and shader effect writes at 008220E3 and 00822102.
* 687 existing bodies retained their instruction bytes. Changed 33 call
  and 22 manager references. test_x86_player_map and test_x86_save_files
  passed /Od and /O2. No modular inputs changed.
* Strict ncmp27xe -> ncmp27xf: 117569 -> 117563 (-6), 150869 -> 150851
  mentions. No additions, same 525 duplicates and 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: GetHitSound on manager views shares 004FD3E0 with world-space
  reads at 004A9050 and 009ACD00; preserve the two different globals.
  Link log SHA256: 31a1da5e42c1d663392d8c4bc5a29c3bcfa3d650cbbd71f23660bd59c421d60f.

### 2026-12-27: Win32 separate TES world and saving-header reads

* PC 004FD3E0: 19 calls load 011DE45C (saving header); scene budget
  004A907A and distant explosion 009ACD28 load 011DEA10 (world).
  TES::GetParentWorldSpace now reads pWorldSpace at +88h, matching
  the 20 PC bytes. Leave the combat controller's +88h separate.
* Rejected ncmp27xg: including TES.h first changed SceneInfo NiNode
  names. Preserved its forward declaration; all 1161 existing bodies
  and exports retained in 14 rebuilt units. test_x86_save_files passed
  /Od and /O2 with distinct slots, cleared and live. No module changes.
* Strict ncmp27xf -> ncmp27xh: 117563 -> 117559 (-4), 150851 -> 150830
  mentions. No additions, same 525 duplicates and 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: 0099A391 uses the controller's queued procedure. Verify combat
  detection callers before removing the remaining TES::GetHitSound name.
  Link log SHA256: 31a390db0546ecb3275a0017000a18e510c295d7a4649e6c9e84e53ea223d165.

### 2026-12-27: Win32 world and combat detection receivers

* At 004FD3E0 the receiver matters. Ten TES calls now use the current
  world getter; SceneGraph also reads it twice (008786E4/F3) before
  the terrain query. CombatState 0099A391 instead reads the controller's
  queued procedure at +88h. Both group variants use actor slot +428h,
  target +C0h and state +9Ch. Verified two actor arguments, ret 8,
  type slot +34h and the +10h cover state test (0099A3E0) in Win32 code.
* Ten units rebuilt. test_x86_detection passed /Od and /O2 on isolated
  records, including non-current targets, signed counts, current vs queued,
  three procedure types and all eight states. Save/file regression passed
  both modes. No module inputs changed. CRT checks and Gamebryo 0/0 passed.
* Strict ncmp27xh -> ncmp27xi: 117559 -> 117553 (-6), 150830 -> 150816
  mentions. No additions; identical 525 duplicate and 1387 startup names,
  7193 sections / 3020 inputs. Still LNK1120. Next: distinguish the TES
  interior (+34h) and sky (+68h) reads before changing other receivers.
  Link log SHA256: 4714c26623ea3cab40c4db26e3aa8f063533b03291f35babb24c240d44daa236.

### 2026-12-27: Win32 TES cell, sky and terrain root

* TES::GetInteriorCell and GetSky match PC 005F36F0 and 008D8520 (17
  bytes each); confirmed the existing callers, redirected 4 more cell
  and 9 sky reads. Do not bind package +34h or actor +68h to TES.
* 00878701 / 00454A8C test the terrain root at +4, not the LOD scene
  nodes. LeaveInterior's world, terrain, update and morph calls match
  0045447C-004544AD and 00454A7E-00454A8C. All 2447 existing bodies
  retained their instruction bytes across nine units; 22 call targets
  changed. test_x86_save_files /Od and /O2 passed including independent
  sky/interior and terrain root fixtures. No module input changes.
* Strict ncmp27xi -> ncmp27xj: 117553 -> 117545 (-8), 150816 -> 150797
  mentions. No additions. Same 525 duplicate names, 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: TESPackage_Save 006738B0 reads an idle collection, not a cell.
  Link log SHA256: b75001fb2eaea051384b7227b54334475d94c5b91eef3e3f1948c2cbb2010050.

### 2026-12-27: Win32 idle collection serialization

* 006738B0 reads the package's +34h pointer twice through 005F36F0.
  005E7ED0 instead passes the embedded collection at +30h. Both use the
  existing 004799F0 writer with ECX. Three rebuilt units: 186 existing
  bodies unchanged, four references redirected. No module inputs changed.
* test_x86_idle_save /Od and /O2 passed all byte-sized counts, alternating
  nulls, full-width IDs and IDLF/IDLC/IDLT/IDLA order at the recording
  sink. Not a file round trip. Next: 00485710 passes element count,
  not bytes, to 00485750. Verify the typed and C-linkage callers.
* Strict ncmp27xj -> ncmp27xk: 117545 -> 117542 (-3), 150797 -> 150794
  mentions. No additions, same 525 duplicate names, 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Link log SHA256: 25d979fc9f32719cbeb2ae2d7409cf0ba4b0d7034b3a8555bed5dde9b2665d8f.

### 2026-12-27: Win32 typed form array writer

* 00485710 -> 00485750 -> 00485990 takes a tag, borrowed data and a
  32-bit element count; only the worker scales by four. All 27 PC calls
  and their tags checked in 14 callers. One shared declaration removes
  six spellings, including ExtraSave and the C-linkage staging call.
  All 2452 bodies including both providers retained instruction bytes.
  The worker now calls the existing typed AppendChunk on both paths.
* test_x86_idle_save passed /Od and /O2 with the production wrapper
  and worker up to a recording AppendChunk boundary, 0-255 idle counts,
  direct and endian-copy paths, source preserved and scratch released.
  This does not exercise the full plugin file writer. No module changes.
* Strict ncmp27xk -> ncmp27xl: 117542 -> 117536 (-6), 150794 -> 150780
  mentions. No additions; same 525 duplicates, 1387 startup names, 7193
  sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: audit _AppendChunk and the pointer-typed 00485990 callers.
  Link log SHA256: 4cf986f30f831125fa7c75eda7e0780e3e112bc781de7f3f71e83793e1b64191.

### 2026-12-27: Win32 AppendChunk callers

* 00485990 takes a 32-bit tag, borrowed bytes and byte count. All 92
  formerly unresolved calls in 46 units now name the existing writer.
  Checked PC calls and tags including 0058F131 (12-byte impact record),
  0052F250's channel tag and the two scalar tag arguments. All 4886
  previous bodies retained instruction bytes. No module input changes.
* test_x86_idle_save /Od and /O2 passed up to its recording sink.
  Not a runtime test of AppendChunk itself. Next: verify the production
  six-byte header, XXXX boundary and shared buffer at 011C54CC/D0.
* Strict ncmp27xl -> ncmp27xm: 117536 -> 117524 (-12), 150780 -> 150731
  mentions. No additions; identical 525 duplicates, 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Link log SHA256: 6b9fd2732520bf803b04a0a180c70bde0472d0a99f1e85cf3ef4eb39a6eddf3a.

### 2026-12-27: Win32 save byte-order getter

* 00401500 returns the byte at 011C54BA in AL, not a normalized bool.
  One zero-initialized owner; 260 redirected reads and 14 existing calls.
  Compared 6020 existing bodies across 90 units: unchanged instruction
  bytes. The impact serializer uses one local swap rather than the PC's
  two; this verifies the getter, not the entire serializer.
* test_x86_idle_save /Od and /O2 passed all 256 byte values and idle
  serialization up to the recording sink. Next: test the actual writer.
* Strict ncmp27xm -> ncmp27xn: 117524 -> 117508 (-16), 150731 -> 150648
  mentions. No additions; same 525 duplicates, 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Link log SHA256: 94008123659ac0a56cb357d655a867701149594245c9ce9da933d1c57c8d1594.

### 2026-12-27: Win32 form chunk writer and expansion

* 004855A0/5680/5990/5A70 now address one buffer and size, 011C54CC/D0.
  Removed two private data copies, retained all function exports. Both
  growth calls use Reallocate (0042F5D0). Packed 004141E0 header is six
  bytes, alignment one. Over 65535, 00485910 writes the raw 32-bit size
  under XXXX before taking the following header offset.
* test_x86_form_record /Od and /O2 passed with native allocation and
  production append, expand and endian methods, odd offsets, empty and
  overflow rejection, 65535/65536 boundary and both byte orders. Started
  with a prepared 24-byte prefix, not a live form. Idle regression passed.
  Next: enclosing form header conversion and final record length.
* Strict ncmp27xn -> ncmp27xo: 117508 -> 117504 (-4), 150648 -> 150640
  mentions. No additions; same 525 duplicates, 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Link log SHA256: c253583968107014cf007599bc5d8fb2c8798fd62c01eed6c5dc1a7972d6d7dc.

### 2026-12-27: Win32 finish form records on TESForm

* Matched all 59 calls in 57 units to PC 00485680. Moved the Holder
  implementation to TESForm; identical body bytes and relocations.
  00470650 swaps five dwords then two shorts, not seven identical fields.
* test_x86_form_record /Od and /O2 passed using the production temporary
  flag test on a field-only receiver, payload length excluding 24 bytes,
  seven fields, adjacent chunk safety and inverse conversion. Next: begin.
* Strict ncmp27xo -> ncmp27xp: 117504 -> 117503 (-1), 150640 -> 150581
  mentions. No additions; same 525 duplicates, 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Link log SHA256: 3f753d76d8099c538963f1113d9bb53f5d513c3f16bc4f36d109d3bb09ee5487.

### 2026-12-27: Win32 form record creation

* All 59 calls across 57 units match 004855A0. TESForm now owns
  BeginFormRecord and dispatches slot 0xDC after initialization.
  Matched 121 type strings against the PC table at 01187000, including
  NONE. Both 004855A0 and TESFile::WriteForm at 00472E60 read the flags,
  tag, ID (not a sound deallocation), and 00470BB0 version. Only the
  in-memory TES4 path keeps unmasked flags. Verified the 0x270 disk header.
* test_x86_form_record and test_x86_save_files passed /Od and /O2.
  Observed slot dispatch on an isolated receiver, not game startup or a
  complete save. Dropped an early metadata include so unrelated allocator
  relocations stay unchanged. Next: file position and seek-origin calls.
* Strict ncmp27xp -> ncmp27xr: 117503 -> 117495 (-8), 150581 -> 150516
  mentions. No additions; same 525 duplicates, 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Link log SHA256: 70cfa727cc9ff0d6fd528fc44ae2c2cb01f07cd8e235b5e2274d2a99939fb57d.

### 2026-12-27: Win32 end-relative file positioning

* Checked 010A2488 (.rdata 2) in the PC seek implementation and seven
  callers: form and group writers, player export, line writer and audio
  operation. Only these seven of 1218 compiled routines changed. Group
  and form starts both use 004720A0: +0x38 unless -1, then +0x150.
  The old group call always read +0x150. No changes to the seek backend.
* test_x86_save_files /Od and /O2 passed with actual file end, end minus
  three and position override 0/17/-1. test_x86_form_record also passed.
  Next: compare 010A2480/84 seek origins and remaining TESFile writes.
* Strict ncmp27xr -> ncmp27xs: 117495 -> 117490 (-5), 150516 -> 150509
  mentions. No additions; same 525 duplicates, 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Link log SHA256: c32bff1fc1be690b6f8a30b72a21e05602a49c961fe967ee8d930f96fc977cba.

### 2026-12-27: Win32 save and cell absolute/relative seeks

* Matched six PC reads of 010A2480/84 to save metadata, header, writing
  and cell diagnostics. Five absolute offsets and one relative skip of
  20 bytes. Only four of 1577 routines changed; retained virtual slot
  +0x14, all other references and literal bytes in those callers.
* test_x86_save_files /Od and /O2 passed absolute 3, relative +20,
  rewind and end checks on a file. Remaining current-origin callers
  include DDS, archive, audio and NiFile; check their module probes too.
* Strict ncmp27xs -> ncmp27xt: 117490 -> 117489 (-1), 150509 -> 150506
  mentions. No additions; same 525 duplicates, 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Link log SHA256: 3a9eae525b2dc73bf96ab550dbee59f9b3190d13b9932fe89a6590fa58822e28.

### 2026-12-27: Win32 Gamebryo texture and GPU cache reads

* Matched seven DDS reads and one cache version to 00A575B0. Cache
  signature and flag use 00A8D8B0 and 00A57580 respectively; four palette
  transfers use the same byte reader. All call +8 with a single width and
  advance +4 by actual bytes. Preserved the zero-size byte callback.
  Seven relative seeks across DDS/TGA/BMP and NiFile use 010A2484 = 1.
* test_x86_save_files /Od and /O2 passed width, zero, partial and real
  file reads and file-backed relative seeks. The NiBinaryStream helper
  forwards file receivers to slot +0x14; no claim for other streams or
  complete image decoding. Next: archive relative reads and palette owner.
* Strict ncmp27xt -> ncmp27xu: 117489 -> 117484 (-5), 150506 -> 150497
  mentions. No additions; same 525 duplicates, 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Link log SHA256: 270b34ea2674f927513a2756a42a7be4271e7e31298060be4dfc3f9c62fb6a55.

### 2026-12-27: Win32 archive reads and file origins

* PC 00AFB9B8 calls NiFile::Seek directly after clearing both cache
  counters; the two directory seeks remain virtual. Mapped 010A2480/84
  to begin/current, including save and audio seeks. 00AFBAA5, 00AFBB6A
  and 00AFF5AA use 00AA1570 (raw read, not write), cursor +1C, handle +24.
  Checked the archive buffer +20 and true position +150.
* test_x86_save_files passed /Od and /O2 (including short reads).
  test_system_modules passed mounted BSA entry clipping, cache hit and
  partial refill, name retention on/off. All 255 combinations duplicate-free.
  Compared 128 groups containing BSSystem against the prior BSSystem
  with all other libraries fixed: nine private names out, two NiFile
  imports in, both supplied by native archive IO. Eight: 5598 -> 5591.
* Strict ncmp27xu -> ncmp27xv: 117484 -> 117477 (-7), 150497 -> 150487
  mentions. No additions; same 525 duplicates, 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: match TGA palette storage and conversion to its reader.
  Link log SHA256: 4217bd20f59fc4eb0d9d466704c3a200a7efb1a119c4fad28fc34fa9f12abc5e.

### 2026-12-27: Win32 Gamebryo TGA palette reads

* 00A8E120 calls 00A8DA50 on its own reader. Assert count/depth at
  +106/108, input capacity/buffer +160/164, palette capacity/buffer
  +168/16C, row function +170. The converter uses references to those
  fields, not a second padded class. Output uses 00AA4060/00AA3E40;
  input uses 00AA10F0/00AA1070. All four 00A8D8B0 reads retained.
* Rebuilt 1418/2732. test_x86_save_files /Od and /O2 passed the real
  converter with grayscale, 15/16-bit packed colors, BGR, BGRA, unsupported
  depth, growth, reuse and adjacent output checks. Not full image loading.
* Strict ncmp27xv -> ncmp27xw: 117477 -> 117476 (-1), 150487 -> 150485
  mentions. No additions; same 525 duplicates, 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: map the image-reader locking calls to their Win32 imports.
  Link log SHA256: cff4124b8d56b245334abe7f5a18b12c800cc33bedc60c9a3b934c01d9d3d294.

### 2026-12-27: Win32 image-reader lock imports

* Confirmed PC import names at FDF054/58/5C/100 and +80 lock storage in
  ten BMP, DDS and TGA routines. Use C-linkage stdcall imports. 00A8D850
  releases palette and self via 011F6238. Table 0109F4B0 confirms that
  00A8E120 and 00A8DCE0 share the object initialized by 00A8D750: both
  reader views now include the five bytes at +178..17C beyond the fields
  used for palette conversion. Checked +17C and 180h constructor size.
* 1418/2732 retained all 176 compiled functions. Only 00A8E480's body
  changed beyond relocations: MSVC omitted EH setup for the Windows
  import, preserving the vptr store and +80 cleanup. test_x86_save_files
  passed /Od and /O2 including recursive exclusion and release on a second
  thread using the generated lock methods in isolated storage.
* Strict ncmp27xw -> ncmp27xx: 117476 -> 117472 (-4), 150485 -> 150476
  mentions. No additions; same 525 duplicates, 1387 startup names,
  7193 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: check image format globals against their PC initializers.
  Link log SHA256: 32dbcfcbb865a7d6f62d2b69cd68af8ac5f8cba7ac28626235463422255fe837.

### 2026-12-27: Win32 Gamebryo fallback textures

* FB5820/FB5860 initialize ten smart pointers then the active pixel
  format. The rebuilt CRT table preserves that order. 00A62110 copies
  all 68 bytes of the 011AA2A0 descriptor into 011F4600 at SDM startup.
  Source data verified byte-for-byte. 00A622D0 replaces it before
  clearing slots 0..9; 00A62280 releases without overwriting the format.
* 011A9600 starts at 00A62690. 00A62A10 gates on the high bit; the handler
  masks only the slot index. Connected both users to the same dispatch,
  preserving all 18 compiled calls and all instruction bytes in 1318,
  1322, 1452 and 2896. 00A62330 receives two colors, format and face
  count. 00A5F860 retains via NiPointer; lookup returns a borrowed pointer.
* test_x86_checkerboard /Od and /O2: 30,720 pixels per run across all
  ten variants, cache hits, bounds, six-face data, external retention,
  callback order and final object count passed. Native allocator and
  pixel storage. CPU test, not presentation or a startup run.
* Strict ncmp27xx -> ncmp27xy: 117472 -> 117460 (-12), 150476 -> 150464
  mentions, startup 1387 -> 1385 (format init, pending table), 7197
  sections / 3020 inputs. No additions; same 525 duplicate names. CRT and
  Gamebryo 0/0 passed. Still LNK1120. Next: the six image format globals.
  Link log SHA256: 115fadbef0454542030588ef754a272da5d2d24d9febd91842813ee7b21200cc.

### 2026-12-27: Win32 Gamebryo palette and direct-color descriptors

* Six initialized 68-byte NiPixelFormat records at 011AA180..011AA32B,
  0x48 stride, byte-checked against PC .data. All 81 references across
  13 objects retained their mapped formats. 532 of 533 function bodies
  kept instruction bytes; InitializeFormat now copies 17 words like
  00A62110. A8C120 shares the RGB24 return on two branches; both legacy
  conversion bodies compile identically. No new CRT initializer.
* Fresh test_x86_checkerboard passed /Od and /O2, including index depths,
  palette alpha, channel masks and format copy. 255 Bethesda probes have
  zero duplicates; 127 unchanged, 128 replace two BSShader data names.
  Combined stays 5591; adding the actual 1386 object resolves both new
  spellings. Standalone Gamebryo 0/0. CRT ownership checks passed.
* Strict ncmp27xy -> ncmp27xz: 117460 -> 117440 (-20), 150464 -> 150432
  mentions, 1385 -> 1384 startup (FaceGen RGBA32), 7197 sections / 3020
  inputs. No additions, same 525 duplicates. Still LNK1120. Next: DDS
  packed channel layout; private pixel constructor views stay separate.
  Link log SHA256: 42bae7e1d4a956fab6f31df4dfc6cab3ceb64b308ae22e7f621e2ba8354f9dc4.

### 2026-12-27: Win32 DDS channel layout

* 00A8C15D calls the const GetMask(int) at 00A62190; 00A8CCA6 calls
  NiDevImageConverter::PixelFormatBitLayout (00A779B0). Its four pairs
  of calls to 00A62190 and 00A62230 populate 4 masks and 8 shift bytes.
  Replaced the private access and layout types. Checks enforce size 24
  and shift offsets 16/20. All seven channel expansion calls retained.
  The 814-byte reader differs only in local stack placement and call
  relocations; the 38 other retained external bodies kept all bytes.
* test_x86_checkerboard /Od and /O2 passed all 65536 RGB565 inputs and
  all 65536 ARGB1555 inputs, missing alpha, normalization and existing
  fallback texture checks. Not a file-loading or GPU test.
* Strict ncmp27xz -> ncmp27ya: 117440 -> 117437 (-3), 150432 -> 150429
  mentions. No additions, same 525 duplicates and 1384 startup names;
  7197 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still
  LNK1120. Next: NiPixelData construction in the texture codec.
  Link log SHA256: dcfda1d8d19daae186a42a766a4659c70a3981a6cbe777b1bd2c014b97c3dc50.

### 2026-12-27: Win32 Gamebryo DXT texture expansion

* Reunited the codec in 1422/1537/2732. 00A7B11B and 00A7A2C8 use
  converter+780; 00A8BD20 initializes two callbacks, cursor, stride
  and a 256-pair nibble table (15.0 and 255.0). Preserved the list at
  +990, previously displaced by native padding removal. Guarded 0x210
  size and offsets; rechecked the seven converter routines and rebuilt
  1418 and the aligned FaceGen stack user 2664 as well.
* 00A8BE70 selects DXT1/3/5, allocates via NiMemObject and 00A7C190,
  borrows source and returns unretained RGBA32. Kept 00A8BAB0 midpoint
  RGB under zero alpha, PC endpoint masks, alpha at byte 3 before
  00A8B8C0, and all three partial block calls to 00A8BDF0.
* test_x86_checkerboard /Od and /O2 passed DXT1/3/5, two faces,
  5x6/2x3/1x1 mips, all edge shapes, equal endpoints, both alpha
  interpolations, selector boundaries, reuse and unsupported input.
  Native pixel storage, not a render. FaceGen constructor and teardown
  remain separate. Next: check image reader list and registration calls.
* Strict ncmp27ya -> ncmp27yb: 117437 -> 117427 (-10), 150429 -> 150416
  mentions. No additions, same 525 duplicates and 1384 startup names;
  7197 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. No Bethesda
  module units affected. Still LNK1120.
  Link log SHA256: 6103cd4535569f8469e479dae59e892bf84a3ac99964ce29c44388397feac225.

### 2026-12-27: Win32 image reader registration and compressed formats

* 00A7B110 requests 0x180 from 011F6238 / 00AA3E40 for each of BMP,
  TGA and DDS. Use their constructors in 1418, preserving all three null
  branches and head insertions. Checked allocation sizes and guards in
  code. Pending reader vtables still preclude testing actual registration.
* 00A7B0B0 and 00A7AFF0 use the same node pool: 0043A010 and 00B71300
  share 011C5F58. Matched BSCore 0021 allocator methods. Return each node
  before slot-zero destruction, flag 1. Reader probe /Od and /O2 tested
  LIFO, reusing a slot during destruction, null entries, final non-owning
  sweep and repeated cleanup. Test payloads only, not actual reader files.
* DXT1/3/5 at 011AA498/4E0/528 match PC data byte for byte, including
  zero bits per pixel. 44 format references in 1322/1418/1422/1474 kept
  the same offsets and instruction bytes. Re-ran DXT, packed colors and
  checkerboards /Od and /O2 with the shared compressed formats.
* Strict ncmp27yb -> ncmp27yd: 117427 -> 117413 (-14), 150416 -> 150393
  mentions, no additions. Same 525 duplicates, 1384 startup names and
  7197 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. LNK1120.
  Next: reader virtual methods, converter base and embedded NIF reader.
  Link log SHA256: f644cc4355cce6c284889d5e215c0daab27d4de2306e1ea5be8be51fff76bade.

### 2026-12-27: Win32 NiSystem string comparison

* PC 00AA1360 forwards to 00EC68E4 (_stricmp). Use the existing C++
  NiStricmp provider across 15 caller units. 29 redirected calls plus
  one already canonical, all 30 preserved. Checked the three inline
  helpers against their enclosing routines and the remaining call sites
  directly. Seven old spellings no longer needed.
* 16 rebuilt objects, same external definitions, 983/984 external code
  bodies unchanged. 00E82640 drops an integer temporary in both loops;
  it still compares the handle at +0xC with the original name, pops both
  arguments and tests for equality. Checked NIF, BMP, TGA and DDS suffix
  comparisons with production code /Od and /O2, plus reader and DXT tests.
* Strict ncmp27yd -> ncmp27ye: 117413 -> 117406 (-7), 150393 -> 150376
  mentions, no additions. Same 525 duplicate names, 1384 startup names,
  7197 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. LNK1120.
  Next: reader virtual dispatch and the converter's embedded NIF reader.
  Link log SHA256: fbefd5de19a539a4b30b9e9202c6abff853d34d94eae7a87b1c9cad54ff28197.

### 2026-12-27: Win32 Gamebryo TGA row dispatch

* PC 00A8DCE0 installs eight converters at +170 for 00A8E120. Match the
  PC header switch and both loops with one checked reader layout and
  member pointers. All eight converters pop 8; 00A8D8E0 pops 12, keeps
  unfinished runs at +174 and copies repeated pixels via CRT memmove.
* Rebuilt 1418/2732. The header references the eight verified methods
  in order. Checked actual header, packet decoder and converter methods
  /Od and /O2: raw and RLE selectors, 4-bit odd width, index bias,
  16-bit palette indices, grayscale, packed RGB, BGR, BGRA, sentinel
  bytes and a repeated packet spanning rows followed by literal data.
  Constructor/vtable and file-level dispatch are not tested here.
* Strict ncmp27ye -> ncmp27yf: 117406 -> 117397 (-9), 150376 -> 150366
  mentions (one fewer use of a still-unresolved memmove spelling).
  No additions. Same 525 duplicates, 1384 startup names and 7197 sections
  / 3020 inputs. CRT and Gamebryo 0/0 passed. LNK1120. Next: reader
  construction, virtual dispatch, TGA input and palette release.
  Link log SHA256: f99dd1acb9e1a07c66a1caea2fee16de7e35d54938add3fd5e53ccdad2967fe9.

### 2026-12-27: Win32 floating-point pixel formats and DX9 templates

* The compiled half and float descriptors (one, two and four channels)
  match the six 68-byte PC records 011AA570 through 011AA6D8. Checked
  five already-owned palette, RGB and DXT descriptors the same way.
  00E6DFC0, 00A8C1E0, 00A786E0, 00A78910 and 00E7C1E0 reference the
  corresponding records. No external definitions lost in five rebuilt
  objects. Verified all 35 redirections: 23 keep the original instruction
  bytes; the 12 in 00E7C1E0 shift by two bytes with its smaller prologue.
  That routine now uses CRT memcpy for 0x44 bytes, then writes format
  at +0xC and zero at +0x10 as before. No template is modified.
* Win32 /Od and /O2 checked component layout and unused channels, TGA
  rows, DXT, packed pixels, reader-list and checkerboard regressions.
  Strict ncmp27yf -> ncmp27yg: 117397 -> 117374 (-23), 150366 -> 150337
  mentions, none added. Same 525 duplicates, 1384 startup names and
  7197 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. LNK1120.
  Next: DDS normalization, image reader dispatch and TGA ownership.
  Link log SHA256: 42124c508344ad5328ec7048977f631ab4b9e8f14c03d6acebeebeeb3b6b4722.

### 2026-12-27: Win32 DDS header and channel conversion

* 00A8C1E0 uses 00A7CD20 (depth byte) then 00A8C120 on the reader
  (ret 0x48). 00A8D0D0 passes 0x9C bytes to each of 00A8C7A0,
  00A8C6E0 and 00A8CC40 including the trailing flag. Updated Win32
  definitions and callers, preserved all three argument cleanups.
  Use the shared 00A779B0 mask layout and 00A765C0 comparison.
  The alpha check at 00A8C8AF tests component width, not bit offset.
* 1418/1419/1474 rebuilt. /Od and /O2 checked masks and conversion
  of 16-, 24- and 32-bit pixels, missing alpha, alpha at either end,
  selected mip and face, untouched neighbors and existing regressions.
  This tests converters directly, not virtual image-reader dispatch.
* Strict ncmp27yg -> ncmp27yh: 117374 -> 117366 (-8), 150337 -> 150329
  mentions, no new diagnostics. Unchanged 525 duplicates, 1384 startup
  names and 7197 sections / 3020 inputs. CRT and Gamebryo 0/0 passed.
  Still LNK1120. Next: reader vtables and allocation lifetimes.
  Link log SHA256: 3d598ae1cbe9b91c613c271a65da3a63ba58a159bb8457c580b6c74fdaeee1f0.

### 2026-12-27: Win32 image reader dispatch and lifetime

* PC 0109F3D0/0109F48C/0109F4B0/0109F4C4: deleting destructor,
  extension, image and header slots; common reader lock at +80.
  Verified slots in the generated objects. BMP stores width first,
  DDS height first. Restored TGA buffer cleanup before lock destruction.
* Rebuilt 1272/1418/1419/1422/2732/2734. Win32 /Od and /O2 passed
  extension checks, direct-color 2x1 BMP, DDS and TGA header and pixel
  reads through virtual dispatch, destination reuse and reader teardown.
  Save/file/lock regressions passed. Not an indexed-image or render test.
* Strict ncmp27yh -> ncmp27yi: 117366 -> 117356 (-10), 150329 -> 150317
  mentions; no new names. Includes a consolidation: TGA now requests
  the same unresolved NiPalette constructor as BMP (2 -> 3 mentions).
  Unchanged 525 duplicates, 1384 startup names and 7197 sections /
  3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: palette registration, renderer callbacks and ownership.
  Link log SHA256: e7a40e2a680e0300f65c4a93e01c3cc6d3dcf585cf5df89105f6f15408e08691.

### 2026-12-27: Win32 NiPalette ownership, stream factory and indexed images

* PC 0109F3FC: typed NiObject slots, one RTTI, 00A8B220 empty factory
  registered under NiPalette. Empty creation and assignment do not notify
  the renderer. Construction and loading call +150 (DX9 010EE4BC slot
  84 -> 00A89AF0, ret 4). Checked slot and stack cleanup in objects.
  Win32 list lock spans append/remove, not renderer callbacks.
* 00A8AF6F reduces byte count to zero or one before comparing; preserve
  this, not full-array equality. 00A7A75E jumps to 00A7A95E: 4- and
  8-bit conversions share the copy/assign tail in PC code.
* Rebuilt 911/1418/1422/1442/1452/1464/1472/1473/1681/2734. /Od and
  /O2 tests passed for factory, list order, copy independence, assignment,
  equality, indexed BMP (4 and 8 bpp), indexed TGA, reader teardown and
  last reference release. The isolated test has no live renderer; NIF
  palette round trip and device execution remain separate checks.
* Strict ncmp27yi -> ncmp27yj: 117356 -> 117332 (-24), 150317 -> 150283
  mentions, 525 duplicates unchanged. No new diagnostics. 1384 -> 1383
  startup names (removed ?NiPalette_CreateObject@@YAXXZ, depth 4);
  7202 sections / 3020 inputs. CRT and Gamebryo 0/0 passed. Still LNK1120.
  Next: verify the converter's packed and indexed color paths.
  Link log SHA256: 4b3d4888202e689d59a2ac56367728d6011799eb3e5ed7123738bc07fd8301db.

### 2026-12-27: Win32 RGB and indexed pixel conversion

* 00A7AE1E passes eight arguments and caller pops 0x20. Reconciled the
  two 24-bit palette paths 00A78F70/00A79E20 and the remaining packed
  32-bit paths 00A79310/00A798C0/00A79EF0 with that declaration.
  Keep high nibble first, alpha from PALA and opaque alpha for PAL.
  Direct RGB paths 00A7A160 and 00A7A1F0 read destination and source
  masks respectively; both use 00EC44D0 on matching byte order.
* Rebuilt 1422, checked unchanged ConvertMipLevel bytes and relocations,
  eight references to the six corrected names. /Od and /O2 passed
  palette indices 1/15/255, RGBA/BGRA, RGB/BGR, alpha, unsupported mask,
  output sentinels and overlapping RGB copy. No live rendering tested.
* Strict ncmp27yj -> ncmp27ym: 117332 -> 117326 (-6), 150283 -> 150277
  mentions. No new diagnostics. Same 525 duplicates and 1383 startup
  names (7202 sections, 3020 inputs); CRT and Gamebryo 0/0 passed.
  Still LNK1120. Next: direct packed pixel and bump-map converters.
  Link log SHA256: 59762c0bdc2d0d9e8fab5e865e6b427f3c1a96a30635821063717c039ae62892.

### 2026-12-27: Win32 bump conversion and packed format records

* Matched 00A776B0/00A77740/00A77800/00A77880 to the eight-argument
  conversion callbacks. BUMP16 uses U/V and opaque alpha. BUMPLUMA32
  uses U/V and luma as alpha, skipping its padding byte. Neither writes blue.
* Rebuilt 1322/1386/1422/1474/2728/2891. Compared all 68 bytes of each
  compiled descriptor with 011AA330/3C0/9F0/408/450. The old kBGRA5551
  label refers to low-red RGBA4444. Kept the legacy loader selections.
  Retained caller code bytes. Checkerboard /Od and /O2 passed 2x2
  conversions, zero dimensions, padding, absent channels and sentinels.
* Strict ncmp27ym -> ncmp27yo: 117326 -> 117311 (-15), 150277 -> 150257
  mentions. No additions, 525 duplicates and 1383 startup names unchanged
  (7202 sections / 3020 inputs); CRT and Gamebryo 0/0 passed. Still
  LNK1120. Next: packed color callbacks selected by ConvertMipLevel.
  Link log SHA256: c4df483a6456b9b2e211d82e434793512ba7f2a1d3de387ab49a6d3855ee49c6.

### 2026-12-27: Win32 direct packed color callbacks

* 00A76EA0/00A76F80/00A77040/00A771D0 use argument six to pack.
  00A772B0/00A77330/00A773D0/00A77510/00A77590/00A77630 use argument
  eight to unpack. Preserved the distinct RGB, stored-alpha and opaque
  cases, x86 shift masking and byte truncation instead of rescaling.
* Rebuilt 2728. Ten corrected definitions match 1422; all 183 other
  external function bodies retained their bytes. Checkerboard /Od and
  /O2 passed 4444, 5551, RGB, RGBA, 10:10:10:2, guards and zero sizes.
* Strict ncmp27yo -> ncmp27yp: 117311 -> 117301 (-10), 150257 -> 150247
  mentions. No additions, 525 duplicates and 1383 startup names unchanged
  (7202 sections / 3020 inputs); CRT and Gamebryo 0/0 passed. Still
  LNK1120. Next: two byte-order callbacks and the 16-bit remapping pair.
  Link log SHA256: 740c3915ec466c2b4322db1d8405a0e0259188b11d8bbfac03a26f36ef81debc.

### 2026-12-27: Win32 RGB byte order and 16-bit channel remapping

* 00A77110 reads destination masks and 00A77460 reads source masks.
  Only the latter treats unknown red masks as straight copy when green
  matches. 00A76E90 jumps to 00A76D70, which shifts each component
  through a byte. Replaced the private layout and stray forward declaration.
* Rebuilt 1442 and 2728. Four corrected entry points match 1422; all
  222 unrelated external code bodies retained their bytes. None of the 54
  distinct direct ConvertMipLevel references appear in the missing/duplicate
  lists. Fresh test_gamebryo_moves.py /Od and /O2 passed overlap, swaps,
  invalid masks, round-trip and 4444/5551 truncation (FBDE/8FFF), plus
  reader/allocator regressions. No live rendering or gameplay tested.
* Strict ncmp27yp -> ncmp27yq: 117301 -> 117296 (-5), 150247 -> 150242
  mentions. No additions, 525 duplicates and 1383 startup names unchanged
  (7202 sections / 3020 inputs); CRT and Gamebryo 0/0 passed. Still
  LNK1120. Next: 00A77920/40/60 and target format selection records.
  Link log SHA256: 6a1bcef6b3a07d9661829ea5163d94a17d8cbe5e88715a582f81667442f98ddc.

### 2026-12-27: Win32 target formats and selection predicates

* 00A77920/40/60: reconciled one height test, six palette tests and
  six DXT tests with existing predicates. Checked PC call counts in
  00A77E40/00A786E0/00A78910/00A78A50/00A7A280/00A7AE60.
* Rebuilt 133/1322/1386/1422/1474/2891. Matched the seven 68-byte
  records at 011AA768/8D0/960/AC8/B10/B58/D98. Retained separate
  5551 storage despite matching bytes. Checkerboard /Od and /O2 passed
  format ranges, power-of-two boundaries, padding, masks and 565 decoding.
* Strict ncmp27yq -> ncmp27yr: 117296 -> 117275 (-21), 150242 -> 150215
  mentions. No additions, 525 duplicates and 1383 startup names unchanged
  (7202 sections / 3020 inputs); CRT and Gamebryo 0/0 passed. Still
  LNK1120. Next: renderer 00E7BD20 and its mask overload at 00A62190.
  Link log SHA256: f272cdd16a6f70356a16800b9d5882585a2e8a54a153afd850dbc343c877b21f.

### 2026-12-27: Win32 D3D format mask queries

* 00E7BD20 invokes 00A62190 twenty times (17 red, 2 luma, 1 alpha)
  and 00A77980 three times. Unit 1321 now selects the const int overload.
  Code bytes matched; only those twenty mask relocations changed.
* Checkerboard /Od and /O2 exercised the renderer selector with 14
  cases including hint priority, unsupported format and A4L4. This tests
  D3D format selection, not creation of a texture or a rendered frame.
* Strict ncmp27yr -> ncmp27ys: 117275 -> 117274 (-1), 150215 -> 150214
  mentions. No additions, 525 duplicates and 1383 startup names unchanged
  (7202 sections / 3020 inputs); CRT and Gamebryo 0/0 passed. Still
  LNK1120. Next: 00E7BD20 callers, starting with depth and shader code;
  00E6DFC0 has 39 PC calls vs 20 in source, check independently.
  Link log SHA256: c6432aca2c651dca2e517273b2740700cfd97b7a77c41cd7ee5c80c5b7338378.

### 2026-12-27: Win32 renderer format table and depth buffer selection

* The 00E6DFC0 jump table at 00E6E5D4 iterates 0..21, skips 6/7,
  and shares slot 2 with the unreachable 22. Nineteen allocations
  branch to distinct null/non-null copies of the format call and
  the last converges before calling (39 PC sites, 20 source calls).
  Did not add calls, change the null policy or change device dispatch.
* 00E6EE00 forwards its first argument. 00E7D9D0 already checks the
  format pointer. Both now use 00E7BD20's actual declaration, as do the
  20 table selections. Rebuilt 1322,1350,1386,2891; retained code bytes
  and relocation offsets. Verified all 68 bytes of 011AA720/888/D08
  and exercised intensity, 555 padding and L6V5U5 in /Od and /O2.
* Strict ncmp27ys -> ncmp27yt: 117274 -> 117268 (-6), 150214 -> 150208
  mentions. No additions, 525 duplicates and 1383 startup names unchanged
  (7202 sections / 3020 inputs); CRT and Gamebryo 0/0 passed. Still
  LNK1120. Next: shader utility 00B6BBD0 and CreateSurf 00E68010;
  keep script and private-layout callers separate pending layout checks.
  Link log SHA256: de2d9bd0cf8241f9b69efa598dd3ddec7ae3fdf1f10971bc6bbd09941ecccb30.

### 2026-12-27: Win32 texture reporting and shader format selection

* PC 00B6BBD0 passes a 17-word copy to 00E7BD20; 00E68010 uses the
  format at +14h. The two script reports guard renderer data (+24h)
  before selecting its format (+14h). Checked both offsets in the build.
  Rebuilt 146,1118,1321,1322,1350,2891. Only the two intended report
  bodies changed in 1118; the other 1007 retained their code bytes.
* Strict ncmp27yt -> ncmp27yu: 117268 -> 117260 (-8), 150208 -> 150200
  mentions, no new names. Duplicates 525, startup 1383 unchanged (7202
  sections / 3020 inputs); still LNK1120. CRT, Gamebryo 0/0, checkerboard
  /Od and /O2 and shader smoke (23 factory slots) passed. All 255 Bethesda
  combinations duplicate-free; vs mod27xz 127 sets unchanged and 128
  shader sets replace the BGRA constant and selector with their real
  external names. All eight: 5591 unresolved. Next: 00E7A9A0 format names.
  Link log SHA256: c7c483ce9ed40b6a0210f80fea731de99ba8b56cf45ad2a91f93f7410f04c82a.

### 2026-12-27: Win32 renderer format names and shared UNKNOWN

* 00E7A9A0 returns borrowed text. Cross-checked 98 PC table slots,
  ten FourCC branches and the default against the local enum. The native
  switch references all 59 identifiers and the shared const array at
  01015890. PC 005B6603, 005C622A and Recreate use the string as %s.
  The alternate Create body is not in this native unit; no claim for it.
* Rebuilt 599,628,988,1112,1118,1322,2767,2891. Existing external bodies
  retained their bytes outside the replaced provider. Verified all three
  FormatName calls, and the shared fallback in save/debris/script and
  diagnostic users. /Od and /O2 exercised all enum values, gaps, invalid
  values and fallback identity alongside image decode and dispatch.
* Strict ncmp27yu -> ncmp27yv: 117260 -> 117195 (-65), 150200 -> 150132
  mentions. No additions; 525 duplicates and 1383 startup names unchanged
  (7202 sections / 3020 inputs). CRT and Gamebryo 0/0 passed; still
  LNK1120. Next: direct source and cube-map data passed to 00E7BD20.
  Link log SHA256: fbd6e5338f3e4006b0dc7e343b072dafa00955d078d61f2a1077d89a51ccc9ad.

### 2026-12-27: Win32 persistent texture and cube-map format selection

* 00E68F81 and 00E8AC6D take persistent data from source +38h. Both
  pass the 68-byte format at +14h by address to 00E7BD20. Kept the
  unconditional selection at 00E690CD distinct from the +6Ch fallback
  guard at 00E8AD63. Compiled both sets of layout checks. No changes
  to cached surfaces, preferences, data ownership or output hints.
* 1318 kept all code bytes; 2896 recomputes the same +14h address in
  the cube caller (one extra add, stack locals reassigned). Matched the
  branch destinations by instruction index. Both kept all external
  definitions. The selector passed the previous /Od and /O2 checks;
  device-backed texture creation has not been exercised here.
* Strict ncmp27yv -> ncmp27yw: 117195 -> 117193 (-2); 150132 -> 150130
  mentions, no additions; 525 duplicates, 1383 startup names unchanged
  (7202 sections / 3020 inputs). CRT and Gamebryo 0/0 passed, still
  LNK1120. Next: screenshot back-buffer query 00878F20.
  Link log SHA256: adf40caed669c2bcfa7903cba25c334c2b4919c8b4d25ad876e222c99b9475f8.

### 2026-12-27: Win32 screenshot back-buffer format and pixel storage

* 00878860 calls virtual +D4h, then 00878F20. This is not an audio
  deallocation. Renderer data at buffer +10h may be absent; otherwise
  0084E3A0 reads the format pointer at +0Ch. Kept the PC caller's
  unconditional 17-word copy, then 00E7BD20. The 74h allocation calls
  NiPixelData's 00A7C190 with one mip and one face; width, stride and
  pixels match 0064DA80, 0070EC90 and 0064DAC0. Checked compiled slot,
  allocation size and copy. Only SaveScreenshot changed among retained
  external bodies in 2691. No claims about screenshot capture or writing.
* Win32 renderer-target smoke now includes existing scene equality.
  Missing renderer data, exact borrowed format and reference counts
  passed on D3D9 and D3D9Ex with 2D and cube surfaces; target, depth,
  index/vertex buffers, texture readback and device reset also passed.
* Strict ncmp27yw -> ncmp27yx: 117193 -> 117184 (-9), 150130 -> 150120
  mentions, no additions. Duplicates 525 and startup 1383 unchanged
  (7202 sections / 3020 inputs), CRT and Gamebryo 0/0 passed. Still
  LNK1120. Next: renderer and device getters at 004BC3F0 and 004DC020.
  Link log SHA256: 7fd613d1e9f443f621ea8e0a4a0d70675ac6cec16e6d15ed4bbe1a507ba4e659.

### 2026-12-27: Win32 screenshot renderer and D3D9 calls

* 004BC3F0 borrows 011C73B4; 911 provides the native NiDX9Renderer*
  getter. 004DC020 reads +288h. Replaced screenshot-only views with
  that renderer, IDirect3DDevice9 and IDirect3DSurface9. Matched all
  nine indirect slots in 00878860. Discarded ncmp27yy: READONLY was
  not the PC flag. Checked ncmp27yz includes NOSYSLOCK (800h) in the
  compiled call plus guards for device offset, MONO and lock flags.
  The two link logs are identical; only the final object is accepted.
* Strict ncmp27yx -> ncmp27yz: 117184 -> 117182 (-2), 150120 -> 150118
  mentions. No additions; 525 duplicates and 1383 startup unchanged
  (7202 sections / 3020 inputs). CRT, Gamebryo 0/0 passed. Still
  LNK1120; file output and preferences not tested end to end. Next:
  verify 004DE490 / 008798E0 against the preferences collection.
  Link log SHA256: a4e555f14f20c96c8eaf2f6f49f123382c42f9989b48e15fbc46008b2348c74e.

### 2026-12-27: Win32 screenshot settings and preference save

* 00FA3B50 registers ScreenShot in Main via 0045CFE0 / 0044F560;
  00FA3B80 registers index 0 in Prefs via 00719C00 / 004DE490.
  Rebuilt 75,1679,1680,2691, replacing both synthetic registrations.
  The automatic-name branch increments the index and calls the native
  preference save, not a menu operation. PC 008798E0 opens the current
  preferences path for writing and calls slots 20h and 1Ch.
* /Od and /O2 settings tests with separate temporary INIs checked
  defaults, conflicting values, index 12 -> 13 and unchanged Main 91.
  Strict ncmp27yz -> ncmp27zsa: 117182 -> 117174 (-8), 150118 -> 150109
  mentions. No additions, duplicates 525 and startup 1383 unchanged
  (7202 sections / 3020 inputs). CRT and Gamebryo 0/0 passed. mod27zsa
  vs mod27yu: all 255 unresolved sets identical, zero duplicates, 5591
  unresolved with eight libraries. Still LNK1120. Next: connect the
  BSSystemFile constructor, open, write, seek and close; no BMP test yet.
  Link log SHA256: 8ff73a133728c5b8b3e91b1f4edd816dd55dde47b1558abffdcd65b5cd559af2.

### 2026-12-27: Win32 BSSystemFile and screenshot writes

* Rebuilt units 234,741,2691,2741,2745,2939,2967. PC 00B00900/950,
  00AFEAC0 through 00AFF090 and four public wrappers use a 14h-byte
  object. Preserve append retry, async refusal, DWORD transfer sizes,
  64-bit offsets/count outputs and unconditional handle close.
* tools/test_x86_system_file.py passed /Od and /O2, including actual
  files, failed opens and seeks, append, sharing, async, truncation
  and all 78 bytes written by the isolated 4x2 bitmap path. No renderer
  or end-to-end game capture tested.
* Strict ncmp27zsa -> ncmp27zsb: 117174 -> 117158 (-16), 150109 ->
  150092 mentions. No additions; duplicates 525, startup 1383 unchanged
  (7202 sections / 3020 inputs). CRT and Gamebryo 0/0 passed. All 255
  mod27zsb probes duplicate-free; 128 using BSSystem exchange four
  imports for their actual outside providers, 127 unchanged; 5591 total.
  Still LNK1120. Next: remove duplicate monitor variant definitions.
  Link log SHA256: 3298207f52fc1c58b6619f9d0388d7adcd07eb12a9e5ec9e302820ca08b72528.

### 2026-12-27: Win32 monitor analyzer variant ownership

* 1796 owns the common tree, statistics and TGA routines. Retained
  1797's hkArrayBase timer overload and external E0DA00 sample helper;
  retained 1798 E0DAF0 and E0E0C0 texture code. The superseded timer
  and TGA copies used alternate allocator declarations for the same
  PC router and reserve calls. Rebuilt all three units. No external
  C++ name lost; retained decorated code bytes and relocation targets
  match the corresponding prior objects. No whole unit omitted.
* tools/test_x86_monitor_owners.py passed /Od and /O2, including tree
  descent, sibling traversal, collapse, expansion and null selection.
  No Bethesda module input changed. Gamebryo 0/0 and CRT checks passed.
* Strict ncmp27zsb -> ncmp27zsc: duplicates 525 -> 509 (-16; 958 -> 929
  diagnostics), unresolved 117158 -> 117157 (-1; 150092 -> 150063
  mentions). No additions. Startup unchanged at 1383, 7202 sections,
  3020 inputs. Still LNK1120. Next: review duplicate variant constructors
  in the E40000 staging family. No x64 claim.
  Link log SHA256: e96604ed27335333732fc454768584d8ca282fdc7c5f8c59e4da4e05926bbee9.

### 2026-12-27: Win32 curve and vector variant ownership

* Keep 2880's common definitions and all five variants' distinct code.
  Removed 65 repeated bodies with identical Win32 code and relocation
  targets. Checked all 664 retained decorated routines against their
  previous code and references, resolving compiler-local string labels.
  No decorated external lost. One redundant se49e00 ObjectArray PushBack
  instantiation stopped requesting the Allocator spelling; the same
  machine code in 2880 still needs the hkMemoryAllocator spelling.
  This is name consolidation, not an implemented allocator.
* tools/test_x86_curve_owners.py passed /Od and /O2 across translation
  units. No Bethesda library input changed. Gamebryo 0/0 and CRT passed.
* Strict ncmp27zsc -> ncmp27zsd: duplicates 509 -> 485 (-24; 929 -> 864
  diagnostics), unresolved 117157 -> 117156 (-1; 150063 -> 150045
  mentions), none added. Same 1383 startup blockers and 7202 sections.
  Still LNK1120 on 3020 inputs. Review four remaining 2880/2885 pairs
  separately against PC routines. No x64 result inferred.
  Link log SHA256: fdc7fd1900fe71839760566876f8c6ab30c9b8d569128b1055f4e3ca9c941588.

### 2026-12-27: Win32 curve math owners

* 2880 supplies E53090 factorial, E547D0 two-sided knot count and
  E54930 first-minimum scan (four comparisons per loop plus tail).
  2885 supplies E532B0 copy/subtract via E531D0. Separate namespaced
  helpers preserved. Checked PC instructions, both rebuilt objects,
  all 521 retained decorated code bodies and references. No lost names.
* tools/test_x86_curve_owners.py passed /Od and /O2 including the scalar
  boundaries, tie handling and non-mutating vector subtraction. No
  Bethesda module changed. Gamebryo 0/0, CRT checks passed.
* Strict ncmp27zsd -> ncmp27zse: duplicates 485 -> 481 (-4; 864 -> 860
  diagnostics), unchanged unresolved 117156 (150045 mentions), no new
  names. Startup unchanged 1383, 7202 sections. Still LNK1120 on 3020
  inputs. Next: vehicle variants 2539 and 2544. No x64 measurement.
  Link log SHA256: 12c42d8b82c80cc6343fcf7ab5e3c525803ea6505f3ba24f2772c3e92e60ee7b.

### 2026-12-27: Win32 vehicle ownership

* Keep 2539's 23 mapped vehicle methods. Preserve 2544 E387E0, wheel
  initialization and UpdateVehicleComponents. PC E39030 invokes E38E60
  then E385E0. E38A30 calls C85750/C908C0 twice, E39400 releases the
  second array before the first. The four disappearing references were
  variant-only spellings, not four newly implemented dependencies.
* Both files compiled. Matched all 121 retained decorated routines'
  bytes/references. Seven inline/template helpers that stopped emitting
  were only used by superseded code in this pair. No new link errors.
  tools/test_x86_vehicle_owners.py passed /Od and /O2 for both layouts
  and all borrowed/owned combinations with a recording allocator.
  No vehicle simulation claim. No Bethesda module input changed.
* Strict ncmp27zse -> ncmp27zsf: duplicates 481 -> 458 (-23; 860 -> 837
  diagnostics), unresolved 117156 -> 117152 (-4; 150045 -> 150013
  mentions). Startup unchanged 1383, 7202 sections; Gamebryo 0/0, CRT
  passed. Still LNK1120, 3020 inputs. Next: C40000 variants. x86 only.
  Link log SHA256: 6479b328a2e025485e780760b748d76c7fee4c574800ebf36caf1d71928b3a0f.

### 2026-12-27: Win32 C40000 scene owners

* 2769 owns common helpers including C5FE30 (PC allocates 28 bytes,
  not 36). C45830 and C5BA50 now reach the existing Add and RemoveRange
  implementations, not address arithmetic or recursive padding. 2771
  retains the modifier constructor and C5F680 transfer. Kept unrelated
  C5A9D0 and portal child layout differences for separate review.
* Five units rebuilt. 1288 retained decorated routines matched prior
  bytes and references. 2773's local GetAt was used via GetChild in its
  redundant transfer; 2771 uses NiTArray. tools/test_x86_scene_owners.py
  passed /Od and /O2 (growth, 28 valid removal intervals, recording
  callees). No Bethesda module input changed. Gamebryo 0/0 and CRT passed.
* Strict ncmp27zsf -> ncmp27zsg: duplicates 458 -> 438 (-20; 837 -> 774
  diagnostics), unresolved 117152 unchanged (150013 -> 149923 mentions),
  no added names. Startup 1383 unresolved unchanged, duplicates 16 -> 15;
  7202 -> 7203 sections reaches NiPSysPositionModifier ctor at depth 5.
  Its existing empty body and other empty methods are not validated
  implementations. LNK1120 on 3020 inputs. Next: hkpWorld variants.
  Link log SHA256: d314cc5613c9e16ff2062a03566ce84cc09b2b527a47c89348526d0877a30974.

### 2026-12-27: Win32 Havok world and geometry variants

* 2333 retains the four mapped adjustment thunks, AABB defaults and
  C954E0 using the PC phantom dispatch offsets 10h/18h, not 18h/20h.
  2335 retains its separate code. Same 145/5 exact manifest names as
  before, 1025 retained decorated bodies matched after resolving string,
  anonymous namespace and two paired lambda labels. Three superseded
  references (two array destructors and a phantom setter) disappeared.
  ncmp27zsg -> ncmp27zsh: 438 -> 424 duplicates, 117152 -> 117149
  unresolved. Intermediate log digest:
  dcb47fbc116f5539388a6145bae39f505dfbedd152eaf57ed80c6d8ca5eb8a5a.
* 1870 retains ten shared geometry helpers. Both D5BB10 local bodies
  remain distinct; all 98 retained decorated routines matched. No lost
  externals in the geometry pair. ncmp27zsh -> ncmp27zsi: 424 -> 414
  duplicates, same unresolved set. Neither step added names.
* tools/test_x86_world_geometry.py, test_hk_pending.py and test_hk_system.py
  passed /Od and /O2 (plane W, threshold, AABB forwarding, requeue,
  system lifecycle, clone remapping and contact roundtrip). Not a full
  phantom simulation. Gamebryo 0/0 and CRT passed both times. No Bethesda
  module changes. Board validation now accepts only individually reviewed
  startup duplicate removals; test_native_board_delta.py passed.
* Strict 3020 inputs, LNK1120: 117149 unresolved (149875 mentions), 414
  duplicate names (750 reports), startup 1383 unresolved, 7203 sections.
  Next inspect 2665/2666 iterator helpers. No x64 claim.
  Link log SHA256: fff41c193d80930be3dd57bbc8e5f8d470be00e53f8cafcd37a9401bba82cd9c.

### 2026-12-27: Win32 iterator and CTX variant ownership

* 2665 keeps the 12 byte- and relocation-identical helpers, including
  eight C-linkage definitions. 2666 keeps its 0065DC90 constructor and
  explicit declarations. One other duplicate (GlobalObject_00869f00
  Clear) still has multiple providers. No new implementation claimed
  for the existing empty Init. All retained C symbols checked alongside
  389 decorated routines. No decorated external lost across the pair.
* tools/test_x86_iterator_owners.py passed /Od and /O2 across units,
  testing argument order, category forwarding and zero flag with recorded
  callees. No Bethesda module input changed. Gamebryo 0/0 and CRT passed.
* Strict ncmp27zsi -> ncmp27zsj: 414 -> 403 duplicates (750 -> 738
  reports), unchanged 117149 unresolved (149875 -> 149854 mentions),
  no new names, startup unchanged 1383 and 7203 sections. LNK1120 on
  3020 inputs. Next review MiddleHighProcess 371/373. No x64 measurement.
  Link log SHA256: 082e84810f61be62eb7ca025b9e591725868351dc48c0b29fc4c94035c4011d8.

### 2026-12-27: Win32 MiddleHighProcess shared helpers

* 371 owns the four source-, code- and relocation-identical methods:
  package target, TryLock, queued item save and inventory state load.
  373 retains 91B700 EvaluateOrderAcquireList. All 240 retained decorated
  routines matched prior bytes and references; no decorated names lost.
  Leave CheckforNewPackage, LoadSitSleepIdle, ProcessActivate and
  ProcessEscortOneHour separate pending review of differing calls.
* tools/test_x86_process_owners.py passed /Od and /O2 for null/valid
  target, lock receiver and BOOL conversion (including 256) using a
  recorded callback. No save/load runtime claim. No Bethesda module
  input changed. Gamebryo 0/0 and CRT passed.
* Strict ncmp27zsj -> ncmp27zsk: duplicates 403 -> 399 (738 -> 734
  reports), no additions. Unresolved 117149 unchanged (149854 -> 149844
  mentions), 1383 startup blockers, 7203 sections. Still LNK1120 with
  3020 inputs. 126 fewer duplicate names than ncmp27zsb. No x64 change.
  Link log SHA256: 5ff9a6f69f7bfeb76ccc5bf021839308c244814db7c22d02913671c2a8df9cb5.

### 2026-12-27: Win32 hkpCdBody borrowed accessors

* Shared hkpCdBody.h declarations, existing provider in 2068. Checked
  the 47 copies in 30 units: shape pointer at +0, transform via motion
  at +8. Match only the audited field reads. Rebuilt all 30. One external
  provider per getter; all 116 shape and 81 transform calls retained.
  2113 decorated code bodies and references matched after resolving
  local string labels. No external added or lost across the group.
* tools/test_x86_collision_accessors.py passed /Od and /O2: layout,
  null shape, distinct parent and child transforms, no mutation. No
  Bethesda library inputs changed. CRT and Gamebryo 0/0 passed.
* Strict ncmp27zsk -> ncmp27zsl: 399 -> 397 duplicate names (734 -> 721
  reports), no new names. Unresolved unchanged 117149 (149844 mentions),
  1383 startup blockers and 7203 sections. Still LNK1120, 3020 inputs.
  Next: hkVector4 setAddMul4; keep differing setMul4 overloads separate.
  No x64 change inferred.
  Link log SHA256: 43b9f63810f46efc0dd4e7ebb7d3790a68f567f5f9207d328187080ff26b95b5.

### 2026-12-27: Win32 hkVector4 three-vector setAddMul4

* 772 supplies the existing out-of-line three-vector method. Matched
  11 definitions by code, references and lane operations, rebuilt all
  11, retained all 14 calls. No change to scalar overloads. Checked 960
  retained decorated routines and their references. No external lost.
* tools/test_x86_vector_owner.py passed /Od and /O2 with separate
  output and output aliasing each input in turn. No Bethesda module
  input changed. Gamebryo 0/0 and CRT checks passed.
* Strict ncmp27zsl -> ncmp27zsm: 397 -> 396 duplicate names (721 -> 711
  reports), no additions. Same 117149 unresolved (149844 mentions),
  1383 startup blockers and 7203 sections. Still LNK1120, 3020 inputs.
  Next: check broadcast lane selection and differing scalar multiply
  implementations. x64 remains a separate measurement.
  Link log SHA256: 98b04c62115c3d561d181dd5dd4e2979aade0b0d75b9acbfed74290efd073d3e.

### 2026-12-27: Win32 vector multiplication and broadcast

* 772 owns scalar setMul4 and indexed setBroadcast. Use 1092's real
  lane-zero helper (00561240) via a shared packet declaration. The
  vector product in 258 and 772 matches the existing header method;
  use that inline definition in both, including 772's rotated direction.
* 30 units rebuilt. Compared 2212 retained routines and references,
  no lost externals. Kept 66 vector products, 42 scalar products,
  36 indexed broadcasts and four distinct float calls in these bodies.
  Verified all lanes, invalid indices, mixed scalar lanes and aliases
  in test_x86_vector_owner plus test_mesh_normals, /Od and /O2.
* Strict ncmp27zsm -> ncmp27zso: 396 -> 393 duplicate names (711 -> 675
  reports), 117149 -> 117148 unresolved (149843 mentions), no additions.
  Same 1383 startup blockers and 7203 sections. CRT and Gamebryo 0/0
  passed. No Bethesda module source affected. Still LNK1120 on 3020
  inputs. Next: CC/E0 variants and contact viewer. No x64 inference.
  Link log SHA256: 3ae24e68b8c54b37e5e17dcf0c804b9dfe33994fcf5117bcd9d967cc09f3bc61.

### 2026-12-27: Win32 contact viewer, CC and E0 variants

* 2793 retains the real hkReferencedObject allocation for the 0x28
  clone. Variant-only local RTTI and its destructor dependency drop
  out; this is not a new destructor. 2862 owns the identical E0 copies.
  2467 retains the adjusted listener callbacks. Route its arrow call
  to 2468's DE2AA0 implementation rather than its local single segment.
  PC confirms all three draws, threshold and two newly defined floats
  (3f59999a, 3e199998). The full arrow's instructions are retained;
  only those two data references changed to equal literal values.
* Nine units, 1706 other matching decorated bodies and both C entries
  checked. No previously emitted mapped routine lost. Contact arrow
  and pose-copy tests passed /Od and /O2. Windows briefly held the
  optimized pose image after exit; rerun returned 0 and cleanup succeeded.
  Gamebryo 0/0, CRT checks passed; no Bethesda library input changed.
* Strict ncmp27zso -> ncmp27zsr: 393 -> 374 duplicate names (675 -> 641
  reports); 117148 -> 117145 unresolved (149797 mentions). No additions.
  Still LNK1120, 3020 inputs, same 1383 startup blockers, 7203 sections.
  Next: C6 ragdoll and DE shape-display variants. Win32 only.
  Link log SHA256: a821fd0d5cc8bc8c495733ae1a414f6a6e02b325df607c9d5e7b814c46e0e8ef.

### 2026-12-27: Win32 ragdoll, quaternion and display copies

* Keep the C6 conversion, bone limit and quaternion methods in 2777
  and four DE methods in 2856. Identical emitted bodies and targets,
  including both C data getters (011B9490 and 0126A4A8). Rebuilt seven
  units; 1423 retained decorated routines matched, no lost names.
* Strict ncmp27zsr -> ncmp27zss: 374 -> 366 duplicate names (641 -> 621
  reports), unchanged 117145 unresolved names (149777 mentions).
  Same 1383 startup blockers, 7203 sections. No additions. LNK1120,
  3020 inputs. Gamebryo 0/0 and CRT passed; no Bethesda input changed.
  AABB and kd-tree tests /Od and /O2 passed. Next: viewer and world
  listener thunks. No x64 claim.
  Link log SHA256: 0d40faf72050f69eba9799552882c026228db1fc5bcc39517aae080bfd105360.

### 2026-12-27: Win32 renderer, world and shape-viewer variants

* Six units rebuilt. Keep 1322's five shared renderer methods, 2354's
  raycaster and listener members, 2477's shape viewer members. Checked
  663 retained decorated routines and references. Four mapped thunks
  retain the PC ECX adjustments 14h, 20h, 20h, 28h and original targets.
* Strict ncmp27zss -> ncmp27zst: 366 -> 352 duplicate names (621 -> 607
  reports), still 117145 unresolved (149759 mentions), no additions.
  Same 1383 startup blockers and 7203 sections. Still LNK1120 on 3020
  inputs. CRT, Gamebryo 0/0, shadow effect, /Od and /O2 sweep passed.
  No Bethesda library input changed. Next: NiTArray specializations;
  x64 remains separately measured.
  Link log SHA256: b9c19c64aa56faeec585dd0d730ef1e27fc04f222da72646b9792c38a629e43e.

### 2026-12-27: Win32 Gamebryo array header ownership

* Unit 1532 owns the mapped scene array specializations, revision method
  and the unit reference. Both variants retain general templates. The
  collector and NiNode now declare the exact Add and SetAtGrow types.
  The prior implicit bodies matched the mapped definitions and calls.
* Five units, 166 retained decorated functions identical. InsertObjectArrayAt
  retains all ten call/data targets; the compiler adds two exception-state
  stores around a live NiPointer and adjusts three branches. No claim of
  identical exception unwinding. The PC inlines the size and store operations.
  /Od and /O2 cross-unit growth and material/light tests passed. No lost
  external definitions, unchanged CRT and Gamebryo 0/0, no Bethesda input.
* Strict ncmp27zst -> ncmp27zsu: 352 -> 345 duplicate names (607 -> 592
  reports), unchanged 117145 unresolved (149759 mentions), no additions.
  1383 startup blockers, 7203 sections; 3020 inputs, still LNK1120.
  Next: inertia-tensor variants, retaining their distinct mesh helper.
  No x64 result inferred.
  Link log SHA256: c4c28e1153113d653daab8bfff993273398934dfced4313bb9bd9cb6288bc6d2.

### 2026-12-27: Win32 inertia and E2 ownership

* 2444 owns projection, 2447 owns solver and two box overloads, 2448
  keeps the distinct mesh integrals. 2868 owns E2 methods including
  E3A360: remove wheel references then let hkArray clear and free
  once, using masked capacity, preserving borrowed memory. Verified
  the PC sequence and test_x86_wheel_release at /Od and /O2.
* Six units, 493 retained decorated methods compared. Final projection
  copy in 2446 matched 2444's emitted method. No mapped entry lost.
  Strict ncmp27zsu -> ncmp27zsx: 345 -> 333 duplicate names (592 -> 578
  reports), unchanged 117145 unresolved (149753 mentions). No additions.
  1383 startup blockers, 7203 sections; 3020 inputs, still LNK1120.
  CRT, Gamebryo 0/0 passed. No Bethesda input change or x64 inference.
  Next: audit the test-only main and compiler probe definitions.
  Link log SHA256: 60f2b361217050b0b83a6abfa160b540e0f6684c169ff7310386485f2e927546.

### 2026-12-27: Separate Win32 compiler test drivers

* No inbound references to the five harness names across the strict
  inputs. Keep original matching sources intact. Removing only the
  callers let MSVC drop nine mapped static routines in a trial; reject
  that result. Use ordinary linkage on those nine definitions. All
  3333 retained decorated routines and their references match including
  every previously emitted mapped routine. Only five driver names lost.
  D6B510 needs the shared zero packet declared outside SimdC; verified
  PC D6B8B3 load, compiled pose routine and 01267E30 relocation unchanged.
* Strict ncmp27zsx -> ncmp27zsz: 333 -> 328 duplicate names (578 -> 569
  reports), 117145 -> 117135 unresolved (149742 mentions). Ten retired
  probe dependencies, not ten new implementations. No additions. Same
  1383 startup blockers, 7203 sections; 3020 inputs, still LNK1120.
  CRT and Gamebryo 0/0 passed. No Bethesda module input change. Next:
  collision body accessors. No x64 inference.
  Link log SHA256: b4d8ce305c65b60ecff4ed8ea93de6c6b1adceb7dc1006028e22e4b0eb5e7325.

### 2026-12-27: Win32 collision body fields and root traversal

* Rebuilt 18 files, including 2074's remaining setter. Keep the
  hkpShapeV overload separate. All 1551 retained routines and their
  references match, no external lost. 121 calls to the five methods.
  /Od and /O2 checked key/shape updates, unchanged motion and parent,
  root walk and self-root. CRT and Gamebryo 0/0 passed. No Bethesda
  library input change.
* Strict ncmp27zsz -> ncmp27ztb: 328 -> 323 duplicate names (569 -> 559
  reports), unchanged 117135 unresolved (149742 mentions), no additions.
  Still 1383 startup blockers and 7203 sections. LNK1120, 3020 inputs.
  No x64 inference. Next: distinguish the generic Derived constructors
  by class layout and mapped thunks before assigning identities.
  Link log SHA256: 412b0d236d3d900a05856ef7856d2ce4d68e744583ce075271c1e050c314ea16.

### 2026-12-27: Win32 PlayerCharacter method ownership

* Keep combat group, modifier reset and action flags in 399 and ammo
  count in 397. Three variants include only the private declarations.
  PC 0x95ed80 adjusts this by 0x94, visits 77 floats at +0x244 and skips
  zero; preserve that adjustment without the extra null branch in 397.
  /Od and /O2 test_x86_player_owners passed both resets and group reads.
* All 388 retained routines and relocations match the previous objects;
  no mapped routine lost across six units. CRT and Gamebryo 0/0 passed.
  Strict ncmp27ztb -> ncmp27ztc: 323 -> 319 duplicates, 559 -> 546
  reports. Same 117135 missing names (149702 mentions), 1383 startup
  blockers and 7203 sections. LNK1120; no x64 retest. Next: track stats.
  Link log SHA256: 69312fa90c2c4229f08f50f4f9c8252954bc2420cb0a574a628acb042b441e34.

### 2026-12-27: Win32 variant helpers in animation, serialization and perks

* Retain track helpers in 1704, data methods in 1941 and entry point
  routines in 2657. All 12 removed copies match their owners in source,
  machine code and relocation targets. The four variants still supply
  their distinct mapped bodies. Seven rebuilt units, 409 retained C++
  routines unchanged; no external lost. test_x86_variant_helpers /Od
  and /O2 passed; CRT and independent Gamebryo 0/0 passed.
* Strict ncmp27ztc -> ncmp27ztd: 319 -> 309 duplicates, 546 -> 534
  reports; no new diagnostics. Same 117135 missing names (149697
  mentions), 1383 startup blockers and 7203 sections. LNK1120; no
  x64 retest. Next: compare continuous-simulation solver variants.
  Link log SHA256: de68eecf841f6bcd8989e6ddd95d36fe40f87a01b43047e47b2fd5d9068fc9b9.

### 2026-12-27: Win32 continuous simulation overload owners

* Across 3020 objects all six references to four repeated methods are in
  2340, including the three final checks also seen in PC 0xD0F300.
  Keep that unit's resource/allocator views; keep raw overloads separate.
  All 41 mapped entries across 2340-42 and 501 retained C++ bodies
  and relocations checked. No remaining calls to the variant routerHeap
  or GrowArray(Heap&); both float getters have identical providers in 2012.
* /Od and /O2 checked partition and activation, not full solver simulation.
  CRT and independent Gamebryo 0/0 passed. Strict ncmp27ztd -> ncmp27zte:
  309 -> 305 duplicates (534 -> 527 reports); 117135 -> 117134 missing
  (149670 mentions) from an unused Heap overload dependency, not a new
  implementation. No additions. 1383 startup blockers, 7203 sections,
  LNK1120. Next: compare combat group variant ownership. Win32 only.
  Link log SHA256: c27fab1e2ce0a86c7938ad475977de5bca96285309a5ca1d639ae5398e14fa79.

### 2026-12-27: Win32 combat target access, detection and search

* Replace the void/empty local declarations with GetAtPointer(int)
  (2707, 0096A330, buffer +4, stride 104), GetAt(int) (296, 0096A2B0)
  and GroupPrefix::GetCombatTarget (295, 009871C0, array +8). Preserve
  the member dereference at 00968630 and the separate two-argument removal.
  Use 295's 009865D0 actor lookup and 2708's 009839B0 dialogue method.
  All 38 calls checked against PC targets. Retain 295's detection and
  search; NiPoint3 construction already matches 006815C0. Use &location
  for its other identity read. The existing native FindMember migration
  predates this change. No edits to the original matching manifest.
* Strict ncmp27zte -> ncmp27ztf: 305 -> 301 duplicates (527 -> 523
  reports), 117134 -> 117108 unresolved (149574 mentions), none added.
  Unchanged 1383 startup names and 7203 sections. CRT, independent
  Gamebryo 0/0, test_point_zero and test_x86_combat_targets (generated
  x86 source tree argument, two groups x 1024 entries, /Od and /O2)
  passed. No gameplay claim; LNK1120. Next: MiddleHighProcess variants.
  Link log SHA256: 97adc26145e8d53fa8d2648feecc7981afb4b208fd9e24988efedf3b749eba1e.

### 2026-12-27: Win32 middle-high actor processing

* Retain 371: PC 00917E44 and 00917E88 dispatch through +214;
  00928764 and 009287A1 select +410 rather than +4C4 before 00629670.
  Retained all 179 mapped entries including 373's 0091B700 and its
  inventory operation deleting destructor. All 231 retained C++ bodies
  and references match. The TESCreature type descriptor has 13 other
  providers. test_x86_package /Od and /O2, CRT and Gamebryo 0/0 passed.
* Strict ncmp27ztf -> ncmp27ztg: 301 -> 297 duplicate names, 523 -> 519
  reports. 117108 -> 117101 unresolved (149483 mentions) from superseded
  variant dependencies. No new names. 1383 startup blockers, 7203
  sections; still LNK1120. Next: shared array and key helpers.
  Link log SHA256: 7b5ba7f48263c5f4c03bb8ecaf466b95f550b1494b69219dcde5e392085ee053.

### 2026-12-27: Win32 TCB key tangents, integer data copy and bounded lookup

* 00A2C890 passes a 28-byte stride. Use the same ScalarKeyA2 at
  00A2C7A0 and 00A2C6A0. Restore three calls to the full calculation
  with read-only PC double constants 0.5 and 2.0. Write ds/dd at +14/+18
  (hex), not tension/continuity. Insert still zeros all three shape
  values. test_x86_tcb_float on generated headers /Od and /O2 passed
  endpoints, uneven spacing, nonzero shape parameters and input guards.
* Connect 00C61430 to the existing NiIntegersExtraData copy at 00A99870
  instead of six empty definitions. The rebuilt caller's only change is
  the call target. Preserve the mapped 004DCDF0 bounded lookup. 16 units,
  1126 C++ bodies retained, CRT and standalone Gamebryo 0/0 passed.
* Strict ncmp27ztg -> ncmp27zth: 297 -> 294 duplicate names (519 -> 507
  reports), 117101 -> 117099 missing names (149474 mentions), no new
  errors. Same 1383 startup names and 7203 sections. LNK1120; no x64
  retest. Next: inspect extra-data string and reference-array owners.
  Link log SHA256: 3ac7d1cb96baec3700678e48255e52a7d8b7547d04416f33fb755e558381ebc2.

### 2026-12-27: Win32 Havok vector broadcast and transform columns

* 772 owns broadcast: PC 00630ED0 branches on 0..3 with shuffles
  00/55/AA/FF and skips the write otherwise. All five redundant
  definitions removed. Use 2089's direct getColumn on the common
  hkTransform layout, including translation at +30 (hex).
  test_x86_vector_lanes /Od and /O2 passed negative/invalid lanes,
  signed zero, NaN payload, infinity, and all four column addresses.
* 11 units rebuilt, 792 retained C++ bodies and relocations unchanged.
  No external or previously emitted mapped entry lost. Strict ncmp27zth
  -> ncmp27zti: 294 -> 292 duplicate names (507 -> 498 reports), no
  additions. Same 117099 unresolved (149474 mentions), 1383 startup
  names and 7203 sections. Gamebryo 0/0 and CRT passed. Still LNK1120.
  Next: distinguish quaternion multiplication variants and menu string
  ownership before consolidation. Win32 only.
  Link log SHA256: b1a341691bbadfddd44412ee3154ea5cdd62a3259edabc9737c45a58fedac27e.

### 2026-12-27: Win32 Havok quaternion multiplication

* Retain 1692's PC 00C66320 order: a cross b plus the two scaled
  imaginary components, w product minus the three-component dot.
  Both arguments read before the store. Removed the four conflicting
  staging copies. test_x86_quaternion_product passed 147 products per
  mode including left/right overlap and noncommuting inputs, /Od and /O2.
* All 1420 retained C++ routines and relocations match; no previously
  emitted mapped name lost. Unmapped inline Dot3Quad no longer emitted,
  zero remaining references across 3020 objects. CRT and Gamebryo 0/0
  passed. Strict ncmp27zti -> ncmp27ztj: 292 -> 291 duplicate names
  (498 -> 494 reports), same 117099 missing names, 149474 mentions,
  1383 startup blockers and 7203 sections. LNK1120. Next: extra-data
  variants; handle BSMenu's distinct string implementation separately.
  Link log SHA256: 9c1a76b700b6fb4f3c6c8252d9b590676f64421bb8e391f859659f6805e94d8a.

### 2026-12-27: Win32 extra-data helper ownership

* Use ExtraDataObjects (0728) for TESObjectREFR array GetAt, lock
  EnumToNumericValue and the three matching string copies from RTTI
  variants. All seven removed bodies match their owner including
  relocations. BSMenu's different Set overload implementation remains
  a separate conflict pending the menu test and library comparison.
* Four units rebuilt. All 412 retained C++ bodies and relocations match;
  no mapped entries or external names lost. Variant helper and scene
  array regressions passed /Od and /O2; CRT and Gamebryo 0/0 passed.
  Strict ncmp27ztj -> ncmp27ztk: 291 -> 289 duplicate names (494 -> 487
  reports), no additions. Same 117099 unresolved (149474 mentions),
  1383 startup names and 7203 sections. LNK1120. Next: check string
  ownership and distinguish unrelated same-named local constructors.
  Link log SHA256: a93105546d809e06b060d5caaae6e3a677280ce39245dfe7c34e2d5d81c5af81.

### 2026-12-27: Win32 spline and wavelet animation owners

* Keep the spline search with readKnots (00E32F10 calls 00E32D90).
  Keep aligned block sizing with 00E2FB30 (two calls to 00E2FA60)
  and the existing SSE preload there. Three matching copies had no
  callers in the two variant objects. All 99 retained C++ routines and
  relocations match and all previously emitted mapped entries remain.
* test_x86_animation_owners passed /Od and /O2 (768 byte-time inputs,
  repeated knots, 48 block offsets/lengths including the last block,
  preload bounds). Gamebryo 0/0 and CRT passed. Strict ncmp27ztk ->
  ncmp27ztl: 289 -> 286 duplicate names (487 -> 484 reports), unchanged
  117099 unresolved (149472 mentions), 1383 startup names and 7203
  sections. Still LNK1120. Next: check the cubic matrix factor in
  00C8CDF0 before consolidating the rigid body copies. Defer interleaved
  frame lookup: the PC routine clamps and dispatches via a virtual slot.
  Link log SHA256: f7f50d078ae02cd6d9531494e956468ab389efc2c569f7e9986df2d176cfaa9f.

### 2026-12-27: Win32 rigid body motion and clone scaling

* Keep 2920's motion test (00C8CCE0: 1, 2, 3, 6) and scale helper
  (00C8F2A0 calls 00C8CDF0). The PC multiplies twice before spilling
  the factor: scale cubed on the 3x3 at +70, linear on all four +A0
  lanes and +B0. Neither old copy had the second multiply. Preserve
  the three matrix padding lanes. Both keyframe entries remain in 2921.
* test_x86_rigid_owners passed /Od and /O2: 21 motion values, eight
  factors against x87 with full record comparison. 135 other retained
  routines and relocations match, same external set. Gamebryo 0/0 and
  CRT passed. Strict ncmp27ztl -> ncmp27ztm: 286 -> 284 duplicates
  (484 -> 482 reports), unchanged 117099 unresolved (149472 mentions),
  1383 startup names and 7203 sections. Still LNK1120.
* Next: 2875 owns both Hull::ProcessEntries plane calls to 00E2CFE0;
  compare Face::ComputePlane variants for degenerate faces. Do not
  consolidate the E6 staging context placeholders as implementations:
  00E62AF0 calls 00E62AC0 and 00E7AED0 calls mapped 00E7ACB0 twice.
  Link log SHA256: ccd471ddfb185965c36030d14ed38278f4e4918d13f1ac6dafebc46c9cf6c4fd.

### 2026-12-27: Win32 hull face plane owner

* 2875 has both calls from 00E2D440 to 00E2CFE0. Retain its matching
  cross product, reciprocal-square-root refinement, zero mask, and
  distance at +40. No variant calls. test_x86_hull_plane passed /Od and
  /O2 for both windings, repeated and collinear vertices, distance,
  returned first vertex, unchanged edge pointers and flags.
* 72 retained C++ bodies and both mapped C routines unchanged including
  relocations. The two unused local dot3 helpers dropped with their sole
  callers. Gamebryo 0/0 and CRT passed. Strict ncmp27ztm -> ncmp27ztn:
  284 -> 283 duplicates (482 -> 480 reports), same 117099 unresolved
  (149467 mentions), 1383 startup names and 7203 sections. LNK1120.
* Next: welding 2217-2219. PC 00DDEB70 calls the descending comparison
  00DDCDA0; 00DDED60 calls 00DDCE80 for a separate strict tolerance
  comparison at +8 (0.001f). Check equality and unordered inputs.
  Link log SHA256: b00eb3bf0b7a65d94576520446920e4c0f03e52dc402c1a6940a01de6713c0cb.

### 2026-12-27: Win32 mesh welding histogram comparisons

* Correction to the previous lead: 00DDCDA0 is ascending. The x87
  comparison is right vs left; AH & 41h rejects less, equal and unordered.
  The 00DDEB70 sort passes (item,pivot) then (pivot,item). Keep 2217's
  independent 00DDCE80 test: absolute delta strictly below 0.001f means
  same. 2218 and 2219 have no callers of either helper.
* test_x86_welding passed /Od and /O2: 81 pairs per mode including
  adjacent floats, NaN and infinities, plus 64 record sorts. Only
  comparator operand order changed among the surviving bodies; 119
  others unchanged, same external set. CRT and Gamebryo 0/0 passed.
  Strict ncmp27ztn -> ncmp27zto: 283 -> 281 duplicates (480 -> 476
  reports), unchanged 117099 unresolved (149467 mentions), 1383 startup
  names and 7203 sections. Still LNK1120. Next: connect the histogram
  to its actual sort, splice and reserve implementations.
  Link log SHA256: 0e20b82d8fcd0cf6cbf0605ff17ba5f9227688e13ca1c3dfeda627630ea97031.

### 2026-12-27: Win32 pose, stream and pixel helper owners

* 2797 owns the pose product and index resize; use Gamebryo's raw
  00AA1070/00AA10F0 pair at 00A5B790 and final free at 00CCCEC2.
  2800 owns 00CE5360 and 00CF0E90. 2896 retains the +24 dispatch
  00E9E840 and pixel reader used by 00E8A609 (00E8A1F0).
* The initial ztp probe exposed two overwritten variant rules. Its
  superseded log digest was 09cd1bf8a6dba20d49b7b26a7e50db372487296803b8b7b9047d99fe0f82b9c1.
  Combine both sets of signatures. test_x86_staging_owners now checks
  all eight generated variants plus sparse/truncated arrays, allocation
  balance, quaternion operand aliasing, stream endian flags 0/1/2,
  virtual dispatch and all four pixel slots including type 19. Passed
  /Od and /O2 alongside quaternion and welding regressions.
* Rebuilt 11 units. All 906 retained C/C++ bodies match including
  relocations after resolving compiler labels and the verified heap
  target pair. Same external definitions and all mapped entries kept.
  CRT and Gamebryo 0/0 passed. Strict ncmp27zto -> ncmp27ztq:
  281 -> 275 duplicate names (476 -> 462 reports); only FreeStorage
  cleared, 117098 unresolved (149464 mentions). No additions. Same
  1383 startup names and 7203 sections. Still LNK1120. Next: 2668 and
  2669 iterator wrappers and the separate histogram dependency chain.
  Link log SHA256: ac95059a0c8ff112661ccd930b5143e84c6c7bf886e8b43799b3c87cbb139bbf.

### 2026-12-27: Win32 006603A0 iterator dispatch and actor package owners

* Unit 2668 keeps the four mapped routines; 2669 keeps ActorCause's
  distinct ClearActor unchanged. The dispatcher passes the two unwrapped
  iterators to 006605D0 (88-byte stride) in the PC order, not 00660510
  (28-byte stride). Keep noexcept(false) on both C-linkage
  declarations: /EHsc /O2 terminated
  the initial isolated test at the first deliberately thrown exception.
* test_x86_iterator_range passed through 00660230 /Od and /O2 with
  instrumented copy/destruction: all five throw points destroyed only
  the completed prefix in ascending order and rethrew; full and empty
  ranges passed. The production element constructor and cleanup remain
  unresolved. The other 95 retained routines match. Gamebryo 0/0 and
  CRT passed. Strict ncmp27ztq -> ncmp27zts: 275 -> 271 duplicates
  (462 -> 458 reports), only _CopyConstructRange cleared (117097
  unresolved, 149451 mentions). No additions; unchanged 1383 startup
  names and 7203 sections. LNK1120. The superseded ztr probe produced
  the same log hash. Next: collision flags and controller-list ownership.
  Link log SHA256: 00fba715c7ce69d395bda4840f1fee2a7c5acf8f55e2d1f2cb847d093709111f.

### 2026-12-27: Win32 world collision and controller list owners

* 2781 owns the 00C85D20 inverse collision flag and slot 49 callback,
  Apply and the 00C80570 controller removal using the 011F6238 manager.
  2782 keeps the low-seven-bit layer check and subobject destructor;
  all three units keep their distinct mapped entries. The retained
  routines match in code and references after resolving string labels.
* Connected 006E5CC0 assignment and 004EE840 list cleanup. The Win32
  test_x86_world_owners harness passed /Od and /O2 with instrumented
  references and free calls: head replacement, tail unlink, teardown
  order, absent/null keys, collision updates with and without an object,
  all 128 layers and forwarding the subobject field. The integer-typed
  NiFree target remains unresolved; this does not test that allocator.
* Strict ncmp27zts -> ncmp27ztu: 271 -> 266 duplicates (458 -> 450
  reports), 117097 -> 117095 unresolved (149440 mentions), no additions.
  Only ControllerPtr assignment and ControllerList destruction cleared.
  Same 1383 startup names and 7203 sections. CRT and standalone Gamebryo
  0/0 passed. LNK1120 remains. Next: remaining multi-owner variants.
  Link log SHA256: a852054e277a15c7071c6a3cec73865328983689f45195dca4dde1431859ed0b.

### 2026-12-27: Win32 Havok viewer and graphics helper owners

* Island, world and vehicle viewer base units keep the constructors,
  key methods and factories. Confirmed secondary-base adjustments of
  40/8/44 against 00D65210, 00DDCD60 and 00D63E00. The forward targets
  are unchanged; their unresolved implementations are not inferred here.
* 00E7AF05, 00E7AF49 and 00E7BA0E call 00E7ACB0. Route both format
  filters and display initialization to that entry, removing the wrong
  partial global switch. Only those four objects referenced the global
  symbol. Keep the tile and helper definitions once in 2891. The 552
  retained code bodies matched after resolving string labels and the
  three intentional call retargets. All previously defined mapped entries
  remain. Win32 test_x86_variant_helpers /Od and /O2 passed, including
  118 table cases, invalid formats, DXT1, both flags and the 00E695C0
  +0x700 tile argument. Check the generator path count too: an earlier
  viewer probe lost a rule to an overlapping file key (ztv SHA256
  ef52665beaf4c424cb10480faea13efea369fa47d8d366297af161c2560782ae).
* Strict ncmp27ztu -> ncmp27ztz (six ztx viewer objects plus four ztz
  format objects): 266 -> 254 duplicates (450 -> 432 reports), unchanged
  117095 unresolved (149428 mentions), unchanged 1383 startup names and
  7203 sections. No additions. CRT and standalone Gamebryo 0/0 passed.
  LNK1120 remains. Next: 2831-2834 pivot, transform and KD tree owners;
  preserve the hidden single-byte result buffer at 00D98CA0.
  Link log SHA256: 3174819e104c1185c6d9ccbf01dad4b3a5a8ca76251a05fc328db45e4cdf1007.

### 2026-12-27: Win32 KD traversal, pivot and collision variant owners

* Keep 2831's mapped pivot/transform and scalar KD traversal, with the
  shared byte fill. PC 00D84C50 selects 0/1/2/6/7/8/9/12/13/14/15.
  00D85040 uses +0x20 with strides 16 or 64 and translation at +0x30.
  00D99F50 now uses the real four-argument declaration. The fifth push
  is the hidden one-byte result destination (20 bytes caller cleanup).
  MSVC warns C4190 about the mapped C-linkage symbol returning a C++
  record; the only native caller is C++ and its Win32 ABI was checked.
* test_x86_kd_tree /Od and /O2 ran both production routines with
  fixture router and collector: null/empty inputs, hit followed by miss,
  packed key, parallel miss, zero length, default/rounded stack reservation
  and restoration before finish. No retail inputs required for tests.
* 2048 keeps the mapped hull wrappers (00D339D0 and 00D33B90); 2049
  keeps processCollision. 2138 owns the 12/8-byte adjustors; 2139
  retains its ray job. All mapped definitions survived. Only the
  multi-tree caller changed among retained routines after string resolution.
  The shared Derived name still conflicts elsewhere. The 00DF9470
  deleting destructor signature still needs separate work.
* Strict ncmp27ztz -> ncmp27zua: 254 -> 244 duplicates (432 -> 415
  reports), 117095 -> 117090 unresolved (149396 mentions); five
  variant-only collector references gone, not five new definitions.
  No additions, same 1383 startup names and 7203 sections. CRT passed,
  Gamebryo 0/0. LNK1120. Next: 00D36930 must forward five arguments
  to 00D34810, not call a no-argument placeholder.
  Link log SHA256: de6dd44a04e33be429826acf181a7225694d02e8c4253a496a514e209c002cc2.

### 2026-12-27: Win32 symmetric linear cast and agent tables

* 00D36960 calls 00D36930; the PC tail-jumps to 00D34810. The native
  wrapper now forwards five words and cleans up 20 bytes. 00D33D5D and
  inverse table entries at 00D36BC8/00D4433B select that same target.
  The direct slot at 00D36C30 and 00D44375, and both paths in the inverse,
  now use 2020's 00D43B90. Keep 2810's dispatch at slot +0x30 and its
  table writers; 2812 retains both distinct mapped entries.
* Initial zub probe (SHA256 2f6796634d9123b1611f130169f9880870999e83dac7d0911580a520471d4d84)
  changed the context tag used by child timing and a list virtual.
  Keep the full struct with the direct users. Final COFF comparison:
  same external definitions, 654 of 655 retained bodies unchanged,
  only intended cast references changed after resolving string labels.
* test_x86_linear_cast /Od and /O2 passed: both table slots and flags,
  original 112-byte input unchanged, sign flip on all lanes of the copy,
  swapped bodies and optional start collector. The downstream call was
  instrumented, not a full collision dispatcher test. The inverse mask
  and collector vtable still require independent definitions. The variant
  helper regression passed both modes.
* Strict ncmp27zua -> ncmp27zuc: 244 -> 241 duplicates (415 -> 412
  reports), 117090 -> 117084 unresolved (149380 mentions). No additions,
  same 1383 startup names and 7203 sections, CRT passed and standalone
  Gamebryo 0/0. LNK1120. Next: 00D349B0 and sign-mask owners, plus
  remaining same-source variants.
  Link log SHA256: a3ce22d012c2f0212f5b3b3629074661def7eb0c77c1bf2e0e6820775093dd62.

### 2026-12-27: Win32 query, viewer, proxy and enum list owners

* Retain the mapped constructors' support in 2117, 2129, 2465 and
  2786. Checked matching COFF bytes and relocations before removing the
  extra definitions. 00DF6DC0, 00D6AD80 and 00D6AD90 adjust by 8, 8
  and 40 respectively. All three deleting destructors stayed in the
  base objects. 2818 retains angular DOF; its separate array growth
  dependency is not inferred from the misleading audio label.
* PC 00D46E50 and 00D46E90 use 00D46E30 (next +4, count +20).
  Remove the helper that also added the first word. Keep all three
  mapped names with one node layout. test_x86_enum_list /Od and /O2:
  nonzero first word, empty lists, multi-level chain with empty middle
  node, 20-byte stride, negative-index fallback and inherited-first
  name matching. The string comparator was supplied by the fixture.
* 1355 of 1357 retained routines unchanged including references after
  resolving string labels. Only getEnum and FindByName changed;
  all mapped definitions remain. Generator ownership checks passed.
* Strict ncmp27zuc -> ncmp27zue (2818 rebuilt on ncmp27zud):
  241 -> 230 duplicates (412 -> 397 reports), 117084 -> 117082
  unresolved (149353 mentions). No additions. Same 1383 startup names
  and 7203 sections. CRT passed and Gamebryo 0/0. Still LNK1120.
  Next: remaining flag variants, including 1757-1758 and 2741-2744.
  Link log SHA256: 2ffcf47f821c155318ff5ee5ef9e085f4b820bca8e1f96a372db68fe2e4aa499.

### 2026-12-27: Win32 matrix, file, shader and stream variants

* Retain the 1758 matrix inverse and its scaling helper: PC 00DE8A47
  takes the reciprocal before testing abs(det) against epsilon, and
  00DE88A0 broadcasts the low lane across all four columns. Keep the
  affine caller in 1757. Matching helper bytes and relocations support
  single ownership in 2741, 2764 and 2845 across the AE/C0/DC variants.
* PC 00DCC5C0 passes the +8 stream to 00DCC3B0, not the int overload.
  Remove the matching-only placeholder and synthetic caller in these
  five units. Use the existing parser and CRT strtod (00ECDF2D passes
  a null locale to 00ECDE0E). The other unsigned-int declaration in
  1744 and other blocks referencing _stub_val remain separate.
* /Od and /O2 vector, variant and read-float tests passed: inverse
  product, singular and equal tolerance rejection without writes,
  numeric and invalid tokens, whitespace spanning 64 bytes, 255-byte
  boundary, stream position and return identity (test stream fixture).
  752 retained COFF routines unchanged in bytes; only GetFloatValue
  and readFloat changed call references. No mapped entry lost.
* Strict ncmp27zue -> ncmp27zug (7 units from zuf and 5 from zug):
  230 -> 221 duplicates (397 -> 385 reports), 117082 -> 117081
  unresolved (149300 mentions), no additions. Identical 1383 startup
  names and 7203 sections. CRT passed and Gamebryo 0/0. Still LNK1120.
  Next: verify distinct ownership in 2749/2750 vs 2604/2608 and 2747.
  Link log SHA256: 6ad98289c9bf0b60641a0dfc9ae7fb8cba21a9ed53ee2af27a46be905add5e54.

### 2026-12-27: Win32 SpeedTree vector lifetime and B2 owners

* PC 00449FD0 and 00B31270 create a 4-byte iterator proxy and set the
  three pointers at +12/16/20 to null. Use the port's ordinary global
  new/delete (00401000/00401030) and preserve the two allocator slots.
  00B37590/00B37660/00B377C0 use offsets 12,36,60,84,108; enforce
  132 bytes. 00B397F0 destroys plain spline points, not the nested
  float vectors of 00B1FE80/00B22650. Same stride, separate types.
* 006578E0 and 00B1E640 grow by half with a minimum of one extra slot.
  00B25E20/00B26570 transfer existing buffers and update proxy owners;
  00B22FF0 deep-copies the appended row. Removed the empty staging
  constructors/destructors; 2751 owns the native vector implementation.
  Retain 2747's B35F00 and 2749's B357D0 and B39210 (identical COFF
  plus references). B35F00's void result still needs separate review.
* All 300 mapped symbols present in nine rebuilt units. Three spline
  constructors changed only point-vector references; leaf/frond call
  order retained. /Od and /O2 test_x86_tree_vectors: tracking allocator,
  default spline, aliasing, growth, relocation, deep copy, forward frees
  and six allocation failure paths. test_gamebryo_moves and checkerboard
  passed both modes (existing palette C4291). Not gameplay tests.
* Strict ncmp27zug -> ncmp27zuh: 221 -> 214 duplicate names (385 -> 369
  reports), 117081 -> 117067 unresolved (149253 mentions), no additions.
  Same 1383 startup names and 7203 sections. CRT passed, Gamebryo 0/0.
  Still LNK1120. Next: inventory, roulette and viewer variant ownership.
  Link log SHA256: 3fb9162fca0e50e46390d3e9971702e0fcf28e7827eedd12f21db2ea23221ef3.

### 2026-12-27: Win32 inventory, roulette and TES context variants

* Retain 493's 007B9020 destructor: PC 007B9093/E5 and 007B911E
  dispatch through +14 on the returned model, not Setting::Name.
  Keep 775's inventory bodies. 004CD9C0 has eight 00401000 calls
  alternating 12/32 bytes. Verified these sizes and global new in COFF.
* Replace FNStub's unconditional null result with the 00408DA0 +4
  pointer and non-null empty fallback. PC 00454B50 uses +E0 and
  both 00459D20 paths use +18. Rejected ncmp27zui (introduced one
  missing name) until 00511840 and 00511860 were verified at +30.
  Rejected probe SHA256: 26eaaa18c92df6f438ed20ebd72dd62f54cc47e6e8013acd7c285dd1c843af3c.
* 324 previously emitted mapped entries retained (14 original
  spellings already absent in 951); only the 8 allocations and
  5 text calls retargeted, with mapped instruction bytes intact.
  /Od and /O2 test_x86_game_variants: real name getters, grid
  boundaries and roulette selection with fixture data. No live
  inventory, model or save-game test.
* Strict ncmp27zuh -> ncmp27zuj (6 from zui plus 1052): 214 -> 208
  duplicates (369 -> 363 reports); 117067 -> 117056 unresolved
  (149141 mentions). No additions. Same 1383 startup names, 7203
  sections, CRT passed, Gamebryo 0/0. Still LNK1120.
  Next: 259 and 260 skeletal map and ragdoll builder ownership.
  Link log SHA256: eaefba69f6941835dbd21845b9d36408fd783a256098ccdc9d518b1bd63432d6.

### 2026-12-27: Win32 skeleton builder and temporary array owners

* 259 owns 00C7E3B0 and the byte-identical TempArray destructor.
  Removed only the competing bodies in 260; all 14 mapped entries
  across both units retained with identical instruction bytes.
  PC allocates 37 buckets at 00C7E408 and uses AA1070/AA10F0.
  Local array reserves now call hkArrayUtil::_reserve (C908C0)
  through the Havok router heap. Six reserve relocations and
  two map allocation/release targets changed in retained code.
* /Od and /O2 test_x86_skeleton_arrays: extracted production map,
  local array and reserve bodies with instrumented allocation,
  8/2/48-byte strides, borrowed parent indices, lifetime and
  cleanup. test_x86_variant_helpers passed both modes. Recursive
  bone collection still needs reconciliation; no in-game test.
* Strict ncmp27zuj -> ncmp27zuk: 208 -> 206 duplicate names
  (363 -> 361 reports), 117056 -> 117051 unresolved (149121
  mentions). Four obsolete dependencies dropped, one reserve
  connected. No additions. Startup 1383/7203 unchanged. CRT
  passed and standalone Gamebryo 0/0. Still LNK1120.
  Next: compare stack free and heap accessors in 259/2070/2539.
  Link log SHA256: 2548026434c27768459b813c0a83eac89a9611fce4c47951bc870ce4f691c59b.

### 2026-12-27: Win32 collection and path array variant ownership

* Removed six repeated definitions from 2070/2671. All 20 lost
  externals (including RTTI, tables and scalar deleting destructors)
  have byte- and relocation-identical owners in 259/1818/2016/862/891.
  The 006ABFE0 deleting destructor is now emitted by 862. PC
  006ABFC0/006B35F0 pass true to distinct typed clears. All 428
  retained code bodies match after resolving string labels; 2070's
  process signature already spells WorldOperationEntry as a struct.
* Win32 test_pathing_los (3 cycles, 2049 handles, zero live), /Od
  and /O2 test_x86_variant_helpers, CRT and Gamebryo 0/0 passed.
* Strict ncmp27zuk -> ncmp27zul: 206 -> 201 duplicate names
  (361 -> 355 reports), identical 117051 unresolved (149114
  mentions), startup 1383/7203 unchanged. Still LNK1120.
  Next: hkpShape::getType still duplicated in 1818 and 2483;
  separately verify the router reference in 2539.
  Link log SHA256: 71dbfc8be571109fd3bf774f36ed097503ff2aa192ba2f92e2f0c71edd8bd413.

### 2026-12-27: Win32 Havok transforms and shape type

* Removed eight duplicate bodies from sphere-box and welding-viewer
  variants (2037/2483). 00D6286A uses the rigid transform at +F0h
  (the former chain added E0h then 10h), and 00D628A1 reads +30h.
  Rotation and translation borrow rows zero and three. All four
  mapped routines retained; 112 common code bodies unchanged after
  resolving string labels. The remaining shape type read is at +0Ch.
* /Od and /O2 test_x86_vector_lanes now checks borrowed addresses
  and translation value. test_x86_variant_helpers passed both modes.
  Strict ncmp27zul -> ncmp27zum: 201 -> 195 duplicate names (355 ->
  347 reports); no added names, identical 117051 unresolved and
  149114 mentions. Startup 1383/7203 unchanged. CRT and 14-provider
  Gamebryo (0/0) passed. Still LNK1120, no gameplay test.
  Next: vehicle router access (2539) and shared placement new.
  Link log SHA256: 5a8e6a55c0aa3879c9a2e90e200f889e09e349b2ac4ce179e15cf96c8f93934f.

### 2026-12-27: Win32 ordinary placement new

* Six native units use <new> instead of defining the standard
  non-allocating overload. Kept the class and tagged overloads.
  All 375 common compiled bodies unchanged after resolving string
  labels, including both emitted CRT placement overloads. No lost
  mapped entry points (one original spelling absent in 1210).
* test_x86_placement in /Od and /O2 exercised generated ordinary
  array initialization and tagged PushBack with guarded storage.
  Variant helpers passed both modes. CRT and Gamebryo 0/0 passed.
* Strict ncmp27zum -> ncmp27zun: 195 -> 194 duplicates (347 ->
  341 reports), including one startup duplicate removed. Same
  117051 unresolved, 149114 mentions, 1383 startup unresolved,
  7203 sections. Still LNK1120. Next: Havok vehicle router and
  constraint filter versus post-simulation listener ownership.
  Link log SHA256: 59ee41653fd90edeed19c3da91aee6f16458c4f2c29ba7387a440ed543881997.

### 2026-12-27: Win32 collision filter, post-simulation and vehicle router

* PC D87BF0 installs constraint listener at +40h (010CB1E4),
  not the post-simulation base at 010CCF7C. Corrected all four
  earlier filter interfaces (+8/C/10/14h). The constraint listener
  destructor remains a visible dependency. 2354 owns the shared
  post-simulation destructor; contact viewer teardown stays separate.
* Matched 20 C85750 calls in nine vehicle routines to heap/stack
  operations. Unit 2539 has 18 direct shared router relocations
  plus one container getter call; 259 supplies the getter. No lost
  mapped entries across eight units. /Od and /O2 isolated filter
  layout and owned/borrowed vehicle teardown tests passed.
* Strict ncmp27zun -> ncmp27zuo: 194 -> 192 duplicate names (341 ->
  335 reports), 117051 -> 117050 unresolved (149106 mentions).
  No additions. Same startup 1383/7203, CRT and Gamebryo 0/0 passed.
  Still LNK1120. Next: constraint listener callbacks and viewer
  helpers; do not conflate unrelated adjustment thunks.
  Link log SHA256: 7195396d5690102028dc47de8ee0d7608577e50bbb6a2ce4211a190f342c146e.

### 2026-12-27: Win32 shape pair sort and four-word reset

* 2814 owns D36520; three alternate sort copies had identical code
  and recursive targets. D73410 now initializes its four-word member
  then calls D73400 on that member, as in the PC routine, without
  the unrelated Z0 cast. Removed all five Z0 copies.
* All 403 retained compiled bodies matched except that constructor;
  no mapped symbols lost. test_x86_variant_helpers in /Od and /O2
  verified subrange sorting, ties, unsigned order and reset bounds.
* Strict ncmp27zuo -> ncmp27zup: 192 -> 190 duplicate names (335 ->
  328 reports), unchanged 117050 unresolved, startup 1383/7203.
  CRT and Gamebryo 0/0 passed. Still LNK1120. Next: keep the two
  different static closest-point targets behind D315D0/D406A0.
  Link log SHA256: 69dc3ac9e274d08b5e816ad930225b87e9609a3a7fb72bfb87af9a64859d063f.

### 2026-12-27: Win32 closest-point variant wrappers

* D315D0 and D406A0 each pop 16 bytes and dispatch to different
  cdecl targets (D31110 and D40470). Removed five redundant
  variants, retaining 2009 and 2021 and the actual static target
  in 2023. All 258 retained compiled bodies and all eight mapped
  symbols in the five rebuilt variants preserved.
* /Od and /O2 test_x86_variant_helpers passed distinct wrapper
  dispatch and argument order against test callbacks (not physics).
  Strict ncmp27zup -> ncmp27zuq: 190 -> 188 duplicate names,
  328 -> 323 reports. Unchanged 117050 unresolved, startup
  1383/7203, no additions. CRT and Gamebryo 0/0 passed.
  Still LNK1120. Next: NiFixedString read, copy and assignment.
  Link log SHA256: daecd7f1651c2f91b23619e398c44a36c8eb88d397f368cef9107d962f96482e.

### 2026-12-27: Win32 fixed-string ownership and reference counts

* PC 43B1B0 returns the borrowed handle via 43B1D0. 48AF40
  increments before copying; 48AF70 and A2E750 use 0109B220.
  Assignment acquires before releasing and skips identical handles.
  The menu uses the same operations without a full-game dependency.
* First seven-unit probe resolved two helpers but exposed further
  inline owners: ncmp27zur SHA256 f31aa35ffaac27c153dc36b1e6f299a6afced156920f0ebda1c2278ed546a6af.
  Rebuilt 20 additional users and seven stream objects. Full-game
  scan now finds one getter (803), copy (1042), assignment (1428).
  No mapped entries lost. Native stream smoke targets retain the
  inline copy. /Od and /O2 test_x86_fixed_string passed borrow,
  empty, duplicate text, self-assignment, replacement and purge.
* BSMenu rearchived as mod27zur against mod27zsb, all 255 library
  combinations duplicate-free with identical missing sets; eight
  plus the 14 ni27se providers stayed 5484/0. CRT and standalone
  Gamebryo passed. Strict ncmp27zuq -> zur -> zus: 188 -> 185
  duplicates (323 -> 319 reports), 117050 -> 117048 unresolved,
  149101 mentions, no additions. Startup unresolved unchanged at
  1383 (7203 -> 7205 sections). Still LNK1120. Next: NiPointer
  lifetime and remaining empty-string data aliases.
  Link log SHA256: 4e0614bb5522d162ecf0993d325f82cfb4bc284e4663949680f23fb030a715ed.

### 2026-12-27: Win32 NiNode destruction and NiAVObject assignment

* PC 0045CEC0 null-checks then calls 00401970. PC 0066B0D0 checks
  identity, releases the old reference, stores the new pointer and
  calls 0040F6E0 if non-null. All 3020 inputs inspected: 14 destructor
  and 7 raw assignment emitters before this change. Mapped 387/1499
  now explicitly instantiate the corresponding shared template members.
  Preserve external mover pathing destructors. Update 29/1433 and
  particle users 1469/1577 to match. Unit 205 now clears only, as at
  00BD8FEA..00BD9062, without supplying an incomplete assignment.
* Seven objects rebuilt; no previously present mapped entries lost.
  Resolved relocation targets including string literals checked; only
  the grass destructor changed among retained routines. Four clears
  before Reset, offsets 0,4,12,8. test_x86_pointer_lifetime /Od /O2
  passed null, identity, release-before-store and acquire-after-store.
* Rebuilt BSCore/BSShader in mod27zuv, BSMenu mod27zur, others mod27zsb:
  255 combinations unchanged, no duplicates. With ni27se: 5484/0.
  Standalone Gamebryo 0/0. CRT checks passed. Strict ncmp27zus -> zuv:
  185 -> 183 duplicate names (319 -> 317 reports); 117048 unresolved
  (149101 mentions), startup 1383 unresolved unchanged, 7205 sections.
  No additions; LNK1120 remains. Next: pixel shader and GPU ownership.
  Link log SHA256: 76a00f4f4f9e4085b3541e03c50c4c48df93a14d7b0054f843fef34a1ee72778.

### 2026-12-27: Win32 shader and reference-object lifetime

* PC B66F20 drops one reference without a store. Pool resets still
  clear the slot. A5F860 snapshots the raw argument; C46270 reloads
  the source slot after the old object's release. Mapped 1516 and
  2769 instantiate these operations. Audit of all 3020 original
  objects: 10 pixel destructors, 3 GPU raw assignments and 11
  reference-object copy assignments. Keep the mapped functions;
  remove the incompatible partial forms in 1340 and 194.
* Rebuilt 153/194/1340/1516/1530/2769/2774. All previously present
  mapped entry points retained. Three pass helpers had identical
  instructions, private passRenderer and passDevice labels moved
  between anonymous namespaces but retained BSS offsets 4 and 8.
  Verified GPU Dec/Inc helpers use +4, zero-count virtual slot +4.
  test_x86_pointer_lifetime /Od /O2 passed last release, null,
  same pointer and source mutation on release.
* BSShader mod27zuw with BSCore mod27zuv and BSMenu mod27zur:
  all 255 no duplicates and no missing-set differences. Combined
  5484/0; standalone Gamebryo 0/0 and CRT gates passed. Strict
  ncmp27zuv -> zuw 183 -> 180 duplicates (317 -> 313 reports),
  no additions. 117048 unresolved, 1383 startup, unchanged. Still
  LNK1120. Next: scene child array SetAt at 00C1D7E0.
  Link log SHA256: d7461cc1aa603532587244df2f67dc28ed4a046502fac6c439be111970870349.

### 2026-12-27: Win32 scene child SetAt

* PC C1D7E0 initializes the function-local null pointer, updates
  size (+A) and occupancy (+C) separately and then assigns the
  reference, including a reload after release. Unit 1459 now uses
  the mapped 2764 specialization as 1532 already does. All 94
  retained routines unchanged, no mapped definitions lost. The
  incidental local copy operator remains available in 1530, 1624,
  2764 and native scene stream.
* test_x86_pointer_lifetime /Od /O2 passed sparse growth, alias,
  replacement, repeated removal, slot references and prior checks.
  No Bethesda library input changed. Standalone Gamebryo and CRT
  passed. Strict ncmp27zuw -> zux 180 -> 179 duplicate names
  (313 -> 312 reports), no additions. 117048 unresolved, 1383
  startup unresolved, 7205 sections, still LNK1120. Next: NiBound
  center/radius (004A51D0) and assignment (004A5250).
  Link log SHA256: 910d18eeb39083d4959a7970154e7da6daaf0b193765640f0fb45ecddc526bf6.

### 2026-12-27: Win32 bounding sphere ownership

* Keep unit 669's 004A51D0 and 004A5250. PC assignment calls the
  setter and returns this. BC1821 preserves the bolt center and writes
  2048 (01018BFC) at geometry data +1C via shape +B8. BB4EEC copies
  four raw words before light sorting, including the fallback case.
* Rebuilt 110/669/1405/1433/1459/1496/1589 in ncmp27zuy, 2760 in
  ncmp27zuyb. No mapped entries lost. Only bolt and light sorting
  changed among retained functions. Verified compiled offsets, 12+4
  byte copies and radius constant. test_x86_bound_owners /Od and /O2
  passed setter, self-assignment, aliasing, signed zero, bolt and
  neighboring word checks; not a bit-exact x87 NaN claim.
* BSShader mod27zuy, BSCore mod27zuv, BSMenu mod27zur: 255 unchanged
  missing sets, zero duplicates. With ni27se 5484/0. Standalone
  Gamebryo and CRT checks passed. Strict ncmp27zux -> zuy 179 -> 177
  duplicate names (312 -> 310 reports); 117048 unresolved, 1383
  startup unresolved unchanged, no additions. LNK1120 remains.
  Next: NiControllerManager wrappers and sequence activation.
  Link log SHA256: b1c08c460892d031112a6c512a81012679d44e6d2d58a4eb9671998e392de886.

### 2026-12-27: Win32 sequence activation and playing-list ownership

* NiControllerManager.inl owns the two mapped manager methods. Tile3D uses
  the three PC +8C stops and direct A34F20 start, as distinct from the
  manager API. Root animation, manager and crossfade use the same start.
  Reconnected chain, key and attachment checks. State changes use E7EC00
  on owner +44 and A311E0 for capacity with the Ni allocator pair.
* Five objects rebuilt; retained mapped entries. Focused /Od and /O2
  tests passed for forwarding, activation, sync rejection, timing,
  uniqueness, capacity and releases (stop slot and key match probed).
  Strict Win32: 117048 -> 117041 unresolved, 177 -> 175 duplicate
  names (310 -> 308 reports), no additions, 1383 startup unresolved
  unchanged. CRT checks and 14-provider standalone Gamebryo passed.
* Rebuilt BSMenu. All 255 combinations duplicate-free; 128 with BSMenu
  trade Activate for StartSequence, which is provided outside the slice.
  Combined still 5484/0. Full link remains blocked. Continue with shared
  definition ownership; verify text key helpers separately.
  Link log SHA256: 50400a853eb7e2eb162299f3e114a44694336735ddfc2821b091566c9ab70a15.

### 2026-12-27: Win32 mapped variant ownership

* Retained the address-map owners of eight routines across Actor,
  BGSTextureSet, NiQuaternion, Havok data, collision, MOPP and staging.
  Ten extra definitions had matching bodies, code and relocation targets.
  The generator verifies each removed body. No retained function changed
  instructions or relocation targets and no mapped entry was lost.
* Rejected the broader trial: TESObjectSTAT also emits a mapped destructor
  adjustor in its alternate unit; tree construction has different exception
  deallocators. Keep both until those paths are independently verified.
  Lockpick and cell reference lifetimes require separate testing.
* Strict Win32: 175 -> 167 duplicate names (308 -> 298 reports). The
  117041 unresolved and 1383 startup unresolved sets stayed identical.
  No module members changed. CRT checks and the independent 14-provider
  Gamebryo link passed. Full game still unlinked.
  Link log SHA256: 6882ee8beebcf327bc4ccd60f9148270823dc2bc146b2015f56f3478c57988ce.

### 2026-12-27: Win32 reference guard collisions

* 552526 and 78E858 retain through 633C90; both release via 45CEC0.
  Use NiPointer on the cell queue boundary and lockpick accumulator.
  Assignment at 78E8D5 clears before popping cull mode. The shape,
  request-list and input-stream helpers now have distinct class names.
  The cell queue method itself is still unresolved.
* Five units rebuilt; no mapped entry lost. Checked object calls,
  path-string and lambda differences and unchanged local helper bodies.
  Isolated /Od and /O2 tests exercised null and live references,
  both camera paths, queue lock and cull-mode release order. No render.
* Strict Win32: 167 -> 165 duplicate names (298 -> 296 reports),
  117041 -> 117040 unresolved (Guard::FUN_0066b0d0), no additions.
  Startup unresolved stayed at 1383. No modular members affected.
  CRT checks and standalone Gamebryo passed. Continue with duplicate
  compiler helpers; full game still does not link.
  Link log SHA256: 94826c0606bc53ae186fe018c3c3995260ed2deeaa6d7e1e612adaaa8aaed119.

### 2026-12-27: Win32 transform, particle and local lifetime helpers

* Six units, seven extra bodies: IsInvalid, colour inequality, particle
  initialization, skin partition base destruction, spawn base, nav array
  and 6F4640 cleanup. Compared code, relocation targets and vtable
  entries. All 191 retained routines match; even the additional compiler
  destructor bodies removed have identical providers. No mapped loss.
* Transform sentinels and colour operators passed isolated /Od and /O2
  checks. Strict Win32: 165 -> 159 duplicate names (296 -> 289 reports);
  NiScreenTexture still supplies another colour inequality. Unresolved
  117040 and startup unresolved 1383 unchanged. CRT and standalone
  Gamebryo passed. No modular members changed; full link still blocked.
  Check remaining colour copies and their BSMenu users separately.
  Link log SHA256: dd41311d6e38c972883db24a60da76c59bac523e46767336b5413732c5acfe3a.

### 2026-12-27: Win32 NiColorA operators and viewer strings

* A95660 calls 4A4C90, which negates 4A4CC0. Retain those operators
  in BGSPrimitive; queued debug prints compare the four fields locally.
  C60B20 makes three calls to A69720. Use the mapped colour formatter,
  including the verified 109C360 text, AA1070 allocation and A305B0.
  RGB and RGBA request prefix length plus 34 and 36 respectively.
* Four objects rebuilt. No mapped loss; NiStream struct/class spelling
  on SaveBinary remains pre-existing. Both optimization modes passed
  RGBA comparisons, exact RGB/RGBA text, sizes and guard bytes. Rebuilt
  BSMenu; all 255 combinations had identical unresolved sets and no
  duplicates. Combined 5484/0. CRT and independent Gamebryo passed.
* Strict Win32: 159 -> 156 duplicates (289 -> 286 reports); 117040 ->
  117039 unresolved; no additions. Startup unresolved unchanged at 1383.
  Full link blocked. Next check Tile sound handle ownership.
  Link log SHA256: 23ede609b2a6f50301ab8adc16caa94028a2935f2b85cacbf9985f746a1bba17.

### 2026-12-27: Win32 menu sound handle lifetime

* A0B110 conditionally plays the value returned by AD7550. AD8830 does
  not retain its address. Use that result directly, keeping 41A250
  construction and 418900 assignment with their mapped owners. Rejected
  the alternate inline trial that lost the mapped ListBox assignment.
* Of 324 retained functions in Tile only playback changed. Both /Od and
  /O2 passed default, assignment/padding, menu gate, empty/null name,
  invalid ID, flags 121h and one non-looping playback with a test audio
  endpoint. No live audio/game test. All 255 combinations duplicate-free,
  BSMenu sets unchanged, combined 5484/0. CRT and Gamebryo passed.
* Strict Win32: 156 -> 154 duplicate names (286 -> 284 reports), same
  117039 unresolved, 1383 startup unresolved. Full game still blocked.
  Check FontManager and glyph point users next.
  Link log SHA256: 7c4f6a24ba4f3ef3dc7b68eab4c3997cfb726412f80871e2cdfae67d27bed80b.

### 2026-12-27: Win32 menu font indexing and glyph coordinates

* 5BD5C0 and 452DC0 remain mapped in units 1118 and 1663. The first
  font-only attempt exposed additional providers. Audited all 3020 inputs
  and rebuilt 80, 99, 107, 671 and 1272. No mapped loss; the two
  non-menu callers retain all four point constructions. Menu reads font
  slots directly and writes UV pairs as in the PC routines.
* /Od and /O2 exercised the generated eight-slot selection, null manager,
  glyph order, icon corners, tile and scaled image writes. Rebuilt BSMenu:
  all 255 combinations duplicate-free, no changes in affected dependency
  sets. Combined remains 5484/0. CRT and standalone Gamebryo checks passed.
* Strict Win32: 154 -> 152 duplicates (284 -> 282 reports); unresolved
  117039 and startup unresolved 1383 unchanged. Full game not linked.
  Next: reconcile the Havok point collector and linear cast job variants.
  Link log SHA256: cfab3b45514126c2e04a2874dc5bdec9d9f0bfae6a64dd4e874b04a7029f0f61.

### 2026-12-27: Win32 Havok point collector and linear cast ownership

* Retain the initialized base in the closest-points job (reset loads
  7F7FFFEE, not FLT_MAX). Keep the DF71B0/DF71D0 models in the mapped
  linear cast unit and route sized delete through the actual memory
  router and heap blockFree. The alternate job still owns DF7340.
* Ten units rebuilt; all mapped routines retained. Only the sized free
  changed among retained bodies/relocations. Both /Od and /O2 exercised
  reset, empty/borrowed buffers and the 0x90-byte virtual release at a
  test allocator boundary. No Bethesda archive members affected.
* Strict Win32: 152 -> 147 duplicate names (282 -> 274 reports),
  117039 -> 117038 unresolved, no additions; startup unresolved stays
  1383. CRT and standalone Gamebryo passed. Game still does not link.
  Next: audit colliding adjustment helper classes in Havok viewers.
  Link log SHA256: df2e69be8de100b5571524c57db19b3da465ec5787ac8dc4bb3b15f4fd8bac5c.

### 2026-12-27: Win32 variant bodies and explosion hit reads

* 21 rebuilt inputs: retain 17 matching definitions, drop both null
  explosion getter placeholders in favor of the existing first-word
  read. 458B50 calls 559450; 9AFC30 uses +8, 9AFC50/70 use +14 and
  hasHit compares the signed count with zero. No mapped entry lost or
  retained routine changed in bytes/relocations. Excluded TESObjectSTAT:
  removing its O2 constructor also drops that unit's 51B6D0 thunk.
* 669FD0 body matches across both tree objects but the exception paths
  differ. The mapped unit retains sized deletes (F00230/42/54 pass
  F8/C4/C4); only the two unsized dependencies disappear. E4E3C0
  retains heap +10, slot +8 and size 90 in its primary unit.
* /Od and /O2 explosion and wheel tests passed. LOS passed three cycles
  with 2049 handles and no live objects. No modular members changed.
  Standalone Gamebryo and CRT checks passed. Strict full Win32:
  147 -> 129 duplicates (274 -> 253 reports), 117038 -> 117036
  unresolved, no additions; startup unresolved unchanged at 1383.
  No runnable link. Next: reconcile the remaining variant thunks.
  Link log SHA256: 0978aac1c94401cb20580114d645e9011ff626d2922f30c8a32b8695ce2e0f28.

### 2026-12-27: Win32 attack chance, triangle shape, vector and matrix

* Retain the mapped 8D0540 and B12940 definitions. Keep getInt24W
  in the GSK variant owning the non-inline copy. Both triangle shape
  variant constructors match the main mesh unit; its E21E30 destructor
  keeps the 8-byte heap release. Router lookup is still unresolved.
* Five rebuilt inputs; no mapped entry lost or retained instructions
  or relocations changed. Mesh plane, normal and position transforms
  passed /Od and /O2. CRT checks and standalone Gamebryo pass. No
  affected archive members. Strict Win32: 129 -> 125 duplicate names
  (253 -> 248 reports). Identical 117036 unresolved and 1383 startup
  unresolved sets. No game link. Next: 5E6EE0's context include aliases
  prevent a declaration-only build; keep 5E6C30 in its header unit.
  Link log SHA256: 61ecff6d56ed306eff71a2b5a587610deb3090cc280aca0585f910df08d7af82.

### 2026-12-27: Win32 activation choice loader

* 5E6EE0 now includes declarations only and uses the shared component
  header without the broken relative alias. Retain 5E6C30 in the header
  unit. Its +5C word store and +8 calls to 484AB0 and 484490 agree with
  the PC; MSVC adds a NOP before the epilogue. Loader bytes and
  relocations unchanged. No archive members affected.
* Strict Win32: 125 -> 124 duplicate names (248 -> 247 reports).
  No additions. Unresolved 117036 and startup unresolved 1383 sets
  unchanged. Standalone Gamebryo and CRT checks pass; no game link.
  Next: disambiguate viewer adjustors CD28B0, D691A0, D6A1C0, D67920.
  Their PC subtracts are 5C/08/28/28, all jumping to different deleting
  destructors; do not merge their synthetic AdjOwner classes.
  Link log SHA256: ad96d10cd4fe23fa104cbb3c642f2a55d4055fafdd3e7a1846dbdc417cf02dae.

### 2026-12-27: Win32 Havok context and viewer deletion

* Four units, 18 secondary-base entries: CD28A0..CD28F0 -> CD2900,
  D69190..D691C0 -> D691D0, D6A1B0..D6A1E0 -> D6A1F0, D678F0..D67920
  -> D67930. Native Secondary_<address>::Destroy replaces the matching
  project's synthetic names (matching sources and manifest untouched).
  Each PC subtraction and destination was checked against the rebuilt
  object including ret 4. D67930's native direct and virtual paths call
  the same destructor and class release. No other mapped entry dropped.
* Explicit and virtual releases use the heap after teardown, reading
  the two size bytes at +4. /Od and /O2 tested 18 offsets x four flags,
  callback order, returned address and updated unsigned size at isolated
  boundaries, not live viewer destruction. No modular archive changes.
* Strict Win32: 124 -> 121 duplicate names (247 -> 234 reports),
  117036 -> 116981 unresolved including synthetic helper dependencies,
  no additions. Identical 1383 startup unresolved. CRT and standalone
  Gamebryo pass. Full game not linked. Next: D63DD0 vehicle viewer.
  Link log SHA256: bc70fadf93766668ebb8c3296b9c2c51180075601da4a60d1a7bb505631f8bbe.

### 2026-12-27: Win32 vehicle viewer and ItemChange list ownership

* D63DD0..D63E00 secondary entries subtract 20/08/28/2C hex and
  forward to D63E10 with ret 4. Checked all four PC offsets, compiled
  targets and preserved the vehicle step code in the alternate unit.
  /Od and /O2 isolated tests pass for 22 viewer entries x four flags.
* Removing the unrelated Parent fixture exposed a hidden reference in
  730810. Its base now invokes the mapped 7240C0 initializer before SL
  construction at +4. All 174 listbox mappings remain; the only changed
  retained routine has identical code with a different constructor target.
  Both optimization modes verified table order, fields and registration
  with isolated boundaries; actual table data still needs resolution.
* Strict Win32: 121 -> 120 duplicates (234 -> 231 reports),
  116981 -> 116969 unresolved, no new names. Same 1383 startup unresolved.
  No modular members affected. CRT and standalone Gamebryo pass. No game
  link yet. Next: KD tree and world snapshot ThunkOwner collision.
  Link log SHA256: 89b1779aa192b21c384c2bc7d1132e82b7e0481e3cc0c4ad310dbdc8370b0567.

### 2026-12-27: Win32 locale, file buffer and vector helpers

* AC /Ob1 emitted arithmetic-only copies of ACE790 and ACFB90.
  AD0630 and ACC970 call the mapped /Od owners: increment at +4 with
  the unsigned maximum preserved; flush and close at +4C, then init
  with (0,2) even on error. Intermediate strict link: 118 duplicates,
  116969 unresolved. SHA256 4c7fd3f581afe4ef333ce12b226d43d08d915357b1f067a5afff565481e9ee09.
* ABA4F0 calls ABC260. ABC260 and AC03A0 both call AC0B00 (throw
  "vector<T> too long"). Remove the unmapped copies and correct
  ABC260's C import to the mapped C++ declaration. No mapped losses
  in the three rebuilt objects. Retained code unchanged except the
  intended import relocation. No affected modular library members.
* /Od and /O2 isolated harness: saturation, all eight file / flush /
  close combinations and empty, normal, overflow word allocations.
  Host exception boundary, not end-to-end CRT. Gamebryo and CRT
  checks pass. Strict Win32: 120 -> 116 duplicates (231 -> 227 reports),
  116969 -> 116963 unresolved, none added. Identical 1383 startup
  unresolved. Full game still fails. Next: 65F9E0 must return the
  pointer consumed at AB116B, despite a void declaration at 65F6C0.
  Link log SHA256: 2c0e30052fe5db30361f183b4170742e1cb3ef7b2696238f865c945080c9cbd9.

### 2026-12-27: Win32 point allocation and simple-array lifetime

* 65F380 stores the six-byte vector at +C/+10/+14 with allocator at +8.
  65F580 and 65F6C0 are value-returning members, not void. AB116B and
  65F6CD consume the sole 65F9E0 implementation. Use C++ linkage so
  /EHsc preserves bad_alloc. A C-linkage optimized test failed; both
  /Od and /O2 now catch the correct exceptions, including length_error
  at 65F640. Checked zero, max, overflow, stride and direct null return
  at an isolated heap boundary. 658C10, 65E310, 65E5E0, 65E670, 65E3A0
  also call 401000. The native headers resolve 659490's memset and
  supply 64E430's standard bad_alloc. Intermediate point link SHA256
  9d70a4d2828da0938531783612c46630c7b43cd276a53ba3d0938c8f82e06d0a.
* 6442E0, 72CE90 and 905910 restore different tables, then call
  8454F0(true). Native slots follow 104F3E8, 1070660 and 1088450,
  with 16/4/4-byte strides. The 6443D0 deleting entry is explicit
  instead of an empty synthetic destructor. All four replaced mapped
  symbols across these changes have typed native replacements.
* Trial SHA256 770e197fd597377cc3efd7cde859f65969ed296cc6b385c425fc776e1954b501
  exposed 39 additional objects requiring global Clear. All 58 calls
  in 56 mapped PC routines matched 8454F0. The simple-array unit now
  provides both names using the same trivial-element cleanup with
  virtual buffer release. Both optimization modes exercised all four
  slots, generated entries, null/reused buffers, flags and release order.
* Strict Win32 vs 193f088c: 116 -> 114 duplicate names (227 -> 224
  reports), 116963 -> 116944 unresolved, no additions. Global Clear
  leaves startup duplicates; 1383 unresolved startup names unchanged.
  CRT and 14-provider Gamebryo pass. No modular archive members changed.
  Full link still fails. Next: verify 0xAADE20 matrix and string layout
  against its competing arithmetic constructor before consolidation.
  Link log SHA256: 220a2828d4cca3ed36f6c62cd9f5253378ab6847b5cbae46b0761e1c10fddf6c.

### 2026-12-27: Win32 face-control matrix constructor and reader

* Replaced the arithmetic AADE20 copy and conflicting host STL specializations
  with a single 60-byte owner. Reused 449FD0, checked PC row/column offsets
  +18/+1C, inline string at +20 and 6593E0 release order. The Win32 generator
  remaps the destructor and both AADDE0/AADF50 resize symbols to this type;
  the AAAC10 reader's instructions are unchanged apart from relocations.
* Rebuilt 807, 2665, 2666 and 2737. Checked the by-value ret 40h convention.
  test_x86_face_control.py passed /Od and /O2 including a stream fixture,
  failed copies, heap and inline labels, capacity growth and suffix cleanup.
  This covers end insertion and suffix erase used by resize, not arbitrary
  middle insertion or the rest of FaceGen.
* Strict Win32 vs 4d0a2500: 114 -> 113 duplicates (224 -> 223 reports),
  116944 -> 116932 unresolved with no new names. 1383 startup names unchanged.
  CRT and 14-provider Gamebryo passed. No modular archive members changed.
  Full link still fails. Next inspect the colliding adjustment-thunk classes.
  Link log SHA256: 82d4e858d1c7f1829d97091a24404d3060feb33fd6bc3cc14302fbcf38a8beb4.

### 2026-12-27: Win32 Havok closest-point collector destructor slots

* DF6DB0 and DF6DC0 adjust this by -4 and -8 and jump to the DF6DD0
  deleting destructor. Replaced two unrelated void thunk models and the
  synthetic destructor model with the three existing virtual slots on
  hkCpuWorldGetClosestPointsCollector. The matching source is unchanged.
* Rebuilt 2129/2130: 66 retained routines unchanged. Checked actual COFF
  slot offsets, rel32 targets, weak external fallback to scalar deletion,
  three base destructors in reverse order and global delete. The collector
  and router fixture passed /Od and /O2. No modular archive members changed.
* Strict Win32 vs 6c1c97a8: 113 -> 111 duplicate names (223 -> 217 reports),
  116932 -> 116923 unresolved. Only matching-only references disappeared;
  no additions, startup unresolved unchanged at 1383, CRT and 14-provider
  Gamebryo passed. Full game still fails. Next: D65200 and D65210 for
  the island viewer, distinct from the three form-class adjustments.
  Link log SHA256: 7cb41cc163d65afbf14dfa180103babeb585d5c80d6933eb1e7634289624be69.

### 2026-12-27: Win32 physics viewers and form secondary entries

* DDCCB0/DDCC60 retain the first Physics context and detach before release.
  The island viewer registers at D651C0 and uses native secondary slots at
  +08/+20/+28; its post-simulation drawing stays in 2507. Moved DE2950
  and DE2980 to the contact viewer. Initial link exposed two remaining
  matching-only destructor consumers; connected D690D0 and D63CB0 to
  DDCC60. Eighteen rebuilt entries: -53 unresolved and -4 LNK2005 reports.
* Units 627/657/790 share no constructor. 4F9CB0 and 4FC1A0 adjust by
  -3C/-44 and pass flags to 4F9480/4FC170, which now use the actual
  destructor bodies. 40A120 adjusts by -30 and returns 409A50's inverse
  bit test. Verified COFF targets and stack cleanup across the six units.
* /Od and /O2: variant helpers, context lifecycle, process selection,
  two-viewer detachment and sized block release, all 256 ingredient bytes
  and deletion-flag forwarding passed. No rendering or live form deletion
  claimed. No changed members in the modular archives. CRT checks and
  standalone 14-provider Gamebryo passed.
* Strict Win32 vs 8d0fec4f: 111 -> 110 duplicate names (217 -> 211
  reports); 116923 -> 116859 unresolved (148740 mentions), no additions.
  Startup unresolved unchanged at 1383. Still fails to link. Next: group
  unrelated Derived receivers by PC target and check each secondary offset.
  Link log SHA256: 5ebff2200c3c5cbfc8fbab6533d1fbe3a7ec2ff57cc1abef857a5ff9822eff92.

### 2026-12-27: Win32 actor spell-list and AI save entry points

* PC 5FBF70/5FBFE0/5FC020 subtract 7C; 5FBF90/5FBFC0/5FC000
  subtract 90. Use the existing actor save-size, save and load methods
  (5F16F0, 5F18C0 and 5F1B30) rather than unrelated void declarations.
  Verified offsets and ret 4/4/8 in COFF. /Od and /O2 dispatch fixtures
  checked full receiver, 16-bit size, flags and load order; not a save roundtrip.
* Strict Win32 vs 22421a8b: 211 -> 208 duplicate reports, still 110 names;
  116859 -> 116841 unresolved (148722 mentions). No added names or startup
  changes (1383 unresolved). No modular members affected. CRT and standalone
  Gamebryo passed. Game still fails to link. Next: creature load paths
  5FBF80 and 5FC010 use the same offsets but a different load target.
  Link log SHA256: e38307ab21d6808ad86e2b075b64de379848d51d794a0cb33ed4aa2c1b678899.

### 2026-12-27: Win32 creature secondary entries and legacy record

* The PC spell and AI subobjects at +7C/+90 go to creature methods
  5FB180/5FB1E0/5FB270, not the actor versions. Call the verified base
  methods first, then size/save/load three single bytes at +12D..+12F
  for mask 200h. The PC combat-style branch has a zero mask. 5FBFF0
  adjusts by -DC to 5F75B0, which calls 5F7900, not 83DEC0.
* Checked all seven COFF entries, return widths and underlying calls.
  /Od and /O2 passed dispatch and byte-order round trips with and
  without the flag, preserving adjacent bytes. Test boundaries record
  actor/base I/O and destruction requests; not an in-game save test.
* Strict Win32 vs a62fbc3e: 208 -> 207 duplicate reports, 110 names;
  116841 -> 116813 unresolved (148691 mentions), none added, startup
  still 1383 unresolved. No modular members changed. CRT and standalone
  Gamebryo passed. Full link still fails. Next: TESLight +8C size/save
  entries, checking the actual destinations before assigning names.
  Link log SHA256: d3144c07aad43595ae353f4fd9f66eb491b4cb4cc4908c2750f05b0ffe2a3b75.

### 2026-12-27: Win32 light record secondary entries and legacy form flags

* PC 0050E680/90/A0/B0 use -8C for size/load/save and -3C for deleting destruction. Keep both load arguments. Replace the synthetic secondary classes, not their required operations. Use the same save manager for value reads and writes. Base 00484C20/50 saves four bytes under bit 0 and merges only the reference/non-reference mask selected by RTTI; the value at +90 is independent under bit 1.
* Four Win32 units rebuilt; test_x86_light_entries.py /Od and /O2 exercised all four combinations, both simulated RTTI outcomes, receiver adjustments, record order, and surrounding bytes using in-memory data, not game saves. CRT ownership, registrations, runtime and 14-provider Gamebryo passed; no changed members of the 22 archives.
* Strict 3,020-object link: 116,813 -> 116,792 unresolved (148,429 mentions), 207 -> 205 duplicate reports, 110 distinct duplicates. No additions, same 1,383 unresolved startup names. Not runnable. Next: separate the remaining value-form secondary entries.
  Link log SHA256: db5a5a5732e11d5139ca3fec877df99009034415497dc0f09b65faa29ca72584.

### 2026-12-27: Win32 value component record dispatch

* Replaced the synthetic constructor/vtable scaffolding in tesvalueform.cpp with 20 typed entries. Verified PC receiver deltas and branch targets separately: +58, +74, +78, +7C and +84 use 00484BF0/C20/C50 then 0048E9B0/9E0/A10. Book adds one byte at +C1 under 0x20. 0059BF50/60/80 forward only to base operations, unlike the +78 ammo group.
* All 20 external entries present. Win32 test_x86_light_entries.py /Od and /O2 passed eight receiver groups x 16 cases, in-memory only. Checked 22 archive memberships (unaffected); Gamebryo 14-provider link and CRT checks passed.
* Strict link: 116,792 -> 116,731 unresolved (148,368 mentions), 205 -> 199 reports, 110 -> 108 duplicate names (ThunkPrimaryBase and ThunkSecondaryBase constructors cleared). No additions or changes in the 1,383 startup unresolved names. Full game remains unlinked. Next: prioritize remaining distinct duplicate providers.
  Link log SHA256: 7ccf20e4008858c3f09295ca34776ed2419881e25857b8b717dda027cba5ec3a.

### 2026-12-27: Win32 Gamebryo flag setter ownership

* Matched 16 direct PC calls (addresses in x86_av_flags.py) to 0043B370, which sets or clears the supplied mask in the +30 scene flags. Connect to the existing implementation, removing three empty definitions including the namespaced rigid setter. Preserve inverted shadow polarity. This does not reclassify unrelated task methods.
* Rebuilt 14 units. All 16 call relocations retargeted with unchanged caller instructions; test_x86_av_flags.py /Od and /O2 passed all masks, inverted shadow and adjacent bytes. No changed members among 22 archives. Gamebryo and CRT checks passed.
* Strict link 116,731 -> 116,730 unresolved (148,359 mentions), 199 -> 198 reports, 108 -> 107 duplicate names. No additions, same 1,383 startup unresolved names. Next: verify static-object destructor adjustment ownership and identical math helpers.
  Link log SHA256: 851d218f70c367e657682e1240fe0b86e3f7e518f03f41fc6e997e4ddfd04aa7.

### 2026-12-27: Win32 static object and repeated helper ownership

* 0051B6D0 subtracts 30 hex and jumps to the deleting destructor. Primary TESObjectSTAT emitted all 39 external definitions of its variant with matching section bytes and relocation targets, including both destructor entries. Keep BSStringT<char> destruction in bsstring, NiPoint3 inequality in NiTransformInterpolator, swept access in the BV stream agent and Tile::IsSpecial in tilemenu. Each matched retained code and relocations.
* Five units rebuilt; no retained function differences in these objects; none are archive members. Win32 variant helpers passed /Od and /O2. CRT and 14-provider Gamebryo passed.
* Strict link: 107 -> 102 duplicate names, 198 -> 193 reports. Unresolved unchanged at 116,730 (148,269 mentions), same 1,383 unresolved startup names. Next: pair and vector ownership in Havok.
  Link log SHA256: 20874bb179acffb13730d8e542b1eff7bf572834f43aeaa1f3df06e0ef017a8d.

### 2026-12-27: Win32 Havok pair, scalar and vector ownership

* 00D873B0 stores the two words in order; 005DBF20 loads the scalar with cleared upper lanes. Keep hkdataobjectnative and the mapped script unit respectively. At 00D54E40 the assignment copies all four lanes. The first trial removing an actor inline definition only moved the conflict to projectile. Retain the common header definition and remove the competing staging body instead.
* Three Win32 objects rebuilt, all 1,846 retained functions unchanged; all three removed bodies have exact code and relocation matches in the remaining owners. Variant helper tests /Od and /O2, CRT and 14-provider Gamebryo passed; no affected archive members.
* Strict link: 102 -> 99 duplicate names, 193 -> 190 reports. Same 116,730 unresolved (148,269 mentions) and 1,383 unresolved startup names. No new names. Full game still unlinked. Next: NiTPointerListBase and NiTPointerMap staging ownership.
  Link log SHA256: a0e8ab09a0d905ce70fde4e65d22c683621ef41a876df14f0c25529d20e865f4.

### 2026-12-27: Win32 Gamebryo map destruction and list removals

* Keep NiNode* -> unsigned map destruction in NiBoneLODController and char* head/position removal in NiTPointerListBase. Both map bodies and RemovePos match byte and relocation comparisons. The retained RemoveHead stores the next pointer locally. Both DeleteItem bodies clear the payload slot before the same pool deallocator (no receiver state used).
* Rebuilt both staging units, all 564 retained functions unchanged. No affected archive members. test_x86_pointer_removal.py /Od and /O2 passed middle, head, tail and final-node removal, changed cursor, links, count and intact payloads using recording pools. This does not prove that the separate tail pool is integrated. CRT and Gamebryo passed.
* Strict link 99 -> 96 duplicate names, 190 -> 187 reports. Same 116,730 unresolved (148,267 mentions) and 1,383 startup unresolved. No new names. Next: NiTMapBase lookup and ownership; verify deallocator targets before merging different room-map destructors.
  Link log SHA256: 86fdb32e86fd7cb2d3818b63d39813a234d21155a8d11e989067ab2efbd9ca21.

### 2026-12-27: Win32 clone-map lookup

* Retain the NiControllerManager specialization. 00A53C30 hashes the query, passes query then stored key to slot +8 and writes output only on match. Inline comparisons in 00A54440, 00A2F420 and 00D53A80 use the same order. NiTimeController had it reversed.
* All three units rebuilt without changes to the 448 retained functions. test_x86_pointer_removal.py /Od and /O2 covered query order, collision chain, stored null, missed key and empty bucket with recording policies. Variant helpers, CRT and standalone Gamebryo passed. No affected archive members.
* Strict link 96 -> 95 duplicate names, 187 -> 184 reports. Same 116,730 unresolved (148,267 mentions) and same 1,383 unresolved startup names. No additions. Next: 00B63D60 uses 00B601A0 then 00AA10F0. Verify BSShader vs staging ownership and rebuild affected archives before accepting.
  Link log SHA256: e15ecb2fc9bbac2476cc74d4feb34ef9cb79785794d93d490b92139269b23a9b.

### 2026-12-27: Win32 shader bucket cleanup and room-map ownership

* PC 00B601A0 unlinks each head before virtual clear/delete (+10/+18 hex), resetting count last. Added typed operations for room, cached grass, owner, shader-buffer and cached-geometry maps. Retained BSShader's room destructors (00B63D60/80): both clear; base frees buckets via 00AA10F0. 00B603E0, 00B60400, 00B7FBE0 and tile string load 00BB7B60 use the same pointer deallocator.
* Three units rebuilt. test_x86_shader_maps.py /Od and /O2 passed both destruction paths, collision chains, count and single free using recording policies. CRT, 14-provider Gamebryo and all 255 Bethesda combinations passed duplicate checks. Rebuilt all 106 BSShader members into the archive. Eight-library unresolved 5,591 -> 5,588; with Gamebryo 5,484 -> 5,481. In 32 smaller combinations without BSMenu/BSMain the two deallocator spellings become the proper void* import (defined by NiMemObject).
* Strict link 116,730 -> 116,723 unresolved (148,252 mentions), 95 -> 93 duplicate names, 184 -> 182 reports. No new diagnostics or changes to the 1,383 unresolved startup names. Next: startup NiNode* arrays and camera ownership.
  Link log SHA256: aeaf0ac99e2c38d5c8ba657434d30f2868069174e665deddacb0d32dd63c0fdc.

### 2026-12-27: Win32 startup NiNode pointer array

* Keep the mapped 00479110/40 owner, 0101A8E8 slots and 00475B20 reads. 006B3EB0 raises capacity to size and does not initialize pointer values; 008454F0 clears storage optionally without releasing pointees. Preserve the explicit shadow cleanup. The shared array uses verified 00401000, 00401030 and 0042F5D0 heap calls.
* Both units rebuilt; all 265 retained functions unchanged. Win32 test_x86_node_array.py /Od and /O2 passed recording heap tests. All 255 combinations duplicate-free; the 128 with BSShader now import the actual ctor/dtor rather than 3 allocator slots. Both are defined in 2635 outside the libraries. Eight libraries 5,588 -> 5,587; with Gamebryo 5,481 -> 5,480. CRT and Gamebryo passed.
* Strict link: 116,723 -> 116,716 unresolved (148,242 mentions), 93 -> 91 duplicate names, 182 -> 180 reports. No new full-game names. Startup duplicate ctor/dtor cleared; same 1,383 unresolved startup names. Next: distinguish NiCamera setup from plane clamping and retain one scene-property refresh.
  Link log SHA256: 543d3c8d86ca5e7832f0bac67903b94c6b39ecb2dd1271ad54bedc37462d55ce.

### 2026-12-27: Win32 camera construction and debug-text scene refresh

* 00BD83F3 copies seven words directly; use far 2048 and near 1, not the separate 00A6FAF0 clamping setter. Use the one-byte NiFrustum initializer at 00A71B70 rather than the anonymous field setter. All three debug-text calls now use 1398's 00A5A040 (parent or 28-byte local state, downward pass and cleanup). Of 745 retained routines in 78, 1398 and 2762 only the constructor code and a debug call relocation changed.
* test_x86_scene_calls and test_x86_variant_helpers passed /Od and /O2. CRT and independent Gamebryo passed. Rebuilt BSMenu: all 255 combinations duplicate-free, replacing private helpers with one NiAVObject import in the 128 menu sets. Eight libraries 5,587 -> 5,571; with Gamebryo 5,480 -> 5,464.
* Strict 3,020 objects: 116,716 -> 116,699 unresolved (148,212 mentions), 91 -> 89 duplicate names, 180 -> 178 reports. No new full-game names. Startup 5 -> 3 duplicates, 1,383 -> 1,391 unresolved: cleared NiFrustum::Init but exposed seven existing state/lock/heap failures at depth five in 1398 and two depth-six spinlock calls in 722. Board publication now checks reviewed exposures against prior unresolved names; four board checks passed. Next: activator construction vs adjustor thunk, and distinguish distant visibility tests.
  Link log SHA256: 58d8c39fa537128db6d442ad652a4901ee17f0df6f9de59f36d66f0f73f268bf.

### 2026-12-27: Win32 ACTI construction and two distinct distant flags

* Retain 1001's 005104F0 (ACTI type 0x15, reset, initialization flag) instead of the empty emission-only 1053 constructor. Every external definition in 1053 is already in 1001, including byte- and relocation-identical 00511940 sub ecx, 3Ch / jmp deleting destructor.
* 00460BCD and 00469B98 use base-only 00564E00 via the +20 getter and base +08 flag. Cell add/remove (00548253/0054CAA7) use 00564E60, which also accepts the reference's own 8000h bit. Split the native methods without changing layout. Checked generated x64 call selection only; no x64 link measured.
* Rebuilt 988/1001/1053/1060/1083; none in the eight libraries or Gamebryo probe. All 481 retained data-handler routines keep their code; only two base getter calls and two source-path diagnostics differ after anonymous-label normalization. Win32 test_x86_reference_visibility /Od and /O2 passed eight base/presence/own-flag combinations. CRT and Gamebryo passed.
* Strict 3,020 objects: 116,699 -> 116,698 unresolved (148,106 mentions), 89 -> 87 duplicate names, 178 -> 176 reports. No additions, same 1,391 startup unresolved, both startup duplicates eliminated. Next: GO assignment in TileImage vs CaravanMenu and other shared call sites.
  Link log SHA256: 98c36f2794398081918cf410f188c6fc2f13519c0950e829e1b84501f2a7bc4d.

### 2026-12-27: Win32 shared intrusive assignment, Caravan accumulator

* Of 114 original GO assignments in 84 routines across 53 objects, 82 routines matched exact 0066B0D0 call counts; SlotMachineMenu has the two matching global writes at 007C096A/76 plus a separate reel path. The shader array releases inline at 00B673FF and clears after the virtual delete. Use 99's full release/store/retain owner with NiRefObject, not 139's release-only helper or 457's zero store. Caravan 00740F30 takes and drops a temporary accumulator reference (00633C90, 0066B0D0, 0045CEC0).
* Only the assignment and Caravan draw changed among 209 retained routines. test_x86_go_assignment.py /Od and /O2 passed against NiRefObject and NiMemObject libraries. CRT and independent Gamebryo passed. Rebuilt BSMenu and BSShader: 255 combinations duplicate-free; 64 shader-without-menu subsets now import the shared assignment. Eight libraries and combined sets unchanged (5,571 and 5,464 unresolved).
* Strict 3,020 objects: 87 -> 86 duplicate names (176 -> 175 reports), no additions. Same 116,698 unresolved and 148,106 mentions. Last depth-six startup duplicate cleared; 1,391 unresolved remain there. Not a runnable game. Next: flag masks, string-array append and sorted bone subsets.
  Link log SHA256: 1fdf5463bda21cef123a2ec1e6b9d78b122c10507349d5ff8088e6df65aa1aa1.

### 2026-12-27: Win32 magic byte flags, array append and occupancy

* Keep 0040E210's unsigned byte at +40 and normalized int result. Two former zero-return copies removed. 008C2E30 forwards mask 4, 004094A0 adjusts by -24 and tests mask 1. Win32 generated callers use one shared declaration.
* Keep 915's 00C4C8D0 append and 1232's matching 0096AE90 occupancy writes. Unit 1275 supplies SetAtGrow. Growth via 00C4C920 is still a separate missing name; the test records its argument without pretending to implement production resizing.
* Ten units rebuilt, no affected archive members. test_x86_flag_array /Od and /O2 passed all 256 flag bytes against all 256 masks with and without high bits, null/spare/full append and overwrite transitions. CRT and Gamebryo passed.
* Strict link: 116,698 -> 116,697 unresolved (148,104 mentions), 86 -> 83 duplicate names (175 -> 170 reports), no additions. Same 1,391 startup unresolved. Next: preserving the larger bone record's cleanup around 00A82190, then hkVector4 forward rotation.
  Link log SHA256: c1c8f64ca21ec3db68117e16c4e48b2e13cac6c8b8f14bc6337f46ca809d233e.

### 2026-12-27: Win32 sorted bone subsets and worn-item cleanup

* 00A82190 reads an unsigned short array at +0 and count at +8. Use 1512's implementation in all three units, with 2734 owning its 16-byte partition record and trailing fields. Avoid sharing the deleting destructor with a sound event's unrelated local Holder.
* 005F31C4 queries worn armor (part 2), 0044DDC0 reads +8 and 005F3418 calls 004459E0 to destroy the returned InventoryStackRecord, not a partition. The actual Actor getter remains unresolved. This is not proof of sound playback.
* Rebuilt 1512/1514/2657/2734, no archive members. Only sound processing and a partition deletion relocation changed among 324 retained functions. test_x86_bone_subset /Od and /O2 passed unsigned order, multiplicity, empty and missing entries, trailing fields and a recorded free. CRT and Gamebryo passed.
* Strict 3,020 objects: 116,697 -> 116,695 unresolved (148,103 mentions), 83 -> 82 duplicate names (170 -> 168 reports). No additions; same 1,391 startup unresolved. Next: forward rotation in skeleton and ragdoll, keeping inverse and quaternion overloads distinct.
  Link log SHA256: 046e43279e6b364afb9598a3eb7e3a8db68b3b2b5e4759529d8d78c279622162.

### 2026-12-27: Win32 Havok forward rotation and SIMD literal

* One hkVector4 forward rotation owner at 00630BB0. The skeleton multiply and ragdoll pose calls retain the vector overload, separate from quaternion and inverse rotation. 010C71E0 is four read-only -0.5f lanes, verified in the rebuilt .rdata and PC. Other mutable, scoped and non-vector declarations remain to be checked.
* Rebuilt 772/1730/1732, none in the archives. All 118 retained routines have unchanged instruction bytes; only mutable-to-const vector relocations differ. test_x86_forward_rotation /Od and /O2 passed identity, nontrivial rotation including W and output aliases of either input. CRT and independent Gamebryo passed.
* Strict link: 116,695 -> 116,694 unresolved (148,080 mentions), 82 -> 81 duplicate names (168 -> 166 reports), no additions. Same 1,391 startup unresolved. Next: other Havok matrix and transform conflicts, then verify adjustment-helper ownership without conflating unrelated class layouts.
  Link log SHA256: dd7ca68b64845659a7619043371c3c711b1014f5345676095687936fdb129550.

### 2026-12-27: Win32 Havok matrix products, addition and transpose

* Separate 00CD5610 (transpose right first) from 00CD5530 (direct columns). Both chain builders and the 6x6 block product use the latter: PC 00DD0956/0A43, 00DD0E54/0F41, 00E294A7/4BC. Retain 1755's 00CD5140 four-lane column adds and 00CD4B60 swaps, distinct from transpose-copy zeroing W.
* 1755/1760/2225/2291 rebuilt, no archive members. No mapped routines lost, one chain caller code change and two product relocation changes among 225 retained functions. test_x86_matrix_products /Od and /O2 passed asymmetric products against scalar results, aliases, both transpose variants and all twelve add lanes. CRT and Gamebryo passed.
* Strict link: 116,694 -> 116,693 unresolved (148,077 mentions), 81 -> 78 duplicate names (166 -> 163 reports), no new names. Same 1,391 startup unresolved. Next: check the separate atoms declarations in 2220 and ownership of TargetCaller before redirecting anything.
  Link log SHA256: 54b21a0e0310a87c531713dd69c5215e0889058bd1be74d50f6bd55894341af8.

### 2026-12-27: Win32 Havok constraint atom bodies and direct columns

* 00D6DD9D and 00D70C3C both call 00CD5530 on the first three aligned columns. Replace two alternate declarations with the direct product, guarding basis size and translation offset. Remove the two emission-only TargetCaller drivers and private inputs; no other object referenced them. Keep 00D6DD60 and 00D6ECB0 externally emitted with their mapped signatures.
* Rebuilt 2220/2221; neither in the archives. All 215 retained routines have unchanged instructions, only two matrix call relocations changed. test_x86_matrix_products /Od and /O2 passed including the transform frame with a sentinel translation. CRT and independent Gamebryo passed.
* Strict link: 116,693 -> 116,690 unresolved (148,074 mentions), 78 -> 77 duplicate names (163 -> 162 reports), no new names. Two alternate product imports resolved and a synthetic FetchNode dependency retired. Same 1,391 startup unresolved. Next: verify remaining reconstruction driver collisions and matrix/transform owners.
  Link log SHA256: bd3d71c944c809de645fa01e544b3e04671a73beb450a8214b720b5f1b9c0cf9.

### 2026-12-27: Win32 VC9 emission drivers in the tagfile and masked-table units

* Remove only the two int stub_caller(void) drivers in the native overlay. The real 00D48620 still forwards (second argument, zero, first argument) to the private 00D48560 body. Check the eight-byte block and its +6 word, and give the 00DB0DB0 table lookup external linkage. Keep the separate S00db0aa0_Entry input.
* Rebuilt 1850/2838; neither is an archive member. Both drivers gone; all 218 retained routines have unchanged instructions and relocation targets. test_x86_private_drivers passed /Od and /O2 (disabled/enabled dispatch, arguments, mask boundaries). CRT and Gamebryo passed.
* Strict link: 116,690 -> 116,687 unresolved (148,071 mentions), 77 -> 76 duplicate names (162 -> 161 reports), nothing added. The three retired requests are synthetic inputs, not new game implementations. Same 1,391 startup unresolved. Next: compare no-scale transform construction in the ragdoll and math units.
  Link log SHA256: 987f0997b098f50494e5ab68b21b4283c473a57e1a0778623a134051103fa1dc.

### 2026-12-27: Win32 ragdoll no-scale transform

* 00CE1760 passes body+F0 to 00CE5070. Keep the math unit's implementation: call 00CB26E0 into +10, copy translation from +30, store four ones from 010C7170 into +20. Keep the unresolved quaternion conversion visible.
* Rebuilt 1732/1764 outside the archives. All 60 retained ragdoll functions including the caller are unchanged; only the no-scale body changed in 1764. test_x86_vector_lanes /Od and /O2 passed translation bits, unit scale and observed rotation arguments (not the quaternion math). CRT and Gamebryo passed.
* Strict link: 116,687 -> 116,686 unresolved (148,070 mentions), 76 -> 75 duplicate names (161 -> 160 reports), nothing added. Same 1,391 startup unresolved. Next: compare secondary-base adjustments for BGSAddonNode and BGSRagdoll.
  Link log SHA256: e04c751e50812638055874dd82c14368ae85fe7e8ace9ca08a5d1f952caa2726.

### 2026-12-27: Win32 form constructors and secondary destructor adjustments

* Keep the constructors with form type and initialization, remove four empty emission-only constructors from Win32 variants. BGSAddonNode 004F8B00, BGSRagdoll 005ED680, NavMesh 0068EB80 and TESKey 0050A5A0 already provide the identical secondary destructor adjustments (-30/-18/-1C/-3C hex) required by their vtables.
* Rebuilt 616/617, 676/677, 633/835, 2645/1019; no archive members. Pairwise external definition sets unchanged. test_x86_form_adjustors verified all four vtable references, adjustment instructions, destructor relocations, type setters and separate ragdoll comparison. All 170 retained code bodies unchanged. CRT and Gamebryo passed.
* Strict link: 75 -> 71 duplicate names (160 -> 156 reports). Same 116,686 unresolved (148,070 -> 147,727 mentions) and 1,391 startup unresolved. No additions. Next: distinguish unrelated adjusted-thunk helper types by actual receiver and target; do not coalesce unrelated constructors.
  Link log SHA256: 34a6ea909ed27d05196966327ec9db537500fda28dbcd10a2ae3a484cfe08604.

### 2026-12-27: Win32 tagged string member at +14, not secondary dispatch

* 00E4AF50 adds 14h then jumps to 00CB0C10. Target consumes one text pointer, assigns using 00CB0B10 with length -1, returns the slot and pops four bytes. 00E4AF60 constructs the same slot via 00CB0A60. Replace the native generator's zero-argument virtual fiction with a field and use the existing tagged string owner. Original matching source and map unchanged.
* Rebuilt 2786/2880-2885 outside archives. Only the initializer changed among 1,276 retained code bodies. The new typed forwarder uses +14h, calls the existing assignment and returns with ret 4. test_x86_tagged_slot passed /Od and /O2 using a counting test heap: borrowed/owned, self-assignment, null, return and neighbors. CRT and Gamebryo passed.
* Strict link: 116,686 -> 116,683 unresolved (147,714 mentions), 156 -> 150 duplicate reports; 71 distinct duplicate names and 1,391 startup unresolved unchanged. No additions. Next: other ThunkDerived receivers (174,689,960,1978,2758) are unrelated and require independent evidence.
  Link log SHA256: c25dd179916fa73f8a3ba74b6930dbeb6323067daa96d3cb8c7886ab030097b7.

### 2026-12-27: Win32 secondary form deletion through real vtables

* PC 004FB9F0/005E7A80/004FE250/00593230/00503BB0/005FE030/00519CB0 adjust to the deleting destructor for BGSExplosion, BGSHeadPart, BGSProjectile, BGSTextureSet, TESAmmo, TESHair and TESObjectDOOR. Their full owners emit the correct this adjustment, flags argument, return pointer and secondary vtable slot (+10, except +00 for BSTextureSet). Retire only the synthetic classes, including the TESAmmo emission global, from the native variants. Existing real dependencies such as BGSExplosion destruction stay visible.
* Rebuilt 642/643,644/645,672/673,687/689,959/960,1007/1008,1076/1078 outside archives. All 165 retained routines unchanged, including both texture calls and door startup helpers. test_x86_form_adjustors passed all 11 classes. CRT and Gamebryo passed.
* Strict link: 116,683 -> 116,663 unresolved (147,694 mentions), 150 -> 143 duplicate reports. No additions. 71 distinct duplicates and 1,391 startup unresolved unchanged. Next: shared Havok transforms and collision variants.
  Link log SHA256: 6ccca7f325b0d4f0ba839f97d05173cd642a26fc01b371e7f400d3c5e9183e08.

### 2026-12-27: Win32 Havok sweep, geometry, version and collision owners

* Keep mapped 00CF20D0, 00DE9650, 00D3F6A0 (identical COFF instructions and targets), 00DC1230 (PC uses router+10 for both heap calls) and 00D2DD50 (mapped stream agent virtual passes all four arguments to 00D31110, ret 16). No object imports either extra stdcall wrapper. Keep the other variant methods.
* Rebuilt 1772/1773,1891/1892,1971/1972,2014-2016,2043/2044 outside archives. All 228 retained functions unchanged. test_x86_hk_variant_owners /Od and /O2 passed warp lanes, 81 sphere samples, strict penetration vs contact, callback arguments and bounded TLS trace. CRT and Gamebryo passed.
* Strict link: 71 -> 66 duplicate names (143 -> 138 reports), 116,663 unresolved (147,688 mentions), zero additions and same 1,391 startup unresolved. Next: repair capsule-triangle callback table ownership and signatures.
  Link log SHA256: f6524f933b29fe27d587ae43f9665c77a14b687811c7c160d710594e73fc1465.

### 2026-12-27: Win32 capsule/triangle callback tables

* Assign 00D3AB60 to the native unit containing the complete capsule agent; 00D3AB90 uses its own symmetric functions. Follow PC direct targets D398C0/D3A8C0/D3A280/DAF8E0 and flipped D39980/D3B1A0/D3B220/D3AC80. Both registrations still install (3,5) then (5,3). Keep callbacks typed when writing the 18-byte record.
* Rebuilt 2026-2028 outside archives. test_x86_capsule_tables checked the eight mapped COFF references, unique definitions and both dispatchers, plus /Od and /O2 runtime layout, order and guards with fixture callbacks. This does not exercise the physics callbacks. CRT and Gamebryo passed.
* Strict link: 66 -> 65 duplicate names (138 -> 137 reports), 116,663 -> 116,659 unresolved (147,679 mentions), nothing added and 1,391 startup unresolved unchanged. The reversed paths still have inner dependencies, including collector tables. Next: address the remaining secondary shader and process-handler adjustments.
  Link log SHA256: a787cd930e89307009e89b69e254ac3695bb9fb0a62f2fd45c0890516f7d1c35.

### 2026-12-27: Win32 server process handler deletion

* PC primary slot 010D1598 leads to 00D61260. Interfaces at +8/+C use 00D61230/00D61220 to subtract the corresponding offset before jumping to that entry. The compiled handler already emits both adjustments and real 00D610E0 cleanup. Give it its own blockFree path using the whole unsigned word at +4 after destruction, not the generic operator delete. Retire two unrelated synthetic class hierarchies and the partial destroy view.
* Rebuilt 1978 outside archives. All 66 retained routine bodies unchanged; only the deleting destructor relocation changed. test_x86_hk_handler /Od and /O2 passed both virtual deletions, plain destruction, release order and full 0x8050 size with instrumented surroundings. CRT and Gamebryo passed.
* Strict link: 116,659 -> 116,652 unresolved (147,672 mentions), 137 -> 135 duplicate reports, 65 distinct duplicates, 1,391 startup unresolved, no additions. Next: separate the two remaining ThunkDerived shader owners.
  Link log SHA256: 690b98e56b4596bd3e54dc85d5a836600e4669d1d24b9281b6fcd8749adea7a9.

### 2026-12-27: Win32 HDR downsample secondary deletion

* PC 010B4114[0] adjusts by -6Ch at 00B90CD0 then jumps to 010B4138[0] (00B90CA0). Give the secondary base a virtual destructor instead of a void slot and remove the unrelated ThunkDerived driver. Both native vtables now reach the deleting destructor with the correct adjustment, flags and D0h sized NiMemObject delete. 97 retained code bodies unchanged. Base cleanup itself is still unresolved; this does not complete the shader vtables or address the separate blur object.
* test_x86_hdr_downsample passed /Od and /O2 for both deleting slots and non-deleting destruction with instrumented bases and allocator. Rebuilt 174 and BSShader: 255 combinations duplicate-free with no added names. Eight libraries 5,571 -> 5,567 unresolved; with Gamebryo 5,464 -> 5,460. Standalone Gamebryo and CRT checks passed.
* Strict link: 116,652 -> 116,648 unresolved (147,668 mentions), 65 -> 64 distinct duplicates (135 -> 134 reports), 1,391 startup unresolved. No additions. Next: redundant secondary adjustor drivers emitted by multiple compiler variants.
  Link log SHA256: abccf4c120199a8ade4c2a0a3a0ae8d6c3f0f38dd631d0c20c102c0191f02b48.

### 2026-12-27: Win32 secondary adjustor copies in compiler variants

* Matched eleven redundant emission blocks against their non-variant owners, including base fields, constructors, virtual targets, emitted instructions and relocations. Pin the complete reviewed blocks for Win32 only. The DE staging variant also repeated an internal static whose only use was constructing the driver; its owner remains intact.
* Rebuilt 2146, 2335, 2357, 2478, 2481, 2675, 2820, 2824, 2827 and 2857 outside the archives. No mapped entry lost. All 282 retained routines unchanged. CRT ownership, callback relocations, runtime initialization and standalone Gamebryo passed.
* Strict link: 134 -> 123 duplicate reports, 147,668 -> 147,636 unresolved mentions. Same 64 distinct duplicate names, 116,648 unresolved names and 1,391 startup blockers. No added names. Next: 004FD420 projectile test vs constant false in staging.
  Link log SHA256: d63dbb4cbdd502b206931d8b21e99c6ff3ebd14545f5141d3bb28f52d47122f7.

### 2026-12-27: Win32 projectile property flags

* Both 009B88E0 (rotation, 800h) and 009B8ADA (impact, 10h) use 004FD420, which masks the first 32 bits at 004EA950's this+60h. Remove the staging constant-false definition. Reset, test, copy and compare now use BGSProjectile::Data instead of five calls through an unrelated race-list declaration. Check flag offset, data offset and 54h data size in the native object.
* Rebuilt 672 and 2710 outside archives. Only the four expected owner routines changed; all four compiled flag calls preserved. test_x86_projectile_flags passed /Od and /O2 (32 bits, combined masks, rotation/explosion and no object changes). Eleven form constructor/adjustor checks, CRT and Gamebryo passed.
* Strict link: 64 -> 63 distinct duplicate names, 123 -> 122 reports. Identical 116,648 unresolved and 1,391 startup names. Next: Gamebryo point and matrix operators duplicated across shader, menu and game units.
  Link log SHA256: 1a3d2a228b3187f256aeaa31a7e6450148390cf572584d38867ba0e597869336.

### 2026-12-27: Win32 point, plane and matrix ownership

* Keep PC 004A4F40 (two-component scale), 004B6160 (normal dot minus constant), 004B3800 (ordinary cross product) and 00524AC0 (X rotation) in their mapped units. C55E10 and 68D4AD both call the same ordinary cross. B791F0 and B9EA4F calculate inline; floating text also builds its matrices locally. Keep that math in the libraries, without emitting conflicting public methods. The normalized 0053D1A0 is not interchangeable.
* Rebuilt 18 Win32 units. First four exposed more LNK2005 occurrences; the all-object check then caught a previous early return in the primitive variant. Final scan of 3,020 objects verifies exactly one mapped definition each. No mapped routines lost. 1,701 retained routines, only four changed. test_x86_inline_geometry /Od and /O2 passed UV interpolation, plane distance, cross product and rotation. BSMenu and BSShader rebuilt, all 255 combinations duplicate-free with unchanged missing names. Eight plus Gamebryo still 5,460 missing; Gamebryo alone clean. CRT checks passed.
* Strict link: 63 -> 59 distinct duplicates (122 -> 118 reports). Same 116,648 unresolved names and 1,391 startup blockers. Next: 00EB1D20 triangle distance uses an ordinary cross, but shares a spelling with the normalized variant; verify the math before reconnecting.
  Link log SHA256: 40d5f49978c2867b59bd064339de997f261cd9a8e57cad5b0c316ee5c79b0981.

### 2026-12-27: Win32 triangle normal and polygon mean

* 00EB1D20 takes the normal's dot and magnitude without normalizing the cross first. Use ordinary Cross there. Leave CrossProduct to 0053D1A0, which calls 00457990 and scales only above 01017CF8. Both 0053D242 and 00C4CE6A call TESLand's 0053D280 reciprocal multiply. Remove the alternate scale body from staging.
* Rebuilt 2771/2900 outside archives. All 960 retained bodies byte-identical with only the expected triangle call relocation changed. test_x86_inline_geometry verified all six owners and passed /Od and /O2 for zero, tiny, threshold, signed, non-unit vectors and polygon mean with isolated sqrt. CRT and standalone Gamebryo passed.
* Strict link: 59 -> 57 distinct duplicates (118 -> 116 reports). Same 116,648 unresolved, 147,636 mentions and 1,391 startup blockers. Next: inspect remaining row writes and vector math variants for different receiver layouts.
  Link log SHA256: 711293c63d76c35b025e3a3c281750ceb4dbda046f7ae19e8a7124302552f8c4.

### 2026-12-27: Win32 SpeedTree distance owner

* PC 00B04D40 computes squared XYZ deltas, stores a float, shifts its bits arithmetically and adds 1FC00000h. Use the mapped SpeedTreeRT owner through field-based adapters with XYZ checks, not type punning or exact sqrt. Checked PC calls for leaf extents, shadow UVs, volume, frond guides, matching, and tree bounds. Do not conflate the separate camera globals with any point type.
* Rebuilt 2596, 2604, 2608, 2620, 2622, 2623 and 2754 outside archives. No mapped entry lost; nine expected changes among 4,215 retained bodies. Verified seven bounds calls through Dist and the other typed callers. test_x86_tree_distance /Od and /O2 passed selected bit patterns, including zero separation, 3-4-5, signed and mixed inputs and intact guide data. Native SSE and retail x87 intermediate rounding may differ; not a proof for every input. CRT checks and Gamebryo passed.
* Strict link: 57 -> 56 duplicate names (116 -> 115 reports), 116,648 -> 116,643 unresolved (147,631 mentions), unchanged 1,391 startup. No additions. Next: reconcile camera read at 00B2BD55 with the vector writers and CRT initialization.
  Link log SHA256: 6fb06f9a1558557e7e6ef5c5c5b407777b75d9384ca23ea873fb6ecb522a485e.

### 2026-12-27: Win32 occlusion records and scene rotation

* C47E11 calls 0045C620: six 10h planes via 00A69940 and mask 3Fh at +60. Use the existing NiFrustumPlanes for command records across the three C4 variants instead of a second constructor using a different plane type. Preserve the other consumers of the mapped constructor in the camera unit. C51BCD..C51C51 and the three calls at 712F68..712FA0 build the same rotation; route through the 007133B0 row writer.
* Rebuilt 2771-2773 outside archives. Among 919 retained bodies only occlusion changed. The scene constructor still calls SetRow three times. test_x86_inline_geometry verifies all eight owners and passed /Od and /O2 for six plane bits, neighboring records and row order. CRT and Gamebryo passed, including a clean rerun after temporary image cleanup initially failed.
* Strict link: 56 -> 54 distinct duplicates (115 -> 113 reports), 116,643 -> 116,642 unresolved (147,630 mentions), 1,391 startup unchanged. No additions. Next: reconcile 00546780 flags and radius with the base scene interface, keeping allocation behavior under review.
  Link log SHA256: 50b397b240fbb4366bb25ae747550fc722b566c176608220b03ae9d66b8510cb.

### 2026-12-27: Win32 portal graph constructor and child attachment

* C5A9D0 constructs the array at +3C; C5B5F0 reads its slots at +40 and size at +46, retaining each examined child and calling A5EB20 for a new one. Only 2771 has these two mappings. Drop the alternate unmapped reconstructions and their private types from 2772 and 2773; assert the mapped array, size, base and tail offsets.
* Rebuilt three non-archive units, kept 137/137 mapped functions and verified 879 unchanged common code bodies. test_x86_inline_geometry passed /Od and /O2, including a separate all-object scan for ten single owners. CRT and standalone Gamebryo passed.
* Strict link: 54 -> 52 distinct duplicates (113 -> 110 reports), 116,642 -> 116,638 unresolved (147,604 mentions), 1,391 startup unchanged. No additions. The four retired names were requests from the unused variant reconstructions. The retained child insertion still needs the PC A5EB20 ownership and effective-size behavior; the existing local helper uses shallow assignment.
  Link log SHA256: a5cd8c53821373380dc3d344852d96370cb50d4c3e012e9bae4f786e5fa3753a.

### 2026-12-28: Win32 portal child array ownership

* C5B5F0 calls A5EB20. Replace its local shallow copy and artificial index calculation with the mapped NiNode insertion expressed as NiTArray<NiPointer<NiAVObject>, NiTNewInterface<...>>::AddFirstEmpty. No callers used the former S_00a5eb20_Arr spelling. The hole path retains the child and increments the count at +C. The append path uses Add/SetAtGrow: resize by index plus step, then update the slot and counts. PC 004B0310 and C1D7E0 have the same storage transitions; use the existing shared writer. No parent assignment.
* Rebuilt non-archive units 1459 and 2771. A5EB20 changes its native decorated name, not its matching-source mapping. Verified COFF edge 2771 -> 1459 -> 1532, SetAt in 2764, and 939 unrelated retained bodies unchanged. test_x86_portal_children uses the production allocator, reference counting and array implementations with a minimal child fixture. /Od and /O2 passed null, repeated attachment, holes, growth and destruction of all four children. Scene array and inline geometry tests, ten-owner check, CRT and Gamebryo passed.
* Strict link: 116,638 -> 116,635 unresolved (147,601 mentions), 52 distinct duplicates (110 reports) and 1,391 startup unchanged. No additions. Next: distinguish the duplicate 00546780 shell from the actual NiAVObject flag and bound operations.
  Link log SHA256: b027063312206671618c972c7d68bf457358ef317de77d7133e003a44c236c1a.

### 2026-12-28: Win32 scene draw flags and world-bound selection

* PC 00546780 sets bit 800h via 0043B370, calls 005467E0 even when disabling and sets radius via 0063F790 only when enabling. Use the AV base method instead of the node-only and conflicting partial types. C4B231 and C51D7F, first-person 875960, menu 87678D, initialization 86DA7E and terrain 6FC763/6FC781 call the same PC operation. C4B220 also sets 2000h and visits the full slot span of NiNode-derived objects only. Restore the virtual +78 bound installation before zeroing the selected +20 bound. As on PC, a receiver must provide storage after dispatch; allocation failure not exercised.
* Seven non-archive units and scene support rebuilt. Scanned 3,020 objects: 12 call relocations, one base-method owner, no old draw names. The utility now takes NiAVObject* and the two native names replace private-shell mappings. Compiled 5467E0 reloads +20 after the +78 call. Win32 scene tests passed redirected storage, null slots, derived RTTI, flag/radius preservation, references and cleanup. /Od and /O2 flag and portal tests passed. CRT and independent Gamebryo passed.
* Strict link: 52 -> 51 duplicates (110 -> 109 reports), 116,635 -> 116,629 unresolved (147,593 mentions), 1,391 -> 1,390 startup (ResourceObject draw alias). No additions. Next: box center and corner outputs.
  Link log SHA256: b792f7d9b8c3a8a4e8f4c269309169d7cc4d79ac30a11bdaaa872b078a7f6b29.

### 2026-12-28: Win32 Havok box centre and collision outputs

* Verified the seven 010C70B4 slots +2C through +44 against the PC calls and emitted COFF table. Keep C9DCB0 (ZeroResult) in 2156 for GetCentre, and C9DCD0 in 2157 as the typed GetVerticesFromIds. C9DC40 and C9E120 use the same four sign bits. The 128-byte corner array matches 010C7030, including W = 1 for sphere radii. C9E1E0 returns 2 without modifying contacts. The three earlier pure slots and the constructor table reference still need independent work.
* Rebuilt both non-archive units. Verified slot targets and Win32 argument cleanup. test_x86_box_shape passed /Od and /O2 with both units' value operations, including all eight sign choices, signed zero, packed IDs, out-of-order/empty indices, buffer guards, radius and unmodified weld data. This does not instantiate the abstract box. CRT and independent Gamebryo passed.
* Strict link: 51 -> 50 duplicates (109 -> 108 reports), 116,629 -> 116,619 unresolved (147,582 mentions), 1,390 startup unchanged. No additions. Next: LAND initializer ownership.
  Link log SHA256: 14cfe54b1b6e7eb67b5a18ba2ac01229938a92573c026c7a418898a0bd87ce2f.

### 2026-12-28: Win32 LAND static buffers

* Keep the mapped 00533420 initializer in 1023 and retire only the unmapped copy from 1024. Share the PC zero-fill guard 011C9EFC and count 011C9F00 between 533120/533260 and the initializer. Give the same owner to the quadrant offsets, four position arrays and five buffers; 53E001 reads the shared index list and 53727A copies 2312 bytes from the same UVs. 533CD3 calls 452DC0 (NiPoint2); 533B5F uses ordinary allocation, not its class allocator.
* Both non-archive units rebuilt. No previously emitted mapping lost. The five affected owner bodies retain code bytes with updated relocations; six array allocation and release sites each, including the loop. test_x86_land_buffers passed /Od and /O2 over two ownership cycles, nine allocation sizes and release order, 1536 indices, color/normal/flag tables, UV tiling and all four grids. Isolated from texture and setting setup. The separate native LAND factory does not run this renderer initialization. CRT checks and standalone Gamebryo passed.
* Strict link: 50 -> 49 duplicates (108 -> 107 reports), 116,619 -> 116,591 unresolved (147,517 mentions), 1,390 startup unchanged. No additions. Next: spline and morph copy owners.
  Link log SHA256: 3b1f8dc154101888c759fb847eaaed7445c4b387d7eff93b681d52bcf603aa57.

### 2026-12-28: Win32 Gamebryo spline clone copies and morph targets

* Keep A51A60 in 1192; A51C36 inlines the same parent call followed by five words at +1C..+2C. Preserve +30. Use the existing A57FD0 body from 1200 as a nonvirtual NiBSplineInterpolator method instead of a private derived view. A51A6E, A4FED0, A50C58, A5068E, A50818, A5014C and A50AAE all pass source in ECX and destination and clone context on the stack. The original PC A41C1B legacy morph assignment matches the self check, release before store and acquire of A5C000 in 1461.
* Rebuilt 1191/92/95/97/99, 1200, 1248, 1461 and 2726 outside the archives. Seven direct parent calls, two to CopyTo and one to SetTargetInterpolator. A57FD0 body and relocations unchanged under the new native owner. test_x86_spline_copies verified all three owners across strict objects; /Od and /O2 passed reference lifetimes, release order, data and basis replacement, color bits and guard fields. Parent field registration and basis cloning observed via test doubles only; CopyInterpolatorFields and CloneBasis still need real owners. CRT and standalone Gamebryo checks passed.
* Strict link: 49 -> 47 duplicates (107 -> 105 reports), 116,591 -> 116,586 unresolved (147,511 mentions), 1,390 startup unchanged. No additions. Next: remaining private constructor collisions and variant owners.
  Link log SHA256: 277be45254ef03642a1ede92b215e0f266e2468f1a5c21d2279464c730ab68fa.

### 2026-12-28: Win32 invalid transforms, quaternion sign and collision/chain helpers

* Kept 494260 in 1262, including all eight FF7FFFFF words (FB4B60 initializes the four quaternion words). Checked A43160, A35C00, A4BCF0, A2FBE0, A36680, A3FA30 and A3FFD0. A2FFE0/A36100 overwrite every field. The first relink exposed another hidden inline owner: verified all five remaining alternates before retiring their constructors.
* D6BC89/D6BC9E/D6BDCE call D6BEC0; the PC XOR uses four 80000000h words, not a vtable. Gave 2068's aligned constant external linkage for the same reads in 2012/2037/2828. Kept D41860 in 2083 (both D418B0 and the registration table), DF1260 in 2227 and E5D010 in 2888; kept alternate units' unique mappings. E5C370 in 2437 now uses C908C0 with real allocator and 32-byte stride; dropped the competing element specialization in 2438.
* Rebuilt 20 non-archive units. Verified single compiled owners across 3,020 inputs including 28 transform constructor references and three quaternion calls. /Od and /O2 test_x86_mapped_copies and test_x86_transform_owners passed sentinel, quaternion signs, post-cleanup stride (observed cleanup call), borrowed/owned splice growth and overlapping shifts. No live physics or animation claim. CRT and independent Gamebryo passed.
* Strict link: 47 -> 42 -> 41 duplicate names (105 -> 100 -> 99 reports), 116,586 -> 116,574 -> 116,573 unresolved (147,474 mentions), 1,390 startup unchanged. No additions. Next: inspect shared constructor shells and related aliases for actual owners.
  Link log SHA256: 255013cc362107e7a412bc1e454f955adcb4be93e65c19ec536c352fbbdc1b5f.

### 2026-12-28: Win32 combat positions and teleport entries

* 006D510A and 006DBD59 construct 16-byte entries; share their concrete door and point declaration with the 006D5320 owner in 728. PC 009A9A20 instead constructs 64 records of stride 18h followed by a 600h clear. Use distinct combat storage. Both compiled constructors call the point constructor at +4 (PC 6815C0), not an unrelated private class.
* Rebuilt 321, 716, 728 and 2672 outside archives, preserving all previously emitted mappings and both door call sites. test_x86_position_entries passed /Od and /O2 for array bounds, untouched entry bytes, point offset, and clearing all 64 combat records. CRT and standalone Gamebryo passed.
* Strict link: 41 -> 40 duplicates (99 -> 98 reports), 116,573 unresolved unchanged (147,473 mentions), 1,390 startup unchanged. No additions. Next: distinguish the A9BDF0 map entry from unrelated Pair construction.
  Link log SHA256: 6051096631a2a3e0d4951cab2ddb85977282b1e7ef436f9210f7515e3e95770e.

### 2026-12-28: Win32 constant-map entry and plain pairs

* A9C2E7/A9F56F push A9BDF0 to construct arrays of 136 and 25 eight-byte shader constants. Use the nested ShaderConstantMapEntry constructor in 1501; the old unit 2732 mapping to generic Pair performed handle work on unrelated records. Keep its two-word lookups. A839E5/A839E9 reset skin partition indices; DC9F20 zeros both +8 and +C in a 24-byte dictionary record. Do that locally.
* Rebuilt 1501, 1514, 1939 and 2732 outside archives. Two default and 161 named constructor references in the emitted map initializer. Verified all seven remaining compiled generic Pair default bodies byte-identical, with no handle access. test_x86_fixed_string passed /Od and /O2 including the two arrays, native string ownership and purge, and dictionary words. CRT and standalone Gamebryo passed.
* Strict link: 40 -> 39 duplicates (98 -> 97 reports), 116,573 unresolved unchanged (147,472 mentions), 1,390 startup unchanged. No additions. Next: verify the remaining library string operations and private adjustor constructors.
  Link log SHA256: d0da90ca9ec200a3f137d45f9229dfea69cd59616e98947d1c1d0528541b82ee.

### 2026-12-28: Win32 SpeedTree flare range and record storage

* Kept B14E90 in branch.cpp: PC ECADB8 uses the CRT random recurrence,
  masked to 15 bits, and 1029790 contains 32767.0. All five flare calls
  and both B42DF0 allocation calls survive with unchanged caller code.
  B41CFC and B42300 use eight-byte records. The PC throw metadata at
  1140EF8 identifies std::bad_alloc; no retail throw objects are needed.
* Four Win32 units rebuilt; all 66 mapped entries retained. Test
  test_x86_branch_storage.py passed /Od and /O2 (256 RNG steps, reversed
  and equal ranges, zero, small and overflow counts). No modular members.
  CRT initializer checks passed, independent Gamebryo 14 stayed 0/0.
* Strict 3,020-object link: 116,573 -> 116,570 unresolved (147,468
  mentions), 39 -> 37 duplicate names (95 reports), 1,390 startup stops
  unchanged. No additions. Still cannot link. Next: spline sentinel
  ownership, node size and allocator return value.
  Link log SHA256: 1d5ef00f737b116ae83740911a160672b410104d8371934c09d80e4c8411b496.

### 2026-12-28: Win32 spline sentinel ownership

* B3B770 runs B3B9F0 (4-byte back pointer) then B3B810. Its unwind
  record 11731A8 -> F26430 -> B39460 frees the back pointer. B3B880
  allocates one node via B3B9D0 -> B3B540, not 49 nodes. Both helpers
  return storage, not void. PC node stride 30h, color/nil +2C/+2D,
  tree head/count +18/+1C. A single InitNode owns sentinel setup.
* Two non-modular units rebuilt. Of 40 original mappings, 36 retained
  their symbols, four have corrected native signatures/owners (the four
  allocator and owner routines above); checked their emitted call chain.
  test_x86_spline_tree.py /Od and /O2 passed exact allocation sizes,
  both failure paths, self-links, untouched value bytes and overflow.
  CRT checks passed; independent Gamebryo 14 still 0/0.
* Strict 3,020-object link: 116,570 -> 116,563 unresolved (147,458
  mentions), 37 -> 36 duplicates (94 reports), 1,390 startup stops
  unchanged. No additions. Full game still unlinked. Next: branch
  entry construction and the Havok-backed tree node allocation.
  Link log SHA256: 7810b5e8d7343449919a1dd35642ec186200115a3972e4d30f832c3d35fd1565.

### 2026-12-28: Win32 branch entry and Havok display allocation

* B11434 iterates 48h-byte entries; B130A0 zeros both vectors before
  B12AF0 fills the +1C identity. Moved the sole constructor to its
  complete branch type; the 18h-byte staging shell was too small.
  CAB2A8 reads the heap at router +10, allocates 90h via slot +4, stamps
  the size word at +4. Kept one allocator on the actual display path.
* Four non-modular units rebuilt. Both caller bodies unchanged, verified
  router, heap, virtual target and word write in the object. The focused
  test_x86_tree_entries.py /Od and /O2 checks the two-entry stride,
  untouched scalars and size stamp with an instrumented heap boundary.
  CRT tests and standalone Gamebryo 14 (0/0) passed.
* Strict 3,020-object link: 36 -> 34 duplicate names (92 reports).
  116,563 unresolved (147,457 mentions) and 1,390 startup names; all
  three symbol sets had zero additions. Still no executable. Next:
  compare the paired script and inventory implementations.
  Link log SHA256: 77d8629edaf59daa7e658ed13f9c6da72286558f17d40cb06bbcbac5cb3266f0.

### 2026-12-28: Win32 script Say command

* Both companion wheel units emitted identical 1,590-byte Say bodies
  with different targets. Kept the mapped one. PC 5C8D75 reads actor
  life state +108 via 4F8960 after GetEssential, comparing against 6.
  Neither knock state nor animation action. Three 57AD20 calls now use
  the reference spelling (the underlying reference setter still missing).
* Rebuilt both units (all 31 mappings retained, neither in modular set).
  Verified the compiled read, branch, all three calls and remaining call
  targets. test_x86_say_command.py passed 56 combinations /Od and /O2.
  Dialogue response smoke used the unported TESSaveLoadGame.h and failed
  to compile; supplying the native header restored both modes. No in-game
  dialogue claim. CRT checks and independent Gamebryo 14 (0/0) passed.
* Strict 3,020-object link: 34 -> 33 duplicates (91 reports), 116,563
  -> 116,560 unresolved (147,426 mentions), 1,390 startup stops unchanged.
  No additions. Still cannot link. Next: inventory display variant.
  Link log SHA256: d20452265f3977c9a7697ff153d02c8fb839367af02a2883ba117359a0023c57.

### 2026-12-28: Win32 inventory display ownership

* PC 780FF0 reads the +E8 hotkey wheel twice (701740) and performs
  seven integer writes via 700320, including a widened AL at 7811C5.
  Kept the complete menu type and preserved the variant gamepad handler.
  Both non-modular files compiled; all 31 mapped entries retained. The
  1,932-byte display code is unchanged apart from seven relocation targets.
* test_x86_inventory_display.py passed /Od and /O2 (actual tile integer
  conversion and wheel getter, observed trait boundary, not a UI launch).
  CRT and standalone Gamebryo 14 checks passed (0/0).
* Strict 3,020-object link: 33 -> 32 duplicates (90 reports), 116,560
  -> 116,557 unresolved (147,379 mentions); 1,390 startup stops unchanged.
  No additions. Still cannot link. Next: review the remaining generic
  constructor conflicts, separating actual classes from adjustor helpers.
  Link log SHA256: ba6e6dd38cbd364829f0d78b03a6139f998555e0b26f3b33560336fee3521a53.

### 2026-12-28: Win32 Havok statistics-process destructor dispatch

* PC 10D7E48 and 10D7E28 tables put DDC840 and DDC830 at slot zero;
  the latter subtracts 8 and jumps to the former. Use hkReferencedObject
  and hkProcess, not the unrelated AdjustDerived (also used by alchemy).
  The tag and step override the secondary slots. Checked both COFF tables,
  -8 thunk, secondary stream offsets, post-dtor size and router calls.
* One non-modular unit rebuilt; four old helper mappings replaced by
  class methods. test_x86_statistics_process.py passed /Od and /O2:
  primary/secondary deletion and teardown only, masked capacities,
  borrowed buffers, unsigned size and order. Test supplies surrounding
  services; actual statistics transmission and constructor wiring are
  not verified. CRT and standalone Gamebryo 14 (0/0) passed.
* Strict 3,020-object link: 32 -> 31 duplicates (89 reports), 116,557
  -> 116,549 unresolved (147,371 mentions), 1,390 startup stops unchanged.
  No additions. No executable yet. Next: other real secondary-base
  dispatch targets among the 52 Derived constructor owners.
  Link log SHA256: e38d213d5ef58c029d8cfc956e4a49060cd4bad221f7d26e602550db28997c5b.

### 2026-12-28: Win32 model-side deletion for TESNPC and TESObjectIMOD

* PC 6013C0 and 519E70 install model tables 104A1A4 and 102B570.
  Slot 4 subtracts DC or 3C from ECX then jumps to 601370 or 519E40.
  Both destroy first, release on flag bit 0 and return the pointer.
  Replaced the two unrelated Derived drivers with base layout checks.
* Rebuilt variants 1047 and 1080; all remaining NPC code unchanged.
  test_x86_model_deletion.py on the strict link.rsp verified the real
  units' slot, adjustment bytes, MSVC weak fallback and destructor /
  delete relocations. COFF check, not in-game destruction. Neither unit
  in the modular set. CRT checks and independent Gamebryo 14 passed (0/0).
* Strict 3,020-object link: 116,549 -> 116,543 unresolved (147,365
  mentions), 31 duplicate names unchanged but 89 -> 87 reports, 1,390
  startup stops unchanged, no additions. Still unlinked. Next: review
  remaining Derived owners independently, particularly Havok filters.
  Link log SHA256: be63b45195003328f9a0cec253cb54f806e35daa046950b6899530c1de288cce.

### 2026-12-28: Win32 Havok collision pair map ownership

* PC CB1BC0/CB1C60/CB1CB0/CB1D20/CB1E00/CB1E40/CB1E70/CB2000/CB2030 use
  one 12-byte map of 16-byte entries. Share the insert owner's declaration,
  keep the count/borrow bit separate from the slot mask, and use the actual
  allocator slots for resize and release. Prerequisite for pair-filter deletion.
* MSVC x86 rebuilt 1742/2579/2786 outside the 22 archives. All nine methods
  present, 700 retained routines unchanged. test_x86_pair_map.py passed /Od
  and /O2 for collisions wrapping slot seven, erase/reinsert, resize,
  64-bit keys/values, borrowed/owned/empty buffers and invalidated keys.
* Strict full Win32 link zyi -> zyj: 116543 -> 116537 unresolved (-6, no
  additions); duplicates unchanged at 31 (87 reports), startup unchanged at
  1390. CRT checks passed, independent Gamebryo 14 remains 0/0. No game EXE.
  Next: verify all four adjusted entries into the pair-filter destructor.
  Link log SHA256: b95d46846e8ef0bbd26eb23d25d64c639a754a39abfe2132248e6136a9adfd1f.

### 2026-12-28: Win32 pair and constraint filter deletion and events

* DEF350/DEF160 and D87C50/D87BF0: one 0x40 pair filter, 0x44 with
  constraint listener. MSVC emitted adjustments -8/-C/-10/-14 and -40
  for the listener, the two actual deleting destructors and shared sized
  heap release using the whole word at +4. Child release precedes map free.
  Preserve signed address expansion, pair counts, child veto and owner offsets.
* 010CB1E4 maps six default listener slots to A89AF0 (ret 4); use the actual
  event arguments. D87F00/60 use D87C20 or queue operation 35. CF7690
  copies all 20 bytes, retains both references; CF81F0 dispatches then
  releases filter and constraint. The hkpWorld queue entry still needs its
  own definition. This is not an end-to-end physics or world queue test.
* Rebuilt 19 x86 units outside the 22 archives. Initial pair-only probe
  identified a second implicit parent destructor in 2249; resolved with the
  shared class. Inspected actual adjustments, reference calls and free order.
  test_x86_pair_filter.py, test_x86_constraint_filter.py and the updated
  test_x86_havok_listeners.py passed /Od and /O2, including isolated event
  dispatch with recording boundaries and all nine adjusted deletion paths.
* Strict zyj -> zym: 116537 -> 116448 unresolved (-89), 147264 mentions,
  87 -> 85 duplicate reports (31 distinct unchanged), 1390 startup unchanged.
  No new names. CRT and Gamebryo 14 (0/0) passed. No Win32 EXE yet.
  Next: remaining repeated constructor drivers with verified vtable owners.
  Link log SHA256: f27eeb8415b382b05532a7013c77d390d33384682e78ec5898f3dc3a28aaca76.

### 2026-12-28: Win32 shape, string and ray helper owners

* C6EB00 uses the out-of-line C6EAD0 shape validator. DA30D0 and D623A0
  reach hkStringBuf::operator= (D61C10). E2A010 and E29CD0 share E29920
  with six aligned quads and two scalar thresholds. Preserve FNV_Vec4's
  source name in the common header so the scan entry retains its ABI.
* All five calls present in MSVC x86 objects. Seven TUs rebuilt outside the
  22 archives. test_x86_havok_helpers.py /Od and /O2 covered the single
  wrapper level, shape tags, null, terminator and capacity growth, angle,
  both squared distances, non-finite comparison and ignored fourth lane.
* Strict zym -> zyo: duplicate names 31 -> 28 (85 -> 82 reports), missing
  116448 -> 116447, startup 1390 unchanged. No new diagnostics. CRT and
  Gamebryo 14 independent link passed (0/0). Still no game EXE. Next:
  track the remaining four-float hkVector4 constructor ownership.
  Link log SHA256: 132b0c4e30e4b2ff281779dcd0cdcfa567c6f872718d619f205fd1601e88345c.

### 2026-12-28: Win32 four-component Havok constructor

* D739F0 box collapse passes three extents and a zero fourth lane at D741DF.
  Keep unit 2433 as the constructor owner. Remove the copies in 2498 and
  the pulley visualizer (2884), keeping the six calls and 201 other bodies
  unchanged. No affected members of the 22 archives.
* test_x86_havok_helpers.py /Od and /O2 passed all six box permutations,
  including the signed-zero and fourth-lane checks.
* Strict zyo -> zyp: duplicate names 28 -> 27 (82 -> 81 reports). Missing
  names 116447, mentions 147262 and startup 1390 unchanged. No additions.
  CRT checks and Gamebryo 14 standalone link (0/0) pass. Full link still
  blocked. Next: verify the placeable-water setters and their owners.
  Link log SHA256: 4a52306aab7718b52de0a3708184f0c8138d3169f6de83d1512c35ba9120e775.

### 2026-12-28: Win32 placeable water, flag ownership and factories

* PC 00580130 and 00580330 create separate 0x50 objects, cached at +180
  and +184. Both pass this to 00589F50, writing the water form at +4C.
  Not a sound setter. Removed three empty duplicate bodies in the water
  unit only; acoustic-space object code unchanged. 00624700 addresses
  inline +48 data. 004019F0 initializes via 00843170 (two dwords), not
  the distinct partial-width 004FC790 file reset. The void initializer's
  callers do not consume a result.
* Moved 18 native definitions from local shells to the typed class.
  Their instruction bytes and relocation positions match their prior
  bodies; all flag writes reach 004FC990 logic. Both factory bodies keep
  their instruction sequences with corrected call targets. Matching
  sources and retail mappings unchanged. Rebuilt 14 non-archive units.
* /Od and /O2 test_x86_placeable_water exercised the actual factory,
  reset and flag code with isolated notification and editor ID observers.
  Separate caches, untouched neighbor, owner, flags and inverted fog passed.
* Strict zyp -> zyq: duplicates 27 -> 24 (81 -> 78 reports), unresolved
  116447 -> 116424 (147262 -> 147232 mentions), no new names or startup
  changes (1390). CRT and Gamebryo 14 standalone 0/0 passed. Full game
  still blocked. Next: investigate unrelated types sharing generic names.
  Link log SHA256: 6067f1e761b1a71281eaa26e61c3639f64540731b21a325a034ec9b0de824e31.

### 2026-12-28: Win32 missile, spell and actor load base methods

* PC 009BAB70 calls 009C58E0 before clearing +150. 0094C890 forwards
  spell, target and the load flag to 008157A0 (disease transfer).
  0082D110 calls the actor overload 00805670, not 008066D0. Checked
  field offsets and virtual calls including +308, +40 and +DC.
* Removed three empty caller definitions only. Six Win32 units outside
  the archives; all 1,093 retained bodies and references unchanged,
  including one call at each edge. No lost mapped definitions.
* test_x86_base_calls /Od and /O2 passed with production spell and
  effect methods and isolated dependencies, including version 29/2A,
  remapping, two hit callbacks and the load flag. Missile test observes
  call order and impact reset; it does not execute full projectile cleanup.
* Strict zyq -> zyr: duplicates 24 -> 21 (78 -> 75 reports). Missing
  116424 (147232 mentions), startup 1390, unchanged sets. CRT and
  standalone Gamebryo 14 (0/0) pass. Game not linked. Next: remove the
  condition-code full-name placeholder after verifying the placed form.
  Link log SHA256: 11ecef700f4ce77ec314624bc46eca6f7fc3842336e31bac1b9d7e09c416a416.

### 2026-12-28: Win32 reference display name vs editor ID

* PC 0055D520 reads the form pointer via 00891170 (+20) then calls
  00482720. 0055D480 is the editor ID path, with a different virtual call
  and leveled base fallback. Preserved that body under its own name.
  Matched 15 existing GetFullName calls to the PC display getter, plus
  barter at 7302ED, detection, ignore-crime and player save-size at
  9554BC. All 21 now use the typed reference method. No TESFile cast.
* Rebuilt 15 units: 302 and 303 produced identical linkable COFF, keeping
  302 as in the baseline. test_full_name /Od and /O2 passed for borrowed
  names, wrong type and missing form. Rebuilt BSMenu: all 255 combinations
  duplicate-free. The 128 containing it replace exactly the old shell
  reference with the real TESObjectREFR method outside these archives.
  Eight alone 5567, with Gamebryo 5460 unchanged.
* Strict zyr -> zys: duplicate names 21 -> 20 (75 -> 74 reports);
  unresolved 116424 -> 116422, no additions, startup 1390 unchanged.
  CRT and independent Gamebryo 14 (0/0) passed. Full link blocked. Next:
  distinguish adjustment thunk scaffolds from shared implementations.
  Link log SHA256: 95b6574e76e9f2d43c2b3f3b0a0512cf902b18a08fbe4eacf78c2c1177ce7353.

### 2026-12-28: Win32 tree-manager deleting entries and outer Release

* PC D0ADA0 and D0ADB0 subtract 14h/18h from ECX then jump to D0ADC0
  (entity and phantom listener tables 010CD25C and 010CD244). Kept
  D0A4F0 teardown, heap slot +8 and the unsigned allocation size at +4.
  009FDD10/20 subtract the same offsets from a stack pointer but forward
  to the stdcall outer Release at 009FD430 instead. No shared constructor.
* Verified all four compiled entry targets and stack cleanup. Two units
  rebuilt outside archives. Removed the matching-only g_thunk initializer,
  retaining all original registration checks. test_x86_release_entries
  /Od and /O2 passed flags 0..3, unsigned size, teardown before free,
  both returned base pointers and outer Release results with observers.
* Strict zys -> zyt: duplicates 20 -> 19 (74 -> 71 reports), unresolved
  116422 -> 116410. No new names. Startup unchanged 1390. CRT and
  standalone Gamebryo 14 0/0 passed. No full EXE. Next: remaining
  Derived families and snapshot viewer lifecycle.
  Link log SHA256: b932db1998f154f163a4e69e54e016b852873a5d310136ebd90f68a94adc113b.

### 2026-12-28: Win32 shape deleting entries and mesh child ownership

* PC CF57D0, CF5820, D4AD50, D57110 and E01040 adjust by 10h;
  D5E840 by 14h. Four typed MSVC deleting entries checked in COFF;
  collection and mesh have explicit secondary views. Preserve bit zero
  for blockFree with the unsigned size at +4. No placeholder Derived.
* Mesh D56E00 traverses 40h records. D56800 releases child references
  at +14h before freeing owned storage; storage shape clear and D4B380
  use that same method. test_x86_shape_entries and test_x86_box_shape
  passed /Od and /O2 including nulls, borrowed arrays, order, unsigned
  sizes and flags 0..3 with test observers. Seven units outside archives.
* Strict zyt -> zyu: duplicates 19 -> 19 (71 -> 65 reports); unresolved
  116410 -> 116382, no additions. Startup unchanged at 1390. CRT and
  standalone Gamebryo 14 0/0 passed. No full EXE. Remaining: 40 Derived
  conflicts, string methods, other constructors and CRT ownership.
  Link log SHA256: 0596aa986e3fdd3ae9beb44adfa6a9dc4cbf1d687cc9297c408f4c563bc2ffe8.

### 2026-12-28: Win32 grid, world location and package cleanup owners

* 6E1020 sets the grid array table and zeroes data, count and capacity
  (6B3EB0 with both arguments zero). The 6E0E80 caller alone clears +10h.
  Removed two empty constructor copies. DAT_0106CEF8 remains a dependency.
* 9A96F0 calls the native 5653D0 persistence check before 527A00; both
  teleport-local predicates previously always returned false. 527900
  now resolves the form at +C and reaches TESWorldSpace 5875A0. Removed
  empty staging Clear in favor of actor package 8C5EF0. COFF checked.
* Seven units outside archives. test_x86_grid_owners /Od and /O2 passed
  grid bounds, direct and exterior cell paths, negative X, short circuit,
  reference count, save deletion and repeat Clear with observers.
* Strict zyu -> zyv: duplicates 19 -> 16 (65 -> 61 reports), unresolved
  116382 -> 116380. No new names. Startup identical 1390. CRT and base
  Gamebryo 14 0/0 passed. No full EXE. Next: collector and string owners.
  Link log SHA256: ff5c161d966361f55f480d1a1207d53cc687b1b5eab2c0f4b0d0a259962fe5c9.

### 2026-12-28: Win32 temporary Havok strings and diagnostic output

* Environment E3F520 and dispatcher CFC1D0 both release via router
  C85750 + 0C and bufFree +10h with masked capacity unless borrowed.
  D62190 uses the same 8Ch layout. One destructor, inline storage at +C.
  Preserve D619D0/D61B80 copy allocation vs D61DF0 geometric growth,
  D623D0 join through first null, D61480 unbounded search, and CC05F0
  output (writer +8, slot +10h, length without terminator).
* Three non-archive objects retained all mapped functions. COFF verified
  writer slot; /Od and /O2 test_x86_inline_string passed with production
  reserve, rounding allocator and stream observers, including replacement,
  127/128 boundary and exact release sizes. CRT and Gamebryo 14 0/0 passed.
* Strict zyv -> zyw: duplicates 16 -> 15 (61 -> 60 reports), unresolved
  116380 -> 116369, no additions. Startup unchanged at 1390. No full EXE.
  Next: collider construction, generic adjusting entries and BS strings.
  Link log SHA256: d7bac16661f9b795c32580e07c55ca85e56e1d2365b7eb9bec9a20da749b0afd.

### 2026-12-28: Win32 all-contact collector and decal lifetime

* Replace the borrowed table in C72250 with the production collector (PC
  table 0104DA28: 621140, CAB970, 621120, CABA90). Both character proxy
  units use its real lifetime. Eight inline 70h hits grow on the ninth;
  reset keeps capacity, destruction frees owned storage. CABAD0 sorts by
  normal.w through 9B2ED0, keeping both shape paths with each record.
* 622C80 and 6268B0 put the reference after the 3A0h collector. Verified
  622BC0 -> 622C50 cleanup order, then 87E9B0 -> 553380 pointer-taking
  aligned free and its existing MemoryManager target in object 2650.
  Rejected zyx: four introduced ctor/dtor names. Matched shared 633C90,
  45CEC0 and 66B0D0 operations without conflating 4/12/16-byte records.
* 17 non-archive units. COFF checked method slots and sized release.
  test_x86_all_contacts and test_x86_collector_owners passed /Od and /O2.
  CRT ownership 10926, callback relocations 6925, runtime initializers
  4001 passed; standalone Gamebryo 14 linked 0/0.
* Strict zyw -> zyy: duplicates 15 -> 14 (60 -> 59 reports), unresolved
  116369 -> 116331 (147131 mentions), startup 1390 -> 1388. No additions.
  No full EXE. Screen globals, class new and filter/body helpers remain.
  Next: generic adjusting entries and BS string ownership.
  Link log SHA256: 326cd5ec5f4d536efc4f06380a306d750952aed9f2c4118a45faa3428c41f1a1.

### 2026-12-28: Win32 BSStringT menu consumers and mapped owners

* Retain 00404820 append (StatsMenu), 00408A80 null-aware comparison
  (BGSTerminal), and 00438470 copy (ExtraDataObjects). The tile shortcut
  remeasured text and skipped empty self-release. The PC copies Length()+1
  bytes when nonempty. Four local 004037F0 views use strlen and BSMAX;
  the append and first font copy reach memcpy through the native CRT.
* Rebuilt 78, 80, 97, 501, 686 and 728. No previously emitted mapped
  entries lost. Five changed retained routines differ in relocation
  targets only. Verified five BSMenu calls to the three owners above.
  test_x86_menu_strings /Od and /O2: null ordering, case, spare capacity,
  growth, embedded NUL, empty self-copy, 65537 length. CRT and standalone
  Gamebryo 14 passed. BSMenu mod27zyz: all 255 combinations duplicate-free;
  128 with menu drop eleven local imports and now import the three real
  owners from outside the eight libraries. Eight 5559, combined 5452.
* Strict zyy -> zyz: duplicates 14 -> 11 (59 -> 56 reports), unresolved
  116331 -> 116319 (147119 mentions). No additions, startup unchanged at
  1388. No full EXE. Next: ragdoll construction and culling state.
  Link log SHA256: fb1b25c0109591f196d9174d3af7d7b9f2e7c7c2c19c2a52b9edbb8cf5e9af1e.

### 2026-12-28: Win32 ragdoll extra-data lifetime and copy

* 0041D490, 0041D5B0 and 0041547D construct one 14h record (004D9330):
  count byte, pointer at 4 and rotation at 8. Copy, creation and load
  allocate 1Ch transforms (0055A400 initializes two points). Retained
  004D9800 -> 004DA340 / 004DA010 / 004D9BD0(false) and rebuild on failure.
  00439090 negates ordered XYZ equality, then 004D9780 compares bone bytes.
* PC table 01015C48 and COFF: deleting destructor then comparison override.
  Mapped shell entries replaced by the actual class methods, including
  00432CE0 -> 00432D10 -> 00432DA0 -> 004D9380. Verified both flags-based
  deleting helpers, base cleanup and three ctor consumers. Original chunk
  size arithmetic and reinitialization on an empty walk remain as in PC;
  invalid inputs and scene/save runtime are not tested.
* Final rebuild: 9 affected units plus 5 Havok pivot units with distinct
  headers; no changed pivot code or referenced string contents.
  test_x86_ragdoll and test_ragdoll_pivots /Od and /O2 passed including
  deep copy, virtual comparison and release via base. BSCore mod27zzb:
  255 combinations duplicate-free with identical missing sets, eight
  5559, combined 5452. CRT and standalone Gamebryo 14 passed.
* Strict zyz -> zzb: 11 -> 10 duplicate names (56 -> 55 reports),
  116319 -> 116303 unresolved, 147099 mentions. No additions, startup
  unchanged at 1388. No full EXE. Next: secondary debug-display entries.
  Link log SHA256: b725e706fc71140072f5d645bca02832c088d35588356f3ae7e77af45bad040e.

### 2026-12-28: Win32 compound-frustum storage

* 00BA3587 writes [esp+D8h] with the culler at esp+18h. Preserve the
  immediate +C0h store and guard the next +C4h field. Main retains the
  out-of-line 00874460 body and both calls (008740BA/008740DE).
* Rebuilt units 185 and 577. COFF confirmed the +C0h write before scene
  accumulation. Only the producer changed among the retained bodies.
  Batch-index regression /Od and /O2: immediate non-null and null frustum,
  23 worker stages, five scene submissions, balanced references. CPU only.
  BSShader mod27zzc: all 255 combinations unchanged, no duplicates;
  eight 5559, combined 5452. CRT and standalone Gamebryo 14 passed.
* Strict zzb -> zzc: 10 -> 9 duplicate names (55 -> 54 reports).
  Same 116303 missing names, 147099 mentions and 1388 startup blockers.
  No full EXE. Next: debug-display secondary pointer adjustments.
  Link log SHA256: d17bf2977efcda6c44be38943ebd75faa958835eb81841b1a90c59a1b69c365a.

### 2026-12-28: Win32 debug display process and handler ownership

* PC DDCB90/DDCAF0 creates 0x24 bytes, returns the +8 process and registers the +0x20 handler. DDCBF0/DDCC00 adjust to DDCC10, detach first, then free the complete object with the unsigned size at +4 iff flag bit zero is set. The unrelated tree shader owns the remaining SpawnedObject constructor. Use the existing native process registry and one zero-filled 01269CDC process tag; the 012681E0 display singleton and original table symbols remain unresolved, not synthesized.
* C99590/C99CE0 now update the shared display's locked array, removing by last-element substitution. Win32 /Od and /O2 isolated tests cover both adjustments, flags, returned addresses, registration, lock scope, list growth request and removal. The debug behavior forwarder sees the shared struct hkQsTransform declaration and retained identical code. Neither changed unit is in the modular archives.
* Strict 3,020-object link: 116303 -> 116267 unresolved (consolidations included), 9 -> 8 duplicate names, 54 -> 53 duplicate reports, 1388 startup stops unchanged. No added names. CRT ownership, startup registrations, CRT runtime and 14-provider Gamebryo link (0/0) passed. Still no game executable. Next inspect the unsigned short array destructor and remaining shared synthetic constructors.
  Link log SHA256: 814efbbac34cc925a9a136276cbb6335d5f15d6db1a9d832d894ff54edfae136.

### 2026-12-28: Win32 navigation index array ownership

* PC 0069D800 and 0069DD50 construct arrays of 16-byte entries. Dropped the empty staging constructor and destructor. 006917D0 now initializes storage with 0106ABE4 semantics, 00691800 in NavMesh remains the sole destructor calling Clear(true). The signed ragdoll constructor keeps 010472E4, with the same zero-length field initialization.
* 00691870/006DB090/006918A0 use two-byte strides and return the actual resized pointer. 005EEE80 -> 005EF6A0 resizes complete buffers or moves only the preserved range via 005EFDD0 semantics. Win32 /Od and /O2 tests passed for array lifetime, moved reallocations, partial shrink, retained capacity, explicit clear before destruction and separate signed storage. All five units compiled; none are members of the eight archives.
* Strict 3,020-object link: 116267 -> 116260 unresolved, 8 -> 7 duplicate names, 53 -> 52 reports; 1388 startup blockers unchanged. No added names. CRT checks, runtime initializer and 14-provider Gamebryo base passed (0/0). Game still unlinked. Next check shader constant storage and CRT exit ownership.
  Link log SHA256: cf16ac6967b3933c96b331e455dec3415abc74be99fec6f0fe936df2d0c37278.

### 2026-12-28: Win32 BSShaderProperty render-pass list ownership

* Replaced two conflicting FUN_00ba94b0 allocators and staged private views with BSShaderProperty owners. PC BA95E0, BA9660, BA96D0, BA9740, BA97B0 and BA9820 all lazily allocate 0x14 bytes through 011F6238 -> AA3E40, then BA94B0. Only +3C substitutes five for -1. The tile, distant tree and bolt callers match. BA9520 tears down occupied entries, writes the immediate FFDEAD, then releases the array; BAA000 clears all seven slots in PC order. SI-block creation is separate.
* Win32 /Od and /O2 isolated tests passed for missing allocation, reuse, size truncation, untouched backing storage, light and pass release, seven-slot order and repeat cleanup. All four units built. BSShader rebuilt (106 objects); all 255 Bethesda combinations duplicate-free and no additions. Eight libraries 5559 -> 5548 unresolved; with Gamebryo 5452 -> 5441. Standalone Gamebryo (14 providers) 0/0.
* Strict link: 116260 -> 116236 unresolved, 7 -> 6 duplicate names, 52 -> 51 reports, 1388 startup blockers unchanged. No additions. CRT checks and runtime initializer passed. No game executable or rendering claim. Next: CRT exit ownership and residual compiler-generated entries.
  Link log SHA256: 02cb49b8dac0699094f468512355a7212c30fa459a849fa7b082448bf25a2820.

### 2026-12-28: Win32 CRT quick-return owner

* PC ECCF00 calls ECCD99(0,1,1), skips the on-exit table and returns instead of terminating. The PC terminator range is empty. The native /MT build already provides _c_exit via libucrt.lib(exit.obj); use process.h instead of the legacy duplicate body and its unresolved private doexit. The unrelated ECE2F0 body and references were unchanged. The staging object is outside the modular archives.
* The first combined shutdown harness faulted during repeated termination. Separate /Od and /O2 child processes for _c_exit and _cexit returned after zero and one registered callbacks respectively, then exited via ExitProcess. CRT ownership/initializer and 14-provider Gamebryo checks passed (0/0).
* Strict 3020-object link: 116236 -> 116235 unresolved, 6 -> 5 duplicates, 51 -> 50 duplicate reports. Only _doexit and the duplicate __c_exit disappeared; 1388 startup blockers unchanged. Game remains unlinked. Next: actor base and creature construction, string helpers and remaining adjustment entries.
  Link log SHA256: f157375c84c3a41358275d8f6bc6311c0e9802bcf4bb57c6f1f9abcf4d5bfb0c.

### 2026-12-28: Win32 actor construction and data-handler placement

* PC 4698A0 and 46DDB0 allocate 1C8/1C0 bytes via 401000, then call 8D1D30/8D43A0. Those are the true-argument cases of 8D1F40/8D4500. Reuse the native Character(bool), Creature(bool) and Actor(bool), replacing empty and partial base declarations and both one-byte shells. 87D4A0 keeps all base and member constructors and ConstructorInitialize. The per-type initializations preserve the PC order, armor defaults and untouched padding.
* All five units built with Win32 sizes and offsets checked. COFF shows both callers using global new with 1C8 and 1C0, testing the returned pointer and pushing true on all four paths. Isolated /Od and /O2 constructor tests checked type, flag forwarding, inherited fields and sentinels at a recording Actor boundary; not a live actor test. No modular archive members changed.
* Strict 3020-object link: 116235 -> 116203 unresolved, 5 -> 4 duplicate names, 50 -> 49 reports, 1388 startup blockers unchanged. No new names. CRT and standalone Gamebryo (14 providers, 0/0) passed. Game not linked. Next: two string conflicts and the Derived / AdjDerived synthetic constructors.
  Link log SHA256: 256496054106dc02817d44daa962c420273aa8f7bcc2ab11336632f297abe1c0.

### 2026-12-28: Win32 legacy string constructor and assignment

* Keep the complete atlas assignment at 0044A7F0 and parser C-string constructor at 0044A4C0. Remove only the redundant model-loader specialization and staging reconstruction in the native overlay. Verify 28-byte layouts in the parser, atlas and both tree views. The model loader retains both other methods. All six changed atlas routines previously read the 010173F0 npos value, now compiled as -1.
* Strict 3020-input Win32 link: 4 -> 2 duplicate names (49 -> 47 reports), 116203 -> 116199 unresolved (146971 mentions), no additions; identical 1388 startup blockers. CRT ownership, callback and initialization checks passed. Rebuilt BSMenu; all 255 library combinations duplicate-free, eight-library unresolved 5547 and combined 5440, both down one. Gamebryo base 0/0.
* Win32 /Od and /O2 tests: production assignment handles inline and heap overlap, clipping and clearing. Parser construction, copy and destruction pass at 0/15/16 and longer lengths with isolated CRT boundaries. Parser CRT helper names still need separate validation; no executable yet. Next: distinguish real adjusting entries behind generic Derived/AdjDerived constructors.
  Link log SHA256: 6f148756a092f453cd9992dd09ca9ddacc79b23ab97a832beaad9f796d7db2ff.

### 2026-12-28: Win32 Havok filter destruction through four interfaces

* Replaced eight synthetic vtable emitters at C66630/40/50/60, CBFC00 and DFF440/50/60 with typed secondary entries to DFF470. The rebuilt objects subtract 8/12/16/20 as applicable, keep the original low flag bit and route sized frees to the current heap. Removed the fabricated g_adjThunk initializer. The 24-byte prefix is not a fixed allocation size.
* /Od and /O2 recording-heap tests exercised all eight methods with flags 0..3, including a size above 0x7fff. No other retained routines changed except the shared free path. No affected library members. Strict Win32 3020 objects: 116199 -> 116174 unresolved (146946 mentions); 2 duplicate names, reports 47 -> 44. No new names, same 1388 startup blockers. CRT and standalone Gamebryo (0/0) passed. Next: collision callback secondary listeners; no working game link yet.
  Link log SHA256: efbe4b59d84a60198484fe9a72cbf78b7d4882824a794ebb7b803270b8906321.

### 2026-12-28: Win32 end-of-step and convex piece secondary entries

* D0B1C0/D0B1D0 adjust by 8/12 into D0B1E0 (deleting destructor, not constructor). D9EE10 adjusts by 8 into D9EE20; both paths use the real D0B0D0 destructor, embedded at +14h or standalone. E60C20 adjusts by 14h into E60C30. Verified the COFF calls and the unsigned size field at +4. The existing three-array helper retained its code.
* /Od and /O2 tests with a recording heap check reverse buffer release, borrowed storage, exact byte sizes, flags 0..3 and original receiver. CRT and standalone Gamebryo checks passed (0/0), no affected library members. Strict link: 116174 -> 116159 unresolved (146931 mentions), 44 -> 40 reports, same two duplicate names, no additions and identical 1388 startup blockers. Not an in-game test. Next: NPC save size and aggregate destruction.
  Link log SHA256: 506f361c00e8c85a920f9acdf327782c6992562ee5986492819833fbc2ebb1e9.

### 2026-12-28: Win32 NPC secondary save, load and size adapters

* The PC spell and AI views at +7C and +90 each delegate to 608DA0, 608E00 and 608E80. Include the 60C480 load entry missing from the map. Keep previous TESModel handling. These direct adapters do not change inherited virtual slots. Actual compiled calls target TESActorBase and TESForm and pop the expected 4 or 8 bytes.
* /Od and /O2 with recording stream/base: verify flags and current flags, short size wrapping, receiver and transfer order, 14 bytes at +114h only when flags include 200h, adjacent offsets untouched. Not an in-game save test.
* Strict Win32: 116159 -> 116142 unresolved (146912 mentions), 40 -> 39 duplicate reports for the same 2 names, no additions, identical 1388 startup blockers. No archive members changed. CRT and Gamebryo (0/0) passed. Next: media and image-space destruction.
  Link log SHA256: 24859b2d6ee4b51654f5aa3c766f05200477c1cc005bb44db106ec40de265b4d.

### 2026-12-28: Win32 aggregate media destruction

* 9FDD50 -> 9FDDD0 (-8). Connect 9FD3C0 to the actual embedded destructor 9FA1F0. Free the +14h field through 401030, tear down +34h through 9F9C60/9F9C20, then +4 through 9FCE80, releasing the owner through 401030 only on bit 0. Verified FDF45C is CoTaskMemFree. Standalone 9F9CB0 frees its own record after releasing media data. No changes to unrelated package behavior or unverified global storage.
* Recording /Od and /O2 tests check release order, module-count branch, conditional owner release, COM slot, null and cleared records. The compiled member destruction uses a zero delete flag. Strict Win32 link: 116142 -> 116135 unresolved (146903 mentions); 39 -> 38 reports, 2 duplicate names. Same 1388 startup blockers, no additions. CRT and Gamebryo passed, no affected archive members. Next: shader cleanup; full link still blocked.
  Link log SHA256: 8589262c566058ef669043d2662d426137cb92efbbc05b52acd62d7d55577d52.

### 2026-12-28: Win32 radial blur secondary destruction

* B8FBD0 -> B8FBA0 adjusts by 6Ch. Pass this to the existing instance destructor at C03A20 and use the native NiMemObject 208-byte deallocator AA1460 on bit 0. Verified COFF references, header offsets and unchanged other retained methods. Primary/secondary base dependencies still require work.
* Recording /Od and /O2 tests: both references and bases released in order, correct size and owner, flags 0..3 and boundary intact. CRT and standalone Gamebryo 0/0 passed, no archive members changed.
* Strict Win32: 116135 -> 116132 unresolved (146900 mentions), 2 -> 1 duplicate names (38 -> 37 reports), AdjDerived retired from duplicates, zero additions, identical 1388 startup blockers. Only Derived still collides across 38 units. Next: verified blur variants and mesh entries. No game image yet.
  Link log SHA256: 749b4b072a197a452daa7730fd1ff39db87f5aec0d16549db2944fca6bcf2aa9.

### 2026-12-28: Win32 storage mesh container destruction

* D4BDF0 -> D4BE00 subtracts 10h; D4B400 releases child references in order, followed by the child pointer buffer, D4BD60 ushort and 56-byte record arrays, and the shape collection base. Shared inherited layout checks +34h, +40h, +60h and size at +4. Kept the D4B400 virtual destructor and secondary entry in the final COFF and verified the new base destructor is virtual.
* Recording heap /Od and /O2 cover all 32 flag/ownership combinations, exact byte counts and callback order. No archive members changed. CRT and Gamebryo 0/0 passed. Strict Win32: 116132 -> 116128 unresolved, 146896 mentions, 37 -> 36 duplicate reports, same single duplicate name and 1388 startup blockers. No new names. Next: phantom viewer world callbacks. No functional game executable yet.
  Link log SHA256: 10922cc88f68f3a7104a81521977488a2425c17dc56f257fb059510564e7b2d6.

### 2026-12-28: Win32 phantom viewer listener lifetime

* D66770 returns the process at +8 of the 3Ch viewer. Restore D66430/D66490 and world iteration (D66330) via context +6Ch. D662C0 and D66250 register/remove +28h then +2Ch before enumerating existing phantoms. COFF checks confirm the four deleting entries adjust by 8/20h/28h/2Ch; preserve the +0Ch view for D667B0. D66B06 and both D66699/D666AC reads now reference the existing process registry slot 01268FF0, not separate namespaced data. The first trial accidentally redefined that slot; this link has no extra owner.
* /Od and /O2 test the generated factory, callbacks and teardown with recording endpoints: absent context, two worlds, empty and populated arrays, exact event order and process deletion. Not a rendering test. No archive members changed; CRT checks and standalone Gamebryo (0/0) passed.
* Strict Win32: 116128 -> 116100 unresolved (146867 mentions), 36 -> 35 duplicate reports on one generic constructor name, no additions, same 1388 startup blockers. No executable yet. Next: AABB tree removal listener entries.
  Link log SHA256: 38d16fb4467380cb011eee9973c21ad29238fdd84c5b92b1d88658b689b41d8a.

### 2026-12-28: Win32 AABB tree removal listeners

* D089C0/D089D0 adjust by -14h; D089E0 by -18h. Preserve the world object argument into D08570, including pending-list swap removal. D083E0 reads a signed owner displacement at +10h then CD2A00 (+88h); the four callers consume AX, including D09BBD/D09C02 in the alternate incremental build. D08C70 uses the existing D9A4D0 owner for the 20-byte stride.
* /Od and /O2 tested the generated callbacks and node lookup with a recording tree: disabled, swap/pop, FFFF sentinel, nonzero high word, two listener offsets. Actual D9C7D0 deletion, remaining manager vtable reconstruction and full runtime integration still pending. Neither unit is in the modular archives.
* Strict Win32: 116100 -> 116091 unresolved (146858 mentions), 35 -> 34 reports for one duplicate name, zero additions, 1388 identical startup blockers. CRT and standalone Gamebryo (0/0) passed. Next: contact point viewer deletion.
  Link log SHA256: 50678513e6adcd88488a9868caef6944d43b9b3c2fddf2e4a61bd1011f54de10.

### 2026-12-28: Win32 contact viewer deleting entries

* The actual contact viewer (2467) emits the four deleting entries: D68910 and the -8/-20h/-28h secondary adjustors at D68830/D68900/DE3040. PC and COFF agree on the virtual slots, destructor and conditional viewer heap free (size word at +4). Superseded the unrelated no-argument staging shells in 2823/2856; no external users of those shells. All 1244 retained routines across the three units have unchanged instructions and normalized relocations.
* /Od and /O2 island and contact runtime checks passed: real viewer/world base, heap, context ownership, two world listener lists, deletion through all four interfaces, one sized free per allocation. Rendering not exercised. No archive member changed.
* Strict Win32: 116091 -> 116081 unresolved (146848 mentions), 34 -> 32 duplicate reports on the same name, no additions, unchanged 1388 startup blockers. CRT passed and standalone Gamebryo 0/0. Next: reader COM forwarding.
  Link log SHA256: f04ab58cd4f4870ad4b5c5ad192d129a1ed5eb2907da235a66f1d5123d1bfeaf.

### 2026-12-28: Win32 media reader COM forwarding

* 831E20 and 831FB0 install the tables at +0Ch/+10h. 831FE0/831FF0/832000 adjust the first stack argument, not ECX. Delegate to 831EB0/831F10/831EE0 with HRESULT/ULONG results and the existing audio unknown interface at root+4 (726070). Verified all six compiled stdcall entries pop 12/4/4 bytes as appropriate; 111 retained functions unchanged. The reader construction and table definitions are separate remaining work.
* /Od and /O2 recording endpoint: 64 iterations per mode with identity, valid/unknown/null-output queries and unsigned reference results. Not a media playback test. Outside modular archives. CRT and standalone Gamebryo 0/0 passed.
* Strict Win32: 116081 -> 116071 unresolved (146838 mentions), 32 -> 31 duplicate reports on one remaining generic constructor, identical 1388 startup blockers, zero additions. No game image yet. Next: alchemy and ingredient flag access.
  Link log SHA256: c2673378c4e99ef4e6fdf7eca5c4899739b439b62ce6a65ec6d787bed9d55bf1.

### 2026-12-28: Win32 MagicItem automatic calculation flags

* 403A40/403A50/40A110 each subtract 30h. Preserve 4029F0 -> 402A20 and 409A70 -> 409AA0 (inverted mask 1, distinct BC/A0 bytes). 4029B0 reads through 4029D0. PC verification also covers 403671, 402AA1, 402AEF and nine calls in MagicCaster and ValueModifierEffect. The 403A60 model destructor still needs separate work.
* Rebuilt 12 units, including unchanged shared-header consumers. /Od and /O2: 256 starting bytes, repeated writes, adjacent bytes, masks, plus form secondary and creature save/load regressions passed. No modular members. CRT and Gamebryo (0/0) passed.
* Strict Win32: 116071 -> 116057 unresolved (146823 mentions); 31 -> 29 reports on one duplicate name; 1388 identical startup blockers; no additions. Next: ARMA and shared legacy form save flags.
  Link log SHA256: 502cb6dc7e41aa028fc338b2d6b8d7a241ce169a24d32cb63330a0e065820f28.

### 2026-12-28: Win32 armor add-on and base form records

* TESObjectARMA RTTI 0110B72C: +58h size/save/load forward to 5A7770, 59ADB0 and 616640. Unlike ARMO at the same offset, no TESValueForm bytes. Respect 484BF0's ushort result under TESForm::GetSaveSize and restore 484D60 TESForm::SaveGame on the shared class. 5F5780 calls that buffered path before writing +6C and +70. The packed buffer mask provider remains an independent dependency.
* /Od and /O2 checks passed: high and low flag combinations, zero or four legacy bytes, both reference masks, recording buffered challenge/flags order, light and value form regression. No game save tested. COFF verified stack cleanup, calls and unrelated code preservation. No modular members. CRT and Gamebryo 0/0 passed.
* Strict Win32: 116057 -> 116043 unresolved, 146823 -> 146579 mentions (232 from the two TESForm names); 29 -> 28 reports on one duplicate name, no new diagnostic names and identical 1388 startup blockers. Next: paired caravan model receivers.
  Link log SHA256: 910453940490cf192db33c46d2cce14171dc0fbc7f711363f78ad25e82268dea.

### 2026-12-28: Win32 placeable water and caravan model cleanup

* 4FCBF0 adjusts -30h to 4FC240; 4FC270 destroys TESModel, then TESBoundObject. Their own missing implementations remain visible. Remove the competing explosion-local shell. 59BF40 and 59BF70 both subtract 3Ch but select distinct TESCaravanMoney and TESCaravanCard destructors via 59AF90 and 59A4C0. COFF confirmed the PC receiver offsets, unconditional typed destruction and global operator delete only on bit zero. Deck deletion 59B910 shares that free path, not the destructor.
* /Od and /O2 recording tests: three receivers, exact owner, cleanup order and low/high flags, plus the existing water factory regression. Not in-game object destruction. Five units outside archives. CRT and Gamebryo 0/0 passed.
* Strict Win32: 116043 -> 116028 unresolved (146564 mentions), 28 -> 26 duplicate reports on one remaining constructor, zero new names and identical 1388 startup blockers. Next: pathing avoid-node array entries.
  Link log SHA256: edf2afd0fbb89b302148f71e438bfa199b1b4828dc0a85401f7c5d377115c0bb.

### 2026-12-28: Win32 pathing avoidance array lifetime

* 006E3850/3880/38B0 and 006E3960/39D0/3A50 now use real array and ref-counted base tables. 006E3F10/20 are both compiler-generated NiRefObject deleting entries (-0x10), not virtual void overrides of an unrelated Derived. 006E3A80/3AB0/3C60 use the storage base. Buffer slots at 0106D218, 0106D204, 0106D1E4 agree: 36-byte elements, ordinary heap, not the 24-byte NiMemObject delete. Removed obsolete hand-written table pointers and unreferenced lifetime representations. No change to reference source or x64.
* Rebuilt 15 objects outside the Bethesda archive set. Retained machine code unchanged, with only PathingRequest::LoadGame changing references. Checked primary/secondary table sizes, both adjustors, sized delete and Clear -> NiRefObject -> storage destruction. test_x86_avoid_array.py passed /Od and /O2 for both secondary entries, flags 0..3, reuse, resize and exact release order. Nonzero element construction and SetSize still need separate work.
* Strict 3,020-object link: 116,028 -> 116,002 unresolved (146,531 mentions), 1 duplicate name (26 -> 24 LNK2005), unchanged 1,388 startup blockers. No additions to any set. CRT ownership, runtime initialization and 14-provider Gamebryo (0/0) passed. Next: remaining typed secondary entries.
  Link log SHA256: dc7bab0e0c58ea32eca6d7147c2272bb38eb9df2e749bfb3fa2561ae3f896ad9.

### 2026-12-28: Win32 collection, furniture, grass and animated object secondary entries

* Replaced only the single-entry 004FE630, 00509A00, 0050A590 and 00511E30 variant shells with typed model-to-owner deletion (-30h/-3Ch/-30h/-18h). PC 004FE310 calls 0052D240 -> empty 00483710, 00508EE0 and 00511A10 call that empty method directly. Normal base destruction in each case, then 00401030 on flags & 1. The first trial with out-of-line defaulting emitted surplus method tables (27 new unresolved names); rejected. Defaulted TESGrass/TESFurniture on first declaration instead, preserving virtual destruction.
* 18 objects rebuilt outside archive membership, retained COFF code and relocations unchanged. Verified actual receiver offsets, destructor calls to the expected bases, global delete, and seven model paths with test_x86_model_cleanup.py /Od and /O2. Two of the parent destructor targets still lack definitions (TESModel/TESBoundObject), as does TESObjectACTI.
* Strict Win32 link: 116,002 -> 115,980 unresolved (146,513 mentions), 1 duplicate name (24 -> 20 reports), 1,388 startup blockers. No new names anywhere. CRT ownership and runtime initialization passed; 14-provider Gamebryo 0/0. Next: leveled forms, misc items and flora.
  Link log SHA256: 24436ad0fdb6e8db2d3183ddca2b14d70a6d6a4f137f806885f785c134041498.

### 2026-12-28: Win32 flora, leveled forms and misc secondary deletion

* 01026A10/01026A4C slot 4: 00508DB0 (-48h model) and 00508DF0 (-0Ch activator) reach 00508DC0. PC 00508510 has no work after +0C TESObjectACTI; TESProduceForm is a four-slot component with trivial destruction here. Removed the variant-only g_thunk initializer. 01028608/01028828 slot 4: 0050ADE0 and 0050B3F0 (-4Ch) reach distinct character/creature destructors. 0102B808 slot 4: 0051B130 (-3Ch) reaches TESObjectMISC. Replaced the item-mod file's duplicate layout shell with the real misc destructor, called by five other units.
* 12 objects outside archive membership; retained functions have identical bytes and references. Checked compiled owner offsets, parent calls and ordinary conditional delete. test_x86_model_cleanup.py passed /Od and /O2 (12 model/activator paths). Parent methods are still separate link dependencies.
* Strict Win32: 115,980 -> 115,948 unresolved (146,495 mentions); 1 duplicate name, 20 -> 17 reports; 1,388 startup blockers. No new names. CRT and 14-provider Gamebryo 0/0 passed. Next: queue and Havok listener destruction.
  Link log SHA256: 54692ac4c1e12542872c35997b3a185717100e2f4bda40efefe33c3bb6924f88.

### 2026-12-28: Win32 actor pathing message queue

* Verified PC tables 01088158/0108814C and 010883F8. Reused the 008DF900 constructor's real 00905B90 (-14h) secondary entry and 008DF980 NiMemObject sized delete (1Ch). 008DF9B0 destroys NiRefObject before 009055C0 repeatedly tries the nonwaiting pop. 00905930 uses ordinary delete. Path manager now owns 00905580, four lock wrappers, linked enqueue/removal and the 8-byte actor message lifetime. 006ECD60/006ECC70 use a separate pool lock; 00905B00 copy construction and 00905AE0 element destruction occur outside it. Left the unrelated WaitableObject representation alone.
* 5 non-archive objects, 236 retained path manager functions identical after local namespace normalization. Checked seven primary and two secondary slots and both delete paths. test_x86_actor_queue.py passed /Od and /O2 for missing/exhausted pool, FIFO, reuse, reference balance, contention, drain, secondary delete and PC early stop on busy cleanup. Pool global 011D77F0 remains a separate unresolved dependency; these are isolated tests, not in-game pathfinding.
* 3,020-input strict link: 115,948 -> 115,926 unresolved (146,472 mentions); 1 duplicate name, 17 -> 16 reports, 1,388 startup blockers. No new names. CRT and Gamebryo 14 (0/0) passed. Next: Havok listener entries.
  Link log SHA256: 3c190cdfe3138d52d2c506e1ee56c7db93e4f683d42d0b94c71c55326b830be7.

### 2026-12-28: Win32 controller listener and context delete

* 008D1550 (-410h) and 009C6A20 (-3E0h) forward to 008D1130. 008D1160 now calls the existing qualified 00C705C0 destructor, not a missing member with the same numeric label. 0087E9B0 forwards to 00553380 (ourMemalignFree); 00C70C60 retains its own inlined release. Verified context, listener and ref594 offsets, conditional delete, returned pointer and actual COFF destinations. Four non-archive objects, retained 00C70C60 changed only its destructor reference.
* test_x86_listener_delete.py /Od and /O2 covered both offsets, six flags, all 16 alignment corrections and destructor-before-free with an observed destructor and heap. Not a live physics test; the existing controller destructor still has dependencies.
* Strict Win32: 115,926 -> 115,919 unresolved, 146,464 mentions. 1 duplicate name, 16 -> 14 reports; unchanged 1,388 startup blockers. No new names. CRT and Gamebryo 14 (0/0) passed. Next: collision filters and query collectors.
  Link log SHA256: 704a9c29bb3a50dce4da989243a4265b20904d7cfc6c28d8ffe6bc26493299f5.

### 2026-12-28: Win32 linear and ray cast deletion entries

* DF7190/A0/B0 and DF8940/50/30 adjust +4/+8/+C back to DF71D0 and DF9470 respectively. Both PC primaries destroy the four interfaces and free the complete allocation through C85750 heap slot +8 iff bit zero is set. The generated destruction views now have virtual destructors in those slots, not unmatched method models. Retain the direct DF9470 entry; DF8960 uses the same router, not the same size. Cast callbacks remain separate.
* COFF: six adjustors with the expected offsets, primary sizes 90h/80h. test_x86_collector_owners passed /Od and /O2 through all eight interface pointers and direct ray flags 0..3. Neither unit is in the tested archives. CRT ownership, runtime initialization, standalone Gamebryo 14 (0/0) passed.
* Strict Win32 3,020 inputs: 115,919 -> 115,901 unresolved (-18, none added); 146,446 mentions. 1 duplicate name (Derived constructor), 14 -> 12 LNK2005. Startup unchanged at 1,388. Still fails LNK1120. Next: group and null filter entries.
  Link log SHA256: 14f589f5f9a54e31a58ae088e262132075a684e0f0a7bdcb47069adc09b295c8.

### 2026-12-28: Win32 group and null collision filter entries

* E00C00/10/20/30 and C98310/20/30/40 adjust different interfaces into E00C40 and C982E0. Call the respective E48A80/CFA860 resets, then C85750 heap blockFree on flag bit zero using the unsigned word at +4. Both resets reach +14h, beyond the old 20-byte null-filter view. Shared 18h prefix checks preserve refcount and allocation size. Kept unrelated C98240 separate. Vtable data still requires providers.
* test_x86_filter_delete: /Od and /O2 exercised all eight interior adjustments and flags 0..3, checking writes, owner, unsigned size, canaries and release order. COFF: both sets of four entries call their own primary, no changed retained bodies across 4 units. None in tested libraries. CRT checks and independent Gamebryo 14 (0/0) passed.
* Strict 3,020-input link: 115,901 -> 115,875 unresolved (-26, none new); 146,419 mentions; 1 duplicate name, 12 -> 10 LNK2005. Startup unchanged at 1,388. Still fails LNK1120. Next: listener-bearing filters at DFF930 and DFFB00.
  Link log SHA256: 68cb41539ae841679c643c9f3e4539025459a2023ae0b1592b085158f62fc6dc.

### 2026-12-28: Win32 collision filter listener deletion

* DFF960..9A0 -> DFF930 -> E46900 and DFFB30..70 -> DFFB00 -> E46B80. Preserve the +30h listener distinct from the four filter interfaces, the +34h array vs reference, and blockFree(size word +4) after cleanup. E46880 and E46900 pass the listener to C9C670. E46900 tests membership before removal, clears the array, and uses bufFree on owned storage. E46B80 calls the native hkReferencedObject::removeReference before restoring base tables. Table data remains unresolved.
* Rebuilt 7 non-archive units. COFF: no retained-body differences outside the entity callback target and E46900. test_x86_filter_listener and test_x86_filter_delete passed /Od and /O2 with instrumented dependencies (including absent listener, repeat entity, reference, borrowed/owned capacity, release order, flags 0..3). CRT and independent Gamebryo 14 checks passed (0/0).
* 3,020 inputs: strict Win32 115,875 -> 115,841 unresolved (-34, none added); 146,383 mentions, one duplicate name, 10 -> 8 LNK2005, same 1,388 startup stops. Still LNK1120. Next: broad-phase border.
  Link log SHA256: b0fa6e72eca80eb305b23e1d37bdfc0d03d91699a110608c67f56b94becaa766.

### 2026-12-28: Win32 broad-phase border

* D0BBC0/D0BBD0/D0BBE0 -> D0BBF0 -> D0BB20, not an empty destructor. Drop each non-null reference before clearing its slot, then return owned buffer storage via C85750 heap bufFree and conditionally blockFree the owner. Preserve six entries at +18h, array at +38h and unsigned size at +4. Original table globals still need providers.
* test_x86_border_delete /Od and /O2 passed: all three entries, sparse reference order, capacity flags, flags 0..3, reset and allocation order. COFF retained code unchanged outside D0BB20. Non-archive object; CRT and independent Gamebryo 14 (0/0) passed.
* Strict Win32 3,020 inputs: 115,841 -> 115,827 unresolved (-14, none new), 146,369 mentions. One duplicate name, 8 -> 7 reports. Same 1,388 startup blockers. Still LNK1120. Next: viewer entries.
  Link log SHA256: 3ef2bc8e6722a42cdb1d761530a9f39f9c034fb6b8cb0630736ffde8e0a3d0ed.

### 2026-12-28: Win32 time-of-impact contact viewer

* Replace disconnected D68260..D68740 models with the native factory, world viewer and contact listener. D68310 init attaches the +28h contact subobject through C93A20 semantics; D68350 removes it like C91A20 before DDCC60. The +20h observer is separate. D68670 handles event types <=0 with the +18h display handler. D686F0 registers Contact Points (TOI), tag 01269004.
* COFF: +8/+20h/+28h deleting adjustments, contact callback first and deleting entry fourth. Preserved D66BF0 and retained display code. Fresh test_x86_island_viewer /Od and /O2 passed with real factory, heap, two worlds, four deletion interfaces and event gating at the draw boundary (no renderer). CRT and standalone Gamebryo 14 passed 0/0. Unit outside archives.
* Strict 3,020-input link: 115,827 -> 115,799 unresolved (-28, none added), 146,341 mentions. One duplicate name, 7 -> 6 reports. Same 1,388 startup blockers. Still LNK1120. Next: constraint viewer.
  Link log SHA256: 979b36cee9b44421f56eeed0b9458e25654a13b0f9afdb9de61effbb50784734.

### 2026-12-28: Win32 constraint viewer

* D698B0 subscribes during construction, not init. D69200/30 use C93920/C918E0; D69920 detaches +28h, releases its optional array and enters DDCC60. Keep the native process tag 0126901C. Both D69730 traversals use +18h display handler, call D69260 on the complete owner and stride the constraint records by 30h. Renderer dependencies remain open.
* test_x86_island_viewer /Od and /O2: real registration, construction, observer changes, owned and borrowed arrays, all four release paths. No rendering/simulation claim. COFF: +8/+20h/+28h adjustments and two calls to the same draw implementation. Non-archive unit. CRT checks and Gamebryo 14 0/0 passed.
* Strict Win32 3,020 inputs: 115,799 -> 115,770 unresolved (-29, none added); 146,312 mentions. One duplicate name, 6 -> 5 reports. Same 1,388 startup stops. Still LNK1120. Next: typed weapon/tree deletion.
  Link log SHA256: fa129a10d85983f9629c478023317f1bd43a18d49216a7f63aa191667359beb9.

### 2026-12-28: Win32 weapon and tree deleting entries

* Use the existing MSVC deleting destructors with the real weapon and tree owners. 525C00 (-3Ch) and 51D760 (-30h) match their model adjustments; both 44-byte primaries match 51DAD0 and 51B900 modulo calls to 51DB00/51B9D0 and conditional 401030. Verified destructor order and offsets. All 139 retained bodies unchanged across four non-archive units.
* test_x86_model_cleanup passed /Od and /O2 for the shared model behavior; not a full weapon/tree runtime test. Tree ClearData and other downstream dependencies remain unresolved. CRT and standalone Gamebryo 14 passed 0/0.
* Strict Win32 3,020 inputs: 115,770 -> 115,762 unresolved (-8, none added); 146,304 mentions. One duplicate name, 5 -> 3 reports. Same 1,388 startup blockers. Still LNK1120. Next: trap listener adjustments.
  Link log SHA256: acf9a7c2a0779c947707870a3c0b8d26464850dce509ea2cdcf5f55c351f8e37.

### 2026-12-28: Win32 trap listener ownership

* 62E3A0/-1Ch and 62E3B0/-8 target 62D870; 62E3C0/-14h targets 62D6C0. All three compiled adjustments and flags verified. 62D8A0 restores all three tables before clearing triggers, then runs 62D760 (phantom and entity list) and 620110 (zone list). 554650 restores the entity table, not the ASCII string decoded from its bytes. Preserve distinct +4 and interior-link +8 next reads.
* test_x86_trap_delete /Od and /O2 exercised all three entries, ordered trigger/reference/zone cleanup, actual NiRefObject decrement, detached tails, flags 0..3 and bounds. Instrumented free and zone/trigger payload destructors; no in-game claim. Leaf implementations and table data still outstanding. Four non-archive units. CRT and standalone Gamebryo 14 passed 0/0.
* Strict Win32 3,020 inputs: 115,762 -> 115,740 unresolved (-22, none added); 146,282 mentions. One duplicate name, 3 -> 2 reports. Same 1,388 startup blockers. Still LNK1120. Next: shape display viewer and shader deletion.
  Link log SHA256: 565e790d1595286c94959b3492153f0f379cbe916de17feef159ee506480b569.

### 2026-12-28: Win32 volumetric fog texture return

* B8D430 subtracts 6Ch before B8D580, not a generic texture delete. B8D4D0 restores both tables, calls the BSShader B63D10 provider, destroys and frees the third texture wrapper, updates the array as BA3AA0 and enters C03A20. AA1460 gets the complete D0h owner only when bit zero is set.
* test_x86_blur_entries /Od and /O2 passed including rendered, absent and unbacked textures, reference and base order, array bookkeeping and sized free at instrumented boundaries. COFF: all 28 retained BSShader bodies unchanged. Rebuilt 106-member BSShader: all 255 combinations same sets, no duplicates; eight 5,547, combined 5,440. CRT and standalone Gamebryo 14 passed 0/0.
* Strict Win32 3,020 inputs: 115,740 -> 115,732 unresolved (-8, none added); 146,273 mentions. One duplicate name, 2 -> 1 report. Same 1,388 startup blockers. Still LNK1120. Next: bright-pass blur variant ownership.
  Link log SHA256: 95c5fc238a746ffbb511154e3d36ee0a6d9f4d4d4e11c5e0a7814c3719044248.

### 2026-12-28: Win32 full-game duplicate definitions reach zero

* B8E2C0..B8EE10: all seven bright-pass variants now own their constructors, reload methods and MSVC deleting entries. C04570 initializes +C4/+C8; C03A20 releases C8, C4, +6C then +0. Verified all seven D0h sized deletes, seven -6Ch effect adjustments, unchanged reload bodies and 527 retained staging routines. Only the shape viewer still has the old generic constructor spelling; it is no longer a collision.
* test_x86_bright and test_x86_blur_entries passed /Od and /O2 (all tap counts, primary/secondary release, live references, base order and sized delete; renderer and allocator boundaries instrumented). Two non-archive units. CRT and standalone Gamebryo 14 passed 0/0.
* Strict Win32 3,020 distinct objects, unchanged linker options: 115,732 -> 115,696 unresolved (-36, none added), 146,235 mentions; 1 -> 0 duplicate names and reports. Same 1,388 startup blockers. Still LNK1120, no game image. Not an x64 result. Next: shape viewer and remaining unresolved dependencies.
  Link log SHA256: 7d2c80d2a06476cc20e014006cb2ace32d8e90dcdae3f0f653a9e12676fc515e.
