"""Exercise the Win32 multi-tree caller and actual scalar-ray traversal together."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_variant_helpers import KD_BLOCK, RAY_CAST, definition


def run():
    src = source(KD_BLOCK + '.cpp')
    code = r'''
#include <cassert>
#include <cstddef>
#include <immintrin.h>
using LocalM128 = __m128;
'''
    code += src[src.index('struct FNV_00d99f50_Entry {'):src.index('struct FUN_00d9a4a0_Param {')]
    code += definition(src, 'struct TreeNode {') + ';\n'
    code += src[src.index('struct __declspec(align(16)) RayVector {'):src.index('extern const float DAT_01011d78, DAT_01017718, DAT_01016248;', src.index('struct __declspec(align(16)) RayVector {'))]
    code += r'''
static_assert(offsetof(TreeData, minimum)==0x30 && offsetof(TreeData, maximum)==0x40);
static_assert(offsetof(TreeData, stackCapacity)==12 && offsetof(TreeData, primitives)==28);
static_assert(sizeof(TraversalEntry)==16 && sizeof(PrimitiveRecord)==16);
alignas(16) unsigned char scratch[2304];
TraversalArena arena{scratch};
TraversalArena* hkMemoryRouter_getInstance() { return &arena; }
const float DAT_010d4080=1.0f/65535;
const double DAT_010217d0=65535.0;
LocalM128 DAT_010c7170=_mm_set1_ps(1.0f);
const LocalM128 DAT_011b6de0=_mm_set1_ps(DAT_010d4080);
const RayVector DAT_010c4c10{_mm_castsi128_ps(_mm_set_epi32(0,-1,-1,-1))};
unsigned DAT_010c92e0[]={1,2,4,8};
'''
    ray = definition(src, RAY_CAST)
    code += src[src.index('__forceinline LocalM128 dot3(LocalM128 v)'):src.index(ray)] + ray + '\n}\n'
    code += r'''
int reports, finishes;
unsigned keys[8], reserved;
bool hit;
void RayCollector::unused() { assert(false); }
FNV_00d99f50_Result RayCollector::report(unsigned key) {
    assert(arena.current==scratch+reserved && reports<8);
    hit=true;
    keys[reports++]=key;
    FNV_00d99f50_Result r; r.flag=1; return r;
}
float RayCollector::fraction() {
    assert(arena.current==scratch+reserved);
    return 1;
}
FNV_00d99f50_Result RayCollector::finish() {
    assert(arena.current==scratch);
    ++finishes;
    FNV_00d99f50_Result r; r.flag=hit; hit=false; return r;
}
int main() {
    RayCollector collector;
    RayVector start{_mm_set_ps(0,0.5f,0.5f,-1)}, end{_mm_set_ps(0,0.5f,0.5f,2)};
    TreeNode nodes[]={{0,1},{0,0}};
    PrimitiveRecord box{};
    box.maxX=box.maxY=box.maxZ=65535;
    box.keyLow=0xbeef; box.keyHigh=0x1234;
    TreeData t{};
    t.root=nodes; t.field04=1; t.primitives=&box; t.maximum.set(_mm_set1_ps(1));
    TreeData miss=t; miss.root=nodes+1;
    FNV_00d99f50_Entry empty{};
    const FNV_00d99f50_Entry* trees[]={nullptr,&empty,
        reinterpret_cast<const FNV_00d99f50_Entry*>(&t),
        reinterpret_cast<const FNV_00d99f50_Entry*>(&miss)};
    reserved=2048;
    assert(!hkKdTreeUtils_castRayMultiTree(2,trees,&start,&end,&collector).flag);
    assert(!finishes);
    assert(hkKdTreeUtils_castRayMultiTree(4,trees,&start,&end,&collector).flag==1);
    assert(finishes==2 && reports==1 && keys[0]==0x1234beef);
    t.stackCapacity=9;
    reserved=256;
    start.y=2; end.y=2;
    assert(!hkKdTreeUtils_castRayMultiTree(3,trees,&start,&end,&collector).flag);
    start.y=end.y=0.5f;
    assert(!hkKdTreeUtils_castRayMultiTree(3,trees,&start,&start,&collector).flag);
    assert(finishes==4 && reports==1 && arena.current==scratch);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-kd-') as tmp:
        cpp = Path(tmp) / 'kd.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            finally:
                release_image(image)
            print(f'Win32 /{opt}: multi-tree result, ray traversal and arena restoration passed')


if __name__ == '__main__':
    run()
