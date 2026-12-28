"""Win32 flag reads in isolation, using the real projectile properties."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image


def run():
    cl, env = find_msvc('x86')
    owner = unit('src/fallout_shared/bgsprojectile.cpp')
    staging = unit('src/staging/blk_009a0000_od.cpp')
    assert 'GetTESRaceList()' not in owner
    assert 'bool BGSProjectile::GetFlag(' not in staging
    # Production checks the offset on the full class. Use a plain record
    # here to keep the test independent of the TESForm virtual hierarchy.
    code = r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include "ProjectileProperties.h"
struct BGSProjectile {
    unsigned char prefix[0x60];
    ProjectileProperties Data;
    unsigned char suffix[0x1c];
    bool GetFlag(unsigned int) const;
    bool GetHasRotation();
    bool GetHasExplosion();
};
'''
    code += function(owner, 'bool BGSProjectile::GetFlag(')
    code += function(owner, 'bool BGSProjectile::GetHasExplosion(')
    code += function(staging, 'bool BGSProjectile::GetHasRotation(')
    code += r'''
int main() {
    BGSProjectile p;
    memset(&p, 0xff, sizeof p);
    p.Data.iFlags = 0;
    assert(!p.GetFlag(~0u) && !p.GetHasRotation() && !p.GetHasExplosion());
    for (unsigned bit = 1; bit; bit <<= 1) {
        p.Data.iFlags = bit;
        unsigned char before[sizeof p];
        memcpy(before, &p, sizeof p);
        assert(p.GetFlag(bit) && !p.GetFlag(~bit) && !p.GetFlag(0));
        assert(p.GetHasRotation() == (bit == 0x800));
        assert(p.GetHasExplosion() == (bit == 2));
        assert(p.GetFlag(0x810) == (bit == 0x800 || bit == 0x10));
        assert(!memcmp(before, &p, sizeof p));
    }
}
'''
    with TemporaryDirectory(prefix='projectile-flags-') as folder:
        cpp = Path(folder) / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = cpp.with_name(mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'include'), str(cpp), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=folder, env=env, check=True)
            subprocess.run([exe], cwd=folder, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, '32 projectile flags, masks and read-only access passed')


if __name__ == '__main__':
    run()
