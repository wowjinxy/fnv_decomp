// 00622590: terrain collision placement, Win32.
#include "bhkWorld.h"
#include "fnv_win32_quat_normalize.h"
#include "fnv_win32_camera_caster.h"

float NI2HK_004a3e90(float);

namespace FnvCellPhysics {
struct alignas(16) BodyPacket { float x, y, z, w; };
static_assert(sizeof(BodyPacket) == 16 && sizeof(NiPoint3) == 12 && sizeof(NiQuaternion) == 16);

// 005610F0 / 00561150. Slots 55/56 consume Havok packets, not the
// unconverted NiPoint3 / WXYZ indicated by the old declarations.
static void PositionBody(bhkRigidBody* body, const NiPoint3& position, const NiQuaternion& rotation)
{
    using Set = void (__thiscall*)(bhkRigidBody*, const BodyPacket&);
    BodyPacket point{NI2HK_004a3e90(position.x), NI2HK_004a3e90(position.y),
                     NI2HK_004a3e90(position.z), 0.f};
    (*reinterpret_cast<Set**>(body))[55](body, point);
    BodyPacket orientation{rotation.m_fX, rotation.m_fY, rotation.m_fZ, rotation.m_fW};
    FnvHavok::normalizePacket(orientation);
    (*reinterpret_cast<Set**>(body))[56](body, orientation);
}

}

// @fnv 0x00622590
// The supplied rotation is not read. The PC uses a fixed X quarter-turn
// and returns false even after inserting the bodies.
bool CellMopp::PlaceGridObjects(bhkWorld* world, const NiPoint3& origin, const NiQuaternion&)
{
    if (world && QCreated())
    {
        NiQuaternion rotation(1.f, 0.f, 0.f, 0.f);
        rotation.FromAngleAxisX(1.5707964f);
        for (unsigned i = 0; i != 4; ++i)
        {
            NiPoint3 point = origin;
            point.x += (i & 1) ? 0.f : -2048.f;
            point.y += (i & 2) ? 2048.f : 0.f;
            FnvCellPhysics::PositionBody(spRigidBodyA.GetAt(i).m_pObject, point, rotation);
        }
        if (!AttachedWorld())
        {
            for (unsigned i = 0; i < spRigidBodyA.GetEffectiveSize(); ++i)
            {
                auto* body = spRigidBodyA.GetAt(i).m_pObject;
                FnvCellPhysics::SetWorld(body, world);
                world->SetDebugObjectColor(body, PackBytesBigEndian(0xdc, 0x96, 0x28, 0xff));
            }
        }
    }
    return false;
}
