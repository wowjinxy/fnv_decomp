"""Win32 00832CB0: create a station from the actual reference and selected base."""
from x86_doors import block, edit
from x86_radio_stations import RADIO

CTOR = '''// 00833150 -> 00833170. The 00833170 tail is the receiver-list
// head at station +1C. Its constructor zeros both words. The PC leaves
// the placed reference and the power/reserved bytes untouched.
static_assert(offsetof(FalloutRadio::RadioStationState, receivers) == 0x1C);
static_assert(offsetof(FalloutRadio::RadioStationState, station) == 4);
static_assert(sizeof(FalloutRadio::RadioStationState) == 0x24);
FalloutRadio::RadioStationState::RadioStationState()
{
    station.conversation = nullptr;
    station.nextConversation = nullptr;
    station.nextUpdate = 0;
    station.state = 0;
    station.signalFlags = 0;
}

'''

BASE = '''#include <cstring>
static_assert(offsetof(TESObjectACTI, m_pTalkingActivator) == 0x84);
// 004FD3C0 is a folded +84 pointer read, not EffectSetting::GetBoltSound.
// 00832CB0 tests IsActor on the placed reference, not its base. Preserve
// the same read even for non-actor references to other accepted form types.
static TESBoundObject* RadioStationBase(TESBoundObject* base)
{
    TESBoundObject* result;
    std::memcpy(&result, reinterpret_cast<const unsigned char*>(base) +
        offsetof(TESObjectACTI, m_pTalkingActivator), sizeof result);
    return result;
}

unsigned int __cdecl GetRandomNumberInRange(int, int);

namespace fnv_00832cb0 {
'''

INIT = '''    state3->form = static_cast<TESObjectREFR*>(stationForm3);
    auto& station = state3->station;
    station.conversation = nullptr;
    station.nextConversation = nullptr;
    const unsigned int now = ::BSAudio_QInstance()->GetSynchTime();
    station.nextUpdate = now - ::GetRandomNumberInRange(0, 30000);
    station.state = 1;
    station.FalloutRadio_StationState_SetContBroadcast(state3->form->GetObjectReference()->Unk_2D());
    station.SetTransmitting(station.IsFlag20Set());
    station.SetJustTurnedOn(true);
    station.lastSignalPower = 100;
    station.signalPower = 100;
    DAT_011dd554.AddHead(state3);
'''


def radio_creation(s, path):
    if path == 'include/FalloutRadio.h':
        s = edit(s, '        void SetFlag100(bool);', '        void SetFlag100(bool);\n        void SetJustTurnedOn(bool);')
        return edit(s, '        ~RadioStationState();', '        RadioStationState();\n        ~RadioStationState();')
    if path != RADIO:
        return s
    s = block(s, 'struct FUN_00833170\n{\n    int m0;', '// If flag is false and p is non-null', CTOR)
    s = block(s, 'namespace fnv_00833150 {', 'struct FUN_00836470_shell\n', '')
    s = block(s, 'struct FUN_00832160\n', 'struct FUN_00832190\n', '')
    s = edit(s, 'delete reinterpret_cast<FUN_00832160*>(DAT_011dd554.GetItem());',
             'delete DAT_011dd554.GetItem();')
    s = block(s, 'struct FUN_00833060_shell\n', 'struct FUN_00833100_shell\n', '')
    s = edit(s, '// @fnv 0x00834210\nvoid FalloutRadio::RadioConversation::SetOutOfRange', '''// @fnv 0x00833060
void FalloutRadio::RadioConversation::SetJustTurnedOn(bool enabled)
{
    enabled ? signalFlags |= 2u : signalFlags &= ~2u;
}

// @fnv 0x00834210
void FalloutRadio::RadioConversation::SetOutOfRange''')

    s = block(s, 'namespace fnv_00832cb0 {\nclass P01ObjA', '// @fnv 0x00832cb0', BASE)
    s = edit(s, '    TESSound* sound;\n    void* space5;', '    TESBoundObject* requested;\n    void* space5;')
    s = edit(s, 'state3 = new FUN_00833150();', 'state3 = new FalloutRadio::RadioStationState();')
    s = edit(s, '((FUN_00475120_shell*)((P01ObjA*)a1)->GetNext())->GetFormType()',
             'static_cast<const TESForm*>(a1->GetObjectReference())->GetFormType()', 6)
    s = edit(s, 'sound = ((EffectSetting*)((P01ObjA*)a1)->GetNext())->GetBoltSound();\n        if (!sound)',
             'requested = RadioStationBase(a1->GetObjectReference());\n        if (!requested)')
    s = edit(s, 'FalloutRadio_GetRadioRefrForStation(sound, a1)', 'FalloutRadio_GetRadioRefrForStation(requested, a1)')
    s = edit(s, 'space5 = ((P01ObjA*)a2)->GetNext();', 'space5 = a2->GetObjectReference();')
    s = edit(s, 'delete ((FUN_00832160*)state3);', 'delete state3;', 5)
    s = block(s, '    ((StationData*)state3)->form = stationForm3;', '    return state3;', INIT)
    s = block(s, 'struct RadioLoadStationEntry : public', 'struct RadioLoadReceiverView', '')
    s = edit(s, '(FalloutRadio::RadioStationState*)new RadioLoadStationEntry()', 'new FalloutRadio::RadioStationState()')
    s = block(s, 'template <class T> struct RadioLoadListView', 'TESForm* __cdecl TESForm_GetFormByNumericID', '')
    for item, key, value in [('FalloutRadio::RadioReceiver*', '58c', 'b'),
                             ('FalloutRadio::RadioStationState*', '554', 'l'),
                             ('unsigned int', '59c', 'j')]:
        s = edit(s, f'((RadioLoadListView<{item}>*)&DAT_011dd{key})->FUN_005ae3d0(&{value});',
                 f'DAT_011dd{key}.AddHead({value});')
    return s
