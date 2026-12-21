#include <cassert>
#include <climits>
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <initializer_list>
#include <new>
#include "ENUM_FORM_ID.h"
#include "MEDIATYPE.h"
#include "BSAudio.h"
#include "BSAudioManager.h"
#include "BGSLoadGameBuffer.h"
#include "BGSSaveGameBuffer.h"
#include "BGSSaveLoadGame.h"
#include "BGSSaveLoadManager.h"
#include "BGSNumericIDIndex.h"
#include "TESDataHandler.h"
#include "FormIDConverter.h"
#include "NiTMapStorage.inl"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "TESObjectACTI.h"
#include "BSSimpleListReads.inl"
#include "BSSimpleListRadio.inl"
#include "FalloutRadioLists.h"
#include "Conversation.h"
#include "DialogueItem.h"
#include "DialogueResponse.h"
#include "NiTPointerMap.h"
#include "TESIdleForm.h"
#include "TESSound.h"
#include "TESTopic.h"
#include "TESTopicInfo.h"
#include "TESQuest.h"
#undef GetForm
#undef LoadString

// Supply only the surrounding process state. These unrelated virtual slots
// must not be reached by the numeric-ID reader.
TESForm* BGSLoadGameBuffer::GetForm() { std::abort(); }
TESObjectREFR* BGSLoadGameBuffer::GetReference() { std::abort(); }
Actor* BGSLoadGameBuffer::GetActor() { std::abort(); }
BGSSaveLoadGame::BGSSaveLoadGame() = default;
static BGSSaveLoadGame game;
BGSSaveLoadGame* g_BGSSaveLoadGame = &game;
static BGSSaveLoadManager manager{};
BGSSaveLoadManager* DAT_011de134 = &manager;
alignas(TESDataHandler) static unsigned char handler[sizeof(TESDataHandler)]{};
TESDataHandler* g_dataHandler = reinterpret_cast<TESDataHandler*>(handler);
static unsigned warnings;
void __cdecl SaveGameWarning(const char*, ...) { ++warnings; }
void FNV_Warning(const char*) { ++warnings; }
void _FNV_Warning(const char*) { ++warnings; }
unsigned int DAT_011dd42c;
void FalloutAudioMedia_MediaSetRadio(bool);
namespace RadioUpdate { void FalloutRadio_PipboyUpdate(bool); }
#include "form_id_bodies.inl"

// Record the audio-manager, media and UI requests, not the sound-handle calls.
enum Op { Stop, Release, Query, Begin, SetRadio, Play, End, Pipboy, RegisterCompletion };
struct AudioCall { Op op; unsigned value; };
static AudioCall calls[32];
static unsigned callCount;
static void Record(Op op, unsigned value = 0)
{
    assert(callCount < 32);
    calls[callCount++] = {op, value};
}
static void Expect(std::initializer_list<AudioCall> expected)
{
    assert(callCount == expected.size());
    unsigned i = 0;
    for (auto call : expected)
    {
        assert(calls[i].op == call.op && calls[i].value == call.value);
        ++i;
    }
    callCount = 0;
}

AudioMessageStack::~AudioMessageStack() { assert(!pTop && !iCount); }
BSAudioManager::BSAudioManager() = default;
BSAudioManager::~BSAudioManager() = default;
BSAudioManager& BSAudioManager::GetRandomGenerator()
{
    static BSAudioManager audio;
    return audio;
}
bool BSAudioManager::BSAudioManager_Stop(unsigned id) { Record(Stop, id); return false; }
bool BSAudioManager::BSAudioManager_Release(unsigned id) { Record(Release, id); return true; }
static BSSoundHandle::CompletionCallback registeredCallback;
static void* registeredContext;
static int stateAtRegistration;
void BSAudioManager::BSAudioManager_SetCompletionCallback(unsigned id, BSSoundHandle::CompletionCallback callback,
                                                         void* context)
{
    Record(RegisterCompletion, id);
    registeredCallback = callback;
    registeredContext = context;
    if (context)
        stateAtRegistration = static_cast<FalloutRadio::RadioStationState*>(context)->station.state;
}
bool FalloutAudioMedia::IsRadioPlaying() { Record(Query); return false; }
void FalloutAudioMedia::BeginMediaUpdate() { Record(Begin); }
void FalloutAudioMedia_MediaSetRadio(bool value) { Record(SetRadio, value); }
void FalloutAudioMedia::PlayMedia(MEDIATYPE type, const char*, unsigned, bool, bool, float, unsigned)
{
    Record(Play, type);
}
void FalloutAudioMedia::EndMediaUpdate() { Record(End); }
void RadioUpdate::FalloutRadio_PipboyUpdate(bool force) { Record(Pipboy, force); }

