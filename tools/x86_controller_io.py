"""Win32 controller streaming: A2F8B0/C27120/C283F0 jump straight to NiTimeController."""
from x86_doors import block, edit
from x86_controller_targets import ANIM, PARTICLE

TIME = 'src/gamebryo2.2/corelibs/nimain/nitimecontroller.cpp'
IO = '''    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;'''


def controller_io(text, path):
    if path == 'include/NiTimeController.h':
        # 0109C874: slots 39,40 -> 0047C850, slot 43 -> 008D0360.
        text = edit(text, '    bool IsTransformController() const;\n', '')
        text = edit(text, '    bool IsGeometryController() const;\n', '')
        text = edit(text, 'virtual void SetGeometry(Mesh53* geometry);',
                    'virtual bool IsTransformController() const { return false; }')
        text = edit(text, 'virtual void Unk_28();',
                    'virtual bool IsGeometryController() const { return false; }')
        text = edit(text, 'virtual void Unk_2B();',
                    'virtual bool CanSaveController() const { return true; }')
        return '#define FNV_WIN32_TIME_CONTROLLER_IO 1\n' + edit(
            text, '    virtual bool RegisterStreamables(NiStream& stream);', IO)
    if path == TIME[:-4] + '.h':
        return block(text, '// The shared table still names', 'inline void NiTimeController::SetControllerActive', '')
    # 0109687C / 0109893C / 01098634 / 01098C14 and 01096CEC / 01098064
    # select 00B606E0 in place of 0047C850 in one of these two slots.
    if path in ('include/NiTransformController.h', 'include/NiPathController.h',
                'include/NiRollController.h', 'include/NiLookAtController.h',
                'include/NiUVController.h', 'include/NiGeomMorpherController.h'):
        kind = 'Geometry' if path in ('include/NiUVController.h', 'include/NiGeomMorpherController.h') else 'Transform'
        text = edit(text, '\npublic:\n', '\npublic:\n    bool Is' + kind + 'Controller() const override { return true; }\n')
    if path == ANIM + 'nitransformcontroller_o2_nood_variant.cpp':
        return edit(text, '    virtual void Dummy();',
                    '    bool IsTransformController() const override { return true; }\n    virtual void Dummy();')
    if path == 'include/NiGeomMorpherController.h':
        return edit(text, '    virtual unsigned short GetTargetCount() const;',
                    IO + '\n    NiInterpolator* GetInterpolator(unsigned short) const override;\n'
                    '    virtual unsigned short GetTargetCount() const;')
    if path == TIME:
        text = block(text, 'inline bool CanSaveController(NiTimeController* controller)',
                     'void __fastcall SaveTimeController(', '')
        text = edit(text, '!CanSaveController(next)', '!next->CanSaveController()')
        text = edit(text, 'bool __fastcall NiTimeController_IsEqual(NiTimeController* pThis, int edx, NiObject* pkObject)\n{',
                    'bool NiTimeController::IsEqual(NiObject* pkObject) const\n{\n    const auto* pThis = this;')
        text = edit(text, 'pThis->IsSameAs(pkObject)', 'NiObject::IsEqual(pkObject)')
        text = edit(text, 'void __fastcall InitStartTime(NiTimeController* p, int edx, float fTime)\n{',
                    'void NiTimeController::Start(float fTime)\n{\n    auto* p = this;')
        text = edit(text, 'p->m_fLastTime = DAT_01015f5c;', 'p->m_fLastTime = -FLT_MAX;')
        text = edit(text, 'bool __fastcall NiTimeController_RegisterStreamables(NiTimeController* p, int edx, NiStream& kStream)\n{',
                    'bool NiTimeController::RegisterStreamables(NiStream& kStream)\n{\n    auto* p = this;')
        text = edit(text, 'void __fastcall SaveTimeController(NiTimeController* controller, int, NiStream& stream)\n{',
                    'void NiTimeController::SaveBinary(NiStream& stream)\n{\n    auto* controller = this;')
        return '#include <cfloat>\n#include <cstddef>\n' + text + '''
static_assert(sizeof(NiTimeController) == 0x34);
static_assert(offsetof(NiTimeController, m_pkTarget) == 0x2C);
static_assert(offsetof(NiTimeController, m_spNext) == 0x30);
'''
    if path == ANIM + 'nisingleinterpcontroller.cpp':
        text = block(text, '// Base implementations not yet declared', 'void FUN_00a2f980();', '')
        text = edit(text, 'reinterpret_cast<bool(__thiscall*)(NiInterpController*, NiStream&)>'
                    '(&NiInterpController_RegisterStreamables)(this, kStream)',
                    'NiTimeController::RegisterStreamables(kStream)')
        text = edit(text, 'reinterpret_cast<void(__thiscall*)(NiInterpController*, NiStream&)>'
                    '(&NiInterpController_SaveBinary)(this, kStream)', 'NiTimeController::SaveBinary(kStream)')
        text = edit(text, 'reinterpret_cast<bool(__thiscall*)(const NiInterpController*, NiObject*)>'
                    '(&NiInterpController_IsEqual)(this, pkObject)', 'NiTimeController::IsEqual(pkObject)')
        # A35850..80 are shared direct parent jumps. The tread controller
        # inherits these slots. Keep the separate +38 count at A35890.
        text = block(text, 'extern void FUN_00c9a6b0();', '// @fnv 0x00a35890', '')
        return block(text, '// @fnv 0x00a35860', '// 01096BD4: slots', '')
    if path == PARTICLE + 'nipsysresetonloopctlr.cpp':
        # A2F8B0, C27120 and C283F0 are inherited; C283E0 jumps to A6D5E0.
        text = block(text, 'void __cdecl NiTimeController_RegisterStreamables();',
                     'struct SubNiPSysResetOnLoopCtlr', '')
        text = edit(text, '    void FUN_00a6d5e0(NiStream& kStream);\n', '')
        text = edit(text, '    FUN_00a6d5e0(kStream);',
                    '    reinterpret_cast<NiTimeController*>(this)->NiTimeController::LoadBinary(kStream);')
        return '#include "NiTimeController.h"\n' + text[:text.index('void __cdecl NiTimeController_IsEqual();')]
    if path == ANIM + 'nigeommorphercontroller.cpp':
        return morph_io(text)
    if path == ANIM + 'nikeyframemanager.cpp':
        # 008D3ED0 calls 0044DDC0. Registration uses the low word instead.
        return '#include <cstddef>\n' + block(text, '// NiMorphData', '// @fnv 0x008d3ed0', '''
static_assert(offsetof(NiMorphData, m_uiNumTargets) == 8);
static unsigned int __fastcall GetMorphTargetCount(const NiMorphData* data)
{
    return data->m_uiNumTargets;
}

''')
    if path == ANIM + 'nimultitargettransformcontroller.cpp':
        # A3044B, A2FAE9
        text = edit(text, 'self->NiObject::SaveBinary(kStream);', 'self->NiTimeController::SaveBinary(kStream);')
        text = edit(text, 'unsigned char __fastcall ControllersCompatible(NiMultiTargetTransformController*, int, void*);', '')
        return edit(text, 'reinterpret_cast<unsigned char (__thiscall*)(NiMultiTargetTransformController*, void*)>'
                    '(&ControllersCompatible)(self, other)', 'self->NiTimeController::IsEqual(other)')
    if path == ANIM + 'nicontrollermanager.cpp':
        # A2E9FD, A2F619, A2E32C
        text = edit(text, 'extern "C" void SaveTimeController();', '')
        text = edit(text, '((void (__thiscall*)(NiTimeController*, NiStream&))&SaveTimeController)(self, stream)',
                    'self->NiTimeController::SaveBinary(stream)')
        text = block(text, 'struct FnvStandInA\n', 'struct FnvStandInB\n', '')
        text = edit(text, '((FnvStandInA*)self)->NiTimeController_RegisterStreamables(arg)',
                    'self->NiTimeController::RegisterStreamables(*reinterpret_cast<NiStream*>(arg))')
        text = edit(text, 'struct FNV_EqualBase\n{\n    bool NiTimeController_IsEqual(FNV_EqualBase* rhs);\n};', '')
        return edit(text, 'reinterpret_cast<FNV_EqualBase*>(self)->NiTimeController_IsEqual(reinterpret_cast<FNV_EqualBase*>(other))',
                    'self->NiTimeController::IsEqual(other)')
    return text



