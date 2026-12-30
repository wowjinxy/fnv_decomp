"""Win32 animation string palette: one typed factory and object layout."""
from x86_doors import edit

ANIM = 'src/gamebryo2.2/corelibs/nianimation/'
SDM = ANIM + 'nianimationsdm.cpp'
PALETTE = ANIM + 'nistringpalette.cpp'


def string_palette(text, path):
    if path == SDM:
        if 'static const char s_sz53[] = "NiStringPalette";' not in text:
            raise ValueError('Review NiAnimationSDM palette registration')
        text = edit(text, 'void NiStringPalette_CreateObject();',
                    'NiObject* __cdecl NiStringPalette_CreateObject();')
        return edit(text, 'FUN_00a64900(s_sz53, NiStringPalette_CreateObject);',
                    'NiStream::RegisterObjectLoader(s_sz53, NiStringPalette_CreateObject);')
    if path == PALETTE:
        # Retain the separate 00A471D0 byte reader and its stream accessor.
        expected = ['00a47140', '00a47190', '00a471d0', '00a47210', '00a470c0', '00a47150', '00a472b0']
        if [l[10:] for l in text.splitlines() if l.startswith('// @fnv 0x')] != expected:
            raise ValueError('Review NiStringPalette definitions')
        prefix = text[:text.index('extern "C" void* g_011f3f30;')]
        reader = text[text.index('inline NiBinaryStream& NiStream::Istr()'):
                      text.index('inline unsigned int NiBinaryStream::Write(')]
        return prefix + reader + '#include "fnv_win32_string_palette.inl"\n'
    return text
