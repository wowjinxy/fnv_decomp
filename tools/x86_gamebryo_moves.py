"""Win32 Gamebryo and SpeedTree calls to the overlap-aware PC move, 00EC44D0."""
from collections import Counter
import re


# File, enclosing function and call count. These calls all have pointer
# operands and a byte count. Integer-address and indirect forms are separate.
CALLS = {
    'src/speedtree/leafgeometry_ob1_variant.cpp': {'00b28280': 2, '00b288f0': 4, '00b29190': 1},
    'src/speedtree/speedtreert_ob1_variant.cpp': {'00b044a0': 1, '00b036d0': 1},
    'src/staging/blk_009e0000_o2.cpp': {'009fc890': 1, '009f9e50': 1},
    'src/staging/blk_00ba0000_o2.cpp': {'00ba1ac0': 2, '00bb1f60': 1, '00bb2760': 1},
    'src/staging/blk_00c40000_od_ob1_variant.cpp': {'00c42960': 1, '00c5a0f0': 1},
    'src/gamebryo2.2/corelibs/nianimation/nifloatsextradatapoint3controller.cpp': {'00e8c820': 1},
    'src/gamebryo2.2/corelibs/niconsolerenderer/niconsolevbmanager.cpp': {'00e8c090': 1, '00e8c0d0': 1, '00e8bff0': 1, '00e8c1e0': 1},
    'src/gamebryo2.2/corelibs/niconsolerenderer/nid3dpass.cpp': {'00e81ca0': 1},
    'src/gamebryo2.2/corelibs/niconsolerenderer/nid3dshaderconstantmap.cpp': {'00e81f10': 1, '00e83650': 1},
    'src/gamebryo2.2/corelibs/niconsolerenderer/nid3dshaderprogramcreatorhlsl.cpp': {'00e95f20': 1},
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
    from x86_doors import edit
    # Lock returns a Win32 address via the out parameter. Stage into
    # +40 on lock; copy +40 to the hardware buffer at +48 before unlock.
    if '00e8bff0' in expected:
        text = edit(text, 'FUN_00ec44d0(Data(), out, length);',
                    'FUN_00ec44d0(Data(), reinterpret_cast<const void*>(out), length);')
    if '00e8c820' in expected:
        text = edit(text, '    unsigned lockArg;', '    void* lockArg;')
    # These helpers sit between @fnv markers, outside the preceding function.
    if '00b29190' in expected:  # B2935F also takes the overlap-aware PC path.
        text = edit(text, 'void* memcpy(void* pDest, const void* pSrc, size_t uiSize);', '')
        text = edit(text, 'memcpy(pLod->m_pFloatArrayAt18 + i * 3, &cNewPos, 12);',
                    'memmove(pLod->m_pFloatArrayAt18 + i * 3, &cNewPos, 12);')
    if '00b044a0' in expected:  # B0483F / B04866: only xyz from each padded bounding vector
        text = edit(text, 'FUN_00ec44d0(&d, &s, 0xc);', '::memmove(&d, &s, 0xc);')
    if '00e81f10' in expected:  # SetEntryData inlined at 00E82314
        text = edit(text, '_memmove(entry->m_pvDataSource, source, size);',
                    '::memmove(entry->m_pvDataSource, source, size);')
    if '00e95f20' in expected:  # NiMemcpy at 00E96203, 00E9643C and 00E965C3
        text = edit(text, '_memmove(pvDest, pvSrc, ItemUpdateArray);',
                    '::memmove(pvDest, pvSrc, ItemUpdateArray);')
        # The four entry/target setters call 00EC65A6. The two diagnostic
        # paths use 00404D80, which calls it and returns dst (discarded).
        text = edit(text, 'int __cdecl strcpy_s(char*, size_t, const char*);', '')
        text = edit(text, 'int __cdecl strcpy_s(char*, size_t, char*);', '')
        text = edit(text, '            _strcpy_s(pcNew', '            ::strcpy_s(pcNew', 2)
        text = edit(text, ' strcpy_s(pcNew', ' ::strcpy_s(pcNew', 2)
        text = edit(text, ' strcpy_s(pcError', ' ::strcpy_s(pcError', 2)
    if path.endswith('/nidevimageconverter.cpp'):
        # PC 00A77D10 and 00A77BD0 call 00EC65A6 with 260-byte
        # destination buffers. Both discard the CRT errno_t result.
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
