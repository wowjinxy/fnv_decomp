"""Native Win32 NiUVController: construct a typed object, not a retail table view."""
from x86_controller_targets import ANIM
from x86_doors import block, edit

UV = ANIM + 'niuvcontroller.cpp'

LIFETIME = '''#include "NiRTTI.h"
#include "NiViewerStrings.h"
#include "fnv_native_stream_bytes.h"
#include <cfloat>
#include <cstddef>

static_assert(offsetof(NiUVController, m_uiLastUOffsetIdx) == 0x34);
static_assert(offsetof(NiUVController, m_uiLastUTilingIdx) == 0x38);
static_assert(offsetof(NiUVController, m_uiLastVOffsetIdx) == 0x3c);
static_assert(offsetof(NiUVController, m_uiLastVTilingIdx) == 0x40);
static_assert(offsetof(NiUVController, m_usTextureSet) == 0x44);
static_assert(offsetof(NiUVController, m_spUVData) == 0x48);
static_assert(offsetof(NiUVController, m_bChanged) == 0x4c);

// 00FB4EE0: 011F3F18 derives directly from NiTimeController (011F49E4).
extern NiRTTI DAT_011f49e4;
const NiRTTI NiUVController::ms_kRTTI("NiUVController", &DAT_011f49e4);
const NiRTTI* NiUVController::GetRTTI() const { return &ms_kRTTI; }

// Inlined in both 00A45F50 and 00A460C0.
NiUVController::NiUVController()
    : m_uiLastUOffsetIdx(0), m_uiLastUTilingIdx(0), m_uiLastVOffsetIdx(0),
      m_uiLastVTilingIdx(0), m_usTextureSet(0), m_spUVData(), m_bChanged(false)
{
}

NiObject* __cdecl NiUVController_CreateObject() throw()
{
    void* storage = NiMemObject::operator new(sizeof(NiUVController));
    return storage ? new (storage) NiUVController : nullptr;
}

// 00A45B60: release while the pointer is still installed, then clear it
// before the implicit smart pointer and time controller destructors.
NiUVController::~NiUVController()
{
    m_spUVData = static_cast<NiUVData*>(nullptr);
}

'''

METHODS = '''// 00A46020 / 00A45910. Reading a link does not reset the key cursors.
void NiUVController::LoadBinary(NiStream& stream)
{
    NiTimeController::LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_usTextureSet);
    stream.ReadLinkID();
}

void NiUVController::LinkObject(NiStream& stream)
{
    NiTimeController::LinkObject(stream);
    m_spUVData = static_cast<NiUVData*>(stream.GetLoadedObject());
}

// 00A45970: the parent gates registration, the child's result is ignored.
bool NiUVController::RegisterStreamables(NiStream& stream)
{
    if (!NiTimeController::RegisterStreamables(stream))
        return false;
    if (auto* data = m_spUVData.m_pObject)
        data->RegisterStreamables(stream);
    return true;
}

// 00A46070: a null link still occupies its stream position.
void NiUVController::SaveBinary(NiStream& stream)
{
    NiTimeController::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_usTextureSet);
    stream.SaveLinkID(m_spUVData.m_pObject);
}

// 00A459A0
bool NiUVController::IsEqual(NiObject* object) const
{
    if (!NiTimeController::IsEqual(object))
        return false;
    auto* other = static_cast<NiUVController*>(object);
    if (m_usTextureSet != other->m_usTextureSet)
        return false;
    auto* left = m_spUVData.m_pObject;
    auto* right = other->m_spUVData.m_pObject;
    return left && right ? left->IsEqual(right) : left == right;
}

void __fastcall GetTimeControllerViewerStrings(NiTimeController*, int, NiViewerStringsArray*);
void NiUVController::GetViewerStrings(NiViewerStringsArray* strings)
{
    GetTimeControllerViewerStrings(this, 0, strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName));
}

// 00A460C0: only the non-null case recomputes the time range and resets
// the cursors via 00A45FA0. Neither path copies the changed byte.
void __fastcall CopyTimeControllerMembers(NiTimeController*, int, NiTimeController*, CloningProcess&);
NiObject* NiUVController::MakeClone(CloningProcess& process)
{
    auto* dest = static_cast<NiUVController*>(NiUVController_CreateObject());
    CopyTimeControllerMembers(this, 0, dest, process);
    dest->m_uiLastUOffsetIdx = m_uiLastUOffsetIdx;
    dest->m_uiLastVOffsetIdx = m_uiLastVOffsetIdx;
    dest->m_uiLastUTilingIdx = m_uiLastUTilingIdx;
    dest->m_uiLastVTilingIdx = m_uiLastVTilingIdx;
    dest->m_usTextureSet = m_usTextureSet;
    if (m_spUVData.m_pObject)
        dest->AssignRefObj(m_spUVData.m_pObject);
    return dest;
}

// 00A45CF0
void NiUVController::Update(NiUpdateData& update)
{
    if (!DontDoUpdate(update.fTime))
        m_bChanged = true;
}

// 00A45B40 resets the data even if the target itself does not change.
void NiUVController::SetTarget(NiObjectNET* target)
{
    auto* data = m_spUVData.m_pObject;
    data->m_fLastUOffset = data->m_fLastVOffset = 0.0f;
    data->m_fLastUTiling = data->m_fLastVTiling = 1.0f;
    NiTimeController::SetTarget(target);
}

void NiUVController::OnPreDisplay()
{
    UpdateUVTransform();
}

'''


def uv_controller(text, path):
    if path == 'include/NiUVController.h':
        text = edit(text, '    virtual ~NiUVController();',
                    '    static const NiRTTI ms_kRTTI;\n    NiUVController();\n    ~NiUVController() override;')
        text = block(text, '    void LinkUVData(NiStream& stream);',
                     '    int __thiscall GetDataFromMember(int*', '')
        text = edit(text, '    void ResetRefObject();\n', '')
        return block(text, '    int __thiscall ProcessAndReturnValue_00a45b60();',
                     '    unsigned int m_uiLastUOffsetIdx;', '\n')
    if path != UV:
        return text
    text = block(text, 'extern int g_011f3f18;', '// @fnv 0x00a459f0', LIFETIME)
    text = block(text, 'void __cdecl _delete(void* p, unsigned int flags);',
                 'void __thiscall NiUVController::AssignRefObj(', METHODS)
    text = block(text, '    if (m_spUVData.m_pObject != apRefObj)', '    m_uiLastUOffsetIdx = 0;',
                 '    m_spUVData = apRefObj;\n')
    text = block(text, 'void NiUVController::LinkUVData(void* stream)',
                 'void __thiscall NiUVController::ResetKeyTimeExtrema()', '')
    text = edit(text, 'm_fLoKeyTime = DAT_01016970;', 'm_fLoKeyTime = FLT_MAX;')
    text = edit(text, 'm_fHiKeyTime = DAT_01015f5c;', 'm_fHiKeyTime = -FLT_MAX;')
    for track in ('UOffset', 'VOffset', 'UTiling', 'VTiling'):
        for owner in ('m_spUVData.m_pObject', 'pkUV'):
            value = f'{owner}->m_fLast{track}'
            text = edit(text, f'(*(float*)&{value})', value)
    return ('#define FNV_X86_POINTER_DEFAULT\n#define FNV_X86_POINTER_DTOR\n'
            '#define FNV_X86_POINTER_ASSIGN\n' + text)
