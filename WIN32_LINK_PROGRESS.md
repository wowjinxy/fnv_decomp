# Win32 native link progress — 2026-12-14

Goal: a naturally linked Win32 FalloutNV.exe that reaches startup with the installed game assets. The retail PC executable is for verification only. Current status: **not linked**. The counts below are distinct external names, not functions or runtime call counts.

## Modular measurements

| Inputs (cumulative within each batch) | Missing | Duplicate names |
| --- | ---: | ---: |
| Starting snapshot: eight Bethesda libraries + six Gamebryo providers | 8,057 | 0 |
| Same modules, shared shader viewer chain | 8,046 | 0 |
| Add NiStrings and NiBound | 8,042 | 0 |
| Add NiHandles | 8,034 | 0 |
| Real string callers and fog cleanup | 8,017 | 0 |
| Add game archive, file and loading support + bundled zlib | 7,927 | 0 |
| Add Havok memory support | 7,924 | 0 |
| Add scene and stream support with corrected base update methods | 7,872 | 0 |
| Align the property/alpha stream calls and read legacy flags from the correct slot | 7,866 | 0 |
| Correct shade-property dispatch and scene visibility | 7,847 | 0 |
| Share the alpha-property bit setters | 7,845 | 0 |
| Ordered-node streams, NiPoint3 and NiPlane | 7,840 | 0 |
| Shared zero point across Audio/Core/Havok/Menu/Shader | 7,796 | 0 |
| NiMatrix3, scene and shader viewer methods | 7,779 | 0 |
| Shared default bound in shader callers | 7,764 | 0 |
| One batch renderer index per thread | 7,760 | 0 |
| Typed alpha grouping, RTTI and shared BSCore node pool | 7,741 | 0 |
| Pass masks, state locks and texture-stage dispatch | 6,642 | 0 |
| Image-space effects and shadow texture caller | 6,634 | 0 |
| Visibility, texture setup, pass dispatch and NiUIntMap | 6,464 | 0 |
| Menu trait registry, shared widescreen flag and formatter cleanup | 6,229 | 0 |
| Lighting30 constants, pass masks, renderer and screen-size callers | 5,775 | 0 |
| Shared Lighting30 passes and shaders, UI dimensions, scissored images | 5,408 | 0 |
| Lighting30 selection, render-state groups and texture routing | 5,403 | 0 |

All 255 combinations of BSAudio, BSCore, BSHavok, BSMain, BSMenu, BSShader, BSSystem, BSSystemUtilities were duplicate-free. The fourteen Gamebryo providers linked independently (zero missing). For routing the eight BS libraries alone need 5,661 names; adding Gamebryo gives 5,554. File, Havok and scene support provide another 89 + 3 + 59 names. The modular comparison removed 15 and added ten. All ten are supplied in the strict full game: the eight Lighting30 helper methods in unit 2764, ApplyGroupEntries and BSRenderState_SetAlphaTestFuncRef. The previous comparison removed 375 and added eight, also supplied in the full game.

Both the six new pass dependencies and the three effect dependencies have providers in the strict game build. The two most recent modular comparisons removed 172 and 237 names while introducing two each. The latter resolved the earlier GetBoundingVolume and _sprintf dependencies. The two new widescreen dependencies (the renderer flag and Interface::IsWideScreen) both resolve in the full build.

## Source and behavior checks

