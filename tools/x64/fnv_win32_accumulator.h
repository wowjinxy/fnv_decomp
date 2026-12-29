#pragma once

class BSShaderAccumulator;
class NiRefObject;
class NiFixedString;
template<class T> class NiPointer;

extern bool DAT_011f91c6;
extern NiFixedString* DAT_011f94bc;

// 011F95EC owns a reference; Get borrows it. 011F95F0 is a different slot.
extern "C" BSShaderAccumulator* DAT_011f95ec;
void __cdecl BSShaderManager_SetAccumulator(NiRefObject* value);

namespace FnvAccumulator {
extern NiPointer<BSShaderAccumulator>* shadows; // 011F9170
BSShaderAccumulator* NextShadow();
BSShaderAccumulator* Get();
void ClearQueries(BSShaderAccumulator* accumulator);
}
