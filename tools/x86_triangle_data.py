"""Win32 triangle indices, shared-normal storage and screen-data lifetimes."""
from x86_doors import block, edit
from x86_screen_geometry import MAIN, SCREEN

SHAPE = MAIN + 'nitrishapedata.cpp'
STORAGE = MAIN + 'nitrishapedata.inl'
NORMALS = MAIN + 'console/nitrishapedata_console.cpp'
UNIT = MAIN + 'nitrishapedata_h_unit.cpp'


def triangle_data(text, path):
    if path == STORAGE:
        # 00401050 iterates over rows at load time, not two global blocks at startup.
        return STORAGE_TYPES
    if path == UNIT:
        return text + STORAGE_METHODS
    if path == NORMALS:
        return block(text, 'class NiTriShapeData__SharedNormalArray\n', '// @fnv 0x00a8ed40',
                     '#include "../nitrishapedata.inl"\n\n')
    if path == SHAPE:
        return shape_storage(text)
    return text


STORAGE_TYPES = r'''
#pragma once
#include <stddef.h>

class NiTriShapeData__SharedNormalArray {
public:
    unsigned short m_usNormalCount;
    unsigned short* m_pusNormalIndices;
    NiTriShapeData__SharedNormalArray() noexcept;
    void SetArray(unsigned short count, unsigned short* indices) {
        m_usNormalCount = indices ? count : 0;
        m_pusNormalIndices = count ? indices : nullptr;
    }
    static void* operator new[](size_t bytes) noexcept;
};

class NiTriShapeData__SNAMemBlock {
public:
    unsigned short* m_pIndices;
    unsigned short* m_pCurrentIndex;
    unsigned int m_uiIndexCapacity;
    unsigned int m_uiUsedIndexCount; // remaining, decremented on each reservation
    NiTriShapeData__SNAMemBlock* m_pkNext;
    explicit NiTriShapeData__SNAMemBlock(unsigned capacity) noexcept;
    ~NiTriShapeData__SNAMemBlock();
    static void* operator new(size_t bytes) noexcept;
    static void operator delete(void* block) noexcept;
};
static_assert(sizeof(NiTriShapeData__SharedNormalArray) == 8);
static_assert(sizeof(NiTriShapeData__SNAMemBlock) == 0x14);
static_assert(offsetof(NiTriShapeData__SNAMemBlock, m_pkNext) == 0x10);
'''

STORAGE_METHODS = r'''
#include "MemoryManagerGlobals.h"
#include "fnv_native_allocator.h"

// @fnv 0x00a7b870
NiTriShapeData__SharedNormalArray::NiTriShapeData__SharedNormalArray() noexcept
    : m_usNormalCount(0), m_pusNormalIndices(nullptr) {}

void* NiTriShapeData__SharedNormalArray::operator new[](size_t bytes) noexcept
{
    return g_memoryManager.Allocate(bytes);
}

void* NiTriShapeData__SNAMemBlock::operator new(size_t bytes) noexcept
{
    return g_memoryManager.Allocate(bytes);
}
void NiTriShapeData__SNAMemBlock::operator delete(void* block) noexcept
{
    g_memoryManager.Deallocate(block);
}

// 00A7BA7C and 00A7BB20: only the index payload is NiMalloc storage.
NiTriShapeData__SNAMemBlock::NiTriShapeData__SNAMemBlock(unsigned capacity) noexcept
    : m_pIndices(static_cast<unsigned short*>(_NiMalloc_00aa1070(capacity * 2))),
      m_pCurrentIndex(m_pIndices), m_uiIndexCapacity(capacity),
      m_uiUsedIndexCount(capacity), m_pkNext(nullptr) {}

// @fnv 0x00a7b880
NiTriShapeData__SNAMemBlock::~NiTriShapeData__SNAMemBlock()
{
    _NiFree_00aa10f0(m_pIndices);
    delete m_pkNext;
}
'''

TEARDOWN = r'''
static_assert(sizeof(NiTriShapeData) == 0x58);
static_assert(offsetof(NiTriShapeData, m_pusTriList) == 0x48);
static_assert(offsetof(NiTriShapeData, m_pkSharedNormals) == 0x4c);
static_assert(offsetof(NiTriShapeData, m_pkSNAMemoryBlocks) == 0x54);

// @fnv 0x00a7b8c0
NiTriShapeData::~NiTriShapeData()
{
    if (m_pusTriList)
        _NiFree_00aa10f0(m_pusTriList);
    delete m_pkSNAMemoryBlocks;
    g_memoryManager.Deallocate(m_pkSharedNormals);
}

// Non-deleting base teardown for the remaining derived deleting destructors.
void __fastcall FUN_00a7b8c0(void* data)
{
    static_cast<NiTriShapeData*>(data)->NiTriShapeData::~NiTriShapeData();
}

'''


def shape_storage(text):
    text = '#include "nitrishapedata.inl"\n#include "MemoryManagerGlobals.h"\n#include "fnv_native_allocator.h"\n' + text
    text = block(text, 'struct FUN_00a7b870_T\n', '}  // namespace fnv_00a7b8c0', TEARDOWN)
    text = edit(text, '}  // namespace fnv_00a7b8c0', '')
    text = edit(text, 'void __cdecl _NiFreeAlias(void*);', '')
    text = edit(text, '_NiFreeAlias(self->m_pusTriList);', '_NiFree_00aa10f0(self->m_pusTriList);')
    text = edit(text, 'struct SharedNormalArrayS\n{\n    unsigned short m_usSize;\n    unsigned short* m_pusArray;\n};', '')
    text = edit(text, '    SharedNormalArrayS*& pkSharedNormals = reinterpret_cast<SharedNormalArrayS*&>(m_pkSharedNormals);',
                '    const auto* pkSharedNormals = m_pkSharedNormals;')
    text = edit(text, 'pkSharedNormals[usI].m_usSize', 'pkSharedNormals[usI].m_usNormalCount')
    text = edit(text, 'pkSharedNormals[usI].m_pusArray', 'pkSharedNormals[usI].m_pusNormalIndices')
    text = block(text, 'namespace fnv_00a7b940 {', 'static inline NiBinaryStream* GetIstr', 'namespace fnv_00a7b940 {\n')
    text = edit(text, 'fnv_00a7b940::NiMalloc(', '_NiMalloc_00aa1070(')
    text = edit(text, 'reinterpret_cast<fnv_00a7b940::FUN_00a7b870*&>(m_pkSharedNormals)', 'm_pkSharedNormals', 2)
    text = edit(text, 'new fnv_00a7b940::FUN_00a7b870[', 'new NiTriShapeData__SharedNormalArray[')
    text = edit(text, 'reinterpret_cast<IndexBufferBlock*&>(m_pkSNAMemoryBlocks)', 'm_pkSNAMemoryBlocks', 5)
    return edit(text, 'IndexBufferBlock', 'NiTriShapeData__SNAMemBlock', 3)
