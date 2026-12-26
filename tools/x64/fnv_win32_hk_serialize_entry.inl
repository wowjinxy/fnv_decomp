#include "fnv_win32_hk_byte_array.inl"
#include <cstring>

template<class T>
static void copyContactArray(hkArray<T>& array, const void* data, int count)
{
    if (count > array.getCapacity())
        array.GrowArrayCapacity(hkMemoryRouter::getInstance().heap(), count);
    array.m_iElementCount = count;
    if (count)
        std::memcpy(array.m_data, data, count * sizeof(T));
}

// DCD720: only serialize a simple contact manager with active points.
int __cdecl hkpSaveContactPointsUtil_serializeCollisionEntry(
    void* input, S_00dcdd80_Item* entry, int collisionInput, hkpSerializedAgentNnEntry* out)
{
    if (entry->manager->type() != 0 || !entry->manager->atom->m_numContactPoints)
        return 1;
    int size = -1, agentType = 0;
    void* track = nullptr;
    if (hkpSaveContactPointsUtil_serializeEntry(reinterpret_cast<CollisionRecordHeader*>(entry),
            1, reinterpret_cast<DCD6A0Context**>(collisionInput), &size, &agentType, &track,
            reinterpret_cast<int>(&out->m_trackInfo)))
        return 1;
    out->m_agentType = static_cast<hkInt8>(agentType);
    if (size)
        std::memcpy(out->m_nnEntryData, entry, size);
    auto* manager = entry->manager;
    copyContactArray(out->m_cpIdMgr, manager->ids, manager->idCount);
    auto* atom = manager->atom;
    auto* points = reinterpret_cast<const unsigned char*>(atom + 1);
    copyContactArray(out->m_propertiesStream, points + atom->m_numReservedContactPoints * sizeof(hkContactPoint),
                     atom->m_contactPointPropertiesStriding * atom->m_numContactPoints);
    copyContactArray(out->m_contactPoints, points, atom->m_numContactPoints);
    out->m_atom = *atom;

    auto* a = entry->unk10->entity();
    auto* b = entry->bodyB->entity();
    auto* options = static_cast<ContactSaveInput*>(input);
    out->m_useEntityIds.m_cBooleanValue = static_cast<char>(options->flag);
    if (out->m_useEntityIds) {
        out->m_bodyAId = options->bodyId(a);
        out->m_bodyBId = options->bodyId(b);
    } else {
        out->m_bodyA = a;
        out->m_bodyB = b;
        reinterpret_cast<hkReferencedObject*>(a)->addReference();
        reinterpret_cast<hkReferencedObject*>(out->m_bodyB)->addReference();
    }
    return 0;
}
