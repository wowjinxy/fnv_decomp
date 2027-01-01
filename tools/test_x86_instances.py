"""Win32 BD9120 / BD9150: dynamic stage count, allocation and ownership."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_instances import DX9, SHADER, STAGE_READS


def run():
    batch = source(SHADER + 'bsbatchrenderer.cpp')
    accumulator = source(SHADER + 'bsshaderaccumulator.cpp')
    assert '#include "fnv_win32_instance_rendering.inl"' in batch
    for path, (_, count) in STAGE_READS.items():
        text = source(path)
        assert 'DAT_011bf558' not in text and text.count('::BSStageState::maxBlendStages') == count
    setter = method(source(DX9 + 'nid3dpass.cpp'), 'void __cdecl NiD3DPass_SetMaxTextureBlendStages(')
    start = batch.index('    if (pInstanceRenderer)\n')
    drop_batch = batch[start:batch.index('    for (unsigned int i = 0; i < 13;', start)]
    assert '#include "fnv_win32_accumulator_lifetime.inl"' in accumulator
    lifetime = (ROOT / 'tools/x64/fnv_win32_accumulator_lifetime.inl').read_text()
    start = lifetime.index('    delete pInstanceRenderer;')
    drop_accum = lifetime[start:lifetime.index('    delete pBatchRenderer[0];', start)]
    check('instance_rendering', '\n'.join([
        SETUP, setter, 'void Batch::Drop() {', drop_batch, '}',
        'void Accumulator::Drop() {', drop_accum, '}', TEST
    ]), ('include/MemoryManager.h',))


SETUP = r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include "fnv_win32_instance_rendering.h"
namespace BSStageState { extern unsigned maxBlendStages; }
#include "fnv_win32_instance_rendering.inl"
MemoryManager g_memoryManager;
MemoryManager::ThreadScrapHeapMap::~ThreadScrapHeapMap() = default;
MemoryManager::~MemoryManager() = default;
alignas(16) unsigned char slots[2][64];
static unsigned sizes[2], allocations, frees;
static int failure = -1;
static void* allocated[2];
void* MemoryManager::Allocate(unsigned bytes) {
    assert(this == &g_memoryManager && allocations < 2);
    const auto i = allocations++;
    sizes[i] = bytes;
    return allocated[i] = (i == failure || bytes > sizeof(slots[0])) ? nullptr : slots[i];
}
void MemoryManager::Deallocate(void* p) {
    assert(this == &g_memoryManager && frees < 2);
    assert(p == allocated[1 - frees]);
    ++frees;
}
struct Batch { BSInstanceRendering* pInstanceRenderer; void Drop(); };
struct Accumulator { BSInstanceRendering* pInstanceRenderer; void Drop(); };
'''


TEST = r'''
int main() {
    assert(BSStageState::maxBlendStages == 2);
    const unsigned counts[] = {2, 0, 1, 9, 0x3fffffffu, 0x40000000u, ~0u};
    for (auto n : counts) {
        NiD3DPass_SetMaxTextureBlendStages(int(n));
        for (failure = -1; failure < 2; ++failure) {
            for (int path = 0; path != 2; ++path) {
                allocations = frees = 0;
                std::memset(slots, 0xa5, sizeof(slots));
                auto* instance = new BSInstanceRendering;
                assert(sizes[0] == 4 && (instance == nullptr) == (failure == 0));
                assert(allocations == (instance ? 2u : 1u));
                if (instance) {
                    assert(sizes[1] == (n > 0x3fffffffu ? ~0u : n * 4));
                    void* inner;
                    std::memcpy(&inner, instance, sizeof(inner));
                    assert(inner == allocated[1]);
                    for (auto b : slots[1]) assert(b == 0xa5);
                }
                if (path == 0) {
                    Accumulator a{instance};
                    a.Drop(); a.Drop();
                    assert(!a.pInstanceRenderer);
                } else {
                    Batch b{instance};
                    b.Drop(); b.Drop();
                    assert(!b.pInstanceRenderer);
                }
                assert(frees == (instance ? 2u : 0u));
            }
        }
    }
}
'''


if __name__ == '__main__':
    run()
