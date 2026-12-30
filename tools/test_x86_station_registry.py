"""Use the emitted registry, registration preamble, station predicates and list."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_script_locals import LISTS
from x86_station_registry import ACTIVATOR, GLOBALS, HANDLER, OWNER, REF


def run():
    activator, lists = source(ACTIVATOR), source(LISTS)
    glob = source(GLOBALS)
    assert glob.count(OWNER) == 1 and 'g_011c8264' not in glob
    assert 'BGSTalkingActivator::ClearRadioStationList();' in source(HANDLER)
    init = source(REF).split('void InitReference::TESObjectREFR_InitItem()\n{')[1]
    init = init[:init.index('    int previousDebug = MessageHandler_QWarningCount();')]
    check('station_registry', '\n'.join([r'''
#include <cassert>
#include <cstddef>
#include "BSSimpleList.h"
''', lists[lists.index('template <class T> BSSimpleList<T>::BSSimpleList()'):lists.index('#include <windows.h>')],
        r'''
struct TESForm {
    unsigned type, calls, iFormFlags;
    int GetFormType() { return type; }
    bool GetInitialized() const;
    bool IsRadioStationObject();
};
static int destroyed;
struct TESObjectREFR : TESForm {
    TESForm* base;
    TESForm* GetObjectReference() { ++calls; return base; }
    ~TESObjectREFR() { ++destroyed; }
};
struct BGSTalkingActivator : TESForm {
    bool IsRadioStation();
    static bool IsRadioStation(TESForm*, unsigned);
    static BSSimpleList<TESObjectREFR*> ms_kRadioStations;
    static void AddRadioStation(TESObjectREFR*);
    static void ClearRadioStationList();
};
struct InitReference : TESObjectREFR {
    void registerRadio() {
''', init, '    }\n};', OWNER,
        method(source('src/fallout_shared/bgsdehydration.cpp'), 'bool TESForm::GetInitialized() const'),
        method(activator, 'bool TESForm::IsRadioStationObject()'),
        method(activator, 'bool BGSTalkingActivator::IsRadioStation()'),
        method(activator, 'bool BGSTalkingActivator::IsRadioStation(TESForm*'),
        method(activator, 'void BGSTalkingActivator::AddRadioStation('),
        method(activator, 'void BGSTalkingActivator::ClearRadioStationList()'), r'''
int main() {
    using Radio = BGSTalkingActivator;
    auto& stations = Radio::ms_kRadioStations;
    assert(stations.IsEmpty());
    Radio::AddRadioStation(nullptr);
    InitReference a{}, b{};
    Radio form{};
    a.registerRadio();
    assert(a.calls == 1 && stations.IsEmpty());
    a.base = b.base = &form;
    for (unsigned flag = 1; flag; flag <<= 1) {
        form.type = 0x16;
        form.iFormFlags = flag;
        assert(Radio::IsRadioStation(&form, 0) == (flag == 0x20000));
        form.type = 0x15;
        assert(!Radio::IsRadioStation(&form, 0));
    }
    form = {0x16, 0, 0x20000};
    a.iFormFlags = 8;
    a.registerRadio();
    assert(a.calls == 1 && stations.IsEmpty());
    a.iFormFlags = ~8u;
    for (int i=0; i<3; ++i) {
        a.registerRadio();
        b.registerRadio();
        a.registerRadio();
        assert(stations.GetItem() == &a && stations.GetNext()->GetItem() == &b);
        assert(stations.GetNext()->GetNext()->GetItem() == &a);
        assert(!stations.GetNext()->GetNext()->GetNext());
        Radio::ClearRadioStationList();
        Radio::ClearRadioStationList();
        assert(stations.IsEmpty() && !destroyed);
    }
    assert(a.calls == 13 && b.calls == 6);
}
''']))


if __name__ == '__main__':
    run()
