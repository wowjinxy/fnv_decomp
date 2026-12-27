"""Isolated Win32 checks of the real 00464F30 identities and nav key paths."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from x64_sources import port_source


def method(path, signature):
    s = port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')
    start = s.index(signature + '\n{')
    return s[start:s.index('\n}', start) + 2]


def run():
    cl, env = find_msvc('x86')
    provider = 'src/staging/blk_00460000_od.cpp'
    nav = 'src/fallout_shared/pathfinding/navmeshinfomap.cpp'
    base = 'src/gamebryo2.2/corelibs/nimain/nitmapbase.inl'
    definitions = '\n'.join((
        method(provider, 'const char* __cdecl PrepareScriptMessage(const char* text, bool)'),
        method(provider, 'unsigned int __cdecl NavCellKey(unsigned int key)'),
        method(base, 'unsigned int GetKeyForNavMeshInfo(NavMeshInfo* apNavMeshInfo)'),
        method(nav, 'unsigned int NavMeshInfoMap::FindNavMeshInfoForInteriorCell(TESObjectCELL* cell)'),
        method(nav, 'void* NavMeshInfoMap::FindNavMeshInfoForCellKey(TESWorldSpace* apWorldSpace, int aiCellKey)'),
    ))
    with TemporaryDirectory(prefix='fnv-identity-') as tmp:
        cpp = Path(tmp) / 'keys.cpp'
        cpp.write_text(r'''
#include "fnv_x86_identity.h"
#include <cassert>
#include <cstddef>
struct TESObjectCELL {};
struct TESForm { unsigned id; unsigned GetFormID() const { return id; } };
struct TESWorldSpace : TESForm {};
struct NavMeshInfo {
    TESObjectCELL* interior;
    unsigned padding[2];
    int iCellKey;
    TESObjectCELL* GetInteriorCell() const { return interior; }
};
static_assert(offsetof(NavMeshInfo, iCellKey) == 12);
// Isolate the two lookup levels; neither the key nor the result is text.
struct DummyPointerMap {
    unsigned key, value;
    bool GetAt(unsigned k, unsigned& v) const {
        if (k != key) return false;
        v = value;
        return true;
    }
};
struct NavMeshInfoMap {
    DummyPointerMap m_kNavMeshInfoArraysByWorldspace;
    unsigned FindNavMeshInfoForInteriorCell(TESObjectCELL*);
    void* FindNavMeshInfoForCellKey(TESWorldSpace*, int);
};
''' + definitions + r'''
int main() {
    char text[] = "100% unchanged";
    for (int flag = 0; flag <= 1; ++flag) {
        assert(PrepareScriptMessage(text, flag != 0) == text);
        assert(PrepareScriptMessage(nullptr, flag != 0) == nullptr);
        assert(PrepareScriptMessage(text + 2, flag != 0) == text + 2);
    }
    TESObjectCELL cell, other;
    NavMeshInfo info{&cell, {}, -65534};
    const unsigned cellKey = reinterpret_cast<unsigned>(&cell);
    assert(GetKeyForNavMeshInfo(&info) == cellKey);
    DummyPointerMap inner{cellKey, 0xf1234567u};
    NavMeshInfoMap map{{0, reinterpret_cast<unsigned>(&inner)}};
    assert(map.FindNavMeshInfoForInteriorCell(&cell) == inner.value);
    assert(!map.FindNavMeshInfoForInteriorCell(&other));
    info.interior = nullptr;
    assert(GetKeyForNavMeshInfo(&info) == 0xffff0002u);
    TESWorldSpace world{{123}};
    assert(!map.FindNavMeshInfoForCellKey(&world, info.iCellKey));
    map.m_kNavMeshInfoArraysByWorldspace.key = world.id;
    assert(!map.FindNavMeshInfoForInteriorCell(&cell));
    inner.key = GetKeyForNavMeshInfo(&info);
    inner.value = reinterpret_cast<unsigned>(&info);
    assert(map.FindNavMeshInfoForCellKey(&world, info.iCellKey) == &info);
    assert(!map.FindNavMeshInfoForCellKey(&world, 2));
    assert(NavCellKey(0) == 0 && NavCellKey(0xffffffffu) == 0xffffffffu);
}
''', encoding='latin1')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'), str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 identity test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: borrowed text, interior and grid key lookups passed')


if __name__ == '__main__':
    run()
