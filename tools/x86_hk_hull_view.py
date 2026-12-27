"""Win32 hull accessors. Keep thiscall receiver reads separate from node helpers."""
from x86_doors import block, edit
from x86_hk_edge_reserve import HULL
from x86_hk_hull_buffers import COMPOUND
from x86_hk_hull_owners import OWNER

OTHER = COMPOUND[:-4] + '_gs_nogs_variant.cpp'
MESH = 'src/havok/common/internal/geometryprocessing/mesh/hkgpmesh.cpp'
INERTIA = 'src/havok/physics/utilities/dynamics/inertia/hkpinertiatensorcomputer.cpp'
HEADER = '#include "fnv_win32_hk_hull_view.h"\n'


def owner(s):
    # These six entry points are all owned by this unit in units.json.
    s = block(s, 'struct D75060Inner {', 'struct ChildData {', '''// @fnv 0x00d75060
void* FnvHavok::HullView::firstVertex() const { return state->firstVertex; }

''')
    s = block(s, 'struct D75130Inner {', '// @fnv 0x00d75200', '''// @fnv 0x00d75130
int FnvHavok::HullView::faceCount() const { return state->faceCount; }
// @fnv 0x00d75140
void* FnvHavok::HullView::firstFace() const { return state->firstFace; }

''')
    s = block(s, 'struct SpawnedInner {', 'struct FUN_00d74e20_class {', '''// @fnv 0x00d74e10
int FnvHavok::HullView::dimension() const { return state->dimension; }

''')
    s = block(s, 'struct Inner {', 'struct FUN_00d7a180_target {', '''// @fnv 0x00d75050
int FnvHavok::HullView::vertexCount() const { return state->vertexCount; }

''')
    s = block(s, 'struct FnvCpu_FUN_00d74e00_CpuObject {', 'struct S_00d752e0_Entity {', '''// @fnv 0x00d74e00
void* FnvHavok::HullView::implementation() const { return state; }

''')
    s = edit(s, 'struct S00d78b90_Store {\n    int GetInnerField1A8();\n    int EvaluateValue_00d75050();\n};',
             'struct S00d78b90_Store;')
    s = edit(s, 'hull->EvaluateValue_00d75050()', 'FnvHavok::hullView(hull)->vertexCount()')
    s = edit(s, '    __declspec(noinline) int GetInnerField1A8();\n', '')
    s = edit(s, '// src: GUESS 0x00d74e10 (confidence: medium)\n'
             '__declspec(noinline) int SplitObject::GetInnerField1A8() { return data->unk1a8; }\n', '')
    for name in ('first', 'second', 'combined', 'hull'):
        s = edit(s, name + '->GetInnerField1A8()', f'FnvHavok::hullView({name})->dimension()')
    return s


def compound(s, path):
    s = block(s, '    __declspec(noinline) D78ea0Key* GetValue_00d74e00();',
              '    void ProcessState_00d76120(int a1, D78ea0Arr* arr);', '')
    s = block(s, '// src: GUESS 0x00d74e00 (confidence: high)\n__declspec(noinline) D78ea0Key*',
              'struct FUN_00d76ca0', 'static_assert(offsetof(D78ea0Item, data) == 8);\n')
    if path == OTHER:
        return s
    s = edit(s, 'items[0]->GetValue_00d74e00()',
             'static_cast<D78ea0Key*>(FnvHavok::hullView(items[0])->implementation())')
    s = edit(s, 'items[i]->EvaluateValue_00d75050()', 'FnvHavok::hullView(items[i])->vertexCount()')
    s = edit(s, '    int GetInnerField1A8();\n', '', 2)
    return edit(s, 'obj->GetInnerField1A8()', 'FnvHavok::hullView(obj)->dimension()')


