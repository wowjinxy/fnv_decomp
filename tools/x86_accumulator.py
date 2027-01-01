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
        # Every PC allocation of the 0x280-byte class goes to 00AA13E0;
        # let NiMemObject supply both allocation and sized unwind delete.
        text = block(text, '    static void* __cdecl operator new(size_t uiSize);',
                     '    void ClearActivePasses();', '''    void FinishAccumulating() override;
    bool RegisterObject(NiGeometry* geometry) override;
    bool vf9c(unsigned object) override; // AddShared
    void vfa0() override; // ClearSharedMap
    virtual void FinishAccumulatingPreResolveDepth();
    virtual void FinishAccumulatingPostResolveDepth();
    // 010AE0A8 -> D070A0: no operation, callee discards eight bytes.
    // The source types and name are unknown; preserve the Win32 ABI.
    virtual void vfb0(unsigned, unsigned) {}
''')
        return edit(text, '    BSOcclusionQuery** ppOcclusionQuery;', '    RenderQuery** ppOcclusionQuery;')
    if path == MANAGER:
        text = '#define FNV_X86_POINTER_DEFAULT\n' + text
        text = edit(text, 'extern bool DAT_011f91c6;\n', '', 2)
        text = edit(text, 'extern NiFixedString* DAT_011f94bc;\n', '', 2)
        text = edit(text, 'extern NP* DAT_011f9170;\n', '')
        text = edit(text, 'DAT_011f9170[i] = static_cast<CleanupRef*>(0);',
                    '::FnvAccumulator::shadows[i] = nullptr;')
        text = edit(text, 'delete[] DAT_011f9170;', 'delete[] ::FnvAccumulator::shadows;')
        text = block(text, 'struct AccumulatorInit : NiRefObject\n', 'extern "C" void* __cdecl memset(', '')
        text = block(text, 'struct InitMemory\n', 'struct TextureManagerInit\n', '')
        text = edit(text, 'reinterpret_cast<InitMemory*>(&_g_memoryManager)->Deallocate(p);',
                    '_g_memoryManager.Deallocate(p);', 2)
        text = edit(text, 'accumulators = new AccumPointerInit[DAT_011f916c];',
                    '::FnvAccumulator::shadows = new NiPointer<BSShaderAccumulator>[DAT_011f916c];')
        text = edit(text, 'accumulators[index] = new AccumulatorInit(99, 1, 759);',
                    '::FnvAccumulator::shadows[index] = new BSShaderAccumulator(BSShaderManager::BRCM_NORMAL, 1, 759);')
        text = block(text, 'extern "C" NiTexture* DAT_011f95ec;', 'struct PropHelper\n', '''
#include "BSShaderAccumulator.h"

static_assert(sizeof(BSShaderAccumulator) == 0x280);
static_assert(sizeof(NiPointer<BSShaderAccumulator>) == 4);
NiPointer<BSShaderAccumulator>* FnvAccumulator::shadows = nullptr;
bool DAT_011f91c6 = false;
NiFixedString* DAT_011f94bc = nullptr;

// Keep this unit's existing NiTexture and NiShader operators independent.
template <> inline NiPointer<BSShaderAccumulator>&
NiPointer<BSShaderAccumulator>::operator=(BSShaderAccumulator* value)
{
    if (m_pObject != value) {
        if (m_pObject)
            m_pObject->DecRefCount();
        m_pObject = value;
        if (value)
            value->IncRefCount();
    }
    return *this;
}

// @fnv 0x00b540f0
BSShaderAccumulator* FnvAccumulator::NextShadow()
{
    return shadows[DAT_011f9168++].m_pObject;
}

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
        text = edit(text, 'extern bool DAT_011f91c6;\n', '')
        text = block(text, 'extern int* DAT_011f9170;\n', 'struct FUN_00b58110_Class\n', '')
        text = block(text, 'extern int DAT_011f95ec;', 'struct FUN_00b54620_This', '')
        text = edit(text, 'reinterpret_cast<NiPointer<NiRefObject>&>(DAT_011f95ec) = 0;',
                    '::BSShaderManager_SetAccumulator(nullptr);')
    elif path == SHADER + 'shadowscenelight.cpp':
        text = edit(text, 'extern BSShaderAccumulator* __cdecl PopNextInt();\n', '')
        text = edit(text, 'PopNextInt()', '::FnvAccumulator::NextShadow()')
    elif path == SHADER + 'distantlodshaderproperty.cpp':
        text = edit(text, 'extern unsigned char DAT_011f91c6;\n', '')
    elif path == STAGING + 'blk_00b60000_o2.cpp':
        text = edit(text, 'extern void* DAT_011f94bc;\n', '')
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
        # 0086E112 and 00873FEE both read the global NiRenderer, not a
        # texture map or the separate owning renderer slot at 011C73B4.
        text = edit(text, 'extern DataObject* NiXenonRenderer_GetRenderer();\n', '')
        text = edit(text, 'ViewNode* NiXenonRenderer_GetRenderer();\n', '')
        for arg in ('void*', 'ViewNode*'):
            text = edit(text, f'    void NiTexturingProperty_Map_SetTexture({arg});\n', '')
        call = 'NiXenonRenderer_GetRenderer()->NiTexturingProperty_Map_SetTexture'
        text = edit(text, call + '(BSShaderManager_GetAccumulator());',
                    '::FnvAccumulator::SetRendererAccumulator(::FnvAccumulator::Get());')
        text = edit(text, call + '(m_88.Modelloader_GetReferencedThis());',
                    '::FnvAccumulator::SetRendererAccumulator('
                    'reinterpret_cast<BSShaderAccumulator*>(m_88.Modelloader_GetReferencedThis()));')
        text = '#include "fnv_win32_renderer_accumulator.h"\n' + text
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


def accumulator_lifetime(text, path):
    if path == 'include/BSShaderAccumulator.h':
        text = edit(text, '#include "NiColorA.h"', '#include "NiColorA.h"\n#include "fnv_win32_accumulator_members.h"')
        # B6610A initializes each sun query before the list members. In
        # particular, only the one-byte pending flag is written at +4.
        text = edit(text, '    struct RenderQueryState\n    {\n', '''    struct RenderQueryState
    {
        RenderQueryState() : m_pRenderQuery(nullptr), m_bQueryPending(false),
            m_fQueryValue(0), m_uiQueryFlags(0), m_uiQueryResult(0) {}
''')
        text = block(text, '    struct BSTPersistentList_NiTPointerAllocator_unsigned_int__NiGeometry___\n',
                     '    struct BSShaderProperty__RenderPass\n', '')
        text = edit(text, 'BSTPersistentList_NiTPointerAllocator_unsigned_int__NiGeometry___ pRendered',
                    'FnvAccumulator::GeometryCache pRendered', 2)
        text = edit(text, 'NiTPointerList<NiGeometry*> pVolumetricFogGeometry;',
                    'FnvAccumulator::BorrowedList<NiGeometry> pVolumetricFogGeometry;')
        text = edit(text, 'NiTPointerList<ReferenceVolume*> ReferenceVolumeList;',
                    'FnvAccumulator::BorrowedList<ReferenceVolume> ReferenceVolumeList;')
        text = edit(text, 'BSShaderProperty__RenderPass kAlphaRenderPass;', 'FnvAccumulator::AlphaPass kAlphaRenderPass;')
        return edit(text, 'NiCriticalSection BSCPSharedCrit;', 'FnvAccumulator::RoomLock BSCPSharedCrit;')
    if path != SHADER + 'bsshaderaccumulator.cpp':
        return text
    text = block(text, 'namespace fnv_00b656e0 {\n', 'namespace fnv_00b65c60 {',
                 '// End accumulator room-map destruction.\n\n')
    text = block(text, 'struct LocalCriticalSection\n', '#include <cstring>\ntemplate <>\ninline NiTMapBase',
                 'void* __cdecl _NiMalloc_00aa1070(unsigned);\n')
    text = block(text, 'struct FUN_00b660d0 : NiAlphaProperty\n',
                 'void __cdecl BSShaderAccumulator_FinishAccumulating_Interface(',
                 '#include "fnv_win32_accumulator_lifetime.inl"\n\n')
    text = edit(text, 'struct RenderQueryVolume\n{', 'class ReferenceVolume\n{\npublic:')
    text = edit(text, 'RenderQueryVolume', 'ReferenceVolume', 3)
    return ('#define FNV_X86_POINTER_DEFAULT\n#define FNV_X86_POINTER_DTOR\n'
            '#define FNV_X86_POINTER_ASSIGN\n' + text)