using Receiver = FalloutRadio::RadioReceiver;
using Station = FalloutRadio::RadioStationState;
using RadioConversation = FalloutRadio::RadioConversation;
static_assert(sizeof(Station) == 0x24 && offsetof(Station, station) == 4);
static_assert(offsetof(RadioConversation, signal) == 0x10 && offsetof(RadioConversation, receivers) == 0x18);
static_assert(sizeof(Receiver) == 0x20 && offsetof(Receiver, savedFormID) == 0);
static_assert(offsetof(Receiver, sound) == 4 && offsetof(Receiver, active) == 0x1c);
static_assert(offsetof(TESForm, iFormID) == 0xc && offsetof(BGSSaveLoadGame, pFormIDMap) == 8);
static_assert(sizeof(BGSNumericIDIndex) == 3 && alignof(BGSNumericIDIndex) == 1);

static void MarkSounds(Receiver& receiver)
{
    receiver.sound.iSoundID = 0xab123456;
    receiver.sound.bAssumeSuccess = true;
    receiver.sound.eState = BSSoundHandle::ASSUMED_STATE_PLAYING;
    receiver.secondarySound.iSoundID = 0x87654321;
    receiver.secondarySound.eState = BSSoundHandle::ASSUMED_STATE_PAUSED;
}

static void SetInput(BGSLoadGameBuffer& reader, const void* bytes, unsigned length)
{
    // The production load-buffer destructor owns the memory passed to SetBuffer.
    auto* data = static_cast<char*>(::operator new(length));
    std::memcpy(data, bytes, length);
    reader.SetBuffer(data, length, 0);
}

static void CheckLoad(const void* bytes, unsigned expected, bool missing)
{
    BGSLoadGameBuffer reader;
    SetInput(reader, bytes, 12);
    unsigned decoded = ~0u;
    assert(reader.ReadFormIdentifier(&decoded) == missing && decoded == expected);
    assert(reader.iBufferPosition == 4);
    reader.iBufferPosition = 0;
    assert(reader.ReadFormIdentifier() == expected && reader.iBufferPosition == 4);

    reader.iBufferPosition = 0;
    Receiver receiver;
    receiver.savedFormID = ~0u;
    receiver.active = receiver.playing = receiver.unk1e = receiver.changed = 0;
    MarkSounds(receiver);
    unsigned char sounds[2 * sizeof(BSSoundHandle)];
    const auto* handles = reinterpret_cast<const unsigned char*>(&receiver) + offsetof(Receiver, sound);
    std::memcpy(sounds, handles, sizeof(sounds));
    receiver.LoadGame(&reader);
    assert(reader.iBufferPosition == 12 && !std::memcmp(reader.pBuffer, bytes, 12));
    assert(receiver.savedFormID == expected);
    assert(receiver.active == 0x81 && receiver.playing == 0x42);
    assert(receiver.unk1e == 0x7c && receiver.changed == 0xfe);
    assert(!std::memcmp(sounds, handles, sizeof(sounds)));
}

