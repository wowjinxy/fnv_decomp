"""Win32 BSTreadTransfInterpolator, PC 010979F4. Not the phase blend."""
from x86_doors import block, edit
from x86_blend_loaders import ANIM, SDM, check_functions

TRACK = ANIM + 'bstreadtransfinterpolator.cpp'
COPY = ANIM + 'bstreadtransfinterpolator_decl_variant_ehsc_noehsc_variant.cpp'
LOAD = ANIM + 'bstreadtransfinterpolator_noehsc_variant.cpp'
ALPHA = 'src/gamebryo2.2/corelibs/nimain/nialphaaccumulator.cpp'
PREFIX = '''#define FNV64_NIPOINTER_INLINE_BODIES
#include "fnv_win32_tread_track.h"
#include "fnv_native_stream_bytes.h"
'''


def tread_track(text, path):
    if path == SDM:
        if 'static const char s_sz66[] = "BSTreadTransfInterpolator";' not in text:
            raise ValueError('Review tread track registration')
        text = edit(text, 'void CreateDerivedA43370();', 'NiObject* __cdecl CreateTreadTrack();')
        return edit(text, 'FUN_00a64900(s_sz66, CreateDerivedA43370);',
                    'NiStream::RegisterObjectLoader(s_sz66, CreateTreadTrack);')
    if path == 'include/BSTreadTransfInterpolator.h':
        text = edit(text, '    virtual void LinkObject(NiStream& arStream);', '''    static const NiRTTI ms_RTTI;
    bool RegisterStreamables(NiStream&) override;''')
        text = edit(text, '    virtual bool IsEqual(NiObject* apObject) const;',
                    '    bool IsTransformValueSupported() const override;')
        return block(text, '    void CopyMembers(BSTreadTransfInterpolator*', '    TreadTransformEntry* Links;',
                     '    void CopyMembers(BSTreadTransfInterpolator*, CloningProcess&);\n\n')
    if path == ALPHA:
        # Displaced track code; keep the subsequent accumulator factory's allocator.
        text = block(text, 'extern float DAT_01096b8c;', '// The base equality thunk', '')
        text = block(text, 'struct Base0_a43370', 'extern int DAT_011f4748;', '')
        return block(text, 'void NiKeyBasedInterpolator_LinkObject();', 'void __cdecl NiKeyBasedInterpolator_LoadBinary();', '')
    if path == TRACK:
        check_functions(text, 'a43560 a43580 a435a0 a43a50 a435c0 a434b0 a435e0 a43600 a439e0 a43840')
        return (PREFIX + '#include "fnv_win32_tread_track.inl"\n\n' +
                text[text.index('unsigned BSTreadTransfInterpolator::ChannelType('):])
    if path == LOAD:
        check_functions(text, 'a438d0')
        text = PREFIX + text[text.index('// @fnv 0x00a438d0'):]
        return edit(text, 'NiStreamLoadBinary(arStream, uiNumLinks);', 'FnvStartup::ReadStreamValue(arStream, uiNumLinks);')
    if path == COPY:
        check_functions(text, 'a43690')
        text = PREFIX + '#include "fnv_native_nistream.h"\n#include <cstring>\n' + text[text.index('// @fnv 0x00a43690'):]
        text = edit(text, 'void* kCloning)', 'CloningProcess& kCloning)')
        text = block(text, '    reinterpret_cast<void (__thiscall *', '    delete[] pkDest->Links;',
                     '    NiObject::CopyMemberData(pkDest, kCloning);\n')
        text = edit(text, 'pkDest->Links[i].name = Links[i].name;',
                    'FnvNif::AssignFixedString(pkDest->Links[i].name, Links[i].name);')
        return edit(text, 'pkDest->spLerpData = spLerpData;', 'pkDest->spLerpData = spLerpData.m_pObject;')
    return text
