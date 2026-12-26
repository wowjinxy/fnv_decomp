"""Route Win32 dirty-island operations to the shared world and allocator."""

from x64_startup_tasks import replace_region


def port_island(source, path):
    header = '#include "fnv_win32_island.h"\n'
    if path.endswith('/world/util/hkpworldoperationutil.cpp'):
        source = replace_region(source, 'namespace fnv_00cb5420 {', 'struct ObjB;')
        source = replace_region(source, 'namespace fnv_00cb5500 {', 'struct Cb5750_Deferred')
        # The later cleanup routine still imports the legacy resize name.
        source = replace_region(source, 'namespace fnv_00cb5480 {', 'struct Cb4890_ElemArray', '''
namespace fnv_00cb5480 {
extern "C" void __cdecl ResizeAudioStream(void* mem, void* array, int sizeElem);
}
#include "fnv_win32_island.inl"

''')
    elif path.endswith('/world/simulation/hkpsimulation.cpp'):
        source = source.replace('extern "C" void __cdecl hkpWorldOperationUtil_markIslandInactive(hkpWorld*, Island*);', '')
        source = source.replace('hkpWorldOperationUtil_markIslandInactive(island->world, island);',
                                '::hkpWorldOperationUtil_markIslandInactive(island->world, reinterpret_cast<hkpSimulationIsland*>(island));')
    elif path.endswith('/world/simulation/multithreaded/cpu/hkpcpubroadphasejob.cpp'):
        source = source.replace('extern "C" void __cdecl hkpWorldOperationUtil_markIslandInactiveMt(void* device, void* island);', '')
        source = source.replace('hkpWorldOperationUtil_markIslandInactiveMt(tl->device, setup);',
                                '::hkpWorldOperationUtil_markIslandInactiveMt(reinterpret_cast<hkpWorld*>(tl->device), '
                                'reinterpret_cast<hkpSimulationIsland*>(setup));')
    else:
        return source
    return header + source
