"""Verify direct, right-transposed and in-place Win32 matrix operations."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image


def run(tree):
    cl, env = find_msvc('x86')
    impl = unit('src/havok/common/base/math/matrix/hkmatrix3.cpp')
    atoms = 'src/havok/physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms'
    axis = unit(atoms + '.cpp')
    contact = unit(atoms + '_gs_ehsc_nogs_noehsc_variant.cpp')
    assert 'TargetCaller(' not in axis + contact
    assert 'FnvMultiplyColumns(&transformed, context->unk3c, &record->basis)' in axis
    assert 'FnvMultiplyColumns(&target, in.m_kBodyBLocalFrame, &a->m_kMotorAxes)' in axis
    code = r'''
#include <cassert>
#include "hkMatrix3.h"
#include "fnv_win32_matrix_columns.h"
using LocalM128 = __m128;
'''
    code += '\n'.join(line for line in impl.splitlines()
                      if line.startswith('inline hkMatrix3::hkMatrix3()') or 'hkMatrix3::getColumn(int i)' in line)
    for sig in ('static inline void matrixSwap(', 'void hkMatrix3::transpose() throw()',
                'void hkMatrix3::_setTranspose(', 'void hkMatrix3::add(',
                'void hkMatrix3::_setMul(', 'void __cdecl hkMatrix3_MultiplyMatrixColumns(float*'):
        code += '\n' + function(impl, sig)
    code += r'''
static void verify(const hkMatrix3& out, const hkMatrix3& a, const hkMatrix3& b, bool transposed) {
    for (int c=0; c<3; ++c) for (int r=0; r<4; ++r) {
        float expected = 0;
        for (int k=0; k<3; ++k)
            expected += a.getColumn(k).m_f[r] * (transposed ? b.getColumn(k).m_f[c] : b.getColumn(c).m_f[k]);
        assert(out.getColumn(c).m_f[r] == expected);
    }
}
int main() {
    static_assert(sizeof(hkMatrix3)==48);
    hkMatrix3 a,b;
    for (int i=0;i<3;++i) for (int j=0;j<4;++j) {
        a.getColumn(i).m_f[j] = float(4*i+j+1);
        b.getColumn(i).m_f[j] = float(3*i-j+2);
    }
    hkMatrix3 direct, other;
    FnvMultiplyColumns(&direct, &a, &b);
    other._setMul(a,b);
    verify(direct,a,b,false);
    verify(other,a,b,true);
    struct Frame { hkMatrix3 rotation; hkVector4 translation; };
    Frame frame{a, {}};
    frame.translation.m_vComponents = _mm_set1_ps(777);
    FnvMultiplyColumns(&direct, &frame, &b);
    verify(direct,a,b,false);
    assert(frame.translation.m_f[3] == 777);
    assert(direct.m_kColumn0.m_f[0]!=other.m_kColumn0.m_f[0]);
    hkMatrix3 left(a), right(b);
    FnvMultiplyColumns(&left,&left,&b);
    verify(left,a,b,false);
    right._setMul(a,right);
    verify(right,a,b,true);
    hkMatrix3 swapped(a);
    swapped.transpose();
    hkMatrix3 copy;
    copy._setTranspose(a);
    for(int c=0;c<3;++c) {
        for(int r=0;r<3;++r) {
            assert(swapped.getColumn(c).m_f[r]==a.getColumn(r).m_f[c]);
            assert(copy.getColumn(c).m_f[r]==a.getColumn(r).m_f[c]);
        }
        assert(swapped.getColumn(c).m_f[3]==a.getColumn(c).m_f[3]);
        assert(copy.getColumn(c).m_f[3]==0);
    }
    swapped.transpose();
    swapped.add(b);
    for(int c=0;c<3;++c) for(int r=0;r<4;++r)
        assert(swapped.getColumn(c).m_f[r]==a.getColumn(c).m_f[r]+b.getColumn(c).m_f[r]);
}
'''
    with TemporaryDirectory(prefix='matrix-products-') as folder:
        temp = Path(folder)
        cpp = temp / 'check.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/I' + str(tree / 'include'), str(cpp), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'matrix products, aliases, transpose, padding and add passed')


if __name__ == '__main__':
    import sys
    run(Path(sys.argv[1]).resolve())
