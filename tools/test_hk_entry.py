"""Win32 serialized collision entry: use the generated owner and real allocator."""
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from x64_hk_entry import CONTACT
from x64_sources import prepare_selected_tree


def main():
    cl, env = find_msvc('x86')
    unit = CONTACT + 'hkpserializedagentnnentry.cpp'
    save = CONTACT + 'hkpsavecontactpointsutil.cpp'
    agg = 'src/generated/aggregate_initializers_o2.cpp'
    with TemporaryDirectory(prefix='hk-entry-') as folder:
        temp = Path(folder)
        src = temp / 'sources'
        prepare_selected_tree(ROOT, src, [unit, save, agg], 'x86')
        assert 'fnv_win32_hk_entry_info.inl' in (src / agg).read_text(encoding='latin1')
        s = (src / save).read_text(encoding='latin1')
        assert 'fnv_win32_hk_serialize_entry.inl' in s
        assert 'fnv_win32_hk_track.inl' in s
        helper = 'src/staging/blk_00d20000_o2.cpp'
        addresses = (ROOT / helper).read_text(encoding='latin1')
        (temp / 'track_address.inl').write_text(function(addresses, '// @fnv 0x00d32ad0')
                                               + function(addresses, '// @fnv 0x00d32ac0'))
        assert 'fnv_win32_hk_restore_entry.inl' in s
        info = (src / 'include/fnv_win32_hk_system_info.inl').read_text(encoding='latin1')
        (temp / 'registration.inl').write_text(info[:info.index('void* __cdecl getVtablehkpPhysicsSystem()')])
        decoder = s[s.index('struct DCD6A0Context;'):s.index('struct DCD6A0Item\n')]
        decoder += function(s, 'struct CollisionRecordHeader\n') + ';\n'
        decoder += function(s, 'struct DCD6A0Item\n') + ';\n'
        decoder += function(s, '// @fnv 0x00dcd4d0')
        decoder += function(s, 'static int DCD6A0GetAgentId(')
        decoder += function(s, '// @fnv 0x00dcd6a0')
        (temp / 'entry_types.inl').write_text(decoder)
        (temp / 'decode.inl').write_text(function(s, '// @fnv 0x00dcd550'))
        support = native_support(cl, env, temp, src, reflection=False)
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + folder, '/I' + str(src / 'include'), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/hk_entry_smoke.cpp'), str(src / unit),
                            '/Fe:' + str(exe), *support, '/link', '/OPT:REF', 'advapi32.lib'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'serialized entry lifecycle and save checks passed')


if __name__ == '__main__':
    main()
