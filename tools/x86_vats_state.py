"""Win32: one constructed VATS object, including its command and camera teardown."""
from x86_doors import block, edit

HEADER = '#include "fnv_win32_vats_state.h"\n'
AI = 'src/fallout/ai/'
MENUS = 'src/fallout/interface/menus/'


def state(text):
    text = block(text, '// No include/VATS.h exists yet;', 'float BSTimer_QGlobalTimeMultiplierTarget();', HEADER)
    text = edit(text, 'extern VATS DAT_011f2250;\n', '')
    text = edit(text, 'reinterpret_cast<BGSCameraShot*>(&DAT_011f2250)->ResetCameraShot();',
                'DAT_011f2250.ResetCameraShot();')
    text = block(text, 'struct Node\n', '// @fnv 0x009ca410', '')
    text = block(text, 'void VATS::ProcessVATSCommands()', '\n}', '''void VATS::ProcessVATSCommands()
{
    if (pMeleeAttack)
    {
        ((FUN_00498910_shell*)((const Actor*)DAT_011f21f0)->GetAnimation())->Animation_SpecialIdleFree(true, false);
        pMeleeAttack = nullptr;
    }
    while (!commandList.IsEmpty())
    {
        if (VATSCommand* command = commandList.GetItem())
            command->ScalarDtor(1);
        commandList.RemoveHead();
    }''')
    text = block(text, '            VATSCommand* temporary = command;', '            if (previous)',
                 '            command->ScalarDtor(1);\n\n')
    text = block(text, 'struct VATS_COMMAND_Del : public VATSCommand\n', '// @fnv 0x009c86b0', '')
    text = edit(text, 'delete (VATS_COMMAND_Del*)pCmd;', 'pCmd->ScalarDtor(1);', 2)
    text = edit(text, 'FUN_008256d0()', 'commandList.IsEmpty()', 2)
    text = edit(text, 'FUN_006815c0()->item', 'commandList.GetItem()', 2)
    text = edit(text, 'FUN_0063f7b0();', 'commandList.RemoveHead();', 2)
    text = edit(text, 'spVATSLight.operator->()', 'spVATSLight.m_pObject', 6)
    text = edit(text, '    void __thiscall BGSCameraShot_FreeCamera();\n', '')
    return edit(text, 'static_cast<CameraShotExtra*>(pCamera)->BGSCameraShot_FreeCamera();',
                'FnvReleaseVATSCamera(pCamera);', 2)


def lifecycle(text):
    text = block(text, 'struct VATS\n', '// @fnv 0x009c8a90', HEADER)
    text = edit(text, '*(void**)((char*)this + 0x40) = pFirst;', 'pUnEquipWeapon = static_cast<TESBoundObject*>(pFirst);')
    text = edit(text, '*(void**)((char*)this + 0x44) = pSecond;', 'pUnEquipExtra = static_cast<ExtraDataList*>(pSecond);')
    text = block(text, 'struct FUN_009c6a30 : SL\n', 'struct CF845\n', '''
// The independent shot index lives at 011F21B8.
int xiShotIndex;

// @fnv 0x009c6a30
VATS::VATS() : spVATSLight(static_cast<NiRefObject*>(nullptr))
{
    eMode = 0;
    xiShotIndex = 0;
    pCameraList = nullptr;
    pCamera = nullptr;
    fCameraTimer = fCameraMinTimer = 0.0f;
    pFirstProjectile = pLastProjectile = nullptr;
    pMeleeAttack = nullptr;
    pImagespaceMod = nullptr;
    pTransitionImagespaceMod = nullptr;
    // +30 is not written here: only static initialization clears it.
    spVATSLight = static_cast<NiRefObject*>(nullptr);
    bFirstVatsAttack = true;
    iKillCount = 0;
    pUnEquipWeapon = nullptr;
    pUnEquipExtra = nullptr;
}

''')
    text = block(text, 'struct FUN_009c6b30 : BSSimpleList<int>\n', 'namespace ProjectileImpact', '''
// @fnv 0x009c6b30
VATS::~VATS()
{
    ResetCameraShot();
    // Then release the light and destroy the embedded list, in that order.
}

''')
    text = block(text, 'struct FUN_009ca4c0_shell\n', '// @fnv 0x009c8870',
                 '#include "VATSCommand.h"\nextern "C" void __cdecl Deallocate(void*);\n')
    text = edit(text, 'void* FUN_009c8870_Class::VATS_COMMAND_ScalarDtor(', 'void* VATSCommand::ScalarDtor(')
    return edit(text, '    VATS_COMMAND_dtor();', '    this->~VATSCommand();')


