"""Win32 NiParticles and the camera-space order of its model data."""
import re

from x86_doors import block, edit
from x86_scene_state import NI

_PARTICLES = '''#include "NiParticles.h"
#include "NiParticlesData.h"
#include "NiCullingProcess.h"
#include "NiRenderer.h"
#include "NiAlphaProperty.h"
#include "NiViewerStrings.h"
#include "NiRTTI.h"

static_assert(sizeof(NiParticles) == 0xc4);
static_assert(offsetof(NiCullingProcess, m_pkCamera) == 0xc);
static_assert(offsetof(NiAlphaProperty, m_uFlags) == 0x18);
static_assert(offsetof(NiCamera, m_kWorld) == 0x68);

// A9B120 / A9B1C0
NiParticles::NiParticles() = default;
NiParticles::~NiParticles() = default;

// A9B150: shared with the two older particle class registrations.
NiObject* __cdecl NiParticles_CreateObject()
{
    return new NiParticles;
}

const NiRTTI* NiParticles::GetRTTI() const
{
    return &ms_kRTTI;
}

NiParticles* NiParticles::IsParticlesGeom() const
{
    return const_cast<NiParticles*>(this);
}

// A9B1F0
void NiParticles::RenderImmediate(NiRenderer* renderer)
{
    NiGeometry::RenderImmediate(renderer);
    if ((renderer->m_eFrameState == 1 || renderer->m_eFrameState == 2) &&
        renderer->m_bRenderTargetGroupActive == 1)
        ((void(__thiscall*)(NiRenderer*, NiParticles*))(*(void***)renderer)[111])(renderer, this);
}

// A9B230
void NiParticles::CalculateConsistency(bool)
{
    m_spModelData.m_pObject->SetDataConsistency(static_cast<NiGeometryData::Consistency>(0));
}

// A9B250
NiObject* NiParticles::MakeClone(CloningProcess& process)
{
    auto* clone = new NiParticles;
    NiGeometry::CopyMemberData(clone, &process);
    return clone;
}

// A9B2A0: the mask is on the destination blend mode, not the source.
void NiParticles::OnVisible(NiCullingProcess& culler)
{
    auto* alpha = static_cast<NiAlphaProperty*>(m_PropertyState.m_aspProps[0]);
    if (alpha && (alpha->m_uFlags & 1) && (alpha->m_uFlags & 0x1e0))
        static_cast<NiParticlesData*>(m_spModelData.m_pObject)->SortParticles(culler.m_pkCamera);
    NiGeometry::OnVisible(culler);
}

// A9B2E0
void NiParticles::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiGeometry::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName));
}
'''


def particle_objects(text, path):
    if path == 'include/NiParticles.h':
        return edit(text, '    virtual void CalculateConsistency(bool bTool);', '''    static const NiRTTI ms_kRTTI;
    NiParticles* IsParticlesGeom() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void OnVisible(NiCullingProcess&) override;
    void RenderImmediate(NiRenderer*) override;
    void CalculateConsistency(bool) override;''')
    if path == 'include/NiParticlesData.h':
        return 'class NiCamera;\n' + edit(text, '    NiParticlesData();', '''    NiParticlesData();
    void SortParticles(const NiCamera*);
    void QuickSortParticles(int, int);''')
    if path == NI + 'nimainsdm.cpp':
        text = edit(text, 'void __cdecl NiParticles_CreateObject();', 'NiObject* __cdecl NiParticles_CreateObject();')
        for key in ('NiAutoNormalParticles', 'NiParticles', 'NiRotatingParticles'):
            text = edit(text, f'FUN_00a64900("{key}", NiParticles_CreateObject);',
                        f'NiStream::RegisterObjectLoader("{key}", NiParticles_CreateObject);')
        return text
    if path == 'src/generated/global_object_initializers_o2.cpp':
        return '#include "NiParticles.h"\n' + text + (
            '\nconst NiRTTI NiParticles::ms_kRTTI("NiParticles", &NiGeometry::ms_kRTTI);\n')
    if path == NI + 'nitristrips.cpp':
        return block(text, '// Allocates 0xc4 bytes, constructs a NiGeometry',
                     '// 00A71D30', '')
    if path == NI + 'niparticles.cpp':
        if re.findall(r'// @fnv 0x([0-9a-f]+)', text) != [
                '00a9b1b0', '00a9b230', '00a9b1c0', '00a9b1f0', '00a9b2e0', '00a9b250', '00a9b2a0']:
            raise ValueError('unexpected particles unit')
        return _PARTICLES
    if path == NI + 'niparticlesdata.cpp':
        text = block(text, 'struct ParticleViewFrame', 'extern MemoryManager g_memoryManager;\ninline void* operator new[]', '')
        text = block(text, 'struct ParticleViewData : NiParticlesData',
                     'void ParticleViewData::NiParticlesData_SortParticles(', '// 00A96910\n')
        text = edit(text, 'void ParticleViewData::NiParticlesData_SortParticles(ParticleViewFrame* apCamera)',
                    'void NiParticlesData::SortParticles(const NiCamera* apCamera)')
        for i, axis in enumerate('XYZ'):
            text = edit(text, f'apCamera->axis{axis}.y', f'apCamera->m_kWorld.m_Rotate.m_pEntry[{i}][0]')
        text = block(text, 'class RenderOrderSorter : public NiParticlesData',
                     'void RenderOrderSorter::NiParticlesData_QuickSortParticles(', '// 00A966C0\n')
        text = edit(text, 'void RenderOrderSorter::', 'void NiParticlesData::')
        return '#include "NiCamera.h"\n' + edit(text, 'NiParticlesData_QuickSortParticles(', 'QuickSortParticles(', 4)
    return text
