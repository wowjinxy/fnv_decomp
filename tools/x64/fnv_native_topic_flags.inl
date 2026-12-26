#include "TESTopic.h"
#include "TESTopicInfo.h"
#include <cstddef>

#ifndef _WIN64
static_assert(offsetof(TESTopic, m_Data) + offsetof(DialogueTopicData, cFlags) == 0x25);
static_assert(offsetof(TESTopicInfo, m_Data) + offsetof(TopicInfoData, flags) == 0x25);
#endif

// 00619DF0 tests the same bit in two distinct records on Win32.
bool TESTopic::IsRemappedRumors() const { return static_cast<bool>(m_Data.cFlags & 1); }
bool TESTopic::IsRemappedRumors() { return static_cast<bool>(m_Data.cFlags & 1); }
bool TESTopicInfo::IsGoodbye() { return static_cast<bool>(m_Data.flags & 1); }

// 00579200, not the goodbye bit, controls result script timing.
bool TESTopicInfo::IsRunImmediately() { return static_cast<bool>(m_Data.flags & 8); }
