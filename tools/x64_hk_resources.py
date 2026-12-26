"""Win32 resource database: the flag variant owns reparenting, not E2E3F0."""

RESOURCE = ('src/havok/common/serialize/resourcedatabase/'
            'hkresourcehandle_gs_ehsc_nogs_noehsc_variant.cpp')
PRIMARY = 'src/havok/common/serialize/resourcedatabase/hkresourcehandle.cpp'


def port_hk_resources(source, path):
    if path != RESOURCE:
        return source

    def replace(start, end, text=''):
        nonlocal source
        begin = source.index(start)
        source = source[:begin] + text + source[source.index(end, begin):]

    def change(old, new, count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError('Unexpected resource variant: ' + old)
        source = source.replace(old, new)

    # Only 1952 maps E2E3F0. The copied variant passes string field
    # addresses to Deallocate; CB0C00 actually releases a tagged string.
    replace('struct S00e2e3f0_Pair\n', 'extern "C" void* __cdecl memcpy')
    change('void __cdecl Deallocate(void*);\n', '')
    # E2EDB0 compares two names at CB0FA0, not either stale overload.
    change('int __cdecl hkString_strCmp(const void* filter, const void* tagged);', '')
    change('extern "C" int __cdecl hkString_strCmp(const char*, const char*);',
           'int __cdecl hkString_strCmp(const char*, const char*);')
    change('int __cdecl hkString_strCmp(const char* a, const char* b);', '')

    # E2E0B0 (two paths), E2E4C0, E2EDB0 and E2E790 dispatch to +0C.
    replace('struct S00e2e0b0_Error\n', 'static __forceinline hkMemoryAllocator& S00e2e0b0_heap')
    replace('struct hkErrorR\n', 'struct hkResourceContainerR\n')
    replace('struct hkErrorE2\n', 'typedef hkArrayBase<hkResourceHandleE2*>')
    change('DAT_01268360->report(1,', 'DAT_01268360->message(1,', 3)
    replace('extern const char str_010eb234[];', 'struct hkClassR\n')
    change('str_010eb20c', '"Class mismatch, cannot resolve link: "')
    change('str_010eb234', '" != "')
    change('str_010eb1c4', r'".\\ResourceDatabase\\hkResourceHandle.cpp"')

    # C908C0 / C90940: the link output grows in 16-byte units, the
    # temporary string in bytes, and the child array in pointer slots.
    change('void hkArrayUtil__reserve(void*, S00e2e0b0_Array*, int, int);', '')
    change('hkArrayUtil__reserve(&allocator, this, n, 16);',
           'hkArrayUtil::_reserve(allocator, this, n, sizeof(S00e2e0b0_Output));')
    change('void __cdecl hkArrayUtil__reserve(hkMemoryAllocator* mem, void* array, int numElem, int sizeElem);', '')
    change('hkArrayUtil__reserve(&heap, this, newCap, 1);', 'hkArrayUtil::_reserve(heap, this, newCap, 1);')
    change('void __cdecl hkArrayUtil_reserveMore(hkMemoryAllocator* mem, void* array, int sizeElem) throw();', '')
    change('hkArrayUtil_reserveMore(reinterpret_cast<hkMemoryAllocator*>(router->m_heap), this,',
           'hkArrayUtil::_reserveMore(router->heap(), this,')
    change('void hkString_memCpy(char*, const char*, int);', '#include "fnv_win32_hk_pack.h"')

    # C90510 / C905B0 are the locked operations on hkReferencedObject.
    replace('    __declspec(nothrow) void RetainReference() const throw();',
            '    int parentTo(hkMemoryResourceContainer*')
    change('RetainReference();', 'addReference();', 2)
    guards = '''static_assert(sizeof(S00e2e0b0_Output) == 16);
static_assert(sizeof(hkMemoryResourceContainer) == 0x28);
static_assert(offsetof(hkMemoryResourceContainer, m_parent) == 0xc);
static_assert(offsetof(hkMemoryResourceContainer, m_children) == 0x1c);
static_assert(sizeof(hkRefPtrE2E<hkMemoryResourceContainer>) == 4);
'''
    return '#include "hkError.h"\n#include "fnv_native_havok_base.h"\n' + source + '\n' + guards
