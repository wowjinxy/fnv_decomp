"""Win32: execute TES cache creation, lookup, teardown and preload policy."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_particle_cache import WORLD


def run():
    s = source(WORLD)
    code = s[s.index('class TES__ParticleObjectCache\n'):s.index('struct NavMeshHolder\n')]
    code += '\nstatic bool particleModelsPreloaded;\n'
    code += method(s, 'void TES::SetupTemporaryParticleCache()')
    code += '\n' + method(s, 'void TES::CleanupTemporaryParticleCache()')
    check('particle_cache', FIXTURE + code + CASES, ['include/NiPointer.h'])


FIXTURE = r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
static int cloneCount, released[64], releases;
struct NiObject {
    int id, refs;
    NiObject* Clone();
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs > 0); --refs; released[releases++] = id; }
};
struct NiAVObject : NiObject { char data[16]; void* m_pkParent; };
static NiAVObject objects[16];
NiObject* NiObject::Clone() { return &objects[++cloneCount]; }
class TES__ParticleObjectCache;
struct TES {
    char prefix[0xb0];
    TES__ParticleObjectCache* pParticleCacheHead;
    int sentinel;
    void AddTemporaryParticleObjectToCache(NiAVObject*);
    unsigned GetUnusedCachedParticleObject(NiAVObject*, NiPointer<NiAVObject>&);
    void SetupTemporaryParticleCache();
    void CleanupTemporaryParticleCache();
} world{};
struct AutoMemContext {
    AutoMemContext(int id, bool b, const char*, int line) { assert(id == 50 && b && line == 7270); }
};
namespace FnvGame {
struct Path {
    const char* value;
    const char* String() { return value; }
};
Path Value_011ce0c0{"a"}, Value_011cfa28{"b"}, Value_011d12c0{"c"}, Value_011ce1a0{"d"},
     Value_011cfa64{""}, Value_011cf3a4{"f"}, Value_011cf54c{"g"}, Value_011cebb0{"h"};
}
struct Loader {
    int loads, frees;
    NiAVObject* LoadFile(const char* s, int i, bool b, bool c, bool d, bool e) {
        assert(!i && b && !c && !d && !e && !s[1] && *s == "abcdfgh"[loads++]);
        return &objects[0]; // several paths resolve to the same model
    }
    void ReleaseFile(const char* s) {
        assert(!world.pParticleCacheHead && *s == "hcdfgab"[frees++ % 7]);
    }
} loader{}, *g_modelLoader = &loader;
'''

CASES = r'''
int main() {
    world.sentinel = 504;
    for (int i = 0; i < 16; ++i) objects[i].id = i;
    auto* model = &objects[0];
    world.AddTemporaryParticleObjectToCache(nullptr);
    assert(!world.pParticleCacheHead);
    world.SetupTemporaryParticleCache();
    world.SetupTemporaryParticleCache();
    auto* node = world.pParticleCacheHead;
    assert(node && !node->next && loader.loads == 7 && cloneCount == 2);
    assert(model->refs == 2 && objects[1].refs == 1 && objects[2].refs == 1);
    NiPointer<NiAVObject> out(&objects[7]);
    assert(world.GetUnusedCachedParticleObject(&objects[7], out) == 0 && !out.m_pObject);
    assert(objects[7].refs == 0);
    for (int i = 0; i < 3; ++i) {
        assert(world.GetUnusedCachedParticleObject(model, out) == 2 && out.m_pObject == &objects[i]);
        objects[i].m_pkParent = &world;
    }
    assert(world.GetUnusedCachedParticleObject(model, out) == 1 && !out.m_pObject);
    auto* slots = node->slots;
    node->slots = nullptr;
    assert(world.GetUnusedCachedParticleObject(model, out) == 1 && !out.m_pObject);
    node->slots = slots;
    slots[1] = nullptr;
    objects[2].m_pkParent = nullptr;
    assert(world.GetUnusedCachedParticleObject(model, out) == 2 && out.m_pObject == &objects[2]);
    world.AddTemporaryParticleObjectToCache(&objects[6]);
    assert(world.pParticleCacheHead->next == node && cloneCount == 4);
    releases = 0;
    world.CleanupTemporaryParticleCache();
    const int expected[] = {6, 4, 3, 6, 0, 2, 0};
    assert(releases == 7 && !memcmp(expected, released, sizeof expected));
    assert(objects[2].refs == 1 && !world.pParticleCacheHead && loader.frees == 7);
    world.SetupTemporaryParticleCache();
    assert(loader.loads == 7 && !world.pParticleCacheHead);
    world.CleanupTemporaryParticleCache();
    assert(loader.frees == 14 && releases == 7 && world.sentinel == 504);
    out = nullptr;
    for (auto& obj : objects) assert(!obj.refs);
}
'''

if __name__ == '__main__':
    run()
