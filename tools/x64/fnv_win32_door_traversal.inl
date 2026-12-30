#include "MemoryManager.h"
#include "fnv_native_tasklets.h"
#include <cstring>

void __cdecl BSSleep(unsigned long);

// 007CB2E0 -> 00761540. Allocation dispatches through the array.
template<> unsigned DoorAStar::Connections::Add(DoorAStar::Node*& value)
{
    if (iSize == SimpleArrayStorage)
    {
        const unsigned capacity = !iSize ? 4 : iSize > 1024 ? iSize + 1024 : iSize * 2;
        pBuffer = iSize ? _Reallocate(pBuffer, capacity) : _Allocate(capacity);
        SimpleArrayStorage = capacity;
    }
    const unsigned index = iSize++;
    pBuffer[index] = value;
    return index;
}

namespace {
// 006F45C0, 006F4690, vtable 0106D91C. Unlike DoorList, the
// connections buffer belongs to the thread's general scratch allocator.
struct DoorConnections final : DoorAStar::Connections
{
    using Node = DoorAStar::Node;
    ScrapHeapBuffer* heap = MemoryManager::Instance().GetGeneralAllocator();
    Node** _Allocate(unsigned n) override
    {
        return static_cast<Node**>(heap->Allocate(n * sizeof(Node*), 4));
    }
    void _Deallocate(Node** items) override { heap->Deallocate(items); }
    Node** _Reallocate(Node** items, unsigned n) override
    {
        Node** next = _Allocate(n);
        std::memcpy(next, items, iSize * sizeof(Node*));
        _Deallocate(items);
        return next;
    }
    ~DoorConnections() override
    {
        if (pBuffer)
            _Deallocate(pBuffer);
        pBuffer = nullptr;
        iSize = SimpleArrayStorage = 0;
    }
};
static_assert(offsetof(DoorConnections, heap) == 16 && sizeof(DoorConnections) == 20);
}

// 006F3FB0. A parent cycle aborts before the second insertion.
DoorAStar::Node* DoorAStar::StepSearch()
{
    DoorConnections neighbors;
    Node* previous = current;
    current = Pop();
    if (!current)
        return nullptr;
    best = current;
    unsigned iterations = 0;
    while (current)
    {
        if (HasReachedGoal(current))
        {
            best = current;
            return current;
        }
        neighbors.iSize = 0;
        CollectConnections(current, &neighbors);
        for (unsigned i = 0; i < neighbors.iSize; ++i)
        {
            Node* n = neighbors.pBuffer[i];
            Unlink(n);
            if (current->parent == n)
                return nullptr;
            n->parent = current;
            Insert(n);
            if (n->fitness < best->fitness)
                best = n;
        }
        if (yielding && ++iterations == 50)
        {
            iterations = 0;
            BSSleep(0);
        }
        previous = current;
        current = Pop();
    }
    current = previous;
    return nullptr;
}

// 006F3D90. The original virtual call at +0xC checks the six worker IDs
// (00B02600), not the similarly numbered slot on the native interface.
bool DoorAStar::FindPath(PathSpaces* spaces, PathDoors* doors, bool useBest)
{
    yielding = GetTaskletManager().IsTaskletThread(GetCurrentThreadId());
    Node* result = StepSearch();
    Node* target = result ? result : useBest ? best : nullptr;
    if (target)
        CopyNodeListToArrays(target, spaces, doors);
    return result != nullptr;
}

// 006A8890 / 006F4480 with release enabled. Grow exactly; shrink
// only on a size reduction to at most a quarter of the old capacity.
namespace {
template<class T>
void ResizeDoorRoute(BSSimpleArray<T, 1024>& array, unsigned size)
{
    if (!size)
    {
        if (array.pBuffer)
        {
            array._Deallocate(array.pBuffer);
            array.pBuffer = nullptr;
            array.iSize = array.SimpleArrayStorage = 0;
        }
        return;
    }
    if (size > array.SimpleArrayStorage)
        array.SetReservedSize(size);
    if (size < array.iSize)
    {
        array.iSize = size;
        if (size <= array.SimpleArrayStorage / 4)
            array.SetReservedSize(size);
    }
    for (unsigned index = array.iSize; index < size; ++index)
        new (array.pBuffer + index) T;
    array.iSize = size;
}
}

// 006F4230. The initial space has no incoming teleport link.
bool DoorAStar::CopyNodeListToArrays(Node* end, PathSpaces* spaces, PathDoors* doors)
{
    if (!end)
        return false;
    unsigned count = 0;
    for (Node* n = end; n; n = n->parent)
        ++count;
    ResizeDoorRoute(*spaces, count);
    ResizeDoorRoute(*doors, count - 1);
    for (Node* n = end; n; n = n->parent)
    {
        spaces->pBuffer[--count] = n->space;
        if (count)
            doors->pBuffer[count - 1] = n->via;
    }
    return true;
}
