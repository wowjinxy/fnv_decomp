#include "NiShader.h"

// NiShader, PC 0109F584 (47 entries). These are the actual base
// implementations: derived Direct3D shaders override the rendering slots.
static_assert(sizeof(NiShader) == 0x14 && offsetof(NiShader, m_kName) == 8);
static_assert(offsetof(NiShader, m_bInitialized) == 0x10);
NiShader::NiShader() : m_uiImplementation(0), m_bInitialized(false) {} // A8F440
NiShader::~NiShader() = default; // A8F490: release name, then NiRefObject
bool NiShader::Initialize() // A8F3D0
{
    m_bInitialized = true;
    return true;
}
const NiFixedString& NiShader::GetFilename() const { return m_kName; } // A62660

// Slots 3..17 share E7CD40. A shader is not any of these scene types.
NiNode* NiShader::IsNiNode() { return nullptr; }
BSFadeNode* NiShader::IsFadeNode() { return nullptr; }
BSMultiBoundNode* NiShader::IsMultiBoundNode() { return nullptr; }
NiGeometry* NiShader::IsGeometry() { return nullptr; }
NiTriBasedGeom* NiShader::IsTriBasedGeometry() { return nullptr; }
NiTriStrips* NiShader::IsTriStrips() { return nullptr; }
NiTriShape* NiShader::IsTriShape() { return nullptr; }
BSSegmentedTriShape* NiShader::IsSegmentedTriShape() { return nullptr; }
BSResizableTriShape* NiShader::IsResizableTriShape() { return nullptr; }
NiParticles* NiShader::IsParticlesGeom() { return nullptr; }
NiLines* NiShader::IsLineGeometry() { return nullptr; }
bhkNiCollisionObject* NiShader::IsBhkNiCollisionObject() { return nullptr; }
bhkBlendCollisionObject* NiShader::IsBhkBlendCollisionObject() { return nullptr; }
bhkRigidBody* NiShader::IsBhkRigidBody() { return nullptr; }
bhkLimitedHingeConstraint* NiShader::IsBhkLimitedHingeConstraint() { return nullptr; }

bool NiShader::IsFormInitialized() { return m_bInitialized; } // B79D70
bool NiShader::SetupGeometry(NiGeometry*) { return true; } // AA09D0

// A8F3E0/F0, A8F400: zero EAX, pop respectively 28/32/16 bytes.
unsigned NiShader::GetGeometryRenderCount(NiGeometry*, const NiSkinInstance*, NiGeometryBufferData*,
    const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&) { return 0; }
unsigned NiShader::SetupGeometryShader(NiGeometry*, const NiSkinInstance*, NiGeometryBufferData*,
    const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&) { return 0; }
unsigned NiShader::UpdateGeometryEffects(NiGeometry*, const NiSkinInstance*, NiGeometryBufferData*,
    const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&) { return 0; }
unsigned NiShader::RenderPartitionedSkinGeometry(NiGeometry*, const NiSkinInstance*,
    const NiSkinPartition::Partition*, NiGeometryBufferData*,
    const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&) { return 0; }
unsigned NiShader::SetupTransformationsAlt(NiGeometry*, const NiSkinInstance*,
    const NiSkinPartition::Partition*, NiGeometryBufferData*,
    const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&) { return 0; }
unsigned NiShader::RenderPartitionedGeometry(NiGeometry*, const NiSkinInstance*,
    const NiSkinPartition::Partition*, NiGeometryBufferData*,
    const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&) { return 0; }
NiGeometryBufferData* NiShader::vPrepareGeometryForRendering(NiGeometry*, const NiSkinPartition::Partition*,
    NiGeometryBufferData*, const NiPropertyState*) { return nullptr; }
unsigned NiShader::GetGeometryPassCount(NiGeometry*, const NiSkinInstance*,
    const NiSkinPartition::Partition*, NiGeometryBufferData*,
    const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&) { return 0; }
unsigned NiShader::RenderUnpartitionedGeometry(NiGeometry*, const NiSkinInstance*, NiGeometryBufferData*,
    const NiPropertyState*, const NiDynamicEffectState*, const NiTransform&, const NiBound&) { return 0; }

// A89AF0 and D070A0 return without writes; no blend or texture defaults here.
void NiShader::SetupTextures(NiPropertyState*) {}
void NiShader::UpdateConstants(NiPropertyState*) {}
void NiShader::SetBlendAlpha(NiPropertyState*) {}
void NiShader::SetTestAlpha(NiPropertyState*) {}
void NiShader::PreRenderSetup(NiPropertyState*, bool) {}
void NiShader::PostRenderSetup(NiPropertyState*) {}

// E7CD40, EE8990, A8F410, C9A420, A8F420, A57020 and A8F430.
// In particular the out parameters are never initialized by the base.
int NiShader::HasPasses() { return 0; }
int NiShader::GetMaxPasses() { return 0; }
bool NiShader::StreamCanSkip() { return false; }
NiShaderDeclaration* NiShader::BuildShaderDeclaration(unsigned, unsigned) { return nullptr; }
bool NiShader::GetNextPass(unsigned&) { return false; }
bool NiShader::SetAlphaBlend(unsigned, bool, bool, NiAlphaProperty::AlphaFunction,
                             bool, NiAlphaProperty::AlphaFunction) { return false; }
bool NiShader::SetUsesVertexShader(bool) { return false; }
bool NiShader::BindGPUProgram(unsigned, NiGPUProgram*, unsigned&) { return false; }
NiShaderConstantMap* NiShader::CreateShaderConstantMap(unsigned, unsigned) { return nullptr; }
bool NiShader::ResolveSamplerId(unsigned, unsigned&, const NiFixedString&, const NiFixedString&, unsigned)
{
    return false;
}
void* NiShader::GetShaderInstanceDesc() { return nullptr; }
