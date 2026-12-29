"""Refresh the native Win32 Portboard from a verified incremental full link.

Run after testing and pushing the measured revision. Dry run unless --write
or --publish. The latter also commits and pushes the checked Pages files.
This does not compile, advance x64 or touch the legacy site.
After pushing a tested commit that appends its accepted log hash, run
python tools/refresh_native_board.py SITE DELTA --from-git --publish
in the checkpoint job. Omit --publish to validate without writing.
The log does not in itself prove which sources produced the input objects.
"""
import argparse
import gzip
import hashlib
import html
import json
import re
import subprocess
from datetime import datetime, timezone
from pathlib import Path

from index_provider_families import index_log
from link_x64 import summarize
from x64_frontier import startup_frontier

ROOT = Path(__file__).resolve().parents[1]
REPO = 'https://github.com/wowjinxy/fnv_decomp'
# Strict Win32 recipe: hash the complete response including options, libraries,
# input names and order, ignoring only absolute object directories and EOLs.
RECIPE = '6eb10e27bb9c5b76448eca6841670e14518bc943c4e0e36e4c7ed2f213aebab2'


def require(ok, reason):
    if not ok:
        raise ValueError(reason)


def git(*args, cwd=ROOT):
    return subprocess.check_output(['git', *args], cwd=cwd, encoding='utf8').strip()


def digest(data):
    return hashlib.sha256(data).hexdigest()


def compact(obj):
    return json.dumps(obj, separators=(',', ':'), ensure_ascii=True)


def recipe(folder):
    lines = (folder / 'link.rsp').read_text().splitlines()
    paths = [Path(x[1:-1]) for x in lines if x.lower().endswith('.obj"')]
    normalized = '\n'.join(Path(x[1:-1]).name if x.lower().endswith('.obj"') else x for x in lines)
    require(digest(normalized.encode()) == RECIPE, 'strict Win32 link recipe changed; review before publishing')
    units = json.loads((ROOT / 'build/units.json').read_bytes())['units']
    tracked = set(git('ls-files', '-z').split('\0'))
    sources = {}
    stamp = (folder / 'link.log').stat().st_mtime_ns
    for obj in paths:
        require(obj.is_absolute() and obj.stat().st_mtime_ns <= stamp, 'missing or newer object')
        with obj.open('rb') as stream:
            header = stream.read(8)
            require(header[:2] == b'\x4c\x01' or header == b'\x00\x00\xff\xff\x02\x00\x4c\x01',
                    'non-Win32 object')
        if re.match(r'^\d{4}-', obj.name):
            source = units[int(obj.name[:4]) - 1]['source']
            if (source in tracked and source.startswith(('src/', 'tools/', 'include/'))
                    and re.fullmatch(r'[!-~]{1,512}', source) and not re.search(r'[:\\]', source)
                    and not set(source.split('/')) & {'', '..', '.'}):
                sources[obj.name] = source
    return paths, sources


