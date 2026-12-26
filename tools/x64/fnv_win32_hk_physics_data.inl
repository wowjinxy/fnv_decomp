#include "fnv_win32_hk_byte_array.inl"
#include "hkpPhysicsData.h"
#include "hkpPhysicsSystem.h"
#include "fnv_world_config.h"

namespace {
void freeSnapshotBlock(void* storage)
{
    unsigned short bytes;
    std::memcpy(&bytes, static_cast<char*>(storage) + offsetof(hkReferencedObject, m_memSizeAndFlags), sizeof(bytes));
    hkMemoryRouter::getInstancePtr()->heap().blockFree(storage, bytes);
}

// Only the heap copy populated by C91C50 owns these three references.
// Stack defaults used while loading a world remain plain hkpWorldCinfo.
class alignas(16) SnapshotConfig final : public hkpWorldCinfo {
    template<class T> static void drop(T*& slot)
    {
        if (slot)
            reinterpret_cast<hkReferencedObject*>(slot)->removeReference();
        slot = nullptr;
    }
public:
    SnapshotConfig() { FnvWorld::Defaults(*this); }
    // 00553540
    ~SnapshotConfig() override
    {
        drop(m_memoryWatchDog);
        drop(m_convexListFilter);
        drop(m_collisionFilter);
    }
    static void operator delete(void* p) { freeSnapshotBlock(p); }
};
static_assert(sizeof(SnapshotConfig) == 0xf0);
static_assert(offsetof(SnapshotConfig, m_collisionFilter) == 0x58);
static_assert(offsetof(SnapshotConfig, m_convexListFilter) == 0x5c);
static_assert(offsetof(SnapshotConfig, m_memoryWatchDog) == 0x6c);
}

hkpWorldCinfo* hkpPhysicsData::snapshotConfig()
{
    if (!m_worldCinfo)
        m_worldCinfo = new SnapshotConfig;
    return m_worldCinfo;
}

// @fnv 0x00d4c220
hkpPhysicsData::hkpPhysicsData() : m_worldCinfo(nullptr) {}

// D48350 installs the vptr only: do not initialize loaded member bytes.
hkpPhysicsData::hkpPhysicsData(FinishingFlag flag) : hkReferencedObject(flag), m_systems(flag) {}

// @fnv 0x00d4c250
hkpPhysicsData::~hkpPhysicsData()
{
    if (m_worldCinfo)
        m_worldCinfo->removeReference();
    for (int i = 0; i < m_systems.m_iElementCount; ++i)
        m_systems.m_data[i]->removeReference();
    // The array destructor releases only owned backing storage.
}

// @fnv 0x00d48370
void hkpPhysicsData::operator delete(void* storage)
{
    freeSnapshotBlock(storage);
}
