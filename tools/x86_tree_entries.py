"""Unify the native SpeedTree segment and capsule allocation owners."""
from x86_curve_owners import definition
from x86_doors import edit, block

BRANCH = 'src/speedtree/branch_ob1_variant.cpp'
STAGE = 'src/staging/blk_00b00000_od.cpp'
DISPLAY = 'src/fallout_shared/speedtree/bstreenode_o2_nood_variant.cpp'
RTM = DISPLAY[:-4] + '_rtm_variant.cpp'


def tree_entries(text, path):
    if path == STAGE:
        # The six-float view ends before the matrix it tries to construct.
        return block(text, 'struct FUN_00b130a0\n', 'struct FUN_00b0cf90_class\n', '')
    if path == BRANCH:
        # B11434 advances 48h bytes. B130A0 zeros both vectors, then
        # B12AF0 initializes only the matrix (not radius/distance/weight).
        return edit(text, '''    FUN_00b130a0()
    {
        direction.x = direction.y = direction.z = 0.0f;
        BranchPoint* point = &position;
        point->x = point->y = point->z = 0.0f;
    }
};''', '''    FUN_00b130a0();
};
static_assert(sizeof(FUN_00b130a0) == 0x48 && sizeof(CRotTransform) == 0x24);
static_assert(offsetof(FUN_00b130a0, position) == 0x0C);
static_assert(offsetof(FUN_00b130a0, matrix) == 0x1C);
static_assert(offsetof(FUN_00b130a0, distance) == 0x40);
// @fnv 0x00b130a0
FUN_00b130a0::FUN_00b130a0()
    : direction(0,0,0), position(0,0,0), matrix()
{}''')
    if path == RTM:
        text = block(text, 'struct Alloc\n', 'struct AudioTlsState\n', '')
        text = edit(text, definition(text, 'struct FUN_00d22dc0\n') + ';', '')
        return edit(text, 'Holder* __cdecl hkMemoryRouter_getInstance();\n' +
                    definition(text, 'void* FUN_00d22dc0::operator new('), '')
    if path == DISPLAY:
        text = edit(text, definition(text, 'struct Alloc\n') + ';', '')
        # CAB2A8 gets the thread router, uses heap +10 / blockAlloc +4,
        # then stamps the 16-bit allocation size at +4.
        return edit(text, 'hkMemoryRouter* __cdecl hkMemoryRouter_getInstance();\n' +
                    definition(text, 'void* FUN_00d22dc0::operator new('),
                    '''static_assert(sizeof(FUN_00d22dc0) == 0x90);
static_assert(offsetof(hkMemoryRouter, m_heap) == 0x10);
void* FUN_00d22dc0::operator new(size_t n)
{
    void* p = hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(n));
    *reinterpret_cast<unsigned short*>(static_cast<char*>(p) + 4) = static_cast<unsigned short>(n);
    return p;
}''')
    return text
