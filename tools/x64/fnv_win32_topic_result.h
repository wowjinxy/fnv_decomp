#pragma once
#include <stddef.h>

class TESTopicInfo;

// 00935A10: the 0x73 list stores records, not bare topic pointers.
struct FnvSaidTopic {
    TESTopicInfo* info;
    unsigned stamp;
    float gameTime;
    FnvSaidTopic(TESTopicInfo* topic, unsigned packed, float time);
};
static_assert(sizeof(FnvSaidTopic) == 12 && offsetof(FnvSaidTopic, gameTime) == 8);
