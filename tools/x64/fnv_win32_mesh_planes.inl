// Partial reconstructed callers see different prefixes. Access only the
// verified PC fields here; triangle and vertex links refer to the live pools.
namespace FnvHavok {
static inline float planeDot(__m128 a, __m128 b) {
    const __m128 p = _mm_mul_ps(a,b);
    const __m128 xy = _mm_add_ss(_mm_shuffle_ps(p,p,0x55), p);
    float result;
    _mm_store_ss(&result, _mm_add_ss(_mm_shuffle_ps(p,p,0xaa), xy));
    return result;
}

// @fnv 0x00e11710
bool computePlane(void* mesh, const void* a, const void* b, const void* c, void* out, bool report) {
    const float minEdge = meshField<float>(mesh, offsetof(NormalMesh, edgeSquared));
    const __m128 origin = meshField<__m128>(a, 0);
    const __m128 u = _mm_sub_ps(meshField<__m128>(b, 0), origin);
    const __m128 v = _mm_sub_ps(meshField<__m128>(c, 0), origin);
    const __m128 w = _mm_sub_ps(meshField<__m128>(c, 0), meshField<__m128>(b, 0));
    bool valid = true;
    const auto mark = [&] {
        // E114F0 and E11500 only set the sticky geometry-error byte.
        setMeshField<unsigned char>(mesh, offsetof(NormalMesh, degenerate), 1);
        valid = false;
    };
    if (report && planeDot(u, u) <= minEdge) mark();
    if (report && planeDot(v, v) <= minEdge) mark();
    if (report && planeDot(w, w) <= minEdge) mark();

    const __m128 cross = _mm_sub_ps(
        _mm_mul_ps(_mm_shuffle_ps(v,v,0xd2), _mm_shuffle_ps(u,u,0xc9)),
        _mm_mul_ps(_mm_shuffle_ps(v,v,0xc9), _mm_shuffle_ps(u,u,0xd2)));
    float length;
    const float squared = planeDot(cross, cross);
    _mm_store_ss(&length, _mm_sqrt_ss(_mm_load_ss(&squared)));
    if (report && meshField<float>(mesh, offsetof(NormalMesh, crossLength)) > length) mark();
    // Even when validation failed, E11710 still produces the attempted plane.
    __m128 normal = cross;
    normal.m128_f32[3] = length;
    normal = _mm_mul_ps(_mm_set_ps1(1.0f / length), normal);
    normal.m128_f32[3] = 0.0f - planeDot(origin, normal);
    std::memcpy(out, &normal, sizeof(normal));
    return valid;
}

// @fnv 0x00e118e0
bool planeForFace(void* mesh, const void* face, void* out, bool report) {
    const auto point = [face](int i) {
        return meshField<const unsigned char*>(face, offsetof(NormalFace, vertices) + i * 4)
             + offsetof(NormalVertex, position);
    };
    return computePlane(mesh, point(0), point(1), point(2), out, report);
}

// @fnv 0x00e11910
bool updateFace(void* mesh, void* face) {
    __m128 plane;
    if (!planeForFace(mesh, face, &plane, true)) return false;
    setMeshField(face, offsetof(NormalFace, plane), plane);
    return true;
}

// @fnv 0x00e11a60
void refreshPlanes(void* mesh) {
    for (auto* face = meshField<void*>(mesh, offsetof(NormalMesh, faces));
         face; face = meshField<void*>(face, 0)) {
        setMeshField(face, offsetof(NormalFace, plane), DAT_01267e30);
        updateFace(mesh, face);
    }
}

void NormalMesh::updatePlanes() { refreshPlanes(this); }
}