static void CheckEmptyBuffer()
{
    BGSLoadGameBuffer reader;
    unsigned id = ~0u;
    assert(!reader.ReadFormIdentifier(&id) && id == 0);
    assert(!reader.ReadFormIdentifier());
    Receiver receiver;
    receiver.savedFormID = ~0u;
    receiver.active = receiver.playing = receiver.unk1e = receiver.changed = 0xa5;
    MarkSounds(receiver);
    unsigned char before[sizeof(Receiver)];
    std::memcpy(before, &receiver, sizeof(before));
    receiver.LoadGame(&reader);
    assert(!reader.iBufferPosition && !reader.pBuffer && !receiver.savedFormID);
    const auto* bytes = reinterpret_cast<const unsigned char*>(&receiver);
    assert(!std::memcmp(bytes + 4, before + 4, sizeof(before) - 4));
}

static void CheckRecord(unsigned id, unsigned char high, unsigned char middle, unsigned char low, unsigned decoded)
{
    const unsigned char expected[] = {high, middle, low, '|', 0x81, '|', 0x42, '|', 0x7c, '|', 0xfe, '|'};
    BGSNumericIDIndex packed;
    assert(packed.IsZero());
    packed.SetNumericID(id);
    assert(!std::memcmp(&packed, expected, 3) && packed.IsZero() == (id == 0));
    assert(packed.GetNumericID() == decoded);
    BGSSaveGameBuffer numeric;
    numeric.SerializeFormData(id, 0);
    assert(numeric.iBufferPosition == 4 && numeric.iDebugOverhead == 1);
    assert(!std::memcmp(numeric.pBuffer, expected, 4));

    // Only the nonvirtual TESForm ID accessor touches this aligned PC image.
    alignas(TESObjectREFR) unsigned char image[sizeof(TESObjectREFR)]{};
    std::memcpy(image + 0xc, &id, sizeof(id));
    Receiver receiver;
    receiver.form = id ? reinterpret_cast<TESObjectREFR*>(image) : nullptr;
    receiver.active = 0x81;
    receiver.playing = 0x42;
    receiver.unk1e = 0x7c;
    receiver.changed = 0xfe;
    MarkSounds(receiver);
    unsigned char before[sizeof(Receiver)];
    std::memcpy(before, &receiver, sizeof(before));
    BGSSaveGameBuffer writer;
    receiver.SaveGame(&writer);
    assert(!std::memcmp(before, &receiver, sizeof(before)));
    assert(writer.iBufferPosition == sizeof(expected) && writer.iDebugOverhead == 5);
    assert(!std::memcmp(writer.pBuffer, expected, sizeof(expected)));
    CheckLoad(writer.pBuffer, decoded, false);
}

static void CheckPruning(Receiver* first, Receiver* invalid, Receiver* last)
{
    // Resolution has finished. The middle receiver in the global list has no form.
    unsigned tokens[2]{};
    first->form = reinterpret_cast<TESObjectREFR*>(&tokens[0]);
    last->form = reinterpret_cast<TESObjectREFR*>(&tokens[1]);
    invalid->form = nullptr;
    RadioConversation station;
    auto& links = station.receivers;
    links.AddHead(last);
    links.AddHead(invalid);
    links.AddHead(first);
    links.AddHead(invalid);
    auto* promoted = links.GetNext();
    auto* removed = promoted->GetNext();
    auto* tail = removed->GetNext();
    assert(FnvMemory::Size(promoted) && FnvMemory::Size(removed) && FnvMemory::Size(tail));
    station.InitLoadGame(nullptr);
    assert(!FnvMemory::Size(promoted) && !FnvMemory::Size(removed) && FnvMemory::Size(tail));
    assert(links.GetItem() == first && links.GetNext() == tail && tail->GetItem() == last && !tail->GetNext());
    first->form = last->form = nullptr;
    station.InitLoadGame(nullptr);
    assert(links.IsEmpty() && !FnvMemory::Size(tail));
    assert(FnvMemory::Size(first) && FnvMemory::Size(last) && FnvMemory::Size(invalid));
}

