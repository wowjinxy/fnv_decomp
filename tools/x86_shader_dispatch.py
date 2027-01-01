"""PC shader inheritance. Keep the matching and x64 sources separate."""
from x86_doors import block, edit
from x86_shader_devices import DX, INTERFACE

MAIN = 'src/gamebryo2.2/corelibs/nimain/'
SHADER = DX + 'nid3dshader.cpp'
OVERRIDES = '''    bool SetupGeometry(NiGeometry*) override;
    unsigned GetGeometryRenderCount(NiGeometry*, const NiSkinInstance*, NiGeometryBufferData*,
        const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&) override;
    unsigned UpdateGeometryEffects(NiGeometry*, const NiSkinInstance*, NiGeometryBufferData*,
        const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&) override;
    unsigned RenderPartitionedSkinGeometry(NiGeometry*, const NiSkinInstance*, const NiSkinPartition::Partition*,
        NiGeometryBufferData*, const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&) override;
    unsigned RenderPartitionedGeometry(NiGeometry*, const NiSkinInstance*, const NiSkinPartition::Partition*,
        NiGeometryBufferData*, const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&) override;
    NiGeometryBufferData* vPrepareGeometryForRendering(NiGeometry*, const NiSkinPartition::Partition*,
        NiGeometryBufferData*, const NiPropertyState*) override;
    unsigned RenderUnpartitionedGeometry(NiGeometry*, const NiSkinInstance*, NiGeometryBufferData*,
        const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&) override;
    int HasPasses() override;
    int GetMaxPasses() override;
    bool SetUsesVertexShader(bool) override;
    NiD3DShaderDeclaration* SelectVertexDeclaration() override;
    void UseShaderDeclaration(NiD3DShaderDeclaration*) override;
    void UnloadShader() override;
    bool IsShaderAvailable() override;
    bool CanRenderGeometry() override;
    bool IsShaderSupported() override;
    bool IsShaderValid() override;'''


def shader_dispatch(text, path):
    if path == DX + 'niconsolerenderer.cpp':
        # E75310 is a shader registration, not a BSBatchRenderer alpha list.
        return block(text, 'struct BSBatchRenderer__GeometryGroup;',
                     'void _delete(void*, unsigned int);', '')
    if path == DX + 'nid3dhlslpixelshader.cpp':
        # This unit emits the shared non-const NiFixedString::Exists reader too.
        text = edit(text, 'extern char* DAT_0109b220;\n', '', 2)
        return edit(text, '!= DAT_0109b220', '!= NiGlobalStringTable::ms_pcEmptyString', 4)
    if path == 'include/NiShader.h':
        for method in ('SetupGeometryShader', 'UpdateGeometryEffects'):
            text = edit(text, 'virtual void ' + method + '(', 'virtual unsigned int ' + method + '(')
        for method in ('StreamCanSkip', 'SetUsesVertexShader'):
            text = edit(text, 'virtual void ' + method + '(', 'virtual bool ' + method + '(')
        return text
    if path == 'include/NiD3DShaderInterface.h':
        return edit(text, 'HandleResetDevice(void* pkShaderDecl)', 'HandleResetDevice()')
    if path == 'include/NiD3DShader.h':
        return edit(text, '    virtual void ResetPasses();', '    virtual void ResetPasses();\n' + OVERRIDES)
    if path == MAIN + 'nishader.cpp':
        # The NiAVObject assignment is an independent instantiation; keep
        # that out of the shader provider without losing its full-game owner.
        text = block(text, '// @fnv 0x00a8f3d0', '#pragma optimize("", off)',
                     '#include "fnv_win32_shader_base.inl"\n\n')
        return block(text, 'extern int DAT_0109f584;', '// @fnv 0x00a8f3e0', '')
    if path == INTERFACE:
        text = block(text, 'extern int vftable_NiRefObject;', 'void NiShaderFactory_ReleaseAllShaders();', '')
        offset = text.index('extern int DAT_010ef39c;')
        end = text.index('#include "fnv_win32_shader_devices.h"', offset)
        if text[offset:end].count('extern int DAT_010ef39c;') != 2:
            raise ValueError('Expected both interface destructor forms')
        text = text[:offset] + '#include "fnv_win32_shader_interface.inl"\n\n' + text[end:]
        return text
    if path == DX + 'niconsoleerrorshader.cpp':
        return edit(text, 'extern int DAT_0126f74c;', 'extern NiD3DPass* DAT_0126f74c;')
    if path == SHADER:
        text = block(text, 'struct GroupStandIn\n', 'unsigned int __fastcall SetupGeometryShader(',
                     '#include "BSRenderStateGroup.h"\n\n')
        text = edit(text, 'GroupStandIn* pGroup = reinterpret_cast<GroupStandIn*>(shader->m_pkRenderStateGroup);',
                    'auto* pGroup = shader->m_pkRenderStateGroup;')
        text = edit(text, 'void __fastcall NiD3DRenderStateGroup_RestoreRenderStates(void*);\n', '')
        text = edit(text, '''    void* decl = shader->m_pkRenderStateGroup;
    if (decl)
        NiD3DRenderStateGroup_RestoreRenderStates(decl);''',
                    '''    if (shader->m_pkRenderStateGroup)
        shader->m_pkRenderStateGroup->RestoreRenderStates();''')
        text = block(text, 'extern char* g_pcNullStringHandle;', 'struct RenderState\n',
                     '''#include "fnv_win32_shader_cleanup.inl"

// @fnv 0x00e806c0
NiD3DShader::~NiD3DShader() throw()
{
    ReleaseShaderBindings(*this);
}

''')
        text = block(text, 'extern "C" void __cdecl FUN_00e81a90();',
                     'struct FnvCpu_FUN_00eea530_CpuObject', '')
        return '#define FNV_X86_POINTER_DEFAULT\n' + text + '\n#include "fnv_win32_shader_dispatch.inl"\n'
    # A62660 also returns the name of NiExtraData. No shader cast there.
    if path == 'src/fallout_shared/bipedanim_o2_variant.cpp':
        return edit(text, '((NiShader*)pkExtra)->GetFilename()', 'pkExtra->m_kName', 2)
    if path == MAIN + 'niobjectnet.cpp':
        text = edit(text, '((NiShader*)pkExtra)->GetFilename()', 'pkExtra->m_kName')
        return edit(text, '((NiShader*)m_ppkExtra[sMiddle])->GetFilename()', 'm_ppkExtra[sMiddle]->m_kName')
    return text
