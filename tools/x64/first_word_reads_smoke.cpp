#include <cassert>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <new>
#include "fnv_native_allocator.h"
#include "BSSimpleListReads.inl"
#include "BSSimpleListRadio.inl"
#include "FalloutRadioLists.h"
#include "Conversation.h"
#include "DialogueItem.h"
#include "DialogueResponse.h"
#include "InventoryStackRecord.h"
#include "BSSoundHandle.h"

// Record the exact order and multiplicity of non-null releases without
// allocating in the observer. Every call still reaches the game allocator.
namespace ProbeMemory
{
using FnvMemory::Allocate;
static void* events[16];
static int count = -1;

void Free(void* p) noexcept
{
    if (p && count >= 0)
    {
        if (count < 16)
            events[count] = p;
        ++count;
    }
    FnvMemory::Free(p);
}

void Begin() { count = 0; }
void Expect(std::initializer_list<const void*> expected)
{
    assert(expected.size() <= 16 && count == static_cast<int>(expected.size()));
    int i = 0;
    for (auto* p : expected)
        assert(events[i++] == p && !FnvMemory::Size(p));
    count = -1;
}
}

#define FnvMemory ProbeMemory
#include "fnv_native_global_new.cpp"
#undef FnvMemory

// No current station in the sync fixture. A pause must not request playback.
class TESSound;
unsigned int DAT_011dd42c = 0;
void __cdecl FalloutRadio_UpdateStation(FalloutRadio::RadioStationState*) { assert(false); }
#include "accessor_bodies.inl"

static_assert(sizeof(BSSoundHandle) == 12 && offsetof(BSSoundHandle, iSoundID) == 0);
static_assert(sizeof(InventoryStackRecord) == 12 && offsetof(InventoryStackRecord, pExtraObjectList) == 0);
using Receiver = FalloutRadio::RadioReceiver;
static_assert(sizeof(Receiver) == 0x20 && offsetof(Receiver, form) == 0);
static_assert(offsetof(Receiver, sound) == 4 && offsetof(Receiver, secondarySound) == 0x10);
static_assert(offsetof(Receiver, active) == 0x1c && offsetof(Receiver, playing) == 0x1d);
static_assert(offsetof(Receiver, unk1e) == 0x1e && offsetof(Receiver, changed) == 0x1f);

// Observe calls at the handle boundary, including repeated requests for the
// same sound. Do not open the audio device or let the first Release mask them.
namespace ProbeSound
{
static const BSSoundHandle* expected;
static unsigned calls;
static unsigned char shutdown;

void Begin(const Receiver* receiver, bool shuttingDown)
{
    expected = receiver ? &receiver->sound : nullptr;
    calls = 0;
    shutdown = shuttingDown;
}

void Record(const BSSoundHandle* handle, bool release)
{
    assert(handle == expected && DAT_011dd436 == shutdown);
    assert((calls & 1u) == release); // Stop then Release, even if Stop failed.
    ++calls;
}
}

bool BSSoundHandle::Stop() { ProbeSound::Record(this, false); return false; }
bool BSSoundHandle::Release() { ProbeSound::Record(this, true); return true; }

static void CheckRadioSync()
{
    assert(!DAT_011dd424 && !DAT_011dd428 && !DAT_011dd434 && !DAT_011dd435);
    assert(!DAT_011dd436 && !DAT_011dd437 && !DAT_011dd43c && !DAT_011dd440);
    assert(!std::strcmp(DAT_0107ce14, "AMLRadio"));
    auto& pending = FalloutRadio::ms_uiRadioSyncFlags;
    assert(!pending && !DAT_011dd42c);
    DAT_011dd43c = 0x12345678u; // Flags already consumed by the current update.
    constexpr unsigned high = 0xa5a5a5a4u;
    for (unsigned low = 0; low < 4; ++low)
    {
        pending = high | low;
        FalloutRadio_RadioSynchPaused();
        assert(pending == (high | 1u));
        pending = high | low;
        FalloutRadio::RadioSynchUnPaused();
        assert(pending == (high | 2u));
        assert(DAT_011dd43c == 0x12345678u && !DAT_011dd42c);
    }
    pending = DAT_011dd43c = 0;
}