static void CheckStation(unsigned receiverID, unsigned stationID)
{
    const unsigned char stream[] = {
        0, 0, 1, '|', 1, '|', 2, '|', 3, '|', 4, '|',        // Receiver 1
        0x92, 0x34, 0x56, '|', 5, '|', 6, '|', 7, '|', 8, '|', // Dynamic receiver
        0, 0, 2, '|',                                           // Station ID
        0x78, 0x56, 0x34, 0x12, '|', 0xfd, 0xff, 0xff, 0xff, '|',
        0x81, '|', 0x42, '|', 0x67, 0x45, 0x23, 0xf1, '|',
        5 << 2, '|', 0, 0, 1, '|', 0x80, 0, 9, '|',           // Match, absent receiver
        0x92, 0x34, 0x56, '|', 0, 0, 3, '|',                   // Dynamic, unmapped index
        0x92, 0x34, 0x56, '|', 0, '|',                         // Duplicate, no dialogue
    };
    BGSLoadGameBuffer reader;
    SetInput(reader, stream, sizeof(stream));
    auto* a = new Receiver;
    auto* b = new Receiver;
    auto* duplicate = new Receiver;
    a->LoadGame(&reader);
    b->LoadGame(&reader);
    assert(reader.iBufferPosition == 24 && a->savedFormID == receiverID && b->savedFormID == 0xff123456);
    duplicate->savedFormID = receiverID;
    auto& active = DAT_011dd58c;
    assert(active.IsEmpty());
    active.AddHead(duplicate);
    active.AddHead(b);
    active.AddHead(a);

    alignas(Station) unsigned char storage[sizeof(Station)];
    volatile unsigned char* bytes = storage;
    for (unsigned i = 0; i < sizeof(storage); ++i)
        bytes[i] = static_cast<unsigned char>(0x80 + i);
    auto* station = ::new (storage) Station;
    for (unsigned i = 0; i < sizeof(storage); ++i)
    {
        // The constructor skips the staged ID, both signal bytes and their padding.
        const bool untouched = i < 4 || (i >= 0x14 && i < 0x18);
        assert(bytes[i] == (untouched ? 0x80 + i : 0));
    }
    station->LoadGame(&reader);
    assert(reader.iBufferPosition == sizeof(stream) && !std::memcmp(reader.pBuffer, stream, sizeof(stream)));
    assert(station->savedFormID == stationID && bytes[0x16] == 0x96 && bytes[0x17] == 0x97);
    auto& state = station->station;
    assert(!state.conversation && !state.nextConversation);
    assert(state.nextUpdate == 0x12345678 && state.state == -3 && state.flags == 0xf1234567);
    assert(state.signal == 0x81 && state.targetSignal == 0x42);

    // AddHead reverses matches, retains duplicates and borrows the first matching receiver.
    auto& links = state.receivers;
    auto* middle = links.GetNext();
    assert(links.GetItem() == b && middle && middle->GetItem() == b);
    auto* tail = middle->GetNext();
    assert(tail && tail->GetItem() == a && !tail->GetNext());
    assert(FnvMemory::Size(middle) && FnvMemory::Size(tail));
    station->~RadioStationState();
    assert(!FnvMemory::Size(middle) && !FnvMemory::Size(tail));
    assert(a->savedFormID == receiverID && b->savedFormID == 0xff123456);
    CheckPruning(a, b, duplicate);
    assert(active.GetItem() == a && active.GetNext()->GetItem() == b);
    assert(active.GetNext()->GetNext()->GetItem() == duplicate && !active.GetNext()->GetNext()->GetNext());
    active.RemoveAll();
    delete a;
    delete b;
    delete duplicate;
}

