#include <cassert>
#include <climits>
#include <cstring>
#include <string>
#include "BGSLoadGameBuffer.h"
static void* __memcpy(void* target, const void* from, unsigned int n) { return std::memmove(target, from, n); }
static void _fnv_call_845cc0(const char*) { assert(false); }
#include "fnv_native_legacy_stream.inl"
#include "fnv_native_dialogue_response.inl"
#include "fnv_native_dialogue_item_ctor.inl"
#include "fnv_native_dialogue_item_cleanup.inl"
#include "dialogue_test_inputs.inl"
#include "dialogue_buffer_fixture.inl"
#include "fnv_native_dialogue_navigation.inl"
#include "fnv_native_conversation_cleanup.inl"

// Only supply the surrounding objects, not the serialization or list methods.
TESSaveLoadGame* g_TESSaveLoadGame;
TESSaveLoadGame::TESSaveLoadGame() {}
TESSaveLoadGame::~TESSaveLoadGame() {}
Conversation::Conversation(Character*, PlayerCharacter*, TESTopic*) : pCurrentItem(nullptr) {}

static void roundTrip(unsigned n, unsigned m)
{
    char buffer[521];
    memset(buffer, 0x5a, sizeof buffer);
    auto& stream = *g_TESSaveLoadGame;
    stream.m_pBuffer = buffer;
    DialogueResponse original;
    original.cText.Set(std::string(n, 'A').c_str());
    original.cVoice.Set(std::string(m, 'B').c_str());
    original.eEmotion = 0x12345678;
    original.uiEmotion = 0xaabbccdd;
    original.SaveToGame();
    n &= 255;
    m &= 255;
    const auto size = 10 + n + m;
    assert(original.GetSaveSize() == size && stream.GetCurrentPosition() == buffer + size);
    assert(static_cast<unsigned char>(buffer[0]) == n);
    assert(static_cast<unsigned char>(buffer[n + 1]) == m);
    assert(!memcmp(buffer + n + m + 2, "\x78\x56\x34\x12\xdd\xcc\xbb\xaa", 8));
    assert(buffer[size] == 0x5a);
    stream.m_pBuffer = buffer;
    DialogueResponse restored;
    restored.bUseEmotion = 77;
    restored.nResponseID = 0x240;
    restored.cVoice.Set("old");
    restored.cText.Set("old");
    restored.DialogueResponse_LoadGame();
    assert(stream.GetCurrentPosition() == buffer + size);
    assert(restored.cText.Length() == n && restored.cVoice.Length() == m);
    assert(!n || restored.cText.pString == std::string(n, 'A'));
    assert(!m || restored.cVoice.pString == std::string(m, 'B'));
    assert(restored.eEmotion == original.eEmotion && restored.uiEmotion == original.uiEmotion);
    assert(restored.bUseEmotion == 77 && restored.nResponseID == 0x240);
}

int main()
{
    TESSaveLoadGame stream;
    g_TESSaveLoadGame = &stream;
    roundTrip(0, 0);
    roundTrip(5, 17);
    roundTrip(255, 255);
    roundTrip(256, 257);
    checkFormBuffer();
    char buffer[] = "abcdef";
    stream.m_pBuffer = buffer + 1;
    stream.TESSaveLoadGame_SaveGameDataOLD(buffer, 5);
    assert(!strcmp(buffer, "aabcde"));
    stream.m_pBuffer = buffer;
    stream.TESSaveLoadGame_LoadGameDataOLD(buffer + 1, 5);
    assert(!strcmp(buffer, "aaabcd"));
    DialogueItem item;
    assert(item.lResponses.IsEmpty() && !item.pCurrentResponse);
    assert(!item.pInfo && !item.pTopic && !item.pQuest && !item.pSpeaker);
    auto* first = new DialogueResponse;
    auto* second = new DialogueResponse;
    first->cText.Set("first");
    second->cVoice.Set("second");
    item.lResponses.AddTail(first);
    item.lResponses.AddTail(second);
    SelectResponse(&item, second);
    assert(item.pCurrentResponse == item.lResponses.GetNext());
    SelectResponse(&item, nullptr);
    assert(item.pCurrentResponse == item.lResponses.GetNext());
    SelectResponse(&item, first);
    assert(item.pCurrentResponse == &item.lResponses);
    assert(item.FUN_0083c7b0() && item.GetCurrentItem() == first);
    auto* tail = item.lResponses.GetNext();
    tail->m_item = nullptr;
    assert(item.NextResponse() && !item.GetCurrentItem());
    tail->m_item = second;
    assert(item.GetCurrentItem() == second);
    assert(!item.NextResponse() && !item.NextResponse());

    Conversation conversation(nullptr, nullptr, nullptr);
    assert(!conversation.Conversation_FirstItem() && !conversation.GetCurrentItem());
    auto* a = new DialogueItem;
    auto* b = new DialogueItem;
    conversation.lDialogueItems.AddTail(a);
    conversation.lDialogueItems.AddTail(b);
    assert(conversation.Conversation_FirstItem() && conversation.GetCurrentItem() == a);
    auto* next = conversation.lDialogueItems.GetNext();
    next->m_item = nullptr;
    assert(!conversation.Conversation_NextItem() && conversation.pCurrentItem == next);
    next->m_item = b;
    assert(conversation.GetCurrentItem() == b);
    conversation.FUN_0083c8a0(&item);
    assert(conversation.GetCurrentItem() == b);
    conversation.FUN_0083c8a0(a);
    assert(conversation.GetCurrentItem() == a && conversation.Conversation_NextItem());
    assert(!conversation.Conversation_NextItem() && !conversation.Conversation_NextItem());
}
