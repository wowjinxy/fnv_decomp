"""Exercise the generated actor loops without running the AI threads or game."""
from test_x86_actor_stop import method, source
from test_x86_atomic_exchange import lock_support
from test_x86_pair_map import check
from x86_atomic_exchange import OWNER, EXTRA
from x86_process_phases import ACTOR, CALENDAR, FORM, FRAME, MAGIC, PROCESSES, WORKERS


def frame_lock():
    frame = source(FRAME)
    assert 'DAT_011f11a0' not in frame
    assert 'DAT_011f1180.BSSpinLock_Lock(0);' in frame
    assert 'DAT_011f1180.BSSpinLock_Unlock();' in frame
    start = frame.index('    ::g_processLists.kUpdateLock.Lock(0);')
    end = frame.index('    ::MemoryLevelManager_GetSingleton()->CheckMemoryLevel(true);', start)
    check('frame_process_lock', lock_support(source(OWNER), source(EXTRA)) + r'''
namespace FnvFrame { bool MenuMode, InPauseFade, ConsoleVisible; }
struct Setting { int value; int* Int() { return &value; } } g_011c3ea4;
struct FrameProcesses {
    char prefix[0x10320];
    RecursiveSpinLock kUpdateLock;
    void RunActorScripts();
    void UpdateFollowerTempList();
    void AfterMovement_008D0600(float, int);
} g_processLists;
static unsigned calls;
static void record(void* receiver, int id) {
    assert(receiver == &g_processLists);
    assert(g_processLists.kUpdateLock.m_uiRecursionCount == 2);
    calls = calls * 10 + id;
}
void FrameProcesses::AfterMovement_008D0600(float time, int flag) {
    assert(time == 0 && flag == 0);
    record(this,3);
}
void FrameProcesses::RunActorScripts() { record(this,1); }
void FrameProcesses::UpdateFollowerTempList() { record(this,5); }
struct Service {
    void FUN_009777a0() { record(this,2); }
    void ProcessLists_ChangeProcessLevelTempList() { record(this,4); }
};
static void runFrame(bool paused) {
''' + frame[start:end] + r'''
}
int main() {
    auto& lock = g_processLists.kUpdateLock;
    for (int flags = 0; flags < 32; ++flags) {
        calls = 0;
        g_011c3ea4.value = flags & 1;
        FnvFrame::MenuMode = flags & 2;
        FnvFrame::InPauseFade = flags & 4;
        FnvFrame::ConsoleVisible = flags & 8;
        lock.Lock(0);
        runFrame(flags & 16);
        assert(lock.m_uiRecursionCount == 1 && lock.m_uiOwningThreadID != 0);
        lock.Unlock();
        assert(!lock.m_uiOwningThreadID && !lock.m_uiRecursionCount);
        bool stop = (flags & 24) || (flags & 6) == 2;
        assert(calls == (stop ? 1u : (flags & 1 ? 12345u : 1245u)));
    }
}
''')