- Lighting30 routing: matched all 114 selector codes to the PC jump tables (00c0abd0), including the duplicate compiler variant. It still supplies its sole assigned SpeedTree routine 00c17510. The Win32 test used 112 pass handles, 679 stages and 110 render commands. All valid codes and 639 unsupported inputs passed, including order-sensitive declaration binding. Texture update now uses the PP lighting layout and separates ordinary effect texture (+08) from Z-only texture (+6c) and alpha reference (+70). The shadow texture, pass-state, lock, texture-stage and stage-state tests passed separately.
- Render-state groups: three Win32 pool cycles and a recording device checked saved versus unsaved entries and restoration order. Not a GPU playback test. Verified 27 mapped targets / 52 new COFF references or definitions for selectb, then 18 / 44 for routing; 68,667 function records retained.
- Lighting30: PC 00bb9560 initializes 112 passes. Verified 336 compiled pass, vertex and pixel indices and 224 mask stores in PC order at 00c072c0. The 57 vertex and 50 pixel descriptors agree with the loader; only 24 of 50 alternate pixel slots load, but both pixel banks have 50 slots at reset. The two special passes use shared maps at +70/+6c. No graphical output tested.
- Menu: the four display-size cases and 224 traits pass, both independently and with NiObject. TileImage now passes all four scissor coordinates to a 0xd4-byte derived shape. MSVC rejected a wrong final offset. Pathing: three isolated lookup and traversal cycles with 2,049 handles passed, no live objects; geometry and world lookup are outside this test. Shader factory, Tile deletion and reference tests passed.

- The shared shadow-mask arrays replace hundreds of individual global names. Verified all 911 writes by address, value and order against the PC, plus 40 constant initializers. An unresolved name removed here does not mean a missing function was reimplemented.
- ImageSpaceEffect::SetTexture (00ba3cb0) stores the actual texture pointer and writes the filter at offset 8 when non-null, not a camera. The isolated Win32 test covers interleaved input blocks, skipped and cleared slots, child rendering order and output filters. 00b97550 indexes the effect list and forwards to 00b8c830.
- The recording-device test checks Win32 stage and sampler keys, all capability combinations, blend locks, failure and retry, device references, transforms and stage limits. The independent D3D9 and D3D9Ex smoke test passed target recreation, buffer uploads and resets, and texture readback. Neither test runs the game.

- Viewer chain: NiObject → NiObjectNET (00a5ca80) → NiProperty (00a5d850) → NiShadeProperty (00a81600) → shader derivatives. Confirmed PC-specific labels including SkyShaderProperty on Geometry Decal. Use typed descriptors, not independent globals. The Distant Tree method at 00bb74e0 is in the full-game staging object, not the eight BS libraries.
- NiBound (00a7fb20) formats center and radius with the shared allocator. Scene name assignment (00a5b950) retains the incoming interned string before releasing the old one. Debug text, shadow names and fixed-string assignment use the real table. Fog teardown reaches the base destructor (00a5c240) without writing a retail vtable.
- PC NiAVObject vtable 0109b00c: slots 42 and 43 both point to 00a59fd0. Slot 47 is an empty base bound update (00a29680), slot 53 an empty base visibility callback (00a89af0). The nonvirtual Cull (00a59e00) dispatches through the culler, not through OnVisible itself. NiNode overrides the latter at 00a5dbe0. Controller gate 004eff50 reads bit 0x40000; 00a5a140 refreshes that bit from attached properties. Properties dispatch before object controllers.
- MSVC Win32 menu test with compiled providers passed: viewer text, flags, bounds formatting, scene handle collisions, self-assignment, final release, reference counts, LOD, XML, menu cleanup. Separate assignment test covered both entry points. These are isolated tests, not proof of gameplay.
- Win32 controller and culling tests passed: order, mutation during callbacks, selective updates, flag restoration, hidden/empty children and traversal. Plain and compiled-provider menu tests both passed. Tile lookup and cleanup on x86 finished with no extra scene objects. The shader factory side test exercised all 23 slots.
- PC 00a5d7f0 and 00a5cf90 read the inherited flags at +0x288 in NIFs prior to 10.0.1.2, not the adjacent controller flags. The alpha test verifies both versions and truncated flags/test references. PC NiShadeProperty vtable 0109e274 slots 19–22 point to 00a95190, 00a950c0, 00a99e40 and 00a815c0. The checked load inherits only bit zero in older files. The isolated test checks link consumption, save registration, duplicate registration, and the exact 14 bytes written for both smooth states and both versions.

