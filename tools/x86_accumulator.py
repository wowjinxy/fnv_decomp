"""Win32: BSShaderManager's owning slot and the pre-reset query cleanup."""
from x86_doors import block, edit

SHADER = 'src/bsshader/'
SHARED = 'src/fallout_shared/'
STAGING = 'src/staging/'
MAIN = 'src/fallout/misc/main.cpp'
MANAGER = SHADER + 'bsshadermanager.cpp'
CLEANUP = SHARED + 'tes_o2_variant.cpp'
GET = '::FnvAccumulator::Get()'
HEADER = '#include "fnv_win32_accumulator.h"\n'


def accumulator(text, path):
    if path == 'include/BSShaderAccumulator.h':
        return edit(text, '    BSOcclusionQuery** ppOcclusionQuery;', '    RenderQuery** ppOcclusionQuery;')
    if path == MANAGER:
        text = block(text, 'extern "C" NiTexture* DAT_011f95ec;', 'struct PropHelper\n', '''
#include "BSShaderAccumulator.h"

extern "C" {
BSShaderAccumulator* DAT_011f95ec = nullptr;
}

// @fnv 0x00b4f5c0
BSShaderAccumulator* FnvAccumulator::Get()
{
    return DAT_011f95ec;
}

// @fnv 0x00b54ac0
void __cdecl BSShaderManager_SetAccumulator(NiRefObject* value)
{
    if (DAT_011f95ec == value)
        return;
    if (DAT_011f95ec)
        DAT_011f95ec->DecRefCount();
    DAT_011f95ec = static_cast<BSShaderAccumulator*>(value);
    if (DAT_011f95ec)
        DAT_011f95ec->IncRefCount();
}

''')
        text = edit(text, 'extern NP DAT_011f95ec;\n', '')
        text = edit(text, 'DAT_011f95ec = static_cast<CleanupRef*>(0);', '::BSShaderManager_SetAccumulator(nullptr);')
    elif path == STAGING + 'blk_00b40000_o2.cpp':
        text = block(text, 'extern int DAT_011f95ec;', 'struct FUN_00b54620_This', '')
        text = edit(text, 'reinterpret_cast<NiPointer<NiRefObject>&>(DAT_011f95ec) = 0;',
                    '::BSShaderManager_SetAccumulator(nullptr);')
    elif path == CLEANUP:
        # This Win32 unit ends with the query routine, after pass splitting.
        start = text.index('struct QueryStub\n')
        if not text.rstrip().endswith('    m_ppData = 0;\n}'):
            raise ValueError('unexpected query-cleanup boundary')
        text = text[:start] + '#include "fnv_win32_query_cleanup.inl"\n'
    elif path == MAIN:
        text = block(text, 'struct FUN_00b631d0_obj\n', 'void __cdecl FUN_008324e0(', '')
        text = edit(text, 'FUN_00b631d0_obj* BSShaderManager_GetAccumulator();\n', '')
        text = edit(text, 'BSShaderManager_GetAccumulator()->BSShaderAccumulator_ClearAllQueries();',
                    '::FnvAccumulator::ClearQueries(::FnvAccumulator::Get());')
        text = edit(text, 'void ClearAllDeviceOcclusionQueries();', '''void ClearAllDeviceOcclusionQueries()
{
    if (auto* accumulator = ::FnvAccumulator::Get())
        ::FnvAccumulator::ClearQueries(accumulator);
}''')
        text = edit(text, 'void BSShaderManager_SetAccumulator(ViewNode*);\n', '')
        text = edit(text, 'BSShaderManager_SetAccumulator(m_88.Modelloader_GetReferencedThis());',
                    '::BSShaderManager_SetAccumulator(reinterpret_cast<NiRefObject*>(m_88.Modelloader_GetReferencedThis()));')
        text = edit(text, 'RenderManager* BSShaderManager_GetAccumulator();\n', '')
        text = edit(text, 'RenderManager* manager = BSShaderManager_GetAccumulator();',
                    'auto* manager = reinterpret_cast<RenderManager*>(::FnvAccumulator::Get());')
        text = edit(text, 'extern void* BSShaderManager_GetAccumulator();\n', '')
        text = edit(text, 'NiTexturingProperty_Map_SetTexture(BSShaderManager_GetAccumulator());',
                    'NiTexturingProperty_Map_SetTexture(::FnvAccumulator::Get());')
    elif path == SHARED + 'tes.cpp':
        text = edit(text, '    void BSShaderAccumulator_ClearAllQueries();\n', '')
        text = edit(text, 'ReloadInterface* ReloadGetInterface();\n', '')
        text = edit(text, 'ReloadInterface* interface = ReloadGetInterface();\n            if (interface)\n                interface->BSShaderAccumulator_ClearAllQueries();',
                    'if (auto* accumulator = ::FnvAccumulator::Get())\n                ::FnvAccumulator::ClearQueries(accumulator);')
        text = edit(text, 'if (ReloadGetInterface())', 'if (::FnvAccumulator::Get())')
        text = edit(text, 'ReloadGetInterface()->BSShaderLightingProperty_ClearLights_Thunk();',
                    'reinterpret_cast<ReloadInterface*>(::FnvAccumulator::Get())->BSShaderLightingProperty_ClearLights_Thunk();')
    elif path == STAGING + 'blk_004c0000_od.cpp':
        text = block(text, 'struct FUN_00b7b930_Ctx\n', 'struct GO45\n', '')
        text = edit(text, 'BSShaderManager_GetAccumulator()->BSShaderAccumulator_ClearAllQueries();',
                    '::FnvAccumulator::ClearQueries(::FnvAccumulator::Get());')
        text = edit(text, '(NiAVObject*)BSShaderManager_GetAccumulator()', 'reinterpret_cast<NiAVObject*>(::FnvAccumulator::Get())')
    elif path == SHADER + 'bsshaderpplightingproperty.cpp':
        text = edit(text, 'extern int __cdecl BSShaderManager_GetAccumulator();\n', '')
        text = edit(text, 'int BSShaderManager_GetAccumulator();\n', '')
        text = edit(text, 'int zero1, int val, int zero2);', 'int zero1, BSShaderAccumulator* val, int zero2);')
        text = edit(text, 'BSShaderManager_GetAccumulator()', GET, 3)
    else:
        return text
    return HEADER + text
