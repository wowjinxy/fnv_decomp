"""Bind the Win32 hull's mass reads to their PC receivers and return types."""
from x64_hk_hull_diagnostics import REPORT
from x86_doors import block, edit
from x86_hk_hull_view import HEADER, HULL, INERTIA, MESH, OWNER

WRAPPER = 'src/staging/blk_00e00000_o2.cpp'
OVERLAP = 'include/hkgpMesh_IConvexOverlap.h'


def mass_owner(s):
    # All three check the same flag, use message slot +0C and reload
    # the implementation after a diagnostic. Do not use the centroid.
    s = block(s, 'extern hkError* g_diagLogger;', 'extern "C" double __cdecl pow(',
              REPORT + '''
// @fnv 0x00d75390
float FnvHavok::HullView::surfaceArea() const {
    if (!state->hasMass) reportHullState(state->diagnosticId, true);
    return state->surfaceArea;
}

''')
    s = block(s, 'struct S_00d752e0_Entity {', '// Recursive quicksort partition over 12-byte records',
              '''// @fnv 0x00d752e0
float FnvHavok::HullView::volume() const {
    if (!state->hasMass) reportHullState(state->diagnosticId, true);
    return state->volume;
}

''')
    s = block(s, 'namespace fnv_00d75600 {', 'namespace fnv_00d76940 {',
              '''// @fnv 0x00d75600
const void* FnvHavok::HullView::centerOfMass() const {
    if (!state->hasMass) reportHullState(state->diagnosticId, true);
    return state->centerOfMass;
}

''')
    # The constants are doubles widened from rounded values. PC stores
    # the power as float before multiplying and dividing in double.
    s = block(s, 'extern const double DAT_010d35e8;', '// @fnv 0x00d75440',
              '''extern const double DAT_010d35e8 = 0x1.555556p-1;
extern const double DAT_010d35e0 = 0x1.3580ap+2;

''')
    s = edit(s, 'float FUN_00d75440_cls::hkgpConvexHull_getSphericity()', 'float FnvHavok::HullView::sphericity() const')
    s = edit(s, 'this->hkgpConvexHull_getVolume()', 'volume()')
    s = edit(s, 'this->hkgpConvexHull_getSurfaceArea()', 'surfaceArea()')
    # D79850 uses the index version of the same reporter, not the mass ID.
    s = block(s, 'static __forceinline void CheckSplitIndex(', '// Iterates source planes,',
              '''static __forceinline void CheckSplitIndex(SplitObject* source) {
    if (!source->data->flag1b5)
        reportHullState(source->data->unk1b0, false);
}
''')
    s = edit(s, 'CheckSplitIndex(source,*reinterpret_cast<hkErrStream*>(workspace.stream))',
             'CheckSplitIndex(source)')
    s = edit(s, 'struct S00d78b90_Node2 {\n    float hkgpConvexHull_getVolume();\n};\n', '')
    s = edit(s, '    float hkgpConvexHull_getVolume();\n', '', 2)
    for arg, name, count in (('best', 'best', 1), ('((S00d78b90_Node2*)node)', 'node', 1),
                             ('second', 'second', 2)):
        s = edit(s, arg + '->hkgpConvexHull_getVolume()', f'FnvHavok::hullView({name})->volume()', count)
    return s


def mesh(s):
    s = edit(s, 'struct E142Hull {\n    const MeshPacketCallLocal_00e16e50* hkgpConvexHull_getCenterOfMass();\n};\n', '')
    s = edit(s, '    E142Hull* GetConvexHull();\n', '')
    s = edit(s, '*GetConvexHull()->hkgpConvexHull_getCenterOfMass()',
             '*static_cast<const MeshPacketCallLocal_00e16e50*>(FnvHavok::hullView('
             'reinterpret_cast<hkgpMesh_IConvexOverlap*>(this)->GetConvexHull())->centerOfMass())')
    s = edit(s, '    hkgpConvexHull* GetConvexHull();\n', '')
    s = block(s, 'struct Hull360 {', '// Builds pieces and checks each hull', '')
    s = edit(s, 'Hull360* hull = (Hull360*)pieces[i]->GetConvexHull();',
             'const auto* hull = FnvHavok::hullView(reinterpret_cast<hkgpMesh_IConvexOverlap*>(pieces[i])->GetConvexHull());')
    s = edit(s, 'hull->hkgpConvexHull_getSphericity()', 'hull->sphericity()')
    return edit(s, 'hull->hkgpConvexHull_getVolume()', 'hull->volume()')


def port_mass(s, path):
    if path == OWNER:
        return mass_owner(s)
    if path == HULL:
        s = edit(s, '    OffsetVector* hkgpConvexHull_getCenterOfMass();\n', '')
        return edit(s, 'owner->hkgpConvexHull_getCenterOfMass()',
                    'static_cast<const OffsetVector*>(FnvHavok::hullView(owner)->centerOfMass())')
    if path == INERTIA:
        s = edit(s, '    float hkgpConvexHull_getSurfaceArea();\n    double hkgpConvexHull_getVolume();\n'
                 '    LocalM128* hkgpConvexHull_getCenterOfMass();\n', '')
        s = edit(s, 'track.hkgpConvexHull_getSurfaceArea()', 'FnvHavok::hullView(&track)->surfaceArea()')
        s = edit(s, 'track.hkgpConvexHull_getVolume()', 'FnvHavok::hullView(&track)->volume()', 2)
        return edit(s, 'track.hkgpConvexHull_getCenterOfMass()',
                    'static_cast<const LocalM128*>(FnvHavok::hullView(&track)->centerOfMass())')
    if path == MESH:
        return mesh(s)
    if path == OVERLAP:
        return edit(s, '    hkgpConvexHull* GetConvexHull();',
                    '    hkgpConvexHull* GetConvexHull();\n    float volume_00e114b0();')
    if path == WRAPPER:
        return HEADER + '#include "hkgpMesh_IConvexOverlap.h"\n' + block(
            s, 'void* __cdecl GetConvexHull();', 'struct FUN_00e11d60_class', '''
static_assert(offsetof(hkgpMesh_IConvexOverlap, pConvexHull) == 0xe4);
// @fnv 0x00e114b0
float hkgpMesh_IConvexOverlap::volume_00e114b0() {
    return FnvHavok::hullView(GetConvexHull())->volume();
}

''')
    return s
