"""Win32 self-damage: one live map for immediate and queued dispatch."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_damage_map import INIT, OWNER, TASK


def run():
    init, owner, task = map(source, (INIT, OWNER, TASK))
    semaphore = source('tools/x64/fnv_native_oei_io.cpp')
    singleton = source('src/fallout_shared/extradatalist.cpp')
    end = 'SelfDamageMap g_011c4104(37);'
    begin = task.rindex('    case 13: {', 0, task.index('struct DamageRequestState'))
    code = '\n'.join([
        r'''
#include <cassert>
#include "fnv_x64.h"
#include "fnv_native_tasks.inl"
#include "fnv_win32_damage_map.h"
struct TESForm {
    bool disabled, deleted, actor;
    bool GetDisabled() const { return disabled; }
    bool IsDeleted() const { return deleted; }
    bool IsActor() const { return actor; }
};
class TESObjectREFR : public TESForm {
public:
    float last;
    int hits;
    bool lastAllow;
    void DamageObject(float damage, bool allow) {
        assert(!actor);
        lastAllow = allow;
        last = damage;
        ++hits;
    }
};
struct Actor : TESObjectREFR {
    void DamageHealthAndFatigue(float damage, float fatigue, int cause) {
        assert(actor && !fatigue && !cause);
        last = damage;
        ++hits;
    }
};
struct BGSDestructibleObjectForm { static void UpdateDestructibleObjects(); };
struct { float fDelta; } g_timeGlobal{0.5f};
struct { int mode; int* Int() { return &mode; } } g_011c3ea4{1};
unsigned count;
''',
        semaphore[semaphore.index('CountingSemaphore::CountingSemaphore(int count, int maxCount)'):
                  semaphore.index('namespace FnvOei {')],
        method(singleton, 'TaskQueueInterface* TaskQueueInterface::GetSingleton()'),
        init[init.index('#include "NiTMapStorage.inl"'):init.index(end) + len(end)],
        method(task, 'SelfDamageMap* __cdecl BGSDestructibleObjectForm_GetDestructibleObjects()'),
        method(owner, 'void BGSDestructibleObjectForm::UpdateDestructibleObjects()'),
        method(owner, 'void __cdecl BGSDestructibleObjectForm_SetSelfDamage('),
        method(owner, 'void BGSDestructibleObjectForm_RemoveDestructibleObject('),
        'void TaskQueueInterface::TaskUnpackFunc(const BSPackedTask& arTask) {',
        '    ++count; switch (arTask.m_akPackedTaskVariantData[0].iData) {',
        task[begin:task.index('    case 48: {', begin)],
        '    default: assert(false); }}',
        r'''
int main() {
    FnvTasks::MainQueues queues;
    queues.Start();
    auto* queue = TaskQueueInterface::GetSingleton();
    assert(queue && queue == TaskQueueInterface::GetInstance());
    queue->QueueUpdateDestructibleObject(nullptr, 12, true);
    assert(!FnvTasks::ShouldQueueMore());
    auto* map = BGSDestructibleObjectForm_GetDestructibleObjects();
    assert(map == &g_011c4104 && !map->GetFirstPos());
    auto update = BGSDestructibleObjectForm::UpdateDestructibleObjects;
    auto set = [](TESObjectREFR* ref, unsigned rate) {
        BGSDestructibleObjectForm_SetSelfDamage(reinterpret_cast<unsigned>(ref), rate);
    };
    TESObjectREFR refs[38]{};
    Actor actor{};
    actor.actor = true;
    set(refs, 10);
    set(refs + 37, 20); // same bucket
    set(refs, 0x80000000u);
    set(&actor, 42);
    refs[1].disabled = refs[2].deleted = true;
    set(refs + 1, 4);
    set(refs + 2, 6);
    set(nullptr, 8);
    update();
    assert(!count && !refs[1].hits && !refs[2].hits);
    assert(refs->hits == 1 && refs->last == 1073741824.f);
    assert(refs[37].hits == 1 && refs[37].last == 10);
    assert(actor.hits == 1 && actor.last == 21);
    g_011c3ea4.mode = 0;
    set(refs, 12);
    update();
    assert(!count && FnvTasks::ShouldQueueMore());
    set(refs, 30); // queued damage is a snapshot, not the new rate
    set(refs + 37, 0);
    FnvTasks::EndInput();
    FnvTasks::ProcessPrimary();
    FnvTasks::BeginInput();
    assert(count == 3 && refs->lastAllow);
    assert(refs->hits == 2 && refs->last == 6 && refs[37].hits == 1);
    assert(actor.hits == 2 && actor.last == 21);
    queue->QueueUpdateDestructibleObject(refs, 7.25f, false);
    FnvTasks::EndSecondaryInput();
    FnvTasks::ProcessSecondary();
    FnvTasks::BeginSecondaryInput();
    assert(count == 4 && refs->last == 7.25f && !refs->lastAllow);
    FnvTasks::SetActive(false);
    queue->QueueUpdateDestructibleObject(refs, 2, true);
    assert(count == 5 && refs->last == 2 && refs->lastAllow);
    queues.Stop();
    BGSDestructibleObjectForm_RemoveDestructibleObject(reinterpret_cast<unsigned>(&actor));
    set(refs, 0);
    set(refs + 1, 0);
    set(refs + 2, 0);
    set(nullptr, 0);
    assert(!map->GetFirstPos());
}
'''])
    check('damage_map', code, headers=('tools/x64/fnv_win32_damage_map.h',
                                       'include/NiTMapStorage.inl', 'include/NiTMapIteration.inl'),
          native_allocator=True)


if __name__ == '__main__':
    run()
