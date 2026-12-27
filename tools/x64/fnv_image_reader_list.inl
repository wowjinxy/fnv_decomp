// Win32 NiDevImageConverter, reader list at +990. The count's empty base
// is the NiTPointerAllocator used by 0043A010 and 00B71300.
namespace FnvReaders {
using List = NiTPointerList<NiImageReader*>;
using Node = NiTListItem<NiImageReader*>;
static_assert(sizeof(List) == 12 && offsetof(List, m_kItemCount) == 8);
static_assert(sizeof(Node) == 12 && offsetof(Node, m_element) == 8);

static void Push(List& list, NiImageReader* reader)
{
    auto* node = ::new (list.m_kItemCount.Allocate()) Node{list.m_pkHead, nullptr, reader};
    if (list.m_pkHead)
        list.m_pkHead->m_pkPrev = node;
    else
        list.m_pkTail = node;
    ++list.m_kItemCount.m_uiCount;
    list.m_pkHead = node;
}

static void Clear(List& list)
{
    // 00A7AFF0: return the slot and decrement before virtual destruction.
    while (list.m_kItemCount.m_uiCount) {
        Node* node = list.m_pkHead;
        list.m_pkHead = node->m_pkNext;
        if (list.m_pkHead)
            list.m_pkHead->m_pkPrev = nullptr;
        else
            list.m_pkTail = nullptr;
        NiImageReader* reader = node->m_element;
        node->m_element = nullptr;
        list.m_kItemCount.Deallocate(node);
        --list.m_kItemCount.m_uiCount;
        if (reader)
            DestroyImageReader(reader);
    }
    // 00B71300 returns any remaining nodes without destroying payloads.
    for (Node* node = list.m_pkHead; node;) {
        Node* next = node->m_pkNext;
        node->m_element = nullptr;
        list.m_kItemCount.Deallocate(node);
        node = next;
    }
    list.m_pkHead = list.m_pkTail = nullptr;
    list.m_kItemCount.m_uiCount = 0;
}
}
