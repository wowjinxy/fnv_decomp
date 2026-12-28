"""Exercise Win32 ragdoll ownership through the actual extra-data vtable."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_ragdoll import CTOR, DATA, OBJECT, CLEAN, EXTRA


def run():
    data = source(DATA)
    extra = source(OBJECT)
    base = source('tools/x64/fnv_native_tes_extra_list.inl')
    points = source('src/gamebryo2.2/corelibs/nimain/nipoint3.cpp')
    check('ragdoll', '\n'.join((
        r'''
#include <cassert>
#include <cstring>
#include <cstdlib>
#include <new>
#include "fnv_win32_ragdoll_data.h"
#include "ExtraRagDollData.h"

static int allocs, frees;
static size_t last;
void* operator new[](size_t size) {
    void* p = malloc(size ? size : 1);
    if (!p) throw std::bad_alloc();
    ++allocs;
    last = size;
    return p;
}
void operator delete[](void* p) noexcept {
    if (p) ++frees;
    free(p);
}
void operator delete[](void* p, size_t) noexcept { operator delete[](p); }
''',
        next(l for l in points.splitlines() if l.startswith('const NiPoint3 NiPoint3::ZERO')),
        base[base.index('BSExtraData::BSExtraData('):base.index('void* BaseExtraList::vf00(')],
        definition(source(CTOR), 'RagDollData::RagDollData()'),
        definition(source(CLEAN), 'RagDollData::~RagDollData()'),
        definition(data, 'static bool RotationDiffers('),
        definition(data, 'void RagDollData::Copy('),
        definition(data, 'bool RagDollData::Compare('),
        definition(extra, 'ExtraRagDollData::ExtraRagDollData()'),
        definition(extra, 'ExtraRagDollData::~ExtraRagDollData()'),
        definition(extra, 'bool ExtraRagDollData::Compare('),
        r'''
__declspec(noinline) bool different(BSExtraData* a, BSExtraData* b) {
    return a->Compare(b);
}
int main() {
    unsigned char raw[sizeof(RagDollData)];
    memset(raw, 0x75, sizeof raw);
    auto* empty = new(raw) RagDollData;
    assert(!empty->count && !empty->bones && !empty->rotation.z);
    assert(raw[1] == 0x75 && raw[2] == 0x75 && raw[3] == 0x75);
    empty->~RagDollData();

    auto* a = new ExtraRagDollData;
    auto* b = new ExtraRagDollData;
    BSExtraData wrong(0x14);
    assert(a->cEtype == 0x14 && !a->m_pRagDollData);
    assert(different(a, nullptr) && different(a, &wrong) && !different(a, b));
    auto* src = a->m_pRagDollData = new RagDollData;
    assert(different(a, b) && different(b, a));
    auto* dst = b->m_pRagDollData = new RagDollData;
    assert(!different(a, b));
    src->rotation.y = 2;
    assert(different(a, b));
    src->count = 2;
    src->bones = new TransformEntry[2];
    memset(src->bones, 0, 56);
    src->bones[1].rotate.z = 17;
    dst->Copy(src);
    assert(last == 56 && !different(a, b) && dst->bones != src->bones);
    assert(dst->rotation.y == 2 && dst->bones[1].rotate.z == 17);
    dst->bones[1].id = 3;
    assert(different(a, b));
    dst->Copy(nullptr);
    assert(dst->bones[1].id == 3 && !frees);
    dst->Copy(src);
    assert(!different(a, b) && frees == 1);
    delete static_cast<BSExtraData*>(a);
    assert(frees == 2 && dst->bones[1].rotate.z == 17);
    delete static_cast<BSExtraData*>(b);
    assert(allocs == 3 && frees == allocs);
}
''')), [EXTRA])


if __name__ == '__main__':
    run()
