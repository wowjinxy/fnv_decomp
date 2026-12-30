"""Win32 station references and borrowed receiver links in 00834260."""
from x86_doors import block, edit
from x86_radio_stations import RADIO

START = 'void FalloutRadio_StartRadioConversation(TESObjectREFR* apTargetStation, TESTopic* apTopic)'
INIT = '''namespace fnv_00832cb0 {
FalloutRadio::RadioStationState* CreateRadioStationState(TESObjectREFR*, TESObjectREFR*);
}'''
CHECKS = '''#include "TESSound.h"
static_assert(offsetof(FalloutRadio::RadioStationState, form) == 0);
static_assert(sizeof(FalloutRadio::RadioStationState) == 0x24);
static_assert(offsetof(FalloutRadio::RadioReceiver, form) == 0);
static_assert(offsetof(FalloutRadio::RadioReceiver, sound) == 4);
static_assert(offsetof(FalloutRadio::RadioReceiver, secondarySound) == 0x10);
static_assert(offsetof(FalloutRadio::RadioReceiver, active) == 0x1c);
static_assert(offsetof(FalloutRadio::RadioReceiver, flag1D) == 0x1d);
static_assert(sizeof(FalloutRadio::RadioReceiver) == 0x20);
static_assert(offsetof(TESObjectACTI, pRadioTemplate) == 0x7c);
static_assert(offsetof(TESTopicInfo, pSpeaker) == 0x3c);
'''


