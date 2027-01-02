"""PC menu background: use actual NiTexturingProperty, map and texture ownership."""
from x86_doors import block, edit

MAIN = 'src/gamebryo2.2/corelibs/nimain/'
TRANSFORM = '#include "fnv_win32_map_transform.h"\n'


def texture_maps(text, path):
    if path == 'include/NiTexturingProperty.h':
        text = edit(text, '    NiTexturingProperty();', '''    NiTexturingProperty();
    const NiRTTI* GetRTTI() const override;
    enum NiProperty::Type GetType() const override;''')
        text = edit(text, 'void SetBaseTexture(void*);', 'void SetBaseTexture(NiTexture*);')
        text = edit(text, '    void FUN_004f3200(int);\n    void NiStencilProperty_SetStencilFailAction(int);\n', '')
        for kind in ('BumpMap', 'ParallaxMap'):
            signature = f'    {kind}() throw();'
            text = edit(text, signature, signature + '''
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    unsigned GetClassID() override;''')
        return edit(text, '    virtual ~Map();', '''    virtual ~Map();
    void SetTexture(NiTexture*);
    static void operator delete(void*) noexcept;''')
    if path == 'src/fallout/misc/main.cpp':
        text = block(text, 'struct FUN_00a6aa40 : NiMemObject', 'using ::NiUpdateData;', '')
        text = edit(text, '    InputObject* FUN_00a6aa40();\n', '')
        text = edit(text, '''    void SetBaseTexture(::NiRenderedTexture*);
    void FUN_0060aeb0(int);
    void FUN_004f3200(int);
''', '', 2)
        text = block(text, '        InputObject* h = (InputObject*)new FUN_00a6aa40();',
                     '        g_011dec94.m_pObject->NiAVObject::NiAVObject_AttachProperty(h);',
                     '''        auto* h = new ::NiTexturingProperty;
        h->SetBaseTexture(FnvStartup::GetMenuBGTexture());
        h->SetBaseMapFilterMode(::NiTexturingProperty::FILTER_NEAREST);
        h->SetBaseMapClampMode(::NiTexturingProperty::CLAMP_S_CLAMP_T);
''')
        return '#include "NiTexturingProperty.h"\n#include "NiRenderedTexture.h"\n' + text
    if path == 'src/fallout_shared/tesscriptfunctions.cpp':
        text = block(text, 'struct FUN_00a69dd0 {', 'namespace fnv_005ce3e0 {', 'class ActorCombatGroup;\n\n')
        # 533FB0 modifies the property's apply mode, not a stencil operation.
        return edit(text, 'regionNode->FUN_004f3200(0); regionNode->NiStencilProperty_SetStencilFailAction(2);',
                    'regionNode->SetBaseMapClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);\n'
                    '   regionNode->SetApplyMode(NiTexturingProperty::APPLY_MODULATE);')
    if path == MAIN + 'nitexturingproperty.cpp':
        return map_owner(text)
    if path == MAIN + 'nitexturetransform.cpp':
        return transforms(text)
    if path == MAIN.replace('nimain/', 'nianimation/') + 'nitexturetransformcontroller.cpp':
        return controller(text)
    if path == 'src/staging/blk_00a80000_o2.cpp':
        return matrix(text)
    if path == 'src/bsshader/bsshadernolighting.cpp':
        text = edit(text, 'void __fastcall UpdateMatrix(void* pThis);', '')
        text = edit(text, 'struct Mat3x3_00bc8e00\n{\n    float m[3][3];\n};',
                    'using Mat3x3_00bc8e00 = TextureMapTransform::Matrix;')
        text = block(text, '            char* p3 = *reinterpret_cast<char**>(p2 + 0xc);',
                     '    DAT_01201fe0 = mat.m[0][0];', '''            auto* transform = *reinterpret_cast<TextureMapTransform**>(p2 + 0xc);
            if (transform)
                mat = transform->GetMatrix();
        }
    }

''')
        return TRANSFORM + text
    if path == 'src/gamebryo2.2/corelibs/niconsolerenderer/nid3dshaderconstantmap.cpp':
        text = edit(text, 'void __fastcall UpdateMatrix(void*);\n', '')
        return TRANSFORM + edit(text, '''    if (self[0x1c])
        UpdateMatrix(self);
    return self + 0x20;''', '''    auto* transform = reinterpret_cast<TextureMapTransform*>(self);
    return reinterpret_cast<char*>(&transform->GetMatrix());''')
    if path == 'src/fallout_shared/region system/tesregiondatalandscape.cpp':
        return edit(text, '->SetBaseMapClampMode(0);', '->SetBaseMapClampMode(NiTexturingProperty::CLAMP_S_CLAMP_T);')
    if path == 'src/unmapped/nitarray.cpp':
        text = block(text, 'class TextureMapTransform\n', 'inline NiTexturingProperty::Map::TexturePtr::', '')
        for getter, field in [('GetTranslate', 'translate'), ('GetRotate', 'rotate'), ('GetScale', 'scale'),
                              ('GetNavMeshData', 'center'), ('GetTransformMethod', 'method')]:
            text = edit(text, 'kMap.m_pkTextureTransform->' + getter + '()', 'kMap.m_pkTextureTransform->' + field)
        return TRANSFORM + text
    return text


