"""Check the native x86 closest-point collector's three deleting-destructor slots."""
from pathlib import Path
import struct
import sys

from x64_frontier import Object, I386


def check(path):
    job = Object(path)
    assert job.machine == I386
    big = job.data[:4] == b'\0\0\xff\xff'
    header, stride = (56, 20) if big else (20, 18)
    offset, = struct.unpack_from('<I', job.data, 48 if big else 8)
    symbols = {s.name: s for s in job.symbols if s and s.storage == 2 and s.section > 0}

    def targets(name):
        return {i: s.name for i, s in job.references(symbols[name].section)}

    cls = 'hkCpuWorldGetClosestPointsCollector@@'
    deleting = '??_G' + cls + 'UAEPAXI@Z'
    entry = '??_E' + cls + 'UAEPAXI@Z'
    # This compiler emits a weak external for the non-adjusting entry.
    i, = [i for i, s in enumerate(job.symbols) if s and s.name == entry and s.storage == 105]
    fallback, = struct.unpack_from('<I', job.data, offset + (i + 1) * stride)
    assert job.symbols[fallback].name == deleting
    dtor = '??1' + cls + 'UAE@XZ'
    assert list(targets(deleting).values()) == [dtor, '??3@YAXPAX@Z']
    bases = ['hkpBroadPhaseCastCollector',
             'Collector@?$hkAabbTreeQueryUtils@UQuantizedAabb@hkAabbTreeData@@G',
             'hkKdTreeCastCollector']
    assert list(targets(dtor).values()) == ['??1' + base + '@@UAE@XZ' for base in reversed(bases)]

    for delta, base in zip((0, 4, 8), bases):
        table = '??_7' + cls + '6B' + base + '@@@'
        slot = targets(table)[symbols[table].value]
        if not delta:
            assert slot == entry
            continue
        # DF6DB0 / DF6DC0: sub ecx, delta; jmp DF6DD0 (rel32).
        sec = symbols[slot].section
        size, ptr = struct.unpack_from('<II', job.data, header + (sec - 1) * 40 + 16)
        assert job.data[ptr:ptr+size] == bytes([0x83, 0xe9, delta, 0xe9, 0, 0, 0, 0])
        assert targets(slot) == {4: entry}
    print('Win32 closest-points destructor: three slots, both adjustments and delete target passed')


if __name__ == '__main__':
    check(Path(sys.argv[1]))
