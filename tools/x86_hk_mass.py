"""Bind the Win32 hull's indexed plane and mass reads to their PC receivers."""
from x64_hk_hull_diagnostics import REPORT
from x86_doors import block, edit
from x86_hk_hull_view import HEADER, HULL, INERTIA, MESH, OWNER

WRAPPER = 'src/staging/blk_00e00000_o2.cpp'
OVERLAP = 'include/hkgpMesh_IConvexOverlap.h'
LIMITS_OWNER = 'src/staging/blk_00d80000_o2.cpp'


def port_limits(s, path):
    if not path.endswith('.cpp'):
        return s
    if 'DAT_0104e148' in s:
        s = minimum(s, path)
    if 'DAT_0104da48' in s:
        s = maximum(s, path)
    return s


def minimum(s, path):
    # PC 0104E148: EE FF 7F FF, finite, NOT -FLT_MAX. All 69 direct
    # references load a single float. Two externs were namespace-local.
    for decl in (
            'extern float DAT_0104e148;',
            'extern const float DAT_0104e148;             // -FLT_MAX',
            'extern const float DAT_0104e148;',
            'static const float DAT_0104e148 = -3.40282e+38f;',
            '__declspec(selectany) extern const float DAT_0104e148 = -3.40282e+38f;',
            '__declspec(selectany) extern const float DAT_0104e148 = -3.402820018375656e38f;'):
        s = s.replace(decl + '\n', '\n')
    for prefix in ('extern float DAT_0104da48, ', 'extern const float DAT_010d4080, DAT_010cd644, '):
        s = s.replace(prefix + 'DAT_0104e148, ', prefix)
    if path == LIMITS_OWNER:
        return 'extern const float DAT_0104e148 = -0x1.ffffdcp+127f;\n' + s
    return 'extern const float DAT_0104e148;\n' + s


def maximum(s, path):
    # PC 0104DA48: EE FF 7F 7F. 207 mapped float loads plus FC02C5.
    # The E405C0 minimum scan spells this with an extra underscore.
    for decl in (
            'extern "C" float DAT_0104da48;',
            'extern "C" const float DAT_0104da48;',
            'extern float DAT_0104da48;   // HK_REAL_MAX',
            'extern float DAT_0104da48;',
            'extern float _DAT_0104da48;',
            'extern const float DAT_0104da48;',
            'extern hkReal DAT_0104da48;',
            'static const float DAT_0104da48 = 3.40282e+38f;',
            '__declspec(selectany) extern const float DAT_0104da48 = 3.402820018375656e38f;',
            '__declspec(selectany) extern const float DAT_0104da48 = 3.402820018375656e+38f;',
            '__declspec(selectany) extern const float DAT_0104da48 = 3.402820018375656e+38F;'):
        s = s.replace(decl + '\n', '\n')
    for tail in ('DAT_01016248;', 'DAT_01011d78;'):
        s = s.replace('extern float DAT_0104da48, ' + tail, 'extern float ' + tail)
    s = s.replace('extern const float DAT_0104da48, DAT_010c6090;', 'extern const float DAT_010c6090;')
    s = s.replace('extern const float DAT_010d4080, DAT_010cd644, DAT_0104da48;',
                  'extern const float DAT_010d4080, DAT_010cd644;')
    if path == 'src/staging/blk_00e40000_o2.cpp':
        s = edit(s, 'fStack_4 = _DAT_0104da48;', 'fStack_4 = DAT_0104da48;')
    if path == LIMITS_OWNER:
        return 'extern const float DAT_0104da48 = 0x1.ffffdcp+127f;\n' + s
    return 'extern const float DAT_0104da48;\n' + s


