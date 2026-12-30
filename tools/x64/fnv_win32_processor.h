#pragma once
#include <cstddef>
#include "NiPoint3.h"

struct XfRSLocal {
    float m00, m01, m02, m10, m11, m12, m20, m21, m22;
    float tx, ty, tz, scale;
};
struct A74CB0Matrix3 { float m_afEntries[3][3]; };
static_assert(sizeof(NiPoint3) == 12 && sizeof(A74CB0Matrix3) == 36);
static_assert(sizeof(XfRSLocal) == 52 && offsetof(XfRSLocal, tx) == 36 &&
              offsetof(XfRSLocal, scale) == 48);

using PointTransformFn = void (__cdecl*)(unsigned short, const NiPoint3*, NiPoint3*, const XfRSLocal*);
using VectorTransformFn = void (__cdecl*)(unsigned short, const NiPoint3*, NiPoint3*, const A74CB0Matrix3*);
extern PointTransformFn gPointTransform;   // 011AA050
extern VectorTransformFn gVectorTransform; // 011AA04C
void __cdecl NiProcessorSpecificCode_SetPointTransformFunction(PointTransformFn);
void __cdecl NiProcessorSpecificCode_SetVectorTransformFunction(VectorTransformFn);
void __cdecl NiProcessorSpecificCode_TransformPointsBasic(unsigned short, const NiPoint3*, NiPoint3*, const XfRSLocal*);
void __cdecl NiProcessorSpecificCode_TransformVectorsBasic(unsigned short, const NiPoint3*, NiPoint3*, const A74CB0Matrix3*);
void __cdecl NiTransformPointsPentium(unsigned short, const NiPoint3*, NiPoint3*, const XfRSLocal*);
void __cdecl NiTransformVectorsPentium(unsigned short, const NiPoint3*, NiPoint3*, const A74CB0Matrix3*);
void __cdecl NiProcessorSpecificCode_IdentifyProcessor();
void __cdecl NiProcessorSpecificCode_OptimizeMainEngineForProcessor();