- The game restores a shared point table on startup (00a7e930) and frees it at shutdown (00a7e940). Three Win32 cycles checked all 256 sampled mantissas and the release/reset logic, plus point and plane formatting. The plane uses prefix length for allocation but not output.
- Ordered-node records (00bc2e80 and 00bc2ee0) passed across BS versions 23/24/28/34, including the version-dependent flag, exact current-format bytes, two truncated records and final object count. Isolated tests compile the game's methods and use real base streams, not a gameplay session.
- The three floats at 011f426c/70/74 are read as one zero point. Ten caller units now reference one NiPoint3::ZERO. Keep distinct return structures and copy their coordinates where required. No error was introduced in the combined comparison (44 removed).
- Matrix component reads/writes and the viewer dispatch chain passed the isolated scene tests, including truncation, rotation order and negative zero. The shared default bound at 011f4288 replaced a mix of point, array and scalar aliases.
- The Win32 task test uses a real thread and compiled renderer-index storage. Verified inline and queued calls, 23 worker stages, index isolation, the zero-index renderer gate, semaphore releases, and reference counts. Culling and draw edges are fixtures; this is not a graphics test.
- Animation checks: 6/64/238/296-byte records reproduced exactly; 1,208 prefix read/write cases rejected. Broken links preserve old references. Both rotation signatures, quarter turn about Z, invalid flags, tiny values and signed zero passed. The harness isolates production serializers and supplies test-only construction for unrelated classes.
- PC 00b63500 and 00b63090 use the same thread-local index modulo renderer count. 00b9ac80 projects onto column 0 of camera rotation and optionally subtracts radius. The four verified runtime descriptors (00fb6680/6660/65b0 and 00fb9930) now share the NiObject chain. Tests cover nested grouping, stable depth ties, side selection, null camera, retaining nonempty groups and releasing empty groups. All 32 tracked list slots returned; no Direct3D device or gameplay exercised.

- Win32 D3D9 and D3D9Ex texture tests checked updated pixels on the same texture, static and unchanged revisions, invalid input and retry. The refresh path is for matching-format 2D levels, not generic image conversion. Shadow effect setup checked shader path selection, caching and two setup cycles with an instrumented compiler, not rendered gameplay.
- Batch visibility (00b9af60) tests cover side selection, null bounds, ties, NaN, nested state locks and node reuse. COFF dispatch confirmed slots +8c/+90. The shared scalar maps use game new/delete for entries and Ni allocation for the bucket array. Real pass-map operations passed collisions (1/38/75), lookup, replacement, removal, clear/reuse and release; all 32 tracked nodes returned.
- PC 009ff970 registers 224 traits. Both Tile inputs and the source agree on the order. Menu tests used all four controller/widescreen combinations, including the shared Boolean at 011c70eb. Water map tests passed three cycles (signed counts, collision, NaN and -FLT_MAX). Pathing tests covered triangle offsets, growth to 2,049 handles and both destruction flags, with zero retained test objects. These are isolated tests.

The next modular comparison retired 456 names and added two, both provided by the renderer (011f9426/011f9434). Repeating after the one-byte shader-enable fix produced identical symbol sets. The screen test passed all eight combinations of aspect and Eyefinity flags, independent signed margins, square/landscape/portrait scaling, 224 traits and cleanup, both with and without the Gamebryo base. All 23 shader factory tests passed.

PC 00c072c0 and the new Win32 object agree on 224 ordered stores into two arrays of 112 masks. The older object had the same values but reversed two adjacent writes at index 63. The 39 Lighting30 registrations use 27 string lookups via vtable offset +70. The isolated light test checked all 63 registers after each of 40 updates across the 20 slots. Navmesh collection tests verified interior priority, exterior gaps, handle retention and release for three cycles.

## Full game

Fresh strict Win32 baseline before the scene update pass: all 2,989 units compiled; 2,979 inputs after checking ten equivalent repeats. LINK 1120: **126,179 missing, 617 duplicate names**. Root _WinMain@16, depth-six dependency trace: 1,494 unresolved names. No diagnostic stubs, forced link or game executable. See out/win32-dec14-full/report.json and out/win32-dec14-strict/report.json.

