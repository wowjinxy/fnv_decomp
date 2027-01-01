#include <d3d9.h>
#include "fnv_native_allocator.h"
#include "NiTMallocInterface.h"
#define FNV64_NITARRAY_INLINE_BODIES
#include "fnv_win32_vb_set.h"
#undef FNV64_NITARRAY_INLINE_BODIES

extern bool DAT_0126f0d0;
namespace {
NiVBBlock* freeBlocks; // 0126FA30
NiVBChip* freeChips;   // 0126FA58

// A64330 / A90180: reuse a vacant index, otherwise append. Only grow the
// storage when appending at capacity; indices survive interior removals.
template<class T> unsigned insertSlot(NiTPrimitiveArray<T*>& slots, T* item)
{
    if (!item)
        return ~0u;
    unsigned index = 0;
    while (index < slots.m_usSize && slots.m_pBase[index])
        ++index;
    if (index == slots.m_usMaxSize) {
        slots.m_usMaxSize = static_cast<unsigned short>(index + slots.m_usGrowBy);
        T** old = slots.m_pBase;
        slots.m_pBase = NiTMallocInterface<T*>::Allocate(slots.m_usMaxSize);
        for (unsigned i = 0; i < index; ++i)
            slots.m_pBase[i] = old[i];
        NiTMallocInterface<T*>::Deallocate(old);
    }
    slots.SetAt(index, item);
    return index;
}

// A93C50 shortens by just one when removing the final entry. BA3AA0
// (used for chips) instead stores null without shortening the array.
NiVBBlock* takeBlock(NiTPrimitiveArray<NiVBBlock*>& slots, unsigned index)
{
    if (index >= slots.m_usSize)
        return nullptr;
    NiVBBlock* block = slots.m_pBase[index];
    slots.SetAt(index, nullptr);
    if (index + 1 == slots.m_usSize)
        --slots.m_usSize;
    return block;
}

// E94330: release the COM resource before returning a block to the pool.
// ClearAllData preserves the array's storage for the next use.
void recycleBlock(NiVBBlock* block)
{
    if (!block)
        return;
    if (block->m_pkVB) {
        block->m_pkVB->Release();
        block->m_pkVB = nullptr;
    }
    block->ClearAllData();
    if (freeBlocks)
        freeBlocks->m_pkPrevBlock = block;
    block->m_pkNextBlock = freeBlocks;
    freeBlocks = block;
}
}

template<class T> T* NiTMallocInterface<T>::Allocate(unsigned count)
{
    auto* data = static_cast<T*>(_NiMalloc_00aa1070(count * sizeof(T)));
    for (unsigned i = 0; i < count; ++i)
        data[i] = nullptr;
    return data;
}
template<class T> void NiTMallocInterface<T>::Deallocate(T* items)
{
    _NiFree_00aa10f0(items);
}

// E942D0
void NiVBBlock::ClearAllData()
{
    m_pkSet = nullptr;
    m_pkVB = nullptr;
    m_uiSize = m_uiFVF = m_uiFlags = m_uiIndex = m_uiUsage = m_uiPool = 0;
    m_uiEnd = m_uiTail = m_uiFree = 0;
    for (unsigned i = 0; i < m_apkChips.m_usSize; ++i)
        m_apkChips.m_pBase[i] = nullptr;
    m_apkChips.m_usSize = m_apkChips.m_usESize = 0;
    m_pkNextBlock = m_pkPrevBlock = nullptr;
}

// E94290 / E98610 / E98640. The chip merely borrows its block's VB.
void __cdecl NiVBSet_DeleteBlocks()
{
    for (NiVBChip* chip = freeChips; chip;) {
        NiVBChip* next = chip->m_pkNextChip;
        chip->m_pkVB = nullptr;
        delete chip;
        chip = next;
    }
    freeChips = nullptr;
    for (NiVBBlock* block = freeBlocks; block;) {
        NiVBBlock* next = block->m_pkNextBlock;
        delete block;
        block = next;
    }
    freeBlocks = nullptr;
}

