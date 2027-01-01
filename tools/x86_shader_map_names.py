"""Unify the Win32 NiMain shader-map lifetime with the native name lookups."""
import hashlib

from x86_doors import edit
from x86_pair_owners import MAIN, SHADERS, STAGING


STORAGE = '''// PC 011F6024/28 (136 predefined names) and 011F602C/30 (25 object names).
NiShaderConstantMap::ShaderConstantMapEntry* NiShaderConstantMap::ms_pkShaderConstantMap;
unsigned int NiShaderConstantMap::ms_uiShaderConstantMapEntryCount;
NiShaderConstantMap::ShaderConstantMapEntry* NiShaderConstantMap::ms_pkConstantMap;
unsigned int NiShaderConstantMap::ms_uiConstantMapEntryCount;

void NiShaderConstantMap::ShaderConstantMapEntry::operator delete[](void* storage) noexcept
{
    g_memoryManager.Deallocate(storage);
}

// @fnv 0x00a9fda0
void NiShaderConstantMap::ShutdownNames()
{
    // Array deletion walks entries backwards, drops each fixed string,
    // then returns the original cookie-bearing allocation to AA4060.
    // PC clears the pointers after the frees but leaves both counts alone.
    delete[] ms_pkConstantMap;
    ms_pkConstantMap = nullptr;
    delete[] ms_pkShaderConstantMap;
    ms_pkShaderConstantMap = nullptr;
}

'''


def shader_map_names(text, path):
    if path == 'include/NiShaderConstantMap.h':
        decl = '        static void* operator new[](size_t size) throw();'
        text = edit(text, decl, decl + '\n        static void operator delete[](void* storage) noexcept;')
        return edit(text, '    static void InitializePoint3();',
                    '    static void InitializeNames();\n    static void ShutdownNames();')
    if path == MAIN + 'nimainsdm.cpp':
        text = edit(text, 'void __cdecl DestroyPairArrays();', '#include "NiShaderConstantMap.h"')
        text = edit(text, 'void __cdecl FUN_00a9c2a0();', '')
        text = edit(text, '        FUN_00a9c2a0();', '        NiShaderConstantMap::InitializeNames();')
        return edit(text, '        DestroyPairArrays();', '        NiShaderConstantMap::ShutdownNames();')
    if path == SHADERS:
        text = edit(text, '// @fnv 0x00a9c2a0\n', STORAGE + '// @fnv 0x00a9c2a0\n')
        return edit(text, 'void NiShaderConstantMap::InitializePoint3()',
                    'void NiShaderConstantMap::InitializeNames()')
    if path == STAGING:
        # Only retire the old two-array shutdown. Adjacent entries own
        # independent pairs, handles and fixed-string operations.
        end = '}  // namespace fnv_00a9fda0'
        start = text.index('namespace fnv_00a9fda0 {')
        old = text[start:text.index(end, start) + len(end)]
        if hashlib.sha256(' '.join(old.split()).encode()).hexdigest() != (
                'acc5d3a7d15f4aea1c912d0552e900b550aa651e07f6612055ee024e52bb6049'):
            raise ValueError('Review shader map teardown at A9FDA0')
        return edit(text, old, '')
    return text
