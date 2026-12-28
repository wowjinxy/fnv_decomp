"""Win32 4491C0: compare one word, returning success rather than the old word."""
from x86_atomic_exchange import MODEL, RESUME
from x86_doors import edit

SIGNATURE = 'bool __cdecl CompareAndSwapEx(volatile long*, long, long);'

# Only the verified 4491C0 call sites use this declaration. In particular, the
# map and queue operations pass tagged pointer bits, NOT addresses to follow.
DECLS = {
    MODEL: [
        ('bool __cdecl CompareAndSwapEx(void*, int, int);', 3),
        ('bool __cdecl CompareAndSwapEx(long volatile* apDestination, long aiExchange, long aiCompare);', 1),
        ('bool __cdecl CompareAndSwapEx(int*, int, int);', 1),
        ('bool __cdecl CompareAndSwapEx(FUN_006ecba0*, unsigned int, unsigned int);', 1),
        ('bool CompareAndSwapEx(NodeX** apDestination, NodeX* aiExchange, NodeX* aiCompare);', 1),
    ],
    RESUME: [
        ('bool CompareAndSwapEx(void* apDestination, int aiExchange, int aiCompare);', 1),
        ('bool __cdecl CompareAndSwapEx(int, Node**, Node**);', 1),
        ('bool __cdecl CompareAndSwapEx(int apDestination, TSMapNode** aiExchange, TSMapNode** aiCompare);', 1),
    ],
}


def compare_swap(text, path):
    if path not in DECLS:
        return text
    for decl, count in DECLS[path]:
        text = edit(text, decl + '\n', '', count)
    if path == MODEL:
        # The two 44D3F0 calls already use long volatile*. 449190 accesses
        # the task state at +0xC, passing desired then expected (unlike 43B460).
        destinations = [
            ('(char*)this + 0xc', 1),
            ('((FUN_0044df00Class*)((char*)this + 0x14))->ClearLowBit_Thunk() + 8', 1),
            ('*(void**)((char*)this + 0x10)', 1),
            ('(void*)(member14.ClearLowBit_Thunk() + 8)', 1),
            ('member10', 1),
            ('&current.ClearLowBit_Thunk()->state', 1),
            ('state', 4),
            ('cursor', 1),
        ]
        pointers = [('&m_pkList->m_pk' + end, 'pkNext', 'pk' + end) for end in ('Tail', 'Head')]
    else:
        destinations = [('&pRoot->pTail', 2), ('pTail', 1)]
        pointers = [
            ('lock', 'current2.Modelloader_GetReferencedThis()', 'previous2.Modelloader_GetReferencedThis()'),
            ('aiNumVertices', 'kNewTop.GetPointer()', 'kOldTop.GetPointer()'),
        ]
    for dest, count in destinations:
        text = edit(text, f'CompareAndSwapEx({dest},',
                    f'::CompareAndSwapEx(reinterpret_cast<volatile long*>({dest}),', count)
    for dest, desired, expected in pointers:
        text = edit(text, f'CompareAndSwapEx({dest}, {desired}, {expected})',
                    f'::CompareAndSwapEx(reinterpret_cast<volatile long*>({dest}), '
                    f'reinterpret_cast<long>({desired}), reinterpret_cast<long>({expected}))')
    return 'static_assert(sizeof(void*) == 4 && sizeof(long) == 4);\n' + SIGNATURE + '\n' + text
