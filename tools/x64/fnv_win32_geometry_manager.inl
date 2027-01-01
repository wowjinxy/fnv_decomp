#include <d3d9.h>
#include "fnv_native_allocator.h"
#include "fnv_win32_geometry_groups.h"
#include "NiScreenTexture.h"
#include "NiSkinInstance.h"

static_assert(offsetof(NiSkinInstance, m_pkSkinMeshPartition) == 0xc);
static_assert(offsetof(NiSkinPartition, m_uiPartitionCount) == 8 && offsetof(NiSkinPartition, m_pPartitions) == 0xc);
static_assert(offsetof(NiScreenTexture, m_pkBuffData) == 0x1c);
static_assert(offsetof(NiGeometryData, m_pkBuffData) == 0x34);

// E88EB0: publish and retain the device before borrowing the VB manager.
NiD3DGeometryGroupManager* NiD3DGeometryGroupManager::Create(IDirect3DDevice9* device,
                                                            NiDX9VertexBufferManager* buffers)
{
    auto* manager = new NiD3DGeometryGroupManager;
    manager->m_pkD3DDevice = device;
    device->AddRef();
    manager->m_pkVBManager = buffers;
    return manager;
}

// E88D60: visit the original member count, then empty the free lists.
NiD3DGeometryGroupManager::~NiD3DGeometryGroupManager()
{
    const unsigned count = m_uiCount;
    for (unsigned i = 0; i < count; ++i)
        delete m_kGroups[i];
    NiVBSet_DeleteBlocks();
    if (m_pkD3DDevice)
        m_pkD3DDevice->Release();
    _NiFree_00aa10f0(m_kGroups);
}

// E88F10. Static groups are fresh; the other two factories cache instances.
NiGeometryGroup* NiD3DGeometryGroupManager::CreateGroup(RepackingBehavior behavior)
{
    NiGeometryGroup* group = nullptr;
    switch (behavior) {
    case STATIC: group = new NiStaticGeometryGroup; break;
    case UNSHARED: group = NiUnsharedGeometryGroup::Create(); break;
    case DYNAMIC: group = NiDynamicGeometryGroup::Create(); break;
    default: return nullptr;
    }
    if (!group)
        return nullptr;
    for (unsigned i = 0; i < m_uiCount; ++i)
        if (m_kGroups[i] == group)
            return group;
    if (m_uiCount == m_uiCapacity) {
        unsigned capacity = m_uiCapacity ? 2 * m_uiCapacity : 1;
        auto** groups = static_cast<NiGeometryGroup**>(_NiMalloc_00aa1070(capacity * sizeof(*m_kGroups)));
        for (unsigned i = 0; i < m_uiCount; ++i)
            groups[i] = m_kGroups[i];
        _NiFree_00aa10f0(m_kGroups);
        m_kGroups = groups;
        m_uiCapacity = capacity;
    }
    m_kGroups[m_uiCount++] = group;
    group->m_pkD3DDevice = m_pkD3DDevice;
    m_pkD3DDevice->AddRef();
    return group;
}

// E88C30/E88C90. Non-null groups must be members of this manager.
bool NiD3DGeometryGroupManager::RemoveGroup(NiGeometryGroup* group)
{
    if (!group || !IsGroupEmpty(group))
        return false;
    unsigned i = 0;
    while (i < m_uiCount && m_kGroups[i] != group)
        ++i;
    if (i == m_uiCount)
        i = ~0u;
    m_kGroups[i] = m_kGroups[--m_uiCount];
    delete group;
    return true;
}

bool NiD3DGeometryGroupManager::IsGroupEmpty(NiGeometryGroup* group)
{
    return !group->m_uiRefCount;
}

// E88CA0/E88CC0
bool NiD3DGeometryGroupManager::AddScreen(NiGeometryGroup* group, NiScreenTexture* screen)
{
    if (screen->m_pkBuffData)
        return false;
    group->AddScreen(screen);
    return true;
}

bool NiD3DGeometryGroupManager::RemoveScreen(NiScreenTexture* screen)
{
    if (!screen->m_pkBuffData)
        return false;
    auto* group = static_cast<NiGeometryBufferData*>(screen->m_pkBuffData)->m_pkOwnerGroup;
    group->RemoveScreen(screen);
    if (!group->m_uiRefCount)
        group->Purge();
    return true;
}

// E88FA0 -> E88DC0. Hardware skinning gates insertion, not removal.
bool NiD3DGeometryGroupManager::AddData(NiGeometryGroup* group, NiGeometryData* data, NiSkinInstance* skin)
{
    if (skin && m_bHWSkinning && skin->m_pkSkinMeshPartition.m_pObject) {
        auto* mesh = static_cast<NiSkinPartition*>(skin->m_pkSkinMeshPartition.m_pObject);
        auto* parts = mesh->m_pPartitions;
        if (parts[0].m_pkBuffData)
            return false;
        const unsigned count = mesh->m_uiPartitionCount;
        for (unsigned i = 0; i < count; ++i)
            group->AddData(data, skin, parts + i);
    } else {
        if (data->m_pkBuffData)
            return false;
        group->AddData(data, skin, nullptr);
    }
    return true;
}

// E88E40 / E88D00. Each populated partition can have a different owner;
// only the first one's group is considered for the final purge.
bool NiD3DGeometryGroupManager::RemoveData(NiGeometryData* data, NiSkinInstance* skin)
{
    if (skin && skin->m_pkSkinMeshPartition.m_pObject) {
        auto* mesh = static_cast<NiSkinPartition*>(skin->m_pkSkinMeshPartition.m_pObject);
        const unsigned count = mesh->m_uiPartitionCount;
        auto* parts = mesh->m_pPartitions;
        auto* first = static_cast<NiGeometryBufferData*>(parts[0].m_pkBuffData)->m_pkOwnerGroup;
        bool removed = false;
        for (unsigned i = 0; i < count; ++i) {
            auto* buffer = static_cast<NiGeometryBufferData*>(parts[i].m_pkBuffData);
            if (buffer) {
                buffer->m_pkOwnerGroup->RemovePartition(parts + i);
                removed = true;
            }
        }
        if (removed && !first->m_uiRefCount)
            first->Purge();
        return removed;
    }
    auto* buffer = static_cast<NiGeometryBufferData*>(data->m_pkBuffData);
    if (!buffer)
        return false;
    auto* group = buffer->m_pkOwnerGroup;
    group->RemoveData(data);
    if (!group->m_uiRefCount)
        group->Purge();
    return true;
}