// E98660 / E985A0. Batch count at 011C1118.
NiVBChip* NiVBBlock::AllocateChip(unsigned bytes)
{
    if (m_uiTail < bytes)
        return nullptr;
    if (!freeChips) {
        for (unsigned i = 0; i < 32; ++i) {
            NiVBChip* chip = new NiVBChip{};
            chip->m_pkNextChip = freeChips;
            if (freeChips)
                freeChips->m_pkPrevChip = chip;
            freeChips = chip;
        }
    }
    NiVBChip* chip = freeChips;
    freeChips = chip->m_pkNextChip;
    if (freeChips)
        freeChips->m_pkPrevChip = nullptr;
    chip->m_pkNextChip = chip->m_pkPrevChip = nullptr;
    chip->m_pkBlock = this;
    chip->m_pkVB = m_pkVB;
    chip->m_uiOffset = m_uiEnd;
    chip->m_uiSize = bytes;
    m_uiEnd += bytes;
    m_uiTail -= bytes;
    m_uiFree -= bytes;
    chip->m_uiIndex = insertSlot(m_apkChips, chip);
    return chip;
}

// E98500: a gap is free, but only a suffix can be handed out again.
unsigned NiVBBlock::FreeChip(unsigned index)
{
    NiVBChip* chip = m_apkChips.m_pBase[index];
    if (!chip)
        return 0;
    unsigned bytes = chip->m_uiSize;
    if (m_uiEnd - bytes == chip->m_uiOffset) {
        m_uiEnd = 0;
        for (unsigned i = 0; i < index; ++i) {
            NiVBChip* other = m_apkChips.m_pBase[i];
            if (other && other->m_uiOffset + other->m_uiSize > m_uiEnd)
                m_uiEnd = other->m_uiOffset + other->m_uiSize;
        }
    }
    m_uiTail = m_uiSize - m_uiEnd;
    m_uiFree += bytes;
    m_apkChips.SetAt(index, nullptr);
    chip->m_pkPrevChip = nullptr;
    chip->m_pkNextChip = freeChips;
    if (freeChips)
        freeChips->m_pkPrevChip = chip;
    freeChips = chip;
    return bytes;
}

// E94B00: defaults at 011C0CE0 and 011C0CE4.
NiVBSet::NiVBSet()
    : m_uiIndex(0), m_uiFVF(0), m_uiFlags(0), m_uiBlockSize(0x10000),
      m_pkD3DDevice(nullptr), m_uiUsage(0), m_uiPool(0), m_pkFirst(nullptr), m_uiThreshold(128)
{}

// E94B80 / E941A0
NiVBSet* NiVBSet::Create(unsigned bytes, IDirect3DDevice9* device, unsigned fvf,
                         unsigned flags, unsigned index)
{
    auto* set = new NiVBSet;
    if (set) {
        set->m_uiBlockSize = bytes;
        set->m_pkD3DDevice = device;
        if (device)
            device->AddRef();
        set->m_uiFVF = fvf;
        set->m_uiFlags = flags;
        set->m_uiIndex = index;
        set->m_uiUsage = D3DUSAGE_WRITEONLY | ((flags & 0x80000000u) ? D3DUSAGE_SOFTWAREPROCESSING : 0);
        set->m_uiPool = DAT_0126f0d0 ? D3DPOOL_DEFAULT : D3DPOOL_MANAGED;
    }
    return set;
}

// E943C0
NiVBSet::~NiVBSet()
{
    for (unsigned i = 0; i < m_kBlockArray.m_usSize; ++i)
        recycleBlock(takeBlock(m_kBlockArray, i));
    if (m_pkD3DDevice)
        m_pkD3DDevice->Release();
    m_pkD3DDevice = nullptr;
}