static void CheckDialogue()
{
    auto* original = new Conversation;
    auto* empty = new DialogueItem;
    auto* item = new DialogueItem;
    original->lDialogueItems.AddTail(empty);
    original->lDialogueItems.AddTail(item);
    original->FUN_0083c8a0(item);
    auto* first = new DialogueResponse;
    auto* second = new DialogueResponse;
    first->bUseEmotion = 0;
    second->cText = "Radio | check";
    second->cVoice = "station.wav";
    second->eEmotion = 5;
    second->uiEmotion = 82;
    second->bUseEmotion = 1;
    second->nResponseID = 123; // Runtime only.
    item->lResponses.AddTail(first);
    item->lResponses.AddTail(second);
    SetActiveDialogueResponse(item, {second});

    BGSSaveGameBuffer writer;
    unsigned char header[] = {
        0, 0, 0, 0, '|', 1, 0, 0, 0, '|', 2, '|', 3, '|', 4, 0, 0, 0, '|',
        0, '|', 1, '|', // No receivers, conversation present.
    };
    writer.WriteAtOffset(header, sizeof(header), 1);
    original->SaveGameBGS_0083c270(&writer);
    delete original;
    assert(!FnvMemory::Size(original) && !FnvMemory::Size(item) && !FnvMemory::Size(empty));
    assert(!FnvMemory::Size(first) && !FnvMemory::Size(second));
    BGSLoadGameBuffer reader;
    SetInput(reader, writer.pBuffer, writer.iBufferPosition);
    auto* owner = new RadioConversation;
    auto& radio = *owner;
    radio.LoadGame(&reader);
    auto* loaded = radio.conversation;
    assert(loaded && radio.receivers.IsEmpty() && reader.iBufferPosition == writer.iBufferPosition);
    assert(loaded->pCurrentItem == loaded->lDialogueItems.GetNext() && loaded->pCurrentItem);
    empty = loaded->lDialogueItems.GetItem();
    assert(!loaded->pCurrentItem->GetNext() && empty->lResponses.IsEmpty() && !empty->pCurrentResponse);
    item = loaded->pCurrentItem->GetItem();
    assert(item->pCurrentResponse == item->lResponses.GetNext() && item->pCurrentResponse);
    assert(!item->pCurrentResponse->GetNext() && !item->lResponses.GetItem()->cText.sLen);
    assert(!item->pInfo && !item->pTopic && !item->pQuest && !item->savedSpeakerID);
    second = item->GetActiveResponse();
    assert(!std::strcmp(second->cText.String(), "Radio | check"));
    assert(!std::strcmp(second->cVoice.String(), "station.wav"));
    assert(second->eEmotion == 5 && second->uiEmotion == 82 && second->bUseEmotion == 1);
    assert(!second->pSpeakerIdle && !second->pListenIdle && !second->pVoiceSound && !second->nResponseID);
    radio.InitLoadGame(&reader);
    assert(!item->pSpeaker && item->GetActiveResponse() == second);
    BGSSaveGameBuffer again;
    loaded->SaveGameBGS_0083c270(&again);
    assert(again.iBufferPosition == writer.iBufferPosition - sizeof(header));
    assert(!std::memcmp(again.pBuffer, writer.pBuffer + sizeof(header), again.iBufferPosition));

    // Newly staged IDs must also be cleared on a miss in the empty form table.
    empty->savedSpeakerID = 0x02030405;
    item->savedSpeakerID = 0xff123456;
    radio.InitLoadGame(&reader);
    assert(!empty->pSpeaker && !item->pSpeaker && loaded->pCurrentItem->GetItem() == item);
    assert(reader.iBufferPosition == writer.iBufferPosition);
    // One owner must clean up the conversation, both chains and both strings.
    const void* owned[] = {
        owner, loaded, loaded->pCurrentItem, empty, item, item->pCurrentResponse,
        item->lResponses.GetItem(), second, second->cText.String(), second->cVoice.String(),
    };
    for (auto* p : owned) assert(FnvMemory::Size(p));
    delete owner;
    for (auto* p : owned) assert(!FnvMemory::Size(p));
}

