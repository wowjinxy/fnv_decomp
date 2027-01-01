#pragma once
#include <cstddef>
#include "NiTPointerMap.h"
#include "fnv_win32_precache_calls.h"

class NiGeometryData;
class NiSkinInstance;
class NiGeometryBufferData;

namespace FnvPrecache {
// E72980 / E72AA0 prepend one 0x24-byte record per stream. The geometry,
// skin, partition, declaration and packet all belong to other owners.
struct Entry {
    NiGeometryData* data;
    NiSkinInstance* skin;
    void* partition;
    void* declaration;
    unsigned reserved10, reserved14;
    NiGeometryBufferData* packet;
    unsigned stream;
    Entry* next;
};
static_assert(sizeof(Entry) == 0x24 && offsetof(Entry, data) == 0);
static_assert(offsetof(Entry, skin) == 4 && offsetof(Entry, partition) == 8);
static_assert(offsetof(Entry, declaration) == 0xc && offsetof(Entry, packet) == 0x18);
static_assert(offsetof(Entry, stream) == 0x1c && offsetof(Entry, next) == 0x20);

// The key is the raw Win32 block address, including the null-block case.
using Map = NiTPointerMap<unsigned, Entry*>;
static_assert(sizeof(Map) == 0x10 && offsetof(Map, m_uiHashSize) == 4);
static_assert(offsetof(Map, m_ppkHashTable) == 8 && offsetof(Map, m_kItemCount) == 0xc);
static_assert(sizeof(Map::EntryType) == 12 && offsetof(Map::EntryType, m_key) == 4 &&
              offsetof(Map::EntryType, m_val) == 8);

void Dispose(Entry*);
void Enqueue(Map&, unsigned key, const Entry&);
void Prepare(NiDX9Renderer*, Entry&);
void Purge(Map&);
}

// The console unit also defines a generic map constructor. Declare this
// specialization here so only the renderer owns its bucket initialization.
using PrecacheMapBase = NiTMapBase<NiTPointerAllocator<unsigned>, unsigned, FnvPrecache::Entry*>;
template<> PrecacheMapBase::NiTMapBase(unsigned);
