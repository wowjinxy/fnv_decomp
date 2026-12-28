bool __cdecl FnvCollision::TestBoxTriangle(float t, void* box, void* v,
    void* a, void* b, void* c, void* w)
{
    return NiBoxBV_BoxTriTestIntersect(t, *static_cast<BoxVolume*>(box),
        *static_cast<V3*>(v), *static_cast<V3*>(a), *static_cast<V3*>(b),
        *static_cast<V3*>(c), *static_cast<V3*>(w));
}

bool __cdecl FnvCollision::FindBoxTriangle(float t, void* box, void* v,
    void* a, void* b, void* c, void* w, float* time, void* point,
    bool normals, void* n0, void* n1)
{
    return NiBoxBV_BoxTriFindIntersect(t, *static_cast<ReworkBox*>(box),
        *static_cast<ReworkPoint*>(v), *static_cast<ReworkPoint*>(a),
        *static_cast<ReworkPoint*>(b), *static_cast<ReworkPoint*>(c),
        *static_cast<ReworkPoint*>(w), *time, *static_cast<ReworkPoint*>(point),
        normals, *static_cast<ReworkPoint*>(n0), *static_cast<ReworkPoint*>(n1));
}
