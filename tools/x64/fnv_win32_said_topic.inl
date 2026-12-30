#include "fnv_win32_topic_result.h"

extern unsigned DAT_011a39c4, DAT_011e035c;
extern signed char DAT_011e0360;
extern float g_f5920GameTime;

static_assert(offsetof(MobileObject, bTalkingActivator) == 0x81);
static_assert(offsetof(MobileObject, pTalkingActivator) == 0x6C);

// 00935A10
FnvSaidTopic::FnvSaidTopic(TESTopicInfo* topic, unsigned packed, float time)
    : info(topic), stamp(packed), gameTime(time) {}

// 00935920: sign extend the minute byte before merging it into the stamp.
void MobileObject::RememberSaidTopic(TESTopicInfo* topic)
{
    const unsigned stamp = (DAT_011a39c4 << 9) | static_cast<unsigned>(DAT_011e0360) | (DAT_011e035c << 13);
    auto* record = new FnvSaidTopic(topic, stamp, g_f5920GameTime);
    TESObjectREFR* target = bTalkingActivator ? pTalkingActivator : this;
    target->m_Extra.AddSaidTopic(record);
    target->MarkAsModified(0x80000000u);
}
