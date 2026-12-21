"""Native owners for WinMain's pause and render-target shutdown calls."""

import re

from x64_startup_tasks import replace_region


def port_decal_manager(source, path):
    # 0x0049fef0 is the decal singleton. 0x00476c00 is the unrelated RNG.
    if path == 'src/bscore/bsrandom.inl':
        return source[:source.index('#include "bsrandom_singleton.h"')]
    if path == 'src/bscore/bsrandom.cpp':
        return replace_region(source, '#include "bsrandom_precipitation.h"', '// Advances the Mersenne Twister state')
    if path == 'src/fallout/ai/processlists.cpp':
        return source.replace('    bsrandom_singleton::MersenneTwister::GetRandomGenerator();\n', '')
    if path == 'src/staging/blk_00480000_od.cpp':
        source = replace_region(source, 'struct FUN_0049fe20_class', 'template <int N> struct EndianSizeTag')
        source = replace_region(source, 'struct bsrandom_singleton\n{', '// @fnv 0x00481090')
        return replace_region(source, '// FUN_0049fe20 --', 'namespace fnv_00486ca0 {')
    if path == 'src/staging/blk_004a0000_od.cpp':
        source = replace_region(source, 'struct Query4a4', 'struct Target004a4d40')
        source = replace_region(source, 'struct GOHelper\n{', '// pdb: class Date, size 0x4')
        return replace_region(source, 'struct FUN_004a2cf0_M', 'struct ObstacleBase')
    if path == 'src/staging/blk_004a0000_o2_od_oy_noo2_variant.cpp':
        source = replace_region(source, 'struct ImpactTask\n{', '// @fnv 0x004a2d50',
                                '#include "NiRefObject.h"\n#include "fnv_decal_manager.h"\n')
        source = source.replace('ImpactTask::BGSDecalEmitter_Update()', 'BGSDecalEmitter::BGSDecalEmitter_Update()')
        source = source.replace('    if (!reference.Modelloader_GetReferencedThis()->',
                                '    auto* data = reinterpret_cast<Ref*>(particle.m_pObject);\n    if (!data || !data->')
        return source.replace('reference.Modelloader_GetReferencedThis()', 'data')
    if path == 'src/fallout_shared/bgsdecalmanager_o2_variant_od_oy_noo2_variant.cpp':
        return replace_region(source, '#include "bgsdecalmanager_decls.h"', '#include <xmmintrin.h>',
                              '#include "fnv_native_decals.inl"\n')
    if path == 'src/fallout_shared/bgsdecalmanager_types_BGSDecalManager.h':
        return '#include "fnv_decal_manager.h"\n'
    if path == 'include/BSTempEffect.h':
        return source.replace('    void IncRefCount();\n    void DecRefCount();', '')
    if path == 'src/fallout_shared/tempeffects/bstempeffectsimpledecal.cpp':
        return replace_region(source, 'struct DecalTextureObject', 'struct DecalNode;', '''#include "fnv_d3d9_query.h"
bool BSTempEffectSimpleDecal::ReleaseTextureObject()
{
    if (!pOcclusionQuery || !pOcclusionQuery->GetResult(iCurrentOcclusionResult, false))
        return false;
    delete pOcclusionQuery;
    pOcclusionQuery = nullptr;
    return true;
}

''')
    if path == 'src/generated/global_object_initializers.cpp':
        return source.replace('GlobalObject_00633c90 g_011c58e0(0);', '')
    if path != 'src/fallout_shared/bgsdecalmanager.cpp':
        return source
    source = replace_region(source, '    if (reinterpret_cast<BSSimpleArray<ParentSpaceNode, 1024>*>(&m_kSimpleDecalList)',
                            '            if (decal != 0)', '''    if (!m_kSimpleDecalList.empty() && NiRenderer::ms_pRenderer)
    {
        auto* renderer = NiRenderer::ms_pRenderer;
        renderer->StartScene();
        for (auto it = m_kSimpleDecalList.begin(); it != m_kSimpleDecalList.end();)
        {
            auto previous = it++;
            auto* decal = previous->m_pObject;
''')
    source = replace_region(source, '                    reinterpret_cast<DecalNiTPointerListBase<',
                            '                }\n            }\n        }\n        NiXenonRenderer_GetRenderer()->FinishScene();',
                            '                    m_kSimpleDecalList.erase(previous);\n')
    source = source.replace('NiXenonRenderer_GetRenderer()->FinishScene();', 'renderer->FinishScene();')
    source = replace_region(source, 'struct S004a03f0', '// @fnv 0x0049fff0')
    source = source.replace('((S004a03f0*)p)->BGSDecalManager_UpdateDecalEmitters();', 'p->UpdateDecalEmitters();')
    source = replace_region(source, 'struct StandIn\n{', '// Calls FUN_004a0f60')
    source = replace_region(source, 'struct StatefulObject\n{', 'class FUN_004a0f60_sub')
    source = replace_region(source, 'namespace fnv_004a1a50 {', 'namespace fnv_004a0330 {', '''// PC 0x004a1a50
void BGSDecalManager_AddEmitter(BGSDecalEmitter* emitter)
{
    if (emitter)
        BGSDecalManager::GetInstance()->BGSDecalEmitterList.push_back(emitter);
}

''')
    source = replace_region(source, 'namespace bsrandom_singleton {', 'struct FUN_004a3fe0_shell')
    source = replace_region(source, '// @fnv 0x004a3fe0', 'void __cdecl FUN_00ec6f20')
    # Keep the reconstruction-specific request helpers scoped to DecalAdd.
    source = source.replace('    m_bDecalsEnabled = true;', '    manager.m_bDecalRenderingEnabled = true;')
    first = source.index('void DecalManager::BGSDecalManager_AddDecal(')
    last = source.index('// 0x004a1a70', first)
    calls = re.sub(r'BGSDecalManager_Add(Geometry|Projected)DecalRecurse\(',
                   r'manager.BGSDecalManager_Add\1DecalRecurse(', source[first:last])
    source = source[:first] + calls + source[last:]
    source = replace_region(source, 'struct DecalManager\n{', '// Handles decal requests', '''} // namespace DecalAdd
// PC 0x004a3fe0
namespace DecalAdd { void AddDecal(BGSDecalManager&, DecalRequest*, int, bool); }
void FUN_004a3fe0_shell::TESObjectCELL_AddDecal(void* data, int type, char force)
{
    auto* request = static_cast<DecalAdd::DecalRequest*>(data);
    if (!request->pParent)
        request->pParent = reinterpret_cast<DecalAdd::DecalNode*>(this);
    DecalAdd::AddDecal(*BGSDecalManager::GetInstance(), request, type, force != 0);
}

namespace DecalAdd {
''')
    source = source.replace('void DecalManager::BGSDecalManager_AddDecal(', 'void AddDecal(BGSDecalManager& manager, ')
    return source.replace('extern "C" int DAT_011c57e4;', 'extern int DAT_011c57e4;')


