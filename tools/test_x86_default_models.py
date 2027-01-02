"""Win32 default model holds, blood decal replacement, and script preloads."""

from test_x86_actor_stop import source
from test_x86_pair_map import check


def run():
    script = source('src/fallout_shared/tesscriptfunctions.cpp')
    start = script.index('namespace fnv_005d22d0 {')
    end = script.index('namespace fnv_005d23d0 {', start)
    check('default_models', SETUP + script[start:end] + TEST)


SETUP = r'''
#include <cassert>
#include <cstddef>
#include <cstdio>
#include <cstdarg>
#include <cstring>
#include <string>
#include <vector>
#include "fnv_x64.h"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"

struct Setting {
    const char* value;
    size_t Length() { return strlen(value); }
    const char* String() { return value; }
};
namespace FnvGame {
    Setting Value_011d14c4{"rag"}, Value_011cebb0{""}, Value_011d12c0{"splash"};
    Setting Value_011d0ce4{"rag"}, Value_011cfd40{"hit.dds"};
}
struct AutoMemContext {
    AutoMemContext(int id, bool enter, const char* path, int line) {
        assert(id == 7 && enter && strstr(path, "TES.cpp") && line == 0x1bf0);
    }
};
struct NiSourceTexture {
    int refs = 0, releases = 0;
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs == 1); --refs; ++releases; }
};
struct Model : NiSourceTexture {};
struct TESModel {
    Setting m_kModelFilePath{"spell"};
    int calls = 0;
    virtual const char* GetModelFilePath() { ++calls; return m_kModelFilePath.String(); }
};
Model hit;
NiSourceTexture texture;
std::vector<std::string> requests, releases;
int lookups, images;
bool cached, fail;
struct ModelLoader {
    void QueueModel(const char* path, int priority, void* parent, int lod, bool prepare, bool add, bool face) {
        assert(priority == 5 && !parent && !lod && prepare && !face);
        assert(add == (strcmp(path, "spell") != 0));
        requests.emplace_back(path);
    }
    void ReleaseFile(const char* path) { releases.emplace_back(path); }
    bool FindModel(const char* path, NiPointer<Model>& out) {
        ++lookups;
        assert(!strcmp(path, "spell") && !out.m_pObject);
        if (cached) out = &hit;
        return cached;
    }
} loader, *g_modelLoader = &loader;

int __cdecl BSsprintf(char* dst, int count, const char* format, ...) {
    assert(count == 260 && !strcmp(format, "%s\\%s\\%s"));
    va_list args;
    va_start(args, format);
    int n = vsnprintf(dst, count, format, args);
    va_end(args);
    return n;
}
struct TES {
    unsigned char pad[0xa8];
    NiSourceTexture* BloodDecalPreload1;
    void PreloadDefaultModels();
    void UnloadDefaultModels();
    template<class P> void CreateTextureImage(const char* path, P& out, bool a, bool b) {
        assert(!a && !b && !strcmp(path, "Data\\Textures\\hit.dds"));
        assert(!texture.refs && !BloodDecalPreload1 && !out.m_pObject);
        if (!fail) out = &texture;
        ++images;
    }
};
#include "fnv_win32_default_models.inl"
'''

TEST = r'''
namespace fnv_005d22d0 {
ScriptOwner effect;
bool parse = false, supply = false;
bool __cdecl Script_ParseParameters(int a, int b, int c, int d, int e, int f, int g, ScriptOwner** out) {
    assert(a == 1 && b == 2 && c == 8 && d == 3 && e == 4 && f == 5 && g == 6);
    if (supply) *out = &effect;
    return parse;
}
}
int main() {
    TES tes{};
    tes.PreloadDefaultModels();
    const std::vector<std::string> expected{"rag", "splash", "rag"};
    assert(requests == expected && texture.refs == 1 && !texture.releases && images == 1);
    tes.UnloadDefaultModels();
    assert(releases == expected && !texture.refs && texture.releases == 1);
    tes.PreloadDefaultModels();
    tes.PreloadDefaultModels();
    assert(texture.refs == 1 && texture.releases == 2 && images == 3);
    FnvGame::Value_011cfd40.value = "";
    tes.PreloadDefaultModels();
    assert(images == 3 && texture.refs == 1 && texture.releases == 2);
    FnvGame::Value_011cfd40.value = "hit.dds";
    fail = true;
    tes.PreloadDefaultModels();
    assert(!tes.BloodDecalPreload1 && !texture.refs && texture.releases == 3 && images == 4);
    for (int n = 0; n < 4; ++n) tes.UnloadDefaultModels();
    assert(requests == releases && texture.releases == 3);

    requests.clear();
    using namespace fnv_005d22d0;
    auto call = [] { return Script_PreloadMagicEffect(1, 2, 3, 4, 5, 6, 7, 8); };
    assert(!call());
    parse = true;
    assert(call());
    supply = true;
    effect.model.m_kModelFilePath.value = "";
    assert(call() && requests.empty() && !lookups && !effect.model.calls);
    effect.model.m_kModelFilePath.value = "spell";
    cached = true;
    assert(call() && requests.empty() && lookups == 1 && effect.model.calls == 1);
    assert(!hit.refs && hit.releases == 1);
    cached = false;
    assert(call() && lookups == 2 && effect.model.calls == 3);
    assert(requests.size() == 1 && requests[0] == "spell" && hit.releases == 1);
}
'''


if __name__ == '__main__':
    run()
