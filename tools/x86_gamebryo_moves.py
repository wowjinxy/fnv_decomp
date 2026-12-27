"""Win32 direct calls to the PC CRT's overlap-aware byte move, 00EC44D0."""
from collections import Counter
import re


# File, enclosing function and call count. These calls all have pointer
# operands and a byte count. Integer-address and indirect forms are separate.
CALLS = {
    'src/gamebryo2.2/corelibs/niconsolerenderer/niconsolerenderer.cpp': {'00e78f80': 2, '00e771f0': 2, '00e783b0': 2, '00e78d50': 2, '00e6f4e0': 1},
    'src/gamebryo2.2/corelibs/niconsolerenderer/nid3dshaderprogramcreatorobj.cpp': {'00e98370': 1},
    'src/gamebryo2.2/corelibs/niconsolerenderer/nid3dvertexshader.cpp': {'00e89ba0': 1},
    'src/gamebryo2.2/corelibs/nimain/nicamera.cpp': {'00a70f60': 1},
    'src/gamebryo2.2/corelibs/nimain/nidevimageconverter.cpp': {'00a7a1f0': 1},
    'src/gamebryo2.2/corelibs/nimain/niimageconverter.cpp': {'00a76c10': 1},
    'src/gamebryo2.2/corelibs/nimain/nioldscreenspace.cpp': {'00a72bb0': 1},
    'src/gamebryo2.2/corelibs/nimain/nipalette.cpp': {'00a8b110': 1, '00a8b080': 1},
    'src/gamebryo2.2/corelibs/nimain/niscreenelementsdata.cpp': {'00a87ae0': 8},
    'src/gamebryo2.2/corelibs/nimain/niscreenloddata.cpp': {'00a95d60': 1, '00a96030': 1, '00a95f40': 1},
    'src/gamebryo2.2/corelibs/nimain/nisourcecubemap.cpp': {'00a60940': 1},
    'src/gamebryo2.2/corelibs/nimain/nistring.cpp': {'00a88b10': 1},
    'src/gamebryo2.2/corelibs/niparticle/bsstrippsysdata.cpp': {'00c26000': 1},
    'src/gamebryo2.2/corelibs/nisystem/bsniallocator_od_variant.cpp': {'00aa4200': 1},
    'src/gamebryo2.2/corelibs/nisystem/nimemstream.cpp': {'00aa2dd0': 2, '00aa2e60': 1, '00aa2ec0': 1, '00aa2f20': 1},
    'src/staging/blk_00a20000_o2.cpp': {'00a27080': 2, '00a2d260': 2, '00a2a620': 2},
    'src/staging/blk_00a20000_o2_noehsc_variant.cpp': {'00a2ccd0': 2, '00a28f50': 2, '00a2a390': 2, '00a2ac30': 2, '00a2c1b0': 2, '00a2c890': 2, '00a2d000': 2, '00a2d6c0': 2},
}


def port_gamebryo_moves(text, path):
    if path == 'src/staging/blk_00a60000_o2.cpp':
        # Both PC comparisons (00A77126, 00A77471) have immediate operands.
        from x86_doors import edit
        text = edit(text, 'extern int DAT_00ff0000;\n', '')
        text = edit(text, """#ifdef __clang__   // clang: one name, one language linkage; this declaration takes the earlier one's
extern "C++" unsigned char DAT_00ff0000 __asm__("_DAT_00ff0000");
#else
extern "C" unsigned char DAT_00ff0000;
#endif
// Converts a width-by-height RGB source image to RGBA in dst, writing 0xFF alpha and swapping channels when mask[0] matches DAT_00ff0000.
""", '')
        text = edit(text, 'key == (unsigned int)&DAT_00ff0000', 'key == 0x00ff0000u')
        return edit(text, 'mask[0] == (unsigned int)&DAT_00ff0000', 'mask[0] == 0x00ff0000u')
    expected = CALLS.get(path)
    if not expected:
        return text
    if path.endswith('/nidevimageconverter.cpp'):
        # PC 00A77D10 and 00A77BD0 call 00EC65A6 with 260-byte
        # destination buffers. Both discard the CRT errno_t result.
        from x86_doors import edit
        text = edit(text, 'void strcpy_s(char* dst, size_t size, const char* src);', '')
        text = edit(text, 'int __cdecl _strcpy_s(char*, unsigned int, const char*);', '')
        text = edit(text, '    strcpy_s(acStandardFilename, 260,', '    ::strcpy_s(acStandardFilename, 260,')
        text = edit(text, '    _strcpy_s(acFilePath, 260,', '    ::strcpy_s(acFilePath, 260,')
        # PC 00A7903D, 00A7A16F, 00A7A1FF compare red masks, not addresses.
        text = edit(text, 'extern int DAT_00ff0000;\n', '', 2)
        text = edit(text, '(unsigned int)&DAT_00ff0000', '0x00ff0000u', 2)
        text = edit(text, 'reinterpret_cast<unsigned int>(&DAT_00ff0000)', '0x00ff0000')
    # One shader unit declares ordinary memmove with C++ linkage.
    if '00e98370' in expected:
        text = text.replace('void* __cdecl memmove(void* d, const void* s, size_t n);', '')
    seen = Counter()
    current = None
    lines = text.splitlines(keepends=True)
    for i, line in enumerate(lines):
        if line.startswith('// @fnv 0x'):
            current = line.split('0x')[1][:8]
        if current not in expected:
            continue
        match = re.match(r'([ \t]*)(?:_memmove|FUN_00ec44d0|memmove)\(', line)
        if match:
            lines[i] = match[1] + '::memmove(' + line[match.end():]
            seen[current] += 1
    if seen != expected:
        raise ValueError(f'Review changed Win32 move calls in {path}: {seen}')
    return '#include <string.h>\n' + ''.join(lines)