def project(folder, expected_hash):
    paths, sources = recipe(folder)
    log = folder / 'link.log'
    raw = log.read_bytes()
    require(digest(raw) == expected_hash, 'link log is not the accepted measurement')
    report = summarize(raw.decode('utf8', errors='replace'))
    missing = report['unresolved']
    dup = report['duplicate_definitions']
    diagnostics = report['diagnostics']
    # No duplicate definitions means LINK omits LNK2005 entirely.
    expected = {'LNK2001', 'LNK2019', 'LNK1120'}
    if dup:
        expected.add('LNK2005')
    require(set(diagnostics) == expected
            and diagnostics.get('LNK2005', 0) == sum(dup.values())
            and diagnostics['LNK2001'] + diagnostics['LNK2019'] == sum(missing.values())
            and diagnostics['LNK1120'] == 1 and not missing.keys() & dup.keys()
            and raw.rstrip().endswith(f'LNK1120: {len(missing)} unresolved externals'.encode())
            and not (folder / 'FalloutNV-x86.exe').exists(), 'not a complete blocked strict Win32 link')
    hashes = {}
    sites, extras = index_log(log, report, hashes, 'log')
    require(hashes['log'] == expected_hash and not extras['unassigned'], 'unverified diagnostic sites')
    frontier = startup_frontier(paths, '_WinMain@16', missing, 6)
    stops = {s['symbol'] for s in frontier['stops']}
    rows = []
    for key, kind in [('unresolved', 'unresolved'), ('duplicate_definitions', 'duplicate')]:
        for symbol, count in report[key].items():
            references = sites[key][symbol]
            require(len(references) == count and re.fullmatch(r'[!-~]{1,4096}', symbol)
                    and not re.search(r'[/\\]|@gmail\.com|wowjinxy', symbol, re.I), 'non-public name or count mismatch')
            files = {sources[x] for a, b, _, _ in references for x in (a, b) if x in sources}
            rows.append([symbol, kind, count, symbol in stops, sorted(files)])
    return sorted(rows)


def totals(rows):
    return dict(rows=len(rows), unresolved=sum(k == 'unresolved' for _, k, *_ in rows),
                unresolved_occurrences=sum(n for _, k, n, *_ in rows if k == 'unresolved'),
                duplicates=sum(k == 'duplicate' for _, k, *_ in rows),
                duplicate_occurrences=sum(n for _, k, n, *_ in rows if k == 'duplicate'),
                startup_unresolved=sum(s for _, k, _, s, _ in rows if k == 'unresolved'),
                startup_duplicates=sum(s for _, k, _, s, _ in rows if k == 'duplicate'))


def checked(site, target):
    name = target['file']
    require(re.fullmatch(r'native-x(?:86|64)-[0-9a-f]{16}\.bin', name), 'unexpected queue path')
    data = (site / name).read_bytes()
    require(digest(data) == target['sha256'] and len(data) == target['bytes'], 'queue checksum')
    rows = json.loads(gzip.decompress(data))
    require(all(target[k] == v for k, v in totals(rows).items()), 'queue counts')
    return rows


def single(text, regex, new):
    result, replacements = re.subn(regex, lambda _: new, text)
    require(replacements == 1, f'board template changed: {regex}')
    return result


def check_delta(prev, rows, renames, startup_removals=(), startup_duplicates=(), startup_exposed=(),
                startup_departures=()):
    def names(data, startup=False):
        return {(r[0], r[1]) for r in data if not startup or r[3]}

    before, after = names(prev), names(rows)
    reviewed = {(symbol, 'unresolved') for symbol in startup_removals}
    reviewed.update((symbol, 'duplicate') for symbol in startup_duplicates)
    # Resolving an ambiguous provider can make deeper calls reachable. Only
    # accept named, already outstanding errors, never new link dependencies.
    exposed = {(symbol, 'unresolved') for symbol in startup_exposed}
    previous, current = names(prev, True), names(rows, True)
    require(len(exposed) == len(startup_exposed) and exposed <= before and
            current - previous == exposed, 'unreviewed startup exposure')
    # A corrected caller can drop out of the startup trace while unrelated
    # users still need the name. Require one fewer diagnostic per distinct
    # retired file; never classify this case as a full-link removal.
    departures = {}
    for symbol, source in startup_departures:
        key = (symbol, 'unresolved')
        files = departures.setdefault(key, set())
        require(source not in files and key in previous - current and key in after,
                'expected a distinct retired startup source')
        files.add(source)
    for key, files in departures.items():
        old = next(r for r in prev if tuple(r[:2]) == key)
        new = next(r for r in rows if tuple(r[:2]) == key)
        require(old[2] == new[2] + len(files) and new[2] > 0 and files <= set(old[4])
                and set(new[4]) == set(old[4]) - files,
                'unexpected remaining mentions or source files')
    require(len(reviewed) == len(startup_removals) + len(startup_duplicates) and
            reviewed <= (previous - after) and previous - current == reviewed | departures.keys(),
            'unreviewed startup delta or blocker still unresolved; review before publishing')
    expected = set()
    retired = set()
    for old, new in renames:
        require((old, 'unresolved') in before - after and old not in retired,
                'expected a distinct retired unresolved name')
        retired.add(old)
        expected.add((new, 'unresolved'))
    require(after - before == expected, 'unexpected diagnostic changes; review before publishing')
    for new, _ in expected:
        olds = {src for src, dst in renames if dst == new}
        sources = [r for r in prev if r[0] in olds and r[1] == 'unresolved']
        target = next(r for r in rows if r[:2] == [new, 'unresolved'])
        require(sum(r[2] for r in sources) == target[2] and
                {f for r in sources for f in r[4]} == set(target[4]),
                'renamed diagnostic mentions or source files differ')
    return len(expected)


