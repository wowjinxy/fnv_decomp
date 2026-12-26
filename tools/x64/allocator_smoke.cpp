#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#undef CreateProcess
#include "fnv_native_allocator.h"
#include "AutoMemContext.h"
#include "IMemoryHeap.h"
#include "MEM_CONTEXT.h"
#include "MemoryManagerGlobals.h"
#include "NiMemObject.h"
#include "hkMemorySystem.h"
#include "hkArray.h"
#if defined(_M_IX86)
#include "fnv_win32_dirty_list.h"
#include "fnv_win32_dict_arrays.inl"
#include "fnv_win32_mesh_reset.h"
#endif
#include "hkMonitorStream.h"
#include "fnv_win32_monitor_slot.h"
#include "fnv_native_havok_memory.h"
#include "fnv_native_havok_system.h"
#include "fnv_native_havok_services.h"
#include "HavokStreambufFactory.h"
#include "fnv_native_havok_ref.h"
#include "fnv_native_havok_types.h"
#include "fnv_native_havok_trace.h"
#include "fnv_native_havok_builders.h"
#include "fnv_native_havok_compat.h"
#include "hkError.h"
#include "hkClass.h"
#include "hkClassMember.h"
#include "hkFileSystem.h"
#include "hkProcessFactory.h"
#include "hkStreamWriter.h"
#include "hkVtableClassRegistry.h"
#pragma warning(push)
#pragma warning(disable: 4324 4458) // aligned legacy filter and hkVector4 parameter
#include "hkpWorldCinfo.h"
#include "fnv_world_maintenance.h"
#include "fnv_rigid_body_config.h"
#include "fnv_world_tracks.h"
#include "hkpCollisionInput.h"
#include "hkpCollisionDispatcher.h"
#include "hkpCollisionAgent.h"
#include "hkStatisticsCollector.h"
#pragma warning(pop)
#include "fnv_world_input.h"
#include "fnv_world_config.h"
#include "fnv_constraint_query.h"

#include <array>
#include <atomic>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <limits>
#include <new>
#include <stdexcept>
#include <string>
#include <thread>
#include <vector>

void __cdecl Deallocate(void*);
void __cdecl _Deallocate(void*);
namespace FnvLegacyC {
extern "C" void __cdecl Deallocate(void*);
extern "C" void __cdecl _Deallocate(void*);
}

#include "fnv_native_binary_stream.inl"
#include "fnv_native_file_streams.inl"

// The original vector types have trivial constructors defined in each
// owner unit; the values under test are written by hkpRigidBodyCinfo.
inline hkQuaternion::hkQuaternion() {}
inline hkMatrix3::hkMatrix3() {}
#include "fnv_native_world_bounds.inl"
#include "fnv_native_agent_bridge.inl"
#include "fnv_native_collision_dispatch.inl"

// Test-only inputs for the 00d92300 bridge. No shape query or contact
// generation is expected when selecting an Agent2 creator.
#ifndef FNV64_HKENUM_INLINE_BODIES
template<> hkEnum<hkpShapeType, hkUint32>::hkEnum() : m_kStorage(0) {}
#endif
hkpShape::hkpShape(hkpShapeType type) : m_userData(0) { m_type = type; m_memSizeAndFlags = 0; }
hkReal hkpShape::getMaximumProjection(const hkVector4&) const { throw std::logic_error("unexpected projection"); }
const hkpShapeContainer* hkpShape::GetShapeContainer() const { throw std::logic_error("unexpected container"); }
int hkpShape::CalcSizeForSpu(const PhysicsShape&, int) const { throw std::logic_error("unexpected SPU query"); }
class Vector4Comparison {};
Vector4Comparison hkpShape::CastRayBundle(const ShapeRayBundleCastInput&, ShapeRayCastOutputArray&,
                                          hkVector4ComparisonParameter) const { throw std::logic_error("unexpected bundle"); }

class AgentProcessingInput : public FnvAgentBridge::Input {};
class FourByteState { public: unsigned char command, type, points, size; };
class hkpAgentData { public: unsigned char record[16]; };
class CollisionAgentContext : public hkpCollisionInput {};

class DispatchShape final : public hkpShape {
public:
    explicit DispatchShape(hkpShapeType id) : hkpShape(id) {}
    void CalculateAabb(const hkTransform&, hkReal, hkAabb&) const override { throw std::logic_error("unexpected bounds"); }
    hkBool IntersectRayWithShape(const ShapeRayCastQuery&, ShapeRayCastOutput&) const override { throw std::logic_error("unexpected ray"); }
    void CastRayWithCollector(const ShapeRayCastQuery&, const hkpCdBody&, hkpRayHitCollector&) const override
    { throw std::logic_error("unexpected collector"); }
};

template<>
hkArray<char>::~hkArray()
{
    if (m_iCapacityState >= 0)
        hkMemoryRouter::getInstance().heap().bufFree(m_data, getCapacity());
}

// This instantiation belongs to a borrowed smoke fixture. The matching tree
// normally supplies hkArray's allocator-aware destructor in each owner unit.
template<>
hkArray<hkProcessContext*>::~hkArray()
{
    if (m_iCapacityState >= 0)
        hkMemoryRouter::getInstance().heap().bufFree(m_data, getCapacity() * static_cast<int>(sizeof(hkProcessContext*)));
}

