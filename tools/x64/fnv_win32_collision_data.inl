#include "NiViewerStrings.h"
#include "fnv_native_allocator.h"

static_assert(sizeof(NiCollisionData) == 0x50 && sizeof(NiCollisionObject) == 0x0c);
static_assert(offsetof(NiCollisionData, m_kLocalVelocity) == 0x0c);
static_assert(offsetof(NiCollisionData, m_kWorldVelocity) == 0x18);
static_assert(offsetof(NiCollisionData, m_ePropagationMode) == 0x24);
static_assert(offsetof(NiCollisionData, m_eCollisionMode) == 0x28);
static_assert(offsetof(NiCollisionData, m_pkModelABV) == 0x2c);
static_assert(offsetof(NiCollisionData, m_pkWorldABV) == 0x30);
static_assert(offsetof(NiCollisionData, m_pkOBBRoot) == 0x34);
static_assert(offsetof(NiCollisionData, m_pkWorldVertex) == 0x40);
static_assert(offsetof(NiCollisionData, m_pkWorldNormal) == 0x44);
static_assert(offsetof(NiCollisionData, m_usNumTriangles) == 0x4c);
static_assert(offsetof(NiCollisionData, m_bAuxCallbacks) == 0x4e);
static_assert(offsetof(NiStream, m_uiNifFileVersion) == 0xd8);

// EACD60 deliberately leaves the vertex count at 4A and padding at 4F alone.
NiCollisionData::NiCollisionData()
    : NiCollisionObject(static_cast<NiAVObject*>(nullptr)),
      m_kLocalVelocity(NiPoint3::ZERO), m_kWorldVelocity(NiPoint3::ZERO),
      m_ePropagationMode(2), m_eCollisionMode(3),
      m_pkModelABV(nullptr), m_pkWorldABV(nullptr), m_pkOBBRoot(nullptr),
      m_pfnCollideCallback(0), m_pvCollideCallbackData(0),
      m_pkWorldVertex(nullptr), m_pkWorldNormal(nullptr),
      m_bWorldVerticesNeedUpdate(0), m_bWorldNormalsNeedUpdate(0),
      m_usNumTriangles(0), m_bAuxCallbacks(0)
{}

// EACDE0: the two ABVs have deleting destructor slot 2. The OBB root
// uses slot 0 instead. The C++ epilogue owns the A80FC0 base teardown.
NiCollisionData::~NiCollisionData()
{
    MemoryManager::Instance().Deallocate(m_pkWorldVertex);
    MemoryManager::Instance().Deallocate(m_pkWorldNormal);
    delete m_pkModelABV;
    delete m_pkWorldABV;
    if (m_pkOBBRoot) {
        using Destroy = void* (__thiscall*)(void*, unsigned);
        auto* methods = *static_cast<Destroy**>(m_pkOBBRoot);
        methods[0](m_pkOBBRoot, 1);
    }
    m_pkOBBRoot = nullptr;
}

const NiRTTI* NiCollisionData::GetRTTI() const { return &ms_RTTI; } // EACD20
void NiCollisionData::Unk25() {} // A29680: ret
NiPoint3 NiCollisionData::GetVelocity() { return NiPoint3::ZERO; } // EACD30

// EACD00
bool NiCollisionData::RegisterStreamables(NiStream& stream)
{
    return NiCollisionObject::RegisterStreamables(stream);
}

// EAD330 and EAD760 use the scene object's geometry query (slot 6),
// then update one byte of geometry data, not the scene object's flags.
namespace {
void UpdateCollisionGeometry(NiAVObject* scene, int mode)
{
    if (!scene || !scene->IsGeometry())
        return;
    auto* data = *reinterpret_cast<unsigned char**>(reinterpret_cast<char*>(scene) + 0xb8);
    if (data && (mode == 0 || mode == 1))
        data[0x38] |= 0x33;
}
}

void NiCollisionData::SetSceneObject(NiAVObject* scene)
{
    NiCollisionObject::SetSceneObject(scene);
    UpdateCollisionGeometry(m_pkSceneObject, m_eCollisionMode);
}

void NiCollisionData::LinkObject(NiStream& stream)
{
    NiCollisionObject::LinkObject(stream);
    if (stream.m_uiNifFileVersion < 0x0a000110)
        UpdateCollisionGeometry(m_pkSceneObject, m_eCollisionMode);
}

// EAD2B0 compares the ABV type codes, not the full shape parameters.
bool NiCollisionData::IsEqual(NiObject* object) const
{
    if (!NiCollisionObject::IsEqual(object) || !object)
        return false;
    auto* type = object->GetRTTI();
    while (type && type != &ms_RTTI)
        type = type->m_pkBaseRTTI;
    if (!type)
        return false;
    auto* other = static_cast<NiCollisionData*>(object);
    if (other->m_eCollisionMode != m_eCollisionMode || other->m_ePropagationMode != m_ePropagationMode)
        return false;
    if (!other->m_pkModelABV || !m_pkModelABV)
        return other->m_pkModelABV == m_pkModelABV;
    const int otherType = other->m_pkModelABV->F3();
    return otherType == m_pkModelABV->F3();
}

// EAD870: call the parent, append our own title and dispatch slot 25.
void NiCollisionData::GetViewerStrings(NiViewerStringsArray* lines)
{
    NiCollisionObject::GetViewerStrings(lines);
    AppendViewerString(*lines, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AddViewerStrings(lines);
}
