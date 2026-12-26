"""Win32 binary packfile header array, alignment and growth callers."""


def port_binary_arrays(source):
    def change(old, new, n=1):
        nonlocal source
        if source.count(old) != n:
            raise ValueError('Review binary writer: ' + old)
        source = source.replace(old, new)

    # DBD847 and DBD2F1: pair data, not audio streams.
    change('extern void __cdecl ResizeAudioStream(void* mem, void* array, unsigned int sizeElem);', '', 2)
    change('hkMemoryRouter* holder = (hkMemoryRouter*)hkMemoryRouter_getInstance();',
           'static_assert(sizeof(FUN_00dbd820_pair) == 8);\n'
           '    auto& holder = hkMemoryRouter::getInstance();')
    change('ResizeAudioStream(holder->m_heap, this, 8);',
           'hkArrayUtil::_reserveMore(holder.heap(), this, 8);')
    change('ResizeAudioStream(router.m_heap, &a, 8);',
           'hkArrayUtil::_reserveMore(router.heap(), &a, 8);')
    change('ExpandOne(work.a4, *(hkMemoryRouter*)hkMemoryRouter_getInstance())',
           'ExpandOne(work.a4, hkMemoryRouter::getInstance())')
    change('Reserve(A& array, BDBD910Allocator& alloc, int n, int size)',
           'Reserve(A& array, hkMemoryAllocator& alloc, int n, int size)')
    change('hkArrayUtil__reserve(&alloc, &array, cap, size);',
           'hkArrayUtil::_reserve(alloc, &array, cap, size);')
    change('BDBD910Allocator& alloc = (BDBD910Allocator&)((hkMemoryRouter*)hkMemoryRouter_getInstance())->heap();',
           'auto& alloc = hkMemoryRouter::getInstance().heap();', 2)
    change('Reserve(a, alloc, n, 52);', 'static_assert(sizeof(Entry52) == 52);\n    Reserve(a, alloc, n, 52);')
    change('Reserve(a, alloc, n, 8);', 'static_assert(sizeof(Pair8) == 8);\n    Reserve(a, alloc, n, 8);')

    # DBCDD0 uses the in-place buffer up to 32 bytes. Slot +10 is bufFree.
    start = source.index('static __declspec(noinline) void padUp(ClockObj*')
    end = source.index('struct Work\n', start)
    source = source[:start] + '''static __declspec(noinline) void padUp(ClockObj* w, unsigned int pad)
{
    padUp(reinterpret_cast<S00dbcdd0_Obj*>(w), pad);
}

''' + source[end:]
    change('S00dbcdd0_Alloc& heap = (S00dbcdd0_Alloc&)((hkMemoryRouter*)hkMemoryRouter_getInstance())->heap();',
           'auto& heap = hkMemoryRouter::getInstance().heap();')
    change('S00dbcdd0_Alloc& heap2 = (S00dbcdd0_Alloc&)((hkMemoryRouter*)hkMemoryRouter_getInstance())->heap();',
           'auto& heap2 = hkMemoryRouter::getInstance().heap();')
    change('hkArrayUtil__reserve(&heap, &arr.m_data, newCap, 1);',
           'hkArrayUtil::_reserve(heap, &arr, newCap, 1);')
    change('heap2.Free(arr.m_data, capFlags & 0x3fffffff);', 'heap2.bufFree(arr.m_data, capFlags & 0x3fffffff);')

    # DBD720 reads the header count at +4. Lift the actual section writer
    # ahead of save so its receiver and the context prefix are visible.
    start = source.index('namespace SectionTagsPrivate {')
    end = source.index('\n}', source.index('\n}', source.index('void Writer::hkBinaryPackfileWriter_fillSectionTags', start)) + 2) + 2
    tags = source[start:end]
    source = source[:start] + source[end:]
    change('namespace fnv_00dbd620 {', tags + '\n\nnamespace fnv_00dbd620 {')
    change('unsigned int __cdecl Object_ComputeValue_00dbd720(unsigned int arg);', '')
    change('extern "C" unsigned int __cdecl Object_ComputeValue_00dbd720(const HeaderArray* headers);',
           '''static_assert(sizeof(Header) == 48 && offsetof(Header, dataStart) == 20);
static_assert(offsetof(Context, headers) == 4 && offsetof(HeaderArray, size) == 4);''')
    change('BDBD910Allocator& allocator = (BDBD910Allocator&)((hkMemoryRouter*)hkMemoryRouter_getInstance())->heap();',
           'static_assert(offsetof(Writer, tags) == 0x64 && offsetof(Writer, tagCount) == 0x68);\n'
           '    auto& allocator = hkMemoryRouter::getInstance().heap();')
    change('hkArrayUtil__reserve(&allocator, headers, count < capacity ? capacity : count, 48);',
           'hkArrayUtil::_reserve(allocator, headers, count < capacity ? capacity : count, sizeof(Header));')
    change('(Object_ComputeValue_00dbd720)(headers)', 'Object_ComputeValue_00dbd720(reinterpret_cast<unsigned>(headers))')
    change('    void hkBinaryPackfileWriter_fillSectionTags(void* p);', '')
    change('    hkBinaryPackfileWriter_fillSectionTags(&obj);',
           '''    static_assert(offsetof(S_00dbd620_Obj, unk04) == 4 && offsetof(S_00dbd620_Obj, unk08) == 8);
    reinterpret_cast<SectionTagsPrivate::Writer*>(this)->hkBinaryPackfileWriter_fillSectionTags(
        reinterpret_cast<SectionTagsPrivate::Context*>(&obj));''')
    # DBD67F: options in eax, the embedded sink in edi, stream and count on the stack.
    start = source.index('static __declspec(noinline) void S_00dbd620_Helper')
    source = source[:start] + source[source.index('struct S_00dbd620_Owner', start):]
    change('namespace fnv_00dbd620 {', '''struct Dbc860Src;
struct Dbc860Sink;
static __declspec(noinline) void __cdecl saveFileHeader(Dbc860Src*, int, int, Dbc860Sink*);

namespace fnv_00dbd620 {''')
    change('S_00dbd620_Helper((void*)&obj.unk20, (void*)options, obj.unk1c, obj.unk08);',
           '''static_assert(offsetof(S_00dbd620_Obj, unk1c) == 0x1c && offsetof(S_00dbd620_Obj, unk20) == 0x20);
    saveFileHeader(reinterpret_cast<Dbc860Src*>(options), reinterpret_cast<int>(obj.unk1c),
                   reinterpret_cast<int>(obj.unk08), reinterpret_cast<Dbc860Sink*>(&obj.unk20));''')
    return source
