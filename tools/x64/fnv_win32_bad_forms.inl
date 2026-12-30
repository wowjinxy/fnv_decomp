// 00464E50, reached by ClearData at 0045E002. Finish the form pass
// before releasing list nodes: destruction may inspect the handler.
#include "NiTListItem.h"
static_assert(offsetof(TESDataHandler, listBadForms) == 0x1FC);
static_assert(offsetof(TESDataHandler, bClearingData) == 0x61D);
static_assert(offsetof(TESDataHandler::BadFormList, m_kItemCount) == 8);
static_assert(offsetof(NiTListItem<TESForm*>, m_element) == 8);
static_assert(sizeof(NiTListItem<TESForm*>) == 12);

// Despite the type used for the layout, this particular list uses
// 006F99E0 -> 00401000 and 006B8310 -> 00401030, not the pointer pool.
void TESDataHandler::BadFormList::AddHead(TESForm* form)
{
    using Node = NiTListItem<TESForm*>;
    auto* node = new Node{m_pkHead, nullptr, form};
    if (m_pkHead)
        m_pkHead->m_pkPrev = node;
    else
        m_pkTail = node;
    m_pkHead = node;
    ++m_kItemCount.m_uiCount;
}

void TESDataHandler::BadFormList::ReleaseNodes()
{
    auto* node = m_pkHead;
    while (node)
    {
        auto* old = node;
        node = node->m_pkNext;
        old->m_element = nullptr;
        delete old;
    }
    m_kItemCount.m_uiCount = 0;
    m_pkHead = m_pkTail = nullptr;
}

void TESDataHandler::CleanUpBadForms()
{
    auto& forms = listBadForms[0];
    if (forms.m_kItemCount.m_uiCount && DAT_011c54b9)
    {
        MessageHandler_ForceNextWarningToDisplay();
        Warning("MASTERFILE: Invalid forms were encountered on load and need to be removed from the master file. Contact a programmer immediately to fix any problems in the file.");
        return;
    }
    const bool saved = TESDataHandler_GetClearingData();
    SetClearingData(true);
    auto* node = forms.m_pkHead;
    while (node)
    {
        auto* form = node->m_element;
        node = node->m_pkNext; // 0057CBE0 advances before the virtual delete.
        delete form;
    }
    forms.ReleaseNodes();
    SetClearingData(saved);
}
