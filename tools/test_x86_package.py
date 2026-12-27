"""Win32 package identity tests; the full unit checks the real TESPackage layout."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image


def run():
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-packages-') as tmp:
        cpp = Path(tmp) / 'package.cpp'
        cpp.write_text(r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include "PTYPE.h"

// Isolate the real nonvirtual method without a TESForm vtable or game startup.
struct TESPackage {
    unsigned char prefix[0x20], type, suffix[0x5f];
    int GetPackType();
};
#include "fnv_x86_package.inl"

int main() {
    TESPackage pkg;
    std::memset(&pkg, 0xa5, sizeof(pkg));
    for (int value = 0; value < 256; ++value) {
        pkg.type = static_cast<unsigned char>(value);
        const TESPackage before = pkg;
        assert(pkg.GetPackType() == (value < 128 ? value : value - 256));
        assert(!std::memcmp(&before, &pkg, sizeof(pkg)));
    }
    assert(pkg.GetPackType() == PTYPE_NONE);
    for (int i = 0; i <= PTYPE_COUNT; ++i)
        assert(g_packageTypeNames[i] && *g_packageTypeNames[i]);
    assert(g_packageTypeNames[PTYPE_EXPLORE] == g_packageTypeNames[PTYPE_FIND]);
    assert(!std::strcmp(g_packageTypeNames[PTYPE_GREET], "ReactToDead"));
    assert(!std::strcmp(g_packageTypeNames[PTYPE_STEAL_WARNING], " Steal Warning "));
    assert(!std::strcmp(g_packageTypeNames[PTYPE_PICKPOCKET_WARNING], " PickPocket Warning "));
    assert(!std::strcmp(g_packageTypeNames[PTYPE_COUNT], " NONE"));
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), '/I' + str(ROOT / 'tools/x64'),
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 package test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: signed package byte and name table passed')


if __name__ == '__main__':
    run()
