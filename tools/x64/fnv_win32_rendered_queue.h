#pragma once
#include <cstddef>
#include "NiTPointerList.h"
#include "NiTListItem.h"
#include "fnv_win32_critical_section.h"

class FORenderedMenu;

// PC 011D8B2C. The CRT owns the links; only the explicit drain owns menus.
struct FnvRenderedMenuQueue : NiTPointerList<FORenderedMenu*>
{
    using Node = NiTListItem<FORenderedMenu*>;
    FnvRenderedMenuQueue();
    ~FnvRenderedMenuQueue();
    void Push(FORenderedMenu* menu);
    FORenderedMenu* Pop();
private:
    void Release(Node* node);
};
static_assert(sizeof(FnvRenderedMenuQueue) == 12 && offsetof(FnvRenderedMenuQueue, m_kItemCount) == 8);
static_assert(sizeof(FnvRenderedMenuQueue::Node) == 12 && offsetof(FnvRenderedMenuQueue::Node, m_element) == 8);
extern FnvRenderedMenuQueue g_011d8b2c;
extern FnvWin32CriticalSection g_011d8c18;
