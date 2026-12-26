#pragma once
#include <cstddef>
struct SpawnedMatrix;

// Shared Win32 hkgpMesh storage used by the distribution and offset paths.
// Avoid imposing an intrinsic type on units with private SIMD declarations.
namespace FnvHavok {
struct alignas(16) NormalVertex {
    NormalVertex* next;
    unsigned char links[12];
    float position[4], normal[4], values[4];
    unsigned char tail[16];
};
struct alignas(16) NormalFace {
    NormalFace* next;
    unsigned previous;
    NormalVertex* vertices[3];
    unsigned edges[3];
    float plane[4];
    unsigned char tail[32];
};
struct alignas(16) NormalMesh {
    unsigned char prefix[0x14];
    NormalVertex* vertices;
    int count;
    unsigned char gap1c[0x10];
    NormalFace* faces;
    unsigned char gap30[0xe4 - 0x30];
    void* attachment;
    unsigned char gape8[0x100 - 0xe8];
    unsigned char degenerate, hasNormals, reserved[2];
    float edgeSquared, crossLength, weld;

    void assignVertexNormals();
    void applyTransform(const SpawnedMatrix& matrix);
    void rotatePositions(const void* rotation);
    void rotateQuaternion(const void* quaternion);
    void translatePositions(const void* translation);
    void scalePositions(const void* scale);
    void setVertexValue(int index, float value);
    void updatePlanes();
    bool rebuildHull();
};
static_assert(sizeof(NormalVertex) == 0x50 && sizeof(NormalFace) == 0x50);
static_assert(offsetof(NormalVertex, position) == 0x10 && offsetof(NormalVertex, normal) == 0x20);
static_assert(offsetof(NormalVertex, values) == 0x30 && offsetof(NormalFace, vertices) == 8);
static_assert(offsetof(NormalFace, plane) == 0x20);
static_assert(sizeof(NormalMesh) == 0x110 && offsetof(NormalMesh, vertices) == 0x14);
static_assert(offsetof(NormalMesh, count) == 0x18 && offsetof(NormalMesh, faces) == 0x2c);
static_assert(offsetof(NormalMesh, attachment) == 0xe4 && offsetof(NormalMesh, degenerate) == 0x100);
static_assert(offsetof(NormalMesh, hasNormals) == 0x101 && offsetof(NormalMesh, edgeSquared) == 0x104);
static_assert(offsetof(NormalMesh, crossLength) == 0x108 && offsetof(NormalMesh, weld) == 0x10c);

// Other partial receiver declarations describe the same game allocation.
bool computePlane(void* mesh, const void* a, const void* b, const void* c, void* out, bool report);
bool planeForFace(void* mesh, const void* face, void* out, bool report);
bool updateFace(void* mesh, void* face);
void refreshPlanes(void* mesh);
bool rebuildMeshHull(void* mesh);
}
