#include <d3d9.h>
#include "fnv_win32_geometry_maps.inl"
#include "fnv_win32_vb_arrays.inl"

using DynamicSets = NiTMapBase<NiTPointerAllocator<unsigned>, unsigned, NiVBDynamicSet*>;
using DynamicChips = NiTMapBase<NiTPointerAllocator<unsigned>, unsigned, NiVBChip*>;
template<> DynamicSets::NiTMapBase(unsigned n) { initializeGeometryMap(*this, n); }
template<> DynamicChips::NiTMapBase(unsigned n) { initializeGeometryMap(*this, n); }

class NiVBDynamicSet : public NiMemObject
{
public:
    unsigned index = 0;
    unsigned fvf;
    unsigned capacity = 2048;
    IDirect3DDevice9* device;
    IDirect3DVertexBuffer9* vb = nullptr;
    unsigned cursor = 0;

    // E95230: both E95550 call sites use size 0x800 and index zero.
    NiVBDynamicSet(IDirect3DDevice9* owner, unsigned format) : fvf(format), device(owner)
    {
        if (device)
            device->AddRef();
    }
    ~NiVBDynamicSet()
    {
        if (vb)
            vb->Release();
        if (device)
            device->Release();
    }

    // E987C0. Unaligned growth leaves an additional 16 bytes of headroom.
    unsigned Reserve(unsigned bytes, bool multi, bool software)
    {
        if (bytes > capacity) {
            if (vb)
                vb->Release();
            vb = nullptr;
            capacity = (bytes & 15) ? (bytes & ~15u) + 32 : bytes;
        }
        if (!vb && SUCCEEDED(device->CreateVertexBuffer(capacity, software ? 0x218 : 0x208, fvf,
                                                       D3DPOOL_DEFAULT, &vb, nullptr)))
            cursor = 0;
        unsigned offset = !multi && capacity - cursor >= bytes ? cursor : 0;
        cursor = offset + bytes;
        return offset;
    }
};
static_assert(sizeof(NiVBDynamicSet) == 0x18 && offsetof(NiVBDynamicSet, vb) == 0x10);

namespace {
NiDynamicGeometryGroup* dynamicGroup; // 0126FA38

template<class T>
void growSlots(NiTPrimitiveArray<T*>& array, unsigned count)
{
    auto* old = array.m_pBase;
    array.m_usMaxSize = static_cast<unsigned short>(count);
    array.m_pBase = NiTMallocInterface<T*>::Allocate(array.m_usMaxSize);
    for (unsigned i = 0; i < array.m_usSize; ++i)
        array.m_pBase[i] = old[i];
    NiTMallocInterface<T*>::Deallocate(old);
}

template<class T>
void deleteEntries(NiTPointerMap<unsigned, T*>& map)
{
    for (unsigned i = 0; i < map.m_uiHashSize; ++i) {
        while (auto* node = map.m_ppkHashTable[i]) {
            T* value = node->m_val;
            map.RemoveAt(node->m_key);
            if constexpr (std::is_same_v<T, NiVBChip>)
                value->m_pkVB = nullptr;
            delete value;
        }
    }
}
}

NiDynamicGeometryGroup* NiDynamicGeometryGroup::Create()
{
    if (!dynamicGroup)
        dynamicGroup = new NiDynamicGeometryGroup;
    return dynamicGroup;
}

NiDynamicGeometryGroup::NiDynamicGeometryGroup() : m_kSets(37), m_kChips(37), m_uiNextIndex(0) {}

// E95550: multi-stream sets rotate by capacity, not by requested stream.
NiVBChip* NiDynamicGeometryGroup::CreateChip(NiGeometryBufferData* data, unsigned stream)
{
    const unsigned count = data->m_uiRegisterStreamCount;
    const unsigned stride = stream < count ? data->m_puiVertexStrides[stream] : 0;
    const unsigned bytes = data->m_uiVertexDataSize * stride;
    const unsigned format = data->m_uiGroupIndex;
    const unsigned key = format ? format : stride | 0x80000000u;
    const bool multi = count > 1;
    NiVBDynamicSet* set = nullptr;
    if (multi) {
        if (m_kMultiStreamSets.m_usMaxSize < count) {
            growSlots(m_kMultiStreamSets, count);
            growSlots(m_kMultiStreamChips, count);
        }
        if (m_uiNextIndex >= m_kMultiStreamSets.m_usMaxSize)
            m_uiNextIndex = 0;
        set = m_kMultiStreamSets.m_pBase[m_uiNextIndex];
        if (!set) {
            set = new NiVBDynamicSet(m_pkD3DDevice, 0);
            m_kMultiStreamSets.SetAt(m_uiNextIndex, set);
        }
    } else if (!m_kSets.GetAt(key, set) || !set) {
        set = new NiVBDynamicSet(m_pkD3DDevice, format);
        m_kSets.SetAt(key, set);
    }
    const unsigned offset = set->Reserve(bytes, multi, data->m_bIsInitialized);
    NiVBChip* chip = nullptr;
    if (multi)
        chip = m_kMultiStreamChips.m_pBase[m_uiNextIndex];
    else
        m_kChips.GetAt(key, chip);
    if (!chip) {
        chip = new NiVBChip{};
        if (multi)
            m_kMultiStreamChips.SetAt(m_uiNextIndex, chip);
        else
            m_kChips.SetAt(key, chip);
    }
    chip->m_pkVB = set->vb;
    chip->m_pkDynamicSet = set;
    chip->m_uiOffset = offset;
    chip->m_uiLockFlags = offset ? D3DLOCK_NOOVERWRITE : D3DLOCK_DISCARD;
    chip->m_uiSize = bytes;
    data->m_uiBufferSize = multi ? 0 : offset / stride;
    if (multi)
        ++m_uiNextIndex;
    return chip;
}

// E951E0: A89AF0 is a no-op. The set owns the actual COM reference.
void NiDynamicGeometryGroup::ReleaseChip(NiGeometryBufferData* data, unsigned stream)
{
    if (stream >= data->m_uiRegisterStreamCount)
        return;
    auto* chip = data->m_ppkVertexBuffers[stream];
    if (chip) {
        chip->m_pkVB = nullptr;
        data->m_ppkVertexBuffers[stream] = nullptr;
    }
}

// E94F30: keep the chip records (and rotation index) for reuse.
void NiDynamicGeometryGroup::Purge()
{
    deleteEntries(m_kSets);
    for (unsigned i = 0; i < m_kChips.m_uiHashSize; ++i)
        for (auto* node = m_kChips.m_ppkHashTable[i]; node; node = node->m_pkNext)
            node->m_val->m_pkVB = nullptr;
    for (unsigned i = 0; i < m_kMultiStreamSets.m_usMaxSize; ++i) {
        delete m_kMultiStreamSets.RemoveAt(i);
        m_kMultiStreamChips.m_pBase[i]->m_pkVB = nullptr;
    }
}

// E95880
NiDynamicGeometryGroup::~NiDynamicGeometryGroup()
{
    deleteEntries(m_kSets);
    deleteEntries(m_kChips);
    for (unsigned i = 0; i < m_kMultiStreamSets.m_usMaxSize; ++i) {
        delete m_kMultiStreamSets.RemoveAt(i);
        auto* chip = m_kMultiStreamChips.RemoveAt(i);
        chip->m_pkVB = nullptr;
        delete chip;
    }
    if (dynamicGroup == this)
        dynamicGroup = nullptr;
}