template<class T>
static void CheckRadioList()
{
    T first{}, second{};
    BSSimpleList<T*> head, tail;
    assert(head.IsEmpty() && head.GetNext() == nullptr);
    assert(&head.GetItem() == &head.m_item && head.GetItem() == nullptr);
    head.GetItem() = &first;
    assert(!head.IsEmpty() && head.m_item == &first);

    tail.GetItem() = &second;
    head.m_pkNext = &tail;
    assert(head.GetItem() == &first && head.GetNext() == &tail);
    head.GetItem() = nullptr;
    assert(!head.IsEmpty() && head.GetNext()->GetItem() == &second);
    head.m_pkNext = nullptr; // The stack tail is not owned by head.
    assert(head.IsEmpty() && tail.GetItem() == &second);
}

static void CheckRadioHeads()
{
    auto& stations = DAT_011dd554;
    auto& receivers = DAT_011dd58c;
    auto& discovered = DAT_011dd59c;
    assert(stations.IsEmpty() && receivers.IsEmpty() && discovered.IsEmpty());
    FalloutRadio::RadioStationState station{};
    FalloutRadio::RadioReceiver receiver{};
    receiver.active = 1;
    station.station.receivers.GetItem() = &receiver;
    stations.GetItem() = &station;
    receivers.GetItem() = &receiver;
    discovered.GetItem() = 0xf1234567u;
    stations.m_pkNext = new BSSimpleList<FalloutRadio::RadioStationState*>();
    stations.GetNext()->GetItem() = &station;
    receivers.m_pkNext = new BSSimpleList<FalloutRadio::RadioReceiver*>();
    receivers.GetNext()->GetItem() = &receiver;
    discovered.m_pkNext = new BSSimpleList<unsigned int>();
    discovered.GetNext()->GetItem() = 73;
    stations.RemoveAll();
    assert(stations.IsEmpty() && receivers.GetNext()->GetItem() == &receiver);
    receivers.RemoveAll();
    assert(receivers.IsEmpty() && station.station.receivers.GetItem()->active == 1);
    assert(discovered.GetItem() == 0xf1234567u && discovered.GetNext()->GetItem() == 73);
    discovered.RemoveAll();
    assert(discovered.IsEmpty());
}

static void CheckFreshHandle(const BSSoundHandle& handle)
{
    assert(handle.GetID() == 0xffffffffu && !handle.bAssumeSuccess);
    assert(handle.eState == BSSoundHandle::ASSUMED_STATE_INITIALIZED);
}

static void CheckReceiverLifetime()
{
    for (bool freeStorage : {false, true})
    {
        void* storage = ::operator new(sizeof(Receiver));
        assert(FnvMemory::Size(storage) >= sizeof(Receiver));
        // Inspect raw bytes, not the uninitialized pointer or flag values.
        auto* bytes = static_cast<volatile unsigned char*>(storage);
        for (unsigned i = 0; i < sizeof(Receiver); ++i)
            bytes[i] = static_cast<unsigned char>(0x80 + i);
        auto* receiver = ::new (storage) Receiver;
        CheckFreshHandle(receiver->sound);
        CheckFreshHandle(receiver->secondarySound);
        for (unsigned i = 0; i < 4; ++i)
        {
            assert(bytes[i] == 0x80 + i);
            assert(bytes[0x1c + i] == 0x9c + i);
        }

        if (freeStorage)
            delete receiver;
        else
        {
            receiver->~Receiver();
            assert(FnvMemory::Size(storage) >= sizeof(Receiver));
            ::operator delete(storage); // Lifetime ended, storage still owned here.
        }
        assert(!FnvMemory::Size(storage));
    }
}

