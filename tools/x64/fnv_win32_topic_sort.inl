// 0061A380. An empty embedded head accepts the first topic. Reaching
// an empty tail while walking an existing chain does not insert there.
void __cdecl TESTopic_AddTopicToSortedList(TESTopic* topic, BSSimpleList<TESTopic*>* list, bool priority)
{
    if (!topic || !list)
        return;
    if (list->IsEmpty())
    {
        list->AddHead(topic);
        return;
    }
    for (auto* node = list; node && !node->IsEmpty(); node = node->GetNext())
    {
        auto* current = node->GetItem();
        if (current == topic)
            return;
        if (TESTopic_CompareTopics(current, topic, priority))
        {
            node->AddHead(topic);
            return;
        }
        if (!node->GetNext())
        {
            node->AddTail(topic);
            return;
        }
    }
}

// 0061A5A0. The PC comparison isn't a strict weak ordering: the
// signed first-byte shortcut can take precedence over _stricmp.
void TESTopic::ReorderTopics(bool priority, BSSimpleList<TESTopic*>* list)
{
    if (!list)
        list = g_dataHandler->GetTESTopicList();
    BSSimpleList<TESTopic*> moved;
    BSSimpleList<TESTopic*>* previous = nullptr;
    auto* node = list;
    while (node && node->GetItem())
    {
        auto* topic = node->GetItem();
        auto* next = node->GetNext();
        if (next && TESTopic_CompareTopics(topic, next->GetItem(), priority))
        {
            if (previous)
            {
                previous->Remove(topic);
                node = previous->GetNext();
            }
            else
                node->RemoveHead();
            moved.AddHead(topic);
        }
        else
        {
            previous = node;
            node = next;
        }
    }
    while (!moved.IsEmpty())
    {
        auto* topic = moved.GetItem();
        moved.RemoveHead();
        TESTopic_AddTopicToSortedList(topic, list, priority);
    }
}
