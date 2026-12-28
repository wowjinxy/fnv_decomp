"""Exercise the shared 0066B0D0 owner and the Caravan accumulator release."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image


def run(libraries):
    cl, env = find_msvc('x86')
    tile = unit('src/bsmenu/tileimage.cpp')
    caravan = unit('src/fallout/interface/menus/caravanmenu.cpp')
    shader = unit('src/bsshader/bsshaderpplightingproperty.cpp')
    assert 'GO::operator=(void*' not in shader + caravan
    draw = function(caravan, 'void __cdecl CaravanMenu_DrawScene()\n{')
    assert draw.index('NiPointer<NiRefObject> accumulator') < draw.index('BSCullingProcess_SetAccumulator(0)') \
        < draw.index('accumulator = nullptr;') < draw.index('BSCullingProcess_PopCullMode')
    code = r'''
#include <cassert>
#include "GO.h"
#include "NiRefObject.h"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
GO::GO(int input) : value(input) {}
GO::~GO() {}
struct Observed : NiRefObject {
    GO* owner = nullptr;
    NiRefObject* next = nullptr;
    unsigned releases = 0;
    void DeleteThis() override {
        assert(!m_uiRefCount);
        if (owner) assert(owner->m_pObject == this);
        if (next) assert(next->m_uiRefCount == 0);
        ++releases;
    }
};
'''
    code += function(tile, 'GO& GO::operator=(void* pObject)')
    code += r'''
int main() {
    Observed a, b;
    GO slot(0);
    a.owner = b.owner = &slot;
    a.next = &b;
    assert(&(slot = &a) == &slot && a.m_uiRefCount == 1);
    slot = &a;
    assert(!a.releases && a.m_uiRefCount == 1);
    slot = &b;
    assert(a.releases == 1 && b.m_uiRefCount == 1);
    slot = nullptr;
    slot = nullptr;
    assert(!slot.m_pObject && b.releases == 1);
    Observed object;
    {
        NiPointer<NiRefObject> accumulator(&object);
        assert(object.m_uiRefCount == 1);
        accumulator = nullptr;
        assert(object.releases == 1);
    }
    assert(object.releases == 1);
}
'''
    with TemporaryDirectory(prefix='go-assignment-') as folder:
        temp = Path(folder)
        cpp = temp / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'include'), str(cpp), '/Fe:' + str(exe),
                            str(libraries / 'NiRefObject.lib'), str(libraries / 'NiMemObject.lib'),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'self-assignment, release order and accumulator lifetime passed')


if __name__ == '__main__':
    import sys
    run(Path(sys.argv[1]).resolve())
