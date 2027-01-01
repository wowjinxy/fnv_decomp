"""Win32: recover the common DX9 error shader behind the E90550..E90A7F views."""
from x86_doors import block, edit
from x86_shader_creators import HLSL


def error_shader(text, path):
    if path == 'include/NiRenderer.h':
        # E6E6E0 uses the intrusive reference at +4. NiShader, unlike NiObject,
        # has no scene streaming slots.
        text = edit(text, 'class NiScreenTexture;', 'class NiShader;\nclass NiScreenTexture;')
        return edit(text, 'NiObject* m_spErrorShader;', 'NiShader* m_spErrorShader;')
    if path == 'src/gamebryo2.2/corelibs/nimain/nirenderer.cpp':
        # The adjacent nimain/nishader.h owns two out-of-line cast helpers.
        return edit(text, '#include "fnv_native_renderer_lock.inl"',
                    '#include "../../../../include/NiShader.h"\n#include "fnv_native_renderer_lock.inl"')
    if path == 'include/NiDX9ErrorShader.h':
        return edit(text, '    virtual bool Initialize();', '''    NiDX9ErrorShader();
    ~NiDX9ErrorShader() override;
    const NiRTTI* GetRTTI() const override;
    bool Initialize() override;
    unsigned SetupGeometryShader(NiGeometry*, const NiSkinInstance*, NiGeometryBufferData*,
        const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&) override;
    unsigned RenderPartitionedSkinGeometry(NiGeometry*, const NiSkinInstance*, const NiSkinPartition::Partition*,
        NiGeometryBufferData*, const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&) override;

    static const NiRTTI ms_RTTI;
    NiD3DPass* m_pkPass; // +3C: borrowed from the pool

private:
    bool CreateShaderDeclaration();''')
    if path != HLSL:
        return text
    for begin, end in (
        ('struct GlobalObjectO2_00a7b610;', 'extern "C" void __cdecl NiD3DRenderState_InitShaderState();'),
        ('namespace fnv_00e90560 {', 'struct FUN_00e91060_shell\n'),
        ('void __fastcall NiDX9ErrorShader_CreateShaderDeclaration(void*);', 'extern int DAT_010f086c;'),
        ('struct NiD3DVertexDeclaration\n', 'struct CachedResource\n'),
        ('struct BeamTextureState\n', 'extern int DAT_010f086c;'),
        ('struct FUN_00e909e0_cls\n', 'namespace fnv_00e90b10 {'),
        ('extern "C" int __cdecl rand();', 'struct TextureFormatPreferences\n'),
    ):
        text = block(text, begin, end, '')
    return text + '\n#include "fnv_win32_error_shader.inl"\n'
