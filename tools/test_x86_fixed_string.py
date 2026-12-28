"""Exercise Win32 mapped fixed-string methods against the native string table."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_fixed_string import ASSIGN, COPY, GET, MAIN
from x64_sources import port_source


def run():
    cl, env = find_msvc('x86')

    def native(path):
        return port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')

    with TemporaryDirectory(prefix='fnv-fixed-') as tmp:
        out = Path(tmp)
        for name in ('NiFixedString.h', 'NiGlobalStringTable.h'):
            (out / name).write_text(native('include/' + name), encoding='latin1')
        text = r'''
#include <cassert>
#include <cstdlib>
#define FNV_X86_EXTERNAL_FIXED_COPY
#include "NiFixedString.h"
#include "fnv_native_string_table.inl"
int live;
void* _NiMalloc_00aa1070(unsigned n) { ++live; return malloc(n); }
void _NiFree_00aa10f0(void* p) { --live; free(p); }
'''
        text += definition(source('src/fallout_shared/modelloader.cpp'), GET) + '\n'
        swap = source('src/fallout_shared/tesmodeltextureswap.cpp')
        text += definition(swap, COPY) + '\n'
        text += definition(swap, 'int NiFixedString::IsNotEmpty() const') + '\n'
        text += definition(native(MAIN + 'nifixedstring.inl'), ASSIGN) + '\n'
        text += r'''
int main() {
    {
        NiFixedString empty;
        NiFixedString copy(empty);
        assert(!copy.IsNotEmpty() && !static_cast<const char*>(copy));
        const char* name = "Vault";
        NiFixedString a(name);
        char* handle = a.m_kHandle;
        NiFixedString b(a);
        assert(static_cast<const char*>(b)==handle && StringRecord(handle)->refs==2);
        assert(&a.operator=(static_cast<const char*>(handle)) == &a);
        assert(StringRecord(handle)->refs==2);
        b = name;
        assert(StringRecord(handle)->refs==2 && b.m_kHandle==handle);
        b = "Door";
        assert(StringRecord(handle)->refs==1 && live==2);
        FnvAssignFixedString(b, nullptr);
        assert(!b.IsNotEmpty());
        NiGlobalStringTable_FreeUnusedStrings();
        assert(live==1 && StringRecord(handle)->refs==1);
    }
    NiGlobalStringTable_FreeUnusedStrings();
    assert(!live);
}
'''
        cpp = out / 'fixed.cpp'
        cpp.write_text(text, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = out / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + tmp, '/I' + str(ROOT / 'tools/x64'), '/FI' + str(ROOT / 'tools/x64/fnv_x64.h'),
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=20)
            finally:
                release_image(image)
            print(f'Win32 /{opt}: fixed string copy, borrow, self-assignment and purge passed')


if __name__ == '__main__':
    run()
