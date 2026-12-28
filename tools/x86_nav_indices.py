"""One Win32 unsigned index-array lifetime for navigation and grid copies."""
from x86_doors import block, edit

NAV = 'src/fallout_shared/pathfinding/navmesh.cpp'
UTIL = 'src/fallout_shared/pathfinding/navmesh_util.cpp'
GRID = 'src/staging/blk_00680000_od.cpp'
SIGNED = 'src/staging/blk_005e0000_od.cpp'


def nav_indices(text, path):
    if path == UTIL:
        return block(text, 'extern int DAT_010159d4;', 'struct DummyA8\n',
                     '#include "fnv_win32_nav_indices.inl"\n\n')
    if path == SIGNED:
        # 005EEE30 runs the zero/zero case with its own 010472E4 table.
        text = block(text, 'struct FUN_00692290_class\n', 'struct FUN_005eee30_class\n', '')
        text = edit(text, 'struct FUN_005eee30_class\n{\n    void* vtbl;', '''struct FUN_005eee30_class
{
    void* vtbl;
    short* buffer;
    unsigned used, capacity;''')
        return edit(text, '    ((FUN_00692290_class*)this)->BSSimpleArray_unsigned_short_1024_InitialSetup(0, 0);',
                    '    buffer = nullptr;\n    used = capacity = 0;')
    if path != GRID:
        return text
    text = block(text, 'struct FUN_00692290_class\n', '// @fnv 0x00680170',
                 'void* __cdecl operator new(size_t, void*);\n\n')
    text = block(text, 'struct FUN_00691870_class\n', 'struct FUN_00691a30_class\n',
                 'void* __cdecl Reallocate(void* p, unsigned int size);\n\n')
    text = block(text, 'extern int DAT_0106abe4;', 'struct FUN_0069b640_class\n', '''
struct alignas(4) FUN_0069ada0_class {
    unsigned char storage[16];
    BSSimpleArray<unsigned short>* Initialize(unsigned, unsigned);
};
// @fnv 0x0069ada0
BSSimpleArray<unsigned short>* FUN_0069ada0_class::Initialize(unsigned capacity, unsigned size)
{
    auto* array = ::new (this) BSSimpleArray<unsigned short>;
    array->_InitialSetup(capacity, size);
    return array;
}

''')
    return edit(text, '''template <>
BSSimpleArray<unsigned short, 1024>::BSSimpleArray()
{}

template <>
BSSimpleArray<unsigned short, 1024>::~BSSimpleArray()
{}''', '')
