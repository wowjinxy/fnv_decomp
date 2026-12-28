"""Win32 cast collector destruction. The cast callbacks remain separate."""
from hashlib import sha256
from x86_collector_owners import CAST
from x86_doors import edit

RAY = 'src/havok/physics/collide/query/multithreaded/raycastquery/cpu/hkpcpuworldraycastjob.cpp'


def cast_delete(text, path):
    if path == CAST:
        start = text.index('struct Base1\n')
        end = text.index('#include "hkMemoryRouter.h"', start)
        if sha256(text[start:end].encode()).hexdigest() != 'effbacc24cd467196c2bedc51bc387b43389dd3ce2b22c4b80bb199f9bdc4d4f':
            raise ValueError('Review linear collector secondary entries')
        # DF7190/A0/B0: each first slot adjusts to DF71D0. The next
        # slots (cast callbacks) are not part of this destruction view.
        text = text[:start] + text[end:]
        for i in range(1, 4):
            text = edit(text, f'virtual void f{i}()\n    {{}}\n    ~S_00df71d0_B{i}()',
                        f'virtual ~S_00df71d0_B{i}()')
        return edit(text, 'static_assert(sizeof(FUN_00df71d0) == 0x90);',
                    'static_assert(offsetof(FUN_00df71d0, unk10) == 0x10);\n'
                    'static_assert(sizeof(FUN_00df71d0) == 0x90);')
    if path == RAY:
        start = text.index('namespace fnv_00df9470 {')
        end = text.index('#include <xmmintrin.h>', start)
        old = text[start:end]
        if sha256(old.encode()).hexdigest() != 'e5425ab8779a4a639ad6546235b582ca3dd59dc2f88f458c379fa2f9dedd909b':
            raise ValueError('Review ray collector secondary entries')
        # DF8940, DF8950, DF8930 at +4/+8/+C all enter DF9470. Keep
        # the directly callable entry as well as the virtual deleting slots.
        owner = old[:old.index('struct DF8930Primary')]
        owner = edit(owner, 'hkMemoryRouter* __cdecl hkMemoryRouter_getInstance() throw();\n', '')
        owner = edit(owner, '    MultiBaseOwner* FUN_00df9470(unsigned char acFlags);', '''    unsigned char state[0x70];
    MultiBaseOwner();
    static void operator delete(void* p, size_t n)
    {
        hkMemoryRouter_getInstance()->heap().blockFree(p, static_cast<int>(n));
    }
    MultiBaseOwner* FUN_00df9470(unsigned char acFlags);''')
        owner = edit(owner, '// Destructs the object, then,', '''static_assert(sizeof(MultiBaseOwner) == 0x80);
static_assert(offsetof(MultiBaseOwner, state) == 0x10);
MultiBaseOwner::MultiBaseOwner() = default;

// Destructs the object, then,''')
        first = owner.index('        hkMemoryRouter* pHolder')
        last = owner.index('    }\n    return this;', first)
        owner = owner[:first] + '        operator delete(this, sizeof(*this));\n' + owner[last:]
        # DF8960 and DF9470 both use C85750 + router.heap.blockFree.
        return edit(text[:start] + owner + text[end:],
                    'hkMemoryRouter* __cdecl hkMemoryRouter_getInstance() throw();',
                    'extern "C" hkMemoryRouter* __cdecl hkMemoryRouter_getInstance() noexcept;\n'
                    'static_assert(offsetof(hkMemoryRouter, m_heap) == 0x10);')
    return text
