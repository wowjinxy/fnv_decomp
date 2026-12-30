// 009527B0 / 00952830: resort the player's embedded list just once
// after a batch that actually added at least one new entry.
void PlayerCharacter::AddTopics(BSSimpleList<TESTopic*>* list)
{
    bool changed = false;
    for (auto* node = list; node && node->GetItem(); node = node->GetNext())
        if (AddTopic(node->GetItem(), false, true))
            changed = true;
    if (changed)
        TESTopic::ReorderTopics(true, GetSelfOffset6A8());
}

bool PlayerCharacter::AddTopic(TESTopic* topic, bool resort, bool /*display*/)
{
    if (!topic)
        return false;
    auto* list = GetSelfOffset6A8();
    for (auto* node = list; node && node->GetItem(); node = node->GetNext())
        if (node->GetItem() == topic)
            return false;
    list->AddHead(topic);
    if (resort)
        TESTopic::ReorderTopics(true, GetSelfOffset6A8());
    return true;
}
