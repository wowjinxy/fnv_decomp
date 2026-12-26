#pragma once
#include "fnv_win32_mesh_bounds.h"

struct MeshPoint { unsigned x, y, z, w; };
struct MeshResult;
struct S_00e14160_Tri;

// Shared query view only. E13210 passes the embedded tree itself to
// D1DBB0, then checks triangle/vertex normals via the hit it returns.
struct hkgpMesh : S_00e11530_Owner {
    int count;
    unsigned char pad1c[0x2c - 0x1c];
    S_00e14160_Tri* m_tris;
    unsigned char pad30[0x10];
    unsigned char tree[0x101 - 0x40];
    bool m_hasVertexNormals;
    void locate(const MeshPoint* x, MeshResult* location);
};
static_assert(offsetof(hkgpMesh, count) == 0x18 && offsetof(hkgpMesh, m_tris) == 0x2c);
static_assert(offsetof(hkgpMesh, tree) == 0x40 && offsetof(hkgpMesh, m_hasVertexNormals) == 0x101);

struct FUN_00e13660_cls : hkgpMesh {
    // Preserve the existing Win32 entry point. The first word is the
    // address of a four-lane input packet, never an integer distance.
    float ProcessAndReturnValue_00e13660(unsigned int point, __m128* direction, bool* inside);

    template<class Packet>
    float squaredDistanceToPoint(const Packet& point, __m128& direction, bool* inside) {
        static_assert(sizeof(Packet) == 16 && sizeof(void*) == sizeof(unsigned));
        return ProcessAndReturnValue_00e13660(reinterpret_cast<unsigned>(&point), &direction, inside);
    }
};