def camera(text):
    text = block(text, '// @fnv 0x009c6ba0', '\n}', HEADER + '''
class ImageSpaceModifierInstance;
void ImageSpaceModifierInstance_Stop(ImageSpaceModifierInstance*);

// @fnv 0x009c6ba0
void VATS::ResetCameraShot()
{
    ProcessVATSCommands();
    if (pCamera)
        FnvReleaseVATSCamera(pCamera);
    pCameraList = nullptr;
    pCamera = nullptr;
    fCameraTimer = fCameraMinTimer = 0.0f;
    if (pImagespaceMod)
    {
        ImageSpaceModifierInstance_Stop(reinterpret_cast<ImageSpaceModifierInstance*>(pImagespaceMod));
        pImagespaceMod = nullptr;
    }
    if (pTransitionImagespaceMod)
    {
        ImageSpaceModifierInstance_Stop(reinterpret_cast<ImageSpaceModifierInstance*>(pTransitionImagespaceMod));
        pTransitionImagespaceMod = nullptr;
    }''')
    text = edit(text, 'extern VATSLocation DAT_011f2250;\n', '')
    text = edit(text, 'DAT_011f2250.VATS_GetTargetPercentagePos(',
                'reinterpret_cast<VATSLocation*>(&DAT_011f2250)->VATS_GetTargetPercentagePos(')
    return edit(text, '((StateNode*)this)->BGSCameraShot_FreeCamera();', 'FnvReleaseVATSCamera(this);')


def release(text):
    text = block(text, 'class BSSimpleListTESRaceSize\n', 'BSAudio* BSAudio_QInstance();', HEADER)
    text = edit(text, '!DAT_011f2250.GetSize()', '!DAT_011f2250.commandList.ItemsInList()')
    return text + '''
static_assert(offsetof(CameraState, model) == 0x18 && offsetof(CameraState, node60) == 0x60 &&
              offsetof(CameraState, node6c) == 0x6c && offsetof(CameraState, active) == 0x75, "camera release");
void FnvReleaseVATSCamera(BGSCameraShot* shot)
{
    reinterpret_cast<CameraState*>(shot)->BGSCameraShot_FreeCamera();
}
'''


