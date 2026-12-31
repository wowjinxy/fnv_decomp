"""Native PC particle system and strip variant; do not construct BSFadeNode here."""
import re

from x86_doors import block, edit
from x86_particle_loaders import PARTICLE

_SYSTEM = '''#include "NiUpdateData.h"
#include "NiViewerStrings.h"
#include "NiParticlesData.h"
#include "fnv_win32_shadow_entries.inl"
#include <cfloat>

static_assert(sizeof(NiParticleSystem) == 0x110);
static_assert(offsetof(NiParticleSystem, m_kModifiers) == 0xc8);
static_assert(offsetof(NiParticleSystem, m_kUnmodifiedWorld) == 0xdc);
static_assert(offsetof(NiUpdateData, pad2) == 5 && offsetof(NiUpdateData, pad3) == 6);

// C1B5C0. The unmodified world transform is written on the first world pass.
NiParticleSystem::NiParticleSystem()
{
    m_bFlag = true;
    m_kModifiers.m_kItemCount.m_uiCount = 0;
    m_kModifiers.m_pkHead = nullptr;
    m_kModifiers.m_pkTail = nullptr;
    m_fLastTime = -FLT_MAX;
    m_bHasAccumulation = false;
    m_bD9 = false;
}

// C1B9B0 -> E74D40, the same owning-list operation used for shadow geometry.
NiParticleSystem::~NiParticleSystem()
{
    ClearShadowQueue<NiPSysModifier>(m_kModifiers);
}

const NiRTTI* NiParticleSystem::GetRTTI() const
{
    return &ms_kRTTI;
}

// C1AD90 & C1AF20: during a deferred pass the caller needs a notification,
// not a world update. Only the selected/rigid paths test the transform flag.
void NiParticleSystem::UpdateDownwardPass(NiUpdateData& data, unsigned flags)
{
    if (data.pad2)
    {
        data.pad3 = 1;
        return;
    }
    UpdateWorldData(data);
    NiAVObject::UpdateDownwardPass(data, flags);
}

void NiParticleSystem::UpdateSelectedDownwardPass(NiUpdateData& data, unsigned flags)
{
    if (data.pad2)
    {
        data.pad3 = 1;
        return;
    }
    if (m_uFlags & 4)
        UpdateWorldData(data);
    NiAVObject::UpdateSelectedDownwardPass(data, flags);
}

void NiParticleSystem::UpdateRigidDownwardPass(NiUpdateData& data, unsigned flags)
{
    NiParticleSystem::UpdateSelectedDownwardPass(data, flags);
}

void NiParticleSystem::GetViewerStrings(NiViewerStringsArray* lines)
{
    NiParticles::GetViewerStrings(lines);
    AppendViewerString(*lines, NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName));
    AppendViewerString(*lines, NiGetViewerString("World Space", m_bFlag));
    AppendViewerString(*lines, NiGetViewerString_00a7d510("NumMods", m_kModifiers.m_kItemCount.m_uiCount));
    auto* data = static_cast<NiParticlesData*>(m_spModelData.m_pObject);
    AppendViewerString(*lines, NiGetViewerString_00a7d490("NumParticles", data->m_usActive));
    AppendViewerString(*lines, NiGetViewerString_00a7d490("MaxParticles", data->m_usVertices));
}

'''