def map_owner(text):
    text = block(text, 'class TextureMapTransform\n', 'extern NiFixedString EmptyFS;', TRANSFORM)
    text = edit(text, 'inline void NiTexturingProperty::SetApplyMode(', 'void NiTexturingProperty::SetApplyMode(')
    # Use the compiler's derived deleting destructors, not the reconstructed
    # tables. Keep the separately named entry points for existing callers.
    text = block(text, 'void __cdecl _NiFreeAlias(void*);', '// @fnv 0x00a6a050', '')
    text = edit(text, 'extern int DAT_0109c39c;\n', '')
    for suffix in ('394', '39c'):
        text = block(text, '    void* elements = self->m_pBase;\n'
                     f'    *reinterpret_cast<void**>(self) = &DAT_0109c{suffix};', '    return self;',
                     '''    self->~NiTArray();
    if (flags & 1)
        g_memoryManager.Deallocate(self);
''')
    text = block(text, 'void __fastcall NiTexturingPropertyDestructor(NiTexturingProperty*);',
                 'void* __fastcall DestroyTexturingProperty(', '')
    text = edit(text, 'NiTexturingPropertyDestructor(self);', 'self->~NiTexturingProperty();')
    text = edit(text, '_delete(self, 0x30);', 'NiMemObject::operator delete(self, sizeof(*self));')
    text = block(text, 'struct MyThis\n', 'extern void* DAT_0126f580[];', '')
    text = block(text, 'namespace fnv_00a6bac0 {', 'namespace fnv_00a69ed0 {', '')
    text = block(text, 'class A6B830Object;', '// Loads the base map data from kStream', '')
    text = edit(text, 'void A6B8C0BumpMap::NiTexturingProperty_BumpMap_LoadBinary(',
                'void NiTexturingProperty::BumpMap::LoadBinary(')
    text = block(text, 'struct S_00a6b9a0_Stream\n', '// Equality of two texture descriptors:', '')
    text = block(text, 'extern int DAT_0109c514;', 'struct Sub2c\n', '')
    text = block(text, 'const void* DAT_0109c4c4[];', 'struct TexturingMapUpdate', '')
    text = block(text, 'struct DeallocHelper00aa4060\n', 'struct MapScalarDtorCandidate', '')
    text = edit(text, 'reinterpret_cast<DeallocHelper00aa4060*>(&g_memoryManager)->MemoryManager_Deallocate(this);',
                'g_memoryManager.Deallocate(this);')
    return text + '\n#include "fnv_win32_texture_maps.inl"\n'