def geometry(s):
    # D7596D selects the first node before testing the coordinate mode.
    s = block(s, '    __declspec(noinline) int EvaluateValue_00d75050();',
              '    __declspec(noinline) Vec4* Hkgpconvexhull_GetPayloadAddress', '')
    s = block(s, '// src: GUESS 0x00d75050 (confidence: low)\n__declspec(noinline) int HullAccess::',
              '// src: GUESS 0x00d74ed0', '')
    s = edit(s, '((HullAccess*)this)->EvaluateValue_00d75050()', 'FnvHavok::hullView(this)->vertexCount()')
    s = edit(s, '        PointNode* node;\n        if (idx == 0)',
             '        auto* node = static_cast<PointNode*>(FnvHavok::hullView(this)->firstVertex());\n        if (idx == 0)')
    s = edit(s, '            node = ((HullAccess*)this)->GetUnk24_00d75060();\n', '', 2)
    s = block(s, '    __declspec(noinline) int GetInnerField1A8();\n    __declspec(noinline) void* GetValue_00d74e00();',
              '    __declspec(noinline) LocalM128* Hkgpconvexhull_GetPayloadAddress', '    ValueBlock GetValueBlock();\n')
    s = block(s, '// src: GUESS 0x00d74e10 (confidence: medium)\nint OffsetOwner::',
              '// src: GUESS 0x00d74ed0', '')
    s = edit(s, 'owner->GetInnerField1A8()', 'FnvHavok::hullView(owner)->dimension()', 2)
    s = edit(s, 'owner->GetValue_00d74e00()', 'FnvHavok::hullView(owner)->implementation()', 4)
    s = edit(s, 'owner->EvaluateValue_00d75050()', 'FnvHavok::hullView(owner)->vertexCount()')
    s = edit(s, 'owner->GetUnk24_00d75060()', 'static_cast<PayloadOwner*>(FnvHavok::hullView(owner)->firstVertex())')
    # D77BE0 walks two distinct lists with independent counts.
    s = edit(s, '    __declspec(noinline) int GetInnerField1A8();\n', '')
    s = block(s, '    int EvaluateValue_00d75050() const;', '    void UpdateFields_00d75b80(', '')
    s = edit(s, '// src: GUESS 0x00d74e10 (confidence: medium)\n'
             '__declspec(noinline) int ExpandShape::GetInnerField1A8() { return state->dimension; }\n', '')
    s = edit(s, '// src: GUESS 0x00d75120 (confidence: low)\n'
             '__declspec(noinline) int ExpandShape::Object_ReadPointedValue_00d75120(int v) const { return *(const int*)v; }\n', '')
    s = edit(s, 'switch (GetInnerField1A8())', 'switch (FnvHavok::hullView(this)->dimension())')
    s = edit(s, 'if (GetInnerField1A8()==3)', 'if (FnvHavok::hullView(this)->dimension()==3)')
    s = edit(s, '3*EvaluateValue_00d75050()', '3*FnvHavok::hullView(this)->vertexCount()')
    s = edit(s, '6*EvaluateValue_00d75130()', '6*FnvHavok::hullView(this)->faceCount()')
    s = edit(s, 'int v=GetUnk24_00d75060();v;v=Object_ReadPointedValue_00d75120(v)',
             'auto* v=static_cast<int*>(FnvHavok::hullView(this)->firstVertex());v;'
             'v=reinterpret_cast<int*>(::Object_ReadPointedValue_00d75120(v))')
    s = edit(s, 'int f=ComputeValue_00d75140();f;f=Object_ReadPointedValue_00d75200(f)',
             'int f=reinterpret_cast<int>(FnvHavok::hullView(this)->firstFace());f;'
             'f=::Object_ReadPointedValue_00d75200(reinterpret_cast<int*>(f))')
    for arg in ('v', '::hkgpConvexHull_getVertex(reinterpret_cast<int*>(f), i)'):
        s = edit(s, 'Hkgpconvexhull_GetPayloadAddress(' + arg + ')',
                 '*reinterpret_cast<const ExpandVector*>(::Hkgpconvexhull_GetPayloadAddress('
                 'reinterpret_cast<PayloadOwner*>(' + arg + ')))')
    return s + '''
static_assert(offsetof(Self, m_pClassImpl) == 8 && offsetof(Impl, u24) == 0x24 && offsetof(Impl, u28) == 0x28);
static_assert(offsetof(OffsetOwner, state) == 8 && offsetof(ExpandShape, state) == 8);
static_assert(offsetof(ExpandState, first) == 0x24 && offsetof(ExpandState, dimension) == 0x1a8);
static_assert(offsetof(ExpandPointNode, point) == 0x10 && offsetof(PayloadOwner, m_iPayload) == 0x10);
'''


def port_hull_view(s, path):
    if path == OWNER:
        s = owner(s)
    elif path in (COMPOUND, OTHER):
        s = compound(s, path)
    elif path == HULL:
        s = geometry(s)
    elif path == MESH:
        s = edit(s, '__declspec(nothrow) int GetInnerField1A8();', '', 2)
        s = edit(s, 'builder->GetInnerField1A8()', 'FnvHavok::hullView(builder)->dimension()')
        s = edit(s, 'objA.GetInnerField1A8()', 'FnvHavok::hullView(&objA)->dimension()')
    elif path == INERTIA:
        s = edit(s, '    int GetInnerField1A8();\n', '')
        s = edit(s, 'track.GetInnerField1A8()', 'FnvHavok::hullView(&track)->dimension()', 4)
    else:
        return s
    return HEADER + s
