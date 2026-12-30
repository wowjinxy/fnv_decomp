#pragma once
struct NiStream;
struct BoolKeyA291;
class NiAnimationKey;

namespace FnvKeyIO {
    // PC 00A3DA50: NiAnimationKey::SaveBinary is shared with non-key
    // records. The second argument is the address of four bytes, not an ID.
    void __cdecl WriteWord(NiStream* stream, const void* field);
    NiAnimationKey* __cdecl ReadSteps(NiStream& stream, unsigned count);
    void __cdecl WriteSteps(NiStream& stream, BoolKeyA291* keys, unsigned count);
    void __cdecl WriteStep(NiStream& stream, const BoolKeyA291& key);
}
