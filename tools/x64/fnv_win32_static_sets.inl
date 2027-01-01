// E94AB0 / E94890: 37 raw buckets; entries belong to the Gamebryo
// pointer pool. Purge owns the values, not the map policy.
#include "NiTMapStorage.inl"

#include "fnv_win32_geometry_maps.inl"
template<> GeometryMapBase::NiTMapBase(unsigned n) { initializeGeometryMap(*this, n); }

NiStaticGeometryGroup::NiStaticGeometryGroup() : m_kSets(37) {}
NiStaticGeometryGroup::~NiStaticGeometryGroup() { Purge(); }

// E946B0: unlink each entry before releasing its set and COM references.
void NiStaticGeometryGroup::Purge()
{
    for (unsigned i = 0; i < m_kSets.m_uiHashSize; ++i) {
        while (auto* node = m_kSets.m_ppkHashTable[i]) {
            auto* set = node->m_val;
            m_kSets.RemoveAt(node->m_key);
            delete set;
        }
    }
}
