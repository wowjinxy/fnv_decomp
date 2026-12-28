"""Win32 DDFD10: keep local array stack spans separate from heap growth."""
from x86_doors import block, edit
from x86_shape_builder import SHAPES


def builder_arrays(text, path):
    if path != SHAPES:
        return text
    text = block(text, 'struct S_00ddfcd0_Allocator\n', '#include <xmmintrin.h>', '''
#include "hkMemoryRouter.h"
#include "hkArray.h"
static_assert(offsetof(hkMemoryRouter, m_stack) == 0 && offsetof(hkStackMemory, m_next) == 0);
static_assert(offsetof(hkMemoryRouter, m_heap) == 0x10);
''')
    text = block(text, 'struct HeapView\n', 'template <class T> __forceinline void copyRange(', '')
    text = edit(text, 'S_00ddfcd0_Allocator& heap', 'hkMemoryAllocator& heap', 5)
    text = edit(text, 'hkArrayUtil__reserve(&heap, this, next, sizeof(T));',
                'hkArrayUtil::_reserve(heap, this, next, sizeof(T));')
    text = edit(text, 'FUN_00c90940(&heap, this, sizeof(T));', 'hkArrayUtil::_reserveMore(heap, this, sizeof(T));')
    text = edit(text, '((HeapView*)&heap)->ReleaseBlock(', 'heap.bufFree(')
    text = edit(text, 'hkMemoryRouter_getInstance()->heap()', 'hkMemoryRouter::getInstance().heap()', 6)
    text = edit(text, '.heap().AllocateMemoryBlock(n)', '.heap().blockAlloc(n)', 2)
    text = block(text, '        S_00ddfcd0_Router* r = hkMemoryRouter_getInstance();', '        data = p;', '''
        auto& next = hkMemoryRouter::getInstance().m_stack.m_next;
        auto* p = static_cast<T*>(next.val());
        const size_t span = (n * sizeof(T) + 127u) & ~size_t(127u);
        next = static_cast<char*>(next.val()) + span;
''')
    return edit(text, 'hkMemoryRouter_getInstance()->unk0 = (int)p;',
                'hkMemoryRouter::getInstance().m_stack.m_next = p;')
