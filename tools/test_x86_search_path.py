"""Exercise PC search, filename and registered factory bodies on the native heap."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_search_path import SYSTEM


def run():
    main = source('src/fallout/misc/main.cpp')
    factory = source('src/bssystem/bssearchpath_ob1_variant.cpp')
    bs = source('src/bssystem/bssearchpath.cpp')
    base = source(SYSTEM + 'nisearchpath.cpp')
    image = source('src/gamebryo2.2/corelibs/nimain/niimageconverter.cpp')
    check('search_path', '\n'.join([
        '#include "BSSearchPath.h"\n#include "MemoryManager.h"\n#include "fnv_native_allocator.h"',
        '#include "fnv_win32_filename.h"\n#include "fnv_win32_search_path.h"',
        '#include <cassert>\n#include <new>',
        method(source(SYSTEM + 'nipath.cpp'), 'bool NiPath_Standardize(char* pcPath)'),
        method(source(SYSTEM + 'console/nifilename.cpp'), 'FileNameComponents::FileNameComponents('),
        method(source('src/staging/blk_00a40000_o2.cpp'), 'char* __cdecl SafeStrcat('),
        method(source('src/staging/blk_00aa0000_o2.cpp'), 'bool FileNameComponents::BuildFullPath('),
        base[base.index('// @fnv 0x00aa2500'):],
        method(bs, 'bool BSSearchPath::Access_00b013e0('),
        method(bs, 'bool BSSearchPath::ResolveSearchPath('),
        bs[bs.index('BSSearchPath::~BSSearchPath()'):bs.index('// 00B01C20,')],
        factory[factory.index('extern MemoryManager g_memoryManager;'):],
        method(main, 'FnvSearchFactory g_searchPathFactory ='),
        method(main, 'void __cdecl BSSearchPath_InitCallback()\n{'),
        'char* DAT_011f4a78;',
        method(image, 'char* GetPathWithExtension(const char* pcPath)'),
        TEST,
    ]), headers=['include/NiSearchPath.h', 'include/BSSearchPath.h'], native_allocator=True)


TEST = r'''
int main()
{
    alignas(NiSearchPath) unsigned char bytes[sizeof(NiSearchPath)];
    memset(bytes, 0xa5, sizeof bytes);
    auto* constructed = ::new(bytes) NiSearchPath;
    for (unsigned i = 4; i < sizeof bytes; ++i)
        assert(bytes[i] == (i <= 8 || i == 0x10c ? 0 : 0xa5));
    constructed->~NiSearchPath();

    char out[260];
    FileNameComponents parts("D:/art/tree.nif");
    assert(!strcmp(parts.m_acBaseName, "tree") && !strcmp(parts.m_acExtension, ".nif"));
    parts.SetDir("art");
    parts.SetPlatformSubDir("PC");
    strcpy_s(parts.m_acExtension, "dds");
    constexpr char expected[] = "D:art\\PC\\tree.dds";
    strcpy_s(out, "unchanged");
    assert(!parts.BuildFullPath(nullptr, 260));
    assert(!parts.BuildFullPath(out, sizeof expected - 1) && !strcmp(out, "unchanged"));
    assert(parts.BuildFullPath(out, sizeof expected) && !strcmp(out, expected));

    NiSearchPath base;
    base.SetPath("C:art//mesh.nif");
    strcpy_s(base.m_acReferencePath, "Data");
    assert(base.ResolveSearchPath(out, 260) && !strcmp(out, "C:art\\mesh.nif"));
    assert(base.ResolveSearchPath(out, 260) && !strcmp(out, "mesh.nif"));
    assert(base.ResolveSearchPath(out, 260) && !strcmp(out, "Data\\art\\mesh.nif"));
    assert(base.ResolveSearchPath(out, 260) && !strcmp(out, "Data\\mesh.nif"));
    assert(!base.ResolveSearchPath(out, 260) && base.m_uiNextPath == 4);
    strcpy_s(DAT_011f6120, "fallback");
    assert(base.ResolveSearchPath(out, 260) && !strcmp(out, "fallback\\mesh.nif"));
    assert(!base.ResolveSearchPath(out, 260) && base.m_uiNextPath == 5);

    assert(!g_searchPathFactory);
    BSSearchPath_InitCallback();
    assert(g_searchPathFactory == BSSearchPath_GetBSSearchPath);
    for (int round = 0; round < 3; ++round) {
        auto* p = g_searchPathFactory();
        assert(p && FnvMemory::Size(p) >= 0x210 && p->m_uiNextPath == 0);
        p->SetPath("//host///data/a.dds");
        assert(p->ResolveSearchPath(out, 260) && !strcmp(out, "\\\\host\\data\\a.dds"));
        assert(!p->ResolveSearchPath(out, 260));
        p->Reset_00aa2500();
        p->SetPath(nullptr);
        assert(p->ResolveSearchPath(out, 260) && !*out);
        delete p;
    }
    NiSearchPath_SetSearchPathCreateCallback(nullptr);
    assert(!g_searchPathFactory);
    char pc[] = "PC";
    DAT_011f4a78 = pc;
    char* path = GetPathWithExtension("art\\tree.dds");
    assert(!strcmp(path, "art\\PC\\tree.dds"));
    _NiFree_00aa10f0(path);
    DAT_011f4a78 = nullptr;
    path = GetPathWithExtension("art\\tree.dds");
    assert(!strcmp(path, "art\\tree.dds"));
    _NiFree_00aa10f0(path);
}
'''


if __name__ == '__main__':
    run()
