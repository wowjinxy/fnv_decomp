#include "fnv_native_conversation.h"
#include "DialogueItem.h"
#include <new>

// 0083B8D0 followed by the embedded list destructor (0046FFB0).
Conversation::~Conversation() { ClearList(); }

// 0083B930 repeatedly removes the head. A node does not own the item.
void Conversation::ClearList()
{
    while (!lDialogueItems.IsEmpty())
    {
        delete lDialogueItems.GetItem();
        lDialogueItems.RemoveHead();
    }
    pCurrentItem = nullptr;
}

// 005C90D0 calls 00401030 after the dialogue item destructor.
void DialogueItem::operator delete(void* item) { ::operator delete(item); }