def radio_receivers(s, path):
    if path == 'include/FalloutRadio.h':
        # 00832CB0 publishes the placed reference, not its base activator.
        s = edit(s, 'BGSTalkingActivator* form;', 'TESObjectREFR* form;')
        s = edit(s, 'void* form;', 'TESObjectREFR* form;')
        return edit(s, 'unsigned char active;', 'unsigned char active;\n        unsigned char flag1D;')
    if path == 'src/fallout_shared/tesscriptfunctions.cpp':
        s = edit(s, 'bool FalloutRadio_StartRadioConversation(int apTargetStation, unsigned int apTopic);', START + ';')
        return edit(s, 'FalloutRadio_StartRadioConversation(a3, result);',
                    'FalloutRadio_StartRadioConversation(reinterpret_cast<TESObjectREFR*>(a3), reinterpret_cast<TESTopic*>(result));')
    if path == 'src/fallout/audio/falloutradio_decl_variant.cpp':
        s = edit(s, '#include "../../../include/BGSTalkingActivator.h"', '#include "TESObjectREFR.h"')
        s = edit(s, 'FalloutRadio::RadioStationState* CreateRadioStationState(BGSTalkingActivator*, bool);', INIT)
        s = edit(s, 'void FalloutRadio_StartRadioConversation(BGSTalkingActivator* apTargetStation, TESTopic* apTopic)', START)
        s = edit(s, 'CreateRadioStationState(apTargetStation, false)',
                 'fnv_00832cb0::CreateRadioStationState(apTargetStation, nullptr)')
        return edit(s, 'station->form->FUN_00440da0()', 'station->form->GetDisabled()')
    if path != RADIO:
        return s
    s = edit(s, 'reinterpret_cast<TESObjectREFR*>(pstation->form)', 'pstation->form', 6)
    # Preserve the as-yet unported result-script, conversation advance and
    # voice dispatch ABIs. Only the last call needs the private actor vtable.
    s = block(s, 'class RadioUpdateSnd\n', 'class RadioUpdateRefObj\n', CHECKS + '''
struct RadioUpdateState;
class RadioUpdateObj
{
  public:
    void TESTopicInfo_RunResult(int, RadioUpdateObj*);
};

''')
    s = block(s, '    void* TESObjectREFR_GetWorldSpace();\n    TESObjectCELL* FUN_008d6f30();\n',
              'class RadioUpdateTimer\n', '};\n\n')
    begin = s.index('void __cdecl FalloutRadio_UpdateStation(FalloutRadio::RadioStationState* pStation)\n{')
    end = s.index('\n}', begin)
    body = s[begin:end]
    body = edit(body, '((RadioUpdateState*)pStation)', 'pStation', 23)
    body = edit(body, '((RadioUpdateState*)DAT_011dd42c)',
                'reinterpret_cast<FalloutRadio::RadioStationState*>(DAT_011dd42c)', 8)
    body = edit(body, '->sub.IsPlayingSong()', '->station.IsPlayingSong()')
    body = edit(body, 'AdvanceConversation(pStation, 0)', 'AdvanceConversation(reinterpret_cast<RadioUpdateState*>(pStation), 0)')
    body = edit(body, '->TESTopicInfo_RunResult(0, pStation->form)',
                '->TESTopicInfo_RunResult(0, reinterpret_cast<RadioUpdateObj*>(pStation->form))', 2)
    body = edit(body, 'pStation->form->FUN_00440da0()', 'pStation->form->GetDisabled()')
    body = edit(body, 'pStation->form->BGSSaveFormBuffer_GetForm()', 'pStation->form->GetObjectReference()')
    body = edit(body, 'RadioUpdateSnd* aData = ((RadioUpdateSnd*)DAT_011dd440);', 'TESSound* aData = DAT_011dd440;')
    body = edit(body, '((RadioUpdateActivator*)act)->FUN_00407840()', 'act->pRadioTemplate', 2)
    body = edit(body, '((RadioUpdateBoundName*)dialogue->GetActiveResponse()->pVoiceSound)',
                'dialogue->GetActiveResponse()->pVoiceSound')
    body = edit(body, 'RadioUpdateRList* ', 'auto* ', 2)
    body = edit(body, 'pStation->list', 'pStation->receivers', 7)
    body = edit(body, 'FUN_008256d0()', 'IsEmpty()', 6)
    body = edit(body, 'FUN_00726070()', 'GetNext()', 8)
    body = edit(body, '(*it->FUN_006815c0())', 'it->GetItem()', 10)
    body = edit(body, '(*aNext->FUN_006815c0())', 'aNext->GetItem()', 52)
    body = edit(body, '*aNext->FUN_006815c0()', 'aNext->GetItem()', 3)
    body = edit(body, '->snd4', '->sound', 25)
    body = edit(body, '->snd10', '->secondarySound', 17)
    body = edit(body, '->b1d', '->flag1D', 3)
    body = edit(body, 'aNext->GetItem()->ref', 'aNext->GetItem()->form', 11)
    body = edit(body, 'aNext->GetItem()->form->v1f4()', 'static_cast<const TESObjectREFR*>(aNext->GetItem()->form)->GetPos()')
    body = edit(body, '->v100()', '->IsActor()')
    body = edit(body, 'aRec->v21c()', 'aRec->IsCreature()')
    body = edit(body, 'RadioUpdateRefObj* aRec = 0;', 'TESObjectREFR* aRec = nullptr;')
    body = edit(body, 'aRec->v284(', 'reinterpret_cast<RadioUpdateRefObj*>(aRec)->v284(')
    body = edit(body, 'pListenIdle, aNext->GetItem()->form,', 'pListenIdle, reinterpret_cast<RadioUpdateRefObj*>(aNext->GetItem()->form),')
    body = edit(body, '((RadioUpdateObj*)::_g_thePlayer)', 'static_cast<TESObjectREFR*>(::_g_thePlayer)', 4)
    body = edit(body, '->TESObjectREFR_GetWorldSpace()', '->GetParentWorldSpace()', 3)
    body = edit(body, '->FUN_008d6f30()', '->GetParentCell()', 3)
    # 004181E0 forwards to 007AF430. Compare identities, not form IDs.
    body = edit(body, 'aRec->FUN_004181e0() == reinterpret_cast<RadioUpdateObj*>(dialogue->GetInfo())->FUN_00639b40()',
                'aRec->GetObjectReference() == static_cast<void*>(dialogue->GetInfo()->pSpeaker)')
    return s[:begin] + body + s[end:]
