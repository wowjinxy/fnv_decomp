// Compiled by test_radio_shutdown.py with the production list and refresh
// bodies. Only count playback calls and dialogue item destruction here.
#include <cassert>
#include "fnv_native_conversation_cleanup.inl"
#include "fnv_native_radio_cleanup.inl"
#include "fnv_native_radio_shutdown.inl"
#include "radio_test_inputs.inl"

unsigned char DAT_011dd436;
BSSimpleList<RadioStationPtr> DAT_011dd554;
BSSimpleList<RadioReceiverPtr> DAT_011dd58c;
BSSimpleList<unsigned> DAT_011dd59c;

static int stops, releases, handles, items;
BSSoundHandle::BSSoundHandle() { ++handles; }
BSSoundHandle::~BSSoundHandle() { --handles; }
bool BSSoundHandle::Stop() { ++stops; return true; }
bool BSSoundHandle::Release() { ++releases; return true; }
DialogueItem::DialogueItem() { ++items; }
DialogueItem::~DialogueItem() { --items; }
Conversation::Conversation(Character*, PlayerCharacter*, TESTopic*) : pCurrentItem(nullptr) {}

static Conversation* MakeConversation()
{
    auto* result = new Conversation(nullptr, nullptr, nullptr);
    for (int i = 0; i < 3; ++i)
    {
        auto* item = new DialogueItem;
        result->lDialogueItems.AddTail(item);
    }
    result->pCurrentItem = result->lDialogueItems.GetNext();
    return result;
}

int main()
{
    unsigned zero = 0, a = 7, b = 42;
    auto& ids = DAT_011dd59c;
    assert(ids.IsInList(zero));
    ids.SetItem(a);
    ids.SetItem(zero);
    ids.Remove(zero);
    assert(ids.GetItem() == a);
    ids.AddTail(b);
    ids.AddTail(a);
    ids.Remove(b);
    assert(ids.GetNext()->GetItem() == a && !ids.GetNext()->GetNext());
    ids.Remove(ids.GetItem());
    assert(ids.GetItem() == a && !ids.GetNext());
    ids.AddTail(b);

    auto* station = new FalloutRadio::RadioStationState{};
    auto* inactive = new FalloutRadio::RadioReceiver{};
    auto* active = new FalloutRadio::RadioReceiver{};
    active->active = 1;
    station->station.conversation = MakeConversation();
    station->station.nextConversation = MakeConversation();
    DAT_011dd554.AddHead(station);
    DAT_011dd58c.AddTail(active);
    DAT_011dd58c.AddTail(inactive);
    station->receivers.AddTail(inactive);
    station->receivers.AddTail(active);
    station->receivers.AddTail(inactive);
    FalloutRadio::RefreshRadioReceivers(false);
    assert(handles == 2 && stops == 2 && releases == 2);
    assert(station->receivers.GetItem() == active && !station->receivers.GetNext());
    assert(DAT_011dd58c.GetItem() == active && !DAT_011dd58c.GetNext());
    assert(items == 6 && !DAT_011dd436);
    FalloutRadio_Shutdown();
    assert(DAT_011dd436 && !items && !handles && stops == 3 && releases == 3);
    assert(ids.IsEmpty() && DAT_011dd554.IsEmpty() && DAT_011dd58c.IsEmpty());
    FalloutRadio_Shutdown();
    assert(stops == 3 && releases == 3);

    // Direct station destruction, not the separate shutdown pre-clear.
    station = new FalloutRadio::RadioStationState{};
    station->station.conversation = station->station.nextConversation = MakeConversation();
    station->FalloutRadio_FORadioStation_ScalarDtor(true);
    assert(!items);
}
