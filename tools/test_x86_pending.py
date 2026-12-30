"""Real Win32 queue, station lookup and list bodies; isolated engine endpoints."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_script_locals import SCRIPT, LISTS
from x86_radio_stations import RADIO


def run():
    s = source(SCRIPT)
    lists = source(LISTS)
    radio = source(RADIO)
    code = [r'''
#include <cassert>
#include <cmath>
#include <vector>
#include "fnv_win32_critical_section.h"
#include "fnv_win32_pending.h"
#include "BSSimpleList.h"
''', lists[lists.index('template <class T> BSSimpleList<T>::BSSimpleList()'):lists.index('#include <windows.h>')],
            method(lists, 'template<class T> void RemoveSourceItem('),
            method(lists, 'template<> bool BSSimpleList<TESObjectREFR*>::IsInList('),
            method(lists, 'template<> void BSSimpleList<TESObjectREFR*>::Remove(')]
    code.append(r'''
struct BSFadeNode {
    bool visible;
    bool IsVisible() { return visible; }
};
struct NiNode {
    BSFadeNode* fade;
    BSFadeNode* IsFadeNode() { return fade; }
};
int destroyed;
struct Form { virtual ~Form() {} };
struct TESObjectREFR : Form {
    unsigned id = 0;
    int enabled = 0, disabled = 0;
    NiNode* node = nullptr;
    void* base = nullptr;
    NiNode* GetNiNode() { return node; }
    void* GetObjectReference() { return base; }
    void TESObjectREFR_Disable() { ++disabled; }
    ~TESObjectREFR() { if (id) ++destroyed; }
    static std::vector<void*> allocated;
    static void* operator new(size_t n) {
        void* p = ::operator new(n);
        allocated.push_back(p);
        return p;
    }
    static void operator delete(void* p) {
        for (auto& address : allocated) if (address == p) address = nullptr;
        ::operator delete(p);
    }
};
std::vector<void*> TESObjectREFR::allocated;
TESObjectREFR* registry[8]{};
TESObjectREFR* _g_thePlayer;
Form* _GetFormByNumericID(unsigned id) { return registry[id]; }
using List = BSSimpleList<TESObjectREFR*>;
List g_011caca8, g_011cac98, g_011cacb8, g_011cace8;
FnvWin32CriticalSection g_011cacf8;
void TESObjectREFR_Enable(TESObjectREFR* ref) {
    assert(!FnvPending::IsEnabled(ref));
    ++ref->enabled;
}
struct BGSSaveFormBuffer {
    std::vector<unsigned> words;
    unsigned StartVariableSizedValue() { words.push_back(0); return words.size()-1; }
    void SaveVariableSizedValue_00865ff0(unsigned count, unsigned offset) { words[offset] = count; }
    void FUN_00865df0(TESObjectREFR* p, int flags) { assert(!flags); words.push_back(p->id); }
};
using BGSSaveFormBuffer_Write = BGSSaveFormBuffer;
struct BGSLoadFormBuffer {
    const std::vector<unsigned>& words;
    unsigned pos = 0;
    unsigned ReadElementCount() { return words.at(pos++); }
    unsigned ReadFormIdentifier() { return words.at(pos++); }
};
TESObjectREFR* seen;
struct BGSTalkingActivator {
    static void FindRadioStations(TESObjectREFR* ref, List* list, BSSimpleList<float>* d) {
        assert(!d);
        seen = ref;
        for (int i = 1; i < 4; ++i) list->AddTail(registry[i]);
    }
};
''')
    for sig in ('void __cdecl FnvPending::Enable(', 'void __cdecl FnvPending::Disable(',
                'bool __cdecl FnvPending::IsEnabled(', 'bool __cdecl FnvPending::IsDisabled(',
                'bool __cdecl FnvPending::IsFading(', 'void __cdecl FnvPending::Remove(',
                'void Script_RunDelayedScriptActionsOnReferences()', 'void __cdecl Script_RevertPendingReferences()',
                'void __cdecl WriteReferenceLists(', 'void __cdecl LoadReferenceLists('):
        code.append(method(s, sig))
    code.append(method(radio, 'extern "C" void* __cdecl FalloutRadio_GetRadioRefrForStation('))
    code.append(r'''
int main() {
    using namespace FnvPending;
    BSSimpleList<float> distances;
    float zero = -0.0f, a = -1, b = 2.5f;
    distances.AddHead(zero);
    assert(!distances.GetItem() && !distances.GetNext());
    distances.AddHead(a);
    distances.AddHead(zero);
    distances.AddHead(b);
    assert(distances.GetItem() == b && distances.GetNext()->GetItem() == a);
    assert(!distances.GetNext()->GetNext());
    distances.RemoveAll();
    assert(!distances.GetNext() && !distances.GetItem());
    TESObjectREFR p, q, r;
    registry[1] = &p; registry[2] = &q; registry[3] = &r;
    p.id = 1; q.id = 2; r.id = 3;
    _g_thePlayer = &r;
    p.base = &a; q.base = r.base = &b;
    assert(FalloutRadio_GetRadioRefrForStation(&b, nullptr) == &q && seen == &r);
    assert(FalloutRadio_GetRadioRefrForStation(&a, &q) == &p && seen == &q);
    assert(!FalloutRadio_GetRadioRefrForStation(&zero, &p));
    p.base = nullptr;
    assert(!FalloutRadio_GetRadioRefrForStation(&b, nullptr) && !destroyed);
    Enable(nullptr);
    Disable(nullptr, true);
    assert(!IsEnabled(nullptr) && !IsDisabled(nullptr) && !IsFading(nullptr));
    Enable(&p); Enable(&q); Enable(&p);
    assert(g_011caca8.GetItem() == &q && !g_011caca8.GetNext()->GetNext());
    Disable(&p, false); Disable(&p, false);
    assert(IsDisabled(&p) && !IsEnabled(&p) && !g_011cac98.GetNext());
    Enable(&p);
    assert(!IsDisabled(&p) && IsEnabled(&p));
    Disable(&q, false);
    Disable(&r, true); Disable(&r, true);
    assert(IsFading(&r) && !IsDisabled(&r) && !g_011cace8.GetNext());
    auto* gone = new TESObjectREFR;
    registry[4] = gone;
    gone->id = 4;
    g_011cacb8.AddHead(gone);
    BGSSaveFormBuffer saved;
    WriteReferenceLists(&saved);
    assert((saved.words == std::vector<unsigned>{1,1,1,2,1,4,1,3}));
    Remove(&p); Remove(&r); Remove(gone);
    assert(!IsEnabled(&p) && !IsFading(&r) && g_011cacb8.IsEmpty());
    Script_RevertPendingReferences();
    assert(!IsDisabled(&q) && !destroyed);
    BGSLoadFormBuffer in{saved.words};
    LoadReferenceLists(&in);
    assert(in.pos == 8 && IsEnabled(&p) && IsDisabled(&q) && IsFading(&r));
    BSFadeNode fade{true};
    NiNode node{&fade};
    r.node = &node;
    Script_RunDelayedScriptActionsOnReferences();
    assert(p.enabled == 1 && q.disabled == 1 && !r.disabled && IsFading(&r));
    assert(destroyed == 1 && g_011cacb8.IsEmpty());
    fade.visible = false;
    Script_RunDelayedScriptActionsOnReferences();
    assert(!IsFading(&r) && r.disabled == 1 && p.enabled == 1 && q.disabled == 1);
    // Only the test recovers the four pre-lookup allocations made by the PC loader.
    assert(TESObjectREFR::allocated.size() == 5);
    for (void* block : TESObjectREFR::allocated) delete static_cast<TESObjectREFR*>(block);
    assert(destroyed == 1);
}
''')
    check('pending_radio', '\n'.join(code))


if __name__ == '__main__':
    run()