def render(page, old, new, timestamp, commits, change, renamed=0, exposed=0):
    # Do not rewrite a single previous row when updating the header and source links.
    top, table = page.split('<tbody>\n<tr><td><a class="file"')
    table = '<tr><td><a class="file"' + table
    history, bottom = table.split('  </tbody></table></div><p>The first 16 measurements')
    previous = old['commit']
    sha = new['commit']
    require(previous in history.splitlines()[-1] and sha not in history, 'history/metadata mismatch')
    date = datetime.fromtimestamp(timestamp, timezone.utc)
    stamp = date.strftime('%Y-%m-%d %H:%M:%S')
    short = sha[:8]
    for a, b in [(previous, sha), (previous[:8], short)]:
        top = top.replace(a, b)
        bottom = bottom.replace(a, b)
    top = single(top, 'Win32 checkpoint · [^<]*', 'Win32 checkpoint · ' + date.strftime('%b %d, %Y · %H:%M UTC'))
    top = single(top, r'\d+ commits ahead of main', f'{commits} commits ahead of main')
    base = 'bd5ddd1a'
    require(f'main at {base}' in top, 'need a new measured main baseline')
    for label, key in [('Unique unresolved names', 'unresolved'),
                       ('Unresolved diagnostic occurrences', 'unresolved_occurrences'),
                       ('Unique unresolved names in the depth-six startup frontier', 'startup_unresolved')]:
        top = single(top, f'<td>{label}</td><td>{old[key]:,}</td>', f'<td>{label}</td><td>{new[key]:,}</td>')
    top = single(top, r'<td>Duplicate names / diagnostics</td><td>[^<]+',
                 f'<td>Duplicate names / diagnostics</td><td>{new["duplicates"]:,} / {new["duplicate_occurrences"]:,}')
    for label, value, drop in [('x86 unresolved names', f'{new["unresolved"]:,}', f'{122479-new["unresolved"]:,}'),
                               ('Duplicates · x86 / x64', f'{new["duplicates"]:,} / 595', f'{584-new["duplicates"]:,} / 0')]:
        top = single(top, f'<div>{label}</div><strong>.*?</b> vs main',
                     f'<div>{label}</div><strong>{value}</strong><footer><b class="good">↓ {drop}</b> vs main')
    startup = new['startup_unresolved']
    # The pinned bd5ddd1a main checkpoint had 1,431 unresolved startup names.
    require(startup <= old['startup_unresolved'] + exposed, 'unexpected startup baseline')
    delta = 1431 - startup
    relative = f'{-delta:,} more' if delta < 0 else f'{delta:,} fewer' if delta else 'unchanged'
    top = single(top, rf'<div>Win32 startup blockers</div><strong>{old["startup_unresolved"]:,}</strong>'
                 r'<footer>Depth six · [^<]+ vs main</footer>',
                 f'<div>Win32 startup blockers</div><strong>{startup:,}</strong>'
                 f'<footer>Depth six · {relative} vs main</footer>')
    removed = old['startup_unresolved'] + exposed - startup
    if exposed:
        startup_detail = (f'The startup scan now reaches {exposed:,} existing unresolved names '
                          f'after resolving duplicate definitions. Startup names cleared: {removed:,}.')
    else:
        startup_detail = (f'Startup blockers decreased by {removed:,}.' if removed
                          else 'The unresolved startup list is unchanged.')
    if old['startup_duplicates'] != new['startup_duplicates']:
        startup_detail += (f' Startup duplicate names: {old["startup_duplicates"]:,} '
                           f'to {new["startup_duplicates"]:,}.')
    detail = (f'New spellings for existing unresolved dependencies: {renamed}.'
              if renamed else 'No new diagnostic names appeared.')
    summary = (f'Win32 has {old["unresolved"]-new["unresolved"]:,} fewer unresolved names and '
               f'{old["duplicates"]-new["duplicates"]:,} fewer duplicate names since {previous[:8]}. '
               f'{detail} {startup_detail}')
    top = single(top, r'<h2>What changed\?</h2>.*?<p><a class="link"',
                 f'<h2>What changed?</h2><p>{summary}</p><h2>What was tested?</h2><p>{html.escape(change)}. '
                 'The strict Win32 link used 3,020 objects, including reused inputs.</p>'
                 '<h2>What remains?</h2><p>Neither build produces a game executable. '
                 'The startup count is a dependency scan, not a launch test.</p><p><a class="link"')
    n = len(history.splitlines())
    top = single(top, f'{n} measured checkpoints', f'{n+1} measured checkpoints')
    values = ''.join(f'<td>{new[k]:,}</td>' for k in
                     ['unresolved', 'unresolved_occurrences', 'duplicates', 'duplicate_occurrences'])
    row = (f'<tr><td><a class="file" href="{REPO}/commit/{sha}"><code>{short}</code></a><br>'
           f'<time datetime="{stamp.replace(" ", "T")}Z">{stamp}</time></td>'
           f'<td>Win32 working branch · {html.escape(change)}</td>{values}' + '<td>—</td>' * 4 + '</tr>\n')
    bottom = single(bottom, r'(?:The latest \w+|Later measurements) used incremental compilation', 'Later measurements used incremental compilation')
    return top + '<tbody>\n' + history + row + '  </tbody></table></div><p>The first 16 measurements' + bottom


