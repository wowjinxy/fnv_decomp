#include "fnv_win32_render_formats.h"
#include "NiTMapStorage.inl"
#include <cstring>

// 011BF140: selection order matters, later equally good candidates win.
static constexpr unsigned depthFormats[] = {70, 71, 73, 75, 77, 79, 82, 83, 80};
using RenderNode = RenderFormatMap::EntryType;

// 010EEC54 / 010EEC7C: share the hash and chain operations but not
// the DFALL allocation policy. E7B260 always asks for 37 buckets.
template<> RenderFormatMapBase::NiTMapBase(unsigned size) : m_uiHashSize(size), m_kItemCount{}
{
    const unsigned bytes = size * sizeof(RenderNode*);
    m_ppkHashTable = static_cast<RenderNode**>(_NiMalloc_00aa1070(bytes));
    std::memset(m_ppkHashTable, 0, bytes);
}
template<> RenderFormatMap::NiTPointerMap(unsigned size) : RenderFormatMapBase(size) {}
template<> RenderFormatMap::~NiTPointerMap() { RemoveAll(); }
template<> RenderNode* RenderFormatMap::NewItem()
{
    return ::new (m_kItemCount.Allocate()) RenderNode;
}
template<> void RenderFormatMap::DeleteItem(RenderNode* node)
{
    node->m_val = nullptr;
    node->~RenderNode();
    m_kItemCount.Deallocate(node);
}

// @fnv 0x00e7b040
FnvDisplayFormat::~FnvDisplayFormat()
{
    for (void* pos = modes.GetFirstPos(); pos;) {
        _D3DFORMAT key;
        NiDX9RenderTargetInfo* value;
        modes.GetNext(pos, key, value);
        NiMemObject::operator delete(value, sizeof(*value));
    }
}

// @fnv 0x00e7b550
FnvDeviceDesc::~FnvDeviceDesc()
{
    for (auto* node = items.m_pkHead; node;) {
        auto* item = node->m_element;
        node = node->m_pkNext;
        delete item;
    }
    // B71300: return list slots only after the last map has been drained.
    for (auto* node = items.m_pkHead; node;) {
        auto* next = node->m_pkNext;
        node->m_element = nullptr;
        items.m_kItemCount.Deallocate(node);
        node = next;
    }
    items.m_kItemCount.m_uiCount = 0;
    items.m_pkHead = items.m_pkTail = nullptr;
}
