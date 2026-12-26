#include "fnv_native_radio_lists.h"
#include "fnv_native_conversation.h"
#include <new>

// 008321C0 -> 00836030. The receiver list member destroys its nodes
// after the conversations have been released, not the receivers themselves.
FalloutRadio::RadioStationState::~RadioStationState()
{
    if (station.nextConversation != station.conversation)
        delete station.nextConversation;
    station.nextConversation = nullptr;
    delete station.conversation;
    station.conversation = nullptr;
}

// PC scalar deleting destructors 00832160 and 00832190. The receiver
// destructor destroys its two handles in reverse order. Stop and Release
// are explicitly called by RefreshRadioReceivers, not by the destructor.
void* FalloutRadio::RadioStationState::FalloutRadio_FORadioStation_ScalarDtor(bool release)
{
    this->~RadioStationState();
    if (release)
        ::operator delete(this);
    return this;
}

void* FalloutRadio::RadioReceiver::FalloutRadio_FORadioReceiver_ScalarDtor(bool release)
{
    this->~RadioReceiver();
    if (release)
        ::operator delete(this);
    return this;
}
