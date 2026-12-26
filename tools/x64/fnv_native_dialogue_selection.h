#pragma once
#include "DialogueItem.h"

// 0083C8A0 leaves the current node unchanged if no item matches.
inline void SelectResponse(DialogueItem* item, DialogueResponse* response)
{
    for (auto* node = &item->lResponses; node && !node->IsEmpty(); node = node->GetNext())
        if (node->GetItem() == response)
        {
            item->pCurrentResponse = node;
            break;
        }
}
