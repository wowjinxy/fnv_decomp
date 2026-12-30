// 00619BC0, 0061BA10 and 0061BA90. A topic's quest list is embedded;
// the optional info count is the array size including holes, not its live count.
static_assert(offsetof(TESTopic, m_listQuestInfo) == 0x2C);
static_assert(offsetof(QuestDialogueInfo, pQuest) == 0);
static_assert(offsetof(QuestDialogueInfo, infoArray) == 4);
static_assert(offsetof(TopicInfoArray, m_uiSize) == 0xC);
static_assert(offsetof(TESQuest, data) == 0x3C);
static_assert(offsetof(QuestData, ucPriority) == 1);

BSSimpleList<QuestDialogueInfo*>* TESTopic::GetQuestInfoList() const
{
    return const_cast<BSSimpleList<QuestDialogueInfo*>*>(&m_listQuestInfo);
}

TopicInfoArray* QuestDialogueInfo::GetInfoArray()
{
    return &infoArray;
}

bool TESTopic::HasQuest(TESQuest* quest, bool check)
{
    if (!quest)
        return false;
    for (auto* node = &m_listQuestInfo; node && node->m_item; node = node->m_pkNext)
    {
        auto* info = node->m_item;
        if (info->pQuest == quest)
            return info->GetInfoArray()->m_uiSize != 0 || !check;
    }
    return false;
}

bool TESTopic::IsQuestValidForTopics(TESQuest* quest)
{
    auto* node = g_dataHandler->GetTESTopicList();
    while (node && node->m_item)
    {
        auto* topic = node->m_item;
        if ((!quest || topic->HasQuest(quest, false)) && !topic->SortQuests())
            return false;
        node = node->m_pkNext;
    }
    return true;
}

bool TESTopic::SortQuests()
{
    InitItem(); // +88, even for an empty list.
    int count = 0;
    for (auto* node = &m_listQuestInfo; node; node = node->m_pkNext)
        count += node->m_item != nullptr;
    for (int pass = 1; pass < count; ++pass)
    {
        for (auto* node = &m_listQuestInfo; node && node->m_item; node = node->m_pkNext)
        {
            auto* next = node->m_pkNext;
            if (!next || !next->m_item)
                continue;
            auto* a = node->m_item->pQuest;
            auto* b = next->m_item->pQuest;
            if ((b ? b->data.ucPriority : -1) > (a ? a->data.ucPriority : -1))
            {
                auto* old = node->m_item;
                node->m_item = next->m_item;
                next->m_item = old;
            }
        }
    }
    return true;
}