// E94150 / E941D0: leave the removed block's own links alone.
void NiVBSet::RemoveNode(NiVBBlock* block)
{
    NiVBBlock* current = m_pkFirst;
    while (current && current != block)
        current = current->m_pkNextBlock;
    if (!current)
        return;
    if (current->m_pkNextBlock)
        current->m_pkNextBlock->m_pkPrevBlock = current->m_pkPrevBlock;
    if (current->m_pkPrevBlock)
        current->m_pkPrevBlock->m_pkNextBlock = current->m_pkNextBlock;
    if (current == m_pkFirst)
        m_pkFirst = current->m_pkNextBlock;
}

NiVBBlock* NiVBSet::RemoveFirstNodeAtLeast(unsigned bytes)
{
    NiVBBlock* block = m_pkFirst;
    while (block && block->m_uiTail < bytes)
        block = block->m_pkNextBlock;
    if (block)
        RemoveNode(block);
    return block;
}

// E94220: equal-sized entries retain insertion order.
void NiVBSet::InsertSortedNode(NiVBBlock* block)
{
    NiVBBlock* previous = nullptr;
    NiVBBlock* next = m_pkFirst;
    while (next && next->m_uiTail <= block->m_uiTail) {
        previous = next;
        next = next->m_pkNextBlock;
    }
    block->m_pkNextBlock = next;
    block->m_pkPrevBlock = previous;
    if (next)
        next->m_pkPrevBlock = block;
    if (previous)
        previous->m_pkNextBlock = block;
    else
        m_pkFirst = block;
}

// E94580 / E944F0: only take a pool entry after successful device allocation.
NiVBBlock* NiVBSet::CreateBlock(unsigned bytes)
{
    if (!(m_uiFlags & 0x10000000) && bytes <= m_uiBlockSize)
        bytes = m_uiBlockSize;
    IDirect3DVertexBuffer9* buffer = nullptr;
    if (FAILED(m_pkD3DDevice->CreateVertexBuffer(bytes, m_uiUsage, m_uiFVF,
                static_cast<D3DPOOL>(m_uiPool), &buffer, nullptr)))
        return nullptr;
    if (!freeBlocks) {
        for (unsigned i = 0; i < 32; ++i) { // 011C0CDC
            auto* block = new NiVBBlock;
            block->ClearAllData();
            if (freeBlocks)
                freeBlocks->m_pkPrevBlock = block;
            block->m_pkNextBlock = freeBlocks;
            freeBlocks = block;
        }
    }
    NiVBBlock* block = freeBlocks;
    freeBlocks = block->m_pkNextBlock;
    if (freeBlocks)
        freeBlocks->m_pkPrevBlock = nullptr;
    block->m_pkNextBlock = block->m_pkPrevBlock = nullptr;
    block->m_pkSet = this;
    block->m_pkVB = buffer;
    block->m_uiSize = block->m_uiTail = block->m_uiFree = bytes;
    block->m_uiFVF = m_uiFVF;
    block->m_uiFlags = m_uiFlags;
    block->m_uiPool = m_uiPool;
    block->m_uiUsage = m_uiUsage;
    block->m_uiIndex = insertSlot(m_kBlockArray, block);
    return block;
}

// E94650
NiVBChip* NiVBSet::AllocateChip(unsigned bytes, bool forceNewBlock)
{
    NiVBBlock* block = forceNewBlock ? nullptr : RemoveFirstNodeAtLeast(bytes);
    if (!block)
        block = CreateBlock(bytes);
    if (!block)
        return nullptr;
    NiVBChip* chip = block->AllocateChip(bytes);
    if (block->m_uiTail > m_uiThreshold)
        InsertSortedNode(block);
    return chip;
}

// E94490
void NiVBSet::FreeChip(unsigned index, unsigned chip)
{
    NiVBBlock* block = m_kBlockArray.m_pBase[index];
    if (!block)
        return;
    unsigned tail = block->m_uiTail;
    block->FreeChip(chip);
    if (tail == block->m_uiTail)
        return;
    RemoveNode(block);
    if (block->m_uiFree == block->m_uiSize) {
        takeBlock(m_kBlockArray, index);
        recycleBlock(block);
    } else {
        InsertSortedNode(block);
    }
}
