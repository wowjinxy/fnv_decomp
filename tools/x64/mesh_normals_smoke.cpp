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
#include "fnv_win32_quaternion_matrix.h"
#include "fnv_win32_axis_angle.h"
#include "fnv_win32_quat_normalize.h"
#include "hkRotation.h"
#include "hkQuaternion.h"
#include "rotation_constructors.inl"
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
    const float halfTurn[] = {0,0,1,0};
    mesh.rotateQuaternion(halfTurn);
    assert(std::fabs(v[2].position[0] - 1) < 1e-6f && std::fabs(v[1].position[1] + .25f) < 1e-6f);
    assert(v[0].position[3] == 1);
}

static void axisAngleChecks() {
    using namespace FnvHavok;
    const float quarterTurn = 1.5707963267948966f;
    // CB2450 does not normalize XYZ or use the incoming W as cos.
    alignas(16) float inPlace[] = {2,-3,4,99,83};
    axisQuaternion(inPlace, inPlace, -quarterTurn);
    const float s = std::sqrt(.5f);
    const float expected[] = {-2*s,3*s,-4*s,s};
    for (int i = 0; i < 4; ++i) assert(std::fabs(inPlace[i] - expected[i]) < 1e-6f);
    assert(inPlace[4] == 83);
    hkVector4 axis;
    const float z[] = {0,0,1,53};
    std::memcpy(&axis, z, sizeof(z));
    hkQuaternion q;
    q.hkQuaternion_setAxisAngle(axis, quarterTurn);
    float raw[4];
    std::memcpy(raw, &q, 16);
    assert(raw[0] == 0 && raw[1] == 0);
    assert(std::fabs(raw[2] - s) < 1e-6f && std::fabs(raw[3] - s) < 1e-6f);
    hkRotation r;
    r.setAxisAngle(&axis, quarterTurn);
    hkRotation fromQ;
    fromQ.set(q);
    assert(!std::memcmp(&r, &fromQ, sizeof(r)));
    float cols[12];
    std::memcpy(cols, &r, sizeof(cols));
    assert(std::fabs(cols[1] - 1) < 1e-6f && std::fabs(cols[4] + 1) < 1e-6f && cols[10] == 1);
    q.hkQuaternion_setAxisAngle(static_cast<void*>(&axis), 0);
    std::memcpy(raw, &q, 16);
    assert(raw[0] == 0 && raw[1] == 0 && raw[2] == 0 && raw[3] == 1);
    assert(!std::memcmp(&axis, z, 16));
}

static void normalizedRotations() {
    using namespace FnvHavok;
    float zero[4]{};
    normalizePacket(zero);
    for (float value : zero) assert(value == 0);
    hkVector4 q;
    const float input[4] = {0,0,3,4};
    std::memcpy(&q, input, 16);
    q.hkQuaternion_normalize();
    assert(std::fabs(q.m_vComponents.m128_f32[2] - .6f) < 1e-6f);
    assert(std::fabs(q.m_vComponents.m128_f32[3] - .8f) < 1e-6f);
    const float samples[][4] = {
        {1,0,0,0}, {0,1,0,0}, {0,0,1,0}, {.5f,.5f,.5f,.5f},
        {0,0,.70710678f,.70710678f}, {.8f,-.4f,.4f,.2f}
    };
    for (const auto& sample : samples) {
        alignas(16) float m[16] = {};
        writeRotation(m, sample);
        float expected[12];
        std::memcpy(expected, m, 48);
        m[3] = 97; m[7] = 98; m[11] = 99;
        for (int i=12; i<16; ++i) m[i] = float(i);
        repairRotation(m);
        for (int i=0; i<12; ++i) assert(std::fabs(m[i] - expected[i]) < 2e-6f);
        for (int i=12; i<16; ++i) assert(m[i] == i);
    }
    hkRotation distorted;
    float skew[12] = {1,2,0,0, -1,1,0,0, 0,0,1,0};
    std::memcpy(&distorted, skew, 48);
    distorted.Orthonormalize();
    std::memcpy(skew, &distorted, 48);
    assert(std::fabs(skew[0] - .28f) < 2e-6f && std::fabs(skew[1] - .96f) < 2e-6f);
}

int main() {
    normalizedRotations();
    axisAngleChecks();
    // No implicit normalization. The last lanes of columns 0 and 1
    // repeat the Y and X values of column 2. Translation must survive.
    alignas(16) float matrix[16] = {1,2,3,4, 0,0,0,0, 0,0,0,0, 11,12,13,14};
    const float expected[16] = {-25,28,-10,4, -20,-19,20,22, 22,4,-9,0, 11,12,13,14};
    FnvHavok::writeRotation(matrix, matrix);
    assert(!std::memcmp(matrix, expected, sizeof(matrix)));
    hkQuaternion input;
    const float raw[] = {1,2,3,4};
    std::memcpy(&input, raw, sizeof(raw));
    hkRotation output;
    output.set(input);
    assert(!std::memcmp(&output, expected, 48));
    std::memset(&output, 0, 48);
    output.hkRotation_set(input);
    assert(!std::memcmp(&output, expected, 48));
    assert(!std::memcmp(&input, raw, sizeof(raw)));
    const float cycle[4] = {.5f,.5f,.5f,.5f};
    FnvHavok::writeRotation(matrix, cycle);
    assert(matrix[1] == 1 && matrix[6] == 1 && matrix[8] == 1);
    assert(matrix[3] == 0 && matrix[7] == 1 && !std::signbit(matrix[11]));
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
