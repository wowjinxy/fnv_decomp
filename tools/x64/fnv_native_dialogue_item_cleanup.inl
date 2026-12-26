#include "fnv_native_dialogue_selection.h"

// PC 0083C670 and 0083C720: free the response, then promote the next
// node. BSSimpleList::~BSSimpleList itself only owns nodes.
DialogueItem::~DialogueItem()
{
    while (!lResponses.IsEmpty())
    {
        delete lResponses.GetItem();
        lResponses.RemoveHead();
    }
}
