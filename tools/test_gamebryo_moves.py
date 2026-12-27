"""Exercise Win32 image and vertex-buffer copies with the native CRT."""
from pathlib import Path
import subprocess
import time
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_scene_bounds import excerpt


def run():
    leaf = 'src/speedtree/leafgeometry_ob1_variant.cpp'
    tree = 'src/speedtree/speedtreert_ob1_variant.cpp'
    vb = 'src/gamebryo2.2/corelibs/niconsolerenderer/niconsolevbmanager.cpp'
    code = '\n'.join((
        '#include <cassert>\n#include <string.h>',
        '#include <windows.h>\n#include <stddef.h>',
        '#include "CVec3.h"',
        excerpt(leaf, 'inline CVec3::CVec3()', '\n}'),
        excerpt(leaf, 'inline void CVec3::Set(float a, float b, float c)', '\n}'),
        excerpt(tree, 'struct BVecQ\n', '\n};'),
        excerpt(tree, 'struct V3Q\n', '\n};'),
        excerpt(tree, 'inline void CopyV(V3Q& d, const BVecQ& s)', '\n}'),
        'static void leafRows(float** ppMatrices, CVec3* akCopyCur, int ausIndex, int usRowCount, int i, int j) {',
        excerpt(leaf, 'float* pDest = ppMatrices[ausIndex]', '::memmove(pDest, &akCopyCur[3], 0xc);'),
        '}',
        excerpt(vb, 'void __stdcall CopyStridedElements(', '\n}'),
        excerpt(vb, 'struct VTBL_00e8c0d0 ', 'bool CopyAndRelease(void* p);\n};'),
        excerpt(vb, 'bool S_00e8c0d0::CopyAndRelease(', '\n}').replace(
            'LeaveCriticalSection(m_cs);', 'LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_cs));'),
        """
// Only the bounds read is under test. The fixture owns no backing resource.
BVecQ::~BVecQ() = default;
static_assert(sizeof(CVec3) == 12 && sizeof(BVecQ) == 24 && sizeof(V3Q) == 12);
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
    BVecQ bounds{1, 2, 3, {17, 18, 19}};
    struct Guard { V3Q value; int marker; } dst{V3Q(0, 0), 73};
    CopyV(dst.value, bounds);
    assert(dst.value.x == 1 && dst.value.y == 2 && dst.value.z == 3 && dst.marker == 73);
    CVec3 rows[4];
    float storage[65];
    for (float& x : storage) x = -1;
    for (int k = 0; k < 4; ++k)
        (rows[k].*static_cast<void (CVec3::*)(float,float,float)>(&CVec3::Set))(k, k+4, k+8);
    float* matrices[] = {nullptr, storage};
    leafRows(matrices, rows, 1, 2, 1, 1);
    for (int k = 0; k < 65; ++k) {
        int r = k - 48;
        assert(storage[k] == (r < 0 || r >= 16 || r % 4 == 3 ? -1 : r/4 + (r%4)*4));
    }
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

}
"""))
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-rgb-') as tmp:
        source = Path(tmp) / 'image.cpp'
        source.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = source.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), str(source), '/Fe:' + str(image), '/link', '/MACHINE:X86'],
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
            print(f'Win32 /{opt}: leaf rows, bounds, strides and release passed')

    # Exercise the RGB copies with the actual format records and shared bit layout.
    import test_x86_checkerboard
    test_x86_checkerboard.run()


if __name__ == '__main__':
    run()