static void CheckSoundCompletion()
{
    BSSoundHandle* handles[] = {&DAT_011dd0a0, &DAT_011dd0d8, &DAT_011dd5bc, &DAT_011dd638};
    for (unsigned i = 0; i < 4; ++i)
    {
        assert(handles[i]->GetID() == ~0u && !handles[i]->bAssumeSuccess);
        assert(handles[i]->eState == BSSoundHandle::ASSUMED_STATE_INITIALIZED);
        for (unsigned j = 0; j < i; ++j)
            assert(handles[i] != handles[j]);
    }

    static_assert(offsetof(Station, station) + offsetof(RadioConversation, state) == 0x10);
    BSSoundHandle::CompletionCallback callback = FalloutRadio_SoundCompletionCallback;
    Station stations[2];
    for (auto& entry : stations)
    {
        entry.savedFormID = 0x12345678;
        entry.station.nextUpdate = 0xfedcba98;
        entry.station.signal = 0x11;
        entry.station.targetSignal = 0x22;
        entry.station.padding[0] = 0x33;
        entry.station.padding[1] = 0x44;
        entry.station.flags = 0xabcdef12;
    }
    stations[0].station.state = -23;
    stations[1].station.state = 0x42123456;
    unsigned char expected[sizeof(stations)];
    std::memcpy(expected, stations, sizeof(expected));
    callback(nullptr, true);
    callback(nullptr, false);
    for (unsigned i = 0; i < 2; ++i)
    {
        callback(&stations[i], true);
        assert(!std::memcmp(stations, expected, sizeof(expected)));
        callback(&stations[i], false);
        const int completed = 1;
        std::memcpy(expected + i * sizeof(Station) + 0x10, &completed, sizeof(completed));
        assert(!std::memcmp(stations, expected, sizeof(expected)));
    }

    auto& enabled = BSAudio::QInstance()->bAudioEnabled;
    enabled = false;
    stations[0].station.state = 5;
    DAT_011dd0a0.SetCompletionCallback(callback, &stations[0]);
    assert(stations[0].station.state == 1); // Disabled: synchronous even for an invalid ID.
    Expect({});
    constexpr unsigned id = 0x80001234;
    DAT_011dd0d8.iSoundID = id;
    stations[0].station.state = 6;
    DAT_011dd0d8.SetCompletionCallback(callback, &stations[0]);
    Expect({{RegisterCompletion, id}});
    assert(registeredCallback == callback && registeredContext == &stations[0] && stateAtRegistration == 1);

    enabled = true;
    stations[1].station.state = 7;
    DAT_011dd0a0.SetCompletionCallback(callback, &stations[1]);
    Expect({});
    DAT_011dd0d8.SetCompletionCallback(callback, &stations[1]);
    Expect({{RegisterCompletion, id}});
    assert(registeredCallback == callback && registeredContext == &stations[1] && stateAtRegistration == 7);
    registeredCallback(registeredContext, true);
    assert(stations[1].station.state == 7);
    registeredCallback(registeredContext, false);
    assert(stations[1].station.state == 1);

    enabled = false;
    DAT_011dd0d8.SetCompletionCallback(nullptr, nullptr);
    Expect({{RegisterCompletion, id}});
    assert(!registeredCallback && !registeredContext && DAT_011dd0d8.GetID() == id);
    DAT_011dd0d8.iSoundID = ~0u;
}

static void CheckFinishTimer()
{
    struct Case { unsigned now, elapsed; int state; unsigned start; bool reset; };
    const Case cases[] = {
        {100, 100, 2, 0, false}, {0xfffffff0, 3, 4, 0xffffffed, false},
        {3, 0xfffffff0, 2, 0, true}, {100, 10, 0, 0, true}, {100, 10, -1, 0, true},
    };
    for (auto test : cases)
    {
        BSAudio::QInstance()->SynchTimer.m_uiValueAt00 = test.now;
        Station station;
        auto& radio = station.station;
        auto* active = radio.conversation = new Conversation;
        auto* queued = radio.nextConversation = new Conversation;
        radio.state = test.state;
        radio.nextUpdate = test.elapsed;
        radio.flags = 0xab123456;
        station.FinishLoadGame(nullptr);
        assert(radio.nextUpdate == test.start && radio.state == (test.reset ? 1 : test.state));
        assert(radio.conversation == (test.reset ? nullptr : active));
        assert((FnvMemory::Size(active) == 0) == test.reset);
        assert(radio.nextConversation == queued && FnvMemory::Size(queued) && radio.flags == 0xab123456);
    }
    Expect({});
}

