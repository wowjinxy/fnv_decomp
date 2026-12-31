#include "fnv_win32_adapter_formats.h"
#include <new>

FnvAdapterFormats g_adapterFormats{};

// FC72C0 registers FDE320 -> 4ED900. Normal SDM shutdown empties
// the list first, while the shared Gamebryo pointer pool is still up.
FnvAdapterFormats::~FnvAdapterFormats()
{
    RemoveAll();
}

void FnvAdapterFormats::RemoveAll()
{
    for (Node* node = m_pkHead; node;) {
        Node* next = node->m_pkNext;
        node->m_element = 0; // 4A49E0, then 45CEE0
        m_kItemCount.Deallocate(node);
        node = next;
    }
    m_kItemCount.m_uiCount = 0;
    m_pkHead = m_pkTail = nullptr;
}

// @fnv 0x00e91d50
void __cdecl AddKeyToList(unsigned format)
{
    using Node = FnvAdapterFormats::Node;
    auto& list = g_adapterFormats;
    for (auto* node = list.m_pkHead; node; node = node->m_pkNext)
        if (node->m_element == format)
            return;
    auto* item = ::new (list.m_kItemCount.Allocate()) Node{nullptr, list.m_pkTail, format};
    if (list.m_pkTail)
        list.m_pkTail->m_pkNext = item;
    else
        list.m_pkHead = item;
    ++list.m_kItemCount.m_uiCount;
    list.m_pkTail = item;
}
