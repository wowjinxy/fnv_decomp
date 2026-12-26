#include "fnv_native_conversation.h"
#include "DialogueItem.h"

// 0083B9A0 and 0083B9F0 require a non-null item, not merely a node.
bool Conversation::Conversation_FirstItem()
{
    pCurrentItem = &lDialogueItems;
    return pCurrentItem->GetItem() != nullptr;
}

bool Conversation::Conversation_NextItem()
{
    if (pCurrentItem)
        pCurrentItem = pCurrentItem->GetNext();
    return pCurrentItem && pCurrentItem->GetItem();
}

DialogueItem* Conversation::GetCurrentItem()
{
    return pCurrentItem ? pCurrentItem->GetItem() : nullptr;
}

// 0083C8A0, also used on response lists. Neither path owns the cursor.
void Conversation::FUN_0083c8a0(DialogueItem* item)
{
    for (auto* node = &lDialogueItems; node && !node->IsEmpty(); node = node->GetNext())
        if (node->GetItem() == item)
        {
            pCurrentItem = node;
            break;
        }
}

bool DialogueItem::FUN_0083c7b0() { return SelectDefaultResponseList(); }
bool DialogueItem::NextResponse() { return NextResponse_0083c7e0(); }
DialogueResponse* DialogueItem::GetCurrentItem() { return GetActiveResponse(); }
