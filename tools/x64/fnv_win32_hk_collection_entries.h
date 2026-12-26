#pragma once
#include "fnv_win32_hk_list_entries.h"
#include "fnv_win32_hk_pairprocess.h"
struct FourByteState;
struct A1Rec;
class hkVector4;
class hkpAgentData;
namespace hkpCollectionCollectionAgent3 {
hkpAgentData* __cdecl process_00d35770(const AgentSubtypeMarker&, FourByteState*, hkpAgentData*,
                                      hkVector4*, WorldOperationEntry&);
}
int __cdecl hkpCollectionAgent3_process(A1Rec*, int, int, int, int);
