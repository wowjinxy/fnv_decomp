"""Keep renderer diagnostic argument evaluation separate from rigid-body updates."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_renderer_diagnostics import OLD, PRINTS, RENDERER


def run():
    for file, count in PRINTS.items():
        unit = source(RENDERER + file)
        assert OLD not in unit and unit.count('FnvDX9::Diagnostic(') == count
    body = source('src/bshavok/bhkrigidbody.h')
    assert OLD not in body and body.count('PositionUpdateHook();') == 4
    hook = next(l for l in body.splitlines() if 'void bhkRigidBody::PositionUpdateHook()' in l)
    check('renderer_diagnostics', '\n'.join([FIXTURE, hook,
        method(body, 'void bhkRigidBody::SetPosition('),
        method(body, 'void bhkRigidBody::SetRotation('), CALLS]))


FIXTURE = r'''
#include <cassert>
#include "fnv_win32_renderer_diagnostics.h"
struct NiPoint3 {};
struct NiQuaternion {};
struct hkpRigidBody {
    const NiPoint3* p{};
    const NiQuaternion* q{};
    void SetWorldPosition(const NiPoint3& pos) { assert(!p); p = &pos; }
    void SetBodyOrientation(const NiQuaternion& rot) { assert(!q); q = &rot; }
};
struct bhkRigidBody {
    hkpRigidBody* phkObject;
    void PositionUpdateHook();
    void SetPosition(const NiPoint3&);
    void SetRotation(const NiQuaternion&);
};
'''

CALLS = r'''
int main() {
    int evaluated = 0;
    FnvDX9::Diagnostic(nullptr);
    FnvDX9::Diagnostic("failure %s", (++evaluated, "detail"));
    assert(evaluated == 1);
    hkpRigidBody inner{};
    bhkRigidBody body{};
    NiPoint3 p;
    NiQuaternion q;
    body.SetPosition(p);
    body.SetRotation(q);
    body.phkObject = &inner;
    body.SetPosition(p);
    assert(inner.p == &p && !inner.q);
    body.SetRotation(q);
    assert(inner.p == &p && inner.q == &q);
}
'''


if __name__ == '__main__':
    run()
