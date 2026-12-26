#include <cstdint>

// 0083CF40. The speaker is an unresolved numeric ID until 0083D0D0.
void DialogueItem::LoadGame(BGSLoadFormBuffer* buffer)
{
    BGSLoadGameBuffer* input = buffer;
    const unsigned int count = input->ReadElementCount();
    for (unsigned int i = 0; i < count; ++i)
    {
        auto* response = new DialogueResponse;
        response->DialogueResponse_LoadGame(input);
        lResponses.AddTail(response);
    }
    short current = -1;
    input->LoadData(&current, 2);
    if (current != -1)
        SelectResponse(this, GetResponseByIndex(current));
    pInfo = dynamic_cast<TESTopicInfo*>(GetFormByID(input->ReadFormIdentifier()));
    pTopic = dynamic_cast<TESTopic*>(GetFormByID(input->ReadFormIdentifier()));
    pQuest = dynamic_cast<TESQuest*>(GetFormByID(input->ReadFormIdentifier()));
    unsigned int speakerID;
    input->ReadFormIdentifier(&speakerID);
    pSpeaker = reinterpret_cast<TESObjectREFR*>(static_cast<std::uintptr_t>(speakerID));
}

// Both HighProcess and Conversation defer resolution until InitLoadGame.
void DialogueItem::RefreshObjectRef(BGSLoadFormBuffer*)
{
    if (pSpeaker)
    {
        const auto id = static_cast<unsigned int>(reinterpret_cast<std::uintptr_t>(pSpeaker));
        pSpeaker = dynamic_cast<TESObjectREFR*>(GetFormByID(id));
    }
}
