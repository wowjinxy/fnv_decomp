#pragma once

namespace FnvHavok {
// 010C72BC, separate from the adjacent float at 010C72C0.
extern const float defaultRadius;

// Nullable receiver in ECX, one stack argument. Derived shapes own the
// rest of each record; these functions only write its common prefix.
void __fastcall copyShapeInfo(const void* wrapper, int, void* out);
void __fastcall copyConvexInfo(const void* wrapper, int, void* out);
void __fastcall copyCapsuleInfo(const void* wrapper, int, void* out);
}
