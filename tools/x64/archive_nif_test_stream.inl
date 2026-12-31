// Link the shared NiObject and string implementations; the smoke uses the
// stream and factory object files from the game's strict link.
#ifndef FNV_TEST_COMPILED_NIOBJECT
#include "fnv_native_nirtti.inl"
#include "fnv_native_niobject.inl"
#include "../../src/gamebryo2.2/corelibs/nimain/niviewerstrings.cpp"
#include "fnv_native_string_table.inl"
#include "../../src/gamebryo2.2/corelibs/nimain/nibound.cpp"
#include "../../src/gamebryo2.2/corelibs/nimain/nipoint3.cpp"
#include "../../src/gamebryo2.2/corelibs/nimain/console/nimatrix3.cpp"
#endif
#include "NiBound.h"
#include "../../src/bsshader/bsfadenode_viewer.inl"
// The isolated stream tests do not link the game's imagespaceeffectparam_h_unit.
#include "../../src/bsshader/imagespaceeffectparam.h"

// Same small constructor supplied by the reconstructed game object.
NiUpdateData::NiUpdateData() : fTime(0), pad1(0), pad2(0), pad3(0), pad4(0), pad5(0), pad6(0), pad7(0), pad8(0) {}

// Unported or unrelated scene-system virtual slots. They are smoke-only;
// a call to one is a test failure. No model/I/O/ownership operation is
// substituted. The strict game link keeps reporting any missing ones.
#define UNTESTED_SCENE(method) method { std::abort(); }
#if !defined(_M_IX86)
UNTESTED_SCENE(NiObject* NiAVObject::MakeClone(CloningProcess&))
#elif !defined(FNV_TEST_COMPILED_NIOBJECT)
UNTESTED_SCENE(void NiNode::CopyMemberData(NiNode*, CloningProcess&))
#endif
#ifndef FNV_TEST_NET_PROCESS_CLONE
UNTESTED_SCENE(void NiObjectNET::ProcessClone(CloningProcess&))
#endif
#if !defined(_M_IX86)
UNTESTED_SCENE(void NiAVObject::SetMaterialNeedsUpdate(bool))
UNTESTED_SCENE(void NiAVObject::SetDefaultMaterialNeedsUpdateFlag(bool))
UNTESTED_SCENE(void NiAVObject::UpdateEffectsDownward(NiDynamicEffectState*))
UNTESTED_SCENE(void NiNode::UpdateUpwardPass())
#endif
UNTESTED_SCENE(void NiAVObject::SetSelectiveUpdateFlags(bool&, bool, bool&))
UNTESTED_SCENE(void NiAVObject::PreAttachUpdate(NiNode*, NiUpdateData&))
UNTESTED_SCENE(void NiAVObject::PreAttachUpdateProperties(NiNode*))
UNTESTED_SCENE(void NiAVObject::FinalizeAttachUpdate(NiNode*))
UNTESTED_SCENE(void NiAVObject::CompleteAttachUpdate())
UNTESTED_SCENE(void NiAVObject::PurgeRendererData(NiRenderer*))
#if !defined(FNV_TEST_NODE_PASSES)
UNTESTED_SCENE(void NiNode::UpdateDownwardPass(NiUpdateData&, unsigned))
UNTESTED_SCENE(void NiNode::UpdateSelectedDownwardPass(NiUpdateData&, unsigned))
#endif
UNTESTED_SCENE(void NiNode::UpdatePropertiesDownwardPass(NiPropertyState*))
UNTESTED_SCENE(void NiNode::UpdateTransformAndBounds(NiUpdateData&))
#undef UNTESTED_SCENE

