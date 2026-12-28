"""Check the native broadcast and borrowed transform column owners."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition


def run():
    water = source('src/fallout_shared/havok/teswaterlistener_o2_variant_od_oy_noo2_variant.cpp')
    box = source('src/havok/physics/collide/boxbox/hkpboxboxcollisiondetection_rtm_variant.cpp')
    frame = source('src/havok/common/base/types/geometry/localframe/hklocalframe.cpp')
    ragdoll = source('src/havok/animation/ragdoll/instance/hkaragdollinstance_gs_ehsc_nogs_noehsc_variant.cpp')
    tree = source('src/havok/physics/collide/agent/compoundagent/bvtreestream/'
                  'hkpbvtreestreamagent_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp')
    qs = source('src/havok/common/base/math/qstransform/hkqstransform.cpp')
    assert 'hkQsTransform::setFromTransformNoScale(' not in ragdoll
    assert 'poseOut[i].setFromTransformNoScale(' in ragdoll
    code = r'''
#include "hkVector4.h"
#include "hkTransform.h"
#include "hkRotation.h"
#include "hkQsTransform.h"
#include <cassert>
#include <cstring>
// Observe the still-unresolved quaternion conversion boundary, not its math.
static const void* input;
static hkQuaternion* output;
void hkQuaternion::FUN_00cb26e0(const hkRotation& r) {
    assert(!input && !output);
    input = &r;
    output = this;
    m_vec = 12345;
}
''' + '\n'.join((
        *(line for line in ragdoll.splitlines() if line.startswith(
            ('__forceinline hkQuaternion::hkQuaternion()', '__forceinline hkQsTransform::hkQsTransform()'))),
        definition(qs, 'void hkQsTransform::setFromTransformNoScale('),
        definition(frame, '__forceinline hkTransform::hkTransform()'),
        definition(water, 'void hkVector4::broadcast('),
        definition(box, '__forceinline const hkVector4& hkTransform::getColumn('),
        definition(ragdoll, '__forceinline const hkVector4& hkTransform::getTranslation() const'),
        definition(tree, '__forceinline const hkRotation&hkTransform::getRotation()const'),
    )) + r'''
int main() {
    const unsigned bits[4] = {0x80000000u, 0x7fc01234u, 0x3f800000u, 0x7f800000u};
    hkTransform transform;
    transform.m_kColumn0 = _mm_set1_ps(1);
    transform.m_kColumn1 = _mm_set1_ps(2);
    transform.m_kColumn2 = _mm_set1_ps(3);
    transform.m_vTranslation = _mm_set1_ps(4);
    const hkTransform& view = transform;
    assert((const void*)&view.getRotation() == (const void*)&view.getColumn(0));
    assert(&view.getTranslation() == &view.getColumn(3));
    assert(_mm_cvtss_f32(view.getTranslation().m_vComponents) == 4);
    for (int i = -1; i <= 4; ++i) {
        hkVector4 v;
        std::memcpy(&v.m_vComponents, bits, sizeof(bits));
        v.broadcast(i);
        unsigned actual[4];
        std::memcpy(actual, &v.m_vComponents, sizeof(actual));
        for (int j = 0; j < 4; ++j)
            assert(actual[j] == bits[i >= 0 && i < 4 ? i : j]);
    }
    for (int i = 0; i < 4; ++i) {
        auto& v = transform.getColumn(i);
        assert((const char*)&v == (const char*)&transform + 16*i);
        assert(_mm_cvtss_f32(v.m_vComponents) == i+1);
    }
    std::memcpy(&transform.m_vTranslation, bits, sizeof(bits));
    hkQsTransform pose;
    pose.setFromTransformNoScale(transform);
    assert(input == &transform && output == &pose.m_rotation && pose.m_rotation.m_vec == 12345);
    assert(!std::memcmp(&pose.m_vTranslation, bits, sizeof(bits)));
    for (float lane : pose.m_vScale.m_f) assert(lane == 1.0f);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-lanes-') as tmp:
        cpp = Path(tmp) / 'lanes.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: broadcast, all four columns and no-scale forwarding passed')


if __name__ == '__main__':
    run()
