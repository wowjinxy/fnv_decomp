"""Exercise Win32 image and vertex-buffer copies with the native CRT."""
from pathlib import Path
import subprocess
import time
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from link_x64 import is_native_image
from test_scene_bounds import excerpt


def run():
    vb = 'src/gamebryo2.2/corelibs/niconsolerenderer/niconsolevbmanager.cpp'
    rgb = 'src/staging/blk_00a60000_o2.cpp'
    path = 'src/gamebryo2.2/corelibs/nimain/nidevimageconverter.cpp'
    code = '\n'.join((
        '#include <cassert>\n#include <string.h>',
        '#include <windows.h>\n#include <stddef.h>',
        excerpt(vb, 'void __stdcall CopyStridedElements(', '\n}'),
        excerpt(vb, 'struct VTBL_00e8c0d0 ', 'bool CopyAndRelease(void* p);\n};'),
        excerpt(vb, 'bool S_00e8c0d0::CopyAndRelease(', '\n}').replace(
            'LeaveCriticalSection(m_cs);', 'LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_cs));'),
        excerpt(path, 'struct Format_a7a1f0\n', '\n};'),
        excerpt(path, 'void __cdecl NiDevImageConverter_ProcessEntries_00a7a1f0(', '\n}'),
        excerpt(rgb, 'struct FUN_00a77110_info\n', '\n};'),
        excerpt(rgb, 'void __cdecl NiDevImageConverter_ConvertRGBA32To24(', '\n}'),
        excerpt(rgb, 'namespace fnv_00a77460 {', '}  // namespace fnv_00a77460'),
        """
static_assert(offsetof(S_00e8c0d0, m_cs) == 0x80 && sizeof(CRITICAL_SECTION) == 24);
static S_00e8c0d0 state{};
static int result;
static int calls;
static int __stdcall unlocked(void*)
{
    assert(!state.m_dst && !state.m_iElementCount);
    assert(reinterpret_cast<CRITICAL_SECTION*>(state.m_cs)->RecursionCount == 0);
    ++calls;
    return result;
}

int main()
{
    char bytes[] = "abcdef";
    char packed[] = "!---------!";
    CopyStridedElements(packed + 1, bytes, 3, 2, 0);
    assert(!strcmp(packed, "!---------!"));
    CopyStridedElements(packed + 1, bytes, 3, 2, 3);
    assert(!strcmp(packed, "!ab-cd-ef-!"));
    auto cs = reinterpret_cast<CRITICAL_SECTION*>(state.m_cs);
    InitializeCriticalSection(cs);
    VTBL_00e8c0d0 table{};
    table.fn = unlocked;
    OBJ_00e8c0d0 buffer{&table};
    for (result = -1; result <= 1; ++result) {
        char out[] = "!------!";
        EnterCriticalSection(cs);
        state.m_src = bytes;
        state.m_dst = out + 1;
        state.m_iElementCount = 6;
        assert(state.CopyAndRelease(&buffer) == (result >= 0));
        assert(state.m_src == bytes && !strcmp(out, "!abcdef!"));
    }
    assert(calls == 3);
    DeleteCriticalSection(cs);

    Format_a7a1f0 format{0xff, 0xff00};
    unsigned char pixels[] = {90, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 99};
    auto move = [&](int dst, int src) {
        NiDevImageConverter_ProcessEntries_00a7a1f0(1, 2, 0, pixels + dst, 0, 0, pixels + src, &format);
    };
    move(3, 1);
    const unsigned char forward[] = {90, 1, 2, 1, 2, 3, 4, 5, 6, 9, 10, 11, 12, 99};
    assert(!memcmp(pixels, forward, sizeof(pixels)));
    move(1, 3);
    format.unk00 = 0xff0000;
    move(7, 1);
    const unsigned char swapped[] = {90, 1, 2, 3, 4, 5, 6, 3, 2, 1, 6, 5, 4, 99};
    assert(!memcmp(pixels, swapped, sizeof(pixels)));
    format.unk04 = 0;
    move(1, 7);
    assert(!memcmp(pixels, swapped, sizeof(pixels)));

    const unsigned masks[] = {0xffu, 0xff0000u};
    for (unsigned red : masks) {
        unsigned mask[] = {red, 0xff00};
        FUN_00a77110_info info{red, 0xff00};
        unsigned char rgba[10] = {90};
        rgba[9] = 99;
        fnv_00a77460::ConvertRgbToRgba(1, 2, 0, rgba + 1, 0, 0, pixels + 1, mask);
        assert(rgba[0] == 90 && rgba[9] == 99 && rgba[4] == 255 && rgba[8] == 255);
        assert(rgba[1] == (red == 0xff ? 1 : 3) && rgba[7] == (red == 0xff ? 6 : 4));
        unsigned char rgb[8] = {90, 0, 0, 0, 0, 0, 0, 99};
        NiDevImageConverter_ConvertRGBA32To24(1, 2, 0, rgb + 1, 0, &info, rgba + 1);
        assert(rgb[0] == 90 && rgb[7] == 99 && !memcmp(rgb + 1, pixels + 1, 6));
    }
}
"""))
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-rgb-') as tmp:
        source = Path(tmp) / 'image.cpp'
        source.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = source.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(source), '/Fe:' + str(image), '/link', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise ValueError('expected Win32')
            subprocess.run([image], cwd=tmp, check=True, timeout=15)
            for attempt in range(21):
                try:
                    image.unlink()
                    break
                except PermissionError:
                    if attempt == 20:
                        raise
                    time.sleep(0.1)
            print(f'Win32 /{opt}: strides, release, overlap, RGB/BGR and RGBA guards passed')


if __name__ == '__main__':
    run()
