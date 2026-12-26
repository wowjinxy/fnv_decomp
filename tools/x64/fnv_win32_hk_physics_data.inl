#include "fnv_win32_hk_byte_array.inl"
#include "hkpPhysicsData.h"
#include "hkpPhysicsSystem.h"
#include "fnv_win32_hk_snapshot_config.h"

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
