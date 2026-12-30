"""Win32: share radio receiver lookup, activation, save loading and teardown."""
from x86_doors import block, edit
from x86_radio_stations import RADIO
from x86_radio_selection import HEADER, SCRIPTS


def radio_activation(s, path):
    if path == 'src/fallout_shared/bgsdehydration.cpp':
        s = HEADER + edit(s, 'void FalloutRadio_ActivateRadio(ActivationRef*, bool);\n', '')
        return edit(s, 'FalloutRadio_ActivateRadio(apItemActivated, h);',
                    '::FalloutRadio_ActivateRadio(reinterpret_cast<TESObjectREFR*>(apItemActivated), h);')
    if path == 'src/fallout_shared/tesobjectrefr.cpp':
        s = HEADER + edit(s, 'void FalloutRadio_ActivateRadio(RefObj*, bool);\n', '')
        return edit(s, 'FalloutRadio_ActivateRadio(this, ',
                    '::FalloutRadio_ActivateRadio(reinterpret_cast<TESObjectREFR*>(this), ', 2)
    if path == SCRIPTS:
        s = edit(s, 'void FalloutRadio_EnableNPCRadio(NiCallbackHost* apNPCRadio, unsigned int apTargetStation);\n', '')
        s = edit(s, 'void FalloutRadio_DisableNPCRadio(NiCallbackHost* a1);\n', '')
        s = edit(s, 'FalloutRadio_EnableNPCRadio(apRefObject, ptrOut);',
                 '::FalloutRadio_EnableNPCRadio(reinterpret_cast<TESObjectREFR*>(apRefObject), reinterpret_cast<TESObjectREFR*>(ptrOut));')
        return edit(s, 'FalloutRadio_DisableNPCRadio(apRefObject);',
                    '::FalloutRadio_DisableNPCRadio(reinterpret_cast<TESObjectREFR*>(apRefObject));')
    if path == 'src/fallout/ai/processlists.cpp':
        s = HEADER + block(s, 'struct Receiver652;\n', 'struct FUN_0083b830\n', '')
        s = edit(s, 'ReceiverList652 receivers;', 'BSSimpleList<FalloutRadio::RadioReceiver*> receivers;')
        s = edit(s, 'Receiver652* radio = FalloutRadio_GetActiveReceiver(ref);',
                 'auto* radio = ::FalloutRadio_GetActiveReceiver(ref);')
        return edit(s, 'receivers.FUN_005ae3d0(radio);', 'receivers.AddHead(radio);')
    if path == 'include/FalloutRadio.h':
        return edit(s, '        unsigned char flag1D;',
                    '        unsigned char flag1D;\n        unsigned char reserved1E;\n        unsigned char flag1F;')
    if path != RADIO:
        return s
    s = edit(s, 'FalloutRadio_GetActiveReceiver(int apRequestedReceiver)',
             'FalloutRadio_GetActiveReceiver(TESObjectREFR* apRequestedReceiver)')
    s = edit(s, 'apRequestedReceiver == *(int*)*_ref_006815c0(node)',
             'apRequestedReceiver == node->GetItem()->form')
    s = edit(s, 'result = *_ref_006815c0(node);', 'result = node->GetItem();')
    s = edit(s, 'while (node && !_ref_008256d0(node) && !found)', 'while (node && !node->IsEmpty() && !found)')
    s = edit(s, 'node = _ref_00726070(node);', 'node = node->GetNext();', 2)
    s = edit(s, 'BSSimpleList<FalloutRadio::RadioReceiver*>* __fastcall _ref_00726070(void*);\n', '')
    s = block(s, 'struct FORadioReceiver_Stub\n', '// If the reference has a radio emitter', '')
    s = edit(s, 'FORadioReceiver_Stub* pemitter', 'auto* pemitter')
    s = edit(s, 'pemitter->bFlag = false;', 'pemitter->active = 0;')
    s = edit(s, 'pemitter->pRef = 0;', 'pemitter->form = nullptr;')

    s = block(s, 'namespace radio_detail {', '// @fnv 0x00835810', '')
    s = edit(s, 'TESObjectREFR* apNPCRadio, ReferenceView* apTargetStation',
             'TESObjectREFR* apNPCRadio, TESObjectREFR* apTargetStation')
    s = edit(s, 'radio_detail::FUN_008327d0* station = (radio_detail::FUN_008327d0*)FalloutRadio_GetActiveReceiver',
             'auto* station = FalloutRadio_GetActiveReceiver')
    s = edit(s, 'StationView* receiver = FalloutRadio_GetActiveStation(apTargetStation->BGSSaveFormBuffer_GetForm());',
             'auto* receiver = FalloutRadio_GetActiveStation(apTargetStation->GetObjectReference());')
    s = edit(s, 'receiver->state.pad2_8', 'receiver->station.nextUpdate')
    s = edit(s, 'receiver = CreateRadioStationState(apNPCRadio, apTargetStation);',
             'receiver = fnv_00832cb0::CreateRadioStationState(apNPCRadio, apTargetStation);')
    s = edit(s, 'station = new radio_detail::FUN_008327d0;', 'station = new FalloutRadio::RadioReceiver;')
    s = edit(s, 'station->playing = 1;', 'station->flag1D = 1;')
    s = edit(s, 'station->changed = 1;', 'station->flag1F = 1;')
    s = edit(s, '((ReceiverList*)&DAT_011dd58c)->FUN_005ae3d0(&station);', 'DAT_011dd58c.AddHead(station);')
    s = edit(s, 'receiver->receivers.FUN_005ae3d0(&station);', 'receiver->receivers.AddHead(station);')
    s = edit(s, 'receiver->state.FalloutRadio_StationState_SetShouldBePlaying(true);',
             'receiver->station.SetShouldBePlaying(true);')

    s = block(s, 'struct FUN_00832190\n', '// Resets radio globals', '')
    s = edit(s, 'FUN_00832190* receiver = reinterpret_cast<FUN_00832190*>(DAT_011dd58c.GetItem());',
             'auto* receiver = DAT_011dd58c.GetItem();')
    s = edit(s, 'reinterpret_cast<RadioListCleanup&>(DAT_011dd59c).FUN_00470470();', 'DAT_011dd59c.RemoveAll();')
    s = block(s, 'struct RadioLoadReceiverEntry :', 'TESForm* __cdecl TESForm_GetFormByNumericID', '')
    s = edit(s, '(FalloutRadio::RadioReceiver*)new RadioLoadReceiverEntry()', 'new FalloutRadio::RadioReceiver')

    # 008325B0 writes +1F = 0; 00835810 writes +1F = 1. Neither touches +1E.
    s = block(s, '// 0x008325b0  /MT', '// @fnv 0x008325b0', '''static_assert(offsetof(FalloutRadio::RadioReceiver, flag1F) == 0x1f);
static TESBoundObject* RadioStationBase(TESBoundObject* base);
''')
    s = edit(s, 'void Shell::FalloutRadio_ActivateRadio(Ref* apRadio, bool abOn)',
             'void FalloutRadio_ActivateRadio(TESObjectREFR* apRadio, bool abOn)')
    s = edit(s, 'TESSound* pSound8 = 0;', 'TESBoundObject* requested = nullptr;')
    s = edit(s, 'Rec* rec = FalloutRadio_GetActiveReceiver(apRadio);', 'auto* rec = FalloutRadio_GetActiveReceiver(apRadio);')
    s = edit(s, 'apRadio->GetObjectReference()->GetFormType()', 'static_cast<const TESForm*>(apRadio->GetObjectReference())->GetFormType()')
    s = edit(s, 'pSound8 = ((EffectSetting*)apRadio->GetObjectReference())->GetBoltSound();',
             'requested = RadioStationBase(apRadio->GetObjectReference());')
    s = edit(s, 'if (pSound8 == 0)', 'if (!requested)')
    s = edit(s, 'Sta* sta = FalloutRadio_GetActiveStation(pSound8);', 'auto* sta = FalloutRadio_GetActiveStation(requested);')
    s = edit(s, 'sta = CreateRadioStationState(apRadio, 0);', 'sta = fnv_00832cb0::CreateRadioStationState(apRadio, nullptr);')
    s = edit(s, 'rec = new Rec();', 'rec = new FalloutRadio::RadioReceiver;')
    s = edit(s, 'rec->f1d = 1;', 'rec->flag1D = 1;')
    s = edit(s, 'rec->f1f = 0;', 'rec->flag1F = 0;')
    s = edit(s, '((RecList*)&DAT_011dd58c)->SetItem(rec);', 'DAT_011dd58c.AddHead(rec);')
    s = edit(s, 'sta->receivers.SetItem(rec);', 'sta->receivers.AddHead(rec);')
    s = edit(s, 'sta->sound.FalloutRadio_StationState_SetShouldBePlaying(1);', 'sta->station.SetShouldBePlaying(true);')
    s = edit(s, 'sta->sound.', 'sta->station.', 3)
    s = edit(s, 'BSAudio::GetSingleton()->GetSynchTime()', '::BSAudio_QInstance()->GetSynchTime()')
    s = edit(s, 'rec->snd.', 'rec->sound.', 2)
    return edit(s, 'rec->snd2.', 'rec->secondarySound.', 2)
