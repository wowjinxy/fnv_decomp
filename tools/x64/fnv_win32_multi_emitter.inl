#include "fnv_win32_master_particle.h"
#include "fnv_win32_particle_cloning.h"
#include "NiBinaryStream.h"
#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include <new>

static_assert(sizeof(BSPSysMultiTargetEmitterCtlr) == 0x64);
static_assert(offsetof(BSPSysMultiTargetEmitterCtlr, m_pkMaster) == 0x5c);
static_assert(offsetof(BSPSysMultiTargetEmitterCtlr, m_usMaxFullEmitters) == 0x60);

const NiRTTI BSPSysMultiTargetEmitterCtlr::ms_RTTI("BSPSysMultiTargetEmitterCtlr", &NiPSysEmitterCtlr::ms_RTTI);

// @fnv 0x00c5cea0
const NiRTTI* BSPSysMultiTargetEmitterCtlr::GetRTTI() const
{
    return &ms_RTTI;
}

// @fnv 0x00c5c400
BSPSysMultiTargetEmitterCtlr::BSPSysMultiTargetEmitterCtlr()
    : m_pkMaster(nullptr), m_usMaxFullEmitters(0)
{
}

// @fnv 0x00c5c3c0
BSPSysMultiTargetEmitterCtlr::BSPSysMultiTargetEmitterCtlr(
    const char* name, BSMasterParticleSystem* master, unsigned short limit)
    : NiPSysEmitterCtlr(name), m_pkMaster(master), m_usMaxFullEmitters(limit)
{
}

// @fnv 0x00c5c440
BSPSysMultiTargetEmitterCtlr::~BSPSysMultiTargetEmitterCtlr()
{
    m_pkMaster = nullptr;
}

// @fnv 0x00c5cbb0
NiObject* __cdecl BSPSysMultiTargetEmitterCtlr_CreateObject()
{
    void* p = NiMemObject::operator new(sizeof(BSPSysMultiTargetEmitterCtlr));
    return p ? ::new (p) BSPSysMultiTargetEmitterCtlr : nullptr;
}

// @fnv 0x00c5ca90
NiObject* BSPSysMultiTargetEmitterCtlr::MakeClone(CloningProcess& process)
{
    auto* copy = static_cast<BSPSysMultiTargetEmitterCtlr*>(BSPSysMultiTargetEmitterCtlr_CreateObject());
    CopyMemberData(copy, process);
    return copy;
}

// @fnv 0x00c5cb20
void BSPSysMultiTargetEmitterCtlr::CopyMemberData(BSPSysMultiTargetEmitterCtlr* copy, CloningProcess& process)
{
    NiPSysEmitterCtlr::CopyMemberData(copy, process);
    copy->m_usMaxFullEmitters = m_usMaxFullEmitters;
}

// @fnv 0x00c5cb50
void BSPSysMultiTargetEmitterCtlr::ProcessClone(CloningProcess& process)
{
    NiPSysEmitterCtlr::ProcessClone(process);
    NiObject* mapped = nullptr;
    process.m_pCloneMap->GetAt(this, mapped);
    auto* copy = static_cast<BSPSysMultiTargetEmitterCtlr*>(mapped);
    // PC reuses the output slot: a miss leaves it unchanged.
    process.m_pCloneMap->GetAt(m_pkMaster, mapped);
    copy->m_pkMaster = reinterpret_cast<BSMasterParticleSystem*>(mapped);
}

// @fnv 0x00c5cc30
void BSPSysMultiTargetEmitterCtlr::LoadBinary(NiStream& stream)
{
    NiPSysEmitterCtlr::LoadBinary(stream);
    auto* in = stream.m_pkIstr;
    unsigned width = 2;
    in->m_uiAbsoluteCurrentPos += in->m_pfnRead(in, &m_usMaxFullEmitters, 2, &width, 1);
    if (!m_usMaxFullEmitters)
        m_usMaxFullEmitters = 1;
    m_pkMaster = static_cast<BSMasterParticleSystem*>(stream.DeserializeObject());
}

// @fnv 0x00c5cc90
void BSPSysMultiTargetEmitterCtlr::LinkObject(NiStream& stream)
{
    NiPSysEmitterCtlr::LinkObject(stream);
}

// @fnv 0x00c5ccb0
bool BSPSysMultiTargetEmitterCtlr::RegisterStreamables(NiStream& stream)
{
    return NiPSysEmitterCtlr::RegisterStreamables(stream);
}

// @fnv 0x00c5cce0
void BSPSysMultiTargetEmitterCtlr::SaveBinary(NiStream& stream)
{
    NiPSysEmitterCtlr::SaveBinary(stream);
    auto* out = stream.m_pkOstr;
    unsigned width = 2;
    out->m_uiAbsoluteCurrentPos += out->m_pfnWrite(out, &m_usMaxFullEmitters, 2, &width, 1);
    stream.SaveLinkID(m_pkMaster);
}

// @fnv 0x00c5cd20
bool BSPSysMultiTargetEmitterCtlr::IsEqual(NiObject* object) const
{
    if (!NiPSysEmitterCtlr::IsEqual(object))
        return false;
    auto* other = static_cast<BSPSysMultiTargetEmitterCtlr*>(object);
    return m_pkMaster == other->m_pkMaster && m_usMaxFullEmitters == other->m_usMaxFullEmitters;
}

// @fnv 0x00c5cd80
void BSPSysMultiTargetEmitterCtlr::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiPSysEmitterCtlr::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d5a0("Master Particle System", m_pkMaster));
    AppendViewerString(*strings, NiGetViewerString_00a7d490("Max Full Emitters", m_usMaxFullEmitters));
}

// @fnv 0x00c5ce40
NiAVObject* BSMasterParticleSystem::NextEmitter()
{
    auto* cell = cursor;
    cursor = cell->m_pkNext;
    auto* object = cell->m_element.m_pObject;
    if (!cursor)
        cursor = emitters.m_pkHead;
    return object;
}
