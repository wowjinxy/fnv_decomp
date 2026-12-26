#include "DialogueItem.h"
#include <cstddef>

static_assert(sizeof(DialogueItem) == 7 * sizeof(void*));
static_assert(offsetof(DialogueItem, pSpeaker) == 6 * sizeof(void*));

// 0083C4D0 constructs the embedded list before clearing the five fields.
DialogueItem::DialogueItem()
{
    pInfo = nullptr;
    pTopic = nullptr;
    pQuest = nullptr;
    pSpeaker = nullptr;
    pCurrentResponse = nullptr;
}
