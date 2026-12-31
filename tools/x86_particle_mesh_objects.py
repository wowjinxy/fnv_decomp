"""PC particle meshes: scene container updates, visibility and loader ownership."""
import re

from x86_doors import block, edit
from x86_scene_state import NI, TEARDOWN


_MESHES = '''#include "NiParticleMeshes.h"
#include "NiParticleMeshesData.h"
#include "NiNode.h"
#include "NiUpdateData.h"
#include "NiViewerStrings.h"
#include "NiRTTI.h"
#include <cmath>

static_assert(sizeof(NiParticleMeshes) == 0xcc);
static_assert(offsetof(NiParticleMeshes, m_fLastTime) == 0xc4);
static_assert(offsetof(NiParticleMeshes, m_bUpdate) == 0xc8);
static_assert(offsetof(NiParticleMeshesData, m_spParticleMeshes) == 0x70);
static_assert(offsetof(NiParticleMeshesData, m_bNeedsPropertyEffectUpdate) == 0x74);
static_assert(offsetof(NiUpdateData, pad1) == 4);

// A98E70 and A98F00 call NiParticles (A9B120); time is first written by an update.
NiParticleMeshes::NiParticleMeshes() : m_bUpdate(1) {}
NiParticleMeshes::~NiParticleMeshes() = default;

NiObject* __cdecl NiParticleMeshes_CreateObject()
{
    return new NiParticleMeshes;
}

const NiRTTI* NiParticleMeshes::GetRTTI() const
{
    return &ms_kRTTI;
}

NiObject* NiParticleMeshes::MakeClone(CloningProcess& process)
{
    auto* clone = new NiParticleMeshes;
    NiGeometry::CopyMemberData(clone, &process);
    return clone;
}

// A990C0 reads 011F5F64 again, not the derived descriptor at 011F5F14.
void NiParticleMeshes::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiParticles::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(NiParticles::ms_kRTTI.m_pcName));
}

static NiParticleMeshesData* MeshData(NiParticleMeshes& object)
{
    return static_cast<NiParticleMeshesData*>(object.m_spModelData.m_pObject);
}

void NiParticleMeshes::SetSelectiveUpdateFlags(bool& selective, bool, bool& rigid)
{
    NiGeometry::SetSelectiveUpdateFlags(selective, true, rigid);
    auto* node = MeshData(*this)->m_spParticleMeshes.m_pObject;
    node->SetSelectiveUpdateFlags(selective, true, rigid);
    rigid = false;
    node->m_uFlags &= ~0x10u;
}

// A98E30 is the only downward path that copies the controller-update byte.
void NiParticleMeshes::UpdateDownwardPass(NiUpdateData& data, unsigned int flags)
{
    m_fLastTime = data.fTime;
    m_bUpdate = data.pad1;
    NiAVObject::UpdateDownwardPass(data, flags);
}

// Both PC slots 42 and 43 point at A98E50.
void NiParticleMeshes::UpdateSelectedDownwardPass(NiUpdateData& data, unsigned int flags)
{
    m_fLastTime = data.fTime;
    NiAVObject::UpdateSelectedDownwardPass(data, flags);
}

void NiParticleMeshes::UpdateRigidDownwardPass(NiUpdateData& data, unsigned int flags)
{
    NiParticleMeshes::UpdateSelectedDownwardPass(data, flags);
}

void NiParticleMeshes::UpdatePropertiesDownwardPass(NiPropertyState* parent)
{
    NiGeometry::UpdatePropertiesDownwardPass(parent);
    MeshData(*this)->m_spParticleMeshes.m_pObject->UpdatePropertiesDownwardPass(&m_PropertyState);
}

// A98F60: snapshot the node before updating the mesh data.
void NiParticleMeshes::UpdateWorldData(NiUpdateData& data)
{
    NiAVObject::UpdateWorldData(data);
    auto* model = MeshData(*this);
    auto* node = model->m_spParticleMeshes.m_pObject;
    model->UpdateParticleMeshes();
    node->m_kLocal.m_Rotate = m_kWorld.m_Rotate;
    node->m_kLocal.m_Translate = m_kWorld.m_Translate;
    node->m_kLocal.m_fScale = std::fabs(m_kWorld.m_fScale);
    node->UpdateDownwardPass(data, 0);
    if (model->m_bNeedsPropertyEffectUpdate)
    {
        UpdateProperties();
        // The next call in this PC build (A29680) immediately returns.
        model->m_bNeedsPropertyEffectUpdate = false;
    }
}

void NiParticleMeshes::OnVisible(NiCullingProcess& culler)
{
    MeshData(*this)->m_spParticleMeshes.m_pObject->OnVisible(culler);
}

void NiParticleMeshes::PurgeRendererData(NiRenderer* renderer)
{
    NiGeometry::PurgeRendererData(renderer);
    auto* data = MeshData(*this);
    if (data && data->m_spParticleMeshes.m_pObject)
        data->m_spParticleMeshes.m_pObject->PurgeRendererData(renderer);
}
'''