_STRIP = '''#include "NiParticleSystem.h"
#include "NiRenderer.h"
#include "NiViewerStrings.h"
#include "NiRTTI.h"

extern const NiRTTI StripSystemRTTI;
struct BSStripParticleSystem : NiParticleSystem
{
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void OnVisible(NiCullingProcess&) override;
    void RenderImmediate(NiRenderer*) override;
};
static_assert(sizeof(BSStripParticleSystem) == 0x110);

// C25820 / C257D0: no additional state beyond the derived table.
NiObject* __cdecl BSStripParticleSystem_CreateObject()
{
    return new BSStripParticleSystem;
}

const NiRTTI* BSStripParticleSystem::GetRTTI() const
{
    return &StripSystemRTTI;
}

NiObject* BSStripParticleSystem::MakeClone(CloningProcess& process)
{
    auto* clone = new BSStripParticleSystem;
    CopyMembers_00c1b6f0(clone, process);
    return clone;
}

void BSStripParticleSystem::GetViewerStrings(NiViewerStringsArray* lines)
{
    NiParticleSystem::GetViewerStrings(lines);
    AppendViewerString(*lines, NiViewerStrings_NiGetViewerString_Title(StripSystemRTTI.m_pcName));
}

void BSStripParticleSystem::OnVisible(NiCullingProcess& culler)
{
    NiGeometry::OnVisible(culler);
}

void BSStripParticleSystem::RenderImmediate(NiRenderer* renderer)
{
    NiGeometry::RenderImmediate(renderer);
    if ((renderer->m_eFrameState == 1 || renderer->m_eFrameState == 2) &&
        renderer->m_bRenderTargetGroupActive == 1)
        ((void(__thiscall*)(NiRenderer*, BSStripParticleSystem*))(*(void***)renderer)[112])(renderer, this);
}
'''


def system_source(text):
    text = block(text, 'extern char const* const g_01202538_arg1;', 'struct S_00c1b060_Cloning;', _SYSTEM)
    text = block(text, 'struct FUN_00c1b850_info', 'struct ModifierPointer', '')
    text = block(text, 'struct FUN_00a59fd0_shell', '// IsEqual: base comparison', '')
    text = block(text, '    NiParticleSystem* p = (NiParticleSystem*)NiMemObject::operator new(0x110);',
                 '\n}', '    return new NiParticleSystem;')
    text = block(text, '    void* memory = NiParticleSystem::operator new(0x110);',
                 '    CopyMembers_00c1b6f0(node, cloning);', '    auto* node = new NiParticleSystem;\n')
    for old, new in (
            ('void __thiscall NiParticleSystem::LoadModifiers(NiStream* kStream)',
             'void NiParticleSystem::LinkObject(NiStream& stream)'),
            ('    NiLines_LinkObject(kStream);', '    NiGeometry::LinkObject(stream);\n    auto* kStream = &stream;'),
            ('((ParticleLoadBase*)this)->NiLines_LoadBinary(&kStream);', 'NiGeometry::LoadBinary(kStream);'),
            ('((BaseC1B400*)this)->SaveBinary(kStream);', 'NiGeometry::SaveBinary(kStream);'),
            ('((S_00c1b0b0_Base*)this)->NiLines_RegisterStreamables(kStream)', 'NiGeometry::RegisterStreamables(stream)'),
            ('((B1D0Base*)this)->IsEqual((B1D0Base*)pkOther)', 'NiGeometry::IsEqual(pkOther)'),
            ('NiParticleSystem::ProcessClone_00c1b060(', 'NiParticleSystem::ProcessClone('),
            ('((S_00c1b060_Base*)this)->FUN_00a80a10(pkCloning);', 'NiGeometry::ProcessClone(cloning);'),
            ('((ParticleCloneBase*)this)->NiParticleMeshes_CopyMembers(pkDest, kCloning);',
             'NiGeometry::CopyMemberData(pkDest, &kCloning);'),
            ('((ParticleWorldDataBase*)this)->FUN_00a68c60(UpdateData);', 'NiAVObject::UpdateWorldData(UpdateData);'),
            ('((S_00a80710*)this)->FUN_00a80710();', 'NiGeometry::UpdateWorldBound();'),
            ('NiParticleSystem::Do_UpdateSystem(float fTime)', 'NiParticleSystem::Update(float fTime)'),
            ('extern double DAT_010241b0;', '// 010241B0: exact double representation of the float sentinel at 01015F5C.'),
            ('m_fLastTime == DAT_010241b0', 'm_fLastTime == static_cast<double>(DAT_01015f5c)')):
        text = edit(text, old, new)
    return text


