"""Win32 system ownership, virtual clone and remapping checks."""
import subprocess
from pathlib import Path
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from x64_hk_pack import POINTER_MAP
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from x64_hk_system import WORLD, UTIL
from x64_sources import prepare_selected_tree


def main():
    cl, env = find_msvc('x86')
    system = WORLD + 'hkpphysicssystem.cpp'
    contact = UTIL + 'dynamics/savecontactpoints/hkpphysicssystemwithcontacts.cpp'
    with TemporaryDirectory(prefix='hk-system-') as folder:
        temp = Path(folder)
        src = temp / 'sources'
        world = WORLD + 'hkpworld.cpp'
        owner = UTIL + 'serialize/hkpphysicsdataclass.cpp'
        data = UTIL + 'serialize/hkpphysicsdata.cpp'
        agg = 'src/generated/aggregate_initializers_o2.cpp'
        entry = UTIL + 'dynamics/savecontactpoints/hkpserializedagentnnentry.cpp'
        save = UTIL + 'dynamics/savecontactpoints/hkpsavecontactpointsutil.cpp'
        machine = 'src/havok/physics/collide/agent3/machine/nn/hkpagentnnmachine.cpp'
        prepare_selected_tree(ROOT, src, [system, contact, world, owner, data, agg, entry,
                                          save, machine, POINTER_MAP], 'x86')
        assert 'fnv_win32_hk_contact_load.inl' in (src / save).read_text(encoding='latin1')
        assert 'fnv_win32_hk_contact_save.inl' in (src / save).read_text(encoding='latin1')
        assert 'hkpSaveContactPointsUtil_loadContactPoints(&opts' in (src / data).read_text(encoding='latin1')
        pointers = (src / POINTER_MAP).read_text(encoding='latin1')
        assert 'fnv_win32_hk_ptr_insert.inl' in pointers
        lookup = function((src / machine).read_text(encoding='latin1'), '// @fnv 0x00cfdd70')
        for a in ('cb1930', 'cb18f0', 'cb1980'):
            lookup += function(pointers, '// @fnv 0x00' + a)
        (temp / 'contact_lookup.inl').write_text(lookup + '#include <fnv_win32_hk_ptr_insert.inl>\n')
        registration = (src / agg).read_text(encoding='latin1')
        assert 'fnv_win32_hk_system_info.inl' in registration
        record, = (line for line in registration.splitlines() if line.startswith('Agg6 g_0126d2e0'))
        (temp / 'contact_info.inl').write_text(record, encoding='latin1')
        s = (src / system).read_text(encoding='latin1')
        assert 'fnv_win32_hk_system.inl' in s
        # Take the actual per-unit array templates; drop unrelated terrain code.
        arrays = s[s.index('inline void memMoveD062('):s.index('void __stdcall hkMemoryTrackStreamWriter')]
        begin = s.rindex('inline void memCpy4_d061(')
        arrays += s[begin:s.index('extern __m128 DAT_011b1bd0;', begin)]
        w = (src / world).read_text(encoding='latin1')
        assert 'fnv_win32_hk_collection.inl' in w
        arrays += w[w.index('template <typename T>\n__forceinline void hkArrayUtil::constructWithCopy'):
                    w.index('inline Pair::Pair()')]
        (temp / 'system_arrays.inl').write_text(arrays, encoding='latin1')
        assert 'fnv_win32_hk_populate.inl' in (src / data).read_text(encoding='latin1')
        support = native_support(cl, env, temp, src, reflection=False)
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + folder, '/I' + str(src / 'include'), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/hk_system_smoke.cpp'), str(src / contact), str(src / owner), str(src / entry),
                            '/Fe:' + str(exe), *support, '/link', '/OPT:REF', 'advapi32.lib'],
                           cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'physics system lifecycle, clone remapping, contact saving and loading passed')


if __name__ == '__main__':
    main()
