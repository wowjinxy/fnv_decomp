"""Win32 A74DA0 installs the real point and vector callbacks, not int() declarations."""
from build_x64 import ROOT
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_processor_callbacks import BASIC, PENTIUM, SETTERS, POINTS, HEADER


def run():
    basic, pentium, setters, points = map(source, (BASIC, PENTIUM, SETTERS, POINTS))
    # Include the project's original x87 helpers by absolute source path
    # rather than importing the x64 replacements.
    helpers = '#include "' + (ROOT / 'include/fnv_asm_helpers.h').as_posix() + '"\n'
    code = helpers + basic[basic.index(HEADER):]
    code += setters[setters.index('// @fnv 0x00a74d80'):setters.index('struct CallTarget_00a74e10')]
    code += method(points, 'void __cdecl NiProcessorSpecificCode_ms_pPointsTransform_(')
    check('processor_callbacks', code + r'''
#include <cassert>
#include <initializer_list>
static void set(NiPoint3& p, float x, float y, float z) { p.x=x; p.y=y; p.z=z; }
static void expect(const NiPoint3& p, float x, float y, float z)
{
    assert(p.x==x && p.y==y && p.z==z);
}
int main()
{
    assert(!DAT_011f4a54 && !DAT_011f4a50 && !DAT_011f4a58);
    assert(gPointTransform == NiProcessorSpecificCode_TransformPointsBasic);
    assert(gVectorTransform == NiProcessorSpecificCode_TransformVectorsBasic);
    NiProcessorSpecificCode_OptimizeMainEngineForProcessor();
    assert(DAT_011f4a54 == 1 && DAT_011f4a50 >= 0 && DAT_011f4a50 <= 6);
    NiProcessorSpecificCode_SetPointTransformFunction(NiTransformPointsPentium);
    NiProcessorSpecificCode_SetVectorTransformFunction(NiProcessorSpecificCode_TransformVectorsBasic);
    assert(gPointTransform == NiTransformPointsPentium);
    NiProcessorSpecificCode_SetPointTransformFunction(NiProcessorSpecificCode_TransformPointsBasic);
    assert(gVectorTransform == NiProcessorSpecificCode_TransformVectorsBasic);
    const XfRSLocal xf = {0, -1, 0, 1, 0, 0, 0, 0, 1, 10, 20, 30, 2};
    const A74CB0Matrix3 rot = {{{0,-1,0},{1,0,0},{0,0,1}}};
    NiPoint3 in[2], out[3];
    set(in[0],1,2,3); set(in[1],-4,5,-6); set(out[2],7,8,9);
    DAT_011f4a58 = 0x1234;
    for (int kind : {-1, 0, 1, 2, 3, 4, 5, 6, 7}) {
        DAT_011f4a50 = kind;
        NiProcessorSpecificCode_OptimizeMainEngineForProcessor();
        assert(DAT_011f4a58 == 0x1234 && DAT_011f4a50 == kind);
        const bool fast = kind >= 1 && kind <= 6;
        assert(gPointTransform == (fast ? NiTransformPointsPentium : NiProcessorSpecificCode_TransformPointsBasic));
        assert(gVectorTransform == (fast ? NiTransformVectorsPentium : NiProcessorSpecificCode_TransformVectorsBasic));
        NiProcessorSpecificCode_ms_pPointsTransform_(2,in,out,&xf);
        expect(out[0],6,22,36); expect(out[1],0,12,18);
        gVectorTransform(2,in,out,&rot);
        expect(out[0],-2,1,3); expect(out[1],-5,-4,-6);
        gPointTransform(0,in,out,&xf);
        gVectorTransform(0,in,out,&rot);
        expect(out[0],-2,1,3); expect(out[2],7,8,9);
        expect(in[0],1,2,3); expect(in[1],-4,5,-6);
    }
}
''', companions=[helpers + pentium[pentium.index(HEADER):]])


if __name__ == '__main__':
    run()
