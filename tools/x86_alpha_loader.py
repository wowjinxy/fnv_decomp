"""Native Win32 alpha controller and the material type shared by its target checks."""
from x86_doors import block, edit
from x86_float_slots import ALPHA, ANIM

MAIN = 'src/gamebryo2.2/corelibs/nimain/'
DECL = '''    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void Update(NiUpdateData&) override;
    bool TargetIsRequired(NiObjectNET*) const override;
    void UpdateFloatValue(float*) override;'''

IMPLEMENTATION = '''#define FNV_X86_POINTER_ASSIGN
#include "NiAlphaController.h"
#include "NiMaterialProperty.h"
#include "NiFloatInterpolator.h"
#include "NiViewerStrings.h"
#include "NiStream.h"
#include "NiUpdateData.h"
#include "fnv_win32_light_controller_types.h"
#include <cstddef>
#include <new>

static_assert(sizeof(NiAlphaController) == 0x38);
static_assert(offsetof(NiMaterialProperty, m_fAlpha) == 0x3c);
static_assert(offsetof(NiMaterialProperty, m_uiRevID) == 0x44);
static_assert(offsetof(NiStream, m_uiNifFileVersion) == 0xd8);

// 00FB54A0: 011F4084 -> 011F4220.
const NiRTTI NiAlphaController::ms_RTTI("NiAlphaController", &FnvControllerTypes::Float);
const NiRTTI* NiAlphaController::GetRTTI() const
{
    return &ms_RTTI;
}

// 00A56B30: construct the concrete type. Its inherited smart pointer
// releases the interpolator before the time controller is destroyed.
NiObject* __cdecl NiAlphaController_CreateObject()
{
    void* p = NiMemObject::operator new(sizeof(NiAlphaController));
    return p ? ::new (p) NiAlphaController : nullptr;
}

// 00A56AE0 calls the 00A57620 copy thunk even on the null path.
NiObject* NiAlphaController::MakeClone(CloningProcess& process)
{
    auto* clone = static_cast<NiAlphaController*>(NiAlphaController_CreateObject());
    NiFloatInterpController::CopyMemberData(clone, &process);
    return clone;
}

// 00A44D20 / 00A42D00, shared with the frustum FOV controller.
void NiAlphaController::LoadBinary(NiStream& stream)
{
    NiFloatInterpController::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0a010068)
        stream.ReadLinkID();
}

void NiAlphaController::LinkObject(NiStream& stream)
{
    NiFloatInterpController::LinkObject(stream);
    if (stream.m_uiNifFileVersion < 0x0a010068)
    {
        auto* data = static_cast<NiFloatData*>(stream.GetLoadedObject());
        m_spInterpolator = new NiFloatInterpolator(data);
        m_spInterpolator.m_pObject->Collapse();
    }
}

// 00A56B60
void NiAlphaController::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiFloatInterpController::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_RTTI.m_pcName));
}

// 00BC3050: slot 58 checks the supplied candidate and its ancestors.
bool NiAlphaController::TargetIsRequired(NiObjectNET* candidate) const
{
    for (auto* type = candidate ? candidate->GetRTTI() : nullptr; type; type = type->m_pkBaseRTTI)
        if (type == &NiMaterialProperty::ms_RTTI)
            return true;
    return false;
}

// 00A569F0: slot 59 reads the current pose into the output argument.
void NiAlphaController::UpdateFloatValue(float* value)
{
    *value = static_cast<NiMaterialProperty*>(m_pkTarget)->m_fAlpha;
}

// 00A56A00: every successful sample advances the revision, even on a tie.
void NiAlphaController::Update(NiUpdateData& update)
{
    if (m_uiObjectFlags & 0x20)
        m_fScaledTime = NiInterpController_INVALID_TIME;
    else if (DontDoUpdate(update.fTime) &&
             (!m_spInterpolator.m_pObject || !m_spInterpolator.m_pObject->AlwaysUpdate()))
        return;

    float value;
    if (m_spInterpolator.m_pObject &&
        m_spInterpolator.m_pObject->UpdateFloat(m_fScaledTime, m_pkTarget, value))
    {
        auto* material = static_cast<NiMaterialProperty*>(m_pkTarget);
        ++material->m_uiRevID;
        material->m_fAlpha = value;
    }
}
'''


