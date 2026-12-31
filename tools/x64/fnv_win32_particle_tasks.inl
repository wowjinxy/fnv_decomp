// Win32 NiPSysUpdateTask: the object array and free pointer list have
// separate allocators. The 011AEBA4 word is a block head, not a manager.
#include "fnv_native_allocator.h"
#include "fnv_sequence_array.h"
#include "BSThreadCriticalSectionPC.h"
#include "NiRTTI.h"
#include <cstddef>
#include <new>

static_assert(sizeof(NiTask) == 0xc && offsetof(NiTask, m_eStatus) == 8);
static_assert(sizeof(NiPSysUpdateTask) == 0x14);
static_assert(offsetof(NiPSysUpdateTask, m_pkParticleSystem) == 0xc);
static_assert(offsetof(NiPSysUpdateTask, m_fUpdateTime) == 0x10);

const NiRTTI NiPSysUpdateTask::ms_RTTI("NiPSysUpdateTask", &NiTask::ms_RTTI);
// @fnv 0x00c25870
const NiRTTI* NiPSysUpdateTask::GetRTTI() const { return &ms_RTTI; }

// @fnv 0x00c25850
NiPSysUpdateTask::NiPSysUpdateTask() noexcept : m_pkParticleSystem(nullptr), m_fUpdateTime(0.f)
{
    m_eStatus = 0;
}

// @fnv 0x00c25880
NiPSysUpdateTask::~NiPSysUpdateTask()
{
    auto& system = reinterpret_cast<NiParticleSystem* volatile&>(m_pkParticleSystem);
    if (auto* ref = reinterpret_cast<NiRefObject*>(system)) {
        ref->DecRefCount();
        system = nullptr;
    }
    // The second read is also present in C259F0's array loop.
    if (auto* ref = reinterpret_cast<NiRefObject*>(system))
        ref->DecRefCount();
}

void NiPSysUpdateTask::operator delete[](void* p) noexcept
{
    NiMemObject::operator delete[](p, sizeof(NiPSysUpdateTask));
}

void* __cdecl NiTNewInterface_NiPSysUpdateTask_Allocate(unsigned count);

namespace {
struct ParticleTaskBlock {
    NiPSysUpdateTask* data;
    unsigned count;
    ParticleTaskBlock* next;
};
static_assert(sizeof(ParticleTaskBlock) == 12 && offsetof(ParticleTaskBlock, next) == 8);

// E7F900 / E7FC80 release task arrays from head to tail, then the block
// headers on the way back. The count cookie belongs to the array.
void ReleaseBlocks(ParticleTaskBlock* block)
{
    if (!block)
        return;
    if (block->data) {
        auto* cookie = reinterpret_cast<unsigned*>(block->data) - 1;
        if (*cookie)
            delete[] block->data;
        else
            FnvMemory::Free(cookie);
    }
    ReleaseBlocks(block->next);
    FnvMemory::Free(block);
}

struct ParticlePool {
    ActiveArray freeList;
    ParticleTaskBlock* blocks;

    // A90AC0 via FDD420. Only the CRT cleanup frees the pointer storage.
    ~ParticlePool()
    {
        freeList.size = 0;
        ReleaseBlocks(blocks);
        _NiFree_00aa10f0(freeList.items);
    }

    // @fnv 0x00c25b30
    void AppendRecords(unsigned count)
    {
        auto* block = static_cast<ParticleTaskBlock*>(FnvMemory::Allocate(sizeof(ParticleTaskBlock)));
        if (block) {
            ::new (block) ParticleTaskBlock{nullptr, count, nullptr};
            if (count)
                block->data = static_cast<NiPSysUpdateTask*>(NiTNewInterface_NiPSysUpdateTask_Allocate(count));
        }
        for (unsigned i = 0; i < count; ++i) {
            auto* task = i < block->count ? block->data + i : nullptr;
            if (freeList.size == freeList.capacity)
                freeList.NiTSet_NiScreenGeometryData_ScreenElement_NiTMallocInterface_NiScreenGeometryData_ScreenElement_Add(
                    freeList.capacity ? freeList.capacity * 2 : 1);
            freeList.items[freeList.size++] = task;
        }
        block->next = blocks;
        blocks = block;
    }
};
static_assert(sizeof(ParticlePool) == 16 && offsetof(ParticlePool, blocks) == 12);

// FBB110 precedes FBB130, so the guard outlives pool destruction.
struct ParticleLock {
    BSThreadCriticalSectionPC cs;
    ParticleLock() { FnvSync::InitializeCriticalSection(&cs); }
    ~ParticleLock() { FnvSync::DeleteCriticalSection(&cs); }
};
static_assert(sizeof(ParticleLock) == 24);
ParticleLock particleLock;       // 01202600
ParticlePool particlePool{};     // 011AEB98
unsigned nextBatch = 8;          // 011AEBA8
unsigned defaultBatch = 8;       // 011AEBAC
}

// @fnv 0x00c25ac0
void __cdecl DestroyManager()
{
    particlePool.freeList.size = 0;
    ReleaseBlocks(particlePool.blocks);
    // No store to the block head in the PC shutdown routine.
    nextBatch = defaultBatch;
}

// @fnv 0x00c25c40
NiPSysUpdateTask* PopNiPSysUpdateTask()
{
    FnvSync::EnterCriticalSection(&particleLock.cs);
    auto& list = particlePool.freeList;
    if (!list.size) {
        particlePool.AppendRecords(nextBatch);
        nextBatch *= 2;
    }
    auto* task = static_cast<NiPSysUpdateTask*>(list.items[0]);
    list.items[0] = list.items[--list.size];
    FnvSync::LeaveCriticalSection(&particleLock.cs);
    return task;
}