| Strict full-game report under out/ | Missing | Duplicates | Depth 6 | Change in missing names |
| --- | ---: | ---: | ---: | --- |
| win32-dec14-strict-scene | 126,174 | 617 | 1,491 | 5 removed, 0 added |
| win32-dec14-strict-streams | 126,172 | 617 | 1,491 | 2 removed, 0 added |
| win32-dec14-strict-shade | 126,153 | 617 | 1,491 | 19 removed, 0 added |
| win32-dec14-strict-flags | 126,144 | 617 | 1,491 | 9 removed, 0 added |
| win32-dec14-strict-ordered | 126,138 | 617 | 1,487 | 6 removed, 0 added |
| Ordered link replay with ten zero-point objects | 126,106 | 617 | 1,486 | 32 removed, 0 added |
| win32-dec14-strict-matrix (fresh 2,989 units; vs ordered) | 126,061 | 614 | 1,483 | 79 removed, 2 added |
| win32-dec14-strict-anim (28 overrides vs matrix) | 126,020 | 614 | 1,483 | 41 removed, 0 added |
| win32-dec14-strict-quat (2 more overrides) | 126,019 | 614 | 1,483 | 1 removed, 0 added |
| win32-dec14-strict-group (15 more overrides) | 125,985 | 614 | 1,483 | 34 removed, 0 added |
| win32-dec14-strict-passes (33 more) | 124,753 | 614 | 1,450 | 1,233 removed, 1 added |
| win32-dec14-strict-effects (10 more) | 124,733 | 614 | 1,450 | 20 removed, 0 added |
| win32-dec14-strict-visibility (31 more) | 124,653 | 614 | 1,449 | 80 removed, 0 added |
| win32-dec14-strict-traits (53 more, includes pass map) | 124,203 | 614 | 1,448 | 452 removed, 2 added |
| win32-dec14-strict-zones (2 more) | 124,200 | 614 | 1,448 | 3 removed, 0 added |
| win32-dec14-strict-fullzones (fresh 2,989 units) | 124,200 | 614 | 1,448 | 0 removed, 0 added |
| win32-dec14-strict-navmore (8 overrides) | 124,184 | 614 | 1,448 | 16 removed, 0 added |
| win32-dec14-strict-safe (aspect 3, safe 29, lightingmore 5) | 123,637 | 614 | 1,443 | 547 removed, 0 added |
| win32-dec14-strict-lights (navusers, screenmore, lights) | 123,225 | 614 | 1,443 | 412 removed, 0 added |
| win32-dec14-strict-scissor (scissor 2) | 123,220 | 614 | 1,443 | 5 removed, 0 added |
| win32-dec14-strict-selectb (stategroups 10, select 4) | 123,176 | 613 | 1,441 | 44 removed, 0 added; one duplicate removed |
| win32-dec14-strict-routing (routing 4, textures 2) | 123,025 | 613 | 1,441 | 151 removed, 0 added |

Strict-routing: 3,154 fewer missing names and 4 fewer duplicate names vs the first strict run, no additions to either set. Append stategroups, select, routing, textures to the scissor override sequence below. The initial select run exposed a missing pool block constructor; the corrected stategroups object supplies it. No stubs or linker suppression.

Strict-scissor vs the first strict report: 2,959 unresolved and 3 duplicate names removed, none added. Use out/win32-dec14-full-zones as the build, then overrides navmore, aspect, safe, navusers, screenmore, lights, scissor. The seven-file lights report supersedes lightingmore; discard the intermediate strict-users measurement since it included only two of those five earlier overrides. Checked 29 affected function records and 95 new object names; still 68,667 rows. This is not a working game or proof of on-screen menu behavior.

The zones pass resolved both new dependencies plus BSFile_GetDevice, a mislabeled extra-data accessor. The cumulative strict delta from the fresh starting snapshot is 1,979 unresolved and 3 duplicate names removed, none added. No executable yet. The intermediate passmap experiment is not an input to this chain.

