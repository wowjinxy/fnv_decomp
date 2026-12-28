"""Exercise distinct Win32 task, returned object and array count offsets."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_refcount_calls import ANIMATION, STAGE


def run():
    grass = source(STAGE + '00b60000_o2.cpp')
    blend = source(ANIMATION + 'nimultitargettransformcontroller_noehsc_variant.cpp')
    pair = source(STAGE + '00ca0000_o2.cpp')
    task = grass.index('    void IncRefCount()', grass.index('class B61Loaded :'))
    check('task_counts', '\n'.join([
        '#include <cassert>\n#include <cstring>\n#include "fnv_x64.h"',
        grass[grass.index('struct FUN_00b60750_owner'):grass.index('struct B60A50CloningProcess;')],
        grass[grass.index('struct FnvB60280Ref'):grass.index('// Releases the current reference if different, then stores pNew')],
        'FnvB60280Ref::~FnvB60280Ref() {}',
        'struct B61Loaded : FnvB60280Ref {',
        grass[task:grass.index('    void DecRefCount()', task)], '};',
        pair[pair.index('struct FUN_00ca47a0_Class'):pair.index('struct FUN_00ca5340_class')],
        r'''
struct Item {
    virtual void unused() { assert(false); }
    virtual void release() { assert(!count); ++calls; }
    long count = 0;
    long calls = 0;
};
struct FUN_00a409b0_class {
    long left = 11, count = 0, right = 13;
    long tail[9]{};
};
static_assert(sizeof(FUN_00a409b0_class) == 0x30);
using NiBlendTransformInterpolator = FUN_00a409b0_class;
struct NiMultiTargetTransformController {
    unsigned short m_usNumInterps;
    NiBlendTransformInterpolator* m_pkBlendInterpolators;
    int* m_ppTargetObjects;
    void ClearInterpolators();
};
using std::memset;
auto fnv_zlib_memset = &memset;
''',
        method(blend, 'void NiMultiTargetTransformController::ClearInterpolators()'),
        r'''
int main()
{
    B61Loaded task{};
    task.m_iWordAt04 = 47;
    task.m_ref = 5;
    task.IncRefCount();
    assert(task.m_ref == 6 && task.m_iWordAt04 == 47);

    Item a, b;
    void* value = &a;
    void* result = &b;
    FUN_00b60750_owner owner{};
    owner.unk250 = &value;
    assert(owner.GrassLoadTask_GetObject(&result) == &result && !result && !a.count);
    owner.unk258 = 1;
    owner.GrassLoadTask_GetObject(&result);
    assert(result == &a && a.count == 1 && !a.calls);
    value = nullptr;
    owner.GrassLoadTask_GetObject(&result);
    assert(!result && a.count == 1);

    FUN_00ca47a0_Class target{&a, 33}, other{&b, 77};
    assert(target.AssignFrom(&other) == &target);
    assert(a.calls == 1 && !a.count && b.count == 1 && target.m_iWordAt04 == 77);
    other.m_iWordAt04 = 91;
    target.AssignFrom(&other);
    assert(!b.calls && b.count == 1 && target.m_iWordAt04 == 91);
    other.m_iWordAt00 = nullptr;
    target.AssignFrom(&other);
    assert(!b.count && b.calls == 1 && !target.m_iWordAt00);

    int targets[]{7, 4, 5, 6, 8};
    NiMultiTargetTransformController controller{3, new FUN_00a409b0_class[3], targets + 1};
    controller.ClearInterpolators();
    for (unsigned i = 0; i < 3; ++i) {
        auto& slot = controller.m_pkBlendInterpolators[i];
        assert(slot.left == 11 && slot.count == 1 && slot.right == 13 && !targets[i+1]);
    }
    assert(targets[0] == 7 && targets[4] == 8);
    delete[] controller.m_pkBlendInterpolators;
}
''']))


if __name__ == '__main__':
    run()
