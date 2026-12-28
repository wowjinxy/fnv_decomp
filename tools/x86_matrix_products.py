"""Keep the direct and right-transposed Havok matrix products distinct."""
from x86_curve_owners import definition
from x86_doors import edit


def matrix_products(text, path):
    root = 'src/havok/'
    header = '#include "fnv_win32_matrix_columns.h"'
    atoms = root + 'physics/constraintsolver/constraint/atom/hkpbuildjacobianfromatoms'
    if path in (atoms + '.cpp', atoms + '_gs_ehsc_nogs_noehsc_variant.cpp'):
        # These two source-only drivers existed to force emission of
        # different static functions. Give the mapped routines linkage.
        first = path == atoms + '.cpp'
        owner = ('Object_WriteAxisRecordsAndCacheAngles' if first else
                 'hkSimpleContactConstraintDataBuildJacobian_CopyMemory_00d6ecb0')
        text = edit(text, 'static __declspec(noinline) void ' + owner + '(',
                    '__declspec(noinline) void ' + owner + '(')
        start = text.index('FnvPacket* volatile sourcePacket;' if first else 'extern "C" FnvNode* FetchNode();')
        driver = definition(text, 'void TargetCaller()')
        end = text.index(driver, start) + len(driver)
        text = text[:start] + text[end:]
        if not first:
            return text
        # 00D6DD9D and 00D70C3C consume the first three aligned columns.
        text = edit(text, 'extern "C" void __cdecl hkMatrix3_MultiplyMatrixColumns(Basis*, const Basis*, const Basis*);',
                    header + '\nstatic_assert(sizeof(Basis) == 48);')
        text = edit(text, 'void __cdecl hkMatrix3_MultiplyMatrixColumns(hkRot* out, const hkTransF* t, const hkRot* m);',
                    'static_assert(sizeof(hkRot) == 48 && offsetof(hkTransF, m_vTranslation) == 48);')
        return edit(text, 'hkMatrix3_MultiplyMatrixColumns(', 'FnvMultiplyColumns(', 2)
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
