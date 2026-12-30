"""Win32 light interpolation: controller type chains and channel storage."""
from x86_doors import block, edit

ANIM = 'src/gamebryo2.2/corelibs/nianimation/'
HEADER = '#include "fnv_win32_light_controller_types.h"\n'
VIEW = '#include "NiViewerStrings.h"\n'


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
    if path == ANIM + 'nilightdimmercontroller.cpp':
        text = block(text, 'struct GlobalObjectO2_00a7b610;', 'extern int DAT_01098ccc;',
                     'const NiRTTI* __cdecl NiLightDimmerController_GetRTTI()\n{\n    return &FnvControllerTypes::Dimmer;\n}\n\n')
        return HEADER + edit(text, '*(const char**)&NiLightDimmerController_ms_RTTI', 'FnvControllerTypes::Dimmer.m_pcName')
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
