#pragma once

#include "NiPoint2.h"

struct NiStream;

// A69B00/A88EB0. A88F00 loads only the inputs; the cached matrix is stale.
class TextureMapTransform
{
  public:
    NiPoint2 translate;
    float rotate;
    NiPoint2 scale;
    NiPoint2 center;
    bool dirty;
    struct Matrix
    {
        float m[3][3];
        void SetCol(unsigned col, float x, float y, float z)
        {
            m[0][col] = x;
            m[1][col] = y;
            m[2][col] = z;
        }
    } matrix;
    int method;

    TextureMapTransform() noexcept;
    TextureMapTransform(const NiPoint2&, float, const NiPoint2&, const NiPoint2&, int) noexcept;
    static void* operator new(size_t) noexcept;
    static void* operator new(size_t, void* p) noexcept { return p; }
    void LoadBinary(NiStream&);
    void SaveBinary(NiStream&);
    void UpdateFromPair(const NiPoint2&);
    void SetValue(float);
    void NiTextureTransform_SetScale(const NiPoint2&);
    void UpdateMatrix();
    Matrix& GetMatrix()
    {
        if (dirty)
            UpdateMatrix();
        return matrix;
    }
};
static_assert(sizeof(TextureMapTransform) == 0x48);
static_assert(offsetof(TextureMapTransform, rotate) == 8);
static_assert(offsetof(TextureMapTransform, scale) == 0x0c);
static_assert(offsetof(TextureMapTransform, center) == 0x14);
static_assert(offsetof(TextureMapTransform, dirty) == 0x1c);
static_assert(offsetof(TextureMapTransform, matrix) == 0x20);
static_assert(offsetof(TextureMapTransform, method) == 0x44);
