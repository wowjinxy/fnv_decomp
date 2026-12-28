"""Shared Win32 motion and property providers for shape display."""
from x86_doors import block, edit
from x86_shape_display import RADIUS, SHAPE

WORLD = 'src/havok/physics/dynamics/world/hkpworld.cpp'
MOTION = 'src/havok/physics/dynamics/motion/hkpmotion.cpp'
SWEPT = 'src/havok/common/base/math/swepttransform/hkswepttransform.cpp'
CONTEXT = 'src/havok/physics/utilities/visualdebugger/hkpphysicscontext.cpp'
VARIANT = SHAPE[:-4] + '_gs_ehsc_nogs_noehsc_variant.cpp'
HEADER = '#include "fnv_win32_viewer_motion.h"\n'

EVALUATE = '''
#include "hkSweptTransform.h"
#include "hkTransform.h"
#include "fnv_win32_viewer_motion.h"
#include <cstring>

static_assert(sizeof(hkSweptTransform) == 0x50 && sizeof(hkSweptTransformq) == 0x50);
static_assert(offsetof(hkSweptTransform, m_rotation0) == 0x20);
static_assert(offsetof(hkSweptTransform, m_centerOfMassLocal) == 0x40);
static_assert(offsetof(hkSweptTransformq, m_qRotation0) == 0x20);
static_assert(offsetof(hkSweptTransformq, m_vCenterOfMassLocal) == 0x40);
static_assert(sizeof(hkTransform) == 0x40 && sizeof(hkTransformq) == 0x40);
static_assert(offsetof(hkTransform, m_vTranslation) == 0x30);
static_assert(offsetof(hkTransformq, m_vTranslation) == 0x30);

void FnvPhysics::evaluateSwept(const hkSweptTransform& sweep, float time, hkTransform& result) {
    // Preserve the original SIMD interpolation and padding lanes without
    // treating the canonical and q-vector C++ types as the same object.
    hkSweptTransformq input;
    hkTransformq output;
    std::memcpy(&input, &sweep, sizeof(input));
    input.Evaluate(time, output);
    std::memcpy(&result, &output, sizeof(output));
}
'''


def diagnostics(text):
    text = block(text, 'struct S65_Pair\n', 'struct S65_Param :', '''
#include "hkOstream.h"
#include "hkError.h"
#include "fnv_native_havok_base.h"
#include "fnv_win32_world_property.h"
''')
    text = edit(text, '    S65_Pair hkpWorldObject_removeProperty(int key);\n', '')
    text = block(text, 'struct S65_Ref\n', 'struct S65_Val\n', '')
    text = block(text, 'struct S65_Str\n', 'struct S65_Elem\n', '')
    text = block(text, 'struct S65_Err\n', 'struct S65_IntArr\n', '')
    text = block(text, 'extern S65_Err* DAT_01268360;', '// src: HAVOK_LIB 0x00d652c0', r'''
static void reportMissingGeometry() {
    __declspec(align(16)) char buf[0x200];
    hkOstream stream(static_cast<void*>(buf), sizeof(buf));
    stream.ProcessAndReturnValue_00cc01c0("Unable to build display geometry from hkpShape geometry data");
    DAT_01268360->message(hkError::MESSAGE_REPORT, -1, buf,
                          ".\\VisualDebugger\\Viewer\\Collide\\hkpShapeDisplayViewer.cpp", 0x13c);
}
''')
    text = block(text, '                    __declspec(align(16)) char buf[0x200];',
                 '                    vec.count--;', '                    reportMissingGeometry();\n')
    text = edit(text, '((S65_Ref*)v)->FUN_00c905b0();', 'static_cast<hkReferencedObject*>(v)->removeReference();')
    return edit(text, 'entity->hkpWorldObject_removeProperty(',
                'reinterpret_cast<OwnerCD2A*>(entity)->hkpWorldObject_removeProperty(', 2)


def viewer_motion(text, path):
    if path == WORLD:
        start = text.index('struct CpuScalar {\n')
        end = text.index('// @fnv 0x00c91020', start)
        if 'namespace' in text[start:end] or text[start:end].count('struct CpuObject {') != 1:
            raise ValueError('Review world time and PSI time views')
        return text[:start] + HEADER + text[end:]
    if path == SWEPT:
        return text + EVALUATE
    if path == MOTION:
        text = edit(text, '// @fnv 0x00c86490', HEADER + '''
static_assert(offsetof(hkpMotion, m_kMotionState) + offsetof(hkMotionState, m_kSweptTransform) == 0x50);
// @fnv 0x00c86490''')
        return edit(text, 'motion->m_kMotionState.m_kSweptTransform._approxTransformAt(value, *result);',
                    'FnvPhysics::evaluateSwept(motion->m_kMotionState.m_kSweptTransform, value, *result);')
    if path == CONTEXT:
        return block(text, 'struct ValueCD2A\n', '// @fnv 0x00cd2a50', '#include "fnv_win32_world_property.h"\n')
    if path == VARIANT:
        return diagnostics(text)
    if path not in (SHAPE, RADIUS):
        return text
    text = HEADER + edit(text, '    float hkpWorld_getCurrentTime();\n', '')
    if path == SHAPE:
        text = edit(text, 'apNode->hkpWorld_getCurrentTime()', 'reinterpret_cast<CpuObject*>(apNode)->hkpWorld_getCurrentTime()')
        return edit(text, 'pItem->m_e0.SweepTransform(f, &sweptTransform);', '''static_assert(offsetof(Item, m_e0) == 0xe0 && sizeof(OutVec) == 64);
                    ApproximateMotionTransform(reinterpret_cast<hkpMotion*>(&pItem->m_e0), nullptr, f,
                                               reinterpret_cast<hkTransform*>(&sweptTransform));''')
    text = edit(text, 'world->hkpWorld_getCurrentTime()', 'reinterpret_cast<CpuObject*>(world)->hkpWorld_getCurrentTime()')
    return edit(text, 'transformObject->SweepTransform(time, &output);', '''static_assert(offsetof(D68970_Body, transformObject) == 0xe0);
            static_assert(sizeof(output) == 64 && alignof(D68970_Output) == 16);
            ApproximateMotionTransform(reinterpret_cast<hkpMotion*>(transformObject), nullptr, time,
                                       reinterpret_cast<hkTransform*>(&output));''')
