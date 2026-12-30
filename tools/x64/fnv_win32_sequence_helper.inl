#include "fnv_win32_sequence_helper.h"

namespace FnvStartup { extern const NiRTTI NiObjectNETRTTI; }
const NiRTTI NiSequenceStreamHelper::ms_RTTI("NiSequenceStreamHelper", &FnvStartup::NiObjectNETRTTI);

// @fnv 0x00a47380
NiObject* __cdecl NiSequenceStreamHelper_CreateObject()
{
    return new NiSequenceStreamHelper;
}
