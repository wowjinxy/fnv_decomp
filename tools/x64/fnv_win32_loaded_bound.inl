// LoadedAreaBound.obj: Win32 lifetime, independent of the update/warp code.
#include "fnv_startup_world.h"
#include "fnv_native_allocator.h"
#include <cstring>

using BoundItem = NiTMapItem<bhkRigidBody*, unsigned short>;
using BoundBase = NiTMapBase<DFALL<BoundItem>, bhkRigidBody*, unsigned short>;
using BoundMap = NiTMap<bhkRigidBody*, unsigned short>;
static_assert(sizeof(BoundItem) == 12 && offsetof(BoundItem, m_val) == 8);

// 00629ba0 / 00629eb0: raw Ni storage for the heads; not an array of owned bodies.
template<> BoundBase::NiTMapBase(unsigned n)
    : m_uiHashSize(n), m_ppkHashTable(nullptr), m_kItemCount{}
{
    const unsigned bytes = n * sizeof(BoundItem*);
    m_ppkHashTable = static_cast<BoundItem**>(_NiMalloc_00aa1070(bytes));
    std::memset(m_ppkHashTable, 0, bytes);
}
template<> unsigned BoundBase::KeyToHashIndex(bhkRigidBody* key) const
{
    return reinterpret_cast<size_t>(key) % m_uiHashSize;
}
template<> bool BoundBase::IsKeysEqual(bhkRigidBody* a, bhkRigidBody* b) const { return a == b; }
template<> void BoundBase::SetValue(BoundItem* item, bhkRigidBody* key, unsigned short count)
{
    item->m_key = key;
    item->m_val = count;
}
template<> void BoundBase::ClearValue(BoundItem*) {} // 004534f0: keys are borrowed.

// 00438af0 unlinks each node before calling the two virtual hooks.
template<> void BoundBase::RemoveAll()
{
    for (unsigned i = 0; i < m_uiHashSize; ++i)
    {
        auto*& head = m_ppkHashTable[i];
        while (head)
        {
            auto* item = head;
            head = item->m_pkNext;
            ClearValue(item);
            DeleteItem(item);
        }
    }
    m_kItemCount.m_uiCount = 0;
}
template<> BoundBase::~NiTMapBase()
{
    RemoveAll();
    _NiFree_00aa10f0(m_ppkHashTable);
}
template<> BoundMap::NiTMap(unsigned n) : BoundBase(n) {}
template<> BoundMap::~NiTMap() { RemoveAll(); }
template<> BoundItem* BoundMap::NewItem() { return new BoundItem; }
template<> void BoundMap::DeleteItem(BoundItem* item)
{
    item->m_val = 0;
    delete item;
}

// @fnv 0x00626fd0
LoadedAreaBound::LoadedAreaBound(float offset, float depth, float height, float damping)
    : layers{}, cell(nullptr), bodies(37), boundOffset(offset), boundDepth(depth),
      sideWallHeightOffset(height), velocityDampen(damping)
{}

// @fnv 0x006270f0
LoadedAreaBound::~LoadedAreaBound()
{
    // Release in ascending order, with the cell still visible to callbacks.
    for (auto& layer : layers)
        layer = nullptr;
    bodies.RemoveAll();
}

// @fnv 0x00628da0
void LoadedAreaBound::Clear()
{
    cell = nullptr;
    for (auto& layer : layers)
        layer = nullptr;
    bodies.RemoveAll();
}

LoadedAreaBound* FnvStartup::CreateLoadedAreaBound(float offset, float depth, float height, float damping)
{
    return new LoadedAreaBound(offset, depth, height, damping); // 0045033f: NiMemObject
}
