# Win32 Portboard

[Public dashboard](https://wowjinxy.github.io/fnv_decomp/) ·
[How to contribute](https://wowjinxy.github.io/fnv_decomp/#tasks) ·
[GitHub Issues](https://github.com/wowjinxy/fnv_decomp/issues)

Public claims are GitHub issues, independent from the local advisory queue.
Check existing issues first. The claim link opens a prefilled draft; submit
it to announce your work. Include the issue number in your pull request.
Local agents should also check open issues to avoid duplicate work.

To refresh the **published snapshot**, run
`py -3 -B tools/portboard/export_site.py` after the local refresh and export
described below. Review the generated folder under `out/portboard`. Its
only inputs are the public dashboard assets, the tracked checkpoint, and
selected fields from the corresponding local index. Publish just the eight
exported files (including .nojekyll) in a new commit on the existing
`gh-pages` branch, replacing its prior versioned files. Never publish the
parent directory, cache, working tree or local queue. Verify the deployed
checkpoint, symbol search and issue links before sharing.

Run **Open Win32 Dashboard.cmd** from the repository root, or from PowerShell:

```powershell
py -3 -B tools/portboard/board.py serve --open
```

Open [127.0.0.1:8765](http://127.0.0.1:8765/). Python 3.12 and Git are sufficient;
no package installation, game launch, browser plugin, hosted service or retail data.
Use `--port 8766` for another checkout. Ctrl+C stops a foreground server.
Leave the console open while using it. A second launcher invocation reuses the
same running checkout.

The five review categories, file queue, contribution history and seven-day
reservation idea are inspired by [Noah Peterson's dashboard](https://noahbpeterson.github.io/fnv_recomp/)
and [contribution process](https://github.com/NoahBPeterson/fnv_recomp/blob/ceb4948f276538a4b36bf48f0cd62af893025b6c/CONTRIBUTING.md).
This implementation reads our own Git tree, Win32 manifest, COFF objects and
Microsoft linker reports. No upstream source or game assets are imported.

## Which number should I use?

- **Overview:** unresolved and duplicate names in the accepted strict Win32
  link. Startup is a *subset* reached within six steps of WinMain. The
  historical baseline is 126,179 / 617 / 1,494. The chart starts later,
  with the integrated E280 checkpoint. Runtime and D3D9 refer to earlier
  isolated tests documented in [the ledger](../../WIN32_LINK_PROGRESS.md),
  not an automatic assertion about HEAD or proof of boot or gameplay.
- **Libraries:** the Bethesda matrix, Gamebryo base and combined support
  probes have independent dates and input sets. The 8,057 modular baseline
  predates the expanded provider set. Do not add its reduction to the full
  link's. A zero-size log needs separate success evidence. Linked as a
  group does not mean each member links in isolation.
- **Linker queue:** diagnostic mentions are not call counts. A candidate
  requires a mapped alternative at the same PC address and exactly one
  compiled external definition for a single matching alternative among
  scanned inputs. Data also needs matching global type decoration. Other
  alternatives can exist on paper. Verify signature, calling convention,
  type/storage, layout and behavior before changing code. Never generate
  aliases from these leads. File participants come from numbered game
  objects, so support-only diagnostics may lack paths.
- **Source audit:** Readability counts explicit reinterpret/const casts,
  Types counts unknown/padding identifiers, Placement counts @fnv markers
  in staging/unmapped files, Naming counts placeholder identifiers, and
  Integration counts unique diagnostic names per file. These are text
  matches, including comments, not compiler errors. Several files can
  mention one name. The header counts tracked working files at index time;
  trends come from committed blobs, with the global unique unresolved
  series used for Integration. Do not rename padding to game a counter.
- **History:** expand a checkpoint for exact additions/removals and source
  deltas. Credit is by ending Git author for a measured interval, not a
  score per person, PR or agent. Recent commits without an accepted link
  remain unmeasured. An unmeasured HEAD does not inherit a green check.

## Work as a team

Use the browser or CLI. Each task reserves one or more of: repository-relative
source file, hexadecimal PC address and exact linker name. Use the same
owner for subsequent operations. Reserve all relevant keys; selecting a
symbol doesn't automatically reserve every file that references it.

```powershell
py -3 -B tools/portboard/board.py next integration --prefix src/gamebryo2.2 --top 10
py -3 -B tools/portboard/board.py next naming --prefix src/bsaudio --least
py -3 -B tools/portboard/board.py next leads --top 3
py -3 -B tools/portboard/board.py claim --owner scene --file src/gamebryo2.2/corelibs/nimain/nistream.cpp --task "Check stream declarations"
py -3 -B tools/portboard/board.py list
# Replace 12 with the returned task ID.
py -3 -B tools/portboard/board.py renew 12 --owner scene
py -3 -B tools/portboard/board.py done 12 --owner scene
```

Use `release` instead of `done` for abandoned work. Claims expire seven
days after creation or renewal. The queue is in the Git common directory
under `portboard/queue.sqlite3`, shared by **local worktrees only**, never
pushed. These are advisory reservations, not authentication or file locks.
The server binds only to 127.0.0.1. Do not expose it on a network.

## Accept and refresh

1. Run the project's existing builds and tests separately. Compare two
   complete strict reports before accepting a change:

   ```powershell
   py -3 -B tools/portboard/board.py check out/int354m/strict-x86 out/int355m/strict-x86
   ```

   A zero exit means no new missing, duplicate or depth-six names, **not**
   a successful game link. Added names fail even when totals drop. The
   gate rejects stubbed, non-Win32, incomplete or count-incompatible
   inputs; inspect the actual object rosters when changing coverage.
2. Append the accepted row in the existing ledger format
   (`| int356m/strict-x86 (...) | missing | duplicates | startup | ... |`).
   End the commit subject with the matching `(E356)`. Name new
   `intNNNbs` or `intNNNcs` matrix reports and `intNNNrni` or `intNNNv`
   combined reports in the numbered Modular measurements paragraphs. Do
   not select the newest retry by timestamp. For a saved reprobe with an
   empty base log, include `intNNNv: Gamebryo base Win32 image verified`
   in its E-numbered paragraph only after verifying that link and image.
3. The browser polls for a new HEAD or index every 15 seconds. A changed
   accepted checkpoint triggers re-indexing if a local index exists.
   **Refresh** or the CLI handles initial indexing and same-HEAD edits:

   ```powershell
   py -3 -B tools/portboard/board.py refresh
   py -3 -B tools/portboard/board.py export
   py -3 -B tools/portboard/test_board.py -v
   ```

   Use `--bs out/int345bs --ni out/int354rni` to select specific probes,
   or `--no-scan` to omit the COFF pass if the original objects have
   moved. Refresh needs the latest accepted strict report, startup trace,
   link.log, manifest, Git history and both library reports. The COFF pass
   additionally requires link.rsp and its exact local objects. The server
   keeps the previous view if refreshing fails. Do not run simultaneous
   refreshes from the CLI and server.
4. Export from a measured HEAD to update the shareable checkpoint.json;
   review and commit it separately. On a fresh clone the bundled summary
   supports Overview, History, Libraries and local tasks without the
   original build. The searchable index, cache and object paths stay in
   ignored `out/portboard`. The dashboard never starts a build, changes
   source code, or pushes to GitHub.
