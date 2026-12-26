"""Restore the array writer's Win32 stream slots and borrowed/owned lifetimes."""
from x64_hk_buffered import OSTREAM

ARRAY = 'src/havok/common/base/system/io/writer/array/hkarraystreamwriter.cpp'
INSPECT = 'src/havok/common/visualize/process/hkinspectprocess.cpp'
SNAPSHOT = ('src/havok/physics/utilities/visualdebugger/viewer/dynamics/'
            'hkpworldsnapshotviewer_ehsc_noehsc_variant.cpp')


def port_array_writer(source, relative):
    def change(old, new):
        nonlocal source
        if source.count(old) != 1:
            raise ValueError(f'{relative}: expected one {old!r}')
        source = source.replace(old, new)

    def span(first, last, replacement=''):
        begin = source.index(first)
        change(source[begin:source.index(last, begin)], replacement)

    if relative == 'include/hkOstream.h':
        change('class hkStringPtr;', '''class hkStringPtr;
struct hkContainerHeapAllocator;
template <typename T, typename Allocator> class hkArray;''')
        change('    explicit hkOstream(hkStreamWriter* destination);',
               '''    explicit hkOstream(hkStreamWriter* destination);
    explicit hkOstream(const char* filename);
    explicit hkOstream(hkArray<char, hkContainerHeapAllocator>& buffer);''')
    elif relative == 'include/hkArrayStreamWriter.h':
        change('class hkCharArray;', '#include <cstddef>')
        change('hkCharArray* arr', 'hkArray<char>* arr')
        span('    virtual int write', '    hkArray<char>* m_arr;', '''    static void operator delete(void*) noexcept;
    const hkClass* getClassType() const override;
    void calcContentStatistics(hkStatisticsCollector*, const hkClass*) const override;
    hkBool isOk() const override;
    int write(const void*, int) override;
    hkBool seekTellSupported() const override;
    hkResult seek(int, SeekWhence) override;
    int tell() const override;
    void Reset();

''')
        source += '''
static_assert(sizeof(hkArrayStreamWriter) == 20);
static_assert(offsetof(hkArrayStreamWriter, m_arr) == 8);
static_assert(offsetof(hkArrayStreamWriter, m_offset) == 12);
static_assert(offsetof(hkArrayStreamWriter, m_ownerShip) == 16);
'''
    elif relative == OSTREAM:
        span('__forceinline hkMemoryAllocator& hkContainerHeapAllocator::get',
             '#include "fnv_win32_hk_ostream.inl"', '#include "fnv_win32_hk_byte_array.inl"\n')
        span('extern hkMemoryRouter* _D1A0E0GetMemoryRouter();', 'struct CpuInterface\n')
        span('extern int DAT_01268ad8;', 'namespace fnv_00cc0690 {',
             '#include "fnv_win32_hk_array_ostream.inl"\n\n')
        span('namespace fnv_00cc06f0 {', 'struct GlobalObject_0045cfe0\n')
        change('    FUN_00cc06f0* m_pChildAtom;', '    hkArrayStreamWriter* m_pChildAtom;')
        change('new FUN_00cc06f0(owner, 1);', 'new hkArrayStreamWriter(static_cast<hkArray<char>*>(owner), 1);')
    elif relative == ARRAY:
        span('extern "C" void* __cdecl fnv_zlib_memset', 'template <class T>\n__forceinline void hkArrayBase<T>::_setSize',
             '#include <cstring>\n')
        change('fnv_zlib_memset(dst, fill, count);', 'std::memset(dst, fill, count);')
        change('// Kept locally: include/hkArrayStreamWriter.h does not declare Reset or Seek.', '')
        span('struct FNVWriter\n', 'inline void hkDeallocateChunkD469', '''#include "hkStatisticsCollector.h"
static_assert(offsetof(hkStatisticsCollector, m_includeUnmanagedArrayMemory) == 16);

// @fnv 0x00d46770
void hkArrayStreamWriter::calcContentStatistics(hkStatisticsCollector* collector, const hkClass*) const
{
    if (!m_arr || ((m_arr->m_iCapacityState & 0x80000000) && !collector->m_includeUnmanagedArrayMemory))
        return;
    const int capacity = m_arr->getCapacity();
    const int bytes = m_arr->m_data ?
        hkMemoryRouter::getInstance().heap().getAllocatedSize(m_arr->m_data, capacity) : capacity;
    collector->AddMemoryChunk(3, "array", m_arr->m_data, m_arr->getSize(), bytes);
}

''')
        change('int hkArrayStreamWriter::Seek(int offset, int whence)',
               'hkResult hkArrayStreamWriter::seek(int offset, SeekWhence whence)')
        change('iAbsOffset = m_offset + offset;', 'iAbsOffset = int(unsigned(m_offset) + unsigned(offset));')
        change('iAbsOffset = m_arr->GetLogicalSize() - offset;',
               'iAbsOffset = int(unsigned(m_arr->getSize()) - unsigned(offset));')
        change('m_offset = iAbsOffset;\n        return 0;\n    }\n    return 1;',
               'm_offset = iAbsOffset;\n        return HK_SUCCESS;\n    }\n    return HK_FAILURE;')
        span('void __cdecl ResizeAudioStream(void*, void*, int);', '// @fnv 0x00d467c0',
             '#include "fnv_win32_hk_pack.h"\n\n')
        change('ResizeAudioStream(router->m_heap, blocks, 4);', 'hkArrayUtil::_reserveMore(router->heap(), blocks, 4);')
    elif relative == INSPECT:
        source = '#include "fnv_win32_hk_byte_array.inl"\n' + source
        change('hkArrQLocalForm<char> buffer;', 'hkArray<char> buffer;')
        change('writer(reinterpret_cast<hkCharArray*>(&buffer), 1);', 'writer(&buffer, 1);')
    elif relative == SNAPSHOT:
        change('#include "../../../../../../../include/hkCharArray.h"', '#include "fnv_win32_hk_byte_array.inl"')
        span('inline hkMemoryAllocator& containerHeap()', 'extern StructureLayoutRules DAT_010d6ae8;')
        change('hkCharArray storage;', 'hkArray<char> storage;')
        change('storage.SetSizeAndGrow(0);', 'storage.m_iElementCount = 0;')
        change('storage.begin()', 'storage.m_data')
    return source
