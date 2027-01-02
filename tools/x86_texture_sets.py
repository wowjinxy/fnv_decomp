"""Native Win32 texture sets. Never mix the form's TESTexture order with the NIF order."""
from x86_doors import block, edit

NI = 'src/gamebryo2.2/corelibs/nimain/'
SHADER = 'src/bsshader/bsshadertextureset.cpp'
BGS = 'src/fallout_shared/bgstextureset.cpp'
TILE = 'src/bsshader/tileshaderproperty.cpp'


def texture_sets(text, path):
    if path == TILE:
        # BB7DDF inline release via 011F6238/AA4060 is the same manager
        # as Set(nullptr, 0) at 403882. Keep the inline destructor available
        # in BSShader without creating another view of the manager.
        return block(text, 'class TexturePool_bb7d\n', '// Releases the tile texture',
                     'template <> inline BSStringT<char>::~BSStringT() { Set(nullptr, 0); }\n\n')
    if path == 'include/BSTextureSet.h':
        # 0102C0EC inherits the NiObject stream operations. Its last
        # three slots are pure. Keep overload order (MSVC slots 35/36).
        text = block(text, '    virtual void LoadBinary(', '    virtual void GetTexture(',
                     '    static const NiRTTI ms_RTTI;\n    const NiRTTI* GetRTTI() const override;\n\n')
        text = edit(text, 'textureType);', 'textureType) = 0;')
        text = edit(text, 'NiPointer<NiTexture>& texture);', 'NiPointer<NiTexture>& texture) = 0;')
        return edit(text, 'const char* textureName);', 'const char* textureName) = 0;')
    if path == 'include/BSShaderTextureSet.h':
        text = edit(text, '#include "BSTextureSet.h"', '#include "BSTextureSet.h"\n#include "BSStringT.h"')
        return edit(text, '''    const NiRTTI* GetNiRTTI() const;

    char names[48];''', '''    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    bool IsEqual(NiObject*) const override;
    ~BSShaderTextureSet() override;

    BSStringT<char> names[6];''')
    if path == 'include/BGSTextureSet.h':
        return block(text, '    virtual void LoadBinary(', '    void ResetFormData();', '''    void GetTexture(BSShaderProperty::TextureTypeEnum, NiPointer<NiTexture>&) override;
    const char* GetTexture(BSShaderProperty::TextureTypeEnum) override;
    void SetTexture(BSShaderProperty::TextureTypeEnum, const char*) override;

''')
    if path == SHADER:
        text = edit(text, 'reinterpret_cast<BSStringT<char>*>(names)', 'names', 4)
        # A81FE0 / A724D0 are inherited register/link thunks. No free
        # functions are called: both occupy ordinary NiObject slots.
        text = block(text, 'void __cdecl _MyHelper00a5d2f0(int a);',
                     'template <class T> inline void NiStreamSaveBinaryBA89', '')
        return text + LIFETIME
    if path == BGS:
        text = edit(text, '// This helper adds no storage and only overrides an existing virtual slot.\n', '')
        text = block(text, '    using BSTextureSet::GetTexture;', '};', '')
        text = edit(text, 'void BGSTextureSetMethods::GetTexture(', 'void BGSTextureSet::GetTexture(')
        return tail(text, 'namespace s593030 {', 'm_kList5.FUN_00489100(iValue);\n        break;', FORM_SETTER)
    if path == 'src/staging/blk_00ba0000_o2.cpp':
        return block(text, 'struct SpawnedObject\n', '// FUN_00ba8aa0 ', '')
    if path == NI + 'nitribasedgeom.cpp':
        text = block(text, '#pragma optimize("", off)\n// @fnv 0x0051d190', '// Initializes the NiGeometry object', '')
        return tail(text, 'void __fastcall FUN_0051d1c0(void* pThis);',
                    '&Dummy_0051d160::FUN_0051d160;', '')
    if path == NI + 'nitribasedgeom_od_variant.cpp':
        return tail(text, 'struct SpawnedBase\n', 'FUN_0051d0d0::FUN_0051d0d0()', '')
    if path == 'src/tesobjecttree.cpp':
        text = block(text, 'struct _Fake_FUN_004a7090\n', 'struct FUN_0051b830_shell\n', '')
        text = block(text, 'extern const NiRTTI BSShaderTextureSet_ms_RTTI;',
                     'void __cdecl Deallocate(void*);', '')
        end = '}  // namespace fnv_0051d220'
        return edit(block(text, 'namespace fnv_0051d220 {', end, ''), end, '')
    return text


def tail(text, begin, expected_end, replacement):
    if text.count(begin) != 1:
        raise ValueError('Unexpected texture-set variant: ' + begin)
    before, after = text.split(begin)
    if after.count(expected_end) != 1 or after.split(expected_end)[1].strip(' \n\t{};'):
        raise ValueError('Unexpected trailing code after ' + expected_end)
    return before + replacement


LIFETIME = r'''
#include "NiRTTI.h"

static_assert(sizeof(BSTextureSet) == 8);
static_assert(sizeof(BSShaderTextureSet) == 0x38);
static_assert(offsetof(BSShaderTextureSet, names) == 8 && sizeof(BSStringT<char>) == 8);

// FBA170/FBA190; 51D1B0 and 51D150 return the two descriptor addresses.
const NiRTTI BSTextureSet::ms_RTTI("BSTextureSet", &NiObject::ms_RTTI);
const NiRTTI BSShaderTextureSet::ms_RTTI("BSShaderTextureSet", &BSTextureSet::ms_RTTI);
const NiRTTI* BSTextureSet::GetRTTI() const { return &ms_RTTI; }
const NiRTTI* BSShaderTextureSet::GetRTTI() const { return &ms_RTTI; }

// 51D0D0/51D1C0: six independent strings, constructed forward and
// destroyed in reverse. NiMemObject supplies the sized deleting path.
BSTextureSet::BSTextureSet() = default; // 51D190, calls NiObject()
BSShaderTextureSet::BSShaderTextureSet() = default;
BSShaderTextureSet::~BSShaderTextureSet() = default;

// 0102C04C slot 23 -> C9A420: false even for the same object.
bool BSShaderTextureSet::IsEqual(NiObject*) const { return false; }

// BA8A00 registered at B4F257. Class-specific allocation, not ::new.
NiObject* __cdecl BSShaderTextureSet_CreateObject()
{
    return new BSShaderTextureSet;
}
'''


FORM_SETTER = r'''// 593030: the form stores its environment mask at index 2.
// The shader's six filename slots use the enum order directly.
void BGSTextureSet::SetTexture(BSShaderProperty::TextureTypeEnum type, const char* path)
{
    static const unsigned index[] = {0, 1, 3, 4, 5, 2};
    if (static_cast<unsigned>(type) < 6)
        pTextures[index[type]].FullNameComponent.Set(path, 0);
}
'''
