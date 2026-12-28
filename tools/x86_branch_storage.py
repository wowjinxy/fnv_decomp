"""Win32 SpeedTree helpers emitted by both the primary and /Ob1 units."""
from x86_curve_owners import definition
from x86_doors import block, edit

BRANCH = 'src/speedtree/branch.cpp'
FLARES = 'src/speedtree/branch_ob1_variant.cpp'
CAMERA = 'src/staging/blk_00b40000_od.cpp'
VECTOR = 'src/staging/blk_00b40000_od_ob1_variant.cpp'
RANGE = 'float __cdecl Branch_GetRandomFloatInRange(float lower, float upper);'
ALLOC = 'void* __cdecl Runtime_UpdateState_00b42df0(unsigned int count, void* allocator)'


def branch_storage(text, path):
    if path == FLARES:
        # B14CA0 calls B14E90 five times. The mapped branch.cpp body already
        # uses the CRT rand() at ECADB8 and the 32767.0 divisor at 1029790.
        return edit(text, '''extern int __cdecl FUN_00ecadb8();
extern const double DAT_01029790;
// src: GUESS 0x00b14e90 (confidence: high)
inline float __cdecl Branch_GetRandomFloatInRange(float lower, float upper)
{
    float fraction = FUN_00ecadb8() / DAT_01029790;
    float range = upper - lower;
    return fraction * range + lower;
}''', RANGE)
    if path not in (CAMERA, VECTOR):
        return text
    record = definition(text, 'struct FUN_00b42980\n') + ';'
    text = edit(text, record, record + '\nstatic_assert(sizeof(FUN_00b42980) == 8);')
    # B41CFC and B42300 use the same two-argument allocator. ThrowInfo
    # 1140EF8 names std::bad_alloc, not the variant's local AllocationError.
    if path == VECTOR:
        text = block(text, 'extern char DAT_010176f8[];', ALLOC + ';', '')
        return block(text, 'struct AllocationError : ExceptionBase', 'struct RangeTag\n', '')
    text = block(text, 'extern char DAT_010176f8[];', '// @fnv 0x00b42df0', '')
    old = definition(text, ALLOC + '\n')
    return '#include <new>\n' + edit(text, old, ALLOC + '''
{
    if (count > 0xFFFFFFFFu / sizeof(FUN_00b42980))
        throw std::bad_alloc();
    return ::operator new(count * sizeof(FUN_00b42980));
}''')