The temporary addition was a changed spelling of the invalid camera/accumulator call. The typed effect binding cleared it. Relative to strict-group: 1,252 missing names removed, zero new, duplicate set unchanged. There are 68,667 function records after the ownership moves; all 42 checked address/name matches were present in the compiled objects.

The strict relinks layer the listed reports in order using `--override out/win32-dec14-NAME/report.json`. The zero-point replay reused the ordered response file with ten input paths replaced from out/win32-dec14-zero/report.json; support objects, 2,979 inputs and link options were held fixed. Its LINK output was captured in memory, not a new persisted strict report. The initial automatic run stopped before LINK: a partial file-finder header tree lacked archive_lookup.h. The selector now requires a complete archive header set.

The matrix rebuild removed three duplicate names but exposed class/struct disagreement on NiStream in NiMatrix3::LoadBinary and SaveBinary. The animation link resolves both. No additions against ordered. PC 00a39720/00a3a4f0 store two transforms and a rotation per allocated slot, not the runtime time. PC 00a362f0 constructs each 104-byte slot; 00fb4b60 initializes all four quaternion sentinels to -FLT_MAX. Use out/win32-dec14-full-matrix as the fresh base for subsequent overrides.

## Reproduce from the repository root

```powershell
py -3 -B tools/build_native_modules.py --jobs 6
py -3 -B tools/build_niobject.py --strict-base
py -3 -B tools/build_native_support.py
py -3 -B tools/test_menu.py --niobject
py -3 -B tools/test_batch_renderer_index.py
py -3 -B tools/test_blend_stream.py
py -3 -B tools/test_batch_alpha_groups.py
py -3 -B tools/test_batch_pass_state.py
py -3 -B tools/test_render_state_locks.py
py -3 -B tools/test_stage_state.py
py -3 -B tools/test_texture_stage_apply.py
py -3 -B tools/test_lighting30_passes.py
py -3 -B tools/test_shadow_texture_effect.py
py -3 -B tools/test_imagespace_effect_inputs.py
py -3 -B tools/test_batch_visibility.py
py -3 -B tools/test_batch_dispatch.py --coff out/win32-dec14-traits/obj/0112-bsbatchrenderer.obj
py -3 -B tools/test_water_zone_map.py
py -3 -B tools/test_pathing_los.py
py -3 -B tools/link_x64.py --arch x86 --build out/win32-dec14-visibility --out out/win32-dec14-renderer-refresh --renderer-targets-smoke
```

Reports: out/native-modules/eight-x86/module-link.json, out/native-modules/niobject-x86/niuintmap-link.json, out/native-modules/support-x86/support-link.json. The modular commands are diagnostics; add --strict to the support command to require a successful final link.

```powershell
py -3 -B tools/build_x64.py --arch x86 --out out/win32-dec14-full --jobs 6
py -3 -B tools/link_x64.py --arch x86 --build out/win32-dec14-full --out out/win32-dec14-strict --ffmpeg C:\vcpkg\installed\x86-windows --frontier-depth 6
```

Use new output folders to preserve previous comparison inputs. Compare actual name sets, not only the totals. Keep the strict and diagnostic configurations separate.

## Next checks

- Check Lighting30 factory, construction and deletion against PC vtable 010ba0f8. Follow projected texture slots 011f95e4/e8 and the NiD3DPass pool separately. Navigation grid lookup at 006d8a00/20 remains separate.
- Potential pre-existing stall: the matching-water-reference branch at 004e611a returns to 004e601b without advancing at 004e62c8. Kept PC behavior. Verify the branch during in-game testing before changing it.
- Check NiObjectNET equality and derived property types before converting the abstract property base. PC slot 35 on the base is purecall, not a default property kind.


## Current native checkpoint and isolated diagnostic evidence (2026-12-25)