def transforms(text):
    # A69B00 uses the same global zero translation as the water effects.
    text = block(text, 'struct FUN_00a88f00_Class\n', 'void FUN_00a88f00_Class::NiTextureTransform_LoadBinary',
                 '''#include "fnv_win32_map_transform.h"
#include "MemoryManager.h"
extern MemoryManager g_memoryManager;
extern NiPoint2 DAT_011f4980;

void* TextureMapTransform::operator new(size_t size) noexcept
{
    return g_memoryManager.Allocate(size);
}

TextureMapTransform::TextureMapTransform() noexcept
    : translate(DAT_011f4980), rotate(0.0f), dirty(true), method(2)
{
    scale.x = scale.y = 1.0f;
    center.x = center.y = 0.5f;
}

''')
    text = block(text, 'class FUN_00a88f80_cls\n', 'void FUN_00a88f80_cls::NiTextureTransform_SaveBinary', '')
    text = edit(text, 'void FUN_00a88f00_Class::NiTextureTransform_LoadBinary', 'void TextureMapTransform::LoadBinary')
    text = edit(text, 'void FUN_00a88f80_cls::NiTextureTransform_SaveBinary', 'void TextureMapTransform::SaveBinary')
    for before, after in [('point00', 'translate'), ('point0c', 'scale'), ('point14', 'center'),
                          ('unk08', 'rotate'), ('unk44', 'method')]:
        text = edit(text, before, after, 2)
    text = edit(text, '.LoadBinary(&kStream);', '.LoadBinary(kStream);', 3)
    return edit(text, 'loaded = true;', 'dirty = true;')


def controller(text):
    text = block(text, 'class TextureMapTransform\n', 'extern const float DAT_01016248;', '')
    text = block(text, 'struct S00a46220\n', 'struct FUN_00a463e0_Inner', '''// 00A46220 / 00A462B0. Once dirty, even an identical assignment leaves it dirty.
void TextureMapTransform::UpdateFromPair(const NiPoint2& value)
{
    dirty = dirty || translate.x != value.x || translate.y != value.y;
    translate = value;
}

void TextureMapTransform::NiTextureTransform_SetScale(const NiPoint2& value)
{
    dirty = dirty || scale.x != value.x || scale.y != value.y;
    scale = value;
}

''')
    text = block(text, 'class FUN_00a46270_cls\n', 'struct NiBinaryStreamW\n', '''// 00A46270
void TextureMapTransform::SetValue(float value)
{
    dirty = dirty || rotate != value;
    rotate = value;
}

''')
    return TRANSFORM + block(text, 'void __fastcall UpdateMatrix(void*);', 'struct FUN_00a46660_shell',
                             '''// 00A88EB0: unlike the default constructor, build the matrix immediately.
TextureMapTransform::TextureMapTransform(const NiPoint2& t, float angle, const NiPoint2& s,
                                         const NiPoint2& c, int mode) noexcept
    : translate(t), rotate(angle), scale(s), center(c), method(mode)
{
    UpdateMatrix();
}

''')


def matrix(text):
    # 011AB590 has bits 40C90FDB. The PC divides a double 512 by that float.
    text = block(text, 'extern float g_fRadiansPerRevolution;', 'inline void TexXformSinCos(',
                 'static constexpr float g_fRadiansPerRevolution = 6.2831854820251465f;\n\n')
    text = block(text, 'struct TexXformMatrix3 {', 'void TexXform::UpdateMatrix()', '// 00A88CD0\n')
    start = text.index('void TexXform::UpdateMatrix()')
    end = text.index('\n}', start)
    body = text[start:end]
    for old, new in [('TexXform::', 'TextureMapTransform::'), ('m_kTransformMatrix', 'matrix'),
                     ('m_fRotation', 'rotate'), ('m_eTransformMethod', 'method'), ('m_kTranslate', 'translate'),
                     ('m_kCenter', 'center'), ('m_kScaleFactors', 'scale'), ('m_bTransform', 'dirty')]:
        body = body.replace(old, new)
    return TRANSFORM + text[:start] + body + text[end:]