static void CheckReceiverLookup()
{
    auto& active = DAT_011dd58c;
    FalloutRadio::RadioStationState station{};
    auto& aliases = station.station.receivers;
    Receiver* missing = nullptr;
    assert(active.IsEmpty() && active.IsInList(missing));
    assert(!FalloutRadio::GetActiveReceiver(nullptr));

    unsigned tokens[2]{};
    auto* key = reinterpret_cast<TESObjectREFR*>(&tokens[0]);
    auto* other = reinterpret_cast<TESObjectREFR*>(&tokens[1]);
    auto* first = new Receiver;
    auto* second = new Receiver;
    first->form = second->form = key;
    first->active = 0;
    second->active = 1;
    active.AddHead(second);
    active.AddHead(first);
    aliases.AddHead(first);
    aliases.AddHead(first);
    aliases.AddHead(second);

    auto* match = FalloutRadio::GetActiveReceiver(key);
    assert(match == first && !FalloutRadio::GetActiveReceiver(other));
    match->playing = 1;
    assert(aliases.GetNext()->GetItem()->playing == 1);
    second->form = nullptr;
    assert(FalloutRadio::GetActiveReceiver(nullptr) == second);
    second->form = other;
    assert(FalloutRadio::GetActiveReceiver(other) == second);

    auto* promoted = active.GetNext();
    auto* middle = aliases.GetNext();
    auto* tail = middle->GetNext();
    assert(FnvMemory::Size(promoted) && FnvMemory::Size(middle) && FnvMemory::Size(tail));
    active.Remove(active.GetItem());
    assert(!FnvMemory::Size(promoted) && active.GetItem() == second && !active.GetNext());
    assert(!FalloutRadio::GetActiveReceiver(key) && aliases.IsInList(first));
    aliases.Remove(first);
    assert(!FnvMemory::Size(middle) && aliases.GetNext() == tail && FnvMemory::Size(tail));
    assert(aliases.IsInList(first) && aliases.GetItem() == second);
    aliases.Remove(first);
    assert(!FnvMemory::Size(tail) && !aliases.GetNext() && !aliases.IsInList(first));
    aliases.Remove(first);
    aliases.Remove(missing);
    assert(aliases.GetItem() == second && active.GetItem() == second);
    aliases.RemoveHead();
    active.Remove(active.GetItem());
    assert(aliases.IsEmpty() && active.IsEmpty());
    assert(FnvMemory::Size(first) && FnvMemory::Size(second));
    delete first;
    delete second;
    assert(!FnvMemory::Size(first) && !FnvMemory::Size(second));
}

static void CheckConversationCleanup()
{
    Conversation dialogue;
    auto* item = new DialogueItem;
    auto* response = new DialogueResponse;
    response->cText = "Dialogue";
    response->cVoice = "Radio.wav";
    auto* text = response->cText.pString;
    auto* voice = response->cVoice.pString;

    // Both lists have an empty inline slot followed by a live node.
    item->lResponses.AddHead(response);
    item->lResponses.AddHead(response);
    item->lResponses.GetItem() = nullptr;
    auto* responseLink = item->pCurrentResponse = item->lResponses.GetNext();
    dialogue.lDialogueItems.AddHead(item);
    dialogue.lDialogueItems.AddHead(item);
    dialogue.lDialogueItems.GetItem() = nullptr;
    auto* itemLink = dialogue.pCurrentItem = dialogue.lDialogueItems.GetNext();
    ProbeMemory::Begin();
    dialogue.ClearList();
    ProbeMemory::Expect({itemLink, responseLink, voice, text, response, item});
    assert(dialogue.lDialogueItems.IsEmpty() && !dialogue.pCurrentItem);
    ProbeMemory::Begin();
    dialogue.ClearList();
    ProbeMemory::Expect({});

    for (unsigned flags = 0; flags < 4; ++flags)
    {
        auto* owner = new Conversation;
        item = new DialogueItem;
        owner->lDialogueItems.AddHead(item);
        ProbeMemory::Begin();
        void* result = owner->FUN_00798450(flags);
        assert(result == owner);
        if (flags & 1)
            ProbeMemory::Expect({item, owner});
        else
        {
            ProbeMemory::Expect({item});
            assert(FnvMemory::Size(owner) >= sizeof(Conversation));
            ::operator delete(owner);
        }
    }
}

