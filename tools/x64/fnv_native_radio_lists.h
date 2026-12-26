#pragma once

#include "BSSimpleList.h"
#include "FalloutRadio.h"
#include <cstddef>

extern unsigned char DAT_011dd436;
extern BSSimpleList<FalloutRadio::RadioStationState*> DAT_011dd554;
extern BSSimpleList<FalloutRadio::RadioReceiver*> DAT_011dd58c;
extern BSSimpleList<unsigned int> DAT_011dd59c;

#if defined(_M_IX86)
static_assert(sizeof(DAT_011dd554) == 8 && sizeof(DAT_011dd58c) == 8 && sizeof(DAT_011dd59c) == 8);
static_assert(offsetof(FalloutRadio::RadioStationState, station) == 4);
static_assert(offsetof(FalloutRadio::RadioStationState, receivers) == 0x1c);
static_assert(offsetof(FalloutRadio::RadioConversation, nextConversation) == 4);
static_assert(offsetof(FalloutRadio::RadioReceiver, secondarySound) == 0x10);
static_assert(offsetof(FalloutRadio::RadioReceiver, active) == 0x1c);
#endif
