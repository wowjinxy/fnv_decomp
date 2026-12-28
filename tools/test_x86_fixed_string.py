"""Exercise Win32 mapped fixed-string methods against the native string table."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_fixed_string import ASSIGN, COPY, GET, MAIN
from x86_pair_owners import DICT, SHADERS, SKIN, STAGING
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
        shader = source(SHADERS)
        assert 'Pair::Pair()' not in source(STAGING)
        assert 'Pair::Pair()' not in source(SKIN)
        assert 'ms_uiShaderConstantMapEntryCount = 136;' in shader
        assert 'ms_uiConstantMapEntryCount = 25;' in shader
        # Keep the real nested entry fields and fixed-string implementation;
        # no renderer or class-specific array allocator needed for stack arrays.
        header = native('include/NiShaderConstantMap.h')
        text += 'struct NiShaderConstantMap {\n' + definition(header, '    class ShaderConstantMapEntry') + ';\n};\n'
        text += definition(shader, 'NiShaderConstantMap::ShaderConstantMapEntry::ShaderConstantMapEntry()') + '\n'
        text += definition(shader, 'inline NiShaderConstantMap::ShaderConstantMapEntry::~ShaderConstantMapEntry()') + '\n'
        text += definition(source(DICT), 'struct InfoX') + ';\n'
        text += r'''
int main() {
    {
        InfoX info;
        assert(!info.m_08.a && !info.m_08.b);
        info.m_08.b=7;
        InfoX other(info);
        assert(!other.m_08.a && other.m_08.b==7);
        NiShaderConstantMap::ShaderConstantMapEntry shader[136], constants[25];
        for (auto& e : shader) assert(e.m_uiConstantID==0 && !e.m_kConstantName.IsNotEmpty());
        for (auto& e : constants) assert(e.m_uiConstantID==0 && !e.m_kConstantName.IsNotEmpty());
        assert(!live);
        shader[135].m_kConstantName="projection";
        constants[24].m_kConstantName="projection";
        assert(live==1 && StringRecord(shader[135].m_kConstantName.m_kHandle)->refs==2);
    }
    NiGlobalStringTable_FreeUnusedStrings();
    assert(!live);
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
            print(f'Win32 /{opt}: shader entries, dictionary words, fixed string copy, borrow, self-assignment and purge passed')


if __name__ == '__main__':
    run()