def port_render_targets(source, path):
    # <list> brings in the CRT declarations. Do not redeclare operator
    # delete with C linkage or override the Win32 math inlines.
    if path in ('src/staging/blk_00b40000_o2.cpp', 'src/staging/blk_00b80000_o2.cpp',
                'src/staging/blk_00bc0000_o2.cpp', 'src/staging/blk_00b60000_o2.cpp'):
        source = re.sub(r'(?m)^extern "C" void __cdecl operator delete\(void\*[^;\n]+;', '', source)
        if path == 'src/staging/blk_00bc0000_o2.cpp':
            source = re.sub(r'(?m)^inline float (?:tanf|sqrtf)\(float \w+\)\n{\n[^{}]*\n}', '', source)
            source = '#include <cmath>\n' + source
    if path == 'include/NiRenderedTexture.h':
        return source.replace('    virtual int vf41();', '''    const NiRTTI* GetRTTI() const override;
    unsigned GetWidth() override;
    unsigned GetHeight() override;
    virtual Ni2DBuffer* vf41();''')
    if path == 'include/NiRenderedCubeMap.h':
        source = source.replace('    void __thiscall ReleaseReference_00ee82b0();', '''    const NiRTTI* GetRTTI() const override;
    unsigned GetWidth() override;
    unsigned GetHeight() override;''')
        return source.replace('void* m_ppCubeMapFaces[6];', 'NiPointer<Ni2DBuffer> m_ppCubeMapFaces[6];')
    if path == 'src/gamebryo2.2/corelibs/nimain/nirenderedcubemap.cpp':
        return '#include "fnv_native_rendered_texture.inl"\n'
    if path == 'src/gamebryo2.2/corelibs/niconsolerenderer/niconsolepersistentsrctexturerendererdata.cpp':
        return source.replace('void* pkFace = pkTexture->m_ppCubeMapFaces[i];',
                              'void* pkFace = pkTexture->m_ppCubeMapFaces[i].m_pObject;')
    if path == 'src/fallout_shared/renderer.cpp':
        return 'extern unsigned char DAT_011f9183;\n' + source.replace('extern unsigned char DAT_011f9183;', '')
    if path == 'src/bsmenu/tileimage.cpp':
        source = replace_region(source, 'class TextureReceiver\n{', '// pdb: class TaskQueueInterface',
                                '#include "fnv_render_cleanup.h"\n#include "BSRenderedTexture.h"\n')
        return replace_region(source, 'void TileImage::UpdateTileImage()', '// @fnv 0x00a1f6e0', '''NiRenderedTexture* FnvStartup::GetMenuBGTexture()
{
    auto* background = GetMainTarget(MainTarget::MenuBackground);
    return background ? background->GetTexture(0) : nullptr;
}

''')
    if path == 'src/NiRenderedTexture.cpp':
        source = replace_region(source, '    Ni2DBuffer* oldBuffer =', '    texture->bForceD3DFormat =',
                                '    texture->m_spRenderTargetBuffer = buffer;\n')
        source = replace_region(source, '// Declarations needed', '// @fnv 0x00a7fbe0')
        return '#define FNV64_NIPOINTER_INLINE_BODIES\n' + source[:source.index('// @fnv 0x00be0b90')]
    if path == 'src/generated/global_object_initializers_o2.cpp':
        return re.sub(r'(?m)^GlobalObjectO2_00a7b610 (?:NiRenderedCubeMap_ms_RTTI|g_011f4ac4)\(.*?;', '', source)
    if path == 'src/bsshader/shadowscenelight.cpp':
        return source.replace('reinterpret_cast<NiPointer<Ni2DBuffer>&>(pTextureView->m_ppCubeMapFaces[face])',
                              'pTextureView->m_ppCubeMapFaces[face]')
    if path == 'include/BSTextureManager.h':
        source = '#include "fnv_render_target_pool.h"\n' + source
        return replace_region(source, '    typedef NiTPointerListBase<', '    BSRenderedTexture* ActivatePending();', '''
    void ReturnRenderedTexture(BSRenderedTexture*);
    void Update(bool menuMode);

private:
    using Ref = NiPointer<BSRenderedTexture>;
    FnvStartup::RenderTargetPool<BSRenderedTexture, Ref> pool;
    std::list<Ref> pending, active;
    NiPointer<NiDepthStencilBuffer> depth, other;
    BSRenderedTexture* Borrow(NiRenderer&, unsigned, unsigned, unsigned, int, int, int, unsigned, unsigned);
    BSRenderedTexture* CreateTarget(NiRenderer&, unsigned, unsigned, int, unsigned, unsigned, unsigned);

public:
''')
    if path == 'src/staging/blk_00c00000_o2.cpp':
        return replace_region(source, '// The shared texture header exposes', 'template <class T> inline bool operator==')
    if path == 'src/bsmenu/texture.cpp':
        return '#include "fnv_native_render_targets.inl"\n'
    if path == 'src/fallout_shared/tes_o2_variant.cpp':
        return source[:source.index('struct Item\n{')]
    if path == 'src/staging/blk_004a0000_od.cpp':
        return replace_region(source, 'extern int DAT_011f91a8;', 'extern "C" int DAT_011c61d0;')
    if path == 'src/generated/global_object_initializers.cpp':
        for address in ('011ded3c', '011dec64', '011deb38'):
            source = source.replace(f'GlobalObject_00633c90 g_{address}(0);', '')
        return source
    if path == 'src/bsshader/bsshadermanager_od_variant.cpp':
        return source.replace('extern "C" char* __cdecl strrchr(const char*, int);', '')
    if path == 'src/bsshader/bsshadermanager.cpp':
        return source.replace('extern "C" char* __cdecl strrchr(const char*, int);', '')
    if path == 'src/bsshader/distantlodshaderproperty.cpp':
        source = '#include "BSTextureManager.h"\n#include "NiRenderer.h"\n' + source
        source = source.replace('extern S_A* DAT_011f91a8;', 'extern BSTextureManager* DAT_011f91a8;')
        source = source.replace('DAT_011f91a8->Release();', 'delete DAT_011f91a8;').replace('new S_A;', 'new BSTextureManager;')
        source = source.replace('extern unsigned int DAT_011f9508;', '')
        return source.replace('DAT_011f9508', 'NiRenderer::ms_pRenderer').replace(
            'DAT_011f91a8->BSTextureManager_PrecreateTextures', 'DAT_011f91a8->PrecreateTextures')
    if path == 'src/bsshader/bstexturemanager_o2_variant.cpp':
        source = replace_region(source, 'struct FUN_00b6dd00_Item', 'extern "C" void* __cdecl fnv_zlib_memset')
        source = replace_region(source, 'struct BstexturemanagerRendererDataView', 'extern bool DAT_011f9194;',
                                '#include "BSTextureManager.h"\n#include "BSRenderedTexture.h"\n')
        source = replace_region(source, 'class RenderTargetManager\n{', '    if (eFormat && !(uiFlags & 8))', '''
BSRenderedTexture* BSTextureManager::Borrow(NiRenderer& renderer, unsigned uiWidth, unsigned uiHeight,
    unsigned uiFlags, int eFormat, int usage, int kind, unsigned samples, unsigned offset)
{
    auto* screen = renderer.GetDefaultBackBuffer();
    if (!screen)
        return nullptr;
''')
        return source[:source.index('    RTNode* kPos =')] + '''
    return pool.Borrow(uiWidth ? uiWidth : screen->GetWidth(), uiHeight ? uiHeight : screen->GetHeight(),
        eFormat, usage, uiFlags, kind, [&] {
            const bool both = uiWidth && uiHeight;
            return CreateTarget(renderer, both ? uiWidth : screen->GetWidth(),
                both ? uiHeight : screen->GetHeight(), eFormat, uiFlags, samples, offset);
        });
}
'''
    if path == 'src/staging/blk_00b60000_o2.cpp':
        # NiPointer's first include must see this unit's inline-body opt-in.
        first = '#include "../../include/NiPointer.h"'
        source = source.replace(first, first + '\n#include "BSTextureManager.h"\n#include "BSRenderedTexture.h"\n'
                                              '#include "NiRenderer.h"\n#include "Ni2DBuffer.h"')
        source = replace_region(source, 'struct TexPrefs_b6d170', 'struct FUN_00b6f480_cls', 'extern NiRenderer* DAT_011f9508;\n')
        source = replace_region(source, 'struct TargetGroup\n{', 'int __cdecl NiDX9Renderer_GetMultiSampleType(int);')
        source = source.replace('                GroupDispatch* dispatch = reinterpret_cast<GroupReceiver*>(renderer)->dispatch;', '')
        source = source.replace('(dispatch->group(renderer, dispatch))->Width(0)', 'renderer->GetDefaultBackBuffer()->GetWidth()')
        source = re.sub(r'(?m)^extern "C" (?:void __cdecl operator delete|__declspec\(dllimport\) void __stdcall (?:Enter|Leave)CriticalSection)\(.*?;', '', source)
        source = source.replace('LeaveCriticalSection((B6B330CriticalSection*)renderer->m_kRendererLock);',
                                'renderer->NiXenonRenderer_UnlockRenderer();')
        source = source.replace('void __stdcall GetRenderTargetDesc(RenderConfigSurface* renderer,', 'void GetRenderTargetDesc(NiRenderer* renderer,')
        source = source.replace('            TargetGroup* pHeightGroup = renderer->Group();\n            TargetGroup* pWidthGroup = renderer->Group();', '')
        source = source.replace('pHeightGroup->Height(0)', 'renderer->GetDefaultBackBuffer()->GetHeight()')
        source = source.replace('pWidthGroup->Width(0)', 'renderer->GetDefaultBackBuffer()->GetWidth()')
        for axis in ('Width', 'Height'):
            for query in (f'Group()->{axis}(0)', f'NiDX9Renderer_GetScreen{axis}()'):
                source = source.replace('renderer->' + query, 'renderer->GetDefaultBackBuffer()->Get' + axis + '()')
        source = replace_region(source, 'struct PooledRenderTarget;', 'extern __declspec(thread) int g_tlsMemContext;')
        source = replace_region(source, 'namespace fnv_00b6b380 {', 'struct Mode200\n{')
        return replace_region(source, 'struct Surface051\n{', 'typedef NiRefObject B61Ref;', '''
extern bool DAT_011f941e, DAT_011f941f, DAT_011f9420;
// 0x00b6e450: pre-warm the scratch targets before seeding the four
// persistent water and canopy buckets.
void BSTextureManager::PrecreateTextures(NiRenderer* renderer)
{
    if (!renderer || !renderer->GetDefaultBackBuffer())
        return;
    auto acquire = [&](int kind) { return CreateRenderTargetTexture(renderer, kind, 0, nullptr, 0); };
    BSRenderedTexture* temp[13]{};
    unsigned count = 0;
    if (DAT_011f941e)
    {
        for (unsigned side : {1u, 1u, 1u, 4u, 16u, 64u})
            temp[count++] = Borrow(*renderer, side, side, side == 1 ? 36 : 38, 0x71, 0, -1, 0, 0);
        for (int type : {2, 0, 4})
            temp[count++] = acquire(type);
        if (DAT_011f941f && DAT_011f9420)
            temp[count++] = acquire(1);
    }
    for (int type : {3, 6, 6})
        temp[count++] = acquire(type);
    for (unsigned i = 0; i < count; ++i)
        ReturnRenderedTexture(temp[i]);
    for (int type : {17, 9, 22, 19})
        if (auto* target = acquire(type))
        {
            target->iAliasedType = type;
            ReturnRenderedTexture(target);
        }
}

''')
    return source


