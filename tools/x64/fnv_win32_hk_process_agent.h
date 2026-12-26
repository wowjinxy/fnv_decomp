#pragma once
#include <cstddef>

class hkpAgentNnEntry;
class hkpContactMgr;
class hkpProcessCollisionInput;
struct hkpProcessCollisionOutput;

namespace ProcessAgentCFEDD0 {
    // All nine PC callers pass four words. The processor itself fetches the
    // contact manager from entry+8, including when transformed bodies are used.
    extern "C" void __cdecl hkAgentNnMachine_ProcessAgent(hkpAgentNnEntry* entry,
        const hkpProcessCollisionInput& input, hkpProcessCollisionOutput& output,
        hkpContactMgr* manager);

}
