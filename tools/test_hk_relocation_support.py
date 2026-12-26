"""Generated relocation routines and native allocator used by both Win32 tests."""
from link_x64 import compile_allocator, compile_global_new, compile_support
from test_aabb_index import function
from x64_hk_relocations import RELOCATION
from x64_hk_string_map import MAP, FIRST


def relocations(sources, binary):
    assert '#include "fnv_win32_hk_string_map.inl"' in (sources / MAP).read_text(encoding='latin1')
    assert '#include "fnv_win32_hk_relocation.inl"' in (sources / RELOCATION).read_text(encoding='latin1')
    code = '#include <fnv_win32_hk_string_map.inl>\n'
    code += function((sources / FIRST).read_text(encoding='latin1'), '// @fnv 0x00d87410')
    code += '#include <fnv_win32_hk_relocation.inl>\n'
    return code + function(binary, '// @fnv 0x00dbd870')


def native_support(cl, env, work, sources, *, reflection, diagnostics=False):
    support = [compile_allocator(cl, env, work, sources), compile_global_new(cl, env, work, sources),
               compile_support(cl, env, work, 'fnv_native_oei_io', (sources / 'include',),
                               cxx=True, options=('/std:c++17', '/Zc:sizedDealloc-'))]
    for part in ('memory', 'monitor', 'ref', 'services', 'compat', 'registry'):
        support.append(compile_support(cl, env, work, 'fnv_native_havok_' + part,
                                       (sources / 'include',), cxx=True,
                                       defines=() if (part == 'ref' and reflection) or (part == 'services' and diagnostics)
                                       else ('FNV_HAVOK_SMOKE',),
                                       options=('/std:c++17', '/Zc:sizedDealloc-', '/wd4100', '/O2', '/Gy')))
    return support
