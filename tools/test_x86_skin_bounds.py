"""Win32 A86530: exercise the actual transform and sphere routines with borrowed bones."""
from build_x64 import ROOT
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_skin_bones import ACTOR, SKIN

MAIN = 'src/gamebryo2.2/corelibs/nimain/'


def run():
    def part(path, start, end):
        text = source(path)
        i = text.index(start)
        return text[i:text.index(end, i) + len(end)]

    matrix = source(MAIN + 'console/nimatrix3.inl')
    skin = source(MAIN + 'niskindata.cpp')
    decal = source('src/fallout_shared/bgsdecalmanager.cpp')
    scene = (ROOT / 'tools/x64/fnv_native_scene_stream.cpp').read_text()
    scale = 'src/gamebryo2.2/corelibs/nianimation/niposdata'
    check('skin_bounds', '\n'.join((
        LAYOUT,
        definition(source('src/effectsetting.cpp'), 'double NiAbs_00408820(float fValue)'),
        definition(scene, 'NiTransform::NiTransform()'),
        definition(scene, 'void NiBound::Merge('),
        'NiBound::NiBound() = default;',
        definition(skin, 'struct SkinBoneData') + ';',
        definition(source(SKIN), 'NiSkinData* NiSkinInstance::GetSkinData()'),
        definition(source('src/bsshader/particleshaderproperty.cpp'), 'inline void NiPoint3::Set('),
        definition(decal, 'NiPoint3 NiPoint3::GetNegatedVector() const'),
        definition(decal, 'NiPoint3 NiPoint3::GetNegatedVector()\n'),
        definition(decal, 'NiPoint3* NiPoint3::GetNegatedVector('),
        definition(source(scale + '.inl'), 'NiPoint3* NiPosData::ComputePositionAtTime('),
        definition(source(scale + '_h_unit.cpp'), 'NiPoint3 NiPosData::ComputePositionAtTime('),
        source(MAIN + 'nibound_h_unit.cpp').split('#include "../../../../include/NiTransform.h"')[1],
        part('src/fallout_shared/globalfunc.cpp', '#define M3_ROW_DOT_V', '#undef M3_ROW_DOT_V'),
        part(MAIN + 'console/nimatrix3.cpp', '#define NIM3_ROWCOL', '#undef NIM3_ROWCOL'),
        definition(matrix, 'bool NiMatrix3::Inverse('),
        definition(matrix, 'NiTransform NiTransform::operator*('),
        definition(source(ACTOR), 'void ::NiTransform::InvertTransform('),
        definition(source('src/staging/blk_00a60000_o2.cpp'), 'void NiBound::TransformPoint('),
        (ROOT / 'tools/x64/fnv_win32_skin_bounds.inl').read_text().split('#include "NiBound.h"')[1],
        TEST,
    )), headers=['include/' + h + '.h' for h in ('NiBound', 'NiTransform', 'NiMatrix3', 'NiPoint3', 'NiSphere')])


LAYOUT = r'''
#include <cassert>
#include <cmath>
#include <cstring>
#include "NiTransform.h"
#include "NiBound.h"
struct NiPosData {
    static NiPoint3* ComputePositionAtTime(NiPoint3*, float, const NiPoint3*);
    static NiPoint3 ComputePositionAtTime(float, const NiPoint3&);
};
struct NiObject { unsigned vtable, refs; };
struct NiAVObject : NiObject { char reserved[0x60]; NiTransform m_kWorld; };
struct SkinTransform { float values[13]; };
struct SkinBoneVertData;
struct SkinBoneData;
struct NiSkinData : NiObject {
    unsigned reserved;
    NiTransform m_kSkinTransform;
    SkinBoneData* m_pBoneData;
    unsigned m_uiBoneCount;
};
struct NiSkinInstance : NiObject {
    struct { NiObject* m_pObject; } m_pSkinData;
    NiObject *partition, *m_pRootParent;
    NiAVObject** m_ppBones;
    NiSkinData* GetSkinData();
    void UpdateModelBound(NiBound&);
};
'''

TEST = r'''
static void identity(NiTransform& t) {
    std::memset(&t, 0, sizeof(t));
    for (unsigned i = 0; i < 3; ++i)
        t.m_Rotate.m_pEntry[i][i] = 1;
    t.m_fScale = 1;
}
static void turn(NiTransform& t) {
    identity(t);
    auto& m = t.m_Rotate.m_pEntry;
    m[0][0] = m[1][1] = 0;
    m[1][0] = 1;
    m[0][1] = -1;
}
static void expect(const NiBound& b, float x, float y, float z, float r) {
    assert(b.m_kCenter.x == x && b.m_kCenter.y == y && b.m_kCenter.z == z && b.m_fRadius == r);
}
int main() {
    NiPoint3 p(1,-2,0), out;
    auto neg = p.GetNegatedVector();
    assert(neg.x == -1 && neg.y == 2 && std::signbit(neg.z));
    assert(p.GetNegatedVector(&out) == &out && !std::memcmp(&out, &neg, 12));
    auto scaled = NiPosData::ComputePositionAtTime(-2, p);
    assert(scaled.x == -2 && scaled.y == 4 && std::signbit(scaled.z));
    assert(p.x == 1 && p.y == -2 && !std::signbit(p.z));
    SkinBoneData records[2]{};
    NiSkinData data{};
    NiSkinInstance skin{};
    NiAVObject root{}, first{}, second{};
    NiAVObject* bones[] = {&first, &second};
    skin.m_pSkinData.m_pObject = &data;
    skin.m_ppBones = bones;
    skin.m_pRootParent = &root;
    data.m_pBoneData = records;
    data.m_uiBoneCount = 1;
    identity(root.m_kWorld);
    identity(data.m_kSkinTransform);
    turn(first.m_kWorld);
    turn(second.m_kWorld);
    records[0].m_kBound = {2,0,3,1};
    records[1].m_kBound = {2,0,3,1};
    NiBound b;
    skin.UpdateModelBound(b);
    expect(b, 0,2,3,1);
    data.m_uiBoneCount = 2;
    second.m_kWorld.m_Translate.Set(2,2,0);
    skin.UpdateModelBound(b); // later unit scale: (4,2,3)
    expect(b, 2,2,3,3);
    second.m_kWorld.m_fScale = 2;
    second.m_kWorld.m_Translate.Set(0,-2,-3);
    skin.UpdateModelBound(b); // later scaled: (0,2,3), radius 2
    expect(b, 0,2,3,2);
    data.m_uiBoneCount = 1;
    root.m_kWorld.m_Rotate.m_pEntry[1][1] = 2; // inverse differs from transpose
    root.m_kWorld.m_Translate.Set(-4,-2,1);
    root.m_kWorld.m_fScale = 2;
    turn(data.m_kSkinTransform);
    data.m_kSkinTransform.m_Translate.Set(1,2,3);
    skin.UpdateModelBound(b); // inverse root -> (2,1,1), then skin
    expect(b, 0,4,4,0.5f);
    NiTransform geometry;
    turn(geometry);
    geometry.m_fScale = -2;
    geometry.m_Translate.Set(2,4,8);
    b.TransformPoint(geometry);
    expect(b, 10,4,0,-1);
    assert(!data.refs && !first.refs && !second.refs && !root.refs);
    assert(records[1].m_kBound.m_kCenter == 2 && records[1].m_kBound.m_fRadius == 1);
}
'''


if __name__ == '__main__':
    run()