def particle_system_objects(text, path):
    if path == 'include/NiParticleSystem.h':
        text = edit(text, '    NiParticleSystem();', '    NiParticleSystem();\n    static const NiRTTI ms_kRTTI;')
        for line in ('virtual void PostLinkObject(NiStream& stream);', 'void NiLines_LinkObject(NiStream* kStream);',
                     'void Do_UpdateSystem(float time);', 'void ProcessClone_00c1b060(CloningProcess& process);',
                     'NiParticleSystem* NiParticleSystem_00c1b5c0();', 'void LoadModifiers(NiStream* stream);',
                     'void UpdateParticleSystem(NiUpdateData& UpdateData, unsigned int uFlags);',
                     'void WriteParticleSystemInfo(StrArr* pkStrings);'):
            text = edit(text, '    ' + line + '\n', '')
        return text
    if path == PARTICLE + 'niparticlesystem.cpp':
        return system_source(text)
    if path == PARTICLE + 'nimeshparticlesystem.cpp':
        text = edit(text, '    UpdateParticleSystem(UpdateData, uFlags);',
                    '    NiParticleSystem::UpdateSelectedDownwardPass(UpdateData, uFlags);')
        text = block(text, '// Particle system constructor: defaults', 'extern "C" NiRTTI NiPSysUpdateCtlr_ms_RTTI;', '')
        text = edit(text, 'static_cast<NiParticleSystem*>(p)->NiParticleSystem_00c1b5c0();',
                    '::new (p) NiParticleSystem;')
        text = edit(text, 'result->NiParticleSystem::NiParticleSystem_00c1b5c0();',
                    '::new (result) NiParticleSystem;')
        return edit(text, 'NiParticleSystem::WriteParticleSystemInfo(pkStrings);',
                    'NiParticleSystem::GetViewerStrings(reinterpret_cast<NiViewerStringsArray*>(pkStrings));')
    if path == 'src/staging/blk_00c20000_o2.cpp':
        return block(text, 'extern int DAT_010be35c;', 'namespace fnv_00c28b20 {', '')
    if path == PARTICLE + 'bsstripparticlesystem.cpp':
        if re.findall(r'// @fnv 0x([0-9a-f]+)', text) != [
                '00c257c0', '00c25730', '00c25770', '00c257d0', '00c21940',
                '00c256f0', '00c25700', '00c25710', '00c25720', '00c21950']:
            raise ValueError('unexpected strip particle unit')
        return _STRIP
    if path == 'src/generated/global_object_initializers_o2.cpp':
        return '#include "NiParticleSystem.h"\n' + text + '''
const NiRTTI NiParticleSystem::ms_kRTTI("NiParticleSystem", &NiParticles::ms_kRTTI);
extern const NiRTTI StripSystemRTTI("BSStripParticleSystem", &NiParticleSystem::ms_kRTTI);
'''
    if path == 'src/bsshader/bsshaderlightingproperty.cpp':
        # B6F646 and B7014D both compare descriptor addresses directly.
        text = edit(text, 'extern const char g_01202560;', '')
        text = edit(text, 'extern NiRTTI DAT_01202560;', '')
        text = edit(text, 'reinterpret_cast<const NiRTTI*>(&g_01202560)', '&StripSystemRTTI')
        text = edit(text, '((GeometryQueries*)apGeom)->IsExactKindOf(&DAT_01202560)',
                    '(static_cast<const NiObject*>(apGeom)->GetRTTI() == &StripSystemRTTI)')
        return 'class NiRTTI;\nextern const NiRTTI StripSystemRTTI;\n' + text
    if path == 'src/fallout/ai/combat/flameprojectile.cpp':
        # 9B3DB9 calls IsKindOf; unlike the shader, it accepts derived types.
        text = edit(text, 'extern void* g_01202560;', '')
        return 'class NiRTTI;\nextern const NiRTTI StripSystemRTTI;\n' + edit(
            text, 'reinterpret_cast<RTTI const*>(&g_01202560)', 'reinterpret_cast<RTTI const*>(&StripSystemRTTI)')
    return text