def run():
    frame_lock()
    s = source(PROCESSES)
    workers = source(WORKERS)
    for call in ('RunActorUpdates()', 'ProcessLists_RunActorMagicUpdates()',
                 'ProcessLists_RunActorAnimationUpdates()', 'AfterMovement_008D0600(0.0f, 0)'):
        assert workers.count('::g_processLists.' + call + ';') == 2
    assert workers.count('::g_processLists.kUpdateLock.Lock(0);') == 3
    assert workers.count('::g_processLists.kUpdateLock.Unlock();') == 3
    assert '::g_processLists.AfterMovement_008D0600(0.0f, 0);' in source(FRAME)
    methods = '\n'.join(method(s, prefix) for prefix in (
        'void ProcessLists::RunActorScripts()',
        'void ProcessLists::RunActorUpdates()', 'void ProcessLists::AfterMovement_008D0600(',
        'void ProcessLists::ProcessLists_RunActorAnimationUpdates()',
        'void ProcessLists::ProcessLists_RunActorMagicUpdates()',
        'float ProcessLists::ProcessLists_GetSystemTimeClock()'))
    methods += '\n' + method(source(CALENDAR), 'bool FnvProcessCache::HasCachedFlag(')
    methods += '\n' + method(source(FORM), 'bool TESForm::IsStillLoading() const')
    methods += '\n' + method(source(ACTOR), 'float Actor::GetFatigue()')
    check('process_phases', r'''
#include <cassert>
#include "fnv_actor_cache.h"
#include "ActorValue.h"
struct TESForm {
    unsigned iFormFlags = 0;
    bool IsStillLoading() const;
    bool IsDeleted() const { return iFormFlags & 0x20; }
    bool GetDisabled() const { return iFormFlags & 0x800; }
};
struct TESObjectCELL { unsigned char cCellState; };
struct TESObjectREFR : TESForm {
    TESObjectCELL* cell = nullptr;
    int scripts = 0;
    unsigned* shorten = nullptr;
    bool TESObjectREFR_RunScript() {
        ++scripts;
        if (shorten) *shorten = 3;
        return false;
    }
    TESObjectCELL* GetParentCell() { return cell; }
};
struct MobileObject : TESObjectREFR {
    bool node = true;
    int animation = 0, ordinary = 0;
    virtual bool IsActor() { return false; }
    bool GetNiNode() { return node; }
    void Unk_9A(float f) { assert(f == 0); ++animation; }
    void Update(float f) { assert(f == 0); ++ordinary; }
};
struct ActorValueOwner {
    virtual float GetCurrentActorValue(ActorValue::Index id) { assert(id == 22); return 7.25f; }
};
struct Actor : MobileObject, ActorValueOwner {
    bool bProcessMe = true;
    int magic = 0;
    bool IsActor() override { return true; }
    void ConfigureActorState(bool a, bool b) { assert(!a && !b); ++magic; }
    float GetFatigue();
};
enum PROCESS_TYPE { PROCESS_TYPE_PROCESS_TYPE_HIGH = 0 };
struct Array {
    MobileObject* slots[5];
    unsigned end = 4;
    unsigned GetHead(PROCESS_TYPE t) { assert(!t); return 1; }
    unsigned GetTail(PROCESS_TYPE t) { assert(!t); return end; }
    MobileObject* GetItem(unsigned i) { assert(i >= 1 && i < end); return slots[i]; }
};
float DAT_011e0e2c;
struct ProcessLists {
    Array m_kMobileObjectProcessList;
    void RunActorScripts();
    void ProcessLists_RunActorAnimationUpdates();
    void ProcessLists_RunActorMagicUpdates();
    void AfterMovement_008D0600(float, int);
    void RunActorUpdates();
    float ProcessLists_GetSystemTimeClock();
};
''' + methods + r'''
int main() {
    Actor a, outside;
    MobileObject other;
    TESObjectCELL cell{6};
    ProcessLists lists{{{&outside, nullptr, &other, &a, &outside}}};
    DAT_011e0e2c = 12.5f;
    assert(lists.ProcessLists_GetSystemTimeClock() == 12.5f);
    assert(a.GetFatigue() == 7.25f);
    for (unsigned bits = 0; bits < 128; ++bits) {
        a.cell = bits & 1 ? &cell : nullptr;
        cell.cCellState = bits & 2 ? 6 : 5;
        a.node = bits & 4;
        a.bProcessMe = bits & 8;
        a.iFormFlags = (bits & 16 ? 0x20 : 0) | (bits & 32 ? 0x800 : 0) | (bits & 64 ? 2 : 0);
        a.animation = a.magic = a.ordinary = 0;
        lists.ProcessLists_RunActorAnimationUpdates();
        lists.ProcessLists_RunActorMagicUpdates();
        lists.AfterMovement_008D0600(0.0f, 0);
        lists.RunActorUpdates();
        assert(a.animation == int((bits & 63) == 15));
        assert(a.magic == 1 && a.ordinary == int(a.bProcessMe));
        assert(!a.IsStillLoading());
    }
    a.iFormFlags = 0x200000;
    assert(a.IsStillLoading());
    lists.RunActorScripts();
    assert(a.scripts == 1 && !other.scripts && !outside.scripts);
    Actor first;
    auto& arr = lists.m_kMobileObjectProcessList;
    arr.slots[1] = &first;
    lists.RunActorScripts();
    assert(first.scripts == 1 && a.scripts == 2);
    first.shorten = &arr.end;
    lists.RunActorScripts();
    assert(first.scripts == 2 && a.scripts == 2 && arr.end == 3);
    lists.m_kMobileObjectProcessList.end = 1;
    lists.RunActorScripts();
    assert(first.scripts == 2 && a.scripts == 2 && !outside.scripts && !other.scripts);
    lists.ProcessLists_RunActorMagicUpdates();
    assert(a.magic == 1 && !outside.magic && !outside.animation && !outside.ordinary);
    assert(!other.animation && !other.ordinary);
    FnvProcessCache p{};
    assert(!p.HasCachedFlag(0x10000000));
    FnvCachedValues values{};
    p.values = &values;
    values.valid = 0x50000000;
    assert(p.HasCachedFlag(0x10000000) && !p.HasCachedFlag(0x20000000));
    assert(p.HasCachedFlag(0x60000000) && !p.HasCachedFlag(0));
    assert(values.valid == 0x50000000);
}
''')
    # PC 008C3C40: isolate just the time calculation before dispatch. The
    # fixed step is single precision, and the upper bound is *strict*.
    magic = method(source(MAGIC), 'void Actor::ConfigureActorState(')
    clock = magic[magic.index('    float context ='):magic.index('    if (pCurrentProcess)')]
    check('magic_clock', r'''
#include <cassert>
#include <cmath>
namespace FnvTime { float Scale() { return 30.0f; } }
struct Clock {
    float time;
    float ProcessLists_GetSystemTimeClock() { return time; }
} g_processLists;
float elapsed(float& fLastUpdate, bool first = false, bool second = false) {
''' + clock + r'''
    return context;
}
int main() {
    float last = 3.0f;
    g_processLists.time = 4.5f;
    assert(elapsed(last) == 1.5f && last == 3.0f);
    assert(elapsed(last, true, true) == 120.0f);
    assert(elapsed(last, false, true) == 0.001f);
    g_processLists.time = 0.3f;
    assert(elapsed(last) == 0.0f && last == 0.3f);
    g_processLists.time = std::nextafter(0.3f, 0.0f);
    assert(elapsed(last) == g_processLists.time && last == 0.0f);
    last = -1.0f;
    g_processLists.time = 1.0f;
    assert(elapsed(last) == 0.0f && last == 1.0f);
}
''')


if __name__ == '__main__':
    run()
