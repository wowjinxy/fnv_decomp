"""Win32 light interpolation: controller type chains and channel storage."""
from x86_doors import block, edit

ANIM = 'src/gamebryo2.2/corelibs/nianimation/'
HEADER = '#include "fnv_win32_light_controller_types.h"\n'
VIEW = '#include "NiViewerStrings.h"\n'


# 01098CCC matches the float base at slots 19-23 via forwarding thunks,
# not the old-file data upgrade used by alpha and FOV controllers.
DIMMER = '''#include "fnv_win32_light_controller_types.h"
#include "fnv_win32_light_types.h"
#include "NiLightDimmerController.h"
#include "NiLight.h"
#include "NiViewerStrings.h"
#include "NiInterpolator.h"
#include "NiUpdateData.h"
#include <cstddef>
#include <new>

static_assert(sizeof(NiLightDimmerController) == 0x38);
static_assert(offsetof(NiLight, revID) == 0xa8);
static_assert(offsetof(NiLight, m_fDimmer) == 0xc4);
extern const float NiInterpController_INVALID_TIME;

// 00A4CF90, 00A4D0D0 and 00A4D080.
const NiRTTI* NiLightDimmerController::GetRTTI() const
{
    return &FnvControllerTypes::Dimmer;
}

NiObject* __cdecl NiLightDimmerController_CreateObject()
{
    void* p = NiMemObject::operator new(sizeof(NiLightDimmerController));
    return p ? ::new (p) NiLightDimmerController : nullptr;
}

NiObject* NiLightDimmerController::MakeClone(CloningProcess& process)
{
    auto* clone = static_cast<NiLightDimmerController*>(NiLightDimmerController_CreateObject());
    NiFloatInterpController::CopyMemberData(clone, &process);
    return clone;
}

// 00A4D100
void NiLightDimmerController::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiFloatInterpController::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(FnvControllerTypes::Dimmer.m_pcName));
}

// 00A4D210
bool NiLightDimmerController::TargetIsRequired(NiObjectNET* candidate) const
{
    for (auto* type = candidate ? candidate->GetRTTI() : nullptr; type; type = type->m_pkBaseRTTI)
        if (type == &FnvLightTypes::Light)
            return true;
    return false;
}

// 00A4CF70: without a target the caller's value is left alone.
void NiLightDimmerController::UpdateFloatValue(float* value)
{
    if (m_pkTarget)
        *value = static_cast<NiLight*>(m_pkTarget)->m_fDimmer;
}

// 00A4CFA0 re-reads the target after sampling and checks it before 00653290.
void NiLightDimmerController::Update(NiUpdateData& update)
{
    if (m_uiObjectFlags & 0x20)
        m_fScaledTime = NiInterpController_INVALID_TIME;
    else if (DontDoUpdate(update.fTime) &&
             (!m_spInterpolator.m_pObject || !m_spInterpolator.m_pObject->AlwaysUpdate()))
        return;

    float value;
    if (m_spInterpolator.m_pObject &&
        m_spInterpolator.m_pObject->UpdateFloat(m_fScaledTime, m_pkTarget, value) && m_pkTarget)
    {
        auto* light = static_cast<NiLight*>(m_pkTarget->DynamicCast(&FnvLightTypes::Light));
        ++light->revID;
        light->m_fDimmer = value;
    }
}
'''