namespace {
bool Check(bool value, const char* text, unsigned line)
{
    if (!value)
        std::fprintf(stderr, "allocator check at line %u failed: %s\n", line, text);
    return value;
}
#define CHECK(expression) if (!Check((expression), #expression, __LINE__)) return false

bool Aligned(const void* p, size_t alignment)
{
    return p && reinterpret_cast<uintptr_t>(p) % alignment == 0;
}

bool CheckGlobalOperators()
{
    void* empty = ::operator new(0);
    void* other = ::operator new[](0);
    CHECK(empty && other && empty != other);
    CHECK(FnvMemory::Size(empty) && FnvMemory::Size(other));
    ::operator delete(empty);
    ::operator delete[](other);
    CHECK(!FnvMemory::Size(empty) && !FnvMemory::Size(other));
    ::operator delete(nullptr);
    ::operator delete[](nullptr);

    for (auto release : {&::Deallocate, &::_Deallocate, &FnvLegacyC::Deallocate, &FnvLegacyC::_Deallocate})
    {
        void* p = ::operator new(173);
        CHECK(FnvMemory::Size(p) >= 173);
        release(p);
        CHECK(!FnvMemory::Size(p));
        release(nullptr);
    }

    {
        AutoMemContext files(MEM_CONTEXT_MEM_CONTEXT_BSFILE, true, __FILE__, __LINE__);
        auto* buffer = new unsigned char[4097];
        CHECK(FnvMemory::Size(buffer) >= 4097);
        CHECK(g_memoryManager.GetHeapForPointer(buffer) == g_memoryManager.ppHeaps[2]);
        buffer[4096] = 42;
        delete[] buffer;
        CHECK(!FnvMemory::Size(buffer));
    }

    struct Failing
    {
        explicit Failing(void*& observed) { observed = this; throw 17; }
    };
    void* failed = nullptr;
    try { delete new Failing(failed); }
    catch (int code) { CHECK(code == 17); }
    CHECK(failed && !FnvMemory::Size(failed));

    // SIZE_MAX cannot be rounded up, so this exercises failure without
    // depending on virtual memory exhaustion. Re-enter the heap in the handler.
    auto old = std::set_new_handler([] {
        void* p = ::operator new(16);
        ::operator delete(p);
        std::set_new_handler(nullptr);
    });
    bool threw = false;
    try { ::operator delete(::operator new(SIZE_MAX)); }
    catch (const std::bad_alloc&) { threw = true; }
    const auto remaining = std::set_new_handler(old);
    CHECK(threw && !remaining);
    return true;
}

bool CheckContextAndPool()
{
    auto& manager = MemoryManager::Instance();
    CHECK(&manager == &g_memoryManager && &manager == &MemoryManager::GetSingleton());
    CHECK(!manager.bInitialized);
    void* beforeStartup = ::operator new(33);
    CHECK(Aligned(beforeStartup, 16) && manager.Size(beforeStartup) >= 33);
    void* early = manager.Allocate(13);
    CHECK(Aligned(early, 16) && manager.Size(early) >= 13);
    CHECK(FnvMemory::Initialize() && FnvMemory::Initialize());
    CHECK(manager.bInitialized && manager.iNumHeaps == 3 && manager.iNumPhysicalHeaps == 0);
    CHECK(manager.Size(beforeStartup) >= 33);
    ::operator delete(beforeStartup);
    CHECK(!manager.Size(beforeStartup));
    CHECK(CheckGlobalOperators());
    CHECK(manager.Size(early) >= 13);
    manager.Deallocate(early);
    CHECK(!manager.Size(early));

    for (const auto size : {8u, 12u, 60u, 88u, 392u, 528u})
    {
        auto* p = static_cast<unsigned char*>(manager.Allocate(size));
        CHECK(Aligned(p, 16) && !manager.GetHeapForPointer(p));
        CHECK(manager.Size(p) >= size && !manager.Size(p + 1));
        manager._DeallocateAlias(p + 1);
        CHECK(manager.Size(p) >= size);
        manager.DeallocateAlias(p);
        manager.Free(p);
        CHECK(manager.Size(p) == 0);
    }
    FnvMemory::SetContext(65);
    // Main_InitPlayerStart temporarily enters 0x34. Nested game operations
    // must unwind to it, even during an early return or exception.
    static_assert(sizeof(AutoMemContext) == sizeof(int), "context stores a single previous ID");
    {
        AutoMemContext player(0x34, true, __FILE__, __LINE__);
        CHECK(FnvMemory::Context() == 0x34);
        const auto nested = [] {
            AutoMemContext files(23, true, __FILE__, __LINE__);
            return FnvMemory::Context();
        };
        CHECK(nested() == 23 && FnvMemory::Context() == 0x34);
        try
        {
            AutoMemContext decals(7, true, __FILE__, __LINE__);
            CHECK(FnvMemory::Context() == 7);
            throw 7;
        }
        catch (int saved) { CHECK(saved == 7 && FnvMemory::Context() == 0x34); }
    }
    CHECK(FnvMemory::Context() == 65);
    void* normal = manager.Allocate(112);
    CHECK(normal && manager.GetHeapForPointer(normal) == manager.ppHeaps[0]);
    {
        AutoMemContext files(MEM_CONTEXT_MEM_CONTEXT_BSFILE, true, __FILE__, __LINE__);
        CHECK(FnvMemory::Context() == 23);
        void* target = manager.Game_DoHeapAlloc(4097);
        CHECK(target && manager.GetHeapForPointer(target) == manager.ppHeaps[2]);
        CHECK(manager.ppHeaps[2]->Size(target, 0) >= 4097);
        manager.Deallocate(target);
        CHECK(manager.Size(target) == 0);
        AutoMemContext permanent(9);
        void* fixed = manager.Allocate(4097);
        CHECK(fixed && manager.GetHeapForPointer(fixed) == manager.ppHeaps[1]);
        manager.Deallocate(fixed);
        CHECK(manager.Size(fixed) >= 4097); // ZeroOverheadHeap only releases at process exit.
        void* spill = manager.Allocate(3 * 1024 * 1024);
        CHECK(spill && manager.GetHeapForPointer(spill) == manager.ppHeaps[0]);
        manager.Deallocate(spill);
    }
    CHECK(FnvMemory::Context() == 65);
    {
        AutoMemContext havok;
        CHECK(FnvMemory::Context() == MEM_CONTEXT_MEM_CONTEXT_HAVOK);
    }
    CHECK(FnvMemory::Context() == 65);
    manager.Deallocate(normal);
    return true;
}

bool CheckArenaAndResize()
{
    auto& manager = MemoryManager::Instance();
    const auto alloc = [&](unsigned n) { return static_cast<unsigned char*>(manager.Allocate(n)); };
    auto* a = alloc(8192);
    auto* b = alloc(9008);
    auto* next = alloc(1000);
    CHECK(a && b && next);
    manager.Deallocate(a);
    manager.Deallocate(b);
    auto* joined = alloc(13000);
    CHECK(joined == a && manager.Size(joined) >= 13000);
    void* split = alloc(1024);
    CHECK(split && reinterpret_cast<uintptr_t>(split) > reinterpret_cast<uintptr_t>(joined) &&
          reinterpret_cast<uintptr_t>(split) < reinterpret_cast<uintptr_t>(next));
    manager.Deallocate(split);
    manager.Deallocate(joined);
    manager.Deallocate(next);

    auto* p = static_cast<unsigned char*>(FnvMemory::Allocate(601, 4096));
    CHECK(Aligned(p, 4096));
    std::memset(p, 0xd4, 601);
    void* failed = FnvMemory::Reallocate(p, SIZE_MAX);
    CHECK(!failed && FnvMemory::Size(p) >= 601);
    auto* bigger = static_cast<unsigned char*>(manager.Reallocate(p, 6000));
    CHECK(Aligned(bigger, 4096) && FnvMemory::Size(bigger) >= 6000);
    for (unsigned i = 0; i < 601; ++i)
        CHECK(bigger[i] == 0xd4);
    CHECK(!manager.Reallocate(bigger, 0) && !manager.Size(bigger));
    CHECK(!FnvMemory::Allocate(300, 63) && !FnvMemory::Allocate(SIZE_MAX));
    int onStack = 1;
    CHECK(!FnvMemory::Reallocate(&onStack, 200) && !FnvMemory::Size(&onStack));
    manager.Deallocate(&onStack);
    CHECK(onStack == 1);

    auto* raw = static_cast<unsigned char*>(NiMemObject::operator new[](49));
    CHECK(Aligned(raw, 16) && manager.Size(raw) >= 49);
    NiMemObject::operator delete[](raw, 49);
    CHECK(!manager.Size(raw));
    return true;
}

bool CheckScratch()
{
    auto& manager = MemoryManager::Instance();
    auto* scratch = manager.GetGeneralAllocator();
    auto* a = static_cast<unsigned char*>(scratch->Allocate(41, 64));
    auto* b = static_cast<unsigned char*>(scratch->Allocate(300000, 4096));
    CHECK(Aligned(a, 64) && Aligned(b, 4096) && scratch->Size(b) == 300000);
    a[40] = 91;
    b[299999] = 103;
    CHECK(!scratch->Size(b + 1));
    scratch->Deallocate(a);
    CHECK(!scratch->Size(a) && b[299999] == 103);
    scratch->Deallocate(b);
    auto* reused = scratch->Allocate(41, 64);
    CHECK(reused == a);
    scratch->Deallocate(reused);
    // Oversized scratch requests spill to tracked system memory.
    void* spill = scratch->Allocate(9 * 1024 * 1024, 256);
    CHECK(Aligned(spill, 256) && scratch->Size(spill) == 9 * 1024 * 1024);
    scratch->Deallocate(spill);

    std::atomic<bool> worked{true};
    std::atomic<void*> abandoned{nullptr};
    std::array<std::thread, 4> workers;
    for (unsigned i = 0; i < workers.size(); ++i)
        workers[i] = std::thread([&, i] {
            AutoMemContext context(23);
            {
                AutoMemContext nested(static_cast<int>(i + 48), true, __FILE__, __LINE__);
                std::this_thread::yield();
                if (FnvMemory::Context() != static_cast<int>(i + 48))
                    worked = false;
            }
            auto* local = manager.GetGeneralAllocator();
            if (local == scratch || FnvMemory::Context() != 23)
                worked = false;
            for (unsigned j = 0; j < 4096; ++j)
            {
                const auto count = 1u + (j * 7291 + i) % 32000;
                auto* data = static_cast<unsigned char*>(manager.Allocate(count));
                if (!Aligned(data, 16) || manager.Size(data) < count)
                {
                    worked = false;
                    return;
                }
                std::memset(data, static_cast<int>(j & 255), count);
                if (data[count - 1] != (j & 255))
                    worked = false;
                manager.Deallocate(data);
            }
            if (i == 0)
                abandoned = local->Allocate(88500, 256);
        });
    for (auto& worker : workers)
        worker.join();
    CHECK(worked && abandoned.load() && FnvMemory::Size(abandoned.load()) == 0);
    CHECK(manager.GetGeneralAllocator() == scratch && FnvMemory::Context() == 65);
    for (unsigned i = 0; i < manager.iNumHeaps; ++i)
        manager.ppHeaps[i]->CheckHeapIntegrity();
    return true;
}

bool CheckWorldTracks();
bool CheckDispatcher();

#if defined(_M_IX86)
template<unsigned Stride>
bool CheckMeshPool(hkMemoryRouter& router)
{
    hkArrayBase<void*> blocks;
    void* local[1] = {};
    blocks._useExternalArray(local, 1);
    unsigned char* created[3] = {};
    for (int i = 0; i < 3; ++i) {
        auto* block = static_cast<unsigned char*>(FnvHavok::allocateMeshPool<Stride>(
            &blocks, blocks.m_data, blocks.m_iElementCount, blocks.m_iCapacityState));
        created[i] = block;
        CHECK(blocks.getSize() == i + 1 && blocks.m_data[0] == block);
        CHECK(blocks.getCapacity() == (1 << i));
        CHECK(FnvMemory::Size(block) >= 32 * Stride + 8);
        unsigned char* head;
        int used;
        std::memcpy(&head, block + 32 * Stride, 4);
        std::memcpy(&used, block + 32 * Stride + 4, 4);
        CHECK(used == 0);
        for (int j = 0; j < 32; ++j) {
            CHECK(head == block + j * Stride);
            std::memcpy(&head, block + j * Stride, 4);
        }
        CHECK(head == nullptr);
    }
    CHECK(local[0] == created[0] && blocks.m_data != local);
    CHECK(blocks[1] == created[0] && blocks[2] == created[1]);
    for (auto* p : created)
        router.heap().blockFree(p, Stride * 32 + 8);
    router.heap().bufFree(blocks.m_data, blocks.getCapacity() * sizeof(void*));
    return true;
}

template<unsigned Stride>
bool CheckMeshRelease(hkMemoryRouter& router)
{
    struct CountingHeap : bhkMemoryAllocator {
        void* released[4] = {};
        int lengths[4] = {};
        int calls = 0;
        void blockFree(void* p, int bytes) override {
            if (calls < 4) {
                released[calls] = p;
                lengths[calls] = bytes;
            }
            ++calls;
            bhkMemoryAllocator::blockFree(p, bytes);
        }
    } heap;
    struct Restore {
        hkMemoryRouter& router;
        hkMemoryAllocator* old;
        ~Restore() { router.setHeap(old); }
    } restore{router, &router.heap()};
    router.setHeap(&heap);
    void* local[2] = {};
    FnvHavok::MeshList<Stride> list{local, 0, 0x80000002u, nullptr, 0};
    auto add = [&] {
        return FnvHavok::allocateMeshPool<Stride>(&list, list.blocks, list.count, list.capacity);
    };
    void* first = add();
    void* second = add();
    if constexpr (Stride == 80) {
        auto* front = static_cast<unsigned char*>(second);
        auto* back = static_cast<unsigned char*>(first);
        unsigned live = 2;
        std::memcpy(front + 0xa04, &live, sizeof(live));
        std::memcpy(back + 0xa04, &live, sizeof(live));
        void* sentinel = front + 4 * Stride;
        std::memcpy(front + 0xa00, &sentinel, sizeof(sentinel));
        auto release = [&](const void* p) {
            return FnvHavok::releaseMeshItem(list.blocks, list.count, p);
        };
        CHECK(release(nullptr) && !release(&list) && !release(front + 31 * Stride + 1));
        CHECK(release(front + 31 * Stride));
        std::memcpy(&live, front + 0xa04, sizeof(live));
        void* freeHead = nullptr;
        std::memcpy(&freeHead, front + 0xa00, sizeof(freeHead));
        CHECK(live == 1 && freeHead == sentinel && list.count == 2 && heap.calls == 0);
        CHECK(release(back + Stride) && !heap.calls);
        CHECK(release(front) && heap.calls == 1 && heap.released[0] == second);
        CHECK(heap.lengths[0] == 0xa08 && list.count == 1 && local[0] == first);
        CHECK(release(back) && heap.calls == 2 && !list.count && heap.released[1] == first);
        CHECK(list.blocks == local && list.capacity == 0x80000002u);
        heap.calls = 0;
        first = add();
        second = add();
    }
    list.first = first;
    list.items = 6;
    list.reset();
    CHECK(heap.calls == 2 && heap.released[0] == second && heap.released[1] == first);
    CHECK(heap.lengths[0] == 32 * Stride + 8 && heap.lengths[1] == heap.lengths[0]);
    CHECK(!list.first && !list.count && !list.items);
    CHECK(list.blocks == local && list.capacity == 0x80000002u);
    void* third = add();
    list.destroy();
    CHECK(heap.calls == 3 && heap.released[2] == third);
    CHECK(!list.blocks && !list.count && list.capacity == 0x80000000u);
    heap.calls = 0;
    void* owned = add();
    auto** buffer = list.blocks;
    CHECK(list.capacity == 1);
    list.destroy();
    list.destroy();
    CHECK(heap.calls == 2 && heap.released[0] == owned && heap.released[1] == buffer);
    CHECK(heap.lengths[1] == 4 && !list.blocks && list.capacity == 0x80000000u);
    return true;
}

bool CheckMeshPositions(hkMemoryRouter& router)
{
    for (unsigned bytes : {20u, 0x110u}) {
        auto* raw = static_cast<unsigned char*>(FnvHavok::allocateMeshObject(bytes));
        unsigned short stored;
        std::memcpy(&stored, raw + 4, sizeof(stored));
        CHECK(stored == bytes && FnvMemory::Size(raw) >= bytes);
        router.heap().blockFree(raw, bytes);
    }
    using FnvHavok::appendMeshPositions;
    using Node = FnvHavok::MeshPositionNode;
    struct Packet { unsigned lanes[4]; };
    struct Buffer { Packet* data; int size, capacity; };
    alignas(16) Node end{nullptr, {}, {1.0f, 2.0f, -3.0f, -0.0f}};
    alignas(16) Node start{&end, {}, {4.0f, 5.0f, 6.0f, 42.0f}};
    alignas(16) Packet local[3] = {{{12, 34, 56, 78}}};
    Buffer result{local, 1, static_cast<int>(0x80000003u)};
    CHECK(appendMeshPositions(nullptr, 0, result) == 0 && result.size == 1);
    CHECK(appendMeshPositions(&start, 2, result) == 2 && result.size == 3);
    CHECK(result.data == local && !std::memcmp(local + 1, start.position, 16));
    CHECK(!std::memcmp(local + 2, end.position, 16));
    CHECK(appendMeshPositions(&end, 1, result) == 1 && result.size == 4);
    CHECK(result.data != local && result.capacity == 6);
    CHECK(!std::memcmp(local, result.data, sizeof(local)));
    CHECK(!std::memcmp(result.data + 3, end.position, 16));
    router.heap().bufFree(result.data, result.capacity * sizeof(Packet));
    result = {nullptr, 0, static_cast<int>(0x80000000u)};
    CHECK(appendMeshPositions(&start, 2, result) == 2 && result.size == 2);
    CHECK(result.capacity == 2 && !std::memcmp(result.data, local + 1, 32));
    router.heap().bufFree(result.data, result.capacity * sizeof(Packet));
    return true;
}

bool CheckMeshOrphans()
{
    struct Vertex {
        Vertex* next;
        Vertex* prev;
        int padding[10];
        float mark;
        int guard;
        int tail[6];
    };
    static_assert(sizeof(Vertex) == 80 && offsetof(Vertex, mark) == 0x30);
    struct Face {
        Face* next;
        Face* prev;
        Vertex* corners[3];
    };
    struct Attachment {
        int calls = 0;
        int remaining = -1;
        int* items;
        virtual void Release(unsigned flag) {
            remaining = flag == 1 ? *items : -2;
            ++calls;
        }
    } object;
    FnvHavok::MeshList<80> pool{nullptr, 0, 0x80000000u, nullptr, 0};
    auto* block = static_cast<unsigned char*>(FnvHavok::allocateMeshPool<80>(
        &pool, pool.blocks, pool.count, pool.capacity));
    Vertex* v[7];
    pool.items = 7;
    std::memcpy(block + 0xa04, &pool.items, 4);
    for (int i = 0; i < 7; ++i) {
        v[i] = new (block + 80 * i) Vertex{};
        v[i]->mark = 99.0f;
        v[i]->guard = i + 42;
        if (i) {
            v[i]->prev = v[i - 1];
            v[i - 1]->next = v[i];
        }
    }
    Vertex* head = v[0];
    Face b{nullptr, nullptr, {v[3], v[5], v[3]}};
    Face a{&b, nullptr, {v[1], v[3], v[4]}};
    object.items = &pool.items;
    auto* attachment = &object;
    static int foreign;
    foreign = 0;
    auto prune = [&](Face* first) {
        return FnvHavok::removeOrphanVertices(pool.blocks, pool.count, head, pool.items,
            first, attachment, [] { ++foreign; });
    };
    CHECK(prune(&a) == 3 && pool.items == 4 && pool.count == 1);
    CHECK(head == v[1] && !head->prev && head->next == v[3] && v[3]->prev == head);
    CHECK(v[3]->next == v[4] && v[4]->next == v[5] && !v[5]->next);
    CHECK(v[5]->mark == 1.0f && v[1]->mark == 1.0f && v[4]->guard == 46);
    CHECK(!attachment && object.calls == 1 && object.remaining == 4);
    FnvHavok::releaseMeshAttachment(attachment);
    CHECK(object.calls == 1);
    attachment = &object;
    CHECK(!prune(&a) && attachment == &object && object.calls == 1);
    CHECK(prune(nullptr) == 4 && !head && !pool.items && !pool.count);
    CHECK(!attachment && object.calls == 2 && object.remaining == 0);
    CHECK(!prune(nullptr) && !foreign);
    pool.destroy();
    return true;
}

bool CheckMeshReset()
{
    struct Attachment {
        Attachment** slot = nullptr;
        unsigned flags = 0;
        int calls = 0;
        virtual void Release(unsigned value) {
            if (*slot == this)
                flags = value;
            ++calls;
        }
    } attachment;
    struct Packet { unsigned bits[4]; };
    struct Mesh {
        int prefix[2];
        FnvHavok::MeshList<80> vertices;
        unsigned between;
        FnvHavok::MeshList<80> triangles;
        char pad34[0xe4 - 0x34];
        Attachment* attachment;
        unsigned padE8[2];
        Packet vector;
        bool flag0, flag1;
        unsigned short guard;
    } mesh{};
    void* external[2] = {};
    mesh.vertices = {external, 0, 0x80000001u, &mesh, 3};
    mesh.triangles = {external + 1, 0, 0x80000001u, &mesh, 4};
    mesh.between = 0x76543210;
    mesh.guard = 0x1234;
    mesh.flag0 = mesh.flag1 = true;
    mesh.attachment = &attachment;
    attachment.slot = &mesh.attachment;
    const Packet distinct{{1, 2, 3, 4}};
    FnvHavok::resetMesh(mesh, distinct);
    CHECK(attachment.calls == 1 && attachment.flags == 1 && !mesh.attachment);
    CHECK(!std::memcmp(&mesh.vector, &distinct, 16));
    CHECK(!mesh.flag0 && !mesh.flag1 && mesh.between == 0x76543210 && mesh.guard == 0x1234);
    CHECK(!mesh.vertices.first && !mesh.triangles.first && !mesh.vertices.items && !mesh.triangles.items);
    CHECK(mesh.vertices.blocks == external && mesh.triangles.blocks == external + 1);
    const Packet zero{};
    FnvHavok::resetMesh(mesh, zero);
    CHECK(attachment.calls == 1 && !std::memcmp(&mesh.vector, &zero, 16));
    return true;
}

bool CheckDictionaryArrays(hkMemoryRouter& router)
{
    // Pool sizes may exceed the request. Observe the actual byte count
    // entering the game allocator before any pool rounding.
    struct ObserveHeap : bhkMemoryAllocator {
        int bytes = 0;
        int calls = 0;
        void* blockAlloc(int size) override {
            bytes = size;
            ++calls;
            return bhkMemoryAllocator::blockAlloc(size);
        }
    } heap;
    struct Restore {
        hkMemoryRouter& router;
        hkMemoryAllocator* previous;
        ~Restore() { router.setHeap(previous); }
    } restore{router, &router.heap()};
    router.setHeap(&heap);
    fnv_00dc9b20::VecArrayImplementation reserve;
    reserve.width = 3;
    reserve.reserve_00dc9b20(2);
    CHECK(reserve.values.getSize() == 0 && reserve.values.getCapacity() == 6);
    reserve.reserve_00dc9b20(3);
    CHECK(reserve.values.getCapacity() == 12);
    heap.bufFree(reserve.values.m_data, 48);

    float initial[] = {7, -8, 9, -10};
    fnv_00dc9b60::VecArrayImplementation vectors;
    vectors.width = 2;
    vectors.values._useExternalArray(initial, 4);
    vectors.values.m_iElementCount = 4;
    const auto calls = heap.calls;
    vectors.Resize(1);
    CHECK(heap.calls == calls);
    CHECK(vectors.values.getSize() == 2 && vectors.values.m_data == initial && initial[2] == 9);
    vectors.Resize(5);
    CHECK(vectors.values.getSize() == 10 && vectors.values.getCapacity() == 10);
    CHECK(vectors.values[0] == 7 && vectors.values[1] == -8 && initial[2] == 9);
    for (int i = 2; i < 10; ++i)
        CHECK(vectors.values[i] == 0);
    heap.bufFree(vectors.values.m_data, 40);

    fnv_00dc9cd0::FUN_00dc9cd0_Class bytes;
    bytes.BasicArrayImplementation_unsigned_char_1_reserve(37);
    CHECK(bytes.values.getSize() == 0 && heap.bytes == 37 && bytes.values.getCapacity() == 37);
    CHECK(FnvMemory::Size(bytes.values.m_data) >= 37);
    heap.bufFree(bytes.values.m_data, 37);
    fnv_00dc9d70::FUN_00dc9d70_Class wide;
    wide.BasicArrayImplementation_int64_2_reserve(7);
    CHECK(wide.values.getSize() == 0 && heap.bytes == 56 && wide.values.getCapacity() == 7);
    CHECK(FnvMemory::Size(wide.values.m_data) >= 56);
    heap.bufFree(wide.values.m_data, 56);

    fnv_00dca4e0::FUN_00dca4e0_Class ints;
    int signs[] = {-1, -2147483647, 0, 2147483647};
    ints.AssignIntArray(signs, 4);
    CHECK(ints.values.getSize() == 4);
    for (int i = 0; i < 4; ++i)
        CHECK(ints.values[i] == signs[i]);
    heap.bufFree(ints.values.m_data, 32);

    fnv_00dca5f0::DCA5F0Owner reals;
    reals.AssignElements(initial, 4);
    CHECK(!std::memcmp(initial, reals.values.m_data, sizeof(initial)));
    reals.AssignElements(reals.values.m_data + 1, 3);
    CHECK(reals.values.getSize() == 3 && !std::memcmp(initial + 1, reals.values.m_data, 12));
    heap.bufFree(reals.values.m_data, 16);
    return true;
}
#endif

bool CheckHavokArrayGrowth(bhkMemoryAllocator& heap)
{
    hkArrayBase<int> empty;
    hkArrayUtil::_reserveMore(heap, &empty, sizeof(int));
    CHECK(empty.m_data && empty.getSize() == 0 && empty.getCapacityAndFlags() == 1);
    heap.bufFree(empty.m_data, sizeof(int));

    struct RoundingHeap : bhkMemoryAllocator {
        int allocation = 0;
        int previous = 0;
        int request = 0;
        void* bufAlloc(int& bytes) override
        {
            allocation = bytes;
            bytes += 5;
            void* block = blockAlloc(bytes);
            if (block)
                std::memset(block, 0x5a, bytes);
            return block;
        }
        void* bufRealloc(void* old, int oldBytes, int& bytes) override
        {
            previous = oldBytes;
            request = bytes;
            return hkMemoryAllocator::bufRealloc(old, oldBytes, bytes);
        }
    } probe;

    int borrowed[] = {17, 23, 99};
    hkArrayBase<int> array(borrowed, 2, 3);
    hkArrayUtil::_reserveMore(probe, &array, sizeof(int));
    CHECK(probe.allocation == 16 && !probe.previous && !probe.request);
    CHECK(array.m_data && array.m_data != borrowed && array.getSize() == 2);
    CHECK(array.getCapacityAndFlags() == 5 && array[0] == 17 && array[1] == 23);
    CHECK(array.m_data[2] == 0x5a5a5a5a && borrowed[2] == 99);

    array.m_iCapacityState |= 0x40000000;
    hkArrayUtil::_reserve(probe, &array, 8, sizeof(int));
    CHECK(probe.previous == 20 && probe.request == 32);
    CHECK(array.getCapacityAndFlags() == 9 && array.getSize() == 2);
    CHECK(array[0] == 17 && array[1] == 23);
    probe.bufFree(array.m_data, 36);
    return true;
}

bool CheckHavokMemory()
{
    hkMemorySystem::FrameInfo defaults;
    CHECK(defaults.m_stackSize == 0x32000 && defaults.m_solverBufferSize == 0x600000);
    CHECK(!hkMemoryRouter::getInstancePtr());
    hkMemoryRouter main;
    CHECK(!main.m_heap && !main.m_temp && !main.m_debug && !main.m_solver && !main.m_global && !main.m_userData);
    CHECK(!main.m_stack.m_start.val() && !main.m_stack.m_next.val() && !main.m_stack.m_end.val());
    bhkMemoryAllocator heap;
    CHECK(CheckHavokArrayGrowth(heap));
    main.setHeap(&heap);
    SetThreadLocalValue(&main);
    CHECK(GetMemoryRouterC68() == &main && &hkMemoryRouter::getInstance().heap() == &heap);
#if defined(_M_IX86)
    CHECK(CheckDictionaryArrays(main));
    CHECK(CheckMeshPool<0x50>(main) && CheckMeshPool<0x1c>(main));
    CHECK(CheckMeshPool<0x14>(main) && CheckMeshPool<0x24>(main));
    CHECK(CheckMeshRelease<0x50>(main) && CheckMeshRelease<0x14>(main));
    CHECK(CheckMeshRelease<0x24>(main));
    CHECK(CheckMeshReset());
    CHECK(CheckMeshOrphans());
    CHECK(CheckMeshPositions(main));
    for (unsigned bits = 0; bits < 256; ++bits) {
        auto flags = static_cast<unsigned char>(bits);
        FnvHavok::markActiveFlags(flags);
        const bool waking = (bits & 15) >= 1 && (bits & 15) <= 3;
        CHECK(flags == (((waking ? (bits & ~32u) | 16u : bits) & ~12u) | 4u));
        flags = static_cast<unsigned char>(bits);
        FnvHavok::markInactiveFlags(flags);
        CHECK(flags == (bits & ~12u));
    }
    {
        unsigned short keys[3] = {0xffff, 0xffff, 0xffff};
        void* borrowed[1]{};
        hkArrayBase<void*> dirty(borrowed, 0, 1);
        FnvHavok::queueDirty(dirty, keys[0], &keys[0]);
        CHECK(dirty.m_data == borrowed && dirty.getSize() == 1 && keys[0] == 0);
        for (unsigned i = 0; i < 3; ++i) {
            FnvHavok::queueDirty(dirty, keys[i], &keys[i]);
            FnvHavok::queueDirty(dirty, keys[i], &keys[i]);
            CHECK(keys[i] == i && dirty.getSize() == static_cast<int>(i) + 1);
        }
        CHECK(dirty.m_data != borrowed && dirty.getCapacity() == 4 && borrowed[0] == &keys[0]);
        for (int i = 0; i < 3; ++i)
            CHECK(dirty[i] == &keys[i]);
        heap.bufFree(dirty.m_data, dirty.getCapacity() * sizeof(void*));
    }
#endif
    CHECK(CheckWorldTracks());
    CHECK(CheckDispatcher());

    int length = 31;
    auto* original = static_cast<unsigned char*>(main.heap().bufAlloc(length));
    CHECK(Aligned(original, 16) && FnvMemory::Size(original) >= 31);
    std::memset(original, 0xab, 31);
    int larger = 513;
    auto* replacement = static_cast<unsigned char*>(main.heap().bufRealloc(original, length, larger));
    CHECK(Aligned(replacement, 16) && !FnvMemory::Size(original));
    for (int i = 0; i < length; ++i)
        CHECK(replacement[i] == 0xab);
    CHECK(heap.getAllocatedSize(replacement, larger) == larger);
    heap.bufFree(replacement, larger);
    CHECK(!FnvMemory::Size(replacement));
    void* batch[3]{};
    heap.blockAllocBatch(batch, 3, 493);
    for (const auto* p : batch)
        CHECK(Aligned(p, 16) && FnvMemory::Size(p) >= 493);
    heap.blockFreeBatch(batch, 3, 493);
    for (const auto* p : batch)
        CHECK(!FnvMemory::Size(p));

    bool workerPassed = false;
    std::thread worker([&] {
        hkMemoryRouter local;
        if (hkMemoryRouter::getInstancePtr())
            return;
        local.setHeap(&heap);
        hkMemoryRouter::replaceInstance(&local);
        if (GetMemoryRouterC68() != &local)
            return;
        void* ptr = local.heap().blockAlloc(123);
        const bool usedGameHeap = Aligned(ptr, 16) && FnvMemory::Size(ptr) >= 123;
        local.heap().blockFree(ptr, 123);
        SetThreadLocalValue(nullptr);
        workerPassed = usedGameHeap && !hkMemoryRouter::getInstancePtr();
    });
    worker.join();
    CHECK(workerPassed && GetMemoryRouterC68() == &main);
    hkMemoryRouter::replaceInstance(nullptr);
    bool rejected = false;
    try { GetMemoryRouterC68(); } catch (const std::logic_error&) { rejected = true; }
    CHECK(rejected);
    CHECK(!hkMonitorStream::getInstancePtr());
    CHECK(hkBaseSystem_initThread(&main) != 0 && !hkMemoryRouter::getInstancePtr() && !hkMonitorStream::getInstancePtr());

    main.setDebug(&heap);
    CHECK(hkBaseSystem_initThread(&main) == 0);
    auto* monitor = hkMonitorStream::getInstancePtr();
    CHECK(monitor && GetMemoryRouterC68() == &main && monitor->m_start.val() == nullptr);
    CHECK(TlsGetValue(DAT_0126835c) == monitor);
    CHECK(hkBaseSystem_initThread(&main) == 0);
    CHECK(hkMonitorStream::getInstancePtr() == monitor);
    monitor->resize(256);
    auto* firstBuffer = monitor->m_start.val();
    CHECK(Aligned(firstBuffer, 16) && monitor->m_capacity.val() == firstBuffer + 256);
    CHECK(monitor->m_capacityMinus16.val() == firstBuffer + 256 - 32 && monitor->m_isBufferAllocatedOnTheHeap);
    monitor->m_end = firstBuffer + 43;
    monitor->reset();
    CHECK(monitor->m_end.val() == firstBuffer);
    monitor->resize(1024);
    auto* secondBuffer = monitor->m_start.val();
    CHECK(Aligned(secondBuffer, 16) && !FnvMemory::Size(firstBuffer) && FnvMemory::Size(secondBuffer) >= 1024);

    std::thread monitorWorker([&] {
        workerPassed = false;
        if (hkMonitorStream::getInstancePtr() || hkMemoryRouter::getInstancePtr())
            return;
        hkMemoryRouter local;
        local.setDebug(&heap);
        if (hkBaseSystem_initThread(&local) != 0)
            return;
        auto* other = hkMonitorStream::getInstancePtr();
        const bool separate = other && other != monitor && TlsGetValue(DAT_0126835c) == other;
        if (!separate) {
            hkBaseSystem_quitThread();
            return;
        }
        other->resize(96);
        auto* buffer = other->m_start.val();
        // Retail resize(0) destroys the current monitor stream, but does not
        // detach the thread's memory router.
        other->resize(0);
        const bool released = !TlsGetValue(DAT_0126835c) && !hkMonitorStream::getInstancePtr() && !FnvMemory::Size(buffer) &&
                              hkMemoryRouter::getInstancePtr() == &local;
        hkBaseSystem_quitThread();
        workerPassed = released && !hkMemoryRouter::getInstancePtr();
    });
    monitorWorker.join();
    CHECK(workerPassed && hkMonitorStream::getInstancePtr() == monitor && GetMemoryRouterC68() == &main);
    CHECK(TlsGetValue(DAT_0126835c) == monitor);
    CHECK(hkBaseSystem_quitThread() == 0 && !FnvMemory::Size(secondBuffer));
    CHECK(!TlsGetValue(DAT_0126835c));
    CHECK(!hkMemoryRouter::getInstancePtr() && !hkMonitorStream::getInstancePtr());
    std::puts("Native Havok memory: typed router TLS, 16-byte alignment, reallocation, batch lifetime, and thread detach passed.");
    std::puts("Native Havok monitor: transactional attach, native record buffer resize/reset, thread isolation, and cleanup passed.");
    return true;
}

template <typename Exception, typename Callable>
bool Rejects(Callable action)
{
    try { action(); }
    catch (const Exception&) { return true; }
    return false;
}

bool CheckDispatcher()
{
    struct Factory final : hkpContactMgrFactory {
        Factory() { m_memSizeAndFlags = sizeof(*this); }
        hkpContactMgr* createContactMgr(const hkpCollidable&, const hkpCollidable&, const hkpCollisionInput&) override
        {
            throw std::logic_error("registration should not create contacts");
        }
    } original, replacement;
    void* pairs;
    {
        Dispatcher d(nullptr, &original);
        CHECK(original.getReferenceCount() == 65);
        d.SetContactMgrFactory(&replacement, 3);
        d.SetContactMgrFactory(&replacement, 3);
        CHECK(original.getReferenceCount() == 50 && replacement.getReferenceCount() == 16);
        CHECK(d.m_apContactMgrFactoriesByResponsePair[3][3] == &replacement);
        CHECK(d.m_apContactMgrFactoriesByResponsePair[3][7] == d.m_apContactMgrFactoriesByResponsePair[7][3]);
        CHECK(Rejects<std::invalid_argument>([&] { d.SetContactMgrFactory(&replacement, 8); }));

        CHECK(d.agent2Count == 1 && d.agent3Count == 2 && d.m_debugWarnings && !d.m_bEnableDeprecatedFeature);
        for (int a = 0; a < 32; ++a) {
            CHECK(d.m_auiAlternateTypeFlags[a] == (1u << a));
            for (int b = 0; b < 32; ++b) {
                CHECK(!d.m_agent2TypeMap[a][b] && !d.m_agent3TypeMap[a][b]);
                CHECK(d.m_ucAgent2TypeTable[a][b] == (a && b) && d.m_ucAgent3TypeTable[a][b] == (a && b));
            }
        }
        // PC 00d46410: sphere and box -> convex -> sphere representation.
        d.registerAlternateShapeType(1, 18);
        d.registerAlternateShapeType(4, 18);
        d.registerAlternateShapeType(18, 26);
        d.registerAlternateShapeType(1, 18);
        CHECK(d.m_numShapeInheritance == 3 && (d.m_auiAlternateTypeFlags[1] & (1u << 26)));
        CHECK(Rejects<std::invalid_argument>([&] { d.registerAlternateShapeType(26, 1); }));
        CHECK(Rejects<std::invalid_argument>([&] { d.registerAlternateShapeType(32, 1); }));
        pairs = d.m_pShapeInheritance;
        CHECK(FnvMemory::Size(pairs) >= 3 * sizeof(Dispatcher::IntegerPair));
        auto callbacks = d.m_kAgent3FunctionTable[1];
        CHECK(callbacks.m_pCreateFunc && callbacks.m_pAgentFunction8 && callbacks.m_pAgent3DestroyFuncs);
        const int id = d.registerAgent3(&callbacks, 26, 5);
        CHECK(id == 3 && d.agent3Count == 4);
        CHECK(d.m_ucAgent2TypeTable[1][5] == 3 && d.m_ucAgent3TypeTable[5][4] == 2);
        CHECK(d.m_kAgent3FunctionTable[2].m_eSymmetric == hkAgent3::IS_NOT_SYMMETRIC_AND_FLIPPED);
        CHECK(d.m_kAgent3FunctionTable[3].m_eSymmetric == hkAgent3::IS_NOT_SYMMETRIC);
        auto f = d.m_agent2Funcs[0];
        f.m_bIsPredictive = false;
        d.AppendRecordAndRegisterAgents(&f, 18, 5);
        CHECK(d.m_agent2TypeMap[1][5] == 1 && d.m_agent3TypeMap[1][5] == 0);
        CHECK(d.m_ucAgent2TypeTable[1][5] == 1 && d.m_ucAgent3TypeTable[1][5] == 3);
        // A real Agent3 stream entry must select matching Agent2 callbacks
        // without clobbering the rest of this record or the following one.
        DispatchShape sphere(HK_SHAPE_SPHERE), capsule(HK_SHAPE_CAPSULE);
        // The dispatch fixtures inherit the base implementation regardless
        // of the type id used to select an agent.
        CHECK(!sphere.isConvex() && !capsule.isConvex());
        hkpCdBody bodyA(&sphere, nullptr), bodyB(&capsule, nullptr);
        CollisionAgentContext context;
        context.m_dispatcher = &d;
        AgentProcessingInput input{};
        input.a = &bodyA;
        input.b = &bodyB;
        input.collision = &context;
        FourByteState header{0xfd, 1, 0, 0x10};
        hkpAgentData data[2];
        std::memset(data, 0xcd, sizeof(data));
        static unsigned calls;
        calls = 0;
        d.m_agent2Funcs[1].m_pCreateFunc = [](const hkpCdBody& a, const hkpCdBody& b,
                                               const CollisionAgentContext&, hkpContactMgr*) {
            if (hkpShapeType(a.m_shape->m_type) == HK_SHAPE_SPHERE &&
                hkpShapeType(b.m_shape->m_type) == HK_SHAPE_CAPSULE) ++calls;
            return hkpNullAgent_getNullAgent();
        };
        context.m_createPredictiveAgents = 0;
        CHECK(callbacks.m_pCreateFunc(input, &header, data) == data + 1);
        CHECK(calls == 1 && header.command == 14 && header.points == 255 && header.size == 16);
        CHECK(FnvAgentBridge::Child(data) == hkpNullAgent_getNullAgent());
        context.m_createPredictiveAgents = 1;
        CHECK(callbacks.m_pCreateFunc(input, &header, data) == data + 1);
        CHECK(calls == 1 && FnvAgentBridge::Child(data) == hkpNullAgent_getNullAgent());
        for (size_t i = sizeof(void*); i < sizeof(data[0]); ++i) CHECK(data[0].record[i] == 0xcd);
        for (auto byte : data[1].record) CHECK(byte == 0xcd);
        CHECK(d.m_kAgent3FunctionTable[0].m_pCreateFunc(input, &header, data) == data && !header.command);
        f.m_bIsPredictive = true;
        d.AddSpawnEntry(&f, 4, 5);
        CHECK(d.m_agent3TypeMap[4][5] == 2 && d.m_ucAgent3TypeTable[4][5] == 3);
        callbacks.m_bAgentFlag1 = true;
        callbacks.m_bAgentFlag2 = true;
        CHECK(d.registerAgent3(&callbacks, 2, 3) == id && d.agent3Count == 4);
        CHECK(d.m_ucAgent3TypeTable[2][3] == id && d.m_ucAgent3TypeTable[3][2] == 1);
        CHECK(Rejects<std::out_of_range>([&] { d.registerAgent3(&callbacks, -2, 0); }));
        callbacks.m_bAgentFlag2 = false;
        for (int i = 4; i < 16; ++i)
            CHECK(d.registerAgent3(&callbacks, 3, 3) == i);
        CHECK(Rejects<std::length_error>([&] { d.registerAgent3(&callbacks, 2, 3); }));
        d.hkpCollisionDispatcher_resetCreationFunctions();
        CHECK(d.agent3Count == 2 && d.agent2Count == 1 && d.m_ucAgent3TypeTable[3][3] == 1);
        CHECK(d.m_numShapeInheritance == 3 && !d.m_agent2TypeMap[4][5]);
    }
    CHECK(original.getReferenceCount() == 1 && replacement.getReferenceCount() == 1);
    CHECK(!FnvMemory::Size(pairs));
    std::puts("Native dispatcher: 64 responses, inherited and flipped pairs, prediction, capacity and reset passed.");
    return true;
}

bool CheckWorldTracks()
{
    {
        hkpLinkedCollidable first(nullptr, nullptr, 1), second(nullptr, nullptr, 1);
        hkpLinkedCollidable::CollisionKeyEntry keys[2][2]{};
        first.m_collisionEntries._useExternalArray(reinterpret_cast<char*>(keys[0]), 2);
        second.m_collisionEntries._useExternalArray(reinterpret_cast<char*>(keys[1]), 2);
        first.m_collisionEntries.m_iElementCount = second.m_collisionEntries.m_iElementCount = 2;
        FnvWorld::AgentSector sector{};
        auto& last = sector.entries[3];
        last.header.m_collidable[0] = &first;
        last.header.m_collidable[1] = &second;
        last.header.m_agentIndexOnCollidable[0] = 1;
        last.header.m_agentIndexOnCollidable[1] = 0;
        last.data[sizeof(last.data) - 1] = 73;
        auto& hole = sector.entries[0];
        FnvWorld::RelocateAgent(hole, last);
        const auto* link = reinterpret_cast<NarrowPhaseAgentEntry*>(&hole.header);
        CHECK(keys[0][1].m_pAgentEntry == link && keys[1][0].m_pAgentEntry == link);
        CHECK(!keys[0][0].m_pAgentEntry && !keys[1][1].m_pAgentEntry);
        CHECK(hole.data[sizeof(hole.data) - 1] == 73);
        last.header.m_agentIndexOnCollidable[1] = 2;
        CHECK(Rejects<std::out_of_range>([&] { FnvWorld::RelocateAgent(sector.entries[1], last); }));
        CHECK(keys[0][1].m_pAgentEntry == link && keys[1][0].m_pAgentEntry == link);
        auto& bounds = first.m_boundingVolumeData;
        CHECK(!bounds.m_pChildShapeAabbs && !bounds.m_pChildShapeKeys);
        AllocateChildBounds(bounds, 5);
        CHECK(bounds.m_uiCapacityChildShapeAabbs == 5 && bounds.m_pChildShapeAabbs && bounds.m_pChildShapeKeys);
        static_cast<unsigned*>(bounds.m_pChildShapeKeys)[7] = 7;
        CHECK(Rejects<std::length_error>([&] { AllocateChildBounds(bounds, 65536); }));
        CHECK(static_cast<unsigned*>(bounds.m_pChildShapeKeys)[7] == 7);
        AllocateChildBounds(bounds, 0);
        CHECK(!bounds.m_pChildShapeAabbs && !bounds.m_pChildShapeKeys);
        std::puts("Native tracks: sector relocation, two back-links, rejected bad index and child bounds passed.");
    }
    return true;
}

bool CheckWorldSolver()
{
    auto* lock = FnvHavok::CreateWorldLock(4000);
    CHECK(lock && TryEnterCriticalSection(static_cast<CRITICAL_SECTION*>(lock)));
    LeaveCriticalSection(static_cast<CRITICAL_SECTION*>(lock));
    FnvHavok::DestroyWorldLock(lock);
    FnvHavok::DestroyWorldLock(nullptr);
    hkpWorldCinfo c;
    {
        const hkpRigidBodyCinfo defaults;
        CHECK(!defaults.m_shape && !defaults.m_localFrame && defaults.m_collisionResponse == 1);
        CHECK(defaults.m_contactPointCallbackDelay == 0xffff && defaults.m_qualityType == -1);
        CHECK(defaults.m_mass == 1.f && defaults.m_motionType == 1 && defaults.m_gravityFactor == 1.f);
        float quaternion[4];
        std::memcpy(quaternion, &defaults.m_rotation, sizeof(quaternion));
        CHECK(quaternion[0] == 0.f && quaternion[1] == 0.f && quaternion[2] == 0.f && quaternion[3] == 1.f);
        CHECK(defaults.m_inertiaTensor.m_kColumn0.x == 1.f && defaults.m_inertiaTensor.m_kColumn1.y == 1.f);
        CHECK(defaults.m_inertiaTensor.m_kColumn2.z == 1.f && defaults.m_centerOfMass.w == 0.f);
    }
    FnvWorld::Defaults(c);
    FnvWorld::Solver s;
    CHECK(c.m_collisionTolerance == .1f && !c.m_collisionFilter && !c.m_convexListFilter);
    CHECK(c.m_broadPhaseWorldAabb.m_kMinimumCorner.x == -500.f);
    for (int lane = 0; lane < 4; ++lane) {
        const float edge = lane == 3 ? 0.f : 500.f;
        CHECK(c.m_broadPhaseWorldAabb.m_kMinimumCorner.elements[lane] == -edge);
        CHECK(c.m_broadPhaseWorldAabb.m_kMaximumCorner.elements[lane] == edge);
    }
    CHECK(FnvWorld::ConfigureSolver(s, c) == 9.8f && c.m_gravity.y == -9.8f);
    CHECK(s.iterations == 4 && s.microsteps == 1 && s.tau == .6f && s.halfTau == .3f);
    CHECK(s.tiers[0].damping == 1.f && s.tiers[2].damping < 1.f);
    CHECK(s.tiers[4].distanceHalf == 0x3ad1 && s.tiers[4].radiusHalf == 0x3cd1);
    FnvWorld::CellConfig(c, 2048.f, hkpWorldCinfo::SIMULATION_TYPE_MULTITHREADED, .025f);
    CHECK(c.m_collisionTolerance == 1.f && c.m_gravity.y == 0.f && c.m_simulationType == 3);
    CHECK(c.m_broadPhaseWorldAabb.m_kMaximumCorner.z == 1024.f && c.m_expectedMinPsiDeltaTime == .025f);
    for (int lane = 0; lane < 4; ++lane) {
        CHECK(c.m_broadPhaseWorldAabb.m_kMinimumCorner.elements[lane] == -1024.f);
        CHECK(c.m_broadPhaseWorldAabb.m_kMaximumCorner.elements[lane] == 1024.f);
    }
    CHECK(FnvWorld::ConfigureSolver(s, c) == -c.m_gravity.z);
    {
        hkpCollisionQualityInfo records[8]{};
        records[0].m_constraintPriority = 99;
        auto* quality = records + 1;
        char grid[10][10]{};
        FnvWorld::SetCollisionQuality(records, grid, c, -c.m_gravity.z, c.m_simulationType);
        CHECK(records[0].m_constraintPriority == 99 && records[grid[0][2]].m_constraintPriority == 1);
        CHECK(records[grid[0][5]].m_constraintPriority == 5);
        for (unsigned i = 0; i < 10; ++i)
            for (unsigned j = 0; j < 10; ++j)
                CHECK(grid[i][j] >= 0 && grid[i][j] <= 6 && grid[i][j] == grid[j][i]);
        CHECK(grid[0][1] == 0 && grid[0][8] == 6 && grid[4][0] == 4 && grid[1][9] == 3);
        CHECK(quality[0].m_createContact < 0.f && quality[0].m_manifoldTimDistance == 2.f * quality[0].m_createContact);
        CHECK(quality[1].m_useSimpleToiHandling && !quality[2].m_useSimpleToiHandling);
        CHECK(quality[4].m_constraintPriority == 5 && quality[4].m_minSeparation == -.4f);
        CHECK(quality[5].m_createContact == 1.f && quality[5].m_useContinuousPhysics.val());
        CHECK(quality[6].m_createContact == 1.f && !quality[6].m_useContinuousPhysics.val());
        FnvWorld::SetCollisionQuality(records, grid, c, 0.f, hkpWorldCinfo::SIMULATION_TYPE_DISCRETE);
        for (unsigned i = 1; i <= 7; ++i)
            CHECK(!records[i].m_useContinuousPhysics.val() && records[i].m_constraintPriority == 1);
        FnvWorld::ProcessInput input{};
        FnvWorld::CastConfig cast;
        hkStepInfo time(0.f, .125f);
        input.Init(c, nullptr, nullptr, nullptr, quality, cast, time);
        CHECK(input.worldTime == &time && input.m_pStepInfo.m_deltaTime.val() == 0.f);
        time.set(63.f, 63.125f);
        const auto shift = FnvWorld::TimeShift::Rebase(time, time, 33.f);
        CHECK(shift.oldEnd == 63.125f && shift.delta == -30.f);
        CHECK(time.m_endTime.val() == 33.125f && time.m_invDeltaTime.val() == 8.f);
        const hkStepInfo paused(64.f, 64.f);
        CHECK(FnvWorld::TimeShift::Rebase(time, paused, 33.f).delta == -31.f);
        CHECK(time.m_invDeltaTime.val() == 0.f && paused.m_startTime.val() == 64.f);
        CHECK(input.quality == quality && input.cast == &cast && input.cast->iterations == 20);
        CHECK(input.getTolerance() == 1.f && input.cast->tolerance == .01f);
        float scale[4], low[4];
        _mm_storeu_ps(scale, input.m_aabb32Info.m_kAabbScale.m_vComponents);
        _mm_storeu_ps(low, input.m_aabb32Info.m_kAabbMin.m_vComponents);
        CHECK(scale[0] == 2147352576.f / 2048.f && scale[1] == scale[0] && scale[2] == scale[0]);
        CHECK(low[0] == 1024.f && low[3] == 0.f && scale[3] == 0.f);
        c.m_broadPhaseWorldAabb.m_kMaximumCorner.z = -1024.f;
        CHECK(Rejects<std::invalid_argument>([&] { input.Init(c, nullptr, nullptr, nullptr, quality, cast, time); }));
        c.m_broadPhaseWorldAabb.m_kMaximumCorner.z = 1024.f;
        std::puts("Native collision: seven quality levels, pair selection, process timing and quantization passed.");
    }
    s.Integrate(.125f, 8.f, c.m_gravity.elements);
    CHECK(s.deltaTime == .03125f && s.invDeltaTime == 32.f);
    CHECK(s.gravityPerStep[2] == c.m_gravity.z / 32.f && s.gravityPerFrame[2] == c.m_gravity.z / 8.f);
    {
        S88_QueryIn input{};
        int violations = 42;
        input.m_pByteBuffer = &c;
        input.m_pUserData = &s;
        input.m_uiParameterA = 77;
        for (auto& lane : input.maximumViolation)
            lane = 7.f;
        auto solver = s;
        solver.inverseMicrosteps = .5f;
        solver.maxViolationSquared = 9.f;
        input.Set(solver, hkStepInfo(.25f, .375f), &violations);
        CHECK(input.deltaTime == .03125f && input.microstepTime == .015625f && input.invDeltaTime == 32.f);
        CHECK(input.frameTime == .125f && input.invFrameTime == 8.f && input.inverseTotalSteps == .125f);
        CHECK(input.violatedConstraints == &violations && input.m_pUserData == &s);
        CHECK(input.m_pByteBuffer == &c && input.m_uiParameterA == 77);
        CHECK(input.maximumViolation[0] == 9.f && input.maximumViolation[1] == 0.f &&
              input.maximumViolation[2] == 0.f && input.maximumViolation[3] == 0.f);
        CHECK(input.inverseDeltaTau == 32.f * s.tauOverDamping &&
              input.inverseDeltaHalfTau == 32.f * s.halfTauOverDamping);
    }
    for (unsigned frame = 1; frame <= 32; ++frame) {
        s.AdvanceDeactivation();
        constexpr unsigned char flags[] = {0, 1, 3, 2};
        CHECK(s.inactive0 == flags[(frame / 4) % 4] && s.inactive1 == (frame / 16) % 2);
        CHECK(s.integrateCounter == frame % 16);
    }
    c.m_gravity.z = 0.f;
    CHECK(FnvWorld::ConfigureSolver(s, c) == 9.81f && c.m_gravity.z == 0.f);
    c.m_solverIterations = 0;
    CHECK(Rejects<std::invalid_argument>([&] { FnvWorld::ConfigureSolver(s, c); }));
    std::puts("Native world: defaults, cell overrides, gravity, constraint query, solver substeps and two deactivation cycles passed.");
    return true;
}

bool CheckHavokMemorySystem()
{
    using Flags = hkMemorySystem::Flags;
    constexpr int MainScratchBytes = 0x60000;
    CHECK(!hkMemorySystem::GetMonitorStream());
    CHECK(Rejects<std::logic_error>([] { FnvHavok::StartMemorySystem(-1); }));
    CHECK(!hkMemorySystem::GetMonitorStream());
    auto* main = FnvHavok::StartMemorySystem();
    auto* system = hkMemorySystem::GetMonitorStream();
    CHECK(main && system && FnvHavok::StartMemorySystem() == main);
    CHECK(!hkMemoryRouter::getInstancePtr()); // hkBaseSystem attaches the router separately.
    CHECK(main->m_heap && main->m_temp == main->m_heap && main->m_solver == main->m_heap);
    CHECK(main->m_debug && main->m_global);
    auto* scratch = static_cast<char*>(main->stack().m_start.val());
    CHECK(Aligned(scratch, 16) && main->stack().m_next.val() == scratch &&
          main->stack().m_end.val() == scratch + MainScratchBytes && !FnvMemory::Size(scratch));
    CHECK(hkBaseSystem_initThread(main) == 0);
    CHECK(Rejects<std::logic_error>([] { FnvHavok::StopMemorySystem(); }));
    CHECK(hkMemorySystem::GetMonitorStream() == system && GetMemoryRouterC68() == main);
    CHECK(hkBaseSystem_quitThread() == 0);

    std::array<void*, 18> retiredStacks{};
    for (auto& retired : retiredStacks) {
        bool passed = false;
        std::thread tasklet([&] {
            const auto context = FnvMemory::Context();
            FnvHavok::AttachTaskletThread();
            auto* router = hkMemoryRouter::getInstancePtr();
            FnvHavok::AttachTaskletThread(); // A repeated tasklet startup callback must not allocate twice.
            retired = router->stack().m_start.val();
            passed = router == hkMemoryRouter::getInstancePtr() && hkMonitorStream::getInstancePtr() &&
                     Aligned(retired, 16) && FnvMemory::Size(retired) >= 0x5000 &&
                     router->stack().m_end.val() == static_cast<char*>(retired) + 0x5000 &&
                     FnvMemory::Context() == context;
        });
        tasklet.join();
        CHECK(passed && !FnvMemory::Size(retired));
    }
    CHECK(!hkMemoryRouter::getInstancePtr());

    hkMemoryRouter external;
    system->InitializeThreadRouter(&external, "external scratch", Flags(1));
    CHECK(external.m_heap != main->m_heap && external.m_debug == main->m_debug && external.m_global == main->m_global);
    CHECK(!external.m_temp && !external.m_solver && !external.stack().m_start.val());
    auto* stack = external.heap().blockAlloc(0x5000);
    CHECK(Aligned(stack, 16));
    FnvHavok::SetStackMemory(external.stack(), stack, 0x5000);
    CHECK(external.stack().m_end.val() == static_cast<char*>(stack) + 0x5000);
    CHECK(Rejects<std::logic_error>([&] { system->InitializeThreadRouter(&external, "twice", Flags(1)); }));
    CHECK(Rejects<std::logic_error>([] { FnvHavok::StopMemorySystem(); }));
    CHECK(hkMemorySystem::GetMonitorStream() == system);
    system->ThreadQuit(&external, Flags(1));
    CHECK(!external.m_heap && !external.stack().m_start.val() && FnvMemory::Size(stack) >= 0x5000);
    FnvMemory::Free(stack); // Register=1 never owns the caller's scratch allocation.

    std::array<hkMemoryRouter, 32> table;
    for (unsigned i = 0; i < table.size() - 1; ++i)
        system->InitializeThreadRouter(&table[i], "slot capacity", Flags(3));
    CHECK(Rejects<std::runtime_error>([&] { system->InitializeThreadRouter(&table.back(), "excess", Flags(3)); }));
    CHECK(!table.back().m_heap && !table.back().getUserData() && !table.back().stack().m_start.val());
    CHECK(table.front().m_temp == table.front().m_heap && table.front().m_solver && !table.front().stack().m_start.val());
    system->ThreadQuit(&table.front(), Flags(3));
    system->InitializeThreadRouter(&table.back(), "reused slot", Flags(3));
    for (unsigned i = 1; i < table.size(); ++i)
        system->ThreadQuit(&table[i], Flags(3));
    FnvHavok::StopMemorySystem();
    CHECK(!hkMemorySystem::GetMonitorStream() && !main->m_heap && !main->stack().m_start.val());
    FnvHavok::StopMemorySystem();

    constexpr int WorkerScratchBytes = 0x32000;
    main = FnvHavok::StartMemorySystem(WorkerScratchBytes);
    const auto verify = [system = hkMemorySystem::GetMonitorStream(), bytes = WorkerScratchBytes](unsigned char tag) {
        hkMemoryRouter router;
        system->InitializeThreadRouter(&router, "system-owned scratch", Flags(1));
        system->InitializeThreadRouter(&router, "system-owned scratch", Flags(2));
        auto* p = static_cast<unsigned char*>(router.stack().m_start.val());
        bool passed = Aligned(p, 16) && router.stack().m_end.val() == p + bytes &&
                      router.stack().m_next.val() == p && FnvMemory::Size(p) >= static_cast<size_t>(bytes);
        if (passed)
            std::memset(p, tag, bytes);
        const bool attached = hkBaseSystem_initThread(&router) == 0;
        passed = passed && attached && GetMemoryRouterC68() == &router && hkMonitorStream::getInstancePtr() &&
                 p[0] == tag && p[bytes - 1] == tag;
        if (attached)
            passed = hkBaseSystem_quitThread() == 0 && passed;
        system->ThreadQuit(&router, Flags(2));
        passed = passed && !FnvMemory::Size(p) && router.m_heap && !router.m_temp && !router.m_solver &&
                 !router.stack().m_end.val();
        system->ThreadQuit(&router, Flags(1));
        return passed && !router.m_heap && !router.getUserData();
    };
    std::array<bool, 4> passed{};
    std::array<std::thread, passed.size()> workers;
    CHECK(hkBaseSystem_initThread(main) == 0);
    for (unsigned i = 0; i < workers.size(); ++i)
        workers[i] = std::thread([&, i] { passed[i] = verify(static_cast<unsigned char>(i + 1)); });
    for (auto& worker : workers)
        worker.join();
    for (bool ok : passed)
        CHECK(ok);
    CHECK(GetMemoryRouterC68() == main && hkBaseSystem_quitThread() == 0);
    FnvHavok::StopMemorySystem();
    CHECK(!hkMemorySystem::GetMonitorStream() && !hkMemoryRouter::getInstancePtr());
    std::puts("Native Havok memory system: main scratch, 32 router slots, external/owned worker stacks, tasklet exit, concurrent TLS, and restart passed.");
    return true;
}

struct SingletonFixture {
    std::array<int, 16> trace{};
    unsigned cursor = 0;
    unsigned finishes = 0;
    bool provider = false;
    bool cleanRelease = true;
    hkMemoryRouter* main = nullptr;
    std::vector<std::string> messages;
    void Record(int value) { trace.at(cursor++) = value; }
};

SingletonFixture* fixture = nullptr;
struct TestSingleton : hkReferencedObject {
    explicit TestSingleton(int tag) : tag(tag) {}
    ~TestSingleton() override
    {
        fixture->cleanRelease = fixture->cleanRelease && hkMemoryRouter::getInstancePtr() == fixture->main &&
                                hkError::s_instance && DAT_01268364;
        fixture->Record(-tag);
    }
    int tag;
};

hkReferencedObject* CreateDependent()
{
    fixture->Record(1);
    return fixture->provider ? FnvHavok::Own(new TestSingleton(1)) : nullptr;
}
hkReferencedObject* CreateProvider()
{
    fixture->Record(2);
    fixture->provider = true;
    return FnvHavok::Own(new TestSingleton(2));
}
hkReferencedObject* MissingDependency() { fixture->Record(3); return nullptr; }
void ReceiveHavokMessage(const char* message, void* state) { static_cast<SingletonFixture*>(state)->messages.emplace_back(message); }
void FinishSingletons() { ++fixture->finishes; }

hkReferencedObject* LoadBaseTypes()
{
    return FnvHavok::CreateBuiltinTypeRegistry(FnvHavok::BaseObjectReflection());
}

hkReferencedObject* LoadInvalidTypes()
{
    const auto base = FnvHavok::BaseObjectReflection();
    const hkClass* dup[] = {base.classes[0], base.classes[0]};
    return FnvHavok::CreateBuiltinTypeRegistry({dup, std::size(dup), base.types, base.typeCount});
}

bool CheckHavokReflection()
{
    using FnvHavok::Singleton;
    const auto types = FnvHavok::BaseObjectReflection();
    CHECK(types.classCount == 2 && types.typeCount == 2);
    CHECK(types.classes[0] == &hkBaseObject::staticClass() && types.classes[1] == &hkReferencedObject::staticClass());
    CHECK(types.classes[1]->m_parent == types.classes[0] && types.classes[1]->m_declaredMembers.m_iElementCount == 2);
    auto* router = FnvHavok::StartMemorySystem();
    std::array<Singleton, 4> nodes{{
        {"hkBuiltinTypeRegistry", LoadInvalidTypes, nullptr, FnvHavok::PublishBuiltinTypeRegistry},
        {"hkTypeInfoRegistry", FnvHavok::CreateTypeInfoRegistry, nullptr, FnvHavok::PublishTypeInfoRegistry},
        {"hkDefaultClassNameRegistry", FnvHavok::CreateDefaultClassNameRegistry, nullptr, FnvHavok::PublishDefaultClassNameRegistry},
        {"hkVtableClassRegistry", FnvHavok::CreateVtableClassRegistry, nullptr, FnvHavok::PublishVtableClassRegistry},
    }};
    SingletonFixture probe;
    CHECK(FnvHavok::StartBaseSystem(router, ReceiveHavokMessage, &probe, nodes.data(), nodes.size()) != 0);
    CHECK(!FnvHavok::BaseSystemRunning() && !hkMemoryRouter::getInstancePtr());
    CHECK(!hkSingleton<hkTypeInfoRegistry>::s_instance && !hkSingleton<hkClassNameRegistry>::s_instance &&
          !hkSingleton<hkVtableClassRegistry>::s_instance);
    CHECK(probe.messages.size() == 1 && probe.messages[0].find("duplicate") != std::string::npos);
    for (const auto& node : nodes)
        CHECK(!node.instance);
    nodes.front().create = LoadBaseTypes;
    CHECK(FnvHavok::StartBaseSystem(router, nullptr, nullptr, nodes.data(), nodes.size()) == 0);
    CHECK(nodes.front().instance && FnvHavok::BaseSystemRunning());
    auto& nameRegistry = *hkSingleton<hkClassNameRegistry>::s_instance;
    auto& typeRegistry = *hkSingleton<hkTypeInfoRegistry>::s_instance;
    auto& vtables = *hkSingleton<hkVtableClassRegistry>::s_instance;
    CHECK(std::strcmp(nameRegistry.GetName(), "Havok-7.1.0-r1") == 0);
    CHECK(nameRegistry.GetClassByName("hkBaseObject") == types.classes[0] &&
          nameRegistry.GetClassByName("hkReferencedObject") == types.classes[1]);
    CHECK(typeRegistry.GetTypeInfo("hkReferencedObject") == types.types[1] &&
          types.types[1]->objectSize == sizeof(hkReferencedObject) && types.types[1]->rtti == &typeid(hkReferencedObject));
    CHECK(!nameRegistry.GetClassByName("HKREFERENCEDOBJECT") && !typeRegistry.GetTypeInfo("unported type"));
    hkReferencedObject sample;
    sample.m_memSizeAndFlags = 0x42;
    sample.m_referenceCount = 6;
    auto* fields = types.classes[1]->m_declaredMembers.m_data;
    CHECK(fields[0].flagsAllAreSet(hkClassMember::SERIALIZE_IGNORED) &&
          fields[1].flagsAllAreSet(hkClassMember::SERIALIZE_IGNORED));
    CHECK(&sample.m_memSizeAndFlags == reinterpret_cast<hkUint16*>(reinterpret_cast<char*>(&sample) + fields[0].m_offset));
    CHECK(&sample.m_referenceCount == reinterpret_cast<hkInt16*>(reinterpret_cast<char*>(&sample) + fields[1].m_offset));
    CHECK(vtables.GetClassFromVirtualInstance(&sample) == types.classes[1]);
    alignas(hkReferencedObject) unsigned char storage[sizeof(hkReferencedObject)]{};
    std::memcpy(storage + fields[0].m_offset, &sample.m_memSizeAndFlags, sizeof(hkUint16));
    std::memcpy(storage + fields[1].m_offset, &sample.m_referenceCount, sizeof(hkInt16));
    CHECK(typeRegistry.FinishLoadedObject(storage, "hkReferencedObject") == types.types[1]);
    const auto* finished = std::launder(reinterpret_cast<const hkReferencedObject*>(storage));
    CHECK(finished->getAllocatedSize() == 0x42 && finished->getReferenceCount() == 6 &&
          vtables.GetClassFromVirtualInstance(finished) == types.classes[1]);
    CHECK(typeRegistry.CleanupLoadedObject(storage, "hkReferencedObject") == types.types[1]);

    nameRegistry.RegisterClass(types.classes[0], "BaseAlias");
    CHECK(nameRegistry.GetClassByName("BaseAlias") == types.classes[0]);
    const hkClass* embedded[1] = {};
    hkArrayBase<const hkClass*> classes(embedded, 1, 1);
    nameRegistry.GetClasses(classes);
    CHECK(embedded[0] == nullptr && classes.m_iElementCount == 4 && classes.m_data[0] == nullptr &&
          classes.m_data != embedded);
    const auto* arrayBytes = classes.m_data;
    router->heap().blockFree(classes.m_data, classes.getCapacity() * static_cast<int>(sizeof(const hkClass*)));
    CHECK(!FnvMemory::Size(arrayBytes));
    CHECK(FnvHavok::StopBaseSystem() == 0 && !hkSingleton<hkClassNameRegistry>::s_instance);
    CHECK(FnvHavok::StartBaseSystem(router, nullptr, nullptr, nodes.data(), nodes.size()) == 0 &&
          !hkSingleton<hkClassNameRegistry>::s_instance->GetClassByName("BaseAlias"));
    CHECK(FnvHavok::StopBaseSystem() == 0);
    FnvHavok::StopMemorySystem();
    std::puts("Native Havok reflection: deferred registration, rollback, native field offsets and finish/cleanup, class lookup and restart passed.");
    return true;
}

int firstProcessCalls = 0;
int duplicateProcessCalls = 0;
const hkProcessFactory::Contexts* lastProcessContexts = nullptr;

hkProcess* FirstProcess(const hkProcessFactory::Contexts& contexts)
{
    // Test the native context-argument ABI without pretending that one of
    // the retail viewer objects is linked into this isolated executable.
    ++firstProcessCalls;
    lastProcessContexts = &contexts;
    return nullptr;
}
hkProcess* DuplicateProcess(const hkProcessFactory::Contexts&)
{
    ++duplicateProcessCalls;
    return nullptr;
}

bool CheckHavokProcessFactory()
{
    auto* router = FnvHavok::StartMemorySystem();
    FnvHavok::Singleton process{"hkProcessFactory", FnvHavok::CreateProcessFactory, nullptr, FnvHavok::PublishProcessFactory};
    const auto start = [&] { return FnvHavok::StartBaseSystem(router, nullptr, nullptr, &process, 1); };
    CHECK(start() == 0);
    auto& factory = FnvHavok::ProcessFactory();
    CHECK(&factory == DAT_01269cd0 && &factory == hkSingleton<hkProcessFactory>::s_instance);
    const int first = factory.RegisterProcess("First", FirstProcess);
    const auto* name = factory.GetProcessName(first);
    CHECK(first == 0 && name && std::strcmp(name, "First") == 0);
    CHECK(factory.RegisterProcess("First", DuplicateProcess) == first && factory.GetProcessId("first") == -1);
    for (int i = 1; i < 40; ++i) {
        const auto copied = "Other " + std::to_string(i);
        CHECK(factory.RegisterProcess(copied.c_str(), DuplicateProcess) == i);
    }
    CHECK(name == factory.GetProcessName(first) && factory.GetProcessId("Other 39") == 39 &&
          factory.GetProcessName(101) == nullptr);
    // Pass the real context array type; the factory does not take ownership.
    const auto invoke = [&](const hkProcessFactory::Contexts& contexts) {
        factory.CreateProcess(first, contexts);
        factory.CreateProcess("First", contexts);
        factory.CreateProcess(-1, contexts);
        factory.CreateProcess("Missing", contexts);
        return lastProcessContexts == &contexts;
    };
    hkProcessContext* emptyStorage[] = {nullptr};
    hkProcessFactory::Contexts contexts(emptyStorage, 0, 1);
    CHECK(invoke(contexts) && firstProcessCalls == 2 && duplicateProcessCalls == 0);
    CHECK(FnvHavok::StopBaseSystem() == 0 && !DAT_01269cd0 && !process.instance);
    CHECK(start() == 0 && FnvHavok::ProcessFactory().GetProcessId("First") == -1);
    CHECK(FnvHavok::StopBaseSystem() == 0);
    FnvHavok::StopMemorySystem();
    std::puts("Native Havok process factory: stable integer tags, copied names, context callback ABI, and restart passed.");
    return true;
}

class TraceBuffer final : public hkStreamWriter {
public:
    explicit TraceBuffer(std::string& text) : text_(text) {}
    int write(const void* data, int count) override
    {
        text_.append(static_cast<const char*>(data), static_cast<std::size_t>(count));
        return count;
    }
private:
    std::string& text_;
};

bool CheckHavokTrace()
{
    auto* router = FnvHavok::StartMemorySystem();
    FnvHavok::Singleton node{"hkTraceStream", FnvHavok::CreateTraceStream, nullptr, FnvHavok::PublishTraceStream};
    CHECK(FnvHavok::StartBaseSystem(router, nullptr, nullptr, &node, 1) == 0);
    auto& trace = *hkSingleton<hkTraceStream>::s_instance;
    CHECK(trace.EntryCount() == 0);
    trace.Print("initial", "no writer yet");
    CHECK(trace.EntryCount() == 1);
    std::string text;
    auto* writer = FnvHavok::Own(new TraceBuffer(text));
    trace.SetWriter(writer);
    CHECK(writer->getReferenceCount() == 2);
    writer->removeReference();
    trace.SetSuppressed("hidden", true);
    trace.Print("hidden", "#ignored");
    trace.Print("frame", "#%s %d\n", "tick", 7);
    CHECK(trace.EntryCount() == 2 && text == "   2\t\ttick 7\n");
    trace.SetSuppressed("hidden", false);
    trace.Print("hidden", "%s", "end");
    CHECK(trace.EntryCount() == 3 && text == "   2\t\ttick 7\nend");
    CHECK(FnvHavok::StopBaseSystem() == 0 && !hkSingleton<hkTraceStream>::s_instance &&
          !FnvMemory::Size(writer));
    FnvHavok::StopMemorySystem();
    std::puts("Native Havok trace: retail numbered output, filtering, writer ownership and teardown passed.");
    return true;
}

struct BuilderTestShape { int serial; };
struct BuilderTestTransform { int origin; };
struct BuilderTestOutput { std::vector<int> records; };
struct BuilderTestReceiver { int counter; };

void TestBuildA(const BuilderTestShape* shape, const BuilderTestTransform* transform,
                BuilderTestOutput* output, BuilderTestReceiver* receiver)
{
    output->records.push_back(shape->serial + transform->origin + receiver->counter++);
}
void TestBuildB(const BuilderTestShape* shape, const BuilderTestTransform* transform,
                BuilderTestOutput* output, BuilderTestReceiver* receiver)
{
    output->records.push_back(transform->origin - shape->serial + receiver->counter++);
}

bool CheckHavokUserBuilders()
{
    using FnvHavok::UserBuilderKind;
    auto* router = FnvHavok::StartMemorySystem();
    std::array<FnvHavok::Singleton, 2> nodes{{
        {"hkpUserConvexRadiusBuilder", FnvHavok::CreateUserConvexRadiusBuilder, nullptr, FnvHavok::PublishUserConvexRadiusBuilder},
        {"hkpUserShapeDisplayBuilder", FnvHavok::CreateUserShapeDisplayBuilder, nullptr, FnvHavok::PublishUserShapeDisplayBuilder},
    }};
    const auto start = [&] { return FnvHavok::StartBaseSystem(router, nullptr, nullptr, nodes.data(), nodes.size()); };
    CHECK(start() == 0);
    const auto shape = UserBuilderKind::ShapeDisplay;
    const auto radius = UserBuilderKind::ConvexRadius;
    FnvHavok::RegisterUserBuilder(shape, 61, TestBuildA);
    FnvHavok::RegisterUserBuilder(shape, 61, TestBuildB);
    FnvHavok::RegisterUserBuilder(radius, 61, TestBuildB);
    FnvHavok::RegisterUserBuilder(shape, 62, TestBuildA);
    const BuilderTestShape source{17};
    const BuilderTestTransform transform{45};
    BuilderTestOutput output;
    BuilderTestReceiver receiver{0};
    const FnvHavok::UserBuildArguments args{&source, &transform, &output, &receiver};
    FnvHavok::DispatchUserBuilders(shape, 60, args);
    CHECK(output.records.empty() && receiver.counter == 0);
    FnvHavok::DispatchUserBuilders(shape, 61, args);
    CHECK(output.records.size() == 2 && output.records[0] == 62 && output.records[1] == 29);
    FnvHavok::DispatchUserBuilders(radius, 61, args);
    CHECK(output.records.size() == 3 && output.records.back() == 30 && receiver.counter == 3);
    CHECK(FnvHavok::StopBaseSystem() == 0 && !nodes[0].instance && !nodes[1].instance);
    CHECK(start() == 0);
    FnvHavok::DispatchUserBuilders(shape, 61, args);
    CHECK(output.records.size() == 3);
    CHECK(FnvHavok::StopBaseSystem() == 0);
    FnvHavok::StopMemorySystem();
    std::puts("Native Havok user builders: type matching, ordered callback dispatch, isolated registries and restart passed.");
    return true;
}

bool CheckHavokCompatibility()
{
    auto* router = FnvHavok::StartMemorySystem();
    FnvHavok::Singleton node{"hkSerializeDeprecated", FnvHavok::CreateSerializeDeprecated,
                            nullptr, FnvHavok::PublishSerializeDeprecated};
    CHECK(FnvHavok::StartBaseSystem(router, nullptr, nullptr, &node, 1) == 0);
    auto& compat = FnvHavok::DeprecatedSerialization();
    CHECK(compat.SaveOldPackfile(nullptr, nullptr, nullptr, nullptr, nullptr) == HK_FAILURE);
    CHECK(!compat.IsOldPackfileSupported("Havok-5.5.0-r1"));
    FnvHavok::PackfileLoadError failure;
    CHECK(!compat.LoadOldPackfile(nullptr, nullptr, &failure) && failure.status == 7);
    const auto* message = failure.message.cString();
    CHECK(message && std::strstr(message, "hkSerializeDeprecated::initDeprecated") &&
          FnvMemory::Size(message) >= std::strlen(message) + 1);
    hkStringPtr copied;
    copied.CopyFrom(&failure.message);
    CHECK(copied.cString() != message && std::strcmp(copied.cString(), message) == 0);
    const auto* oldCopy = copied.cString();
    copied.printf("%s-%d", "native", 64);
    CHECK(std::strcmp(copied.cString(), "native-64") == 0 && !FnvMemory::Size(oldCopy));
    CHECK(!compat.LoadOldPackfileOnHeap(nullptr, nullptr, &failure) && failure.status == 7);
    failure.message.release();
    CHECK(!FnvMemory::Size(message));
    CHECK(FnvHavok::StopBaseSystem() == 0 && !hkSingleton<hkSerializeDeprecated>::s_instance);
    const auto* formatted = copied.cString();
    copied.release();
    CHECK(!FnvMemory::Size(formatted));
    FnvHavok::StopMemorySystem();
    std::puts("Native Havok compatibility: verified retail rejection codes, native string copy/format and ownership passed.");
    return true;
}

bool CheckHavokBaseLifecycle()
{
    auto* main = FnvHavok::StartMemorySystem();
    SingletonFixture state;
    state.main = main;
    fixture = &state;
    const auto start = [&](auto& nodes) {
        return FnvHavok::StartBaseSystem(main, ReceiveHavokMessage, &state, nodes.data(), nodes.size(), FinishSingletons);
    };
    std::array<FnvHavok::Singleton, 2> failed{{{"provider", CreateProvider}, {"missing", MissingDependency}}};
    CHECK(start(failed) != 0 && !FnvHavok::BaseSystemRunning());
    CHECK(state.cursor == 4 && state.trace[0] == 2 && state.trace[1] == 3 && state.trace[2] == 3 && state.trace[3] == -2);
    CHECK(!failed[0].instance && !failed[1].instance && state.cleanRelease && state.finishes == 0);
    CHECK(!DAT_01268364 && !hkError::s_instance && !hkMemoryRouter::getInstancePtr() && !hkMonitorStream::getInstancePtr());
    CHECK(state.messages.size() == 1 && state.messages.back().find("missing") != std::string::npos);

    state.cursor = 0;
    state.provider = false;
    state.messages.clear();
    std::array<FnvHavok::Singleton, 6> nodes{{
        {"dependent", CreateDependent}, {"provider", CreateProvider},
        {"hkReferencedObjectLock", FnvHavok::CreateReferencedObjectLock, nullptr, FnvHavok::PublishReferencedObjectLock},
        {"hkSystemClock", FnvHavok::CreateSystemClock, nullptr, FnvHavok::PublishSystemClock},
        {"hkpUserShapePhantomTypeIdentifier", FnvHavok::CreateUserShapePhantomTypeIdentifier, nullptr,
         FnvHavok::PublishUserShapePhantomTypeIdentifier},
        {"hkVtableClassRegistry", FnvHavok::CreateVtableClassRegistry, nullptr, FnvHavok::PublishVtableClassRegistry},
    }};
    CHECK(start(nodes) == 0 && FnvHavok::BaseSystemRunning());
    CHECK(state.cursor == 3 && state.trace[0] == 1 && state.trace[1] == 2 && state.trace[2] == 1);
    CHECK(start(nodes) == 0 && state.finishes == 1 && state.cursor == 3);
    CHECK(DAT_01268360 == hkError::s_instance && hkSingleton<hkError>::s_instance == DAT_01268360);
    CHECK(DAT_01268364 == hkSingleton<hkFileSystem>::s_instance && GetMemoryRouterC68() == main);
    CHECK(hkMonitorStream::getInstancePtr());
    const auto ticks = hkStopwatch_getTickCounter();
    CHECK(ticks > 0 && hkStopwatch_getTicksPerSecond() > 0 && hkStopwatch_getTickCounter() >= ticks);
    CHECK(!FnvHavok::HasShapePhantomType(0x314));
    FnvHavok::RegisterShapePhantomType(0x314);
    FnvHavok::RegisterShapePhantomType(0x555);
    CHECK(FnvHavok::HasShapePhantomType(0x314) && FnvHavok::HasShapePhantomType(0x555));
    auto* registry = hkSingleton<hkVtableClassRegistry>::s_instance;
    CHECK(registry);
    hkClass first{}, replacement{};
    const void* table = nullptr;
    std::memcpy(&table, nodes[0].instance, sizeof(table));
    CHECK(table && !registry->GetClassFromVirtualInstance(nodes[0].instance));
    registry->RegisterVtable(table, &first);
    CHECK(registry->GetClassFromVirtualInstance(nodes[0].instance) == &first);
    registry->RegisterVtable(table, &replacement);
    CHECK(registry->GetClassFromVirtualInstance(nodes[0].instance) == &replacement);
    hkArrayBase<const hkClass*> classes;
    registry->GetClasses(classes);
    CHECK(classes.m_iElementCount == 1 && classes.m_data[0] == &replacement);
    main->heap().blockFree(classes.m_data, static_cast<int>(sizeof(const hkClass*)));

    auto& error = *hkError::s_instance;
    error.beginSection(0x55aa, "smoke");
    error.setEnabled(0x55aa, false);
    CHECK(error.message(hkError::MESSAGE_ERROR, -1, "hidden", "report.cpp", 3) == 0 && state.messages.empty());
    CHECK(!error.isEnabled(0x55aa));
    error.enableAll();
    CHECK(error.isEnabled(0x55aa));
    CHECK(error.message(hkError::MESSAGE_WARNING, -1, "visible", "report.cpp", 19) == 0);
    CHECK(state.messages.size() == 1 && state.messages[0] == "report.cpp(19): [0x000055AA] Warning : visible\n");
    error.endSection();
    CHECK(error.message(hkError::MESSAGE_ASSERT, 0, "native assertion", nullptr, 0) == 1);
    CHECK(state.messages.size() >= 3 && state.messages[1] == "native assertion\n" && state.messages[2] == "Stack trace is:\n");

    namespace fs = std::filesystem;
    // The smoke runner starts in its own output directory. Use an exclusive
    // directory for file I/O, and never overwrite a pre-existing file.
    const auto work = fs::absolute("havok-base-test");
    CHECK(fs::create_directory(work));
    struct TempDirectory {
        fs::path root;
        ~TempDirectory()
        {
            std::error_code ignored;
            fs::remove(root / "data.bin", ignored);
            fs::remove(root / "child", ignored);
            fs::remove(root, ignored);
        }
    } temp{work};
    CHECK(fs::create_directory(work / "child"));
    const auto path = (work / "data.bin").generic_string();
    const auto expected = std::array<unsigned char, 8>{2, 3, 5, 7, 11, 13, 17, 19};
    auto* writer = DAT_01268364->OpenWriter(path.c_str());
    CHECK(writer && writer->isOk() && writer->seekTellSupported());
    CHECK(writer->write(expected.data(), static_cast<int>(expected.size())) == static_cast<int>(expected.size()));
    CHECK(writer->tell() == static_cast<int>(expected.size()));
    CHECK(writer->seek(2, hkStreamWriter::STREAM_SET) == HK_SUCCESS && writer->tell() == 2);
    writer->flush();
    writer->removeReference();
    CHECK(!FnvMemory::Size(writer));

    auto* reader = DAT_01268364->OpenReader(path.c_str());
    CHECK(reader && reader->isOk() && reader->markSupported() && reader->seekTellSupported());
    CHECK(reader->skip(2) == 2 && reader->setMark(6) == HK_SUCCESS);
    std::array<unsigned char, 6> data{};
    CHECK(reader->read(data.data(), static_cast<int>(data.size())) == static_cast<int>(data.size()));
    CHECK(!std::memcmp(data.data(), expected.data() + 2, data.size()));
    CHECK(reader->read(data.data(), 1) == 0 && !reader->isOk());
    CHECK(reader->rewindToMark() == HK_SUCCESS && reader->isOk() && reader->tell() == 2);
    reader->removeReference();
    CHECK(!FnvMemory::Size(reader));
    auto* missing = DAT_01268364->OpenReader((work / "missing").string().c_str());
    CHECK(missing && !missing->isOk() && missing->seek(0, 0) == HK_FAILURE);
    missing->removeReference();

    FnvHavok::DirectoryOutput listing{};
    listing.allocator = &main->heap();
    CHECK(DAT_01268364->return_1_0(work.string().c_str(), &listing) == 0 && listing.count == 2);
    bool sawFile = false;
    bool sawDirectory = false;
    for (int i = 0; i < listing.count; ++i) {
        const auto& entry = listing.entries[i];
        sawFile |= entry.flags == 1 && std::strcmp(entry.name, "data.bin") == 0 && entry.modified > 0;
        sawDirectory |= entry.flags == 2 && std::strcmp(entry.name, "child") == 0 && entry.modified == 0;
    }
    CHECK(sawFile && sawDirectory);
    const auto* storage = listing.entries;
    FnvHavok::ClearHavokDirectory(listing);
    CHECK(!listing.entries && !listing.count && !FnvMemory::Size(storage));

    // The game swaps in a BSFile-backed service after base initialization.
    auto* original = DAT_01268364;
    auto* gameFiles = FnvHavok::CreateGameFileSystem();
    original->addReference();
    FnvHavok::ReplaceFileSystem(gameFiles);
    CHECK(original->m_referenceCount == 1 && gameFiles->m_referenceCount == 1);
    original->removeReference();
    CHECK(!FnvMemory::Size(original));
    FnvHavok::ReplaceFileSystem(gameFiles);
    CHECK(gameFiles == DAT_01268364 && gameFiles == hkSingleton<hkFileSystem>::s_instance);
    CHECK(gameFiles->m_referenceCount == 1 && DAT_01268360 == &error);
    CHECK(gameFiles->return_1_0(work.string().c_str(), &listing) == 1 && !listing.entries);
    const unsigned char binary[] = {0, 13, 10, 26, 255, 0, 1, 5};
    writer = gameFiles->OpenWriter(path.c_str());
    CHECK(writer && writer->isOk() && !writer->seekTellSupported());
    CHECK(!writer->write(nullptr, 2) && !writer->write(binary, -1));
    CHECK(writer->write(binary, sizeof(binary)) == sizeof(binary));
    writer->flush();
    writer->removeReference();
    CHECK(!FnvMemory::Size(writer));
    reader = gameFiles->OpenReader(path.c_str());
    CHECK(reader && reader->isOk() && !reader->markSupported() && !reader->seekTellSupported());
    CHECK(!reader->read(nullptr, 1) && !reader->read(data.data(), -1));
    CHECK(reader->skip(2) == 2 && reader->read(data.data(), 6) == 6);
    CHECK(!std::memcmp(data.data(), binary + 2, 6) && reader->read(data.data(), 1) == 0);
    reader->removeReference();
    CHECK(!FnvMemory::Size(reader));
    missing = gameFiles->OpenReader((work / "missing").string().c_str());
    CHECK(missing && !missing->isOk() && !missing->read(data.data(), 1));
    missing->removeReference();
    CHECK(!fs::exists(work / "missing"));

    auto* shared = nodes[1].instance;
    hkReferencedObject::setLockMode(hkReferencedObject::LOCK_MODE_AUTO);
    std::array<std::thread, 4> workers;
    std::atomic<int> foreignStop{-1};
    for (unsigned i = 0; i < workers.size(); ++i)
        workers[i] = std::thread([&, i] {
            if (!i)
                foreignStop = FnvHavok::StopBaseSystem();
            for (unsigned j = 0; j < 1024; ++j) {
                shared->addReference();
                shared->removeReference();
            }
        });
    for (auto& worker : workers)
        worker.join();
    CHECK(foreignStop == 1 && shared->m_referenceCount == 1 && FnvHavok::BaseSystemRunning());

    CHECK(FnvHavok::StopBaseSystem() == 0 && FnvHavok::StopBaseSystem() == 0);
    CHECK(state.cursor == 5 && state.trace[3] == -1 && state.trace[4] == -2 && state.cleanRelease);
    CHECK(!nodes[0].instance && !nodes[1].instance && !nodes[2].instance && !FnvMemory::Size(shared));
    CHECK(!hkError::s_instance && !DAT_01268364 && !hkMemoryRouter::getInstancePtr() && !hkMonitorStream::getInstancePtr());
    CHECK(!hkSingleton<hkFileSystem>::s_instance && !FnvMemory::Size(gameFiles));
    CHECK(!FnvHavok::HasShapePhantomType(0x314));
    CHECK(!hkSingleton<hkVtableClassRegistry>::s_instance);
    CHECK(start(nodes) == 0 && state.finishes == 2);
    CHECK(!FnvHavok::HasShapePhantomType(0x314));
    CHECK(FnvHavok::StopBaseSystem() == 0);
    FnvHavok::StopMemorySystem();
    fixture = nullptr;
    std::puts("Native Havok base: rollback, thread ownership, refcounts, diagnostics, stdio, directory listing, BSFile replacement and restart passed.");
    return true;
}
}

int main()
{
    if (!CheckWorldSolver() || !CheckContextAndPool() || !CheckArenaAndResize() || !CheckScratch() || !CheckHavokMemory() ||
        !CheckHavokMemorySystem() || !CheckHavokBaseLifecycle() || !CheckHavokReflection() ||
        !CheckHavokProcessFactory() || !CheckHavokTrace() || !CheckHavokUserBuilders() || !CheckHavokCompatibility())
        return 1;
    std::puts("Native allocator: global new/delete, early allocation, retail pools and contexts, arena merge/split, aligned realloc, per-thread scratch and 16,384 threaded allocations passed.");
    return 0;
}
