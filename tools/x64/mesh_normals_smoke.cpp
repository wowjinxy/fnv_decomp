#include <cassert>
#include <cstdlib>
#include <cmath>
#include <cstring>
#include <xmmintrin.h>
#include "fnv_win32_mesh_reset.h"
#include "fnv_win32_mesh_normals.h"
#include "fnv_win32_normalized.h"
#include "fnv_win32_havok_zero.h"
#include "fnv_win32_clamped_acos.h"
#include "fnv_win32_mesh_planes.inl"
#include "fnv_win32_mesh_transform.h"
struct Subobject { virtual void Release(unsigned) = 0; };
struct MeshPlaneTriangle;
#include "fnv_win32_mesh_transform.inl"
#include "normals.inl"

__m128 DAT_01267e30{};

// No attached hull during normalize: an attempted rebuild is a failure.
bool FnvHavok::rebuildMeshHull(void*) { std::abort(); }

static void transforms() {
    using namespace FnvHavok;
    BoundsMesh mesh{};
    __m128 center{}, scale{};
    assert(mesh.hkgpMesh_normalize(&center, &scale, 2) == 1);
    for (int i = 0; i < 4; ++i)
        assert(center.m128_f32[i] == 0 && scale.m128_f32[i] == 1);
    NormalVertex v[3]{};
    v[0].next = v + 1;
    v[1].next = v + 2;
    v[0].position[3] = 80;
    v[1].position[0] = 2;
    v[2].position[1] = 8;
    NormalFace face{};
    for (int i = 0; i < 3; ++i) face.vertices[i] = v + i;
    mesh.vertices = v;
    mesh.faces = &face;
    mesh.count = 3;
    struct Observer : Subobject {
        NormalMesh* mesh;
        int calls = 0;
        void Release(unsigned flags) override {
            assert(flags == 1 && mesh->attachment == this && mesh->faces->plane[3] == -3);
            ++calls;
        }
    } observer;
    observer.mesh = &mesh;
    mesh.attachment = &observer;
    const float delta[] = {2, 3, 3, 9};
    mesh.translatePositions(delta);
    assert(observer.calls == 1 && !mesh.attachment && v[0].position[3] == 9);
    const float rotate[] = {0,1,0,0, -1,0,0,0, 0,0,1,0};
    mesh.rotatePositions(rotate);
    assert(v[1].position[0] == -3 && v[1].position[1] == 4 && v[1].position[3] == 1);
    assert(mesh.hkgpMesh_normalize(&center, &scale, 2) == 4);
    assert(center.m128_f32[0] == -7 && center.m128_f32[1] == 3 && center.m128_f32[2] == 3);
    assert(std::fabs(v[2].position[0] + 1) < 1e-6f && std::fabs(v[1].position[1] - .25f) < 1e-6f);
    assert(v[0].position[2] == 0 && face.plane[3] == 0 && observer.calls == 1);
}

int main() {
    transforms();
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
