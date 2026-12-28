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


def blur_entries(text, path):
    if path == SHADER:
        end = 'FUN_00c03a20_cls::~FUN_00c03a20_cls()\n{}'
        return edit(text, end, end + '\n' + DESTROY)
    if path != BLUR:
        return text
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
