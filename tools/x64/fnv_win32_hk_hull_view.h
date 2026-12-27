#pragma once
#include <cstddef>
class hkVector4;
template <typename T> class hkArrayBase;

namespace FnvHavok {
// Read-only view of the Win32 hull prefix. These are borrowed pointers;
// the builder and the surrounding mesh keep their own storage and lifetime.
struct HullStateView {
    unsigned char config[0x24];
    void* firstVertex;
    int vertexCount;
    unsigned char gap2c[0x10];
    void* firstFace;
    int faceCount;
    unsigned char gap44[0x54 - 0x44];
    const unsigned char* planes;
    int planeCount;
    unsigned char gap5c[0x150 - 0x5c];
    float centerOfMass[4];
    unsigned char gap160[0x10];
    float worldInertia[3][4];
    float volume;
    float surfaceArea;
    int dimension;
    unsigned char gap1ac[4];
    unsigned diagnosticId;
    unsigned char hasMass;
    unsigned char hasIndices;
};
struct HullView {
    unsigned char header[8];
    HullStateView* state;
    __declspec(noinline) void* implementation() const;
    __declspec(noinline) int dimension() const;
    __declspec(noinline) int vertexCount() const;
    __declspec(noinline) void* firstVertex() const;
    __declspec(noinline) int faceCount() const;
    __declspec(noinline) void* firstFace() const;
    __declspec(noinline) int planeCount() const;
    __declspec(noinline) const void* plane(unsigned index) const;
    void appendPlanes(hkArrayBase<hkVector4>& out) const;
    __declspec(noinline) const void* worldInertia() const;
    __declspec(noinline) const void* centroid() const;
    __declspec(noinline) const void* centerOfMass() const;
    __declspec(noinline) float volume() const;
    __declspec(noinline) float surfaceArea() const;
    __declspec(noinline) float sphericity() const;
};
static_assert(offsetof(HullView, state) == 8 && sizeof(HullView) == 12);
static_assert(offsetof(HullStateView, firstVertex) == 0x24 && offsetof(HullStateView, vertexCount) == 0x28);
static_assert(offsetof(HullStateView, firstFace) == 0x3c && offsetof(HullStateView, faceCount) == 0x40);
static_assert(offsetof(HullStateView, dimension) == 0x1a8);
static_assert(offsetof(HullStateView, centerOfMass) == 0x150);
static_assert(offsetof(HullStateView, planes) == 0x54 && offsetof(HullStateView, planeCount) == 0x58);
static_assert(offsetof(HullStateView, worldInertia) == 0x170 && offsetof(HullStateView, hasIndices) == 0x1b5);
static_assert(offsetof(HullStateView, volume) == 0x1a0 && offsetof(HullStateView, surfaceArea) == 0x1a4);
static_assert(offsetof(HullStateView, diagnosticId) == 0x1b0 && offsetof(HullStateView, hasMass) == 0x1b4);

__forceinline const HullView* hullView(const void* object) {
    return static_cast<const HullView*>(object);
}
}
