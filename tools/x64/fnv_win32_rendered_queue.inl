#include "fnv_win32_rendered_queue.h"
#include <new>

// PC 0048F200 -> 00718D90 -> 0076B630.
FnvRenderedMenuQueue::FnvRenderedMenuQueue()
{
    m_kItemCount.m_uiCount = 0;
    m_pkHead = m_pkTail = nullptr;
}

// PC 004A49E0 clears the payload before returning a link to the pointer pool.
void FnvRenderedMenuQueue::Release(Node* node)
{
    node->m_element = nullptr;
    m_kItemCount.Deallocate(node);
}

// PC 00FD7D40 -> 004A1A30 -> 004A47B0 -> 004ED900. Not a menu drain.
FnvRenderedMenuQueue::~FnvRenderedMenuQueue()
{
    for (Node* node = m_pkHead; node;) {
        Node* next = node->m_pkNext;
        Release(node);
        node = next;
    }
    m_kItemCount.m_uiCount = 0;
    m_pkHead = m_pkTail = nullptr;
}

// 004ED8C0 + 00559A70
void FnvRenderedMenuQueue::Push(FORenderedMenu* menu)
{
    Node* node = ::new (m_kItemCount.Allocate()) Node{nullptr, m_pkTail, menu};
    if (m_pkTail)
        m_pkTail->m_pkNext = node;
    else
        m_pkHead = node;
    m_pkTail = node;
    ++m_kItemCount.m_uiCount;
}

// 007B5390: unlink and return the node before invoking the menu destructor.
FORenderedMenu* FnvRenderedMenuQueue::Pop()
{
    Node* node = m_pkHead;
    m_pkHead = node->m_pkNext;
    if (m_pkHead)
        m_pkHead->m_pkPrev = nullptr;
    else
        m_pkTail = nullptr;
    FORenderedMenu* menu = node->m_element;
    Release(node);
    --m_kItemCount.m_uiCount;
    return menu;
}

// @fnv 0x007182b0
void QueueRenderedMenuDelete(FORenderedMenu* menu)
{
    g_011d8c18.Lock();
    g_011d8b2c.Push(menu);
    g_011d8c18.Unlock();
}

// @fnv 0x00713c00
void ClearRenderedMenuDeleteList()
{
    g_011d8c18.Lock();
    while (g_011d8b2c.m_kItemCount.m_uiCount)
        delete g_011d8b2c.Pop();
    g_011d8c18.Unlock();
}
