"""Win32 secondary Release and deleting-destructor entries."""
from x86_doors import block, edit

KD = 'src/havok/physics/dynamics/world/util/kdtree/hkpkdtreeworldmanager.cpp'
AGGREGATE = 'src/staging/blk_009e0000_o2.cpp'

KD_ENTRIES = '''
static_assert(offsetof(FUN_00d0a4f0, m_ptr10) == 0x10);
static_assert(offsetof(FUN_00d0a4f0, m_ptr14) == 0x14);
static_assert(offsetof(FUN_00d0a4f0, m_ptr18) == 0x18);
static_assert(offsetof(FUN_00d0a4f0, m_ptr1c) == 0x1c);
static_assert(sizeof(fnv_00d0adc0::hkObjD0AD) == 0x20);

struct KdEntityEntry { void* Destroy(unsigned flags); };
struct KdPhantomEntry { void* Destroy(unsigned flags); };

// @fnv 0x00d0ada0
void* KdEntityEntry::Destroy(unsigned flags)
{
    auto* address = reinterpret_cast<unsigned char*>(this) - offsetof(FUN_00d0a4f0, m_ptr14);
    return reinterpret_cast<fnv_00d0adc0::hkObjD0AD*>(address)->FUN_00d0adc0(flags);
}

// @fnv 0x00d0adb0
void* KdPhantomEntry::Destroy(unsigned flags)
{
    auto* address = reinterpret_cast<unsigned char*>(this) - offsetof(FUN_00d0a4f0, m_ptr18);
    return reinterpret_cast<fnv_00d0adc0::hkObjD0AD*>(address)->FUN_00d0adc0(flags);
}

'''

RELEASE_ENTRIES = '''
static_assert(offsetof(AggregateFD4, m_pOuter) == 0x0c);

// The incoming argument lives on the stack. Both tail jumps transfer
// a single adjusted pointer to the stdcall method at 009FD430.
// @fnv 0x009fdd10
unsigned long __stdcall ReleaseOuter_009fdd10(void* part)
{
    auto* base = static_cast<unsigned char*>(part) - 0x14;
    return Object_Release_Thunk(reinterpret_cast<AggregateFD4*>(base));
}

// @fnv 0x009fdd20
unsigned long __stdcall ReleaseOuter_009fdd20(void* part)
{
    auto* base = static_cast<unsigned char*>(part) - 0x18;
    return Object_Release_Thunk(reinterpret_cast<AggregateFD4*>(base));
}

'''


def release_entries(text, path):
    if path == AGGREGATE:
        start, end = '// FUN_009fdd10 (', '// FUN_009fdd30:'
        if text[text.index(start):text.index(end)].count('// @fnv ') != 2:
            raise ValueError('Review 009FDD10 and 009FDD20')
        return block(text, start, end, RELEASE_ENTRIES)
    if path != KD:
        return text
    # Both tables (010CD25C, 010CD244) lead to D0ADC0. The unused
    # g_thunk would instead register a ctor for a nonexistent listener.
    start, end = '// sub ecx,0x14; jmp target', '// Adds typed-array helpers'
    if text[text.index(start):text.index(end)].count('// @fnv ') != 2:
        raise ValueError('Review tree manager listeners')
    text = block(text, start, end, KD_ENTRIES)
    text = edit(text, 'void* __cdecl _D1A0E0GetMemoryRouter();', '')
    text = block(text, '        void* router = _D1A0E0GetMemoryRouter();',
                 '        fn(mgr, p, 0x50);', '')
    text = edit(text, '        fn(mgr, p, 0x50);',
                '        hkMemoryRouter::getInstance().heap().blockFree(p, 0x50);')
    text = edit(text, 'extern "C" hkMemoryRouter& __cdecl hkMemoryRouter_getInstance() throw();', '')
    return edit(text, 'routerHeap<hkMemoryAllocator>(hkMemoryRouter_getInstance()).blockFree(p, static_cast<hkObjD0AD*>(p)->GetAllocationSize());',
                '''hkMemoryRouter::getInstance().heap().blockFree(
            p, static_cast<hkObjD0AD*>(p)->GetAllocationSize());''')
