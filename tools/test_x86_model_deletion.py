"""Check both real Win32 model destructor dispatches from a strict link.rsp."""
import argparse
from pathlib import Path
import struct

from x64_frontier import I386, Object


def check(path, cls, model, prefix, adjustment):
    obj = Object(path)
    assert obj.machine == I386
    symbols = {s.name: s for s in obj.symbols if s and s.storage == 2 and s.section > 0}
    table = symbols[f'??_7{cls}@@6B{model}@@@']
    # COFF section includes the complete object locator before vtable slot 0.
    thunk = dict(obj.references(table.section))[table.value + 16]
    assert thunk.name == f'??_E{cls}@@{prefix}AEPAXI@Z'
    big = obj.data[:4] == b'\x00\x00\xff\xff'
    start = (56 if big else 20) + 40*(thunk.section - 1)
    size, ptr = struct.unpack_from('<II', obj.data, start + 16)
    assert obj.data[ptr:ptr+size] == bytes.fromhex(adjustment + 'e900000000')
    (offset, weak), = obj.references(thunk.section)
    assert offset == size-4 and weak.storage == 105
    # Follow the compiler-generated weak deleting destructor to its scalar body.
    index = obj.symbols.index(weak)
    symtab, = struct.unpack_from('<I', obj.data, 48 if big else 8)
    target, = struct.unpack_from('<I', obj.data, symtab+(index+1)*(20 if big else 18))
    scalar = obj.symbols[target]
    assert scalar.name == f'??_G{cls}@@UAEPAXI@Z' and scalar.section > 0
    calls = [s.name for _, s in obj.references(scalar.section)]
    assert calls == [f'??1{cls}@@UAE@XZ', '??3@YAXPAX@Z']
    assert calls[0] in symbols
    print(cls, model, 'slot 4, adjustment, destructor and delete passed')


def run(rsp):
    paths = [Path(l.strip('"')) for l in rsp.read_text().splitlines() if l.lower().endswith('.obj"')]
    for unit, cls, model, prefix, adjustment in (
            (1043, 'TESNPC', 'TESModel', 'WNM@', '81e9dc000000'),
            (1079, 'TESObjectIMOD', 'TESModelTextureSwap', 'WDM@', '83e93c')):
        path, = [p for p in paths if p.name.startswith(f'{unit:04d}-')]
        check(path, cls, model, prefix, adjustment)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('rsp', type=Path)
    run(parser.parse_args().rsp)
