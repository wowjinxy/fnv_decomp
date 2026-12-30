"""Win32 signal scan with real list, range and update code; isolated world/audio/UI."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_radio_signals import REF, EXTRA, RADIO
from x86_script_locals import LISTS


def run():
    header = source('include/FalloutRadio.h')
    body = source(RADIO)
    ref = source(REF)
    extra = source(EXTRA)
    lists = source(LISTS)
    code = [r'''
#include <cassert>
#include <cstring>
#include "BSSimpleList.h"
#include "fnv_win32_radio_data.h"
#include "RADIO_RANGE_TYPE.h"
''', lists[lists.index('template <class T> BSSimpleList<T>::BSSimpleList()'):lists.index('#include <windows.h>')],
    r'''
template<> bool BSSimpleList<unsigned>::IsInList(unsigned& value) {
    for (auto* node = this; node; node = node->GetNext())
        if (node->GetItem() == value) return true;
    return false;
}
struct BSExtraData {
    int head[3];
    RadioReferenceData payload;
};
struct ExtraDataList {
    BSExtraData* record = nullptr;
    BSExtraData* GetExtraData(unsigned char kind) { assert(kind == 0x68); return record; }
    RadioReferenceData* GetRadioData();
};
struct TESObjectREFR {
    char pad[0x44];
    ExtraDataList m_Extra;
    bool off;
    bool GetDisabled() { return off; }
    ExtraDataList* GetExtraData() { return &m_Extra; }
    TESObjectREFR* GetExteriorRadioReference();
    float GetRadioStationRange();
    float GetRadioStationStaticPercent();
    RADIO_RANGE_TYPE GetRadioRangeType();
    const char* GetFullName() { return "station"; }
};
struct Conversation;
struct BGSLoadGameBuffer;
struct BGSTalkingActivator;
struct FalloutRadio {
    struct RadioReceiver;
    static void __cdecl UpdateStations(bool);
    static void SetRadioEnabled(bool enabled) { assert(enabled); }
''', header[header.index('    class RadioConversation'):header.index('    static bool __cdecl SetRadioEnabled')],
    r'''
};
FalloutRadio::RadioStationState::~RadioStationState() {}
''', method(extra, 'RadioReferenceData* ExtraDataList::GetRadioData()')]
    for sig in ('TESObjectREFR* TESObjectREFR::GetExteriorRadioReference()',
                'float TESObjectREFR::GetRadioStationRange()', 'float TESObjectREFR::GetRadioStationStaticPercent()',
                'RADIO_RANGE_TYPE TESObjectREFR::GetRadioRangeType()'):
        code.append(method(ref, sig))
    code.append(body[body.index('static_assert(offsetof(FalloutRadio::RadioStationState, station)'):
                     body.index('class SettingString\n')])
    code.append(r'''
using Station = FalloutRadio::RadioStationState;
int scans, updates, sounds, messages, tunes;
bool pending;
namespace FnvPending { bool IsEnabled(TESObjectREFR*) { return pending; } }
TESObjectREFR a{}, b{}, external{}, *_g_thePlayer = &external;
int count;
struct BGSTalkingActivator {
    static void FindRadioStations(TESObjectREFR* who, BSSimpleList<TESObjectREFR*>* refs,
                                  BSSimpleList<float>* distances) {
        ++scans;
        assert(who == _g_thePlayer);
        TESObjectREFR* x = &a;
        TESObjectREFR* y = &b;
        float v = 75, w = 87.5f;
        if (count > 1) { refs->AddHead(y); distances->AddHead(w); }
        if (count > 0) { refs->AddHead(x); distances->AddHead(v); }
    }
};
BSSimpleList<unsigned int> DAT_011dd59c;
BSSimpleList<Station*> DAT_011dd554;
unsigned char DAT_011dd436;
struct Setting {
    float value;
    float* Float() { return &value; }
    const char* GetString() { return "%s"; }
} g_011dd580{.1f};
namespace FnvGame { Setting Value_011d4348; }
template<class T> struct BSStringT {
    void PrintfString(const char*, const char* name) { assert(!strcmp(name,"station")); }
};
struct BSSoundHandle { void Play(bool b) { assert(!b); ++sounds; } };
struct Audio {
    BSSoundHandle GetSoundHandleByEditorID(const char* s, unsigned f) {
        assert(!strcmp(s, "UIRadioSignalFound") && f == 0x100121);
        return {};
    }
} audio;
Audio* BSAudio_QInstance() { return &audio; }
void QueueUIMessage(BSStringT<char>&, int, const char*, int, float t, bool) { assert(t == 2); ++messages; }
void FalloutRadio_TunePipboyToStation(void* target, bool force) { assert(target == &a && !force); ++tunes; }
void FalloutRadio_UpdateStation(Station*) { ++updates; }
''')
    code.extend(line for line in body.splitlines() if line in (
        'unsigned int DAT_011dd430;', 'unsigned char DAT_011a179c = 1;'))
    assert body.count('FalloutRadio::UpdateStations(true);') == 2
    assert 'FalloutRadio::UpdateStations(update);' in body
    code.append(method(body, 'void __cdecl FalloutRadio::UpdateStations(bool abUpdateSignals)'))
    code.append(r'''
int main() {
    assert(!a.GetExteriorRadioReference() && a.GetRadioStationRange() == 0);
    assert(!a.GetRadioStationStaticPercent() && a.GetRadioRangeType() == 0);
    BSExtraData x{{}, {100.f, 2, 50.f, &external}}, y{{}, {100.f, 0, 0.f, nullptr}};
    a.m_Extra.record = &x;
    b.m_Extra.record = &y;
    assert(a.GetRadioRangeType() == 2 && !a.GetRadioStationRange() && !a.GetRadioStationStaticPercent());
    assert(!a.GetExteriorRadioReference());
    x.payload.m_iIntegerValue = 0;
    assert(a.GetExteriorRadioReference() == &external && a.GetRadioStationRange() == 100.f);
    assert(a.GetRadioStationStaticPercent() == 50.f);
    Station sa{}, sb{};
    sa.form = reinterpret_cast<BGSTalkingActivator*>(&a);
    sb.form = reinterpret_cast<BGSTalkingActivator*>(&b);
    auto* pa = &sa;
    auto* pb = &sb;
    DAT_011dd554.AddTail(pa);
    DAT_011dd554.AddTail(pb);
    auto& state = sa.station;
    state.signalFlags = 0xCAFE0101;
    state.reserved10 = 0x65;
    state.reserved12 = 0xA195;
    state.SetSignalPower(219);
    state.SetOutOfRange(true);
    assert(state.signalFlags == 0xCAFE0105 && state.signalPower == 219);
    DAT_011dd436 = 1;
    FalloutRadio::UpdateStations(true);
    assert(!scans && !updates);
    DAT_011dd436 = 0;
    FalloutRadio::UpdateStations(false);
    assert(!scans && updates == 2 && state.signalPower == 219 && DAT_011a179c);
    count = 2;
    b.off = true;
    FalloutRadio::UpdateStations(true);
    assert(scans == 1 && updates == 4 && !DAT_011a179c && !sounds && !messages);
    assert(state.signalPower == 50 && state.signalFlags == 0xCAFE0101);
    assert(state.reserved10 == 0x65 && state.reserved12 == 0xA195);
    // The second station keeps the first station's 50 percent override.
    assert(sb.station.signalPower == 25);
    pending = true;
    FalloutRadio::UpdateStations(true);
    assert(sounds == 1 && messages == 1);
    FalloutRadio::UpdateStations(true);
    assert(sounds == 1 && messages == 1);
    x.payload.m_fValueBeforeRadioReference = 0;
    DAT_011dd430 = reinterpret_cast<unsigned>(&sa);
    FalloutRadio::UpdateStations(true);
    assert(!DAT_011dd430 && tunes == 1 && sounds == 2 && messages == 2);
    assert(state.signalPower == 100 && sb.station.signalPower == 100);
    g_011dd580.value = .25f;
    FalloutRadio::UpdateStations(true);
    assert(state.signalPower == 100 && sb.station.signalPower == 50);
    count = 0;
    FalloutRadio::UpdateStations(true);
    assert(!state.signalPower && state.signalFlags == 0xCAFE0105);
    assert(!sb.station.signalPower && (sb.station.signalFlags & 4));
}
''')
    check('radio_signals', '\n'.join(code), headers=('include/RADIO_RANGE_TYPE.h',))


if __name__ == '__main__':
    run()
