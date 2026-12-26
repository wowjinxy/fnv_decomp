"""Compare Win32 /Od table writes with DCD4D0 saved-contact IDs and real providers."""
from pathlib import Path
import argparse

from check_hk_dynamics import code
from x64_frontier import Object, I386

# Serialized type: (table unit, implementation unit, exact start of decorated function name).
ENTRIES = {
    5: (2071, 2071, '?hkConvexListAgent3_process@fnv_00d32cd0@@'),
    6: (2838, 2838, '?hkListAgent3_process@@'),
    7: (2067, 2067, '?hkBvTreeAgent3_process@@'),
    8: (2069, 2070, '?process_00d35770@hkpCollectionCollectionAgent3@@'),
    9: (2810, 2810, '?hkpCollectionAgent3_process@@'),
}


def check(rsp):
    inputs = [Path(x.strip('"')) for x in rsp.read_text().splitlines() if x.endswith('.obj"')]
    units = {}
    for n in {2452} | {j for a, b, _ in ENTRIES.values() for j in (a, b)}:
        path, = [f for f in inputs if f.name.startswith(f'{n}-')]
        obj = units[n] = Object(path)
        assert obj.machine == I386

    def references(n, name):
        obj = units[n]
        return [(sec, pos, code(obj, sec)) for sec in range(1, len(obj.sections))
                for pos, sym in obj.references(sec) if sym.name == name]

    saved = units[2452]
    reader, = [s.section for s in saved.symbols if s and s.section > 0
               and s.name.startswith('?hkpSaveContactPointsUtil_getSerializedAgentType@@')]
    names = {}
    for kind, (table, provider, prefix) in ENTRIES.items():
        name, = [s.name for s in units[provider].symbols if s and s.section > 0 and s.name.startswith(prefix)]
        names[kind] = name
        (sec, i, buf), = references(2452, name)
        assert sec == reader and buf[i-3:i] == b'\x81\x7d\x08'
        if kind < 9:
            assert buf[i+4:i+11] == b'\x75\x07\xb8' + kind.to_bytes(4, 'little')
        else:
            assert buf[i+4:i+22] == bytes.fromhex('7409 c745fc 00000000 eb07 c745fc 09000000')
        (table_sec, pos, body), = references(table, name)
        assert body[pos-3] == 0xc7 and body[pos-2] in (0x40, 0x41, 0x42) and body[pos-1] == 0x2c
    # ID 9 first runs the ID 6 initializer and then delegates collision work to ID 8.
    init, = [s.name for s in units[2838].symbols if s and s.section > 0
             and s.name.startswith('?Object_InitializeDispatchFunctionTable@@')]
    (sec, off, buf), = references(2810, init)
    assert sec == table_sec and off < pos and buf[off-1] == 0xe8
    (sec, off, buf), = references(2810, names[8])
    assert sec != table_sec and buf[off-1] == 0xe8 and buf[off+4:off+7] == b'\x83\xc4\x14'
    print('Win32: 5 saved IDs and +2C registrations match providers; list init and pair delegation verified')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('response', type=Path)
    check(parser.parse_args().response)
