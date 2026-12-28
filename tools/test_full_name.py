"""Exercise production full-name methods with Win32 RTTI and BSStringT bodies."""
from pathlib import Path
import subprocess
import time
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_scene_bounds import excerpt
from test_x86_actor_stop import method, source
from x86_reference_name import REF


def run():
    core = 'src/bscore/bsstring.cpp'
    font = 'src/bsmenu/font.cpp'
    parts = [
        excerpt(core, 'unsigned int __cdecl BSMAX(unsigned int, unsigned int);',
                'template BSStringT<char>& BSStringT<char>::operator=(const char* text);'),
        excerpt(core, 'unsigned int __cdecl BSMAX(unsigned int auiFirst,', '\n}'),
        excerpt(font, 'inline unsigned int FontStringRuntimeLength(', 'return strlen(text); }'),
        excerpt(font, 'template <class T> __forceinline const T* BSStringT<T>::String() const', '\n}'),
        excerpt('src/effectsetting.cpp', '#include "fnv_string_compare.inl"', '\n}'),
        excerpt('src/fallout_shared/bgsterminal.cpp', 'template <> int BSStringT<char>::StrCmp(', '\n}'),
    ]
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-name-') as temp:
        out = Path(temp)
        (out / 'name_strings.inl').write_text('\n'.join(parts), encoding='latin1')
        placed = method(source(REF), 'const char* TESObjectREFR::GetFullName()')
        (out / 'placed_name.inl').write_text(placed, encoding='latin1')
        for mode in ('Od', 'O2'):
            exe = out / ('name_' + mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/GR', '/std:c++17', '/' + mode,
                            '/I' + str(ROOT / 'include'), '/I' + temp,
                            str(ROOT / 'tools/x64/full_name_smoke.cpp'), '/Fe:' + str(exe),
                            '/link', '/MACHINE:X86', '/INCREMENTAL:NO'], cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise ValueError('expected a Win32 test executable')
            subprocess.run([exe], cwd=out, timeout=15, check=True)
            # Windows can keep the image mapped briefly after process exit.
            for attempt in range(21):
                try:
                    exe.unlink()
                    break
                except PermissionError:
                    if attempt == 20:
                        raise
                    time.sleep(0.1)


if __name__ == '__main__':
    run()
