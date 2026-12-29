#pragma once

class BSShaderAccumulator;
class NiRefObject;

// 011F95EC owns a reference; Get borrows it. 011F95F0 is a different slot.
extern "C" BSShaderAccumulator* DAT_011f95ec;
void __cdecl BSShaderManager_SetAccumulator(NiRefObject* value);

namespace FnvAccumulator {
BSShaderAccumulator* Get();
void ClearQueries(BSShaderAccumulator* accumulator);
}
