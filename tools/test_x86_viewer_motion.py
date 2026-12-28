"""Run the Win32 swept transform and property readers used by shape display."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x64_quaternion_matrix import ROTATION
from x86_viewer_motion import CONTEXT, MOTION, SHAPE, SWEPT, WORLD


def run():
    sweep, motion, world, context, rotation, shape = map(
        source, (SWEPT, MOTION, WORLD, CONTEXT, ROTATION, SHAPE))
    check('viewer_motion', '\n'.join([
        '#include <cassert>\n#include <cmath>\n#include "hkpMotion.h"\n#include "hkArray.h"',
        sweep[:sweep.index('namespace fnv_00cf2410')].replace(
            '"../../../../../../include/hkVector4q.h"', '"hkVector4q.h"'),
        sweep[sweep.index('#include "hkSweptTransform.h"'):],
        '#include "hkRotation.h"',
        method(rotation, 'struct FUN_00cd4d90_cls\n') + ';',
        rotation[rotation.index('static const __m128 DAT_010c7180'):rotation.index('void hkRotation::setAxisAngle(')],
        method(motion, 'void __fastcall ApproximateMotionTransform('),
        method(world, 'float CpuObject::hkpWorld_getCurrentTime()'),
        context[context.index('struct Block8CD2A'):context.index('struct FUN_00cd1e70')],
        'int DAT_01268fe0 = 73;',
        shape[shape.index('struct OutVec\n'):shape.index('namespace fnv_00d65750 {')],
        TEST,
    ]))


TEST = r'''
static void closeTo(float x, float y) { assert(std::fabs(x-y) < 0.0001f); }

static void properties() {
    alignas(16) unsigned char bytes[sizeof(OwnerCD2A)]{};
    auto& owner = *reinterpret_cast<OwnerCD2A*>(bytes);
    EntryCD2A entries[3]{};
    entries[0].m_key = entries[1].m_key = 0x1135;
    entries[2].m_key = 0x1131;
    entries[0].m_uiFilterValue.m_kPointA = 82;
    entries[0].m_uiFilterValue.m_kPointB = 93;
    entries[1].m_uiFilterValue.m_kPointA = 117;
    auto& list = owner.m_entries;
    list.m_data = entries;
    list.m_iElementCount = 3;
    list.m_iCapacityState = int(0x80000003u);
    auto got = owner.hkpWorldObject_removeProperty(0x1135);
    assert(got.m_kPointA == 82 && got.m_kPointB == 93);
    assert(list.GetLogicalSize() == 2 && list[0].m_uiFilterValue.m_kPointA == 117);
    assert(list[1].m_key == 0x1131);
    owner.hkpWorldObject_removeProperty(0x1131);
    got = owner.hkpWorldObject_removeProperty(0x1131);
    assert(!got.m_kPointA && !got.m_kPointB && list.GetLogicalSize() == 1);
    assert(list.m_data == entries && list.m_iCapacityState == int(0x80000003u));
}

static int phase;
static const void* expected;
static float x;
static void __fastcall beginBatch(Visitor*, void*) { assert(phase++ == 0); }
static void __fastcall onTransform(Visitor*, void*, OutVec* out, const void* key, int tag) {
    assert(phase++ == 1 && key == expected && tag == 73);
    assert(!(reinterpret_cast<unsigned>(out) & 15));
    float cols[16];
    std::memcpy(cols, out, sizeof(cols));
    for (int c = 0; c < 3; ++c) {
        for (int r = 0; r < 3; ++r)
            closeTo(cols[4*c+r], r == c ? 1.f : 0.f);
        closeTo(cols[12+c], x*(c+1));
    }
}
static void __fastcall endBatch(Visitor*, void*) { assert(phase++ == 2); }

int main() {
    properties();
    alignas(16) unsigned char body[0xe0 + sizeof(hkpMotion)]{};
    float values[] = {0,0,0,2, 10,20,30,0.5f, 0,0,0,1, 0,0,0,1, 1,2,3,0};
    std::memcpy(body+0x130, values, sizeof(values));
    auto* item = reinterpret_cast<Item*>(body);
    Group group{};
    group.m_kNode = {&item,1};
    Group* first = &group;
    Node node{};
    node.m_28 = &first;
    node.m_2c = 1;
    CpuScalar clock{};
    clock.value = 3;
    node.unk08 = reinterpret_cast<int>(&clock);
    S00d653f0_Obj viewer{};
    void* table[20]{};
    table[4] = reinterpret_cast<void*>(onTransform);
    table[18] = reinterpret_cast<void*>(beginBatch);
    table[19] = reinterpret_cast<void*>(endBatch);
    void** dispatch = table;
    auto* visitor = reinterpret_cast<Visitor*>(&dispatch);
    expected = body + 0x10;
    x = 4;
    viewer.hkpShapeDisplayViewer_synchronizeTransforms_00d653f0(visitor,&node);
    assert(phase == 3);
    Entry16 property{0x1134,0,&group,16};
    expected = property.m_p8;
    item->m_entries = &property;
    item->m_entryCount = 1;
    phase = 0;
    x = 9;
    viewer.m_68 = 4;
    viewer.hkpShapeDisplayViewer_synchronizeTransforms_00d653f0(visitor,&node);
    assert(phase == 3);

    // Final orientation is a half turn around Z. At t=3 normalized
    // interpolation gives a quarter turn and maps (1,2,3) to (-2,1,3).
    values[14] = 1;
    values[15] = 0;
    std::memcpy(body+0x130, values, sizeof(values));
    alignas(16) float result[24]{};
    result[3] = 123; result[20] = 234;
    ApproximateMotionTransform(reinterpret_cast<hkpMotion*>(body+0xe0), nullptr, 3,
                               reinterpret_cast<hkTransform*>(result+4));
    assert(result[3] == 123 && result[20] == 234);
    closeTo(result[4], 0); closeTo(result[5], 1);
    closeTo(result[8],-1); closeTo(result[9], 0);
    closeTo(result[14],1);
    closeTo(result[16],7); closeTo(result[17],9); closeTo(result[18],12);
    assert(!std::memcmp(values, body+0x130, sizeof(values)));
    return 0;
}
'''

if __name__ == '__main__':
    run()
