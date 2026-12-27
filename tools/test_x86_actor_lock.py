"""Exercise the two independent Win32 path-request lock-data setters."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source


def run():
    cl, env = find_msvc('x86')
    door = source('src/fallout_shared/doorlock.cpp')
    builder = source('src/fallout_shared/pathfinding/pathbuilder.cpp')
    setters = source('src/staging/blk_006e0000_od.cpp')
    methods = '\n'.join([
        method(door, 'ActorData::ActorData(Actor*'),
        method(door, 'PathingActorData& PathingActorData::CopyFrom('),
        method(door, 'PathingActorData& PathingActorData::operator=('),
        method(door, 'void PathingRequest::SetActorLockData(Actor*'),
        method(setters, 'void __thiscall PathingRequest::SetActorLockData('),
        method(builder, '\nPathingActorData* PathingRequest::GetActorLockData()'),
        method(builder, 'const PathingActorData* PathingRequest::GetActorLockData()'),
    ])
    with TemporaryDirectory(prefix='fnv-lock-data-') as tmp:
        cpp = Path(tmp) / 'lock.cpp'
        cpp.write_text(r'''
#include <cassert>
#include <initializer_list>
#include <cstring>
#include <cstddef>
struct TESActorBase {};
struct InventoryChanges {};
struct XExtraList {
    InventoryChanges* contents;
    InventoryChanges* GetContainerChangeData() { return contents; }
};
// Only substitute the actor queries; do not infer semantics from the labels.
struct XActor {
    TESActorBase* base;
    XExtraList extra;
    bool flag;
    void* GetActorBase() { return base; }
    const XExtraList* GetExtra() const { return &extra; }
    bool IsInDeadState() { return flag; }
};
using Actor = XActor;
struct ActorData {
    TESActorBase* m_pActorBaseFormItem;
    InventoryChanges* m_pInventoryChangesValue;
    bool m_bCanIgnoreLocks;
    ActorData(Actor*);
};
struct PathingActorData {
    TESActorBase* m_pActorBaseFormItem;
    InventoryChanges* m_pInventoryChangesValue;
    bool m_bCanIgnoreLocks;
    unsigned char pad[3];
    PathingActorData& CopyFrom(const ActorData&);
    PathingActorData& operator=(const PathingActorData&);
};
struct PathingRequest {
    unsigned char prefix[0x5c];
    PathingActorData PathingActorState;
    unsigned char suffix[0x48];
    void SetActorLockData(Actor*);
    void SetActorLockData(PathingActorData*);
    PathingActorData* GetActorLockData();
    const PathingActorData* GetActorLockData() const;
};
static_assert(sizeof(PathingRequest) == 0xb0);
''' + methods + r'''
int main() {
    TESActorBase base;
    InventoryChanges items;
    for (unsigned i = 0; i < 8; ++i) {
        Actor actor{i & 1 ? &base : nullptr, {i & 2 ? &items : nullptr}, bool(i & 4)};
        PathingRequest r, copy;
        std::memset(&r, 0x5a, sizeof r);
        std::memset(&copy, 0xa5, sizeof copy);
        r.SetActorLockData(&actor);
        auto* state = r.GetActorLockData();
        assert(state == &r.PathingActorState);
        copy.SetActorLockData(state);
        const auto& result = copy;
        assert(result.GetActorLockData() == &copy.PathingActorState);
        copy.SetActorLockData(copy.GetActorLockData());
        for (auto* p : {&r, &copy}) {
            auto* fields = p->GetActorLockData();
            assert(fields->m_pActorBaseFormItem == actor.base);
            assert(fields->m_pInventoryChangesValue == actor.extra.contents);
            assert(fields->m_bCanIgnoreLocks == actor.flag);
            const unsigned char guard = p == &r ? 0x5a : 0xa5;
            for (auto v : p->prefix) assert(v == guard);
            for (auto v : fields->pad) assert(v == guard);
            for (auto v : p->suffix) assert(v == guard);
        }
    }
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected Win32 lock-data test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: actor refresh, record and self-copy, padding and neighbor checks passed')


if __name__ == '__main__':
    run()