def morph_io(text):
    text = block(text, 'void* __fastcall NiGeomMorpherController_GetInterpolator(', '\n}', '''NiInterpolator* NiGeomMorpherController::GetInterpolator(unsigned short index) const
{
    return m_pkInterpItems[index].m_spInterpolator.m_pObject;''')
    text = block(text, 'extern bool __cdecl RegisterInterpStreamables();', 'struct InterpolatorCaller', '''// @fnv 0x00a3a7f0
bool NiGeomMorpherController::RegisterStreamables(NiStream& stream)
{
    if (!NiTimeController::RegisterStreamables(stream)) return false;
    if (m_spMorphData.m_pObject) m_spMorphData.m_pObject->RegisterStreamables(stream);
    for (unsigned short i = 0; i < GetTargetCount(); ++i)
        if (auto* key = GetInterpolator(i)) key->RegisterStreamables(stream);
    return true;
}

''')
    text = edit(text, 'extern bool __cdecl IsInterpControllerEqual();', '')
    text = edit(text, 'bool __fastcall IsMorphEqual(NiGeomMorpherController* self, int, NiObject* pkObject)\n{',
                'bool NiGeomMorpherController::IsEqual(NiObject* pkObject) const\n{\n    const auto* self = this;')
    text = edit(text, 'reinterpret_cast<bool (__thiscall*)(NiInterpController*, NiObject*)>(&IsInterpControllerEqual)(self, pkObject)',
                'NiTimeController::IsEqual(pkObject)')
    text = block(text, 'struct NiBinaryOutput', '// @fnv 0x00a3b350', '''
template <class T> inline void SaveStreamValue(NiStream& stream, const T& value)
{
    unsigned int size = sizeof(T);
    stream.m_pkOstr->BinaryWrite(&value, size, &size, 1);
}

''')
    text = edit(text, 'void __fastcall SaveMorphData(NiGeomMorpherController* self, int, NiStream& stream)\n{',
                'void NiGeomMorpherController::SaveBinary(NiStream& stream)\n{\n    auto* self = this;')
    text = edit(text, 'reinterpret_cast<S00c27120*>(self)->NiInterpController_SaveBinary(stream);',
                'NiTimeController::SaveBinary(stream);')
    text = edit(text, 'GetMorphTargetCountSV(self)', 'GetNumTargets()')
    return '#include "NiBinaryStream.h"\n#include <cstddef>\n' + text + '''
static_assert(sizeof(NiGeomMorpherController) == 0x44);
static_assert(sizeof(NiGeomMorpherController::InterpItem) == 8);
static_assert(offsetof(NiGeomMorpherController, m_spMorphData) == 0x38);
static_assert(offsetof(NiGeomMorpherController, m_pkInterpItems) == 0x3C);
static_assert(offsetof(NiGeomMorpherController, m_bAlwaysUpdate) == 0x42);
'''
