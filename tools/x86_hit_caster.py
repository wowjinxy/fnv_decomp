"""Share the PC hit caster's owner across its two size slots and cleanup."""
from x86_contact_refs import HIT, DECAL, SPLAT
from x86_doors import block, edit

ALLOC = 'src/staging/blk_00540000_od.cpp'
HEADER = '#include "fnv_win32_hit_caster.h"\n'
NEW = 'void* __cdecl Object_OurMemalign_Thunk(unsigned int);\n'


def hit_caster(text, path):
    if path == ALLOC:
        text = edit(text, 'void __cdecl ourMemalign(unsigned int acAlignment, unsigned int aSize);',
                    'char* __cdecl ourMemalign(unsigned char acAlignment, unsigned int aSize);')
        text = edit(text, 'void __cdecl Object_OurMemalign_Thunk(unsigned int blocksize)',
                    'void* __cdecl Object_OurMemalign_Thunk(unsigned int blocksize)')
        return edit(text, '    ourMemalign(16, blocksize);', '    return ourMemalign(16, blocksize);')
    if path == SPLAT:
        # Both 00622A70 allocations also use 00553300.
        return edit(text, 'void FUN_00622c80::operator delete(void* p)', NEW + '''
void* FUN_00622c80::operator new(size_t bytes)
{
    return Object_OurMemalign_Thunk(bytes);
}

void FUN_00622c80::operator delete(void* p)''')
    if path == DECAL:
        text = block(text, 'template <class T> class xSP\n', '// @fnv 0x006269a0', HEADER)
        text = edit(text, 'void xPick::HitCaster_Init(', 'void HitCaster::HitCaster_Init(')
        text = edit(text, '    m_ui3a8 = aiGroup;', '    group = aiGroup;')
        text = edit(text, '    m_spPhantom = new xPhantom(&qsSDDgz);',
                    '    phantom.Set(reinterpret_cast<NiRefObject*>(new xPhantom(&qsSDDgz)));')
        return edit(text, '    m_b3a4 = true;', '    active = true;')
    if path != HIT:
        return text
    text = block(text, 'struct FUN_00626fa0_Class\n', 'struct S6281a0\n', HEADER + NEW + '''
void* HitCaster::operator new(size_t bytes)
{
    return Object_OurMemalign_Thunk(bytes);
}

void HitCaster::operator delete(void* p)
{
    CallWithParam(reinterpret_cast<int>(p));
}

// @fnv 0x00626fa0
HitCaster* HitCaster::Destroy(unsigned flags)
{
    this->~HitCaster();
    if (flags & 1)
        HitCaster::operator delete(this);
    return this;
}

''')
    text = block(text, 'struct FUN_006268b0\n', 'struct FNVEffectBase\n', '''// @fnv 0x006268b0
HitCaster::HitCaster(float radius, unsigned id) : collector(), phantom(nullptr)
{
    HitCaster_Init(radius, id);
}

''')
    text = block(text, 'struct Node626930;\n', '#include <xmmintrin.h>', '''// @fnv 0x00626930
HitCaster::~HitCaster()
{
    phantom.Set(nullptr);
}

''')
    text = block(text, 'struct D626F10Object\n', '// @fnv 0x00626f10', '''static HitCaster* smallHitCaster = nullptr; // 011CC2F8
static HitCaster* largeHitCaster = nullptr; // 011CC2FC

''')
    text = block(text, '    if (g_pD626F10First)\n', '\n}', '''    if (largeHitCaster)
        largeHitCaster->Destroy(1);
    largeHitCaster = nullptr;
    if (smallHitCaster)
        smallHitCaster->Destroy(1);
    smallHitCaster = nullptr;''')
    text = block(text, 'struct Obj6268b0\n', '// Returns the cached object', '')
    text = edit(text, 'Obj6268b0', 'HitCaster', 10)
    text = edit(text, 'pHitCaster_0', 'smallHitCaster', 3)
    return edit(text, 'pHitCaster_1', 'largeHitCaster', 3)
