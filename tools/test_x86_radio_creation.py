"""Exercise Win32 station and receiver lifetime with isolated world/audio observers."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_radio_stations import RADIO
from x86_script_locals import LISTS


def run():
    header = source('include/FalloutRadio.h')
    body = source(RADIO)
    lists = source(LISTS)
    code = [r'''
#include <cassert>
#include <cstring>
#include <cstddef>
#include <new>
#include "BSSimpleList.h"
''', lists[lists.index('template <class T> BSSimpleList<T>::BSSimpleList()'):lists.index('#include <windows.h>')],
    r'''
struct Conversation {};
struct BGSLoadGameBuffer;
struct BSSoundHandle {
    unsigned calls = 0, pad[2];
    void Stop() { calls = 10 * calls + 1; }
    void Release() { calls = 10 * calls + 2; }
};
struct TESForm {
    unsigned type;
    unsigned GetFormType() const { return type; }
};
struct TESBoundObject : TESForm {
    bool continuous;
    bool Unk_2D() { return continuous; }
};
struct TESObjectACTI : TESBoundObject {
    unsigned char gap[0x84 - sizeof(TESBoundObject)];
    TESBoundObject* m_pTalkingActivator;
};
struct TESObjectREFR {
    TESBoundObject* base;
    bool actor;
    bool IsActor() { return actor; }
    TESBoundObject* GetObjectReference() { return base; }
    bool GetDisabled() { return false; }
    unsigned GetRadioRangeType() { return 0; }
};
int refresh, releases, ticks, rolls;
struct FalloutRadio {
    static void RefreshRadioReceivers(bool all) { assert(!all); ++refresh; }
''', header[header.index('    class RadioReceiver'):header.index('    static bool __cdecl SetRadioEnabled')].replace(
        '        ~RadioStationState();', '''        static void operator delete(void* ptr) { ++releases; ::operator delete(ptr); }
        ~RadioStationState();'''), r'''
};
using Receiver = FalloutRadio::RadioReceiver;
using Station = FalloutRadio::RadioStationState;
static_assert(offsetof(Receiver,flag1F)==0x1f);
static_assert(offsetof(TESObjectACTI,m_pTalkingActivator)==0x84);
static_assert(sizeof(Station)==0x24);
BSSimpleList<Station*> DAT_011dd554;
BSSimpleList<Receiver*> DAT_011dd58c;
unsigned char DAT_011dd436;
TESObjectREFR* _g_thePlayer;
TESObjectREFR* available;
struct BGSTalkingActivator {
    static void FindRadioStations(TESObjectREFR* ref, BSSimpleList<TESObjectREFR*>* out, void*) {
        assert(ref && ref != _g_thePlayer);
        if (available) out->AddHead(available);
    }
};
void DebugBreak() { assert(false); }
struct Audio {
    unsigned GetSynchTime() { ++ticks; return 25; }
} audio;
Audio* BSAudio_QInstance() { return &audio; }
unsigned GetRandomNumberInRange(int a, int b) {
    assert(a==0 && b==30000 && ticks>rolls);
    ++rolls;
    return 50;
}
''', method(body,'FalloutRadio::RadioStationState::RadioStationState()'),
    method(source('tools/x64/fnv_native_radio_cleanup.inl'), 'FalloutRadio::RadioStationState::~RadioStationState()'),
    body[body.index('static_assert(offsetof(FalloutRadio::RadioConversation, lastSignalPower)'):
         body.index('class SettingString\n')]]
    for sig in ('static TESBoundObject* RadioStationBase(TESBoundObject* base)\n{',
                'extern "C" void* __cdecl FalloutRadio_GetRadioRefrForStation(void* requested',
                'FalloutRadio::RadioStationState* __cdecl FalloutRadio_GetActiveStation(TESBoundObject* requested)',
                'FalloutRadio::RadioReceiver* __cdecl FalloutRadio_GetActiveReceiver(TESObjectREFR* apRequestedReceiver)'):
        code.append(method(body, sig))
    code.extend(['namespace fnv_00832cb0 {', method(body, 'FalloutRadio::RadioStationState* CreateRadioStationState(TESObjectREFR* a1,'), '}'])
    for sig in ('void FalloutRadio_ActivateRadio(TESObjectREFR*', 'void FalloutRadio_EnableNPCRadio(TESObjectREFR*',
                'void __cdecl FalloutRadio_DisableNPCRadio(TESObjectREFR*'):
        code.append(method(body, sig))
    code.append(r'''
int main() {
    using fnv_00832cb0::CreateRadioStationState;
    alignas(Station) unsigned char storage[sizeof(Station)];
    memset(storage, 0x63, sizeof storage);
    auto* blank = ::new (storage) Station();
    for (int i=0; i<sizeof storage; ++i)
        assert(storage[i]==(i<4 || (i>=0x14 && i<0x18) ? 0x63 : 0));
    blank->~RadioStationState();
    TESObjectACTI act{};
    act.type=0x15;
    TESBoundObject base{0x16,true}, npc{0x2a,false}, invalid{7,false};
    TESObjectREFR source{&act}, actor{&npc,true}, target{&base}, other{&invalid}, missing{};
    assert(!CreateRadioStationState(nullptr,nullptr) && !releases);
    assert(!CreateRadioStationState(&source,nullptr) && releases==1);
    act.m_pTalkingActivator=&base;
    assert(!CreateRadioStationState(&source,nullptr) && releases==2);
    assert(!CreateRadioStationState(&actor,&missing) && releases==3);
    assert(!CreateRadioStationState(&actor,&target) && releases==4);
    assert(!CreateRadioStationState(&other,nullptr) && releases==5);
    assert(!CreateRadioStationState(&actor,nullptr) && releases==6);
    assert(!ticks && !rolls && DAT_011dd554.IsEmpty());
    available=&target;
    DAT_011dd436=1;
    FalloutRadio_ActivateRadio(&source,true);
    FalloutRadio_EnableNPCRadio(&actor,&target);
    assert(DAT_011dd58c.IsEmpty() && DAT_011dd554.IsEmpty());
    DAT_011dd436=0;
    FalloutRadio_ActivateRadio(&source,true);
    auto* station=DAT_011dd554.GetItem();
    auto* rec=FalloutRadio_GetActiveReceiver(&source);
    assert(station && station->form==&target && rec && station->receivers.GetItem()==rec);
    auto& st=station->station;
    assert(st.state==1 && st.nextUpdate==25u-50u && st.signalFlags==0x33);
    assert(st.lastSignalPower==100 && st.signalPower==100);
    assert(rec->active && rec->flag1D && !rec->flag1F);
    rec->reserved1E=0x65;
    FalloutRadio_ActivateRadio(&source,true);
    assert(!station->receivers.GetNext() && !DAT_011dd58c.GetNext());
    FalloutRadio_EnableNPCRadio(&actor,&target);
    auto* n=FalloutRadio_GetActiveReceiver(&actor);
    assert(n && n!=rec && n->flag1F && n->active && station->receivers.GetItem()==n);
    assert(FalloutRadio_GetActiveReceiver(&source)==rec && rolls==1);
    FalloutRadio_DisableNPCRadio(&actor);
    assert(!n->active && !n->form && n->sound.calls==12 && !n->secondarySound.calls);
    FalloutRadio_ActivateRadio(&source,false);
    assert(!rec->active && rec->reserved1E==0x65 && refresh==1);
    assert(rec->sound.calls==12 && rec->secondarySound.calls==12);
    FalloutRadio_ActivateRadio(&source,false);
    assert(refresh==1);
    base.continuous=false;
    auto* placed=CreateRadioStationState(&target,nullptr);
    auto* fromActor=CreateRadioStationState(&actor,&target);
    assert(placed && fromActor && placed->form==&target && fromActor->form==&target);
    assert(placed->station.signalFlags==2 && fromActor->station.signalFlags==2);
    assert(DAT_011dd554.GetItem()==fromActor && DAT_011dd554.GetNext()->GetItem()==placed);
    DAT_011dd554.RemoveAll();
    DAT_011dd58c.RemoveAll();
    delete fromActor;
    delete placed;
    delete station;
    assert(releases==9 && rec->sound.calls==12);
    delete n;
    delete rec;
}
''')
    check('radio_creation', '\n'.join(code))


if __name__ == '__main__':
    run()
