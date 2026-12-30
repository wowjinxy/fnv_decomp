"""Bind the PC step Boolean key callbacks to their actual Win32 signatures."""
from x86_doors import block, edit
from x86_key_release import CRT, OWNER

HEADER = '#include "fnv_win32_bool_keys.h"\n'
HANDLERS = {
    'Copy': 'NiStepBoolKey_Copy',
    'Allocate': 'AllocateArr8Array',
    'Interpolate': 'SelectByteByThreshold',
    'Insert': 'Runtime_AllocateStorage_00a2ccd0',
}
INSERT = 'src/staging/blk_00a20000_o2_noehsc_variant.cpp'
ANIM = 'src/gamebryo2.2/corelibs/nianimation/'
BOOL = ANIM + 'niboolkey.cpp'
EMITTER = 'src/gamebryo2.2/corelibs/niparticle/nipsysemitterctlr.cpp'


def bool_keys(text, path):
    if path == CRT:
        text = edit(text, 'void AllocateArr8Array();\n', '')
        for op, name in HANDLERS.items():
            text = edit(text, f'void __cdecl {name}();\n', '', 2 if op == 'Allocate' else 1)
            prefix = f'FnvKeys::registry.functions[FnvKeys::{op}][35] = reinterpret_cast<FnvKeys::Callback>'
            text = edit(text, prefix + f'(&{name});', prefix + f'(&::{name});')
        return HEADER + text
    if path == INSERT:
        # Only forward declarations survive in this variant. The equality
        # header already supplies the real time/value record and signatures.
        text = block(text, 'struct FloatRecord_b5532\n', 'typedef void(__thiscall* Fn_00a26fa0_cb)', '')
        return HEADER + '#include "fnv_win32_key_release.h"\n' + block(
            text, 'struct BoolKeyS\n', 'struct A28F00Elem', INSERT_BODY)
    if path in (BOOL, EMITTER, ANIM + 'niboolinterpolator.cpp', ANIM + 'nibooltimelineinterpolator.cpp'):
        return HEADER + interpolation(text, path)
    if path != OWNER:
        return text
    text = edit(text, 'extern "C" unsigned char DAT_011f367d;\n// @fnv 0x00a291d0',
                'extern "C" { unsigned char DAT_011f367d = 0; }\n// @fnv 0x00a291d0')
    text = edit(text, 'extern "C" unsigned char __cdecl NiBoolKey_GenInterp(float, const void*, int, '
                'unsigned int, unsigned int*, unsigned char);\n', '')
    text = edit(text, 'NiBoolKey_GenInterp(fTime, pkKeys, eType, uiNumKeys, &uiLastIdx, ucSize)',
                'NiBoolKey_GenInterp(fTime, static_cast<const NiAnimationKey*>(pkKeys), '
                'eType, uiNumKeys, &uiLastIdx, ucSize)')
    text = block(text, 'struct FUN_00a2cc10_T', '// @fnv 0x00a2d1e0', '''// @fnv 0x00a2cc10
void __cdecl NiStepBoolKey_Copy(BoolKeyA291* dst, const BoolKeyA291* src)
{
    dst->time = src->time;
    dst->b = src->b;
}

''')
    text = block(text, 'struct FUN_00a2cc40_S', 'struct A2CC60Stream;', '''// @fnv 0x00a2cc40
void __cdecl SelectByteByThreshold(float ratio, const BoolKeyA291* first,
                                   const BoolKeyA291* second, unsigned char* result)
{
    *result = (ratio < 1.0f ? first : second)->b;
}

''')
    # Keep the nontrivial array destructor: MSVC emits the count cookie even
    # though deletion at 00A2A600 doesn't need to walk individual keys.
    return HEADER + edit(text, '// Allocates an array of count Arr8 objects',
                         'static_assert(sizeof(Arr8) == sizeof(BoolKeyA291));\n\n'
                         '// Allocates an array of count Arr8 objects')


def interpolation(text, path):
    if path == BOOL:
        return edit(text, 'bool NiBoolKey_GenInterp(float fTime,', 'bool __cdecl NiBoolKey_GenInterp(float fTime,')
    if path == EMITTER:
        text = block(text, 'extern "C" bool __cdecl NiBoolKey_GenInterp(', '// Retained emitter layout:', '')
        text = edit(text, 'emitterKeys, activeType, activeCount, uiLastIndex, boolKeySize);',
                    'reinterpret_cast<const NiAnimationKey*>(emitterKeys), activeType, activeCount, '
                    '&uiLastIndex, boolKeySize);', 2)
        return text
    if path == ANIM + 'niboolinterpolator.cpp':
        text = block(text, 'int __cdecl NiBoolKey_GenInterp(', '// @fnv 0x00a533c0', '')
        return edit(text, '((unsigned char)NiBoolKey_GenInterp(fTime, pkKeys, uiOther, '
                    'ItemUpdateArray, &m_uiLastIdx, ucFlag) != 0)',
                    'NiBoolKey_GenInterp(fTime, reinterpret_cast<const NiAnimationKey*>(pkKeys), '
                    'uiOther, ItemUpdateArray, &m_uiLastIdx, ucFlag)')
    text = block(text, 'unsigned char __cdecl NiBoolKey_GenInterp(', '// Evaluates the boolean key timeline', '')
    return edit(text, 'NiBoolKey_GenInterp(time, keys, type, count, m_uiLastIdx, stride)',
                'NiBoolKey_GenInterp(time, reinterpret_cast<const NiAnimationKey*>(keys), '
                'type, count, &m_uiLastIdx, stride)')


INSERT_BODY = '''// @fnv 0x00a2ccd0
bool __cdecl Runtime_AllocateStorage_00a2ccd0(float time, BoolKeyA291*& keys, unsigned& count)
{
    unsigned index;
    BoolKeyA291* old = keys;
    if (!NiAnimationKey::FindKeyIndex(time, reinterpret_cast<NiAnimationKey*>(old),
                                      count, index, sizeof(*old)))
        return false;
    BoolKeyA291* next = static_cast<BoolKeyA291*>(AllocateArr8Array(count + 1));
    if (index)
        ::memmove(next, old, index * sizeof(*old));
    if (count > index)
        ::memmove(next + index + 1, old + index, (count - index) * sizeof(*old));
    unsigned char value = NiBoolKey_GenInterpDefault(time, old, NiAnimationKey::STEPKEY, count, sizeof(*old));
    next[index].time = time;
    next[index].b = value;
    ++count;
    NiStepPosKey_DeleteArray(old);
    keys = next;
    return true;
}

'''
