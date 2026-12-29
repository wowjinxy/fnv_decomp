#include "bhkWorld.h"
#include "bhkWorldObject.h"
#include "hkMemoryRouter.h"
#include "fnv_win32_camera_caster.h"

static_assert(sizeof(bhkWorld::DebugColor) == 8);
static_assert(offsetof(bhkWorld, DebugColorA) == 0x7c);
static_assert(offsetof(bhkWorldObject, phkObject) == 8);

// @fnv 0x00c68e30
void bhkWorld::SetDebugObjectColor(bhkWorldObject* body, unsigned color)
{
    auto* entity = body->phkObject;
    auto* collidable = entity ? reinterpret_cast<unsigned char*>(entity) + 0x10 : nullptr;
    auto& list = DebugColorA;
    auto* router = hkMemoryRouter::getInstancePtr();
    if (list.m_iElementCount == list.getCapacity())
        hkArrayUtil::_reserveMore(router->heap(), &list, sizeof(DebugColor));
    auto* record = list.m_data + list.m_iElementCount;
    if (record)
        *record = {collidable, color};
    ++list.m_iElementCount;
}

// @fnv 0x00621370
void FnvCellPhysics::CameraCaster::Add(bhkWorld* world)
{
    for (auto& object : objects)
    {
        if (!object)
            continue;
        SetWorld(object, world);
        if (world)
            world->SetDebugObjectColor(object, PackBytesBigEndian(255, 46, 46, 25));
    }
}
