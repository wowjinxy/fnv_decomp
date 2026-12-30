"""Exercise production UpdateStation receiver loops with isolated sound handles."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_radio_stations import RADIO
from x86_script_locals import LISTS


def run():
    header = source('include/FalloutRadio.h')
    lists = source(LISTS)
    body = method(source(RADIO), 'void __cdecl FalloutRadio_UpdateStation(FalloutRadio::RadioStationState* pStation)\n{')
    code = [r'''
#include <cassert>
#include <cstddef>
#include "BSSimpleList.h"
''', lists[lists.index('template <class T> BSSimpleList<T>::BSSimpleList()'):lists.index('#include <windows.h>')],
    r'''
struct BSSoundHandle {
    unsigned id, calls, other;
    void Record(unsigned n) { calls = 10*calls + n; }
    bool IsValid() { return id != 0; }
    void Stop() { Record(1); }
    void Release() { Record(2); }
    void Pause() { Record(3); }
    void Play(int arg) { assert(!arg); Record(4); }
    void SetVolume(float v) { assert(v==0); Record(5); }
};
struct Conversation;
struct BGSLoadGameBuffer;
struct TESSound {};
struct Base { virtual ~Base() = default; };
struct TESObjectACTI : Base { TESSound* pRadioTemplate = nullptr; };
struct Cell {
    void* world;
    bool inside;
    bool IsInterior() { return inside; }
};
struct TESObjectREFR {
    Base* base;
    Cell* cell;
    Base* GetObjectReference() { return base; }
    Cell* GetParentCell() { return cell; }
    void* GetParentWorldSpace() { return cell->world; }
};
TESObjectREFR* _g_thePlayer;
struct FalloutRadio {
public:
''', header[header.index('    class RadioReceiver'):header.index('    static bool __cdecl SetRadioEnabled')],
    r'''
};
using Station = FalloutRadio::RadioStationState;
using Receiver = FalloutRadio::RadioReceiver;
Station::~RadioStationState() {}
static_assert(sizeof(Receiver)==32 && offsetof(Receiver, flag1D)==0x1d);
''', method(source(RADIO), 'FalloutRadio::RadioStationState::RadioStationState()'),
        method(source(RADIO), 'void __cdecl FalloutRadio_SoundCompletionCallback('), r'''
TESSound* DAT_011dd440;
TESSound* select(Station* pStation) {
''', body[body.index('    TESSound* aData ='):body.index('    if (aDone || aTag || bVal)')],
    r'''
    return aData;
}
void controls(Station* pStation, bool aDone, bool aTag, bool bVal) {
''', body[body.index('        auto* it = &pStation->receivers;'):body.index('        if (bCurrentVal)')],
    r'''
}
void checkCell(Station* pStation) {
    auto* aNext = &pStation->receivers;
''', body[body.index('        if ((static_cast<TESObjectREFR*>'):body.index('        if (aNext->GetItem() && aNext->GetItem()->sound.IsValid())')],
    r'''
}
int main() {
    Station station{};
    Station* p = &station;
    void (__cdecl *complete)(void*, bool) = FalloutRadio_SoundCompletionCallback;
    p->station.nextUpdate = 0xdeadbeef;
    p->station.state = 98;
    p->station.lastSignalPower = 51;
    complete(nullptr,false);
    complete(p,true);
    assert(p->station.state==98);
    complete(p,false);
    assert(p->station.state==1 && p->station.nextUpdate==0xdeadbeef && p->station.lastSignalPower==51);
    TESSound fallback, specific;
    DAT_011dd440 = &fallback;
    Base other;
    TESObjectACTI act;
    TESObjectREFR source{&other};
    p->form = &source;
    assert(select(p)==&fallback);
    source.base = &act;
    assert(select(p)==&fallback);
    act.pRadioTemplate=&specific;
    assert(select(p)==&specific);
    controls(p,true,true,true);
    Cell a{&act,false}, b{&act,false};
    TESObjectREFR player{nullptr,&a}, placed{nullptr,&b};
    _g_thePlayer=&player;
    Receiver x{&placed,{1},{2},1,0x75}, y{nullptr,{3},{4},0,0x16}, z{nullptr,{0},{5},1,0xff};
    Receiver *xp=&x, *yp=&y, *zp=&z;
    p->receivers.AddHead(zp);
    p->receivers.AddHead(yp);
    p->receivers.AddHead(xp);
    controls(p,false,false,true);
    assert(x.sound.calls==4 && x.secondarySound.calls==4 && !y.sound.calls && !z.secondarySound.calls);
    controls(p,false,true,true);
    assert(x.sound.calls==43 && y.secondarySound.calls==3);
    controls(p,true,true,true);
    assert(x.sound.calls==4312 && x.secondarySound.calls==4312);
    assert(y.sound.calls==312 && y.secondarySound.calls==312);
    assert(!z.sound.calls && !z.secondarySound.calls);
    checkCell(p);
    assert(x.active && x.sound.calls==4312);
    b.world = &other;
    checkCell(p);
    assert(!x.active && x.sound.calls==43125);
    a.world = b.world = nullptr;
    a.inside = b.inside = true;
    x.active = 1;
    checkCell(p);
    assert(!x.active && x.sound.calls==431255);
    placed.cell = &a;
    x.active = 1;
    checkCell(p);
    assert(x.active && x.flag1D==0x75 && y.flag1D==0x16 && z.flag1D==0xff);
    assert(p->receivers.GetItem()==&x && p->receivers.GetNext()->GetItem()==&y);
}
''']
    check('radio_receivers', '\n'.join(code))


if __name__ == '__main__':
    run()
