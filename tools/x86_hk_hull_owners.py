"""Win32 D752C0 and D7B270 each belong to the non-variant hull unit."""
from x86_doors import block, edit
from x86_hk_edge_reserve import HULL

OWNER = HULL.rsplit('_gs_', 1)[0] + '.cpp'
SORT_COPIES = {OWNER[:-4] + suffix + '_variant.cpp' for suffix in (
    '_decl', '_decl_variant_gs_nogs', '_ehsc_noehsc', '_gs_nogs',
)}
SORT = ('hkAlgorithm_quickSortRecursive_struct_hkgpConvexHullImpl_SortedTriangle_'
        'class_hkAlgorithm_less_struct_hkgpConvexHullImpl_SortedTriangle')
HEADER = '#include "fnv_win32_hk_hull_faces.h"\n'


def port_hull_owners(s, path):
    if path in SORT_COPIES:
        # These variants repeat D7B270 but own no independent sort or
        # callers. Only its recursive call is in the duplicated block.
        start = 'struct Record\n{\n    unsigned int payload;\n    float key;\n};'
        end = '// The script object that receives'
        body = s[s.index(start):s.index(end, s.index(start))]
        if (body.count('// @fnv ') != 1 or '// @fnv 0x00d7b270' not in body
                or body.count(SORT) != 2 or s.count(SORT) != 2):
            raise ValueError(f'Unexpected hull face sort or caller in {path}')
        return block(s, start, end, '')
    if path == OWNER:
        s = block(s, 'struct Record {', '// Sorts records in [left, right]', HEADER + '''
static __forceinline bool Greater(const FaceArea& a, const FaceArea& b) {
    return a.m_area - b.m_area > 0.0f;
}

''')
        s = edit(s, SORT + '(Record* records, int left, int right, int context)',
                 SORT + '(FaceArea* records, int left, int right, FaceLess context)')
        s = edit(s, 'Record pivot;', 'FaceArea pivot;')
        return edit(s, 'Record temp = records[j];', 'FaceArea temp = records[j];')
    if path != HULL:
        return s
    # D75B92/D75BA5/D75BBB and D78598 pass the triangle and index
    # on the stack. The callee ignores ECX and returns with ret 8.
    s = edit(s, 'int __stdcall hkgpConvexHull_getVertex(int* triangle, int index);', HEADER)
    s = edit(s, '__declspec(noinline) int __stdcall hkgpConvexHull_getVertex(int* triangle, int index) { return triangle[index + 2]; }', '')
    s = edit(s, '    int hkgpConvexHull_getVertex(int,int) const;', '')
    s = edit(s, 'hkgpConvexHull_getVertex(f,i)', '::hkgpConvexHull_getVertex(reinterpret_cast<int*>(f), i)')
    s = block(s, 'struct Record {', '// The script object that receives', '')
    return block(s, 'struct FaceArea {', 'struct HullBool {', '')