def particle_mesh_objects(text, path):
    if path == 'include/NiParticleMeshes.h':
        text = block(text, '    void Init();', '    float m_fLastTime;', '    static const NiRTTI ms_kRTTI;\n\n')
        text = edit(text, '    virtual void RenderImmediate(NiRenderer* renderer);',
                    '    void OnVisible(NiCullingProcess& culler) override;')
        text = edit(text, '    bool m_bUpdate;', '    unsigned char m_bUpdate;')
        return edit(text, '\n    static const void* vftable;\n', '')
    if path == NI + 'nimainsdm.cpp':
        text = edit(text, 'void __cdecl NiParticleMeshes_CreateObject();',
                    'NiObject* __cdecl NiParticleMeshes_CreateObject();')
        return edit(text, 'FUN_00a64900("NiParticleMeshes", NiParticleMeshes_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiParticleMeshes", NiParticleMeshes_CreateObject);')
    if path == 'src/generated/global_object_initializers_o2.cpp':
        return '#include "NiParticleMeshes.h"\n' + text + (
            '\nconst NiRTTI NiParticleMeshes::ms_kRTTI("NiParticleMeshes", &NiParticles::ms_kRTTI);\n')
    if path == TEARDOWN:
        return block(text, 'extern const void* DAT_010a0a6c;',
                     'void __cdecl NiFree(void*);\nvoid* __cdecl NiMalloc(unsigned int);\nstruct FUN_00a99800_shell', '')
    if path in ('src/staging/blk_00a80000_o2_ehsc_noehsc_variant.cpp',
                'src/staging/blk_00a80000_o2_noehsc_variant.cpp'):
        text = edit(text, 'extern const void* DAT_010a0a6c;\n', '')
        return edit(text, 'NiParticleMeshes* __cdecl NiParticleMeshes_CreateObject();',
                    'NiObject* __cdecl NiParticleMeshes_CreateObject();')
    if path == 'src/gamebryo2.2/corelibs/niparticle/nimeshparticlesystem.cpp':
        # C1B5C0 builds a sibling class, not a NiParticleMeshes.
        return '#include <new>\n' + edit(text, '    reinterpret_cast<NiParticleMeshes*>(this)->Init();',
                                         '    ::new (static_cast<NiParticles*>(this)) NiParticles;')
    if path == NI + 'niparticlemeshes.cpp':
        if re.findall(r'// @fnv 0x([0-9a-f]+)', text) != [
                '00a9b120', '00a98ec0', '00a98ed0', '00a99090', '00a990c0', '00a99000',
                '00a99040', '00a98e30', '00a98e50', '00a99070', '00a98f00', '00a98f60']:
            raise ValueError('unexpected particle mesh unit')
        return _MESHES
    return text
