"""Check the Win32 scalar 1.0 load (01012068) and SIMD spline evaluation (00E33670)."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import section

OWNER = 'src/staging/blk_00ca0000_o2_rtm_variant.cpp'
SPAN = 'src/staging/blk_00e20000_od_o2_nood_variant_rtm_variant.cpp'

PROBE = r'''
#include <cassert>
#include <cstring>
#include <xmmintrin.h>
#include "FnvFloatConstants.h"
using LocalM128 = __m128;
const float* OwnerAddress();
// Bind only this fixture to the owner's private binary32 zero.
namespace fnv_00ca1410 { extern const float DAT_01011d78; }
using fnv_00ca1410::DAT_01011d78;
#include "span.inl"

static void expect(LocalM128 result, float x, float y, float z, float w) {
    const LocalM128 expected = _mm_setr_ps(x, y, z, w);
    assert(!std::memcmp(&result, &expected, sizeof(expected)));
}

int main() {
    static_assert(sizeof(DAT_01012068) == 4);
    unsigned bits;
    std::memcpy(&bits, &DAT_01012068, sizeof(bits));
    assert(bits == 0x3f800000u && OwnerAddress() == &DAT_01012068);

    // The scalar load must clear the three high lanes despite nonzero inputs.
    expect(inverseSpan(_mm_set1_ps(3), _mm_set1_ps(5)), 0.125f, 0, 0, 0);
    expect(inverseSpan(_mm_set1_ps(-1), _mm_set1_ps(-3)), -0.25f, 0, 0, 0);

    // XYZ expose the basis weights; W blends signed control values.
    const LocalM128 ctrl[] = {_mm_setr_ps(1, 0, 0, -8), _mm_setr_ps(0, 1, 0, 4),
                              _mm_setr_ps(0, 0, 1, -24)};
    const float knots[] = {0, 1, 2, 3}, negative[] = {-6, -4, -2, 0};
    LocalM128 out;
    Runtime_ComputeValues_00e33670(1, 0, knots, ctrl, &out);
    expect(out, 0.5f, 0.5f, 0, -2);
    Runtime_ComputeValues_00e33670(1.5f, 0, knots, ctrl, &out);
    expect(out, 0.125f, 0.75f, 0.125f, -1);
    Runtime_ComputeValues_00e33670(2, 0, knots, ctrl, &out);
    expect(out, 0, 0.5f, 0.5f, -10);
    Runtime_ComputeValues_00e33670(-3.5f, 0, negative, ctrl, &out);
    expect(out, 9.f / 32, 22.f / 32, 1.f / 32, -0.25f);
}
'''


def run():
    cl, env = find_msvc('x86')
    (ROOT / 'out').mkdir(exist_ok=True)
    with TemporaryDirectory(prefix='scalar-span-', dir=ROOT / 'out') as folder:
        out = Path(folder)
        env.update(TEMP=folder, TMP=folder)
        one = section(OWNER, 'extern const float DAT_01012068 =', end=';')
        zero = section(OWNER, 'extern const float DAT_01011d78 =', end=';')
        (out / 'constants.cpp').write_text('\n'.join((
            '#include "FnvFloatConstants.h"', one, 'namespace fnv_00ca1410 {', zero, '}',
            'const float* OwnerAddress() { return &DAT_01012068; }')))
        (out / 'span.inl').write_text('\n'.join((
            section(SPAN, 'static __forceinline LocalM128 inverseSpan(', end='}'),
            section(SPAN, 'void Runtime_ComputeValues_00e33670('))), encoding='latin1')
        (out / 'probe.cpp').write_text(PROBE)
        exe = out / 'scalar-span.exe'
        for mode in ('/Od', '/O2'):
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', mode,
                            '/I' + str(ROOT / 'include'), 'constants.cpp', 'probe.cpp',
                            '/Fe:' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 scalar span test')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=12)
            print(f'Win32 {mode}: shared binary32 1.0, scalar reciprocal and four spline lanes passed')


if __name__ == '__main__':
    run()