def light_controllers(text, path):
    if path == 'src/fallout_shared/animation.cpp':
        text = edit(text, 'extern NiRTTI DAT_011f3714;', '')
        text = block(text, 'struct S_00499160_Mgr\n', 'struct S_00499160_Seq\n', '')
        text = edit(text, 'S_00499160_Mgr* m = (S_00499160_Mgr*)NiObject_DynamicCast(&DAT_011f3714, (NiObject*)c);',
                    'auto* m = static_cast<NiSingleInterpController*>(c->DynamicCast(&FnvControllerTypes::Single));')
        return HEADER + '#include "NiSingleInterpController.h"\n' + edit(
            text, 'm->vfn_c8(0, 0);', 'm->SetInterpolator(nullptr, 0);')
    if path == 'src/fallout_shared/bgscamerashot.cpp':
        text = edit(text, 'extern int DAT_011f3714;', '')
        text = edit(text, '    void* NiObjectNET_GetController(void*);', '')
        return HEADER + '#include "NiNode.h"\n' + edit(
            text, '((NodePtrObj*)&spCameraNode)->Modelloader_GetReferencedThis()->NiObjectNET_GetController(&DAT_011f3714)',
            'spCameraNode.m_pObject->GetController(&FnvControllerTypes::Single)')
    if path == 'include/NiLightColorController.h':
        text = edit(text, 'size 0x3c (here 0x38)', 'size 0x3c')
        return edit(text, 'public:\n};', '''public:
    bool IsEqual(NiObject* object) const override;
    void LoadBinary(NiStream& stream) override;
    void SaveBinary(NiStream& stream) override;
    bool RegisterStreamables(NiStream& stream) override;
    unsigned short m_usLightFlags;
};
'''
                    'static_assert(sizeof(NiLightColorController) == 0x3c);\n'
                    'static_assert(offsetof(NiLightColorController, m_usLightFlags) == 0x38);')
    if path == ANIM + 'niinterpcontroller.cpp':
        text = edit(text, 'extern const char* g_011f36bc_arg1;', '')
        return '#include "fnv_win32_light_controller_types.inl"\n' + edit(
            text, 'Title(g_011f36bc_arg1)', 'Title(FnvControllerTypes::Interp.m_pcName)')
    if path == ANIM + 'nisingleinterpcontroller.cpp':
        text = edit(text, 'extern const char* const g_011f36ec_arg1;', '')
        text = edit(text, 'extern char const* const g_011f36ec_arg1;', '')
        text = edit(text, 'extern const char* const g_011f36bc_arg1;', '')
        text = edit(text, 'reinterpret_cast<const NiRTTI*>(&g_011f36ec_arg1)', '&FnvControllerTypes::Single')
        text = edit(text, 'reinterpret_cast<const NiRTTI*>(&g_011f36bc_arg1)', '&FnvControllerTypes::Interp')
        return HEADER + VIEW + edit(text, '_FUN_00a7d330(g_011f36ec_arg1)',
                                    'NiViewerStrings_NiGetViewerString_Title(FnvControllerTypes::Single.m_pcName)')
    if path == ANIM + 'nicontrollersequence.cpp':
        text = edit(text, 'extern int DAT_011f36b4;', '')
        text = block(text, 'struct FUN_00a34480_obj\n', '// The shared AddFromOld', '')
        text = block(text, '    FUN_00a34480_obj* pNode', '    unsigned short flags = (unsigned short)((unsigned short)sequence->', '''    if (!a1 || !controller)
        return false;
    auto* pNode = static_cast<NiInterpController*>(
        reinterpret_cast<NiObject*>(controller)->DynamicCast(&FnvControllerTypes::Interp));
    if (!pNode)
        return false;
''')
        text = edit(text, 'pNode->m_word08', 'pNode->m_uiObjectFlags', 4)
        text = edit(text, 'pNode->m_f0c', 'pNode->m_fFrequency')
        return HEADER + '#include "NiInterpController.h"\n' + edit(
            text, 'AssignControllers(a1, (NiInterpController*)pNode)', 'AssignControllers(a1, pNode)')
    if path == ANIM + 'niviscontroller.cpp':
        text = edit(text, 'extern const char* const g_011f3ec8_arg1;', '')
        text = edit(text, 'const char* __cdecl NiFloatInterpController_GetRTTI()', 'const NiRTTI* __cdecl NiFloatInterpController_GetRTTI()')
        return HEADER + edit(text, 'return (const char*)&g_011f3ec8_arg1;', 'return &FnvControllerTypes::Float;')
    if path == ANIM + 'nifloatinterpcontroller.cpp':
        text = edit(text, 'extern "C" const char* const g_011f3ec8_arg1;', '')
        text = edit(text, 'extern "C" char* __cdecl NiViewerStrings_NiGetViewerString_Title(const char*);', '')
        return HEADER + VIEW + edit(text, 'Title(g_011f3ec8_arg1)', 'Title(FnvControllerTypes::Float.m_pcName)')
    if path == ANIM + 'nipoint3interpcontroller.cpp':
        text = edit(text, 'extern const char* const g_011f3f88_arg1;', '', 2)
        text = edit(text, 'const char* const* NiPoint3InterpController_GetRTTI()', 'const NiRTTI* NiPoint3InterpController_GetRTTI()')
        text = edit(text, 'return &g_011f3f88_arg1;', 'return &FnvControllerTypes::Point3;')
        text = edit(text, 'ActorCombatGroup* __cdecl NiViewerStrings_NiGetViewerString_Title(const char* s);', '')
        return HEADER + VIEW + edit(text, 'NiViewerStrings_NiGetViewerString_Title(g_011f3f88_arg1)',
                                    'reinterpret_cast<ActorCombatGroup*>(NiViewerStrings_NiGetViewerString_Title(FnvControllerTypes::Point3.m_pcName))')
    if path == 'include/NiLightDimmerController.h':
        return edit(text, '    void GetLightDimmer(float& fValue);', '''    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    void Update(NiUpdateData&) override;
    bool TargetIsRequired(NiObjectNET*) const override;
    void UpdateFloatValue(float*) override;''')
    if path == ANIM + 'nilightdimmercontroller.cpp':
        addresses = [line.split()[2] for line in text.splitlines() if line.startswith('// @fnv ')]
        if addresses != ['0x00a4cf50', '0x00a4cf70', '0x00a4cf90', '0x00a4d0d0', '0x00a4d100',
                         '0x00a4d080', '0x00a4cfa0', '0x00a4cf40', '0x00a4d030']:
            raise ValueError('Review light dimmer method ownership')
        return DIMMER
    if path == ANIM + 'nianimationsdm.cpp':
        text = edit(text, 'void NiLightDimmerController_CreateObject();',
                    'NiObject* __cdecl NiLightDimmerController_CreateObject();')
        text = edit(text, 'FUN_00a64900(s_sz38, NiLightDimmerController_CreateObject);',
                    'NiStream::RegisterObjectLoader(s_sz38, NiLightDimmerController_CreateObject);')
        return edit(text, 'NiStream_UnregisterLoader(s_sz38);', 'NiStream::UnregisterObjectLoader(s_sz38);')
    if path == ANIM + 'nilightcolorcontroller.cpp':
        text = block(text, 'struct GlobalObjectO2_00a7b610;', 'extern int DAT_01098dd4;',
                     'const NiRTTI* __cdecl NiLightColorController_GetRTTI()\n{\n    return &FnvControllerTypes::Color;\n}\n\n')
        text = edit(text, 'char* __cdecl NiViewerStrings_NiGetViewerString_Title(GlobalObjectO2_00a7b610*);', '')
        text = edit(text, '*(GlobalObjectO2_00a7b610**)&g_011f3fa8', 'FnvControllerTypes::Color.m_pcName')
        text = block(text, '// The shared declarations keep the stream internals', '__forceinline NiColor::NiColor()', '')
        text = block(text, '__forceinline unsigned int NiStream::version()', 'void __cdecl FUN_00a6d290();', '')
        text = edit(text, 'void __cdecl FUN_00a57c70();\nvoid __cdecl ReadLinkID();', '')
        text = edit(text, 'stream->version()', 'stream->m_uiNifFileVersion')
        text = block(text, 'extern "C" bool __stdcall FUN_00a57780(void*);', '// @fnv 0x00a4d1b0', '''// @fnv 0x00a461c0
bool NiLightColorController::RegisterStreamables(NiStream& stream)
{
    return NiSingleInterpController::RegisterStreamables(stream);
}

''')
        text = block(text, 'bool __stdcall FUN_00a57c10(void*);', '// @fnv 0x00a4d210', '''// @fnv 0x00a4d1d0
bool NiLightColorController::IsEqual(NiObject* object) const
{
    if (!NiSingleInterpController::IsEqual(object))
        return false;
    const auto* other = static_cast<const NiLightColorController*>(object);
    return ((other->m_usLightFlags ^ m_usLightFlags) & 1) == 0;
}

''')
        text = edit(text, 'unsigned char flag = *(unsigned char*)((char*)self + 0x38);',
                    'const auto flag = self->m_usLightFlags;')
        text = edit(text, '*(short*)((char*)p + 0x38)', 'pController->m_usLightFlags')
        text = edit(text, 'LightColorFlags((NiLightColorController*)this)', 'static_cast<NiLightColorController*>(this)->m_usLightFlags')
        text = edit(text, 'LightColorFlags(pkObject)', 'pkObject->m_usLightFlags', 2)
        text = block(text, 'void __fastcall WriteToStream(NiLightColorController*',
                     'void* __cdecl Object_DispatchCommandFour(unsigned int);', '''void NiLightColorController::SaveBinary(NiStream& stream)
{
    NiSingleInterpController::SaveBinary(stream);
    FnvStartup::WriteStreamValue(stream, m_usLightFlags);
}

''')
        text = block(text, 'void __fastcall ReadFromStream(NiLightColorController*',
                     '\n}', '''void NiLightColorController::LoadBinary(NiStream& stream)
{
    NiSingleInterpController::LoadBinary(stream);
    if (stream.m_uiNifFileVersion < 0x0a000102)
        m_usLightFlags = (stream.m_usNiTimeControllerFlags >> 5) & 0x3f;
    else
        FnvStartup::ReadStreamValue(stream, m_usLightFlags);
    if (stream.m_uiNifFileVersion < 0x0a010068)
        stream.ReadLinkID();''')
        return HEADER + VIEW + '#include "fnv_native_stream_bytes.h"\n' + edit(
            text, 'LightColorFlags(self)', 'self->m_usLightFlags', 2)
    return text
