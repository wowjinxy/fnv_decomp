"""Win32 PathingPath storage, borrowed entries and station-space indexing."""
from pathlib import Path
import subprocess
import sys
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source


def run(sources):
    station = source('src/fallout_shared/bgstalkingactivator.cpp')
    start = station.index('class ParentSpaceNode\n')
    end = station.index('#ifndef _WIN64', start)
    code = r'''
#include <cassert>
#include <cstring>
#include <new>
#include "NiPoint3.h"
class TESWorldSpace {};
class TESObjectCELL {};
class TESObjectREFR {};
''' + station[start:end] + r'''
#include "fnv_win32_path_clear.inl"
int main()
{
    TESWorldSpace world;
    TESObjectCELL cell;
    TESObjectREFR door;
    for (unsigned cycle = 0; cycle != 3; ++cycle)
    {
        alignas(PathingPath) unsigned char slot[sizeof(PathingPath)];
        std::memset(slot, 0x5c, sizeof(slot));
        auto* path = new (slot) PathingPath;
        auto& spaces = path->Spaces;
        auto& doors = path->Doors;
        assert(!spaces.pBuffer && !spaces.GetSize() && !spaces.SimpleArrayStorage);
        assert(!doors.pBuffer && !doors.iSize && !doors.SimpleArrayStorage);
        for (size_t i = 0x20; i != sizeof(slot); ++i) assert(slot[i] == 0x5c);
        if (!cycle) {
            path->TeleportPath_Clear();
            path->~PathingPath();
            continue;
        }
        spaces.pBuffer = spaces._Allocate(10);
        spaces.SimpleArrayStorage = 10;
        doors.pBuffer = doors._Allocate(10);
        doors.SimpleArrayStorage = 10;
        assert(FnvMemory::Size(spaces.pBuffer) >= 120 && FnvMemory::Size(doors.pBuffer) >= 160);
        assert(!spaces.GetSize());
        for (unsigned i = 0; i != 9; ++i)
        {
            new (spaces.pBuffer + i) ParentSpaceNode{true, &world, &cell};
            ++spaces.iSize;
            assert(spaces.GetSize() == i + 1);
            auto& node = spaces.GetAt(i);
            assert(&node == &spaces.pBuffer[i] && node.m_pReferenceCell == &cell);
            node.m_pContainingWorldspace = (i == 4 ? nullptr : &world);
        }
        new (doors.pBuffer) TeleportLink;
        doors.iSize = 1;
        doors.pBuffer->pPathNodeDoor = &door;
        spaces.pBuffer = spaces._Reallocate(spaces.pBuffer, 21);
        spaces.SimpleArrayStorage = 21;
        doors.pBuffer = doors._Reallocate(doors.pBuffer, 22);
        doors.SimpleArrayStorage = 22;
        assert(spaces.GetSize() == 9 && doors.pBuffer->pPathNodeDoor == &door);
        for (unsigned i = 0; i != 9; ++i)
            assert(spaces.GetAt(i).m_pContainingWorldspace == (i == 4 ? nullptr : &world));
        auto* nodes = spaces.pBuffer;
        auto* links = doors.pBuffer;
        if (cycle == 2) {
            path->Start.x = 17.0f;
            path->End.z = 42.0f;
            path->TeleportPath_Clear();
            assert(!spaces.pBuffer && !spaces.GetSize() && !spaces.SimpleArrayStorage);
            assert(!doors.pBuffer && !doors.iSize && !doors.SimpleArrayStorage);
            assert(!FnvMemory::Size(nodes) && !FnvMemory::Size(links));
            path->TeleportPath_Clear();
            assert(path->Start.x == 17.0f && path->End.z == 42.0f);
            nodes = spaces.pBuffer = spaces._Allocate(1);
            spaces.SimpleArrayStorage = 1;
            links = doors.pBuffer = doors._Allocate(1);
            doors.SimpleArrayStorage = 1;
        }
        path->~PathingPath();
        assert(!FnvMemory::Size(nodes) && !FnvMemory::Size(links));
    }
}
'''
    cl, env = find_msvc('x86')
    native = ROOT / 'tools/x64'
    with TemporaryDirectory(prefix='fnv-station-path-') as tmp:
        cpp = Path(tmp) / 'path.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            image = cpp.with_name(mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            '/Zc:sizedDealloc-', '/I' + str(native), '/I' + str(sources / 'include'),
                            str(cpp), str(native / 'fnv_native_allocator.cpp'), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            finally:
                release_image(image)
            print('Win32', mode, 'station route storage passed')


if __name__ == '__main__':
    run(Path(sys.argv[1]).resolve())
