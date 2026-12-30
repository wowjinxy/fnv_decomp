#pragma once
#include <stddef.h>
#include "fnv_win32_rotation_io.h"

// These callbacks are stored as erased pointers by the animation registry.
// Preserve their cdecl argument and result types before erasing the pointer.
struct A27760Point3 {
    float x, y, z;
    bool operator==(const A27760Point3& p) const
    {
        return x == p.x && y == p.y && z == p.z;
    }
};
struct A27760Data { float time; A27760Point3 m_kValue; };
// PC 00A28680 registers a 64-byte stride. The last two vectors
// are not part of 00A27BD0's comparison, unlike the TCB key.
struct BezierPositionKey {
    A27760Data base;
    A27760Point3 first, second, derived[2];
};
struct TCBPositionKey {
    A27760Data base;
    float tension, continuity, bias;
    A27760Point3 vectors[4];
    void CalculateDVals(const A27760Point3&, const A27760Point3&, float, float);
};
static_assert(sizeof(A27760Data) == 16 && offsetof(A27760Data, m_kValue) == 4);
static_assert(sizeof(BezierPositionKey) == 64 && offsetof(BezierPositionKey, second) == 28);
static_assert(sizeof(TCBPositionKey) == 76 && offsetof(TCBPositionKey, vectors) == 28);
struct FloatRecord_b5532 { float time, m_04; };
struct BoolKeyA291 { float time; unsigned char b; };
struct ColorKeyA299 { float time; float rgba[4]; };
static_assert(sizeof(FloatRecord_b5532) == 8 && offsetof(FloatRecord_b5532, m_04) == 4);
static_assert(sizeof(BoolKeyA291) == 8 && offsetof(BoolKeyA291, b) == 4);
static_assert(sizeof(ColorKeyA299) == 20 && offsetof(ColorKeyA299, rgba) == 4);

int __cdecl AreFloatsEqual(const float*, const float*);
bool __cdecl AreRecordsEqual(FloatRecord_b5532*, FloatRecord_b5532*);
bool __cdecl AreDataEqual(const A27760Data*, const A27760Data*);
bool __cdecl EqualBezierPosition(const BezierPositionKey*, const BezierPositionKey*);
bool __cdecl EqualTCBPosition(const TCBPositionKey*, const TCBPositionKey*);
bool __cdecl Object_AreDataEqual_Thunk(void*, void*);
bool __cdecl Object_ProcessAndReturnValue_00a28a80(FnvRotationIO::Linear*, FnvRotationIO::Linear*);
bool __cdecl Object_ForwardCall_00a2d680(FnvRotationIO::Linear*, FnvRotationIO::Linear*);
bool __cdecl NiBezRotKey_Equal(FnvRotationIO::Bezier*, FnvRotationIO::Bezier*);
bool __cdecl BezRotKeyEqual(const FnvRotationIO::TCB&, const FnvRotationIO::TCB&);
bool __cdecl NiBoolKey_Equal(const BoolKeyA291*, const BoolKeyA291*);
bool __cdecl NiBoolKey_Equal_ForwardCall_00a2cc30(const BoolKeyA291*, const BoolKeyA291*);
bool __cdecl CompareHelpers(const ColorKeyA299*, const ColorKeyA299*);
bool __cdecl Object_CompareHelpers_Thunk(const ColorKeyA299*, const ColorKeyA299*);
