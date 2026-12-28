"""Win32 typed secondary entries: verify full receiver, flags, and bit inversion."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image
from x64_sources import prepare_selected_tree
from x86_form_secondary import ENTRIES, INGREDIENT


def run():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='form-secondary-') as folder:
        temp = Path(folder)
        tree = temp / 'sources'
        prepare_selected_tree(ROOT, tree, ENTRIES, 'x86')
        ingredient = unit(INGREDIENT)
        source = r'''
#include <cassert>
#include "BGSConstructibleObject.h"
#include "fnv_win32_movable_destroy.h"
#include "fnv_win32_ingredient_flag.h"
#include "fnv_win32_form_secondary.h"
static void* expected;
static unsigned seen;
// Record deletion requests without constructing or destroying a live game form.
void* BGSConstructibleObject::Destroy(unsigned flags) {
    assert(this == expected);
    seen = flags;
    return this;
}
void* Unk004fc170::DestroyIfFlagged(unsigned flags) {
    assert(this == expected);
    seen = flags;
    return this;
}
'''
        source += function(ingredient, 'bool FUN_00409a30_shell::IngredientItem_GetFlag(')
        source += function(ingredient, 'bool FUN_00409a50_shell::IngredientItem_EffectItemList_GetIngredientFlag1(')
        source += r'''
int main() {
    alignas(16) unsigned char bytes[256]{};
    expected = bytes;
    for (unsigned flags = 0; flags < 4; ++flags) {
        seen = ~0u;
        assert(reinterpret_cast<ConstructibleModelEntry*>(bytes+0x3c)->Destroy(flags) == expected);
        assert(seen == flags);
        seen = ~0u;
        assert(reinterpret_cast<MovableStaticModelEntry*>(bytes+0x44)->Destroy(flags) == expected);
        assert(seen == flags);
    }
    for (int i = 0; i != 256; ++i) {
        bytes[0xa0] = static_cast<unsigned char>(i);
        assert(reinterpret_cast<IngredientMagicEntry*>(bytes+0x30)->InverseFlagOne() == !(i & 1));
    }
}
'''
        cpp = temp / 'check.cpp'
        cpp.write_text(source, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/Gy', '/' + mode,
                            '/I' + str(tree / 'include'), '/FI' + str(tree / 'include/fnv_x64.h'),
                            str(cpp), *(str(tree / path) for path in ENTRIES),
                            '/Fe:' + str(exe), '/link', '/OPT:REF', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'secondary entry flags, receivers and byte masks passed')


if __name__ == '__main__':
    run()
