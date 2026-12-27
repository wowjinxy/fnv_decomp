#pragma once
#include <stddef.h>

// These callbacks are stored as erased pointers by the animation registry.
// Preserve their cdecl argument and result types before erasing the pointer.
struct Obj_a28;
struct UHelper;
struct A2BDE0BezRotKey;
struct A27760Data;
struct FloatRecord_b5532 { float time, m_04; };
struct BoolKeyA291 { float time; unsigned char b; };
struct ColorKeyA299 { float time; float rgba[4]; };
static_assert(sizeof(FloatRecord_b5532) == 8 && offsetof(FloatRecord_b5532, m_04) == 4);
static_assert(sizeof(BoolKeyA291) == 8 && offsetof(BoolKeyA291, b) == 4);
static_assert(sizeof(ColorKeyA299) == 20 && offsetof(ColorKeyA299, rgba) == 4);

int __cdecl AreFloatsEqual(const float*, const float*);
bool __cdecl AreRecordsEqual(FloatRecord_b5532*, FloatRecord_b5532*);
bool __cdecl AreDataEqual(const A27760Data*, const A27760Data*);
bool __cdecl Object_AreDataEqual_Thunk(void*, void*);
bool __cdecl Object_ProcessAndReturnValue_00a28a80(Obj_a28*, Obj_a28*);
bool __cdecl Object_ForwardCall_00a2d680(Obj_a28*, Obj_a28*);
bool __cdecl NiBezRotKey_Equal(UHelper*, UHelper*);
bool __cdecl BezRotKeyEqual(const A2BDE0BezRotKey&, const A2BDE0BezRotKey&);
bool __cdecl NiBoolKey_Equal(const BoolKeyA291*, const BoolKeyA291*);
bool __cdecl NiBoolKey_Equal_ForwardCall_00a2cc30(const BoolKeyA291*, const BoolKeyA291*);
bool __cdecl CompareHelpers(const ColorKeyA299*, const ColorKeyA299*);
bool __cdecl Object_CompareHelpers_Thunk(const ColorKeyA299*, const ColorKeyA299*);