def port_main_targets(source):
    source = source.replace('Receiver86* __cdecl BSShaderManager_GetTextureManager();', '')
    source = replace_region(source, '                if (g_011ded3c.Modelloader_GetReferencedThis())',
                            '                FnvTasks::SetActive(false);', '                FnvStartup::ReturnMainTargets();\n')
    source = source.replace('BSShaderManager_GetTextureManager()->BSTextureManager_Update(Main_WorldRootCamera(), DAT_011dea2b);',
                            'if (auto* manager = ::BSShaderManager_GetTextureManager()) manager->Update(DAT_011dea2b);')
    source = source.replace('        BSShaderManager_GetTextureManager((const char*)g_011ded3c)->AddRenderedTexture();\n'
                            '        *(NiPointer<NiNode>*)&g_011ded3c = (NiNode*)0;',
                            '        FnvStartup::ReturnMainTarget(FnvStartup::MainTarget::MenuBackground);')
    source = source.replace('(const char*)g_011ded3c', 'FnvStartup::GetMainTarget(FnvStartup::MainTarget::MenuBackground)')
    source = source.replace('ImageSpaceManager_RenderEffect(int, ::NiRenderer*, const char*, unsigned int,',
                            'ImageSpaceManager_RenderEffect(int, ::NiRenderer*, ::BSRenderedTexture*, ::BSRenderedTexture*,')
    source = source.replace('abMultiSampleEnabled ? 0u : (unsigned int)apDestination', 'abMultiSampleEnabled ? nullptr : apDestination')
    source = replace_region(source, '    if (g_011ded3c.Get())', '    Modifier* mem = (Modifier*)InterfaceManager_GetSingleton()', '''    FnvStartup::ReturnMainTarget(FnvStartup::MainTarget::MenuBackground);
    auto* background = FnvStartup::BorrowMainTarget(FnvStartup::MainTarget::MenuBackground, 6);
    auto* screen = ::NiRenderer::ms_pRenderer ? ::NiRenderer::ms_pRenderer->GetDefaultBackBuffer() : nullptr;
    if (!background || !screen || !background->GetWidth(0) || !background->GetHeight(0))
    {
        FUN_004ea970()->MTRenderingSystem_SetThreadStage(0, 0x17);
        FUN_004ea970()->MTRenderingSystem_WaitOnThreadStage(1, 0x17);
        FUN_004ea970()->MTRenderingSystem_WaitForThreads();
        FnvStartup::ReturnMainTarget(FnvStartup::MainTarget::MenuBackground);
        DAT_011dea29 = false;
        Object___imp__LeaveCriticalSection_Thunk();
        NiXenonRenderer_GetRenderer()->NiXenonRenderer_UnlockRenderer();
        unk9c = false;
        DAT_011ad884 = menu;
        return;
    }
    if (screen->GetWidth() != background->GetWidth(0) || screen->GetHeight() != background->GetHeight(0))
    {
        float x = BSMIN(float(screen->GetWidth()) / float(background->GetWidth(0)), 1.0f);
        float y = BSMIN(float(screen->GetHeight()) / float(background->GetHeight(0)), 1.0f);
        Main_WorldRootCamera()->FUN_00712e60(Rect(0, x, y, 0));
    }
    else if (DAT_011f9426)
        Main_WorldRootCamera()->FUN_00712e60(DAT_011ad840);
''')
    source = source.replace('void Main_DrawWorld(MenuTarget*, int, bool);', 'void Main_DrawWorld(::BSRenderedTexture*, int, bool);')
    source = source.replace('Main_DrawWorld(g_011ded3c.Get(), 0, old);', 'Main_DrawWorld(background, 0, old);')
    source = source.replace('            DAT_011dec64.FUN_0066b0d0(BSShaderManager_GetTextureManager(NiXenonRenderer_GetRenderer(), 45, 0, 0, 0)->BSTextureManager_BorrowRenderedTexture());',
                            '            FnvStartup::BorrowMainTarget(FnvStartup::MainTarget::RenderedMenu, 45);')
    source = source.replace('virtual void Draw(RenderNode*, bool, int);','virtual void Draw(::BSRenderedTexture*, bool, int);')
    source = source.replace('Interface_Click(int, int);', 'Interface_Click(int, ::BSRenderedTexture*);')
    source = source.replace('''    if (DAT_011dec64.Modelloader_GetReferencedThis())
    {
        BSShaderManager_GetTextureManager(DAT_011dec64.Modelloader_GetReferencedThis())->BSTextureManager_ReturnRenderedTexture();
        DAT_011dec64.FUN_0066b0d0(0);
    }''', '    FnvStartup::ReturnMainTarget(FnvStartup::MainTarget::RenderedMenu);')
    source = source.replace('        BSShaderManager_GetTextureManager()->BSTextureManager_ReturnRenderedTexture(DAT_011deb38.Modelloader_GetReferencedThis());\n'
                            '        DAT_011deb38.FUN_0066b0d0(0);', '        FnvStartup::ReturnMainTarget(FnvStartup::MainTarget::Vats);')
    source = source.replace('            g_011deb38 = BSShaderManager_GetTextureManager()->CreateRenderTargetTexture(reinterpret_cast<::NiRenderer*>(NiXenonRenderer_GetRenderer()), 0x2f, 0, 0, 0);',
                            '            FnvStartup::BorrowMainTarget(FnvStartup::MainTarget::Vats, 47);')
    source = source.replace('PrepareEffect(void*, BSShaderAccumulator*,', 'PrepareEffect(void*, ::BSRenderedTexture*,')
    for old in ('unsigned int', 'const char*'):
        source = source.replace('FOVATSEffectManager_DrawTargetToTexture(' + old + ',',
                                'FOVATSEffectManager_DrawTargetToTexture(::BSRenderedTexture*,')
    for old in ('(unsigned int)*(Flt*)&g_011deb38', '(const char*)g_011deb38'):
        source = source.replace(old, 'FnvStartup::GetMainTarget(FnvStartup::MainTarget::Vats)')
    for addr, key in (('011deb38', 'Vats'), ('011ded3c', 'MenuBackground'), ('011dec64', 'RenderedMenu')):
        access = f'FnvStartup::GetMainTarget(FnvStartup::MainTarget::{key})'
        for prefix in ('DAT_', 'g_'):
            read = prefix + addr + '.Modelloader_GetReferencedThis()'
            source = source.replace(read + '->BSRenderedTexture_GetTexture(0)', f'({access} ? {access}->GetTexture(0) : nullptr)')
            source = source.replace(read, access)
    return source


