#include "fnv_win32_hk_weld.h"
#include "fnv_win32_hk_weld_record.h"
#include <cstring>
#include <intrin.h>

// @fnv 0x00da0f10
// src: GUESS 0x00da0f10 (confidence: low)
// pdb: `anonymous namespace'::hkWeldVertices | hkGeometryUtils.obj | retail, object-file run extension, low
// pdb params: vertsIn, uniqueVerts, remap, tolerance
// pdb locals: terminator, halfTol, aabb, currentPos
void __cdecl hkWeldVertices(const MeshArray<MeshVertex>* cloud, MeshArray<MeshVertex>* out,
                           MeshArray<int>* idx, float radius)
{
    int n = cloud->size;
    hkMemoryAllocator* alloc = getMeshAllocator();
    int cap = idx->cap & 0x3fffffff;
    if (cap < n)
    {
        int cap2 = cap * 2;
        hkArrayUtil::_reserve(*alloc, idx, n < cap2 ? cap2 : n, 4);
    }
    idx->size = n;

    int scratchCap = n + 4;
    hkMemoryAllocator* alloc2 = getMeshAllocator();
    S06c0_Rec* scratch;
    if (scratchCap)
    {
        int bytes = scratchCap * sizeof(S06c0_Rec);
        S06c0_Rec* result = (S06c0_Rec*)alloc2->bufAlloc(bytes);
        int c = bytes / int(sizeof(S06c0_Rec));
        _ReadWriteBarrier();
        scratch = result;
        scratchCap = c;
    }
    else
        scratch = 0;
    if (scratchCap == 0)
        scratchCap = 0x80000000;

    const __m128 half = _mm_set1_ps(radius * 0.5f);
    for (int i = 0; i < n; ++i)
    {
        const __m128 p = cloud->data[i].quad;
        const __m128 bounds[] = {_mm_sub_ps(p, half), _mm_add_ps(half, p)};
        int bits[8];
        std::memcpy(bits, bounds, sizeof(bits));
        scratch[i].hk1AxisSweep_AabbInt_set(bits, i);
    }
    for (int i = 0; i < 4; ++i)
        scratch[n + i].first.x = 0xffffffffu;
    SortRecordsByKey(scratch, n);

    const float threshold = radius * radius;
    for (int i = 0; i < n; ++i)
    {
        const int ci = int(scratch[i].first.w);
        if (ci == -1)
            continue;
        const __m128 p = cloud->data[ci].quad;
        idx->data[ci] = out->size;
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        if (out->size == (out->cap & 0x3fffffff))
            hkArrayUtil::_reserveMore(router.heap(), out, sizeof(MeshVertex));
        out->data[out->size++].quad = p;

        for (int j = i + 1; j < n && scratch[j].first.x <= scratch[i].second.x; ++j)
        {
            const int cj = int(scratch[j].first.w);
            if (cj == -1)
                continue;
            const __m128 diff = _mm_sub_ps(p, cloud->data[cj].quad);
            const __m128 d = _mm_mul_ps(diff, diff);
            const __m128 xy = _mm_add_ss(_mm_shuffle_ps(d, d, 0x55), d);
            const __m128 dist = _mm_add_ss(_mm_shuffle_ps(d, d, 0xaa), xy);
            if (_mm_cvtss_f32(dist) <= threshold)
            {
                idx->data[cj] = idx->data[ci];
                scratch[j].first.w = 0xffffffffu;
            }
        }
    }
    hkMemoryAllocator* heap = getMeshAllocator();
    if ((scratchCap & 0x80000000) == 0)
        heap->bufFree(scratch, (scratchCap & 0x3fffffff) * sizeof(S06c0_Rec));
}
