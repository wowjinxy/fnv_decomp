"""Keep the direct and right-transposed Havok matrix products distinct."""
from x86_curve_owners import definition
from x86_doors import edit


def matrix_products(text, path):
    root = 'src/havok/'
    header = '#include "fnv_win32_matrix_columns.h"'
    if path == root + 'common/base/math/matrix/hkmatrix3.cpp':
        text = edit(text, 'extern "C" void hkMatrix3_MultiplyMatrixColumns(void*, const void*, const void*);',
                    header)
        return edit(text, 'hkMatrix3_MultiplyMatrixColumns(static_cast<void*>(this), static_cast<const void*>(&a), '
                    'static_cast<const void*>(&b));', 'FnvMultiplyColumns(this, &a, &b);')
    if path == root + 'common/base/math/matrix/hkmatrix6.cpp':
        text = edit(text, definition(text, 'inline void hkMatrix3::add('), '')
        start = text.index('extern "C" void __cdecl hkMatrix3_MultiplyMatrixColumns(')
        end = text.index(';', start) + 1
        text = text[:start] + header + text[end:]
        return edit(text, 'hkMatrix3_MultiplyMatrixColumns(', 'FnvMultiplyColumns(', 2)
    if path == root + 'physics/constraintsolver/constraint/chain/hkpchainbuildjacobian.cpp':
        # 00DD0E54 and 00DD0F41 both call 00CD5530.
        text = edit(text, 'void __cdecl hkMatrix3_MultiplyMatrixColumns(hkMatrix3* thisMatrix, '
                    'const hkMatrix3& aTb, const hkMatrix3& bTc);', header)
        text = edit(text, definition(text, '__forceinline void hkMatrix3::_setMul('), '')
        text = edit(text, 'tmp._setMul(triple[row].m_lower, prevUpper);',
                    'FnvMultiplyColumns(&tmp, &triple[row].m_lower, &prevUpper);')
        return edit(text, 'triple[row].m_upper._setMul(triple[row].m_diagInv, nonDiag);',
                    'FnvMultiplyColumns(&triple[row].m_upper, &triple[row].m_diagInv, &nonDiag);')
    if path == root + 'physics/dynamics/constraint/response/hkpsimplecollisionresponse_rtm_variant.cpp':
        return edit(text, definition(text, 'inline void hkMatrix3::transpose() throw()'), '')
    return text
