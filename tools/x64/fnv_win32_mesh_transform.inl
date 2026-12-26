// E11A90 and E11B00 share the E11A60 -> E114C0 tail.
namespace FnvHavok {
const SpawnedMatrix identityTransform = {
    {{1, 0, 0, 0}}, {{0, 1, 0, 0}}, {{0, 0, 1, 0}}, {{0, 0, 0, 1}}
};
static void finishPositionChange(NormalMesh& mesh) {
    mesh.updatePlanes();
    auto* old = static_cast<Subobject*>(mesh.attachment);
    releaseMeshAttachment(old);
    mesh.attachment = old;
}

// @fnv 0x00e11a90
void NormalMesh::applyTransform(const SpawnedMatrix& matrix) {
    for (auto* v = vertices; v; v = v->next) {
        const __m128 input = meshField<__m128>(v->position, 0);
        FUN_00c7f640_cls result;
        result.setTransformedPos_00c7f640(&matrix, &input);
        setMeshField(v->position, 0, result.m_vResult);
    }
    finishPositionChange(*this);
}

// @fnv 0x00e11b00
void NormalMesh::scalePositions(const void* scale) {
    for (auto* v = vertices; v; v = v->next) {
        const __m128 input = meshField<__m128>(v->position, 0);
        setMeshField(v->position, 0, _mm_mul_ps(input, meshField<__m128>(scale, 0)));
    }
    finishPositionChange(*this);
}
}
