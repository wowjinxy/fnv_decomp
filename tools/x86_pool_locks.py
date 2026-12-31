"""Expose only the verified Win32 synchronization imports and pool guards."""
from x86_doors import block, edit

POOLS = 'src/staging/blk_00aa0000_od.cpp'
STREAMS = 'src/staging/blk_009e0000_o2.cpp'
LOADING = 'src/fallout/interface/menus/loadingmenu.cpp'
FACTORY = 'src/gamebryo2.2/corelibs/niconsolerenderer/nid3dshaderfactory.cpp'
PARTICLES = 'src/gamebryo2.2/corelibs/niparticle/nipsysupdatetask.cpp'
WORLD = 'src/havok/physics/dynamics/world/hkpworld.cpp'


def pool_locks(text, path):
    if path not in (POOLS, STREAMS, LOADING, FACTORY, PARTICLES, WORLD):
        return text

    header = '#include "fnv_win32_sync.h"\n'
    if path == POOLS:
        header = '#include "fnv_win32_pool_locks.inl"\n'
        text = block(text, 'extern int DAT_011f6bec;\n', 'struct FUN_00aa7300_Obj', '')
        for name in ('DAT_00fdf05c', 'DAT_00fdf100'):
            text = edit(text, "#ifdef __clang__   // clang: one name, one language linkage; this declaration takes the earlier one's\n"
                        f'extern "C++" void(__stdcall* {name})(void*);\n#else\n'
                        f'extern "C" void(__stdcall* {name})(void*);\n#endif\n', '')
        text = edit(text, 'extern unsigned int DAT_011f6bd0;\nextern _RTL_CRITICAL_SECTION DAT_011f6bb8;\n', '')
        text = edit(text, 'void __cdecl FUN_00fdb2a0();\nint FUN_00ec658f(void(__cdecl* fn)());\n', '')
        text = edit(text, 'InitializeCriticalSection(&DAT_011f6bb8)', 'FnvSync::InitializeCriticalSection(&DAT_011f6bb8)')
        for address, var, uses in (('bb8', 'pageLock', 3), ('bd0', 'pageFlags', 2),
                                   ('bd4', 'checkLock', 3), ('bec', 'checkFlags', 3)):
            text = edit(text, 'DAT_011f6' + address, 'FnvPoolLocks::' + var, uses)
        for offset, name in (('a0', 'Page'), ('b0', 'Check')):
            text = edit(text, f'FUN_00ec658f(FUN_00fdb2{offset})', f'std::atexit(FnvPoolLocks::Release{name}Lock)')

    if path in (FACTORY, STREAMS):
        checks = ('static_assert(offsetof(NiD3DShaderFactory, m_kShaderMapLock) == 0x80);\n'
                  'static_assert(sizeof(NiD3DShaderFactory) == 0x100);' if path == FACTORY else
                  'static_assert(offsetof(S9fcc60_Alloc, m_CritSec) == 0x10);\n'
                  'static_assert(offsetof(S9fcc60_Alloc, m_lFree) == 0x28);\n'
                  'static_assert(offsetof(S9fcc60_Alloc, unk30) == 0x30);')
        header += '#include <cstddef>\n'
        text = edit(text, 'extern void(__stdcall* DAT_00fdf054)(void*);', checks)
    if path in (POOLS, STREAMS, FACTORY):
        text = edit(text, 'DAT_00fdf054(', 'FnvSync::InitializeCriticalSection(')
    if path in (LOADING, STREAMS):
        qualifier = 'const char*' if path == LOADING else 'char const*'
        text = edit(text, f'extern void*(__stdcall* DAT_00fdf0b4)(void*, long, long, {qualifier});\n', '')
        text = edit(text, 'DAT_00fdf0b4(', 'FnvSync::CreateSemaphoreA(')
    if path == WORLD:
        text = edit(text, 'extern void (__stdcall *DAT_00fdf05c)(void*);\n'
                    'extern void (__stdcall *DAT_00fdf100)(void*);\n', '')
    for name, function, count in (('DAT_00fdf05c', 'EnterCriticalSection', 3),
                                  ('DAT_00fdf100', 'LeaveCriticalSection', 4)):
        if path in (PARTICLES, STREAMS):
            param = 'void*' if path == PARTICLES else 'int*'
            text = edit(text, f'extern void(__stdcall* {name})({param});\n', '')
        if path in (PARTICLES, WORLD, STREAMS, POOLS):
            uses = count if path == STREAMS else 2 if path == POOLS else 1
            text = edit(text, name + '(', 'FnvSync::' + function + '(', uses)
    return header + text
