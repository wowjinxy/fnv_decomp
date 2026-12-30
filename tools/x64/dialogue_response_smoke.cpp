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
#include "fnv_native_dialogue_fields.inl"
#include "fnv_native_dialogue_item_cleanup.inl"
#include "dialogue_test_inputs.inl"
#include "dialogue_buffer_fixture.inl"
#include "fnv_native_dialogue_navigation.inl"
#include "fnv_native_conversation_cleanup.inl"
#include "DialogueTopicData.h"
#include "TopicInfoData.h"

// The linked game units check the owning records' offsets. Exercise the
// production predicates on the real data members without constructing forms.
class TESTopic {
public:
    DialogueTopicData m_Data{};
    bool IsRemappedRumors();
    bool IsRemappedRumors() const;
};
class TESTopicInfo {
public:
    TopicInfoData m_Data{};
    bool IsGoodbye();
    bool IsRunImmediately();
};
#include "dialogue_test_flags.inl"

// Only supply the surrounding objects, not the serialization or list methods.
TESSaveLoadGame* g_TESSaveLoadGame;
TESSaveLoadGame::TESSaveLoadGame() {}
TESSaveLoadGame::~TESSaveLoadGame() {}
Conversation::Conversation(Character*, PlayerCharacter*, TESTopic*) : pCurrentItem(nullptr) {}

// Observe only the final audio boundary. Both list walks use the native bodies.
struct AudioObserver {
    unsigned calls;
    const char* paths[2];
    void Precache_00ad8100(unsigned path, unsigned flags, unsigned settings) {
        assert(flags == 0x20100001 && !settings && calls < 2);
        paths[calls++] = reinterpret_cast<const char*>(path);
    }
};
static AudioObserver observer{};
static AudioObserver* BSAudio_QInstance() { return &observer; }
#include "dialogue_precache.inl"

// Isolate the 008331C0 decision before the first audio call, retaining
// the production conversation cursor, response selection and string bodies.
struct RadioProbe {
    Conversation* conversation;
    bool playing;
    void SetPlayingSong(bool value) { playing = value; }
};
static bool onlyDialogue;
static bool FalloutRadio_GetIsDialogueOnlyRadio() { return onlyDialogue; }
static void checkResponse(Conversation& conv, bool song, bool sound, unsigned length)
{
    struct Probe { RadioProbe station; } probe{{&conv, !song}};
    auto* DAT_011dd42c = &probe;
    assert(conv.GetCurrentItem());
    #include "dialogue_pipboy.inl"
    assert(hasVoice_ == song && probe.station.playing == song);
    assert(hasSound3 == sound && kindB == length);
}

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
    assert(!item.GetTopic() && !item.GetInfo() && !item.GetQuest());
    TESTopic topic;
    TESTopicInfo info;
    int questTag;
    item.pInfo = &info;
    item.pTopic = &topic;
    item.pQuest = reinterpret_cast<TESQuest*>(&questTag);
    assert(item.GetInfo() == item.pInfo && item.GetTopic() == item.pTopic && item.GetQuest() == item.pQuest);
    for (unsigned i = 0; i < 256; ++i) {
        topic.m_Data.cFlags = static_cast<char>(255 - i);
        info.m_Data.flags = static_cast<char>(i);
        const TESTopic& readOnly = topic;
        assert(item.GetTopic()->IsRemappedRumors() == !(i & 1));
        assert(readOnly.IsRemappedRumors() == !(i & 1));
        assert(item.GetInfo()->IsGoodbye() == !!(i & 1));
        assert(item.GetInfo()->IsRunImmediately() == !!(i & 8));
    }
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
    auto* silent = new DialogueResponse;
    auto* shortText = new DialogueResponse;
    auto* voiced = new DialogueResponse;
    auto* noPath = new DialogueResponse;
    shortText->cText.Set("a");
    shortText->cVoice.Set("skip.wav");
    voiced->cText.Set("ab");
    voiced->cVoice.Set("take.wav");
    noPath->cText.Set("two");
    a->lResponses.AddTail(silent);
    a->lResponses.AddTail(shortText);
    a->lResponses.AddTail(voiced);
    b->lResponses.AddTail(noPath);
    assert(a->SelectDefaultResponseList());
    auto* previous = conversation.pCurrentItem;
    conversation.Conversation_PrecacheSounds();
    assert(observer.calls == 2 && observer.paths[0] == voiced->cVoice.String());
    assert(!strcmp(observer.paths[0], "take.wav") && observer.paths[1] == noPath->cVoice.String());
    assert(conversation.pCurrentItem == previous && a->GetActiveResponse() == silent && !b->pCurrentResponse);
    assert(conversation.Conversation_FirstItem() && conversation.GetCurrentItem() == a);
    a->pCurrentResponse = nullptr;
    checkResponse(conversation, false, false, 0);
    assert(a->GetActiveResponse() == silent);
    SelectResponse(a, voiced);
    checkResponse(conversation, false, false, 2);
    voiced->cText.Set("abc");
    checkResponse(conversation, false, true, 3);
    voiced->cVoice.pString[0] = 0;
    checkResponse(conversation, false, true, 3);
    TESSound clip;
    clip.path = "music.WAV";
    shortText->pVoiceSound = &clip;
    SelectResponse(a, shortText);
    checkResponse(conversation, true, false, 1);
    clip.path = "music.wav.extra";
    checkResponse(conversation, true, true, 1);
    onlyDialogue = true;
    checkResponse(conversation, false, true, 1);
    onlyDialogue = false;
    shortText->pVoiceSound = nullptr;
    auto* next = conversation.lDialogueItems.GetNext();
    next->m_item = nullptr;
    assert(!conversation.Conversation_NextItem() && conversation.pCurrentItem == next);
    next->m_item = b;
    assert(conversation.GetCurrentItem() == b);
    checkResponse(conversation, false, false, 3);
    conversation.FUN_0083c8a0(&item);
    assert(conversation.GetCurrentItem() == b);
    conversation.FUN_0083c8a0(a);
    assert(conversation.GetCurrentItem() == a && conversation.Conversation_NextItem());
    assert(!conversation.Conversation_NextItem() && !conversation.Conversation_NextItem());
}