static void CheckStationCleanup()
{
    auto* receiver = new Receiver;
    DAT_011dd58c.AddHead(receiver);
    for (bool alias : {false, true})
    {
        auto* owner = new FalloutRadio::RadioStationState;
        auto& radio = owner->station;
        auto* current = radio.conversation = new Conversation;
        auto* next = radio.nextConversation = alias ? current : new Conversation;
        radio.receivers.AddHead(receiver);
        radio.receivers.AddHead(receiver);
        auto* link = radio.receivers.GetNext();
        ProbeMemory::Begin();
        delete owner;
        if (alias)
            ProbeMemory::Expect({current, link, owner});
        else
            ProbeMemory::Expect({next, current, link, owner});
        assert(DAT_011dd58c.GetItem() == receiver && FnvMemory::Size(receiver));
    }
    DAT_011dd58c.RemoveHead();
    delete receiver;
}

static void CheckStationRemoval()
{
    auto& stations = DAT_011dd554;
    assert(stations.IsEmpty());
    auto* a = new FalloutRadio::RadioStationState;
    auto* b = new FalloutRadio::RadioStationState;
    auto* c = new FalloutRadio::RadioStationState;
    stations.AddHead(c);
    stations.AddHead(b);
    stations.AddHead(a);
    auto* middle = stations.GetNext();
    auto* tail = middle->GetNext();
    ProbeMemory::Begin();
    stations.Remove(middle->GetItem()); // The key aliases the link being deleted.
    ProbeMemory::Expect({middle});
    assert(stations.GetItem() == a && stations.GetNext() == tail && FnvMemory::Size(tail));
    assert(tail->GetItem() == c && !tail->GetNext() && FnvMemory::Size(b));
    ProbeMemory::Begin();
    stations.Remove(stations.GetItem());
    assert(stations.GetItem() == c && !stations.GetNext());
    stations.Remove(stations.GetItem());
    ProbeMemory::Expect({tail});
    assert(stations.IsEmpty() && FnvMemory::Size(a) && FnvMemory::Size(c));
    delete a;
    delete b;
    delete c;
}

static void CheckRadioShutdown()
{
    auto& stations = DAT_011dd554;
    auto& receivers = DAT_011dd58c;
    auto& ids = DAT_011dd59c;
    assert(stations.IsEmpty() && receivers.IsEmpty() && ids.IsEmpty() && !DAT_011dd436);
    auto* a = new FalloutRadio::RadioStationState;
    auto* b = new FalloutRadio::RadioStationState;
    auto* current = a->station.conversation = new Conversation;
    auto* queued = a->station.nextConversation = new Conversation;
    stations.AddHead(b);
    stations.AddHead(a);
    auto* stationLink = stations.GetNext();
    unsigned value = 11;
    ids.AddHead(value);
    ++value;
    ids.AddHead(value);
    auto* idLink = ids.GetNext();

    auto* active = new Receiver;
    auto* inactive = new Receiver;
    auto* unlisted = new Receiver;
    active->active = unlisted->active = 1;
    inactive->active = 0;
    receivers.AddHead(unlisted);
    receivers.AddHead(inactive);
    receivers.AddHead(active);
    auto* inactiveLink = receivers.GetNext();
    auto* unlistedLink = inactiveLink->GetNext();
    auto& borrowed = a->station.receivers;
    borrowed.AddHead(active);
    borrowed.AddHead(inactive);
    borrowed.AddHead(inactive);
    auto* firstLink = borrowed.GetNext();
    auto* secondLink = firstLink->GetNext();
    b->station.receivers.AddHead(inactive);

    ProbeSound::Begin(inactive, false);
    ProbeMemory::Begin();
    FalloutRadio::RefreshRadioReceivers(false);
    ProbeMemory::Expect({inactiveLink, firstLink, secondLink, inactive});
    assert(ProbeSound::calls == 6 && !DAT_011dd436);
    assert(borrowed.GetItem() == active && !borrowed.GetNext() && b->station.receivers.IsEmpty());
    assert(receivers.GetItem() == active && receivers.GetNext() == unlistedLink);
    assert(unlistedLink->GetItem() == unlisted && !unlistedLink->GetNext());

    // PC 832010 explicitly frees the current conversation before station
    // destruction, unlike deleting a station directly (CheckStationCleanup).
    ProbeSound::Begin(active, true);
    ProbeMemory::Begin();
    FalloutRadio_Shutdown();
    ProbeMemory::Expect({unlistedLink, active, unlisted, current, queued, a, b, stationLink, idLink});
    assert(ProbeSound::calls == 2 && DAT_011dd436 == 1);
    assert(stations.IsEmpty() && receivers.IsEmpty() && ids.IsEmpty());
    ProbeSound::Begin(nullptr, true);
    ProbeMemory::Begin();
    FalloutRadio_Shutdown();
    ProbeMemory::Expect({});
    assert(!ProbeSound::calls && DAT_011dd436 == 1);
    assert(stations.IsEmpty() && receivers.IsEmpty() && ids.IsEmpty());
}

