#pragma once

// A3D930 / A3D630: the registry selects the stride and operations from
// content * 6 + type. The array and count are separate in/out parameters.
void __cdecl NiAnimationKey_GuaranteeKeyAtStartAndEnd(int content, int type, void** keys,
                                                      unsigned* count, float first, float last);
void __cdecl NiAnimationKey_CopySequence(int content, int type, void* keys, unsigned count,
                                        float first, float last, void** result, unsigned* size);
