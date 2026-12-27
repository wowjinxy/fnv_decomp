#pragma once
#include <cstddef>

int __stdcall hkgpConvexHull_getVertex(int* triangle, int index);

// D7D46E passes an eight-byte face/area record array. The comparator's
// one byte occupies one stack word, also passed to the recursive call.
struct HullFace;
struct FaceArea {
    HullFace* m_face;
    float m_area;
};
struct FaceLess { unsigned char context; FaceLess() : context(0) {} };
static_assert(sizeof(FaceArea) == 8 && offsetof(FaceArea, m_area) == 4);
static_assert(sizeof(FaceLess) == 1);
extern "C" void __cdecl hkAlgorithm_quickSortRecursive_struct_hkgpConvexHullImpl_SortedTriangle_class_hkAlgorithm_less_struct_hkgpConvexHullImpl_SortedTriangle(
    FaceArea* records, int left, int right, FaceLess context);
