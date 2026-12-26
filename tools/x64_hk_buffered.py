"""Win32 Havok buffered I/O. Keep the original matching units intact."""
import re
from x64_hk_text import STRINGS, STREAM

WRITER = 'src/havok/common/base/system/io/writer/buffered/hkbufferedstreamwriter.cpp'
OSTREAM = 'src/havok/common/base/system/io/ostream/hkostream.cpp'
ERROR = 'src/havok/common/base/system/error/hkerror.cpp'
TRACK = 'src/havok/animation/animation/animation/util/hkatrackanalysis.cpp'
ROUTER = 'src/havok/common/base/memory/router/hkmemoryrouter.cpp'
ALLOC = 'src/staging/blk_00c80000_o2.cpp'
ATTRIBUTES = 'src/havok/common/scenedata/attributes/hkxattributegroup.cpp'
SIMULATION = 'src/havok/physics/dynamics/world/simulation/multithreaded/hkpmultithreadedsimulation.cpp'
MAPPER = ('src/havok/animation/animation/mapper/'
          'hkaskeletonmapperutils_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp')


def port_hk_buffered(source, relative):
    def replace(start, end, text=''):
        nonlocal source
        begin = source.index(start)
        finish = source.index(end, begin)
        source = source[:begin] + text + source[finish:]

    if relative == 'include/hkOstream.h':
        anchor = '    hkStreamWriter* m_writer;'
        if source.count(anchor) != 1:
            raise ValueError('Unexpected hkOstream layout')
        return source.replace(anchor, '''    explicit hkOstream(hkStreamWriter* destination);
    static void operator delete(void* object) noexcept;
    const hkClass* getClassType() const override;
    void calcContentStatistics(hkStatisticsCollector*, const hkClass*) const override;
''' + anchor)
    if relative == WRITER:
        methods = re.findall(r'// @fnv 0x00([0-9a-f]+)', source)
        if sorted(methods) != ('d27210 d27260 d272e0 d27300 d27340 d27380 d273f0 '
                               'd27420 d27460 d274c0 d27520 d27560 d27570').split():
            raise ValueError('Unexpected hkBufferedStreamWriter methods')
        return '#include "fnv_win32_hk_buffered.inl"\n'
    if relative == OSTREAM:
        replace('extern char _DAT_010c9314;', 'struct DDCC60WorldStandIn',
                '#include "fnv_win32_hk_ostream.inl"\n\n')
        replace('extern int g_unk01268560;', 'extern int DAT_01268ad8;')
        replace('struct FUN_00cc04a0_Slots', 'class FUN_00cc06f0')
        # CC9F60: CC0500, five CC01C0 insertions, CC00E0.
        replace('struct BoolType\n', 'struct MoppCodeHeader')
        source = source.replace('OStream s(szWarning,', 'hkOstream s(szWarning,')
    elif relative == ATTRIBUTES:
        replace('// Adapted from unverified 2026-10-25', '#include <xmmintrin.h>', '''
#include "hkErrStream.h"
#include "fnv_win32_hk_text.h"

// @fnv 0x00cc05a0
__declspec(nothrow) hkOstream& hkOstream::WriteName(const hkStringPtr& name) throw()
{
    FnvHkText::writeString(m_writer, name.cString());
    return *this;
}

hkOstream& hkOstream::operator<<(const hkStringPtr& name)
{
    return WriteName(name);
}

''')
    elif relative == SIMULATION:
        replace('struct MessageBuilder\n', 'struct ObjectLink\n', '#include "hkErrStream.h"\n')
        # D02E70 returns before tracing or entering the lock on a full queue.
        replace('        MessageBuilder message((char*)buffer, sizeof(buffer));',
                '        message.ProcessAndReturnValue_00cc01c0(', '''        hkErrStream message(buffer, sizeof(buffer));
''')
        replace('        message.FUN_00cc00e0();', '        return;')
    elif relative == ERROR:
        # CB1600/CB17B0 are the constructor and deleting destructor
        # supplied by the shared stream, not a second class hierarchy.
        if sorted(re.findall(r'// @fnv 0x00([0-9a-f]+)', source)) != [
                'cb1600', 'cb1660', 'cb1750', 'cb17b0']:
            raise ValueError('Unexpected hkError unit methods')
        return '#include "fnv_win32_hk_error.inl"\n'
    elif relative == TRACK:
        replace('struct TraceSink\n', 'struct TrackStatistics\n')
        replace('// Formats each statistic field', '// hkMemoryRouter is the shared memory router:',
                '#include "fnv_win32_hk_track_report.inl"\n\n')
    elif relative == MAPPER:
        # CE61C0 uses CB1600 at all twenty diagnostic sites.
        replace('// Using shared hkOstream here', 'typedef int(__cdecl* HkCompareFunc)',
                '#include "hkErrStream.h"\n')
        if source.count('FUN_00cb1600 ostr(') != 20:
            raise ValueError('Unexpected createMapping streams')
        source = source.replace('FUN_00cb1600 ostr(', 'hkErrStream ostr(')
    elif relative == 'src/staging/blk_00cc0000_o2.cpp':
        replace('// @fnv 0x00cc00b0', 'extern "C" void __cdecl _delete')
        replace('struct Param4 { int value; };', 'struct S00cc0850_Entry')
    elif relative == 'src/generated/global_object_initializers_o2.cpp':
        # Descriptors now live with the matching getClassType implementations.
        replace('// @fnv 0x00fbe250', '// @fnv 0x00fbe280')
        replace('// @fnv 0x00fbea70', '// @fnv 0x00fbeaa0')
    elif relative == ALLOC:
        replace('struct FUN_00c85620_heap', 'struct FUN_00ba87d0_holder', '''
// @fnv 0x00c85620
void* __cdecl hkMemoryRouter::alignedAlloc(Allocator& heap, int bytes, int alignment)
{
    unsigned size = static_cast<unsigned>(bytes) + alignment;
    auto* raw = static_cast<char*>(heap.blockAlloc(size + 16));
    auto address = (reinterpret_cast<unsigned>(raw) + alignment + 15) & ~(alignment - 1u);
    auto* header = reinterpret_cast<unsigned*>(address);
    header[-4] = reinterpret_cast<unsigned>(&heap);
    header[-3] = size;
    header[-2] = address - reinterpret_cast<unsigned>(raw);
    return header;
}

''')
    elif relative == STRINGS:
        replace('extern "C" void __cdecl CallSwappedArgs(BSAudio*, int);',
                'double __cdecl FUN_00ecdf2d', '''#include "fnv_win32_hk_dup.h"

// @fnv 0x00cb13c0
void __cdecl hkString_strFree(int text)
{
    // Existing Win32 dictionary callers pass one pointer-sized word.
    hkString_strFree(reinterpret_cast<char*>(text), hkMemoryRouter::getInstance().heap());
}

''')
        # CB1090 advances both pointers through the terminator. Avoid taking
        # a pointer difference between the original and an unrelated block.
        replace('// @fnv 0x00cb1090', '// Compares two byte buffers', '''// @fnv 0x00cb1090
void __cdecl hkString_strCpy(char* dst, const char* src)
{
    char c;
    do {
        c = *src++;
        *dst++ = c;
    } while (c);
}

''')
        replace('int __cdecl hkString_strDup(int a, int b);', 'struct Sink', '''// @fnv 0x00cb1410
char* __cdecl hkString_strDup_00cb1410(const char* src)
{
    hkMemoryRouter scratch;
    return hkString_strDup(src, hkMemoryRouter::getInstance().heap());
}

''')
    elif relative == STREAM:
        replace('char* __cdecl AllocateWithHeader(void* alloc, int size);',
                'extern void* g_01268358;', '''#include "fnv_win32_hk_dup.h"

// @fnv 0x00cb1160
char* __cdecl hkString_strDup(const char* src, hkMemoryAllocator& heap)
{
    char* copy = static_cast<char*>(hkMemoryRouter::easyAlloc(heap, hkString_strLen(src) + 1));
    hkString_strCpy(copy, src);
    return copy;
}

''')
        replace('int __cdecl hkMemoryRouter_easyFree(int, int);',
                'int __cdecl hkString_strLen(const char* s);', '''// @fnv 0x00cb1190
void __cdecl hkString_strFree(char* text, hkMemoryAllocator& heap)
{
    hkMemoryRouter::easyFree(heap, text);
}

''')
    elif relative == ROUTER:
        replace('struct FUN_00c85690_Allocator', 'struct Child', '''#include "hkMemoryRouter.h"

// @fnv 0x00c85690
void* __cdecl hkMemoryRouter::easyAlloc(Allocator& heap, int bytes)
{
    static_assert(sizeof(void*) == 4 && sizeof(unsigned) == 4);
    auto* header = static_cast<unsigned*>(heap.blockAlloc(static_cast<unsigned>(bytes) + 16u));
    header[1] = bytes;
    header[0] = reinterpret_cast<unsigned>(&heap);
    return header + 4;
}

''')
        replace('class MemHeap', 'struct FNV_Dispatch', '''
#include "hkMemoryRouter.h"

// @fnv 0x00c85660
void __cdecl hkMemoryRouter::alignedFree(Allocator& heap, void* memory)
{
    if (!memory)
        return;
    auto* header = static_cast<unsigned*>(memory);
    auto* raw = static_cast<char*>(memory) - header[-2];
    unsigned size = header[-3] + 16;
    header[-4] = 0;
    heap.blockFree(raw, size);
}

''')
        replace('struct FNV_Dispatch', 'struct TargetClass', '''// @fnv 0x00c856c0
void __cdecl hkMemoryRouter::easyFree(Allocator& heap, void* memory)
{
    if (!memory)
        return;
    auto* header = static_cast<unsigned*>(memory) - 4;
    const unsigned size = header[1] + 16u;
    header[0] = 0;
    // C856C0 dispatches through the caller's allocator, not the saved pointer.
    heap.blockFree(header, size);
}

''')
    return source