static void CheckMenuTopic()
{
    for (bool borrowed : {false, true})
    {
        auto* topic = new FUN_0083dec0;
        topic->remappedRumor = borrowed;
        topic->Set("Topic", 0);
        auto* title = topic->pString;
        auto* first = new DialogueResponse;
        auto* second = new DialogueResponse;
        first->cText = "Response";
        second->cVoice = "Voice";
        auto* text = first->cText.pString;
        auto* voice = second->cVoice.pString;
        topic->responses.AddHead(second);
        topic->responses.AddHead(first);
        auto* link = topic->responses.GetNext();
        ProbeMemory::Begin();
        delete topic;
        if (borrowed)
        {
            ProbeMemory::Expect({link, title, topic});
            assert(FnvMemory::Size(first) && FnvMemory::Size(second));
            assert(!std::strcmp(first->cText.pString, "Response") && !std::strcmp(second->cVoice.pString, "Voice"));
            ProbeMemory::Begin();
            delete first;
            delete second;
            ProbeMemory::Expect({text, first, voice, second});
        }
        else
            ProbeMemory::Expect({text, first, link, voice, second, title, topic});
    }
}

int main()
{
    assert(FnvMemory::Initialize());
    CheckRadioSync();
    CheckStationRemoval();
    CheckMenuTopic();
    CheckConversationCleanup();
    CheckStationCleanup();
    CheckReceiverLifetime();
    CheckReceiverLookup();
    CheckRadioHeads();
    CheckRadioHeads();
    CheckRadioList<FalloutRadio::RadioReceiver>();
    CheckRadioList<FalloutRadio::RadioStationState>();
    CheckRadioShutdown();

    InventoryStackRecord record;
    record.iNumber = -17;
    assert(record.GetExtraObjectList() == nullptr);
    auto* list = new BSSimpleList<ExtraDataList*>();
    record.pExtraObjectList = list;
    assert(record.GetExtraObjectList() == list);
    assert(record.iNumber == -17 && record.pContainerObj == nullptr);

    BSSoundHandle a, b;
    assert(a.GetID() == 0xffffffffu && a == b);
    a.iSoundID = 0x80000001u;
    a.bAssumeSuccess = true;
    a.eState = BSSoundHandle::ASSUMED_STATE_PLAYING;
    assert(a != b && !(a == b));
    assert(a == 0x80000001u && a != 1u);
    b.iSoundID = a.GetID();
    assert(a == b && !(a != b));
    assert(a.bAssumeSuccess && a.eState == BSSoundHandle::ASSUMED_STATE_PLAYING);
}