def port_screen_size(source):
    if 'Renderer_GetScreenWidth' not in source and 'Renderer_GetScreenHeight' not in source:
        return source
    # Remove only free-function prototypes. The PC definitions stay in
    # blk_004c0000_od.cpp, and unrelated NiDX9Renderer_GetScreen* methods stay local.
    source = re.sub(r'(?m)^(?:extern )?(?:int|unsigned(?: int)?) (?:__cdecl )?'
                    r'Renderer_GetScreen(?:Width|Height)\((?:void)?\);[ \t]*\n', '', source)
    source = source.replace('CreditsCreateDetail::Renderer_GetScreen', '::Renderer_GetScreen')
    if re.search(r'\bRenderer_GetScreen(?:Width|Height)\(', source):
        source = '#include "fnv_screen_size.h"\n' + source
    return source


def port_render_cleanup(source, path):
    source = port_screen_size(source)
    source = port_decal_manager(source, path)
    source = port_render_targets(source, path)
    if path == 'include/FOVATSEffectManager.h':
        source = source.replace('class FOVATSEffectManager\n{', 'class RenderQuery;\nclass FOVATSEffectManager\n{')
        source = source.replace('unsigned int auiMultiTargetValue12C[16];', 'RenderQuery* queries12C[16]{};')
        source = source.replace('unsigned int auiMultiTargetValue16C[16];', 'RenderQuery* queries16C[16]{};')
        return source.replace('    FOVATSEffectManager();', '    void ClearQueries();\n    FOVATSEffectManager();')
    if path == 'include/InterfaceManager.h':
        return source.replace('    void Init(bool);', '    void Init(bool);\n    void InitSecond();')
    if path == 'src/fallout_shared/globalfunc.cpp':
        # PC 0x004b7210: this is a non-creating accessor, also called by BookMenu.
        source = source.replace('void* __cdecl InterfaceManager_GetSingleton(void);', '')
        return replace_region(source, 'namespace fnv_004b7210 {', '}  // namespace fnv_004b7210',
                              '''class InterfaceManager;
InterfaceManager* DAT_011d8a80 = nullptr;
InterfaceManager* InterfaceManager_GetSingleton() { return DAT_011d8a80; }
''').replace('}  // namespace fnv_004b7210', '')
    if path == 'src/staging/blk_00860000_od.cpp':
        return source.replace('namespace fnv_004b7210 { struct UIRoot; UIRoot* InterfaceManager_GetSingleton(); }',
                              'class InterfaceManager;\nInterfaceManager* InterfaceManager_GetSingleton();').replace(
                                  'fnv_004b7210::InterfaceManager_GetSingleton();', '::InterfaceManager_GetSingleton();')
    if path == 'src/fallout/interface/interfacemanager.cpp':
        source = replace_region(source, 'struct Scratch\n{', 'extern float DAT_011d8a68;', '''// 0x00709fd0
extern InterfaceManager* DAT_011d8a80;
InterfaceManager* InterfaceManager::Instance() { return ::DAT_011d8a80; }
void InterfaceManager::Initialize(unsigned stage, bool initial)
{
    FnvInput::RefreshControllerConnection();
    if (!::DAT_011d8a80)
        ::DAT_011d8a80 = new InterfaceManager;
    auto* ui = ::DAT_011d8a80;
    if (stage == 1)
        ui->Init(initial);
    else if (stage == 2)
        ui->InitSecond();
    ui->byte020 = ui->byte021 = false;
}

''')
        return replace_region(source, 'namespace fnv_0070a0b0 {', 'struct FUN_0070acb0_s', '''// 0x0070a0b0
void InterfaceManager::Free()
{
    delete ::DAT_011d8a80;
    ::DAT_011d8a80 = nullptr;
}

''')
    if path == 'src/fallout/interface/interface.cpp':
        source = replace_region(source, 'namespace fnv_00705910 {', 'namespace fnv_00705990 {', '''// 0x00705910 / 0x00602170: return the embedded effect only after first init.
#include "fnv_render_cleanup.h"
FOVATSEffectManager* InterfaceManager::GetVATSEffect() { return &kVATSEffects; }
FOVATSEffectManager* FnvStartup::GetVatsEffect()
{
    auto* ui = InterfaceManager_GetSingleton();
    return ui && ui->bStateFlag0 ? ui->GetVATSEffect() : nullptr;
}

''')
        return replace_region(source, 'namespace fnv_00702330 {', '}  // namespace fnv_00702330',
                              '''namespace fnv_00702330 {
void Interface_Free()
{
    auto* ui = InterfaceManager_GetSingleton();
    if (ui && ui->bStateFlag0)
        InterfaceManager::Free();
}
''')
    if path == 'src/unmapped/debugtextmanager.cpp':
        return replace_region(source, 'struct QueryStub\n{', 'class C8027D0Map', '''// PC 0x008026b0
#include "fnv_render_cleanup.h"
#include "fnv_d3d9_query.h"
#include "FOVATSEffectManager.h"
void FOVATSEffectManager::ClearQueries()
{
    FnvStartup::ClearTargetQueries(abMultiTargetFlags, queries12C, queries16C);
}
void FnvStartup::ClearVatsQueries()
{
    if (auto* effect = GetVatsEffect())
        effect->ClearQueries();
}

''')
    if path == 'src/fallout/misc/main.cpp':
        source = '#include "fnv_render_cleanup.h"\n#include "Ni2DBuffer.h"\n' + port_main_targets(source)
        source = source.replace('FUN_0049fef0()->BGSDecalManager_ClearPendingQueries();', 'FnvStartup::ClearDecalQueries();')
        source = source.replace('FUN_0049fef0()->BGSDecalManager_UpdateDecals();', 'FnvStartup::UpdateDecals();')
        return source.replace('Interface_GetVATSEffect()->VATSEffect_FreeOcclusionQueries();',
                              'FnvStartup::ClearVatsQueries();')
    return source
