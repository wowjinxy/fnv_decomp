#include <cstring>
#include <mutex>
#include <new>
#include "NiTPointerAllocator.h"

namespace {
// 0x0043a080: each block contributes all but its header to the free
// list. Slots are three native pointer words, so the same pool can
// hold either a Gamebryo list node or a pointer-map node.
struct PointerPool
{
    static constexpr unsigned kBlockSize = 2048;
    struct alignas(void*) Slot { unsigned char storage[3 * sizeof(void*)]; };
    struct Block {
        Block* previous;
#if defined(_M_IX86)
        // 0043A080: the entire first 12-byte slot is the block header.
        void* reserved[2];
#endif
        Slot slots[kBlockSize - 1];
    };
#if defined(_M_IX86)
    static_assert(offsetof(Block, slots) == 12 && sizeof(Block) == 2048 * 12);
#endif
    struct Link { Link* next; void* data; };

    std::mutex lock;
    Block* blocks = nullptr;
    Link* free = nullptr;

#if defined(_M_IX86)
    // 00A8A200: walk the block headers, never the recycled node chain.
    // SDM has quiesced pool users. The exit destructor can run afterwards.
    void Shutdown()
    {
        auto* block = blocks;
        while (block)
        {
            auto* next = block->previous;
            delete block;
            block = next;
        }
        free = nullptr;
        blocks = nullptr;
    }

    ~PointerPool() { Shutdown(); }
#else
    ~PointerPool()
    {
        while (blocks)
        {
            auto* last = blocks;
            blocks = last->previous;
            delete last;
        }
    }
#endif

    void Grow()
    {
#if defined(_M_IX86)
        blocks = new Block{blocks, {}, {}};
#else
        blocks = new Block{blocks, {}};
#endif
        for (unsigned i = kBlockSize - 1; i != 0; --i)
            ReturnSlot(blocks->slots[i - 1].storage);
    }

    void* Allocate()
    {
        const std::lock_guard<std::mutex> guard(lock);
        if (!free)
            Grow();
        auto* item = free;
        free = item->next;
        std::memset(static_cast<void*>(item), 0, sizeof(Slot));
        return item;
    }

    void Deallocate(void* item)
    {
        const std::lock_guard<std::mutex> guard(lock);
        ReturnSlot(item);
    }

    void DeallocateChain(void* item)
    {
        if (!item)
            return;
        // PC 0xb63e90 holds the pool lock across the whole chain and
        // re-enters it for each return. Use one shared lock scope here.
        const std::lock_guard<std::mutex> guard(lock);
        do
        {
            void* next;
            std::memcpy(&next, item, sizeof(next));
            ReturnSlot(item);
            item = next;
        } while (item);
    }

private:
    void ReturnSlot(void* item)
    {
        // Deallocate (0x45cee0) clears the second word, not the payload.
        free = ::new (item) Link{free, nullptr};
    }
};

PointerPool& FormPointerPool()
{
    static PointerPool pool;
    return pool;
}

// Start the pool before runtime-created static maps so their destructors
// can still return nodes at shutdown. Blocks remain lazily allocated.
[[maybe_unused]] PointerPool& startupPool = FormPointerPool();
}

template<> void* NiTPointerAllocator<unsigned>::Allocate() { return FormPointerPool().Allocate(); }
template<> void NiTPointerAllocator<unsigned>::Deallocate(void* item) { FormPointerPool().Deallocate(item); }
template<> void NiTPointerAllocator<unsigned>::DeallocateChain(void* first) { FormPointerPool().DeallocateChain(first); }
#if defined(_M_IX86)
template<> void NiTAbstractPoolAllocator<unsigned>::_SDMShutdown() { FormPointerPool().Shutdown(); }
#endif
