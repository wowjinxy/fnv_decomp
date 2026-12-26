#include <cassert>
#include <cmath>
#include <cstring>
#include <xmmintrin.h>
#include "fnv_win32_mesh_reset.h"
#include "fnv_win32_mesh_normals.h"
#include "fnv_win32_normalized.h"
#include "fnv_win32_havok_zero.h"
#include "fnv_win32_clamped_acos.h"
#include "fnv_win32_mesh_planes.inl"
#include "normals.inl"

__m128 DAT_01267e30{};

int main() {
    using namespace FnvHavok;
    NormalMesh mesh{};
    mesh.assignVertexNormals();
    assert(mesh.hasNormals == 1);
    mesh.hasNormals = 0;
    NormalVertex v[5]{};
    NormalFace a{}, b{};
    mesh.count = 5;
    mesh.faces = &a;
    mesh.vertices = v;
    for (int i = 0; i < 4; ++i) v[i].next = &v[i+1];
    a.vertices[0] = &v[0]; a.vertices[1] = &v[1]; a.vertices[2] = &v[2];
    v[1].position[0] = v[2].position[1] = 1;
    for (auto& p : v) p.position[2] = 2;
    mesh.edgeSquared = 1;
    mesh.crossLength = 1;
    a.plane[0] = 17;
    assert(!updateFace(&mesh, &a) && a.plane[0] == 17 && mesh.degenerate == 1);
    mesh.degenerate = 0;
    float scratch[4]{};
    assert(planeForFace(&mesh, &a, scratch, false) && mesh.degenerate == 0);
    assert(scratch[2] == 1 && scratch[3] == -2);
    mesh.updatePlanes();
    for (float c : a.plane) assert(c == 0);
    assert(mesh.degenerate && !mesh.hasNormals);
    mesh.edgeSquared = 0;
    mesh.updatePlanes();
    assert(mesh.degenerate && a.plane[2] == 1 && a.plane[3] == -2);
    mesh.crossLength = 1.01f;
    assert(!planeForFace(&mesh, &a, scratch, true) && scratch[2] == 1);
    mesh.crossLength = 0.001f;
    mesh.degenerate = 0;
    a.next = &b;
    // +Y plane with a 45 degree angle at the origin vs 90 degrees for +Z.
    b.vertices[0] = v; b.vertices[1] = v + 3; b.vertices[2] = v + 1;
    v[3].position[0] = 1;
    v[3].position[2] = 3;
    v[4].normal[2] = 11;
    mesh.updatePlanes();
    assert(!mesh.degenerate && b.plane[1] == 1 && !std::signbit(b.plane[3]));
    mesh.assignVertexNormals();
    assert(mesh.hasNormals && mesh.count == 5);
    assert(std::fabs(v[0].normal[1] - 0.4472136f) < 1e-5f);
    assert(std::fabs(v[0].normal[2] - 0.8944272f) < 1e-5f);
    assert(std::fabs(v[2].normal[2] - 1) < 1e-5f);
    assert(std::fabs(v[3].normal[1] - 1) < 1e-5f);
    for (float c : v[4].normal) assert(c == 0);
    for (auto& p : v) {
        assert(p.normal[3] == 0);
        p.tail[4] = 37;
    }
    const float values[] = {0, 1.25f, 2.5f, 1};
    for (int i = 0; i < 4; ++i) mesh.setVertexValue(i, values[i]);
    for (auto& p : v) assert(!memcmp(values, p.values, sizeof(values)) && p.tail[4] == 37);
    b.vertices[1] = v;
    a.plane[2] = 2;
    mesh.assignVertexNormals();
    for (float c : v[0].normal) assert(c == 0);
    mesh.updatePlanes();
    for (float c : b.plane) assert(c == 0);
    assert(mesh.degenerate && mesh.count == 5);
}