static void PrepareReceiver(Receiver& receiver, unsigned id)
{
    receiver.form = nullptr;
    MarkSounds(receiver);
    receiver.sound.iSoundID = id;
    receiver.secondarySound.iSoundID = id + 1;
    receiver.active = 1;
    receiver.playing = 0x82;
    receiver.unk1e = 0x43;
    receiver.changed = 0xfe;
}

static void CheckFinishReceivers()
{
    static_assert(offsetof(TESObjectREFR, data) == 0x20 && offsetof(TESObjectACTI, m_pTalkingActivator) == 0x84);
    // Only the production base-object, type and talking-activator reads touch these images.
    enum Input { NoForm, NoBase, MissingTemplate, HasTemplate, Other };
    for (auto input : {NoForm, NoBase, MissingTemplate, HasTemplate, Other})
    {
        alignas(TESObjectREFR) unsigned char reference[sizeof(TESObjectREFR)]{};
        alignas(TESObjectACTI) unsigned char base[sizeof(TESObjectACTI)]{};
        auto* ref = reinterpret_cast<TESObjectREFR*>(reference);
        auto* object = reinterpret_cast<TESBoundObject*>(base);
        Receiver receiver;
        PrepareReceiver(receiver, 10);
        if (input != NoForm) receiver.form = ref;
        if (input != NoBase) std::memcpy(reference + 0x20, &object, sizeof(object));
        base[4] = input == Other ? 0x16 : 0x15;
        // A non-null +7C cannot substitute for +84.
        std::memcpy(base + (input == HasTemplate ? 0x84 : 0x7c), &ref, sizeof(ref));
        unsigned char before[sizeof(receiver)];
        std::memcpy(before, &receiver, sizeof(before));
        RadioConversation radio;
        radio.receivers.GetItem() = &receiver;
        radio.FinishLoadGame(nullptr);
        assert(radio.receivers.GetItem() == &receiver && !radio.receivers.GetNext());
        if (input == HasTemplate || input == Other)
        {
            Expect({});
            assert(!std::memcmp(before, &receiver, sizeof(before)));
        }
        else
        {
            Expect({{Stop, 10}, {Release, 10}, {Stop, 11}, {Release, 11}});
            assert(receiver.sound.GetID() == ~0u && receiver.secondarySound.GetID() == ~0u);
            assert(receiver.sound.eState == BSSoundHandle::ASSUMED_STATE_STOPPED);
            assert(receiver.secondarySound.eState == BSSoundHandle::ASSUMED_STATE_STOPPED);
            assert(receiver.sound.bAssumeSuccess && !receiver.secondarySound.bAssumeSuccess);
            assert(!receiver.active && receiver.playing == 0x82 && receiver.unk1e == 0x43 && receiver.changed == 0xfe);
            assert(receiver.form == (input == NoForm ? nullptr : ref));
        }
    }
}

