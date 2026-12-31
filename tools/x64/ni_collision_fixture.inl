#include "NiCollisionObject.h"
#include "NiRTTI.h"
#include "menu_collision_equal.inl"

// Use the production comparison and, for the compiled NiObject test,
// the production reciprocal owner setter. The isolated
// scene binary does not load the physics or collision streaming providers.
NiCollisionObject::NiCollisionObject() : m_pkSceneObject(nullptr) {}
const NiRTTI* NiCollisionObject::GetRTTI() const {
    static const NiRTTI type("NiCollisionObject", &NiObject::ms_RTTI);
    return &type;
}
void NiCollisionObject::LoadBinary(NiStream&) { std::abort(); }
void NiCollisionObject::LinkObject(NiStream&) { std::abort(); }
void NiCollisionObject::SaveBinary(NiStream&) { std::abort(); }
bool NiCollisionObject::RegisterStreamables(NiStream&) { std::abort(); }
void NiCollisionObject::GetViewerStrings(NiViewerStringsArray*) { std::abort(); }
void NiCollisionObject::AddViewerStrings(NiViewerStringsArray*) { std::abort(); }
#ifndef FNV_TEST_COMPILED_NIOBJECT
void NiCollisionObject::SetSceneObject(NiAVObject*) { std::abort(); }
#endif
void NiCollisionObject::Unk_24(NiUpdateData&) { std::abort(); }
void NiCollisionObject::Unk25() { std::abort(); }
#if defined(_M_IX86)
void NiCollisionObject::InitializeCollision(void*) { std::abort(); }
void NiCollisionObject::UpdateCollisionVersion(unsigned, unsigned) { std::abort(); }
#else
void NiCollisionObject::vf38() { std::abort(); }
void NiCollisionObject::vf39() { std::abort(); }
#endif