def alpha_loader(text, path):
    if path == 'include/NiAlphaController.h':
        return edit(text, '    void CopyMemberData(NiAlphaController* clone, CloningProcess& process);', DECL)
    if path == ALPHA:
        # The nine original entries include the inherited copy thunk and
        # deleting destructor. Do not silently discard new matching entries.
        addresses = [line.split()[2] for line in text.splitlines() if line.startswith('// @fnv ')]
        if addresses != ['0x00a57620', '0x00a569f0', '0x00a56a80', '0x00a56b30', '0x00bc3050',
                         '0x00a56b60', '0x00a56ae0', '0x00a56a00', '0x00a56a90']:
            raise ValueError('Review alpha controller ownership')
        sentinel, = (s for s in text.splitlines() if s.startswith('extern const float NiInterpController_INVALID_TIME ='))
        return sentinel + '\n' + IMPLEMENTATION
    if path == ANIM + 'nianimationsdm.cpp':
        text = edit(text, 'void CreateFloatInterpController();', 'NiObject* __cdecl NiAlphaController_CreateObject();')
        text = edit(text, 'FUN_00a64900(s_sz00, CreateFloatInterpController);',
                    'NiStream::RegisterObjectLoader(s_sz00, NiAlphaController_CreateObject);')
        return edit(text, 'NiStream_UnregisterLoader(s_sz00);', 'NiStream::UnregisterObjectLoader(s_sz00);')
    if path == 'include/NiMaterialProperty.h':
        return edit(text, '    NiMaterialProperty();', '''    NiMaterialProperty();
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }''')
    if path == MAIN + 'niloddata.cpp':
        return text + '''
#include "NiMaterialProperty.h"
// 00FB5BD0: 011F4A5C -> 011F4420, shared with the shader casts.
const NiRTTI NiMaterialProperty::ms_RTTI("NiMaterialProperty", &NiProperty::ms_RTTI);
'''
    if path == MAIN + 'nimaterialproperty.cpp':
        text = block(text, 'extern NiRTTI NiMaterialProperty_ms_RTTI;', 'char* __cdecl NiViewerStrings_', '')
        return edit(text, 'NiMaterialProperty_ms_RTTI.m_pcName', 'NiMaterialProperty::ms_RTTI.m_pcName')
    if path == 'src/bsshader/lighting30shaderproperty.cpp':
        return block(text, 'struct GlobalObjectO2_00a7b610', 'void* __fastcall NiMaterialProperty_ctor(void*);', '')
    if path == 'src/bsshader/shadowscenelight.cpp':
        # 00B9FBA0 passes null data to 00A74480, not the legacy integer overload.
        return edit(text, 'new NiTriShape(0)', 'new NiTriShape(nullptr)')
    if path == 'src/bsshader/shadowscenenode_od_variant_ctxr_variant.cpp':
        text = '#include "NiAVObject.h"\n#include "NiMaterialProperty.h"\n' + text
        text = edit(text, '    unsigned FUN_00a59d30(unsigned);\n', '')
        text = edit(text, 'UpdateObject* NiObject_DynamicCast(void*, unsigned);\n', '')
        text = block(text, 'extern unsigned NiMaterialProperty_ms_RTTI;', 'extern char DAT_0104a7bc;', '')
        text = edit(text, '    unsigned count;', '    NiProperty* material;')
        text = edit(text, 'count = root->FUN_00a59d30(2);',
                    'material = reinterpret_cast<NiAVObject*>(root)->GetProperty(NiProperty::MATERIAL);', 2)
        return edit(text, 'key = NiObject_DynamicCast(&NiMaterialProperty_ms_RTTI, count);',
                    'key = material ? reinterpret_cast<UpdateObject*>(material->DynamicCast('
                    '&NiMaterialProperty::ms_RTTI)) : nullptr;', 2)
    return text