The older Win32 measurements above remain historical. The current integrated u24 checkpoint (`c04de3b4`, published source/audit `01278fa1`) compiled all 2,989 recipes for each architecture and selected 3,020 objects including support; both strict links stopped with LNK1120, no game image.

| Measured integrated u24 | Unique unresolved names | Unresolved occurrences | Duplicate names | Duplicate occurrences |
| --- | ---: | ---: | ---: | ---: |
| Win32 (x86) | 122,876 | 159,140 | 595 | 1,094 |
| x64 | 122,960 | 159,357 | 595 | 1,095 |

Read-only x86 raw inventories matched the historical ordered 3,030-object byte commitment twice, with separately retained current physical observations. The diagnostic metadata census reached 1,836 supported-format summaries (1,826 selected and 10 omitted) across the initial and disjoint suffix passes; two strict reader SafeSEH target-form refusals remain HOLD, not a mitigation or runtime-defect conclusion. The selected storage graph is incomplete. See the [symbol reconciliation ledger](SYMBOL_RECONCILIATION_LEDGER.md) for the exact scope and preserved receipts.

The isolated recipe461 timer caller proposal (DoIdle and DoClick) is not integrated. Separate ordinary per-unit compilations produced matched ordered dependency reports and verified four intended direct call retargets, unchanged caller code and the scoped x64 unwind records. The whole-object equations still differ on both architectures, including debugger metadata and local label names; no normalization, repeated trial, linker reduction or runtime qualification is claimed. The forecast is two fewer unique unresolved names and two fewer diagnostic occurrences per architecture, **not measured**. All previous storage audit and t24/v24 HOLDs remain. These are not additional integrated link measurements; the table above is unchanged.


### Isolated signed scalar caller progress (2026-12-25; measured table unchanged)

- **Min748 gameplay formula:** independently verified original and existing x86 Min679 signed scalar provider body and one scoped caller transfer. The separate one-call source proposal and both fresh per-unit control/candidate compilations have exact same dependency traces within each architecture. The initial literal-model comparisons refused both candidates. Subsequent exact role-specific CodeView OBJNAME/length/padding and empirical checksum attribution accounts for every byte of the captured fresh x86 and x64 pairs, with initial HOLDs preserved; the x86 fresh control differs from the measured historical object and x64 historical individual raw identity is unavailable. Current fresh pair equations and saved caller/unwind evidence are not whole-game storage, FP/domain, selected provider, ABI or runtime proof. Conditional forecast one unresolved name and row per architecture; **not linked or integrated**.
- **Min433 page defaults:** one previously raw-pinned current x86 caller diagnostic verified three direct stale signed Min references, separate three held `_max(int, char)` references, and three distinct pre-existing global Min references. Both original and native saved instruction evidence has MOVZX before the held helper; receiver, setter and character/domain semantics are held. The separate source-only proposal qualifies precisely three calls as `::MinInt` and preserves the old namespace declaration and existing global declaration. Both architecture emitter projections match every other generated source/header (2,662 of 2,663 files, including two exact source-specific support headers); no native compilation or link. Conditional forecast one name and one row per architecture, not three rows; **unintegrated**.
- **Max449 page-count caller:** exact original and native signed Max782 routine body and one scoped local caller edge; distinct whole donor and neighboring FP/div/helper/receiver remain unqualified. Separate source-only two-line declaration and call-qualification proposal verified both emitter projections. Fresh isolated x86 compile-only controls have identical effective dependencies, but the historical raw comparison differs and the actual exact same-slot model refuses the new canonical name at the different slot, with a separate helper slot exchange and two unrelated local-label target-name differences. No broader metadata waiver or x86 retry, x64 not compiled, **whole/model HOLD**. Conditional one name and occurrence per architecture only if later independently qualified, not a measured reduction.

