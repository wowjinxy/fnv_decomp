"""Check Win32 capsule/triangle table targets against mapped definitions and test the wire layout."""
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from x64_frontier import Object

DIRECT = (0xd398c0, 0xd3a8c0, 0xd3a280, 0xdaf8e0)
REVERSED = (0xd39980, 0xd3b1a0, 0xd3b220, 0xd3ac80)


def check_objects(response):
    units = json.loads((ROOT / 'build/units.json').read_bytes())['units']
    mapped = {int(f['address'], 16): f['symbol'] for u in units for f in u['functions']}
    providers = {}
    for line in response.read_text().splitlines():
        path = Path(line.strip().strip('"'))
        if path.suffix != '.obj' or path.stem.partition('-')[2] not in (
                'hkpcapsuletriangleagent', 'hkpcapsuletriangleagent_gs_ehsc_nogs_noehsc_variant',
                'hkpcapsuletriangleagent_rtm_variant',
                'hkpiterativelinearcastagent_gs_ehsc_nogs_noehsc_variant_rtm_variant', 'blk_00d20000_o2'):
            continue
        obj = Object(path)
        for sym in obj.symbols:
            if sym and sym.section > 0 and sym.storage == 2:
                providers.setdefault(sym.name, []).append((obj, sym.section))

    def refs(address):
        (obj, section), = providers[mapped[address]]
        return [s.name for _, s in sorted(obj.references(section), key=lambda x: x[0])]

    for address, callbacks in ((0xd3ab60, DIRECT), (0xd3ab90, REVERSED)):
        targets = [mapped[pc] for pc in callbacks]
        assert all(len(providers.get(name, ())) == 1 for name in targets), targets
        # Unoptimized x86 pushes the callback arguments from right to left.
        assert refs(address)[:4] == targets[::-1], refs(address)
    for address in (0xd3abc0, 0xd3ac20):
        names = refs(address)
        assert names[::2] == [mapped[0xd3ab90], mapped[0xd3ab60]]
        assert names[1] == names[3]
    print('Win32: both registrations and eight mapped callback targets passed')


def run(response):
    check_objects(response)
    cl, env = find_msvc('x86')
    code = r'''
#include <cassert>
#include "fnv_win32_capsule_table.h"
static int make(int v) { return v+1; }
static int query(int v) { return v+2; }
static int closest(int v) { return v+3; }
static int cast(int v) { return v+4; }
int main() {
    for (int flip = 0; flip <= 1; ++flip) {
        unsigned char data[24];
        std::memset(data, 0x55, sizeof data);
        FnvCapsuleTriangle::fill(data+4, &make, &query, &closest, &cast, flip!=0);
        for (int i=0; i<4; ++i) {
            int (*f)(int);
            std::memcpy(&f, data+4+i*4, 4);
            assert(f(10)==11+i && data[i]==0x55);
        }
        assert(data[20]==flip && !data[21] && data[22]==0x55 && data[23]==0x55);
    }
}
'''
    with TemporaryDirectory(prefix='capsule-tables-') as folder:
        temp = Path(folder)
        cpp = temp / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'tools/x64'), str(cpp), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'callback layout and guards passed')


if __name__ == '__main__':
    import sys
    run(Path(sys.argv[1]).resolve())
