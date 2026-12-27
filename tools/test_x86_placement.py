"""Win32: ordinary placement and the tagged array overload coexist."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_variant_helpers import PLACEMENT_NEW


def run():
    for path, signature in PLACEMENT_NEW.items():
        text = source(path)
        assert '#include <new>' in text and '\n' + signature not in text
    unit = source('src/staging/blk_00e40000_o2_rtm_variant.cpp')
    code = r'''
#include <new>
#include <cassert>
#include <cstring>
struct CurvePoint {
    float x, y, z, w;
    CurvePoint(): x(1), y(2), z(3), w(4) {}
};
''' + definition(unit, '__forceinline void initializeItems(CurvePoint*') + '\n'
    code += unit[unit.index('struct S00e49e00_Slot {}'):unit.index('struct Child;', unit.index('namespace se49e00 {'))]
    code += r'''
AllocatorHolder* hkMemoryRouter_getInstance() { static AllocatorHolder h{}; return &h; }
void ResizeAudioStream(Allocator*, void*, unsigned) { assert(false); }
}
int main() {
    alignas(CurvePoint) unsigned char storage[4*sizeof(CurvePoint)];
    memset(storage, 0xcc, sizeof storage);
    CurvePoint* points = reinterpret_cast<CurvePoint*>(storage) + 1;
    initializeItems(points, 1);
    assert(points[0].x == 1 && points[0].w == 4);
    points[0].y = 12;
    se49e00::ObjectArray<CurvePoint> values{points,1,2};
    values.PushBack(points[0]);
    assert(values.m_uiLogicalSize == 2 && values.m_pData == points);
    assert(points[1].y == 12 && points[1].z == 3);
    for (unsigned i=0; i<sizeof(CurvePoint); ++i)
        assert(storage[i]==0xcc && storage[3*sizeof(CurvePoint)+i]==0xcc);
    points[1].~CurvePoint();
    points[0].~CurvePoint();
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-placement-') as tmp:
        cpp = Path(tmp) / 'placement.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=20)
            finally:
                release_image(image)
            print(f'Win32 /{opt}: ordinary and tagged placement passed')


if __name__ == '__main__':
    run()
