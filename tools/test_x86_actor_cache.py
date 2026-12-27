"""Exercise the actual Win32 actor cache methods with a counting owner fixture."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x86_doors import AI, SHARED


def run():
    cl, env = find_msvc('x86')
    actor = source(AI + 'actor.cpp')
    ref = source(SHARED + 'tesobjectrefr.cpp')
    methods = '\n'.join(method(actor, signature) for signature in (
        'void FnvCachedValues::MarkValid(', 'void FnvCachedValues::MarkDirty(',
        'bool FnvCachedValues::IsDirty(', 'void FnvProcessCache::MarkDirty(',
        'bool FnvProcessCache::HasCachedValues(', 'float FnvProcessCache::GetWidth(',
        'float Actor::GetPathingWidth(',
    ))
    methods += '\n' + method(ref, 'float FnvProcessCache::GetParalysis(')
    methods += '\n' + method(ref, 'bool __fastcall Actor_IsParalyzed(::Actor*')
    methods += '\n' + method(source(AI + 'combat/combatstate.cpp'), 'float Actor::GetPathingRadius(')
    staging = source('src/staging/blk_008a0000_od.cpp')
    methods += '\n' + method(staging, 'float FnvProcessCache::GetRadius(')
    for kind, name, unit in [('float', 'GetForwardLength', actor),
                             ('int', 'GetActorAssistance', staging),
                             ('float', 'GetMedicineEffectivenessMultiplier', staging),
                             ('float', 'GetSurvivalEffectivenessMultiplier', staging)]:
        methods += '\n' + method(unit, f'{kind} Actor::{name}(')
        methods += '\n' + method(staging, f'{kind} FnvProcessCache::{name}(')
    callbacks = []
    for slot in range(17):
        kind = 'int' if slot in (12, 13) else 'bool' if slot == 16 else 'float'
        name = {'int': 'Integer', 'bool': 'Boolean', 'float': 'Float'}[kind]
        callbacks.append(f'{kind} CachedValuesOwner::Get{name}Value{slot}() '
                         f'{{ assert({slot} == expected); ++calls; return fallback; }}')
    with TemporaryDirectory(prefix='fnv-cache-') as tmp:
        cpp = Path(tmp) / 'cache.cpp'
        cpp.write_text(r'''
#include <cassert>
#include <cstring>
#include "fnv_actor_cache.h"
static int expected = -1, calls;
static float fallback;
struct Actor : CachedValuesOwner {
    FnvProcessCache* pCurrentProcess = nullptr;
    float GetPathingWidth();
    float GetPathingRadius();
    float GetForwardLength();
    int GetActorAssistance();
    float GetMedicineEffectivenessMultiplier();
    float GetSurvivalEffectivenessMultiplier();
};
''' + '\n'.join(callbacks) + '\n' + methods + r'''
int main() {
    Actor actor;
    FnvProcessCache process{};
    FnvCachedValues values{};
    values.width = 11.5f;
    values.radius = 3.5f;
    values.forwardLength = 4.25f;
    values.assistance = -120000001;
    values.medicine = 0.625f;
    values.survival = 2.125f;
    values.paralysis = 0.25f;
    const auto original = values;
    for (int stage = 0; stage < 3; ++stage) {
        if (stage) actor.pCurrentProcess = &process;
        if (stage == 2) process.values = &values;
        assert(process.HasCachedValues() == (stage == 2));
        process.MarkDirty(~0u);
        if (!process.values) {
            assert(process.GetRadius(nullptr) == 0);
            assert(process.GetWidth(nullptr) == 0);
            assert(process.GetParalysis(nullptr) == 0);
        }
        calls = 0;
        expected = 0;
        fallback = 8.25f;
        assert(actor.GetPathingRadius() == fallback);
        expected = 1;
        fallback = 27.0f;
        assert(actor.GetPathingWidth() == fallback);
        expected = 7;
        for (int v = -1; v <= 1; ++v) {
            fallback = static_cast<float>(v);
            assert(Actor_IsParalyzed(&actor) == (v > 0));
        }
        assert(calls == 5);
    }
    expected = -1;
    for (unsigned mask = 1; mask; mask <<= 1) {
        values.MarkValid(~0u);
        process.MarkDirty(mask);
        assert(values.valid == ~mask && values.IsDirty(mask));
        assert(!values.IsDirty(~0u) && values.IsDirty(0));
        values.MarkValid(mask);
        assert(!values.IsDirty(mask) && values.valid == ~0u);
    }
    assert(actor.GetPathingWidth() == 11.5f && Actor_IsParalyzed(&actor));
    process.MarkDirty(0x3000);
    assert(values.IsDirty(0x1000) && values.IsDirty(0x2000));
    assert(actor.GetPathingWidth() == 11.5f && Actor_IsParalyzed(&actor));
    assert(actor.GetPathingRadius() == 3.5f && calls == 5);
    process.MarkDirty(1);
    expected = 0;
    fallback = 9.5f;
    assert(actor.GetPathingRadius() == fallback && calls == 6);
    assert(actor.GetPathingWidth() == 11.5f && calls == 6);
    assert(!memcmp(&values, &original, offsetof(FnvCachedValues, valid)));
    expected = -1;
    assert(actor.GetForwardLength() == 4.25f);
    assert(actor.GetActorAssistance() == -120000001);
    assert(actor.GetMedicineEffectivenessMultiplier() == 0.625f);
    assert(actor.GetSurvivalEffectivenessMultiplier() == 2.125f);
    fallback = -11;
    process.MarkDirty(0x80000000u);
    assert(actor.GetMedicineEffectivenessMultiplier() == 0.625f);
    expected = 6;
    assert(actor.GetSurvivalEffectivenessMultiplier() == fallback);
    process.MarkDirty(0x10);
    expected = 5;
    assert(actor.GetMedicineEffectivenessMultiplier() == fallback);
    process.MarkDirty(0x8000);
    expected = 3;
    assert(actor.GetForwardLength() == fallback);
    process.MarkDirty(0x800);
    expected = 13;
    assert(actor.GetActorAssistance() == -11 && calls == 10);
    process.values = nullptr;
    assert(process.GetForwardLength(nullptr) == 0 && process.GetActorAssistance(nullptr) == 0);
    assert(process.GetMedicineEffectivenessMultiplier(nullptr) == 0);
    assert(process.GetSurvivalEffectivenessMultiplier(nullptr) == 0);
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'), '/I' + str(ROOT / 'include'),
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 cache test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: cache flags and seven actor query fallbacks passed')


if __name__ == '__main__':
    run()