def publish(site, baseline, meta, files):
    """Publish only the generated files, never other work in the Pages checkout."""
    sha = meta['commit']
    require(git('branch', '--show-current', cwd=site) == 'gh-pages' and
            git('rev-parse', 'HEAD', cwd=site) == baseline, 'site moved while generating')
    require(not git('diff', '--cached', '--name-only', cwd=site), 'unexpected staged changes')
    for target in meta['targets'].values():
        checked(site, target)
    subprocess.run(['node', '--check', 'native.js'], cwd=site, check=True)
    paths = list(files)
    git('add', '--', *paths, cwd=site)
    git('diff', '--cached', '--check', cwd=site)
    changed = set(git('diff', '--cached', '--name-only', cwd=site).splitlines())
    require(changed <= set(paths) and {'index.html', 'native.js', 'native-index.json'} <= changed,
            'unexpected staged files')
    for name, expected in files.items():
        staged = subprocess.check_output(['git', 'show', ':' + name], cwd=site)
        require(staged == expected, 'unexpected staged content: ' + name)
    git('commit', '-m', 'Publish verified Win32 measurements at ' + sha[:8], '--', *paths, cwd=site)
    page = git('rev-parse', 'HEAD', cwd=site)
    require(git('rev-parse', page + '^', cwd=site) == baseline and
            set(git('diff', '--name-only', baseline, page, cwd=site).splitlines()) == changed,
            'review local Pages commit before pushing')
    for name, expected in files.items():
        require(subprocess.check_output(['git', 'show', page + ':' + name], cwd=site) == expected,
                'review committed Pages content: ' + name)
    git('push', REPO + '.git', page + ':refs/heads/gh-pages', cwd=site)
    require(git('ls-remote', REPO + '.git', 'refs/heads/gh-pages').split()[0] == page,
            'Pages push not confirmed')
    print('Verified GitHub gh-pages:', page, '(public deployment is separate)')


