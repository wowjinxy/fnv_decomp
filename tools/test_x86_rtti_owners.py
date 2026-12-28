"""Check typed NiRTTI initializers in the exact Win32 link response file."""
from collections import Counter
from pathlib import Path
import struct
import sys

from x64_frontier import Object
from x86_rtti_owners import OWNERS

CTOR = '??0NiRTTI@@QAE@PBDPBV0@@Z'


def contents(obj, sym):
    table = 56 if obj.data.startswith(b'\0\0\xff\xff') else 20
    size, ptr = struct.unpack_from('<II', obj.data, table + 40 * (sym.section - 1) + 16)
    return obj.data[ptr + sym.value:ptr + size]


def typed_records(obj):
    # Count only routines actually registered for execution before main.
    for i, section in enumerate(obj.sections[1:], 1):
        if section[0] != b'.CRT$XCU':
            continue
        for _, init in obj.references(i):
            if init.section <= 0 or not init.name.startswith('??__E'):
                continue
            refs = list(obj.references(init.section))
            if len(refs) not in (3, 4) or refs[-1][1].name != CTOR:
                continue
            (pos, label), (_, dest), _ = refs[-3:]
            if label.section <= 0:
                continue
            name = contents(obj, label).split(b'\0', 1)[0].decode('ascii')
            parent = refs[0][1].name if len(refs) == 4 else None
            if parent is None and contents(obj, init)[pos-3:pos] != b'\x6a\x00\x68':
                raise ValueError('Check null base for ' + name)
            yield dest.name, name, parent


def check(rsp):
    expected = {}
    obsolete = set()
    for rows in OWNERS.values():
        for key, name, parent, symbol in rows:
            assert name not in expected
            expected[name] = parent
            obsolete.add(symbol or 'g_' + key)
    records = {}
    counts = Counter()
    for line in rsp.read_text().splitlines():
        path = Path(line.strip('"'))
        if path.suffix.lower() != '.obj':
            continue
        if not path.is_absolute():
            path = rsp.parent / path
        buf = path.read_bytes()
        if CTOR.encode() not in buf and b'00a7b610' not in buf:
            continue
        obj = Object(path)
        for sym in obj.symbols:
            if sym and '00a7b610' in sym.name and sym.name[1:].split('@@')[0] in obsolete:
                raise ValueError(f'{path}: obsolete reference or storage: {sym.name}')
        for dest, name, parent in typed_records(obj):
            assert dest not in records, dest
            records[dest] = (name, parent)
            counts[name] += 1
    for name, parent in expected.items():
        assert counts[name] == 1, (name, counts[name])
        ref, = [base for typ, base in records.values() if typ == name]
        actual = None if ref is None else records[ref][0]
        assert actual == parent, (name, actual, parent)
    print(f'Win32: {len(expected)} unique native CRT descriptors and parent links verified.')


if __name__ == '__main__':
    check(Path(sys.argv[1]))