All three proposals are isolated and uncommitted. The integrated u24 measurements and depth-six frontier counts (1,458 x86 and 1,459 x64), t24/v24 and partial storage metadata audit HOLDs remain unchanged. No new successful game link, executable launch or gameplay test. Exact scoped evidence and preserved refusal provenance are in the [symbol reconciliation ledger](SYMBOL_RECONCILIATION_LEDGER.md). Neither successful per-unit compilation nor exact captured-pair literal attribution substitutes for whole linked storage/ownership and semantic qualification.


### Ordinary full control (2026-12-25; diagnostic comparability HOLD)

A separate normal strict control cycle on the clean accepted source/audit checkout rebuilt 2,989/2,989 recipes per architecture in approximately 14m06s. Both strict links again stopped at LNK1120, no game image. The exact unresolved and duplicate name-and-occurrence maps, selected recipe/support roster, response-file options/alternate names/library order, and complete raw startup/frontier/adapter evidence match the integrated u24 checkpoint above. The current observed selected 89 vendor-file identities/hashes matched before and after the cycle; this is not historic or exhaustive library/whole-object proof.

The independent full control comparison nevertheless remains **HOLD**: six ordered LNK2019 rows per ABI (42 changed character bytes) have changed referring-function anonymous-namespace decorations in two unrelated units, recipes1060 and 2333. All other ordered log lines, unresolved target spellings and diagnostic counts are literal. This is not demonstrated owner or code/storage equivalence, and no label normalization was accepted. The proposed full Min748 candidate did not launch; all isolated proposals, earlier storage HOLDs, and measured integrated values remain unchanged. No successful game link, execution or source integration. Exact receipts and row attribution are recorded in the [ledger](SYMBOL_RECONCILIATION_LEDGER.md).

### String data-pointer identity (read-only source/catalog evidence)

The user-supplied Ghidra listing at original PC 0x0044A970 (45 bytes) describes the x86 inline-versus-heap data-pointer selection using an unsigned capacity threshold of 16. The current catalog has an exact 45-byte existing owner in recipe2634, `FUN_0044a970_Cls::std_string__Myptr`, and its source agrees with that local operation. This is not a fresh original-byte authentication, proof of a const qualifier, actual selected native provider or x64 layout. The strict u24 reports contain ten associated unresolved diagnostic names/rows per architecture and no duplicate names for the family: nine names map to the exact PC and the additional StringAssignmentOps lookalike does not. A row is not a physical call count. Recipe1048 ReplaceSubstring has the strongest typed source-level receiver candidate, but wider pointer layouts, allocation/ownership, nested helpers, and the explicitly 32-bit pointer-shaped results of recipes483/2645 remain held. No code change or broad alias is proposed; see the [ledger](SYMBOL_RECONCILIATION_LEDGER.md) for exact catalog, source and diagnostic details.


A further read-only receiver review identified the sole outside catalog caller of PC 0x007AB0A0, the 46-byte wrapper at original 0x007AAF80. Its modeled void/pointer shell and two distinct upstream Text/ActionMenuText local receiver models do not establish construction or ownership of the typed ReplaceSubstring specialization. The subsequent user-supplied original 46-byte wrapper listing confirms forwarding the saved ECX receiver, four DWORD arguments (including computed length), and mechanical EAX preservation through a RET 0xC epilogue, despite the source's void declaration. The target's semantic return, own cleanup and true receiver remain held. The subsequent user-supplied 0x007AAFB0 assembly and 0x007AA110 caller listing confirm a pointer-shaped result, immediate signed byte read and a normal stack-local construction/destruction sequence. The existing source KeyString declaration returns char& from the checked-character method; a separate stale integer-return shell is inconsistent. This is now the strongest narrow future checked-character candidate, but its constructor has a distinct duplicate-owner conflict and its destructor/bound/checked-member declarations remain unresolved. No native receiver or allocator qualification is inferred. Its nested helpers still use distinct return signatures and fixed x86 offsets. This narrows the next original checks without qualifying a native binding, storage/lifetime, x64 layout or linker/runtime behavior; the string-family HOLD and measured table remain unchanged. See the [ledger](SYMBOL_RECONCILIATION_LEDGER.md).