def ledger_digest(previous, current):
    # Never take the last hash from an unchanged ledger: it would give an
    # untested commit its parent's results. Only accept one new Win32 entry.
    require(current.startswith(previous + '\n'), 'expected an appended checkpoint')
    entry = current[len(previous):].strip()
    require(entry.startswith('### ') and 'Win32' in entry.splitlines()[0]
            and len(re.findall(r'^### ', entry, re.M)) == 1,
            'expected one new Win32 ledger entry')
    matches = re.findall(r'^ +Link log SHA256: ([0-9a-f]{64})\.$', entry, re.M)
    require(len(matches) == 1 and entry.endswith(matches[0] + '.')
            and matches[0] not in previous, 'expected one fresh final link digest')
    return matches[0]


def from_git(args):
    sha = git('rev-parse', 'HEAD')
    require(not git('status', '--porcelain'), 'source checkout is not clean')
    require(len(git('rev-list', '--parents', '-1', sha).split()) == 2,
            'use explicit measurement for a merge or root commit')
    ledger = ':SYMBOL_RECONCILIATION_LEDGER.md'
    expected = ledger_digest(git('show', sha + '^' + ledger), git('show', sha + ledger))
    require(digest((args.link / 'link.log').read_bytes()) == expected,
            'link.log does not match the new checkpoint')
    args.commit, args.sha256 = sha, expected
    if args.change is None:
        args.change = git('show', '-s', '--format=%s', sha)


