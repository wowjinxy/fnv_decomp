"""PC 00A3DA50 four-byte transfers and the Boolean step key stream callbacks."""
from x86_bool_keys import ANIM, BOOL, CRT, OWNER
from x86_doors import block, edit

HEADER = '#include "fnv_win32_key_io.h"\n'
READ = 'src/gamebryo2.2/corelibs/niconsolerenderer/niconsolepersistentsrctexturerendererdata.cpp'
SHARED = {
    ANIM + 'nibonelodcontroller_od_variant.cpp': (
        'extern "C" void __cdecl CallAnimCallback(void*, const void*);',
        ('kStream, &m_iLOD', 'kStream, &m_iLOD'),
        ('kStream, &object', 'kStream, &object')),
    'src/fallout_shared/tesleveledlist.cpp': (
        'void __cdecl CallAnimCallback(void*, int*);',
        ('arStream, &f24', 'static_cast<NiStream*>(arStream), &f24')),
    ANIM + 'nifloatkey.cpp': (
        'void __cdecl CallAnimCallback(NiStream*, SObj*);',
        ('pStream, pObj', 'pStream, pObj')),
    'src/staging/blk_00c40000_od.cpp': (
        'void __cdecl CallAnimCallback(SStream*, SObj*);',
        ('reinterpret_cast<SStream*>(stream), reinterpret_cast<SObj*>(this + 0x18)',
         'stream, reinterpret_cast<const char*>(this) + 0x18'),
        ('(SStream*)&arStream, (SObj*)&a', '&arStream, &a'),
        ('(SStream*)stream, (SObj*)((char*)this + 0x18)', 'stream, reinterpret_cast<const char*>(this) + 0x18')),
    'src/staging/blk_00c60000_od.cpp': (
        'void __cdecl CallAnimCallback(SStream*, SObj*);',
        ('reinterpret_cast<SStream*>(arStream), reinterpret_cast<SObj*>(reinterpret_cast<char*>(this) + 0x20)',
         'static_cast<NiStream*>(arStream), reinterpret_cast<const char*>(this) + 0x20')),
}


def key_io(text, path):
    if path in SHARED:
        decl, *calls = SHARED[path]
        text = edit(text, decl + '\n', '')
        for old, new in calls:
            text = edit(text, f'CallAnimCallback({old});', f'FnvKeyIO::WriteWord({new});')
        return HEADER + text
    if path == CRT:
        for op, name, target in [('Create', 'NiStream_ProcessEntries_00a2cdc0', 'ReadSteps'),
                                 ('Save', 'Object_WriteEnabledFlags', 'WriteSteps')]:
            text = edit(text, f'void __cdecl {name}();\n', '')
            prefix = f'FnvKeys::registry.functions[FnvKeys::{op}][35] = reinterpret_cast<FnvKeys::Callback>'
            text = edit(text, prefix + f'(&{name});', prefix + f'(&FnvKeyIO::{target});')
        return HEADER + text
    if path == READ:
        return HEADER + '#include "fnv_win32_bool_keys.h"\n' + block(
            text, 'namespace fnv_00a2cdc0 {', 'struct _Call_a5d3a0', READER)
    if path == BOOL:
        return HEADER + block(text, 'struct OutputStream\n', '#include "../../../../include/NiAnimationKey.h"', STEP)
    if path != OWNER:
        return text
    for signature, args, stream in [('int stream, void* pkKey', 'a, apTarget', 'reinterpret_cast<NiStream*>(a), apTarget'),
                                    ('void* stream, void* pkKey', 'a, b', 'static_cast<NiStream*>(a), b'),
                                    ('void* stream, Outer* pkKey', 'target, source', 'static_cast<NiStream*>(target), source')]:
        text = edit(text, f'void __cdecl CallAnimCallback({signature});\n', '')
        text = edit(text, f'CallAnimCallback({args});', f'FnvKeyIO::WriteWord({stream});')
    text = block(text, 'struct FUN_00a3da50_Anim {', 'struct S_a3dd40_Obj {', WRITER)
    return HEADER + block(text, 'struct A2CC60Stream;', 'struct Arr8 {', STEPS)


WRITER = '''// @fnv 0x00a3da50
void __cdecl FnvKeyIO::WriteWord(NiStream* stream, const void* field)
{
    NiBinaryStream* out = stream->m_pkOstr;
    unsigned size = 4;
    out->m_uiAbsoluteCurrentPos += out->m_pfnWrite(out, field, 4, &size, 1);
}

'''

STEP = '''#include "../../../../include/NiStream.h"
#include "../../../../include/NiBinaryStream.h"

// @fnv 0x00a295f0
void __cdecl FnvKeyIO::WriteStep(NiStream& stream, const BoolKeyA291& key)
{
    WriteWord(&stream, &key.time);
    unsigned char enabled = key.b != 0;
    NiBinaryStream* out = stream.m_pkOstr;
    unsigned size = 1;
    out->m_uiAbsoluteCurrentPos += out->m_pfnWrite(out, &enabled, 1, &size, 1);
}

'''

STEPS = '''// @fnv 0x00a2cc60
void __cdecl FnvKeyIO::WriteSteps(NiStream& stream, BoolKeyA291* keys, unsigned count)
{
    for (unsigned i = 0; i < count; ++i)
        WriteStep(stream, keys[i]);
}

'''

READER = '''// @fnv 0x00a29580
static void ReadBoolStep(NiStream& stream, BoolKeyA291& key)
{
    NiBinaryStream* in = stream.m_pkIstr;
    unsigned size = 4;
    in->m_uiAbsoluteCurrentPos += in->m_pfnRead(in, &key.time, 4, &size, 1);
    unsigned char enabled;
    in = stream.m_pkIstr;
    size = 1;
    in->m_uiAbsoluteCurrentPos += in->m_pfnRead(in, &enabled, 1, &size, 1);
    key.b = enabled != 0;
}

// @fnv 0x00a2cdc0
NiAnimationKey* __cdecl FnvKeyIO::ReadSteps(NiStream& stream, unsigned count)
{
    auto* keys = static_cast<BoolKeyA291*>(AllocateArr8Array(count));
    for (unsigned i = 0; i < count; ++i)
        ReadBoolStep(stream, keys[i]);
    return reinterpret_cast<NiAnimationKey*>(keys);
}

'''