def vats_state(text, path):
    if path == 'src/fallout_shared/bgsdehydration.cpp':
        text = block(text, '// No shared VATS.h yet;', 'bool QueueUIMessage(', HEADER)
        text = block(text, 'struct AAMusic\n', 'struct AASound\n', '')
        text = edit(text, 'DAT_011f2250.Reset(0, 0);', 'DAT_011f2250.QuitVATSPlayback(false, false);')
        return edit(text, '((AAMusic*)&DAT_011f2250)->QuitVATSPlayback(0, 0);',
                    'DAT_011f2250.QuitVATSPlayback(false, false);', 3)
    if path == 'include/VATSCommand.h':
        return edit(text, '    ~VATSCommand();', '    ~VATSCommand();\n    void* ScalarDtor(unsigned flags);')
    if path == AI + 'combat/hitdata.cpp':
        text = block(text, 'struct FUN_009ca4c0_shell\n', '// @fnv 0x009ca4c0', '''#include "VATSCommand.h"
static_assert(sizeof(VATSCommand) == 0x28 && offsetof(VATSCommand, m_pActionObject) == 0x14, "command hit data");
''')
        return block(text, 'void FUN_009ca4c0_shell::VATS_COMMAND_dtor()', '\n}', '''VATSCommand::~VATSCommand()
{
    if (m_pActionObject)
    {
        Deallocate(m_pActionObject);
        m_pActionObject = nullptr;
    }''')
    if path == 'include/Actor.h':
        return edit(text, 'void UpdateDeathState(float);', 'void RestoreActionPoints(float);')
    if path == AI + 'actor_magic.cpp':
        return edit(text, 'UpdateDeathState(context);', 'RestoreActionPoints(context);')
    if path in (AI + 'actor_cpp_views.h', AI + 'actor_packet.h'):
        return block(text, 'class VATS\n', 'class TimeGlobal\n', HEADER)
    if path == 'src/fallout_shared/actionpoints.cpp':
        return block(text, 'class ActionPoints\n', '// @fnv 0x0066dda0', '#include "fnv_win32_action_points.h"\n')
    if path == AI + 'actor.cpp':
        text = block(text, 'namespace RestoreActionPointsDetail {', '// @fnv 0x0088b660',
                     '#include "fnv_win32_action_points.h"\n')
        return block(text, 'void RestoreActionPointsEntry::Actor_RestoreActionPoints(', '\n}\n\n__if_not_exists(::g_TESSaveLoadGame)',
                     '''void Actor::RestoreActionPoints(float seconds)
{
    if (!IsPlayerRef() || ::DAT_011f2250.eMode != 0)
        return;

    float amount = ActionPoints::GetActionPoints() * seconds;
    TESBoundObject* weapon = nullptr;
    if (pCurrentProcess && pCurrentProcess->GetActiveWeapon())
        weapon = pCurrentProcess->GetActiveWeapon()->pContainerObj;
    ::ApplyPerkModifiers(0x27, this, weapon, &amount);
    amount *= GetBaseActorValueFloat(ActorValue::ActorValue__Index_ACTION_POINTS);
    RestoreActorValue(ActorValue::ActorValue__Index_ACTION_POINTS, amount);''')
    if path == 'include/original_global_object_initializers.h':
        text = block(text, 'class GlobalObject_009c6a30\n', 'class GlobalObject_009e9bb0\n', '')
        return HEADER + edit(text, 'extern GlobalObject_009c6a30 g_011f2250;\n', '')
    if path == 'src/generated/global_object_initializers.cpp':
        return edit(text, 'GlobalObject_009c6a30 g_011f2250;', 'VATS DAT_011f2250;')
    if path == AI + 'combat/vats.cpp':
        return state(text)
    if path == 'src/staging/blk_009c0000_od.cpp':
        return lifecycle(text)
    if path == 'src/staging/blk_00580000_od.cpp':
        return release(text)
    if path == 'src/fallout_shared/bgscamerashot.cpp':
        return camera(text)
    if path == 'src/fallout_shared/bgscamerashot_decls.h':
        return block(text, 'class VATS\n', 'class TESFileFormInt\n', '')
    if path == 'src/staging/blk_00440000_od.cpp':
        text = block(text, 'struct ShutdownVATS\n', 'struct ShutdownPlayer\n', HEADER)
        return edit(text, 'g_011f2250.FUN_009c6ba0();', 'DAT_011f2250.ResetCameraShot();')
    if path == 'src/bscore/bssimplelist.cpp':
        return text + '''
class VATSCommand;
template BSSimpleList<VATSCommand*>::BSSimpleList();
template BSSimpleList<VATSCommand*>::~BSSimpleList();
template VATSCommand*& BSSimpleList<VATSCommand*>::GetItem();
template BSSimpleList<VATSCommand*>* BSSimpleList<VATSCommand*>::GetNext();
template bool BSSimpleList<VATSCommand*>::IsEmpty();
template void BSSimpleList<VATSCommand*>::RemoveHead();
template void BSSimpleList<VATSCommand*>::RemoveAll();

// 005AE380: an empty item is not the end of the chain.
template <> unsigned int BSSimpleList<VATSCommand*>::ItemsInList()
{
    unsigned count = 0;
    for (auto* node = this; node; node = node->GetNext())
        if (node->GetItem())
            ++count;
    return count;
}
'''
    if path == AI + 'playercharacter.cpp':
        text = edit(text, 'extern AimMode DAT_011f2250;', HEADER)
        # Keep the heading code's local selection type. Mode is the same +8
        # read in 009445B0 and 009466D0; other functions have private names.
        for addr, count in (('009445b0', 6), ('009466d0', 1)):
            start = text.index('// @fnv 0x' + addr)
            end = text.index('\n}', start)
            body = edit(text[start:end], 'DAT_011f2250.FUN_0044ddc0()', 'DAT_011f2250.eMode', count)
            if addr == '009445b0':
                body = edit(body, 'DAT_011f2250.VATS_', 'reinterpret_cast<AimMode*>(&DAT_011f2250)->VATS_', 4)
            text = text[:start] + body + text[end:]
        text = block(text, 'class GlobalObject_009c6a30\n', 'extern unsigned char DAT_011e07a8;', '')
        return edit(text, 'g_011f2250.FUN_009c8cc0()', '::DAT_011f2250.GetModeTimeMultiplier()')
    if path == MENUS + 'levelupmenu.cpp':
        text = edit(text, 'class GlobalObject_009c6a30;\nextern GlobalObject_009c6a30 g_011f2250;', HEADER)
        return edit(text, '!((FUN_00525430_Class*)&g_011f2250)->VATS_IsInVats()', 'DAT_011f2250.eMode == 0')
    if path == 'src/fallout/misc/saveload/bgssaveloadmanager.cpp':
        text = block(text, 'class VATS\n', 'extern PlayerCharacter* g_thePlayer;', HEADER)
        text = edit(text, 'reinterpret_cast<VATS*>(&g_011f2250)->ProcessVATSCommands();',
                    'DAT_011f2250.ProcessVATSCommands();')
        return edit(text, 'g_011f2250', 'DAT_011f2250', 4)
    if path == 'src/gamebryo2.2/corelibs/nianimation/nipoint3interpolator_create.h':
        text = block(text, 'class GlobalObject_009c6a30\n', 'class TimeGlobal\n', '')
        return edit(text, 'extern GlobalObject_009c6a30 g_011f2250;', 'extern VATS DAT_011f2250;')
    if path == 'src/gamebryo2.2/corelibs/nianimation/nipoint3interpolator.cpp':
        return edit(text, 'reinterpret_cast<VATS*>(&g_011f2250)->', 'DAT_011f2250.', 9)
    if path in (AI + 'combat/combatutilities.cpp', MENUS + 'containermenu.cpp'):
        return edit(text, 'extern int DAT_011f2250;', HEADER)
    if path == AI + 'combat/missileprojectile.cpp':
        return edit(text, '\nint DAT_011f2250;', '\n' + HEADER)
    if path == MENUS + 'vatsmenu.cpp':
        # Only the global declaration; two namespace-specific views are independent.
        text = edit(text, 'extern int DAT_011f2250;\n\n// @fnv 0x007ef710',
                    'class VATS;\nextern VATS DAT_011f2250;\n\n// @fnv 0x007ef710')
        text = edit(text, 'struct VATS\n{\n    int GetFlags();',
                    'class VATS\n{\npublic:\n    int GetFlags();')
        text = edit(text, 'extern VATS xDAT_011f2250;\n', '')
        return edit(text, 'xDAT_011f2250', '::DAT_011f2250', 24)
    return text