def refresh(args):
    if args.from_git:
        from_git(args)
    site = args.site.resolve()
    sha = args.commit
    require(re.fullmatch('[0-9a-f]{40}', sha), 'use complete measured Git SHA')
    require(git('branch', '--show-current', cwd=site) == 'gh-pages' and not git('status', '--porcelain', cwd=site),
            'need a clean, separate gh-pages checkout')
    meta = json.loads((site / 'native-index.json').read_bytes())
    old = meta['targets']['x86']
    checked(site, meta['targets']['x64'])
    prev = checked(site, old)
    require(old['commit'] == meta['commit'] == meta['published_commit'], 'unexpected source metadata')
    branch = meta['branch']
    require(branch == 'fix/myptr-replace-1226', 'check source branch')
    refs = {ref: key for key, ref in (l.split() for l in git('ls-remote', REPO + '.git',
            'refs/heads/main', 'refs/heads/gh-pages', 'refs/heads/' + branch).splitlines())}
    require(refs['refs/heads/main'] == 'bd5ddd1a557be3e9d2efb3a36f13afe004591324'
            and refs['refs/heads/gh-pages'] == git('rev-parse', 'HEAD', cwd=site), 'review updated baseline')
    tip = refs['refs/heads/' + branch]
    if args.publish or args.from_git:
        require(sha == tip == git('rev-parse', 'HEAD'), 'publish only a verified, pushed branch tip')
        require(not git('status', '--porcelain'), 'source checkout is not clean')
        if sha == old['commit']:
            print('Already published:', sha)
            return
    git('merge-base', '--is-ancestor', old['commit'], sha)
    git('merge-base', '--is-ancestor', sha, tip)
    require(not git('diff', '--name-only', sha, '--', 'build', 'src', 'include', 'tools',
                    ':(exclude)tools/refresh_native_board.py'), 'source changed since measured revision')
    stamp = int(git('show', '-s', '--format=%ct', sha))
    parent_stamp = int(git('show', '-s', '--format=%ct', sha + '^'))
    require(parent_stamp <= (args.link / 'link.log').stat().st_mtime,
            'log predates the previous checkpoint')
    require(args.change.strip() and len(args.change) <= 240 and args.change.isprintable(),
            'expected a single public summary line')
    count = git('rev-list', '--count', refs['refs/heads/main'] + '..' + sha)
    rows = project(args.link, args.sha256)

    renamed = check_delta(prev, rows, args.reviewed_rename, args.reviewed_startup_removal,
                          args.reviewed_startup_duplicate, args.reviewed_startup_exposure,
                          args.reviewed_startup_departure)
    payload = gzip.compress((compact(rows) + '\n').encode(), mtime=0)
    fingerprint = digest(payload)
    name = 'native-x86-' + fingerprint[:16] + '.bin'
    spec = dict(commit=sha, **totals(rows))
    meta.update(commit=sha, published_commit=sha)
    meta['targets']['x86'] = dict(commit=sha, file=name, sha256=fingerprint, bytes=len(payload), **totals(rows))
    js = (site / 'native.js').read_text(encoding='utf8')
    js = single(js, "const commit='" + old['commit'] + "';", "const commit='" + sha + "';")
    js = single(js, r'    x86:\{[^\n]*\},', '    x86:' + compact(spec) + ',')
    page = render((site / 'index.html').read_text(encoding='utf8'), old, spec, stamp, count,
                  args.change, renamed, len(args.reviewed_startup_exposure))
    print(compact(meta['targets']['x86']))
    if args.write or args.publish:
        require(not git('status', '--porcelain', cwd=site), 'site changed while validating')
        if not (site / name).exists():
            with (site / name).open('xb') as out:
                out.write(payload)
        checked(site, meta['targets']['x86'])
        files = {'native.js': js.encode(), 'index.html': page.encode(),
                 'native-index.json': (compact(meta) + '\n').encode()}
        for path, data in files.items():
            (site / path).write_bytes(data)
        if args.publish:
            publish(site, refs['refs/heads/gh-pages'], meta, {**files, name: payload})


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('site', type=Path, help='clean gh-pages checkout')
    parser.add_argument('link', type=Path, help='accepted strict Win32 folder with link.log and link.rsp')
    parser.add_argument('--from-git', action='store_true', help='read pushed HEAD, new ledger hash and commit subject')
    parser.add_argument('--commit', help='verified source SHA, not an untested branch tip')
    parser.add_argument('--sha256', help='verified link.log digest')
    parser.add_argument('--change', help='public summary of the tested change')
    parser.add_argument('--reviewed-startup-removal', action='append', default=[], metavar='SYMBOL',
                        help='exact previously unresolved startup name now gone from the full link; repeat as needed')
    parser.add_argument('--reviewed-startup-duplicate', action='append', default=[], metavar='SYMBOL',
                        help='exact startup duplicate now gone from the full link; repeat as needed')
    parser.add_argument('--reviewed-startup-exposure', action='append', default=[], metavar='SYMBOL',
                        help='existing unresolved name newly reached by startup; repeat for each verified site')
    parser.add_argument('--reviewed-startup-departure', nargs=2, action='append', default=[],
                        metavar=('SYMBOL', 'SOURCE'), help='still unresolved elsewhere; repeat for each retired source')
    parser.add_argument('--reviewed-rename', nargs=2, action='append', default=[], metavar=('OLD', 'NEW'),
                        help='exact reviewed unresolved rename; repeat for merged spellings with identical reach')
    output = parser.add_mutually_exclusive_group()
    output.add_argument('--write', action='store_true', help='generate files in the site checkout for review')
    output.add_argument('--publish', action='store_true', help='generate, check and push gh-pages after a verified link')
    args = parser.parse_args()
    if args.from_git:
        if args.commit is not None or args.sha256 is not None:
            parser.error('--from-git cannot override revision or log hash')
    elif not (args.commit and args.sha256 and args.change):
        parser.error('provide --from-git or --commit, --sha256 and --change')
    refresh(args)
