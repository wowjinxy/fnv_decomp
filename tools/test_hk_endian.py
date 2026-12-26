"""Exercise the generated Win32 contact converter and its recursive helpers."""
from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from x64_hk_endian import CONTACT, ENDIAN, STAGING
from x64_sources import prepare_selected_tree


def main():
    cl, env = find_msvc('x86')
    unit = CONTACT + 'hkpserializedagentnnentry.cpp'
    save = CONTACT + 'hkpsavecontactpointsutil.cpp'
    with TemporaryDirectory(prefix='hk-endian-') as folder:
        temp = Path(folder)
        src = temp / 'sources'
        prepare_selected_tree(ROOT, src, [unit, save, ENDIAN, STAGING], 'x86')
        s = (src / STAGING).read_text(encoding='latin1')
        assert 'fnv_win32_hk_endian.h' in s
        assert 'fnv_win32_hk_endian.inl' in (src / ENDIAN).read_text(encoding='latin1')
        # Extract only the production converter functions, excluding other staging units.
        code = function((src / save).read_text(encoding='latin1'), '// @fnv 0x00dcd4d0')
        code += function(s, '// @fnv 0x00e05de0')
        code += s[s.index('// @fnv 0x00e05e20'):s.index('// @fnv 0x00e09620')]
        code += s[s.index('struct Payload\n'):s.index('namespace fnv_00e18b70 {')]
        code += s[s.index('inline void swap16E05E('):s.index('struct S00e0bf50_Acc\n')]
        (temp / 'contact_dispatch.inl').write_text(code, encoding='latin1')
        support = native_support(cl, env, temp, src, reflection=False)
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + folder, '/I' + str(src / 'include'), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/hk_endian_smoke.cpp'), str(src / unit), str(src / ENDIAN),
                            '/Fe:' + str(exe), *support, '/link', '/OPT:REF', 'advapi32.lib'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'contact byte order, agent dispatch and nested sectors passed')


if __name__ == '__main__':
    main()
