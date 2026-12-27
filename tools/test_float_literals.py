"""Exercise the actual Win32 initializers that consume shared float literals."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from x64_sources import port_source


def initializer(unit, begin, signature):
    path = f'src/staging/blk_{unit}_o2.cpp'
    source = port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')
    start = source.index('static constexpr float DAT_' + begin)
    return source[start:source.index('\n}', source.index(signature, start)) + 2]


def run():
    cl, env = find_msvc('x86')
    defaults = initializer('00cc0000', '0101df44', 'FUN_00cd8a10_cls::InitializeDefaults()')
    split = initializer('00dc0000', '0101e2bc', 'FUN_00dd50f0_cls::hkpMoppSplitter_')
    camera_path = 'src/fallout_shared/bgscamerashot.cpp'
    camera = port_source((ROOT / camera_path).read_text(encoding='latin1'), camera_path, 'x86')
    start = camera.index('void BGSCameraShot::InitItem()')
    camera = camera[start:camera.index('\n}', start) + 2]
    with TemporaryDirectory(prefix='fnv-float-') as tmp:
        path = Path(tmp) / 'literals.cpp'
        path.write_text('namespace Defaults {\n' + defaults + '\n}\n' + split + r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include <cmath>
// Exercise the native initializer with isolated form and warning services.
constexpr double DAT_01032980 = static_cast<double>(0.0001f);
constexpr char DAT_01032930[] = "test";
int warnings, inits;
void Warning(const char*, const char*) { ++warnings; }
struct TESImageSpaceModifiableForm { static void InitItem(void*) { ++inits; } };
struct BGSCameraShot {
    struct { float m_fTimeMultiplier; } Data;
    bool initialized = false;
    bool GetInitialized() const { return initialized; }
    const char* GetName() const { return "camera"; }
    void SetInitializationState(bool value) { initialized = value; }
    void InitItem();
};
''' + camera + r'''
int main() {
    const float limit = static_cast<float>(DAT_01032980);
    const float values[] = {-1.f, 0.f, std::nextafter(limit, 0.f), limit, 1.f};
    for (float v : values) {
        BGSCameraShot shot{{v}};
        warnings = inits = 0;
        shot.InitItem();
        assert(shot.initialized && shot.Data.m_fTimeMultiplier == (v < limit ? 0.1f : v));
        shot.InitItem();
        assert(inits == 1 && warnings == (v < limit ? 1 : 0));
    }
    Defaults::FUN_00cd8a10_cls a;
    static_assert(offsetof(Defaults::FUN_00cd8a10_cls, m_68) == 0x68);
    std::memset(&a, 0x55, sizeof(a));
    assert(a.InitializeDefaults() == &a);
    assert(a.m_68 == .2f && a.m_60 == 1 && a.unk61 == 0x55 && !a.m_64);
    assert(a.m_6c == 1.f && a.m_7c == 1.f && !a.m_80 && !a.m_84);
    FUN_00dd50f0_cls b;
    static_assert(offsetof(FUN_00dd50f0_cls, m_14) == 0x14);
    for (int mode = -1; mode < 3; ++mode) {
        std::memset(&b, 0x55, sizeof(b));
        assert(b.hkpMoppSplitter_hkpMoppSplitParams_hkpMoppSplitParams(mode) == &b);
        assert(b.m_00 == (mode == 0 ? .2f : mode == 1 ? .05f : .1f));
        assert(b.m_08 == (mode == 1 ? 30 : 10));
        assert(b.m_04 == 1000 && b.m_0c == 5 && b.m_10 == 5 && b.m_14 == 1);
    }
}
''', encoding='latin1')
        for opt in ('Od', 'O2'):
            image = path.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(path), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 initializer test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: camera threshold, defaults and MOPP modes -1 through 2 passed')


if __name__ == '__main__':
    run()
