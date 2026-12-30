"""PC 00464e50: list ordering, warning state and two distinct destruction paths."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    unit = source('src/fallout_shared/tesdatahandler.cpp')
    stage = source('src/staging/blk_00440000_od.cpp')
    native = (ROOT / 'tools/x64/fnv_native_tes_data_handler.inl').read_text()
    assert 'DAT_011c54b9 = 0;' in method(unit, 'bool TESDataHandler::CompileFiles(')
    check('bad_forms', '\n'.join([r'''
#include <cstddef>
#include <cassert>
#include <initializer_list>
#include <cstring>
#include "fnv_native_allocator.h"
#include "NiTPointerList.h"
#include "NiTListItem.h"

class TESForm {
public:
    unsigned id;
    TESForm(unsigned value) : id(value) {}
    virtual ~TESForm();
};
class TESDataHandler {
public:
    class BadFormList : public NiTPointerList<TESForm*> {
    public:
        BadFormList();
        ~BadFormList();
        void AddHead(TESForm*);
        void ReleaseNodes();
    };
    unsigned char pad[0x1FC];
    BadFormList listBadForms[1];
    unsigned char gap[0x61D - 0x208];
    bool bClearingData;
    unsigned char guard;
    void SetClearingData(bool);
    bool TESDataHandler_GetClearingData();
    void CleanUpBadForms();
};
static TESDataHandler* active;
static unsigned warnings, destroyed;
''',
        next(line for line in unit.splitlines() if line.startswith('extern "C" { unsigned char DAT_01202d63')),
        next(line for line in unit.splitlines() if line.startswith('bool DAT_011c54b9 =')),
        method(unit, 'void MessageHandler_ForceNextWarningToDisplay()\n{'),
        method(native, 'TESDataHandler::BadFormList::BadFormList()'),
        method(native, 'TESDataHandler::BadFormList::~BadFormList()'),
        next(line for line in native.splitlines() if line.startswith('bool TESDataHandler::TESDataHandler_GetClearingData()')),
        method(stage, 'void TESDataHandler::SetClearingData(bool value)'),
        'template<> ' + method(unit, 'void* NiTPointerListBase<NiTPointerAllocator<unsigned int>, TESForm*>::FindPos('),
        r'''
int Warning(const char* message, ...) {
    assert(DAT_01202d63 == 1 && strstr(message, "MASTERFILE: Invalid forms"));
    ++warnings;
    return 0;
}
#include "fnv_win32_bad_forms.inl"

TESForm::~TESForm() {
    if (active) {
        assert(active->bClearingData && active->guard == 0x5A);
        auto& list = active->listBadForms[0];
        assert(list.m_kItemCount.m_uiCount == 3);
        assert(list.m_pkHead && list.m_pkTail && list.m_pkHead->m_pkNext->m_pkNext == list.m_pkTail);
    }
    destroyed = 10 * destroyed + id;
}

int main() {
    assert(!DAT_011c54b9 && !DAT_01202d63);
    assert(FnvMemory::Initialize());
    for (bool initial : {false, true}) {
        TESDataHandler handler{};
        handler.guard = 0x5A;
        handler.SetClearingData(initial);
        handler.gap[sizeof(handler.gap)-1] = 0xAC;
        active = &handler;
        warnings = destroyed = 0;
        DAT_011c54b9 = true;
        DAT_01202d63 = 0;
        handler.CleanUpBadForms();
        assert(!warnings && !destroyed && handler.bClearingData == initial);
        auto& list = handler.listBadForms[0];
        auto* a = new TESForm(1);
        auto* b = new TESForm(2);
        list.AddHead(a);
        list.AddHead(nullptr);
        list.AddHead(b);
        auto* head = list.m_pkHead;
        auto* last = list.m_pkTail;
        assert(head->m_element == b && last->m_element == a);
        assert(!head->m_pkPrev && !last->m_pkNext && last->m_pkPrev == head->m_pkNext);
        assert(list.FindPos(a, nullptr) == last && !list.FindPos(b, last));
        assert(list.FindPos(b, nullptr) == head && FnvMemory::Size(head) >= 12);
        handler.CleanUpBadForms();
        assert(warnings == 1 && !destroyed && handler.bClearingData == initial);
        assert(list.m_pkHead == head && list.m_pkTail == last);
        DAT_011c54b9 = false;
        handler.CleanUpBadForms();
        assert(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount);
        assert(destroyed == 21 && handler.bClearingData == initial);
        assert(handler.guard == 0x5A && handler.gap[sizeof(handler.gap)-1] == 0xAC);
        handler.CleanUpBadForms();
        assert(destroyed == 21 && warnings == 1);
        active = nullptr;
        auto* survivor = new TESForm(3);
        {
            TESDataHandler::BadFormList detached;
            detached.AddHead(survivor);
        }
        assert(destroyed == 21 && survivor->id == 3);
        delete survivor;
        assert(destroyed == 213);
    }
}
''']), native_allocator=True, companions=['#include "fnv_native_global_new.cpp"'])


if __name__ == '__main__':
    run()
