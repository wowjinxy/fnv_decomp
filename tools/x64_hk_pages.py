"""Use the shared embedded Win32 page server in both Havok allocators."""
import re

from x64_hk_free_lists import LARGE, STAGE

PAGES = LARGE.replace('hklargeblockallocator.cpp', 'systemmemoryblockserver/hksystemmemoryblockserver.cpp')
THREAD = 'src/havok/common/base/memory/allocator/thread/hkthreadmemory.cpp'
BASE = 'src/staging/blk_00d60000_o2.cpp'


def port_pages(source, path):
    def change(old, new='', count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'{path}: expected {count} occurrences of {old!r}')
        source = source.replace(old, new)

    def cut(start, end, new=''):
        pos = source.index(start)
        change(source[pos:source.index(end, pos)], new)

    header = '#include "fnv_win32_hk_pages.h"'
    if path == PAGES:
        addresses = sorted(re.findall(r'// @fnv 0x00([0-9a-f]+)', source))
        if addresses != 'd603f0 d60420 d60460 d60480 d60490 d604a0 d604e0 d604f0 d60530'.split():
            raise ValueError(path)
        return '#include "fnv_win32_hk_pages.inl"\n'
    if path == THREAD:
        cut('struct FUN_00d60500\n', 'class DispatchInterface\n', '''// @fnv 0x00d60500
hkSystemMemoryBlockServer::hkSystemMemoryBlockServer(hkMemoryAllocator* parent, unsigned requested)
    : used(0), limit(0), owner(parent)
{
    minimum = requested ? requested : 0x20000;
}

''')
        return header + '\n' + source
    if path == BASE:
        cut('// RTTI identifies vtable 0x010cad0c', 'extern int DAT_010d14f8;', '''// @fnv 0x00d60540
hkMemoryBlockServer* hkMemoryBlockServer::destroy(unsigned)
{
    this->~hkMemoryBlockServer();
    return this;
}

''')
        return header + '\n' + source
    if path == 'include/hkLargeBlockAllocator.h':
        change('class MemoryProvider;', header)
        change('MemoryProvider*', 'hkMemoryBlockServer*', 2)
    elif path == STAGE:
        change('hkLargeBlockAllocator::hkLargeBlockAllocator(MemoryProvider* provider)',
               'hkLargeBlockAllocator::hkLargeBlockAllocator(hkMemoryBlockServer* provider)')
    elif path == LARGE:
        cut('struct MemoryProvider\n', 'inline char* alignUp')
        change('m_provider->v08(i)', 'm_provider->GetBlockSize(i)', 2)
        change('this->m_provider->v0c(start, &start)', 'static_cast<Page*>(m_provider->allocate(start, &start))', 2)
        change('            WorkProcessor* pProcessor = (WorkProcessor*)m_provider;\n')
        change('pProcessor->process(current, value);', 'm_provider->release(current, value);')
        change('((ListTarget*)m_provider)->v10(node, value);', 'm_provider->release(node, value);')
        change('((FUN_00dd8790_owner*)m_provider)->v10(n, n->m_0c);', 'm_provider->release(n, n->unk0C);')
        change('    unsigned char b;\n    unsigned char* flag = ((FUN_00dd8790_owner*)m_provider)->v04(&b);\n    if (*flag != 0)',
               '    if (m_provider->canExtend())')
        change('unk98->allocate(uiAlignedSize)', 'm_provider->criticalAlloc(uiAlignedSize)')
        change('m_pHeap->V28(', 'm_provider->criticalFree(')
        change('unsigned char* result = m_pServer->resize(&newSize, seg, seg->m_kRayEnd, newSize, &slot);\n    if (*result == 0)',
               'if (!m_provider->resize(seg, seg->m_kRayEnd, newSize, &slot))')
    return source
