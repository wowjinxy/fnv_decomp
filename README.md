# Fallout: New Vegas — native Windows x86 and x64

This fork aims to build and run Fallout: New Vegas from one source tree with
modern Visual C++ on both Win32 (x86) and x64. The native 64-bit build is
intended to lift the original address-space ceiling. The 32-bit native build
is a game target too, separate from the historic byte-matching workflow.
See [the build goal](WINDOWS_BUILD_GOAL.md) for how to verify each target.

Development branches are workstreams of this same port, not separate products.
The integrated and measured `main` snapshot is not a complete catalogue of
features under development in those other workstreams.

**Status:** Both targets have object builds, but neither full game links or boots
yet. Existing 32-bit DLL plugins cannot load directly into a 64-bit process.
See the [SugarBombs Portboard](https://wowjinxy.github.io/fnv_decomp/) for measured
progress across the workstreams and [Native Windows builds](#native-windows-builds)
for the Visual Studio setup.

The upstream decompilation covers FNV's Steam release for PC (version 1.4.0.525):
C++ source code rebuilt function by function from the game's executable. Its
original-toolchain workflow compares compiled functions against the original
machine code. The historical upstream results are listed under [Status](#status).

The project was spearheaded on [fnvdecomp.com](https://fnvdecomp.com), where a frozen version of the community
project stays online.

- **What it is for.** The modding community has kept working on FNV for more than a decade. This repository is meant
  for that community: for research, modding and game preservation.
- **Not a way around buying the game.** It is not meant to replace owning the game and must not be used to play or
  share it without a copy of your own.
- **Source code only.** It contains no game files, no assets, no executables and nothing you can play, and nothing
  of the game is distributed here.
- **You need the game.** To use any of this you need to own the Steam version of FNV (1.4.0.525).
- **Public domain (CC0).** The contributors' own work here is dedicated to the public domain under CC0 1.0: use it as
  you see fit. That covers only what the contributors wrote, never the game itself; see [Legal](#legal).
- **Trademarks** belong to their holders, listed under [Legal](#legal). This project is not affiliated with or
  endorsed by any of them.

## Contributing

Pull requests are welcome from anyone. The original byte-matching workflow focuses on readability: renaming
placeholder names (`FUN_00xxxxxx`) and improving comments without changing output. The sections below describe
that workflow and its original contribution rules. For the native port, see [the build goal](WINDOWS_BUILD_GOAL.md)
for architecture-specific verification.

By opening a pull request you dedicate your contribution to the public domain under CC0 1.0, like the rest
of the contributors' work here (see [Legal](#legal)).

### The automatic check

The original-toolchain check, called `match`, runs on GitHub's machines for pull requests targeting `main` and
pushes to `main`. It involves no part of the game. In the original matching workflow this check has to pass
before a pull request is merged:

1. It finds the translation units your change can affect: the files you changed, every unit that includes them, and
   every unit whose entry in `build/units.json` changed.
2. It builds each of those units twice, from `main` and with your change, with the Microsoft compilers the game was
   built with.
3. Every function has to come out identical, at its original address: the same code bytes, and every call and data
   reference resolving to the same original address through `build/units.json`, exception-handling code included.
   A function that moved to another unit is compared with what it compiled to in its old unit. The check compares
   compiled output against its base revision, not directly against the original executable.

What to expect:

- **Passes:** renaming functions, parameters, variables, types and fields; adding or improving comments;
  reformatting; restructuring headers and types; moving functions between units (see "Changing the build recipe"). A
  change only to comments, spacing or blank lines passes without a build.
- **Fails:** anything that changes what a function compiles to. The check lists the functions that differ by
  address; see what differs with your own copy of the game:
  `python3 tools/build_and_match.py --image <your FalloutNV.exe> --only <unit>`.
- **Needs a maintainer:** changes outside `src/`, `include/`, `build/units.json` and Markdown files (the tools, the
  workflow), and changes to `build/units.json` beyond what "Changing the build recipe" allows. The check fails on
  these and nobody can merge them, so open an issue instead. Changes to the tools, the workflow and `LICENSE` are made
  by the repository owner; tool changes are verified against the game.

### Review and merging

Upstream's documented original-toolchain merge rules require a passing check and two reviewer approvals:

- Nobody can skip the check, the repository owner included.
- Two approvals are needed. An approval is dropped when new commits arrive, and the last push has to be approved by
  someone other than the person who made it.
- The pull request has to be up to date with `main`. If `main` moves first, use "Update branch" and the check runs
  again on the combined code.

Upstream also documents a full comparison against the original executable after changes to its `main`.
That separate comparison can establish original byte matching, which the relative pull-request check alone cannot.
This is not a claim that the current native-port fork has passed a new full comparison.

### Renaming a function

`build/units.json` lists every function by its original address and its decorated (mangled) name. When you rename a
function, put its new decorated name at the same address, in every unit that lists it; otherwise the check reports
the old name as unbound. Adding a declaration or a string literal can renumber the compiler's string labels
(`$SG...`) that `build/units.json` names; the check says so when that is the cause.

A unit may also bind a name to an address it refers to, for example a global or a vtable that the code used to write
as a number: the check builds the unit again and the bytes at every function's address have to stay the same.
Exception-handling code resolves names through the whole of `build/units.json`, so when a pull request changes any
names there, the check also rebuilds every unit with exception-handling code. That adds a few minutes.

### Marking where a name comes from

A pull request that gives functions, globals, classes or fields new names from outside sources must say, at each
renamed definition, where the name came from. Then any group of names can be found and taken out again with a search,
for example if a source turns out to be one the project should not use.

Put the marker on the line before the definition (or at the end of its line), with the source tag and the original
address:

```cpp
// src: EXE 0x00a7b610
NiRTTI::NiRTTI(const char* name, const NiRTTI* baseRTTI)

// src: COMMUNITY 0x00401000
void* FormHeap_Allocate(unsigned int size)

// src: XBOX_PDB 0x00401020
MemoryManager* MemoryManager_GetSingleton()
```

| Tag | Where the name comes from |
|---|---|
| `EXE` | The game's own executable: RTTI type names, constructor and destructor pairs found through RTTI, the console and script command tables, strings that name the function |
| `HAVOK_LIB` | A byte-identical function in the Havok 7.1.0 libraries |
| `GAMEBRYO_LIB` | A byte-identical function in the Gamebryo 2.6 libraries |
| `CRT_LIB` | A byte-identical function in the Visual C++ 2008 runtime or zlib 1.2.1 |
| `COMMUNITY` | Community projects such as xNVSE and JIP LN (names only, never their code) |
| `XBOX_PDB` | Debug symbols from an Xbox 360 development build |
| `XBOX_RETAIL_PDB`, `XBOX_DEBUG_PDB` | The program databases of two Xbox 360 development builds (the retail build of Aug 22, 2010 and a debug build of Aug 15, 2010), linked to the PC address as [PDB_NAMES.md](PDB_NAMES.md) describes |
| `GAMEBRYO_SRC`, `HAVOK_SRC`, `HAVOK_PDB` | Gamebryo or Havok source code or symbols (names and layouts only, never copied code) |
| `GUESS` | No source has a name: a best guess from what the code does (its strings, the functions it calls and that call it, the fields it uses). Treat it as a description, not the original name |

A name you choose yourself from what the code does is marked `GUESS`, so readers can tell it from a sourced name and replace it when a real one turns up:

```cpp
// src: GUESS 0x00c4a2f0 (confidence: medium)
void TESObjectREFR_ClearAnimationData(TESObjectREFR* ref)
```

Every `GUESS` marker rates how likely the name is to be right:

| Confidence | Meaning |
|---|---|
| `high` | The code makes it unambiguous: a string names it, or its callers and callees leave one reading |
| `medium` | What the code does is clear; why it does it is inferred |
| `low` | Only the shape is known (for example a loop over entries, or a getter for a global); the name is a neutral label, often ending in the address |

Search for one level with, for example, `grep -rn "GUESS .*confidence: low"`. Raise or lower the rating when you learn more.

Renaming a `GUESS` name to a sourced one replaces the marker; renaming it to a better guess keeps `GUESS`.

Use one tag per name: the most reliable source that gives it, in the order of the table. Never copy code from any of
these sources.

To take a group of names out again, search for its tag (for example `grep -rn "// src: XBOX_PDB"`), give each listed
address back its placeholder name (`FUN_<address>`, `DAT_<address>`) in the source and in `build/units.json`, and
delete the marker. As with any rename, the check has to stay byte-identical.
### Changing the build recipe

Besides names, a pull request may change how `build/units.json` builds the functions, because the check builds both
sides and compares every function at its address:

- add, remove or reorder units, and move functions from one unit to another;
- change a unit's compiler (`sp1`, `rtm` or `vc8`) or its compiler options, using only the options `main` already
  uses (listed in `FLAGS` in `tools/compare_builds.py`);
- a new unit's source is a `.c` or `.cpp` file in `src/` (or `third_party/`).

What has to stay: every function's address and size, each unit's `eh_tails` and `literal_symbols`, and `totals`
(apart from `units`, which is the number of units). A function that uses exception-handling code, itself or through
one of its `fold_aliases`, stays in the unit that lists its EH tails. A unit lists each address once, and a function's `fold_aliases` must compile to exactly the
same code as the function. A unit is identified by its source; when two units build the same source, by their order
among those. The tree may only hold regular files (no symlinks).

Exception-handling code is the one part the check cannot always follow: the game places it by its EH tables, not in
the order the compiler writes it. When a change reorders or reshapes it, the check reports "its EH tails". If the
full build against the game still matches, the owner builds the change against the game and adds its EH code to
`tools/verified_eh.json` in a pull request of their own; the check then accepts it.

### Never include any part of the game

No executable, no bytes copied from it, no object files built from this code, no game data. A pull request that
contains any of it is closed.

### Running the check yourself

With the compilers set up (see "What you need"), commit your change, then compare it with `main`:

    git fetch origin
    git worktree add --detach ../fnv-main origin/main      # main, to compare against
    git worktree add --detach ../fnv-scratch HEAD          # a scratch checkout the check builds in
    python3 tools/compare_builds.py plan ../fnv-main . --out ../plan.json --max-shards 1
    python3 tools/compare_builds.py shard ../fnv-scratch "$(git rev-parse origin/main)" "$(git rev-parse HEAD)" \
        --plan ../plan.json --shard 0 --out ../result.json
    python3 tools/compare_builds.py report --plan ../plan.json ../result.json

When `plan` reports no units to build, skip `shard` and run `report` without `../result.json`.

## Status

**Historical upstream byte-matching report** ([upstream checkpoint 3cbfabe4](https://github.com/momusdigital/fnv_decomp/blob/3cbfabe4/README.md#status)):

- Functions in scope: 70,611 of 70,611 match byte for byte.
- Bytes in scope: 11,537,067 of 11,537,067.

"In scope" leaves out code the compiler and linker generate on their own (runtime stubs, thunks, padding) and a small
list of entries in the executable that are not functions.

These figures are upstream's report for the original-toolchain workflow,
not a fresh verification of this fork's current main branch.

**Measured native Windows snapshot** ([c04de3b4](https://github.com/wowjinxy/fnv_decomp/commit/c04de3b4c9c8b6da9132857a3127b0672c9e1014)):

- Win32 (x86): 2,989 units compiled; 122,876 unresolved names and 595 duplicate names.
- x64: 2,989 units compiled; 122,960 unresolved names and 595 duplicate names.

Both strict links failed (LNK1120); neither produced a game executable. These
are measured linker diagnostics, not gameplay or runtime qualification. See
the [Portboard](https://wowjinxy.github.io/fnv_decomp/) for the current
snapshots and branch workstreams.

## What this is, and what it is not

- It is a reference for the game's behavior, and an in-progress native Windows port based on the decompiled source.
- The original-toolchain build produces object files for comparison. The modern native build targets a game
  executable, but does not yet link or boot.
- It does not contain, and will not accept, tools or instructions for getting around the game's copy protection.
- It does not contain any part of the game's executable or data files. Addresses, function sizes and a few SHA-256
  fingerprints are the only facts about the executable in this repository.

## Names and comments

In the upstream byte-matching work, the function comments were written by machine: Qwen 27B proposed them from the matched code, and Codex Luna and
Claude Sonnet reviewed them. The text is kept as reviewed. Many function, parameter and variable names were proposed by
machine as well. Upstream reports that these changes were rebuilt and compared without changing compiled output. The comments describe
what the code appears to do and can be wrong; the machine code is the authority. Corrections are welcome.

## What you need

1. **The game.** A legally owned copy of FNV for PC, version 1.4.0.525 (on Steam, app 22380, base game
   or Ultimate Edition).
2. **The plain executable of that version, from your own copy.** The comparison reads the original machine code. The
   Steam file as installed does not work: its code is encrypted on disk. This repository does not supply the
   executable, any part of it, or any way to produce it. Never share yours.
3. **Python 3.10 or newer.**
4. **Microsoft's compilers**, from Microsoft's own downloads (none are included here):
   - Visual C++ 2008 Express Edition with SP1 (cl 15.00.30729.01): almost every unit.
   - Visual C++ 2008 Express Edition, original release (cl 15.00.21022.08): the units `build/units.json` marks
     `"compiler": "rtm"` (the game itself was built with this one).
   - Visual C++ 2005 SP1 (cl 14.00.50727.762), from the Windows SDK for Windows Vista (February 2007 Update): the
     units marked `"compiler": "vc8"`.

   On Windows, install them. On Linux and macOS they run under Wine; see "Compilers without Windows" below.

## Build and compare

    export FNV_MSVC9_ROOT=/path/to/msvc9          # folder with VC/ and SDK/ (2008 SP1)
    export FNV_MSVC9_RTM_ROOT=/path/to/msvc9rtm   # 2008 original release
    export FNV_MSVC8_ROOT=/path/to/msvc8          # 2005 SP1
    export FNV_MSVC9_PREFIX=/path/to/wineprefix   # not needed on Windows

    python3 tools/build_and_match.py --image /path/to/your/FalloutNV.exe

The image is checked first against a few fingerprints; nothing runs on any other file. Every unit is then compiled
and every function compared, relocations included. The result is a count of matching functions and bytes, and a list
of anything that does not match. `--only <text>` builds the units whose path contains the text, `--jobs N` sets how
many compile at once, and `--out results.json` writes the per-unit results (addresses and counts only, never bytes of
your executable).

A full run compiles about 3,000 units; expect it to take a while.

## Native Windows builds

Install Visual Studio 2022 with the **Desktop development with C++** workload and a Windows SDK,
plus Python 3.10 or newer. Open `FalloutNV-x64.sln` (the existing filename is retained),
select **Win32** or **x64** in the platform dropdown, then choose a configuration:

- **Build Objects** compiles and checks the selected architecture's objects without linking a game. Use this to
  check edits. Visual Studio's source list is for navigation; the build still uses `build/units.json`.
- **Decomp Link** (Win32 only) runs a diagnostic link with the same objects and native support as Link Game.
  It temporarily supplies only the missing port adapters listed in `tools/x64/fnv_win32_link_stubs.cpp`.
  This is not the original matching build. The stubs stop on execution, and this mode publishes **no EXE**.
  See `out/vs-x86/link/decomp-probe/report.json` for `port_stubs` and the remaining errors, or `link.log` alongside it.
  As real implementations land, remove their stubs. Use **Link Game** to verify genuine fixes without stubs.
- **Link Game** compiles as needed and then attempts to link `FalloutNV-x86.exe` or `FalloutNV-x64.exe`.
  It currently fails on unresolved and multiply defined symbols. The full diagnostics are in
  `out/vs-x86/link/link.log` or `out/vs-x64/link/link.log`;
  nothing from the retail install is substituted for the missing executable.

Solution Explorer mirrors the checkout's `src`, `include`, `tools`, and other folders. After
adding or moving project items, run `py -3 tools/vs_x64_filters.py` to refresh the folder mappings.

The solution keeps its outputs in `out/vs-x86` and `out/vs-x64`. **Rebuild** recompiles from source. **Clean** invalidates
the build result without removing the diagnostic logs. Optionally copy `FalloutNV-x64.local.props.example`
to `FalloutNV-x64.local.props` to set `FnvFfmpegRootWin32` (x86), `FnvFfmpegRoot` (x64),
or `FnvGameRoot` for the debugger's working directory after the game links. The build also
looks under vcpkg for the corresponding `x86-windows` or `x64-windows` shared SDK.
Link Game can reuse a specified `FnvLinkBaselineWin32` or `FnvLinkBaseline` link report
and its exact object overrides for quick diagnosis; omit it to compile current sources. No local
settings file is required for Build Objects.

To run the Visual Studio workflow from the checkout root:

    py -3 tools/vs_x64.py objects --arch x86
    py -3 tools/vs_x64.py objects --arch x64
    py -3 tools/vs_x64.py probe --arch x86
    py -3 tools/vs_x64.py game --arch x86
    py -3 tools/vs_x64.py game --arch x64

To build separately from Visual Studio, run:

    py -3 tools/build_x64.py --arch x86
    py -3 tools/build_x64.py --arch x64

This uses the same manifest and generates a native source overlay under `out/<arch>/sources/`.
It selects the MSVC toolchain, checks the COFF machine type of each object in `out/<arch>/obj/`,
and writes `out/<arch>/report.json` and per-unit failure logs. The default remains x64.
Use `--only <path fragment>` for a smaller build, `--jobs N` to set concurrency, or `--syntax-only` to skip
object generation. No original executable or game assets are required.

After both full object builds, check the numeric startup initializers with:

    py -3 -B tools/test_crt_initializers.py --x86 out/x86 --x64 out/x64

This links the numeric game objects into two small programs. Each checks the
exact bits of 4,001 values on entry to `main`. The script separately checks
the compiled references for 6,925 animation callbacks, their 21 registration
functions, and the `NiFloatData` factory. These reference checks do not run
all the animation callbacks or the game's startup sequence.

To check the native NiMain startup tables, run:

    py -3 -B tools/test_nimain_tables.py --x86 out/x86 --x64 out/x64

This checks that the startup object references the actual initializers and
runs those initializers twice in each architecture's test executable. It checks
512 sine/cosine pairs, 14 attribute mappings, and 9 shader object mappings.

Run the native scene regression on both Windows targets with:

    py -3 -B tools/test_tile_lookup.py

It checks the source headers under both four- and eight-byte packing, then builds
separate Win32 and x64 header trees and compares the two programs' output.
The tests cover Tile lookup and release, loading-menu visibility and ID bounds,
sky teardown, and weather sound records. CELL tests exercise scene slot ownership,
shared exterior portals, failed construction, nested markers, negative cell keys,
rotated bounds, and viewing planes. They check that interior cells select their
own physics world, exterior cells select the shared world, and a cell releases
its collision mesh before its world. Collision fixtures check RTTI identity,
native-width property pointers, signed owner offsets and the second contact's
position and normal with a non-unit conversion factor. The tests use native scene
nodes and the allocator, with fixture references, callbacks and test audio handles.
They do not run the physics engine, render a cell, play audio, or boot the game.

The same test exercises the native combat manager's four maps, including
distinct actor keys with identical low 32 bits on x64, the original PC
target-mask shifts, paused time, and expiration within a single hash chain.
Reset and shutdown must detach five scene nodes without leaking a reference.
The fixture supplies the clock, group callbacks and immediate scene dispatch;
it does not exercise live AI, the threaded queue or save files.

After building the native objects for both targets, check action registration
and goal activation against a local unpacked PC executable (read only):

    py -3 -B tools/test_combat_actions.py --x86 out/x86 --x64 out/x64 --exe "path\to\FalloutNV_backup.exe.unpacked.exe"

The test checks all 135 virtual slots in the compiled game objects. It then
builds a separate executable per target from the generated factory, constructors
and registry, excluding the gameplay overrides. It compares all 27 names, costs
and flags to the PC table and checks list membership, ordering, and allocation
balance across repeated initialization and shutdown. The same test links the
two native goal objects, checks all 16 factory results against the PC switch,
and exercises activation, including mask and variable conditions. It does
not run derived action methods, a live planner or the game.

Run the Main task queue and control-binding regression on both targets with:

    py -3 -B tools/test_task_queue.py

This uses the native FIFO, Windows counting semaphores, allocator, selected
task producers and a recording callback in place of game dispatch. It checks
pointer-sized task slots, fixed-width IDs, producer completion, work submitted
during dispatch, immediate execution and shutdown. The same executables check
the 28 control mappings against a private temporary INI. This does not acquire
input devices, read player preferences or start the game.

Run the native Windows input regression on both targets with:

    py -3 -B tools/test_controls.py

This drives the shared polling, focus reset, mouse replacement, action queries
and rebinding code with simulated DirectInput and XInput packets. It checks
setup failures, device ownership, independent frame histories, controller and
keyboard selection, button transitions and per-device binding resets. A mixed
menu list checks sorted insertion, tile lookup, and the order of display,
callback and dirty-flag updates when restoring defaults. That test uses small
stand-ins for the UI objects. A second executable uses the native Start Menu
option types to exercise modes, toggle labels, sliders, callbacks and repeated
construction and cleanup. A negative compile check supplies too few labels.
These tests don't acquire hardware, load the menu XML or verify in-game input.

Run the native Windows worker and actor-message tests on both targets with:

    py -3 -B tools/test_ai_workers.py

This builds two temporary executables and compares their results. It exercises
the frame workers in combined and split mode, stage and rendering waits, worker
startup failure, and cleanup of per-thread Havok scratch storage. It also tests
the recursive world-update lock, three workers returning messages to the same
4,096-node pool, actor batch and render dispatch, and two media command workers.
It also checks actor range growth, removal by pointer, update cursors, and
the 50-slot nearby-actor cache including eviction, sorting and clearing.
The same comparison covers the six-worker tasklet pool, group reuse, yielding,
path pause/resume and cancellation, frame-thread ray handoff, and obstacle task
lifetime. A job can report completion before returning: cleanup waits for the
worker to return before releasing that job. File preparation, frame callbacks,
media playback, path searches and obstacle work use controlled test inputs.
These checks do not run game startup, live mesh rebuilding, actor simulation
or audio playback.

After generating each target's sources, check native TES pointer arrays, pooled
nodes, world cell maps and grid movement without game data. This also tests
player start selection (markers, return doors and fallback positions), surface
height limits, signed LAND deltas, alternating triangles, shared block edges,
vertex snapping, swapped texture IDs, and malformed paint layers.
The tests also check interior and exterior buffer membership, promotion, eviction,
queued cell ordering, save-map collisions and independent load/defer flags.
These tests use the generated grid and placement code, not live scene or
physics objects.

    py -3 tools/link_x64.py --arch x86 --build out/x86 --tes-storage-smoke --out out/x86-tes-storage
    py -3 tools/link_x64.py --arch x64 --build out/x64 --tes-storage-smoke --out out/x64-tes-storage

The storage test also checks the loaded terrain grid at negative cell boundaries
and exercises the physics queues with test objects. It verifies nested batches,
the shared per-frame limit, tail-first submission, constraint eligibility and
reference release. A successful queue test does not verify submission to a live
Havok world.
The same test covers two-radius reference searches, grid traversal order,
the first empty ring, the persistent cell and a visitor stopping early.

After both full object builds, run the default-record checks with:

    py -3 -B tools/test_form_defaults.py --x86 out/x86 --x64 out/x64

The script checks compiled `GenerateDefaultObjects` references against the
game's list and data-handler objects. It then builds small programs from the
staged list methods and native helpers. They check pointer-width insertion,
duplicate handling, default-world promotion, and the 32 written and six
untouched words in the image-space defaults. This does not run the complete
default-object factory or load a master file.

The overlay adapts legacy compiler syntax, allocators, assembly helpers, and library internals.
The build generates files outside the source directories. A native executable still requires
definitions for the original address-based externals and verification of object layouts,
serialization, and runtime behavior on both targets.

To compare the native animation cache and world-loading workers on Win32 and x64:

    py -3 tools/test_player_animations.py --game "<game path>"

Omit `--game` to run only the temporary directory fixtures. With a game path,
the test also reads `Data/Fallout - Meshes.bsa` and checks a loose-file override
and a new animation in a temporary directory. The test compares the ordered
filename hashes and worker results between architectures. The real file queue
reads loose bytes and, with `--game`, the header of an archived keyframe file.
It also exercises priority, shared parents, cloning and main-thread completion,
including cancellation after a failed read. The grid tests use test jobs with
the production request table. Water tests cover the cell and world defaults,
negative coordinates, edge masks and the one-time generation decision.

These checks do not decode the keyframe, play an animation, create a player,
load a rendered landscape, or boot the game. The native exterior task reads
LAND vertices and height ranges on the CPU. The CELL loader builds a scene tree,
indexes room and multibound markers and calculates the four terrain bounds.
The full link still needs cell physics initialization, the underlying Havok
world operations, terrain mesh attachment and border rendering. The scene tests
do not run those parts of the loader.

To try a strict executable link and record the remaining blockers:

    py -3 tools/link_x64.py --arch x86 --ffmpeg C:/vcpkg/installed/x86-windows
    py -3 tools/link_x64.py --arch x64 --ffmpeg C:/vcpkg/installed/x64-windows

The linker uses the native `WinMain` and the Windows SDK libraries. It writes the raw diagnostics
to `out/<arch>-link/link.log` and the distinct unresolved and duplicate symbols to
`out/<arch>-link/report.json`. `out/<arch>-link/startup-symbols.json` lists candidate definitions for
unresolved startup calls based on the x86 recipe. A shared address is a clue, not proof of x64 ABI
compatibility. Those calls need typed connections to real implementations before the link can succeed.
Native third-party libraries can be added with `--lib <path>` once their interfaces are ported.
The manifest lists some translation units more than once for the x86 comparisons. The native
link omits those repeats only when the native recipe and COFF contents agree (excluding
timestamp and compiler debug/checksum data). The report records the omitted unit indices;
it still diagnoses conflicting definitions.

`--startup-baseline path/to/startup-symbols.json` compares the original startup candidate names
against the entire unresolved set for the current link. The comparison file is name-level accounting;
it does not imply that every dependency of a newly connected function has linked.
`startup-symbols.json` only counts diagnostics where LINK identifies a tracked startup function
as the caller. LNK2001 can omit the caller; an empty list is not a successful startup link.
References named in diagnostics for renderer initialization and native startup adapters are listed in
`startup-adapter-symbols.json` under the selected link output directory. Use different `--out`
directories to build or link concurrently; do not rebuild objects while LINK is reading them.
Pass `--override <partial-build/report.json>` to relink selected rebuilt objects against an
existing full build. Multiple overrides are applied in order. If a full build needed
`build_x64.py --retry-failed`, pass its successful `retry.json` as an override for those units.
For a partial rebuild with errors, pass its `report.json` before its `retry.json`;
the linker never falls back to a stale object when an overriding build fails.
Add `--frontier-depth 6` to record the first six layers of COFF references from
`_WinMain@16` (Win32) or `WinMain` (x64) in
`startup-frontier.json`. This is a static trace, not runtime order: it stops at multiple
definitions and does not follow virtual calls or traverse SDK libraries.

The native TES4 metadata reader keeps the on-disk record sizes fixed while
`TESFile` uses native pointers for the in-memory master lists and dependency index.
To check the same reader and file stream against an installed copy's stock
`FalloutNV.esm`, `DeadMoney.esm`, and `LonesomeRoad.esm`:

    py -3 tools/link_x64.py --arch x86 --build out/x86 --tes-metadata-smoke "<game path>/Data" --out out/x86-tes-metadata-smoke
    py -3 tools/link_x64.py --arch x64 --build out/x64 --tes-metadata-smoke "<game path>/Data" --out out/x64-tes-metadata-smoke

The native startup scan calls the form factory and indexes editor IDs. In-memory
world and cell tables use typed pointers; serialized file offsets and form IDs
remain 32-bit. The CELL loader decodes coordinates and interior lighting into
native fields. Placed references distinguish the live parent cell from their
persistent save cell. Exterior blocks and temporary cell groups in masters are
still deferred to the streaming path.

This read-only check verifies headers, dependency names, sample plain and
compressed records, and CELL data selected by the startup group policy. It also
checks six- and eight-byte IDLE data and pairs of 32-bit parent and previous
form IDs. The deferred-cell scan looks up a sample in each master by both ID
and world coordinates. It walks temporary records from each CELL and directly
from type-9 groups, comparing counts and sums of file offsets. Additional
fixtures cover ignored records, remapped group labels and invalid lengths.
The test uses the reader, not the game's object construction callbacks.
A separate scan expands each valid LAND into four 17-by-17 blocks. It compares
vertex elevations with the 33-by-33 height field, checks unit normals and
paint layers, and verifies independent counts and sums for heights, colors,
texture IDs and weighted vertex indices. The stock base master has one invalid compressed record
(`00150FC0`); the check expects those exact bytes to be rejected, not loaded.
The checks do not exercise the full form factory, render terrain, load a world,
or boot the game.

The PC system-utility startup now initializes its own native state and registers
the event and idle callbacks through typed owners. The loading menu and its
background worker are separate from that singleton. Steam initialization,
frame dispatch, and teardown use the versioned flat Steamworks interfaces. The
port looks for a compatible Valve AMD64 `steam_api64.dll` beside the executable;
it does not ship the DLL, write an App ID, or change Steam Cloud settings.
`py -3 tools/link_x64.py --steam-lifecycle-smoke --out out/x64-steam-lifecycle`
checks failure handling, callback decoding, and restart against isolated API
fixtures. This does not test a live Steam session or boot the game.
With the latest native object overrides, add
`--system-utility-smoke <native-build-directory>` to the same link command to
exercise the production utility, its separate callbacks and owned strings,
and teardown/reinitialization. This mode also runs without a Steam DLL.

The native intro path reads `sIntroSequence` and `iIntroSequencePriority` from
the game INI and opens comma-separated Bink 1 files under `Data\Video`. It
uses the game's Direct3D 9 device, not the retail x86 Bink DLL or an external
player. The decoder uses an AMD64 shared FFmpeg SDK (`--ffmpeg <prefix>` with
`include`, `lib`, and `bin` directories). The full link report records the
required runtime DLL paths; neither the SDK nor stock movies are bundled.

    py -3 tools/link_x64.py --ffmpeg C:/vcpkg/installed/x64-windows --movie-smoke "E:/SteamLibrary/steamapps/common/Fallout New Vegas/Data/Video/FNVIntro.bik" --out out/x64-movie-smoke

This test opens the input file read-only, with a hidden native
device and isolated decoder DLLs. It checks decoded picture and PCM, reads
back the scaled picture and borders, and exercises interruption, a restart, and
device reset on both owner-thread and worker playback. It does not play audio
through the desktop or test the integrated game boot. Legacy script and quest
movie callers are not yet migrated.

`py -3 tools/link_x64.py --zlib-smoke --out out/x64-zlib-smoke` links and runs a 4 KiB round-trip
using the same zlib objects as the main build. It exercises compression and the patched decompressor
without requiring game assets or claiming game startup.

Test the rendering helpers on each Windows target without a full object build:

```powershell
py -3 tools/link_x64.py --arch x86 --d3d9-smoke --out out/x86-d3d9-smoke
py -3 tools/link_x64.py --arch x64 --d3d9-smoke --out out/x64-d3d9-smoke
```

Each executable tests D3D9 and D3D9Ex on a hidden window. It reads pixels back from
the back buffer, an offscreen texture and six independently colored cube faces. It
also exercises occlusion queries, repeated query cleanup and device notifications.
A separate ownership test uses counted references to verify texture return, reuse
and expiration without a device. These are component checks, not a game launch.

After generating both native builds, test the Gamebryo target and buffer-data classes:

```powershell
py -3 tools/link_x64.py --arch x86 --renderer-targets-smoke --build out/x86 --out out/x86-renderer-targets-smoke
py -3 tools/link_x64.py --arch x64 --renderer-targets-smoke --build out/x64 --out out/x64-renderer-targets-smoke
```

The test uses an isolated allocator. It attaches real 2D and cube surfaces to Gamebryo buffers
and verifies that an incomplete cube update leaves the previous bindings intact.
It binds and recreates the actual D3D9 and D3D9Ex implicit surfaces, with and without depth,
and checks that all Gamebryo references are released. It also reads back the bytes uploaded
by the native index manager and checks quad and line generation, cache reuse, and cleanup
across a real reset of an isolated test device. On both device types it checks the startup
texture format tables against the driver, tests Gamebryo pixel storage and white defaults,
and reads back the black/white clipper image drawn with the native vertex and index
buffers. The vertex tests cover append and wrap, stale slices, and allocation after
reset. It also reads the startup camera matrices and viewport back from the device.
This is a component test; it does not initialize the full game renderer or
reset a running game device.

`py -3 tools/link_x64.py --shader-startup-smoke "<Fallout New Vegas>/Data/Shaders" --build out/x64 --out out/x64-shader-smoke`
reads the installed retail shader packages and tests the native render-state cache,
including reset, on hidden D3D9 and D3D9Ex devices. It compiles the stock `ISCOPY`
programs through the same AMD64 program-factory object as the game build, closes the
package and factory, and rebuilds the wrappers from their own bytecode. It also checks
constant uploads and reads back a texture copied by those programs. It does not start
the game or exercise the full material pipeline.

`py -3 tools/link_x64.py --profile-smoke --out out/x64-profile-smoke` tests the startup
profile directory and INI selection with disposable fixture paths. It exercises Documents
and install-local modes and checks that a second pass does not overwrite an existing INI.

Check the native settings object against temporary INIs on each target:

    py -3 tools/link_x64.py --arch x86 --settings-smoke --build out/x86 --out out/x86-settings-smoke
    py -3 tools/link_x64.py --arch x64 --settings-smoke --build out/x64 --out out/x64-settings-smoke

The test verifies typed defaults, the `bBackgroundNavmeshUpdate` override in
`[Pathfinding]`, repeated loads and saving only the preference collection.
It verifies registry identities and defaults for 1,786 floats, 350 integers,
and 1,602 strings, including the 285 labels in sparse input and UI tables.
Action lookup compares native pointers before trying the current display text.
The test also checks the separate INI settings `iRadioUpdateInterval:Audio`
and `bBlockMessageBoxes:MESSAGES`. A master or plugin can override a live
game setting without changing the original constants used by other code.

After a native Win32 build, test the handoff from settings to the world constructor:

    py -3 -B tools/test_world_settings.py --build out/x86

This isolated check compiles selected startup and fade routines from the build's
generated sources and links its settings objects. It checks distinct overrides,
the eleven fade slots, the grid high-water mark, smart-pointer ownership,
Havok simulation mode selection and the diagnostic path prefix.
It uses a test destructor for the area bound, not the game's physics factory.
It does not start the game or change installed preferences.

Add `--settings-master "<Fallout New Vegas>/Data/FalloutNV.esm"` to either
settings test to read the stock PC master without writing to it. The probe
checks all 648 records in its first GMST group: 452 registered floats,
60 integers and 129 strings, plus six unregistered floats and one unregistered
string. It also reads the six clock globals (GLOB IDs 0x35-0x3A), checks
the starting date and time, and advances a private copy over midnight.
The same clock tests run without the master using fixture values, covering
the twelve month boundaries, the AI date cache and an incomplete form set.
These tests exercise bounded record reads and native clock logic, not full
game startup, the in-game form index, or a complete plugin load order.
To verify the checked-in tables and original addresses independently:

    py -3 -B tools/check_game_floats.py "<unpacked PC executable>"
    py -3 -B tools/check_game_values.py "<unpacked PC executable>"

Normal builds do not read the retail executable.

`py -3 tools/link_x64.py --file-finder-smoke --out out/x64-file-finder-smoke` checks
loose-file lookup and plugin archive discovery with temporary directories. Add
`--archive-discovery-data "<Fallout New Vegas>/Data"` to check the official add-on archive
names without opening or modifying them. The native startup overlay keeps the early INI
mounts, loads `Update.bsa` during `BuildFileList`, and searches for `Data\<plugin stem>*.bsa`
from `TESDataHandler::CompileFiles` for compiled plugins that declare masters. Discovery
tests do not run either engine mount path. `--bsa-hash-smoke` checks
the PC archive hash and lookup routines; pass `--bsa <path>` one or more times to compare
them against installed v104 archive indexes without writing to those files or reading asset
payloads. `--scene-projection-smoke` verifies world and menu camera projection;
`--string-table-smoke --build out/x64` verifies the native fixed-string hash, handle sharing and
cleanup using an isolated test allocator. `--memory-file-smoke --build out/x64` tests the
native shutdown file's read, write, seek, and close against a temporary file. These component
checks do not start the game.

The native Bethesda allocator owns the retail small-block pools, main and file arenas, and
the permanent bump heap. The router uses the same TLS context as the startup guard and
tracks allocation starts and aligned pointers at the target's native width. The game and
allocator smoke link `tools/x64/fnv_native_global_new.cpp` once for ordinary scalar and
array allocation and deletion. Keep class-specific allocators, placement new and Havok's
router separate. `NiMemObject` and the native archive code share the engine allocator.
Use the generated headers for each target to test the actual
allocator and nested contexts, including the temporary player-start context:

```powershell
py -3 tools/link_x64.py --arch x86 --allocator-smoke --build out/x86 --out out/x86-allocator-smoke
py -3 tools/link_x64.py --arch x64 --allocator-smoke --build out/x64 --out out/x64-allocator-smoke
```

If your object set predates the shared global operators, first rebuild all game units:
old translation units can still define their own global operators. For subsequent
incremental changes to the allocator overlay, use `tools/build_x64.py --native-allocator-units`.
That selector can be combined with `--archive-stream-units` for a single link override.
The old engine's low-memory eviction stages and several reconstructed allocator views
are not yet native. The route uses a tracked system fallback if its game heaps run out;
the smoke tests are not evidence that the full engine can boot.

Add `--native-havok-units` when refreshing the x64 objects to rebuild the typed
Havok memory callers. The allocator smoke also exercises the production Bethesda
allocator, router TLS, and per-thread monitor stream, including buffer ownership
and teardown. The native memory system supplies the main router's 0x60000-byte
scratch, routes worker allocations to the Bethesda heap, and releases tasklet
stacks at thread exit. The smoke checks all 32 router slots, external and owned
stacks, and concurrent worker attach/detach. The base-system path also initializes
the native filesystem, error handler, reference lock, clock, and phantom-type
registry. Native singleton support also includes the class-name, type-info, and
vtable registries, visual-debugger process registry, trace stream, user-shape
builder callback tables, and retail default rejection of legacy packfiles.
The smoke checks deferred registration, rollback, base-object metadata and
finish/cleanup, typed process and shape callbacks, string ownership, and restart.
Its small test catalog is not the game catalog. Game startup still needs the full
405-class and 352-type retail reflection lists, native process constructors,
version patch manager, and debug display. The free-list cache, solver reserve,
and physics world are not ready.

`tools/build_x64.py --native-sdm-units` refreshes the Gamebryo system startup and
shutdown callers; combine it with the allocator and archive selectors when reusing older
objects. Run `py -3 tools/link_x64.py --native-sdm-smoke out/x64` to check the allocator
interface, processor/timer description, root and library callback order, and a native
serialized I/O thread. The archive-stream smoke also starts and joins that worker and uses
it for loose and archived reads. The SDM smoke uses its own registration callbacks; it
does not run the game's scene, animation, collision, or renderer loader callbacks.

To update an existing strict link after changing the stream code, build the native archive
units and their matching inline copies with:

    py -3 tools/build_x64.py --arch x86 --archive-stream-units --native-allocator-units --native-sdm-units --native-nistream-units --out out/x86-archive-stream
    py -3 tools/build_x64.py --arch x64 --archive-stream-units --native-allocator-units --native-sdm-units --native-nistream-units --out out/x64-archive-stream

Pass its report after earlier `--override` reports. To run the archive smoke with the same
native I/O, game allocator, and manifest zlib objects:

    py -3 tools/link_x64.py --arch x86 --build out/x86 --archive-stream-smoke out/x86-archive-stream --out out/x86-archive-smoke
    py -3 tools/link_x64.py --arch x64 --build out/x64 --archive-stream-smoke out/x64-archive-stream --out out/x64-archive-smoke

Add `--archive-stream-game "<Fallout New Vegas>"` to mount the 21 official archives read-only
and verify index lookup, `Update.bsa` precedence, and native stream reads. On x64, with
`--archive-stream-reference "<FNV64 checkout>"` (Release libraries in that checkout's
`out/Release`), the test also compares the payload lengths and fingerprints of four stock
assets, the NIF class names and block type indices, and the `BSFadeNode` root's name,
flags, transform, controller, collision, and child indices from `walllong.nif` in
`Update.bsa`. The test also checks that mesh's block sizes and fixed strings, then
creates and round-trips its original `BSXFlags` and `NiStringExtraData` blocks. Fixtures cover
both compression flags, embedded filenames, corruption, seeks, archive ownership after
unmount, and missing or skippable NIF classes. The native registry uses typed
`NiObject*` factories and shared alias lookup for NiStream and BSStream. Its normal
whole-stream path round-trips a linked graph in both byte orders, checks block boundaries,
and exercises the native `NiNode`/`BSFadeNode` factories, transforms, and parent/child
ownership. Synthetic BSStream blocks check explicit name bindings, parent/child
link pairs, reload and cleanup, and rejection of malformed records. Extra-data
cases include bounds, weight arrays, furniture headings, and decal vectors.
The array fixtures also exercise binary, float, integer, string, switch-string,
color, vector, and legacy vertex-weight data. Checks cover byte round trips,
deep copies and invalid lengths. Shader tests use the loaded float arrays to
check 3x3 row padding, 4x4 values, short inputs and separate vertex/pixel cache
lookups. They do not draw a frame.
Animation fixtures register the linear, Bezier, TCB, step and Euler callbacks
and exercise key loading, copying, insertion, interpolation and cleanup. The
serialized data stays the same on both targets while the Euler tracks use
native-width pointers in memory. A separate `NiFloatData` stream test checks
empty and populated objects in both byte orders and rejects invalid modes and
truncated keys. These tests do not play an animation in-game.
The stock mesh's full load still stops at its first unported class,
`bhkPackedNiTriStripsShape`. Its `hkPackedNiTriStripsData` payload (12 triangles, 24
vertices, one collision subpart) round-trips byte for byte using the production factory.
The native collision-data reader supports uncompressed New Vegas payloads; constructing
the Havok shape, running physics, and loading compressed or older variants remain unported.
Renderer traversal, grouped geometry saving, background pause, and automatic scene-name collection
are not covered by this smoke. This is not a menu or game boot test.

The [FNV64 diagnostic at `ff1072c`](https://github.com/Apatosaurusss/fnv64/tree/ff1072c7681370e33a9e60172d00a4ea275574c9/x64-port)
is a separate reference for archive payloads, plugin records, NIFs, and save codecs. Its
Release build passed 850 internal checks and its form sweep decoded 585,375 supported
records from ten Steam masters without rejects. We checked the archive discovery behavior
against the retail PC calls before adapting it here. The standalone diagnostic does not
provide Gamebryo stream or live TESForm implementations for this executable.

The [Shavargo native64 comparison](https://github.com/shavargo/fnv_decomp/commit/bcae0200facfeae3144d223a2269d1a512b37a26)
identified two fixes adapted in the Windows overlay: the shader accumulator
allocates its query array by element size, and the file-finder startup wrapper
passes a string pointer to the native file finder. The x86 recipe and source
remain unchanged. The fork's Linux bootstrap is not used.

## Layout

| Path | What it holds |
|---|---|
| `src/` | The game's code and the libraries linked into it, as C++ translation units. |
| `include/` | Shared headers. |
| `third_party/zlib-1.2.1/` | zlib 1.2.1 under its own licence, with the game's changes to `inflate.c`; see `third_party/README.md`. |
| `patches/` | The game's changes to `inflate.c` as a diff against the official zlib file. |
| `build/units.json` | The build recipe: for each unit its source, compiler, flags and the functions it must reproduce. |
| `build/image_check.json` | SHA-256 fingerprints of a few functions, used to recognise the right executable. |
| `tools/` | The compiler wrapper, the COFF/PE comparison, `build_and_match.py` and `compare_builds.py` (the pull request check, see [Contributing](#contributing)). |
| `.github/` | The automatic check on pull requests. |

Some units appear in more than one variant (for example `*_ob1_variant.cpp`): the original was built with different
optimisation settings in different places, and each variant reproduces the functions built with its settings.

## Compilers without Windows

The compilers run under Wine (tested on Ubuntu 24.04 with Wine 9). No installer is needed: unpack the Express ISO
with 7-Zip, cabextract and msitools, and point `FNV_MSVC9_ROOT` at a folder holding `VC/` and `SDK/`:

    ISO=VS2008ExpressWithSP1ENUX1504728.iso; R=$PWD/msvc9
    7z x -y -otc "$ISO" VCExpress
    cabextract -q -d tc/ixp tc/VCExpress/Ixpvc.exe && (cd tc/ixp && msiextract -C ../vcx vs_setup.msi >/dev/null)
    V="tc/vcx/Program Files/Microsoft Visual Studio 9.0"; mkdir -p "$R"
    cp -r "$V/VC:Vc7" "$R/VC"
    for f in mspdb80.dll msobj80.dll mspdbcore.dll mspdbsrv.exe; do find "$V/Common7" -iname "$f" -exec cp {} "$R/VC/bin/" \; ; done
    cabextract -q -d tc/sdkx tc/VCExpress/WCU/WinSDK/WinSDK_Build.exe
    (cd tc/sdkx && msiextract -C ../sdko VistaClientHeadersLibs-x86.msi >/dev/null)
    S="tc/sdko/SOURCEDIR/Program Files/Microsoft SDKs:./Windows:./v6.0A:."; mkdir -p "$R/SDK"
    cp -r "$S/Include" "$R/SDK/Include"; cp -r "$S/Lib" "$R/SDK/Lib"

The original-release ISO (`VS2008ExpressENUX1397868.iso`) unpacks the same way into its own folder; reuse the SP1
`SDK/` folder for it. For Visual C++ 2005 SP1, unpack the `WinSDKCompiler-x86.msi` of the Windows SDK for Windows Vista
(February 2007 Update) and copy its `Bin`, `INCLUDE` and `LIB` folders to `VC/bin`, `VC/include` and `VC/lib`, reuse
the SP1 `SDK/` folder, and put the VC 2005 runtime DLLs next to `cl.exe` as the private assembly it asks for.

## Credits

This was a community effort, coordinated on [fnvdecomp.com](https://fnvdecomp.com). Contributors who chose to be named are listed in
`CREDITS.md` and as co-authors of the first commit.

## Legal

Fallout, Fallout: New Vegas, Bethesda, Bethesda Softworks and
ZeniMax are trademarks or registered trademarks of ZeniMax Media Inc., a Microsoft company, in the U.S. and/or other
countries. The game was developed by Obsidian Entertainment and published by Bethesda Softworks. Steam is a trademark
of Valve Corporation. The libraries linked into the game belong to their owners: Gamebryo (Gamebase Co., Ltd.), Havok
(Microsoft), SpeedTree (Interactive Data Visualization, Inc., part of Unity) and FaceGen (Singular Inversions Inc.);
zlib is by Jean-loup Gailly and Mark Adler. All other trademarks belong to their respective holders. This project is
not affiliated with or endorsed by any of them.

### Licence: CC0 1.0

The contributors dedicate their own work in this repository to the public domain under CC0 1.0 Universal: the
reconstructed source as they wrote it, the names, comments and documentation, the build recipe and the tools. The full
text is in `LICENSE`. Anyone may copy, change and use that work for any purpose, without asking and without credit.
Contributions are accepted on the same terms: by opening a pull request you dedicate your contribution under CC0 1.0.

CC0 covers only what the contributors could give. It grants no rights in FNV, its code, its data or its assets, in the
libraries linked into it, or in any trademark: those stay with their owners. `third_party/` keeps its own licence
(zlib).

### Purpose

This project exists for research, modding and the preservation of the game. It is not a way around buying it: it
contains nothing playable, nothing here works without the game, and it must not be used to play or share the game
without a copy of your own. You need your own legally obtained copy of the game, and you are responsible for following
its licence terms and the law where you live.

### Takedown requests

If you hold rights in this material and want something changed or removed, write to contact@fnvdecomp.com. We will
respond promptly and comply. We will not contest a takedown request from a rights holder.
