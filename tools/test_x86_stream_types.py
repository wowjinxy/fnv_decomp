"""Exercise the production NiStream old-version type walk, not a NIF loader."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_rtti_owners import MAIN


def run():
    text = source(MAIN + 'nistream.cpp')
    decl = text[text.index('struct Item\n'):text.index('// Iterates the Item array')]
    walk = method(text, 'void __thiscall Receiver::NiStream_SetSelectiveUpdateFlagsForOldVersions()')
    check('stream_types', '\n'.join([r'''
#include "fnv_native_nirtti.inl"
#include <cassert>
#include <cstddef>
namespace FnvStartup { const NiRTTI NiAVObjectRTTI("NiAVObject", nullptr); }
''', decl, walk, r'''
static_assert(sizeof(NiRTTI)==8 && offsetof(NiRTTI,m_pkBaseRTTI)==4);
static_assert(offsetof(Receiver,unk0d8)==0xd8 && offsetof(Receiver,unk1f0)==0x1f0);
static_assert(offsetof(Receiver,count)==0x1f8 && offsetof(Item,unk18)==0x18);
static Item* hits[2];
static int hitCount;
void Receiver::NiStream_SetSelectiveUpdateFlagsTTTFRecursive(Item* item) {
    assert(hitCount<2);
    hits[hitCount++]=item;
}
void* Item::First() { assert(false); return nullptr; }
void* Item::Second() { assert(false); return nullptr; }
const NiRTTI* Item::Query() { return nullptr; }
struct Sample : Item {
    const NiRTTI* type;
    Sample(const NiRTTI* t, int state=0) : Item{}, type(t) { unk18=state; }
    const NiRTTI* Query() override { return type; }
};
int main() {
    auto* av = &FnvStartup::NiAVObjectRTTI;
    NiRTTI node("NiNode",av), child("BSFadeNode",&node), other("NiAVObject",nullptr);
    Sample direct(av), derived(&child), sameName(&other), ignored(av,1), empty(nullptr);
    Item* list[] = {nullptr,&direct,&ignored,&empty,&sameName,&derived};
    Receiver stream{};
    stream.unk1f0=list;
    stream.count=6;
    stream.unk0d8=0x0401000c;
    stream.NiStream_SetSelectiveUpdateFlagsForOldVersions();
    assert(hitCount==0);
    --stream.unk0d8;
    stream.NiStream_SetSelectiveUpdateFlagsForOldVersions();
    assert(hitCount==2 && hits[0]==&direct && hits[1]==&derived);
}
''']))


if __name__ == '__main__':
    run()
