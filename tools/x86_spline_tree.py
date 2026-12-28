"""Recover the Win32 spline tree's real sentinel and allocator chain."""
from x86_curve_owners import definition
from x86_doors import block, edit

BASE = 'src/speedtree/libspline_source/idvspline.cpp'
VARIANT = BASE[:-4] + '_ob1_variant.cpp'
HEADER = '#include "fnv_win32_spline_tree.h"\n'


def spline_tree(text, path):
    if path not in (BASE, VARIANT):
        return text
    text = edit(text, definition(text, 'struct NodeB\n') + ';', HEADER)
    text = edit(text, definition(text, 'struct FUN_00b3b810_shell\n') + ';', '')
    text = edit(text, 'void __cdecl Object_AllocateElementStorage_00b3b540(int, int);', '')
    text = edit(text, definition(text, 'struct FUN_00b3b9d0_shell\n') + ';', '')
    if path == BASE:
        text = edit(text, 'f18 = ReleaseStorage_00b3b880();', 'f18 = AllocateNode();')
        text = edit(text, '((unsigned char*)f18)[0x2d] = 1;', 'f18->f2d = 1;')
        text = edit(text, definition(text, 'void FUN_00b3b9d0_shell::ProcessState_00b3b9d0('),
                    '''NodeB* FUN_00b3b9d0_shell::ProcessState_00b3b9d0(unsigned count)
{
    return Object_AllocateElementStorage_00b3b540(count, nullptr);
}''')
        text = block(text, 'struct FUN_0044d6c0_class\n', '// @fnv 0x00b3b540', '')
        return '#include <new>\n' + edit(
            text, definition(text, 'void __cdecl Object_AllocateElementStorage_00b3b540('),
            '''NodeB* __cdecl Object_AllocateElementStorage_00b3b540(unsigned count, void*)
{
    if (count > 0xFFFFFFFFu / sizeof(NodeB))
        throw std::bad_alloc();
    return static_cast<NodeB*>(::operator new(count * sizeof(NodeB)));
}''')

    # PC B3B880 constructs only the links and flags. The value in a
    # sentinel has no live string and must not be copied or destroyed.
    text = block(text, 'namespace fnv_00b3b880 {', '}  // namespace fnv_00b3b880',
                 '''// @fnv 0x00b3b880
NodeB* FUN_00b3b810_shell::AllocateNode()
{
    NodeB* node = ::new (nodes.ProcessState_00b3b9d0(1)) NodeB;
    node->f0 = node->f4 = node->f8 = nullptr;
    node->color = 1;
    node->f2d = 0;
    return node;
}
''')
    text = edit(text, '}  // namespace fnv_00b3b880', '')
    text = block(text, 'inline NodeB*& TreeLeftmost(', 'template <class T> struct TreeAllocatorBase', '')
    return block(text, 'struct FUN_00b3b9f0 : _Tmap_traitsS<ValT>',
                 'struct CleanupCursor : TreeConstIterB3B', '''// @fnv 0x00b3b9f0
FUN_00b3b9f0::FUN_00b3b9f0(lessS, TreeAllocator<ValT>)
    : owner(new SplineOwner{this})
{}

FUN_00b3b9f0::~FUN_00b3b9f0()
{
    ::operator delete(owner);
}

struct FUN_00b3b770 : FUN_00b3b810_shell
{
    FUN_00b3b770(const lessS& compare, const TreeAllocator<ValT>& allocator);
};
static_assert(sizeof(FUN_00b3b770) == 32);

// @fnv 0x00b3b770
FUN_00b3b770::FUN_00b3b770(const lessS& compare, const TreeAllocator<ValT>& allocator)
    : FUN_00b3b810_shell(compare, allocator)
{
    InitNode();
}

''')
