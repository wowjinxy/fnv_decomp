#include "DialogueItem.h"
#include <cstddef>

static_assert(offsetof(DialogueItem, pInfo) == 3 * sizeof(void*));
static_assert(offsetof(DialogueItem, pTopic) == 4 * sizeof(void*));
static_assert(offsetof(DialogueItem, pQuest) == 5 * sizeof(void*));

TESTopicInfo* DialogueItem::GetInfo() { return pInfo; } // 0084E3A0
TESTopic* DialogueItem::GetTopic() { return pTopic; }   // 0044EDB0
TESQuest* DialogueItem::GetQuest() { return pQuest; }   // 00825C00
