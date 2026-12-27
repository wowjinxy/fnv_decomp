"""Validate Win32 borrowed collision accessors against the actual headers."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_collision_accessors import GETTER, OWNER


MAIN = r'''
#include "hkpCdBody.h"
#include "hkTransform.h"
#include <cassert>
#include <cstring>
static_assert(sizeof(hkpCdBody) == 16);
static_assert(offsetof(hkpCdBody, m_shape) == 0);
static_assert(offsetof(hkpCdBody, m_motion) == 8);
int main() {
    hkTransform transforms[2];
    int shapeToken = 1;
    hkpCdBody parent(static_cast<const void*>(nullptr), transforms);
    hkpCdBody child(&shapeToken, transforms + 1);
    child.m_parent = &parent;
    child.m_shapeKey = 0x12345678;
    unsigned char snapshot[sizeof(child)];
    std::memcpy(snapshot, &child, sizeof(child));
    assert(parent.getShape() == nullptr);
    assert(child.getShape() == reinterpret_cast<const hkpShape*>(&shapeToken));
    assert(&parent.getTransform() == transforms);
    assert(&child.getTransform() == transforms + 1);
    assert(std::memcmp(snapshot, &child, sizeof(child)) == 0);
}
'''


def run():
    bodies = GETTER.findall(source(OWNER))
    assert len(bodies) == 2
    box = source('src/havok/common/visualize/shape/hkdisplaybox.cpp')
    ctor = next(l for l in box.splitlines() if l == 'inline hkTransform::hkTransform() {}')
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-cdbody-') as tmp:
        work = Path(tmp)
        (work / 'owner.cpp').write_text('#include "hkpCdBody.h"\n' + '\n'.join(bodies))
        (work / 'caller.cpp').write_text(MAIN.replace('int main()', ctor + '\nint main()'))
        for opt in ('Od', 'O2'):
            exe = work / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), 'owner.cpp', 'caller.cpp',
                            '/Fe' + str(exe)], cwd=work, env=env, check=True)
            assert is_native_image(exe, 'x86')
            subprocess.run([str(exe)], cwd=work, check=True, timeout=10)
            release_image(exe)
            print(opt, 'Win32 collision body shape, transform and unchanged fields passed')


if __name__ == '__main__':
    run()
