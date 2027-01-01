#include "fnv_win32_precache.h"
#include "fnv_win32_geometry_maps.inl"
#include "NiMemObject.h"

// E754BC..E754EF: raw buckets (37 on construction), pooled map nodes.
// Emit the common operations here for producers in other translation units.
template<> PrecacheMapBase::NiTMapBase(unsigned n) { initializeGeometryMap(*this, n); }
template bool PrecacheMapBase::GetAt(unsigned, FnvPrecache::Entry*&) const;
template void PrecacheMapBase::SetAt(unsigned, FnvPrecache::Entry*);
template bool PrecacheMapBase::RemoveAt(unsigned);
template void PrecacheMapBase::RemoveAll();
template void* PrecacheMapBase::GetFirstPos() const;
template void PrecacheMapBase::GetNext(void*&, unsigned&, FnvPrecache::Entry*&) const;

namespace FnvPrecache {
void Enqueue(Map& map, unsigned key, const Entry& value)
{
    auto* item = ::new (NiMemObject::operator new(sizeof(Entry))) Entry(value);
    item->next = nullptr;
    map.GetAt(key, item->next);
    map.SetAt(key, item);
}

void Dispose(Entry* entry)
{
    // AA13E0 / AA1460. These records do not come from the map node pool.
    entry->~Entry();
    NiMemObject::operator delete(entry, sizeof(Entry));
}

// E75BCA..E75C8B: discard unprocessed work, without performing uploads
// or modifying owner flags. GetNext saves the next position before erasure.
void Purge(Map& map)
{
    for (void* pos = map.GetFirstPos(); pos;) {
        unsigned key;
        Entry* entry;
        map.GetNext(pos, key, entry);
        while (entry) {
            Entry* next = entry->next;
            if (next)
                map.SetAt(key, next);
            else
                map.RemoveAt(key);
            Dispose(entry);
            entry = next;
        }
    }
}
}
