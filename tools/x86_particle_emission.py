"""Win32 particle emission. Keep the abstract position slot behind the shared particle loop."""
from x86_doors import block, edit
from x86_particle_loaders import PARTICLE


_METHODS = '''#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include <type_traits>

static_assert(sizeof(NiPSysEmitter) == 0x54 && std::is_abstract_v<NiPSysEmitter>);
static_assert(offsetof(NiPSysEmitter, m_fScale) == 0x50);
static_assert(offsetof(NiPSysData, m_pkParticleInfo) == 0x70);
static_assert(offsetof(NiPSysData, m_ucSubTextureOffsetCount) == 0x6c);
static_assert(offsetof(NiPSysData, m_pucTextureIndices) == 0x64);

// C220A0 destroys the modifier; C2D6D0 forwards to its LinkObject.
NiPSysEmitter::~NiPSysEmitter() = default;

const NiRTTI* NiPSysEmitter::GetRTTI() const
{
    return &ms_RTTI;
}

void NiPSysEmitter::LinkObject(NiStream& stream)
{
    NiPSysModifier::LinkObject(stream);
}

// C226A0: do not compare +50. C21F60 also leaves the clone's scale alone.
bool NiPSysEmitter::IsEqual(NiObject* object) const
{
    if (!NiPSysModifier::IsEqual(object))
        return false;
    const auto* other = static_cast<const NiPSysEmitter*>(object);
    const auto& c = other->m_kInitialColor;
    return m_fSpeed == other->m_fSpeed && m_fSpeedVar == other->m_fSpeedVar &&
        m_fDeclination == other->m_fDeclination && m_fDeclinationVar == other->m_fDeclinationVar &&
        m_fPlanarAngle == other->m_fPlanarAngle && m_fPlanarAngleVar == other->m_fPlanarAngleVar &&
        m_kInitialColor.r == c.r && m_kInitialColor.g == c.g && m_kInitialColor.b == c.b && m_kInitialColor.a == c.a &&
        m_fInitialRadius == other->m_fInitialRadius && m_fRadiusVar == other->m_fRadiusVar &&
        m_fLifeSpan == other->m_fLifeSpan && m_fLifeSpanVar == other->m_fLifeSpanVar;
}

// C22780
void NiPSysEmitter::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiPSysModifier::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    const auto number = [strings](const char* name, float value) {
        AppendViewerString(*strings, NiGetViewerString_00a7d550(name, value));
    };
    number("Speed", m_fSpeed);
    number("Speed Variation", m_fSpeedVar);
    number("Declination", m_fDeclination);
    number("Declination Variation", m_fDeclinationVar);
    number("Planar Angle", m_fPlanarAngle);
    number("Planar Angle Variation", m_fPlanarAngleVar);
    AppendViewerString(*strings, m_kInitialColor.GetViewerString("Initial Color"));
    number("Initial Radius", m_fInitialRadius);
    number("Radius Variation", m_fRadiusVar);
    number("Life Span", m_fLifeSpan);
    number("Life Span Variation", m_fLifeSpanVar);
}

// C22530: always write radius variation. Only the load path gates it on version.
void NiPSysEmitter::SaveBinary(NiStream& stream)
{
    NiPSysModifier::SaveBinary(stream);
    using FnvStartup::WriteStreamValue;
    WriteStreamValue(stream, m_fSpeed);
    WriteStreamValue(stream, m_fSpeedVar);
    WriteStreamValue(stream, m_fDeclination);
    WriteStreamValue(stream, m_fDeclinationVar);
    WriteStreamValue(stream, m_fPlanarAngle);
    WriteStreamValue(stream, m_fPlanarAngleVar);
    m_kInitialColor.SaveBinary(stream);
    WriteStreamValue(stream, m_fInitialRadius);
    WriteStreamValue(stream, m_fRadiusVar);
    WriteStreamValue(stream, m_fLifeSpan);
    WriteStreamValue(stream, m_fLifeSpanVar);
}

'''

_INIT = '''// C1AEE0: take the successor before dispatching modifier slot 36.
void NiParticleSystem::InitializeNewParticle(unsigned int index)
{
    auto* data = static_cast<NiPSysData*>(m_spModelData.m_pObject);
    for (auto* node = m_kModifiers.m_pkHead; node; )
    {
        auto* current = node;
        node = node->m_pkNext;
        current->m_element.m_pObject->Initialize(data, static_cast<unsigned short>(index));
    }
}

'''


def particle_emission(text, path):
    if path == 'include/NiPSysEmitter.h':
        text = edit(text, '    NiPSysEmitter();', '''    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    NiPSysEmitter();''')
        # 010BDE84 slot 42 is EC60FA (_purecall). Volume and mesh supply distinct code.
        return edit(text, 'virtual void GetPositionAndDirection(NiPoint3& position, NiPoint3& motionVelocity);',
                    'virtual void GetPositionAndDirection(NiPoint3& position, NiPoint3& motionVelocity) = 0;')
    if path == 'src/generated/global_object_initializers_o2.cpp':
        return '#include "NiPSysEmitter.h"\n' + text + (
            '\nconst NiRTTI NiPSysEmitter::ms_RTTI("NiPSysEmitter", &NiPSysModifier::ms_RTTI);\n')
    if path == 'include/NiParticleSystem.h':
        return edit(text, '    void InitializeNewParticle(unsigned short usNewParticle);\n', '')
    if path == PARTICLE + 'niparticlesystem.cpp':
        text = block(text, 'struct NiparticlesystemListNodeView;', 'struct Vec4Obj',
                     '#include "NiPSysData.h"\n' + _INIT)
        text = edit(text, '    void __thiscall NiStream_ReadMultipleLinkIDs();\n', '')
        return edit(text, 'pObj->NiStream_ReadMultipleLinkIDs();', 'kStream.ReadLinkArray();')
    if path != PARTICLE + 'nipsysemitter.cpp':
        return text
    text = block(text, 'void __cdecl FUN_00c31750(void);', '// @fnv 0x00d070a0', _METHODS)
    text = block(text, 'extern unsigned short DAT_010be248;', 'static inline float ParticleRandomUnit()',
                 'static constexpr float kEmitterTwoPi = 6.2831854820251465f;\n')
    text = block(text, 'class Emitter : public NiPSysEmitter', 'inline float NiFastSin(',
                 'static_assert(sizeof(Point3ParameterData) == 0x1c);\n')
    text = edit(text, 'DAT_011aeae8', 'kEmitterTwoPi', 2)
    text = edit(text, 'usNew == DAT_010be248', 'usNew == 0xffff')
    text = edit(text, 'void Emitter::NiPSysEmitter_EmitParticles(', 'void NiPSysEmitter::vf41(')
    text = edit(text, '*reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(&kStream) + 0xd8)',
                'kStream.m_uiNifFileVersion')
    head, tail = text.split('struct EmitterColorWriter')
    if tail.count('// @fnv') != 1 or '// @fnv 0x00c22530' not in tail:
        raise ValueError('review emitter serialization')
    return head
