"""Exercise the shared Win32 56FA00 method with real Gamebryo matrix math."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_ref_orientation import REF


def run():
    matrix = source('src/gamebryo2.2/corelibs/nimain/console/nimatrix3.cpp')
    ref = source(REF)
    product = matrix[matrix.index('#define NIM3_ROWCOL'):matrix.index('#undef NIM3_ROWCOL')]
    check('reference_orientation', '\n'.join([r'''
#include <cassert>
#include <cmath>
#include <cstring>
#include <limits>
#include "NiMatrix3.h"
#include "fnv_asm_helpers.h"
''', product, method(matrix, 'void NiMatrix3::FromEulerAnglesXYZ('), r'''
struct TESObjectREFR {
    unsigned char pad[0x20];
    NiPoint3 angle;
    unsigned checks{}, reads{};
    bool actor{};
    virtual bool IsActor() { ++checks; return actor; }
    const NiPoint3& GetAngleOnReference() { assert(checks==reads+1); ++reads; return angle; }
    NiMatrix3 GetRotation();
};
struct M3 {float entries[9];};
static_assert(sizeof(NiMatrix3)==36 && offsetof(TESObjectREFR,angle)==0x24);
''', method(ref, 'NiMatrix3 TESObjectREFR::GetRotation()'),
        method(ref, 'M3 __fastcall TESObjectREFR_GetOrientation(char* pObject)'), r'''
void expect(TESObjectREFR& ref, float x, float y, float z, const float (&rows)[3][3]) {
    ref.angle.x=x; ref.angle.y=y; ref.angle.z=z;
    NiPoint3 initial=ref.angle;
    auto n=ref.checks;
    auto rot=ref.GetRotation();
    auto legacy=TESObjectREFR_GetOrientation(reinterpret_cast<char*>(&ref));
    assert(!memcmp(&rot,&legacy,sizeof(rot)) && ref.checks==n+2 && ref.reads==n+2);
    assert(!memcmp(&initial,&ref.angle,sizeof(initial)));
    for (int i=0;i<3;++i) for (int j=0;j<3;++j)
        assert(std::fabs(rot.m_pEntry[i][j]-rows[i][j])<0.000005f);
}
int main() {
    TESObjectREFR ref;
    constexpr float q=1.57079632679f;
    const auto nan=std::numeric_limits<float>::quiet_NaN();
    expect(ref,0,0,0,{{1,0,0},{0,1,0},{0,0,1}});
    expect(ref,q,q,0,{{0,0,-1},{1,0,0},{0,-1,0}});
    expect(ref,q,0,-q,{{0,-1,0},{0,0,1},{-1,0,0}});
    ref.actor=true;
    expect(ref,q,q,0,{{1,0,0},{0,1,0},{0,0,1}});
    expect(ref,nan,nan,q,{{0,1,0},{-1,0,0},{0,0,1}});
    expect(ref,1,2,-q,{{0,-1,0},{1,0,0},{0,0,1}});
}
''']), ('include/NiPoint3.h', 'include/NiMatrix3.h'))


if __name__ == '__main__':
    run()
