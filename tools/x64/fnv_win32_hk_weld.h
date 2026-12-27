#pragma once
#include <cstddef>
#include <xmmintrin.h>
#include "hkMemoryRouter.h"
#include "hkArray.h"

inline hkMemoryAllocator* getMeshAllocator()
{
    return &hkMemoryRouter::getInstance().heap();
}

struct MeshVertex
{
    __m128 quad;
    __forceinline MeshVertex()
    {}
    __forceinline MeshVertex(const MeshVertex& o)
    {
        quad = o.quad;
    }
    __forceinline void operator=(const MeshVertex& o)
    {
        quad = o.quad;
    }
};
struct MeshTriangle
{
    int a, b, c, material;
};

inline void copyRange(MeshVertex* dst, const MeshVertex* src, int n)
{
    for (int i = 0; i < n; ++i)
        dst[i].quad = src[i].quad;
}
template <class T> struct MeshArray
{

    T* data;
    int size;
    int cap;
    __forceinline T* begin()
    {
        return data;
    }
    __forceinline T& operator[](int i)
    {
        return data[i];
    }

    __forceinline void reserve(hkMemoryAllocator* a, int n)
    {

        int old = cap & 0x3fffffff;

        if (old < n)
            hkArrayUtil::_reserve(*a, this, n < old * 2 ? old * 2 : n, sizeof(T));
    }

    __forceinline void SetSizeAndGrow(int n)
    {
        reserve(getMeshAllocator(), n);
        size = n;
    }

    __forceinline void reset()
    {

        hkMemoryAllocator* a = getMeshAllocator();

        size = 0;

        if ((cap & 0x80000000) == 0)
            a->bufFree(data, (cap & 0x3fffffff) * sizeof(T));

        data = 0;
        cap = 0x80000000;
    }

    __forceinline void destroy()
    {
        hkMemoryAllocator* a = getMeshAllocator();
        size = 0;
        if ((cap & 0x80000000) == 0)
            a->bufFree(data, (cap & 0x3fffffff) * sizeof(T));
    }
    __forceinline void copyFrom(const MeshArray& other)
    {

        hkMemoryAllocator* a = getMeshAllocator();

        if ((cap & 0x3fffffff) < other.size)
        {

            if ((cap & 0x80000000) == 0)
                a->bufFree(data, (cap & 0x3fffffff) * sizeof(T));

            int bytes = other.size * sizeof(T);
            data = (T*)a->bufAlloc(bytes);
            cap = bytes / int(sizeof(T));
        }

        size = other.size;

        copyRange(data, other.data, other.size);
    }
};

static_assert(sizeof(MeshArray<int>) == 12 && offsetof(MeshArray<int>, cap) == 8);
static_assert(sizeof(MeshVertex) == 16 && alignof(MeshVertex) == 16);
static_assert(sizeof(MeshTriangle) == 16);
static_assert(offsetof(hkMemoryRouter, m_heap) == 0x10);

void __cdecl hkWeldVertices(const MeshArray<MeshVertex>* input, MeshArray<MeshVertex>* output,
                           MeshArray<int>* remap, float tolerance);
