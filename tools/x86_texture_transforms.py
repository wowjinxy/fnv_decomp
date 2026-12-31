"""Connect the five Win32 texture-effect transforms to the real stage."""
from x86_doors import block, edit

DX = 'src/gamebryo2.2/corelibs/niconsolerenderer/'
SHADER = DX + 'nid3dshader.cpp'
FRAGMENT = DX + 'niconsolefragmentshader.cpp'
DECLS = DX + 'nid3dshader_decls.h'
NAMES = ('SetShadowWorldView', 'NiD3DShader_PackWorldPerspectiveEffect',
         'UpdateWorldViewMatrix', 'SetWorldViewFromShadow', 'SetWorldViewMatrix')

DISPATCH = '''
static_assert(offsetof(TextureProperty, active) == 0x9c);
static_assert(offsetof(TextureProperty, rotation) == 0xf4);
static_assert(offsetof(TextureProperty, translation) == 0x118);
static_assert(offsetof(TextureProperty, data) == 0x124);
static_assert(offsetof(TextureProperty, format) == 0x128);
static_assert(offsetof(TextureProperty, dimension) == 0x12c);
static_assert(offsetof(TextureProperty, transformIndex) == 0x134);

// 00E8D3D0: the caller has already selected the effect.
static void __cdecl DispatchByIndex(const TextureProperty* effect, BeamStage* stage,
                                    bool save, const ModelRendererView* renderer)
{
    g_textureTransforms[effect->transformIndex](&effect->rotation, &effect->translation,
                                                stage, save, renderer);
}

'''

SAVED = '''
// 00E8D3A0: a value must exist and come from the saved slot.
static bool SavedTexCoordIndex(const BeamStage* stage)
{
    int value = 0;
    bool saved = false;
    return stage->m_pTextureState->GetSlotValue(11, &value, &saved) && saved;
}

'''


def texture_transforms(text, path):
    if path == DECLS:
        text = block(text, 'extern void (*DAT_0126f738)();', 'extern char DAT_010ef37c;',
                     '#include "fnv_win32_texture_transforms.h"\n')
        for name in NAMES:
            text = edit(text, f'void {name}();', '')
        return text
    if path == SHADER:
        text = edit(text, '#include "nid3dshader_decls.h"',
                    '#include "nid3dshader_decls.h"\nTextureTransform* g_textureTransforms[5];')
        for i, name in enumerate(NAMES):
            text = edit(text, f'DAT_{0x126f738 + 4*i:08x} = &{name};',
                        f'g_textureTransforms[{i}] = &{name};')
        text = block(text, 'struct ModelMatrix3\n', 'struct ViewMatrix\n', '')
        text = block(text, 'struct ModelXformState\n', 'extern unsigned int DAT_0126f0e4;', '''
struct ModelRendererView {
    unsigned char prefix[0xa40];
    ViewMatrix m_kSecondShadowMatrix;
};
static_assert(offsetof(ModelRendererView, m_kSecondShadowMatrix) == 0xa40);
static_assert(sizeof(ViewMatrix) == sizeof(BeamStage::m_transform));

''')
        text = edit(text, 'ModelXformState* pkState', 'BeamStage* pkState', 5)
        text = edit(text, 'pkState->m_pCurrentRenderState', 'pkState->m_pTextureState', 10)
        text = edit(text, 'pkState->m_bFlag5e', 'pkState->m_byte5e', 6)
        # Keep the original per-element arithmetic, writing the native float array.
        for var, count in [('kM', 4), ('M', 1)]:
            text = edit(text, f'ViewMatrix& {var} = pkState->m_kWorldView;',
                        f'float* {var} = pkState->m_transform;', count)
            for i in range(16):
                text = edit(text, f' {var}._{i//4+1}{i%4+1} =', f' {var}[{i}] =', count)
        return text
    if path != FRAGMENT:
        return text
    text = block(text, 'typedef void(__cdecl* DAT_0126f738_fn_t)', 'extern int EmptyFS;',
                 '#include "fnv_win32_texture_transforms.h"\n')
    text = block(text, 'struct FUN_00e8d3a0_sub\n', 'struct S_00e8d590_Obj\n', SAVED)
    text = block(text, '    unsigned int field0f4;', 'struct PropertyNode\n', '''
    ModelMatrix3 rotation;
    ModelPoint3 translation;
    void* data;
    unsigned int format, dimension, field130, transformIndex;
};
''' + DISPATCH)
    text = block(text, 'struct BeamTextureState\n', 'static __forceinline BinaryDataRecord* LookupStream(', '')
    text = edit(text, 'struct ShaderView : ShaderBaseView',
                'struct Geometry;\nstruct PropertyState;\nstruct ShaderView : ShaderBaseView')
    text = edit(text, '    void BindShaderInput(void*, void*, void*);',
                '    unsigned char prefix[0x18];\n    const ModelRendererView* renderer;\n'
                '    void BindShaderInput(BeamStage*, Geometry*, PropertyState*);')
    text = edit(text, 'BindShaderInput(entry, geometry->property, e);',
                'BindShaderInput(static_cast<BeamStage*>(entry), static_cast<Geometry*>(geometry->property),\n'
                '                                static_cast<PropertyState*>(e));')
    text = edit(text, 'void ShaderHost::BindShaderInput(Descriptor* descriptor,',
                'static_assert(offsetof(ShaderView, renderer) == 0x18);\n'
                'void ShaderView::BindShaderInput(BeamStage* descriptor,')
    text = edit(text, 'DispatchByIndex(texture, (unsigned int)descriptor, (unsigned int)descriptor->QueryFlagB(), field18);',
                'DispatchByIndex(texture, descriptor, SavedTexCoordIndex(descriptor), renderer);')
    for old, new in [('property', 'm_flags'), ('selector', 'm_uiTextureFormat'),
                     ('NiD3DTextureStage_GetTexCoordIndex()', 'GetTexCoordIndex()'),
                     ('state', 'm_pTextureState'), ('data', 'm_pkTexture')]:
        text = edit(text, 'descriptor->' + old, 'descriptor->' + new)
    return edit(text, 'descriptor->QueryFlagB()', 'SavedTexCoordIndex(descriptor)')
