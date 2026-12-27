"""Win32 PC combat-detection branch: real methods on isolated layout fixtures."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from x64_sources import prepare_selected_tree


CODE = r'''
#include <cassert>
#include "CombatState.h"
#include "CombatController.h"
#include "fnv_combat_detection.inl"

static int type, queries;
static void* expected;
static int __fastcall queryType(void* receiver)
{
    assert(receiver == expected);
    ++queries;
    return type;
}

int main()
{
    // Deliberately populate raw PC offsets independently of the production headers.
    alignas(16) unsigned char state[0x22c]{}, ctrl[0x188]{}, cover[0x6c]{};
    void* slots[14]{};
    slots[13] = reinterpret_cast<void*>(&queryType);
    *reinterpret_cast<void***>(cover) = slots;
    expected = cover;
    int a, b;
    auto* target = reinterpret_cast<Actor*>(&a);
    auto* other = reinterpret_cast<Actor*>(&b);
    *reinterpret_cast<Actor**>(state + 0x1c0) = target;
    auto* s = reinterpret_cast<CombatState*>(state);
    int& count = *reinterpret_cast<int*>(state + 0x6c);
    for (count = -1; count <= 0; ++count)
        assert(s->CheckShouldUpdateDetection(other, target));
    assert(s->CheckShouldUpdateDetection(target, other));
    *reinterpret_cast<void**>(state + 0x1c4) = ctrl;
    *reinterpret_cast<void**>(ctrl + 0x84) = cover;
    assert(s->CheckShouldUpdateDetection(other, target));
    assert(!queries);
    *reinterpret_cast<void**>(ctrl + 0x88) = cover;
    for (type = 6; type <= 8; ++type)
        for (int i = 0; i < 8; ++i)
        {
            *reinterpret_cast<int*>(cover + 0x10) = i;
            assert(s->CheckShouldUpdateDetection(other, target) == (type != 7 || i == 3 || i == 4));
        }
    assert(queries == 24);
}
'''


def run():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-detection-') as tmp:
        out = Path(tmp)
        generated = out / 'generated'
        prepare_selected_tree(ROOT, generated, [], 'x86')
        inc = generated / 'include'
        cpp = out / 'detection.cpp'
        cpp.write_text(CODE, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(inc), '/FI' + str(inc / 'fnv_x64.h'), str(cpp),
                            '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 detection test')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: target, count, queued procedure and cover states passed')


if __name__ == '__main__':
    run()