def plane_owner(s):
    s = block(s, 'namespace fnv_00d74f10 {', '// @fnv 0x00d75600', '''
// @fnv 0x00d74f10
int FnvHavok::HullView::planeCount() const {
    if (!state->hasIndices) reportHullState(state->diagnosticId, false);
    return state->planeCount;
}

// @fnv 0x00d74fb0
const void* FnvHavok::HullView::plane(unsigned index) const {
    if (!state->hasIndices) reportHullState(state->diagnosticId, false);
    return state->planes + (index << 4);
}

// @fnv 0x00d75560
const void* FnvHavok::HullView::worldInertia() const {
    if (!state->hasMass) reportHullState(state->diagnosticId, true);
    return state->worldInertia;
}

''')
    # D76250 appends planes, unlike the linked vertex traversal in D76320.
    s = edit(s, 'hkMemoryAllocator& alloc = getHavokMonitorStream().heap();',
             'hkMemoryAllocator& alloc = hkMemoryRouter::getInstance().heap();', 2)
    s = edit(s, 'hkArrayUtil__reserve(&alloc, &array, newSize, sizeof(hkVector4));',
             'hkArrayUtil::_reserve(alloc, &array, newSize, sizeof(hkVector4));')
    s = block(s, 'struct D76250Shape {', 'struct FUN_00d81510_cls {', '''// @fnv 0x00d76250
void FnvHavok::HullView::appendPlanes(hkArrayBase<hkVector4>& out) const {
    hkVector4* dst = ExpandHullVectors(out, planeCount());
    const int count = planeCount();
    for (int i = 0; i < count; ++i)
        dst[i] = *static_cast<const hkVector4*>(plane(i));
}

''')
    s = edit(s, '    int hkgpConvexHull_getNumPlanes();\n', '', 2)
    s = edit(s, '    const hkVec4& hkgpConvexHull_getPlane(int);\n', '')
    s = edit(s, 'operandB->hkgpConvexHull_getNumPlanes()', 'FnvHavok::hullView(operandB)->planeCount()', 2)
    s = edit(s, 'for(int i=0;i<source->hkgpConvexHull_getNumPlanes();++i) {',
             'int i=0;\n    if (i < FnvHavok::hullView(source)->planeCount()) do {')
    s = edit(s, '&source->hkgpConvexHull_getPlane(i)', 'static_cast<const hkVec4*>(FnvHavok::hullView(source)->plane(i))')
    return edit(s, 'if(second) delete second;\n    }\n    return best;',
                'if(second) delete second;\n    } while (++i < FnvHavok::hullView(source)->planeCount());\n    return best;')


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
    return plane_owner(s)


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
        s = edit(s, '    int hkgpConvexHull_getNumPlanes();\n', '', 2)
        s = edit(s, '    OffsetVector* hkgpConvexHull_getPlane(int);\n', '')
        s = edit(s, '    const PlaneVector& hkgpConvexHull_getPlane(int index);\n', '')
        s = edit(s, 'for(int i=0;i<owner->hkgpConvexHull_getNumPlanes();++i) {',
                 'int i=0;\n        if (i < FnvHavok::hullView(owner)->planeCount()) do {')
        s = edit(s, 'array.AddBack((LocalM128&)plane);\n        }',
                 'array.AddBack((LocalM128&)plane);\n        } while (++i < FnvHavok::hullView(owner)->planeCount());')
        s = edit(s, 'owner->hkgpConvexHull_getNumPlanes()', 'FnvHavok::hullView(owner)->planeCount()')
        s = edit(s, 'owner->hkgpConvexHull_getPlane(i)', 'static_cast<const OffsetVector*>(FnvHavok::hullView(owner)->plane(i))')
        s = edit(s, 'hkgpConvexHull_getNumPlanes()', 'FnvHavok::hullView(this)->planeCount()', 2)
        s = edit(s, 'hkgpConvexHull_getPlane(i)', '*static_cast<const PlaneVector*>(FnvHavok::hullView(this)->plane(i))')
        s = edit(s, '    OffsetVector* hkgpConvexHull_getCenterOfMass();\n', '')
        return edit(s, 'owner->hkgpConvexHull_getCenterOfMass()',
                    'static_cast<const OffsetVector*>(FnvHavok::hullView(owner)->centerOfMass())')
    if path == INERTIA:
        s = edit(s, '    LocalM128* hkgpConvexHull_getWorldInertia();\n', '')
        s = edit(s, 'LocalM128* rows = track.hkgpConvexHull_getWorldInertia();',
                 'const LocalM128* rows = static_cast<const LocalM128*>(FnvHavok::hullView(&track)->worldInertia());')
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
