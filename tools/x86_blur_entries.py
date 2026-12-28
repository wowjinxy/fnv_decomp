"""Win32 radial blur: use the C03A20 instance destructor and AA1460 sized free."""
from x86_doors import block, edit

BLUR = 'src/staging/blk_00b80000_o2.cpp'
SHADER = 'src/staging/blk_00c00000_o2.cpp'

DESTROY = '''
static_assert(sizeof(SpawnedPrimary_c03a20) == 0x6c);
static_assert(sizeof(SpawnedSecondary_c03a20) == 0x58);
static_assert(offsetof(FUN_00c03a20_cls, m_c4) == 0xc4);
static_assert(offsetof(FUN_00c03a20_cls, m_c8) == 0xc8);
void DestroyImageSpaceShader_C03A20(void* object)
{
    static_cast<FUN_00c03a20_cls*>(object)->FUN_00c03a20_cls::~FUN_00c03a20_cls();
}
'''

ENTRY = '''struct RadialBlurSecondary {
    void* Destroy(int flags);
};
// @fnv 0x00b8fbd0
void* RadialBlurSecondary::Destroy(int flags)
{
    auto* address = reinterpret_cast<unsigned char*>(this) - 0x6c;
    return reinterpret_cast<FUN_00b8fba0_class*>(address)->FUN_00b8fba0(flags);
}

'''


TEXTURE = 'src/bsshader/imagespacetexture_o2_variant.cpp'

FOG = '''
// B8D4D0 restores both tables, releases the render target through
// B63D10, then destroys the owned texture wrapper (not the target).
struct FnvFogStorage {
    int* primary;
    unsigned unused[26];
    int* secondary;
    unsigned fields[9];
    struct Textures {
        void* table;
        ImageSpaceTexture** data;
        unsigned short capacity, size, effective, growBy;
        void clearThird() {
            // BA3AA0: the size is the high-water mark, not the live count.
            if (size <= 2)
                size = 3;
            else if (data[2])
                --effective;
            data[2] = nullptr;
        }
    } textures;
    unsigned tail[11];
    ~FnvFogStorage() { DestroyImageSpaceShader_C03A20(this); }
};
struct FUN_00b8d4d0 : FnvFogStorage {
    ~FUN_00b8d4d0();
};
static_assert(offsetof(FnvFogStorage, secondary) == 0x6c);
static_assert(offsetof(FnvFogStorage, textures) == 0x94 && sizeof(FUN_00b8d4d0) == 0xd0);
static_assert(offsetof(FnvFogStorage::Textures, data) == 4);
FUN_00b8d4d0::~FUN_00b8d4d0()
{
    primary = &DAT_010b0518;
    secondary = &DAT_010b04f4;
    reinterpret_cast<TextureOwnerB63D*>(this)->ImageSpaceShaderVolumetricFog_ReturnVolumetricFogTexture();
    if (auto* wrapper = textures.data[2]) {
        wrapper->~ImageSpaceTexture();
        g_memoryManager.Deallocate(wrapper);
        textures.clearThird();
    }
}

// B8D580 and B8D430. The secondary entry takes the same flag word.
FUN_00b8d580_Class* FUN_00b8d580_Class::FUN_00b8d580(unsigned flags)
{
    reinterpret_cast<FUN_00b8d4d0*>(this)->~FUN_00b8d4d0();
    if (flags & 1)
        NiMemObject::operator delete(this, 0xd0);
    return this;
}
struct FnvFogSecondary { void* destroy(unsigned); };
void* FnvFogSecondary::destroy(unsigned flags)
{
    auto owner = reinterpret_cast<char*>(this) - 0x6c;
    return reinterpret_cast<FUN_00b8d580_Class*>(owner)->FUN_00b8d580(flags);
}

'''


def blur_entries(text, path):
    if path == TEXTURE:
        return block(text, 'struct TextureOwnerB63D\n', '// @fnv 0x00b63d10',
                     '#include "fnv_win32_fog.h"\n')
    if path == SHADER:
        end = 'FUN_00c03a20_cls::~FUN_00c03a20_cls()\n{}'
        return edit(text, end, end + '\n' + DESTROY)
    if path != BLUR:
        return text
    text = block(text, 'struct FUN_00b8d4d0_Class\n', 'void FUN_00c03a20();',
                 '''struct FUN_00b8d580_Class {
    FUN_00b8d580_Class* FUN_00b8d580(unsigned flags);
};

''')
    text = block(text, 'struct ImageSpaceShaderHDRBase\n', 'struct Header6c\n',
                 '#include "fnv_win32_fog.h"\n' + FOG)
    text = block(text, '// sub ecx,0x6c; jmp target: MSVC adjustor thunk for the secondary base (PrimaryBase is 0x6c bytes).',
                 'namespace fnv_00b8d6f0 {', '// B8D430: see FnvFogSecondary.\n')
    text = edit(text, 'struct FUN_00b8fba0_class\n', '''void DestroyImageSpaceShader_C03A20(void* object);
struct FUN_00b8fba0_class
''')
    text = edit(text, '''    *(int*)((char*)this + 0x6c) = (int)&DAT_010b2f30;
    FUN_00c03a20();
    if (aiFlags & 1)
        _delete(this, 0xd0);''', '''    *(int*)((char*)this + 0x6c) = (int)&DAT_010b2f30;
    DestroyImageSpaceShader_C03A20(this);
    if (aiFlags & 1)
        NiMemObject::operator delete(this, 0xd0);''')
    return '#include "NiMemObject.h"\n' + block(
        text, '// FUN_00b8fbd0 : 8-byte MSVC adjustor thunk.',
        'struct S_Base1\n{\n    virtual void FUN_00b8fd30();', ENTRY)
