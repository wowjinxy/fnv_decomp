"""Build an offline, portable summary and a local searchable link index."""
from collections import Counter
import json
from pathlib import Path
import os
import re
from tempfile import NamedTemporaryFile

from reports import BASE, ROOT, commits, git, local_reports, matrix, modular, now, read
from analysis import SOURCE, module, source_metrics, work
from trends import trends

OUT = ROOT/'out'/'portboard'


def write(path, data):
    path.parent.mkdir(parents=True, exist_ok=True)
    with NamedTemporaryFile(dir=path.parent, delete=False, mode='w', encoding='utf-8') as f:
        json.dump(data, f, ensure_ascii=True, separators=(',',':'))
    os.replace(f.name,path)


def selected(tag, ledger):
    # The most recent explicitly named probe in a numbered modular summary.
    section = ledger.partition('## Modular measurements')[2].split('\n## ',1)[0]
    suffix = {'bs': 'bs|cs', 'rni': 'rni|v'}[tag]
    ids = re.findall(r'^E\d+:.*?\b(int(\d+)(?:'+suffix+r'))\b',section,re.M)
    if not ids:
        raise ValueError('No accepted modular '+tag+' path; specify --bs and --ni')
    return ROOT/'out'/max(ids,key=lambda pair:int(pair[1]))[0]


def base_verified(folder, ledger):
    # A successful LINK produces an empty log. Require positive evidence
    # for this particular run, never a success from a different checkpoint.
    if folder.name == 'int354rni':
        return 'E354: Rebuilt 82 independent and 39 scene libraries' in ledger
    match = re.fullmatch(r'int(\d+)(?:rni|v)', folder.name)
    if not match:
        return False
    marker = f'{folder.name}: Gamebryo base Win32 image verified'
    return any(line.startswith(f'E{match[1]}:') and marker in line for line in ledger.splitlines())


def refresh(bs=None, ni=None, scan=True):
    ledger = (ROOT/'WIN32_LINK_PROGRESS.md').read_text(encoding='utf-8')
    bs = bs or selected('bs',ledger)
    ni = ni or selected('rni',ledger)
    head = git('rev-parse','HEAD')
    cachefile = OUT/'cache.json'
    cache = read(cachefile) if cachefile.exists() else {}
    manifest = read(ROOT/'build/units.json')
    history, folder, report, sets = local_reports(ROOT/'out',cache,manifest)
    print('Checking',len(history),'accepted checkpoints through',history[-1]['label'],flush=True)
    modules = matrix(bs)
    combined = modular(ni)
    if not combined['confirmed'] and combined['base']==dict(missing=0,duplicates=0):
        combined['confirmed'] = base_verified(ni, ledger)
    write(cachefile,cache)
    recent = commits(history)
    trends(history, cache.setdefault('blobs',{}))
    files = git('ls-files','-z','--','src','include').strip('\0').split('\0')
    metrics = source_metrics(files,cache.setdefault('source',{}))
    print('Indexing',len(metrics),'source files and the strict link inputs',flush=True)
    tasks = work(folder, report, sets, manifest['units'],cache.setdefault('objects',{}),scan)
    byfile = Counter(f for t in tasks for f in t['files'])
    for path in byfile:
        metrics.setdefault(path,[0]*len(SOURCE))
    sources = [dict(path=p, module=module(p), counts=counts+[byfile[p]]) for p,counts in metrics.items()]
    categories = {k:v[1] for k,v in SOURCE.items()}
    categories['Integration'] = 'Distinct unresolved or duplicate names in file diagnostics'
    summary = dict(generated=now(), branch=git('branch','--show-current'), head=git('rev-parse','HEAD'),
                   base=BASE, history=history, recent=recent, matrix=modules, modular=combined,
                   categories=categories, totals=[sum(s['counts'][i] for s in sources) for i in range(len(categories))],
                   kinds=Counter(t['kind'] for t in tasks if not t['duplicate']),
                   candidates=sum(t['unique'] for t in tasks), scan=scan,
                   scanned=report['link_input_object_count']+len(report['native_support']) if scan else 0,
                   files=len(sources))
    write(cachefile,cache)
    if head!=summary['head'] or ledger!=(ROOT/'WIN32_LINK_PROGRESS.md').read_text(encoding='utf-8'):
        raise ValueError('HEAD or ledger changed while indexing; refresh again')
    write(OUT/'index.json',dict(tasks=tasks, sources=sources, generated=summary['generated']))
    write(OUT/'summary.json',summary)
    print(summary['candidates'],'single-provider leads;',sum('delta' in h for h in history),'exact comparisons')
    return summary


if __name__=='__main__':
    refresh()
