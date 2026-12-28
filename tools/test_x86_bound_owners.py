"""Win32: exercise the mapped NiBound routines and the bolt radius store."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_bound_owners import BOLT, MAIN
from x86_curve_owners import definition


def run():
    cl, env = find_msvc('x86')
    primitive = source('src/fallout_shared/bgsprimitive.cpp')
    bolt = source(BOLT)
    store, = [line for line in bolt.splitlines() if 'pkShape->m_spGeometryData->m_kBound.' in line]
    ctor, = [line for line in source(MAIN + 'nibound.cpp').splitlines() if line.startswith('NiBound::NiBound()')]
    text = '\n'.join((
        '#include <cassert>\n#include <cstring>\n#include "NiBound.h"',
        ctor,
        definition(primitive, 'void NiBound::SetCenterAndRadius(const NiPoint3&'),
        definition(primitive, 'const NiBound& NiBound::operator=(const NiBound&'),
        r'''
struct Data { unsigned before[4]; NiBound m_kBound; unsigned after; };
struct Shape { unsigned pad[46]; Data* m_spGeometryData; };
static_assert(offsetof(Shape, m_spGeometryData)==0xb8 && offsetof(Data, m_kBound)==0x10);

void bolt(Shape* pkShape) {
''', store, r'''
}
int main() {
    Data d{};
    d.before[3]=0x11223344;
    d.after=0xaabbccdd;
    Shape shape{};
    shape.m_spGeometryData=&d;
    NiPoint3 center;
    center.x=-0.0f;
    center.y=123.25f;
    center.z=-17.5f;
    NiBound original;
    original.SetCenterAndRadius(center, -3.25f);
    assert(original.m_fRadius==-3.25f && !memcmp(&center,&original.m_kCenter,12));
    NiBound& target=d.m_kBound;
    assert(&(target=original)==&target);
    assert(&(target=target)==&target && !memcmp(&target,&original,16));
    target.SetCenterAndRadius(target.m_kCenter,0.0f);
    assert(!target.m_fRadius && !memcmp(&center,&target.m_kCenter,12));
    bolt(&shape);
    assert(target.m_fRadius==2048.0f && !memcmp(&center,&target.m_kCenter,12));
    assert(original.m_fRadius==-3.25f);
    assert(d.before[3]==0x11223344 && d.after==0xaabbccdd);
}
'''))
    with TemporaryDirectory(prefix='fnv-bound-') as tmp:
        out = Path(tmp)
        for name in ('NiBound.h', 'NiPoint3.h'):
            (out / name).write_text(source('include/' + name), encoding='latin1')
        cpp = out / 'bound.cpp'
        cpp.write_text(text, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=20)
            finally:
                release_image(image)
            print(f'Win32 /{opt}: center, radius, aliasing and bolt neighbors passed')


if __name__ == '__main__':
    run()