static void CheckApplyLoadBuffer()
{
    BGSLoadGameBuffer reader;
    Station first, second;
    Receiver a, b, ignored;
    PrepareReceiver(a, 20);
    PrepareReceiver(b, 30);
    PrepareReceiver(ignored, 50);
    auto* current = &a;
    auto* trailing = &ignored;
    auto& links = first.station.receivers;
    links.AddHead(trailing);
    links.AddHead(current);
    links.AddHead(current);
    links.GetNext()->GetItem() = nullptr; // Ends this receiver walk, not the station walk.
    second.station.receivers.GetItem() = &b;
    first.station.state = second.station.state = 3;
    first.station.nextUpdate = 90;
    second.station.nextUpdate = 80;
    BSAudio::QInstance()->SynchTimer.m_uiValueAt00 = 100;

    auto& stations = DAT_011dd554;
    auto* one = &first;
    auto* two = &second;
    stations.AddHead(two);
    stations.AddHead(one);
    stations.AddHead(one);
    stations.GetItem() = nullptr; // A null station head is removed and its successor processed.
    DAT_011dd434 = true;
    DAT_011dd42c = reinterpret_cast<unsigned>(&first);
    FalloutRadio::ApplyLoadBuffer(&reader);
    Expect({{Stop, 20}, {Release, 20}, {Stop, 21}, {Release, 21},
            {Stop, 30}, {Release, 30}, {Stop, 31}, {Release, 31},
            {Begin}, {SetRadio, 1}, {Play, MEDIATYPE_MEDIA_RADIO}, {End}, {Pipboy, 1}});
    assert(stations.GetItem() == one && stations.GetNext()->GetItem() == two && !stations.GetNext()->GetNext());
    assert(first.station.nextUpdate == 10 && second.station.nextUpdate == 20 && DAT_011dd42c);
    assert(!a.active && !b.active && ignored.active && ignored.sound.GetID() == 50);
    assert(ignored.secondarySound.GetID() == 51 && links.GetNext()->GetNext()->GetItem() == trailing);
    stations.RemoveAll();

    // Disabling clears the current station before the conditional Pip-Boy update.
    DAT_011dd434 = false;
    DAT_011dd5bc.iSoundID = 40;
    DAT_011dd638.iSoundID = 41;
    FalloutRadio::ApplyLoadBuffer(&reader);
    Expect({{Query}, {Stop, 40}, {Release, 40}, {Stop, 41}, {Release, 41}});
    assert(!DAT_011dd42c && !reader.iBufferPosition);
}

int main()
{
    assert(FnvMemory::Initialize());
    BGSSaveLoadFormIDMap map(1); // Force collisions in both directions, including index zero.
    game.pFormIDMap = &map;
    assert(game.GetFormIDMap() == &map && map.iCurrentIndex == 1);
    CheckEmptyBuffer();
    CheckRecord(0, 0, 0, 0, 0);
    constexpr unsigned first = 0x02030405, second = 0xfe123456;
    CheckRecord(first, 0, 0, 1, first);
    CheckRecord(second, 0, 0, 2, second);
    CheckRecord(first, 0, 0, 1, first);
    CheckRecord(0xff123456, 0x92, 0x34, 0x56, 0xff123456);
    CheckRecord(0xff7fffff, 0xff, 0xff, 0xff, 0xff7fffff);
    CheckRecord(0xff800001, 0x80, 0, 1, 0xff000001); // Bit 23 is the dynamic tag, not payload.
    assert(map.iCurrentIndex == 3);
    assert(map.GetFormID(1) == first && map.GetFormID(2) == second);
    assert(map.FormIDToIndexMap.m_kItemCount.m_uiCount == 3);
    assert(map.IndexToFormIDMap.m_kItemCount.m_uiCount == 3);
    CheckStation(first, second);
    CheckDialogue();
    static_assert(offsetof(BSAudio, SynchTimer) == 0x14);
    alignas(BSAudio) unsigned char audio[sizeof(BSAudio)]{};
    DAT_011f6d98 = reinterpret_cast<BSAudio*>(audio);
    CheckSoundCompletion();
    CheckFinishTimer();
    CheckFinishReceivers();
    CheckApplyLoadBuffer();
    DAT_011f6d98 = nullptr;

    map.Clear();
    assert(map.iCurrentIndex == 1 && !map.GetFormID(1) && !map.GetFormID(2));
    const unsigned char stale[] = {0, 0, 2, '|', 0x81, '|', 0x42, '|', 0x7c, '|', 0xfe, '|'};
    CheckLoad(stale, 0, true);
    CheckRecord(0, 0, 0, 0, 0);
    CheckRecord(second, 0, 0, 1, second);
    assert(map.iCurrentIndex == 2 && !warnings);
    game.pFormIDMap = nullptr;
}
