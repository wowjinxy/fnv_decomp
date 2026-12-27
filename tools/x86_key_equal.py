"""Restore the time/value predicates and their typed Win32 key callbacks."""
from x86_doors import block, edit


HEADER = '#include "fnv_key_equal.h"\n'


def port_key_equal(text, path):
    if path == 'src/generated/crt_callback_status_o2_variant.cpp':
        # PC table 011F3AE0, entries 12..15, 17..19, 23 and 35.
        for decl in ('void __cdecl FUN_00a28cb0_Fn0();', 'void __cdecl NiBezRotKey_Equal();',
                     'void __cdecl BezRotKeyEqual();', 'void __cdecl Object_CompareHelpers_Thunk();',
                     'void Object_CompareHelpers_Thunk();', 'void __cdecl NiBoolKey_Equal_ForwardCall_00a2cc30();',
                     'struct Helper;', 'extern bool CompareHelpers(const Helper*, const Helper*);'):
            text = edit(text, decl + '\n', '')
        text = edit(text, 'void __cdecl Object_ForwardCall_00a2d680();\n', '', 2)
        return HEADER + edit(text, '&FUN_00a28cb0_Fn0)', '&Object_ProcessAndReturnValue_00a28a80)')
    if path == 'src/staging/blk_00a20000_o2.cpp':
        return HEADER + key_bodies(text)
    if path == 'src/gamebryo2.2/corelibs/nianimation/niposkey.cpp':
        text = block(text, 'struct A27760Point3\n', '// @fnv 0x00a27760', '')
        return HEADER + edit(text, 'AreFloatsEqual(pkA, pkB)', 'AreFloatsEqual(&pkA->time, &pkB->time)')
    if path == 'src/gamebryo2.2/corelibs/nianimation/nifloatkey.cpp':
        text = edit(text, '    int _00;\n    int _04;', '    FloatRecord_b5532 key;')
        text = edit(text, 'bool __cdecl AreRecordsEqual(const FloatKeyPrefixView&, const FloatKeyPrefixView&);',
                    'static_assert(sizeof(FloatKeyPrefixView) == 8 && sizeof(TimedAnimationKey) == 16);')
        return HEADER + edit(text, '    if (!AreRecordsEqual(key0, key1))',
                             '    auto a = key0.key, b = key1.key;\n    if (!AreRecordsEqual(&a, &b))')
    if path == 'src/gamebryo2.2/corelibs/niconsolerenderer/niconsoledirect3dtexture.cpp':
        text = block(text, 'struct Helper\n', '// @fnv 0x00a299c0', '')
        text = edit(text, 'CompareHelpers(Helper const* apLeft, Helper const* apRight)',
                    'CompareHelpers(const ColorKeyA299* apLeft, const ColorKeyA299* apRight)')
        text = edit(text, 'AreFloatsEqual(apLeft, apRight)', 'AreFloatsEqual(&apLeft->time, &apRight->time)')
        # 004A4CC0 compares R, G, B and A as floats, in that order.
        return HEADER + '#include "fnv_equal_four.h"\n' + edit(text, 'apLeft->_4.operator==(apRight->_4)',
                                                             'FnvScene::EqualFour(apLeft->rgba, apRight->rgba)')
    return text


def key_bodies(text):
    text = edit(text, 'void BezKeyEqual();\n', '')
    text = edit(text, 'void __cdecl IsLightEqual();\n', '')
    text = edit(text, '&BezKeyEqual)', '&EqualBezierPosition)')
    text = edit(text, '&IsLightEqual)', '&EqualTCBPosition)')
    text = block(text, 'struct A27BD0Point3 {', 'struct DynamicMemoryAllocator {', '''// @fnv 0x00a27bd0
bool __cdecl EqualBezierPosition(const BezierPositionKey* a, const BezierPositionKey* b)
{
    return AreDataEqual(&a->base, &b->base) && a->first == b->first && a->second == b->second;
}

''')
    text = block(text, '// Structural equality of two light-like objects:', '// FNV candidate v2: AllocateBezierKeys',
                 '''// @fnv 0x00a2ae90
bool __cdecl EqualTCBPosition(const TCBPositionKey* a, const TCBPositionKey* b)
{
    if (!AreDataEqual(&a->base, &b->base) || a->tension != b->tension ||
        a->continuity != b->continuity || a->bias != b->bias)
        return false;
    for (unsigned i = 0; i < 4; ++i)
        if (!(a->vectors[i] == b->vectors[i]))
            return false;
    return true;
}

''')
    text = block(text, 'struct Helper { unsigned int a; char b; };', '// @fnv 0x00a291a0', '')
    text = block(text, 'struct A2CC30_Shell {', '// @fnv 0x00a2cc30', '')
    text = edit(text, 'const Helper* key0, const Helper* key1', 'const BoolKeyA291* key0, const BoolKeyA291* key1')
    text = edit(text, 'AreFloatsEqual(key0, key1)', 'AreFloatsEqual(&key0->time, &key1->time)')
    text = block(text, 'NiBoolKey_Equal_ForwardCall_00a2cc30(int param_1', '\n}',
                 'NiBoolKey_Equal_ForwardCall_00a2cc30(const BoolKeyA291* a, const BoolKeyA291* b)\n'
                 '{\n    return NiBoolKey_Equal(a, b);')
    text = block(text, 'struct FloatRecord_b5532\n', '// @fnv 0x00a26b00', '')
    text = edit(text, 'AreFloatsEqual(apRecordA, apRecordB)', 'AreFloatsEqual(&apRecordA->time, &apRecordB->time)')
    text = edit(text, 'a.time == b.time && FnvScene::EqualFour', 'AreFloatsEqual(&a.time, &b.time) && FnvScene::EqualFour')
    text = edit(text, 'void __cdecl Object_AreDataEqual_Thunk();\n', '')
    text = edit(text, 'extern "C" bool __cdecl AreDataEqual(void* a, void* b);\n', '')
    text = edit(text, '    return AreDataEqual(a, b);',
                '    return AreDataEqual(static_cast<const A27760Data*>(a), static_cast<const A27760Data*>(b));')
    text = edit(text, 'void __cdecl CompareHelpers(int a, int b);\n', '')
    text = edit(text, 'void __cdecl Object_CompareHelpers_Thunk(int a, int b)',
                'bool __cdecl Object_CompareHelpers_Thunk(const ColorKeyA299* a, const ColorKeyA299* b)')
    text = edit(text, '    CompareHelpers(a, b);', '    return CompareHelpers(a, b);')
    text = edit(text, 'bool AreRecordsEqual(const A2C550Key& kA, const A2C550Key& kB);',
                'static_assert(sizeof(A2C550Key) == 28 && offsetof(A2C550Key, m_fValueX) == 8);')
    text = edit(text, '    if (!AreRecordsEqual(kA, kB))',
                '    FloatRecord_b5532 a{kA.m_fTime, kA.m_fValue}, b{kB.m_fTime, kB.m_fValue};\n'
                '    if (!AreRecordsEqual(&a, &b))')
    text = block(text, 'namespace fnv_00a2d1d0 {', '// @fnv 0x00a2d1d0', 'namespace fnv_00a2d1d0 {\n')
    return text
