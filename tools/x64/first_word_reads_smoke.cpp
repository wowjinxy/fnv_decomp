#include <cassert>
#include <cstddef>
#include "BSSimpleListReads.inl"
#include "FalloutRadio.h"
#include "InventoryStackRecord.h"
#include "BSSoundHandle.h"
#include "accessor_bodies.inl"

static_assert(sizeof(BSSoundHandle) == 12 && offsetof(BSSoundHandle, iSoundID) == 0);
static_assert(sizeof(InventoryStackRecord) == 12 && offsetof(InventoryStackRecord, pExtraObjectList) == 0);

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

int main()
{
    CheckRadioList<FalloutRadio::RadioReceiver>();
    CheckRadioList<FalloutRadio::RadioStationState>();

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
