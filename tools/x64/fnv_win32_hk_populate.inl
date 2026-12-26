#include "hkMemoryRouter.h"
// D4C2D0: append without acquiring a second system reference.
void hkpPhysicsData::populateFromWorld(hkpWorld* source, unsigned char saveContactPoints)
{
    FnvWorld::copyConfiguration(source, snapshotConfig());
    FnvWorld::collectSystems(source, m_systems);
    if (saveContactPoints) {
        ContactSaveInput input{};
        auto* contacts = new hkpPhysicsSystemWithContacts;
        ProcessCollisionRecords(&input, source, contacts);
        contacts->m_active = false;
        auto& heap = hkMemoryRouter::getInstance().heap();
        if (m_systems.getSize() == m_systems.getCapacity())
            hkArrayUtil::_reserveMore(heap, &m_systems, sizeof(hkpPhysicsSystem*));
        m_systems.m_data[m_systems.m_iElementCount++] = contacts;
    }
}
