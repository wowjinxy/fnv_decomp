#pragma once
#include <cstddef>
#include "NiTPointerList.h"
#include "NiTListItem.h"

// 0126F0F8: borrowed by NiDX9SystemDesc and its adapter enumeration.
// The format is a 32-bit value, not a pointer to a D3DFORMAT.
struct FnvAdapterFormats : NiTPointerList<unsigned>
{
    using Node = NiTListItem<unsigned>;
    ~FnvAdapterFormats();
    void RemoveAll();
};
static_assert(sizeof(FnvAdapterFormats) == 12 && offsetof(FnvAdapterFormats, m_pkHead) == 0);
static_assert(offsetof(FnvAdapterFormats, m_pkTail) == 4 && offsetof(FnvAdapterFormats, m_kItemCount) == 8);
static_assert(sizeof(FnvAdapterFormats::Node) == 12 && offsetof(FnvAdapterFormats::Node, m_element) == 8);
extern FnvAdapterFormats g_adapterFormats;
void __cdecl AddKeyToList(unsigned format);
void __cdecl ShutdownE6EC20();
