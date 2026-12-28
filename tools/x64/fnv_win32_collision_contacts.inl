namespace FnvCollision
{
    bool __cdecl FindHalfSphere(float t, void* a, void* v, void* b, void* w,
        float* time, void* point, bool normals, void* n0, void* n1)
    {
        return NiHalfSpaceBV_HalfSpaceSphereFindIntersect(t, *static_cast<NiBoundingVolume*>(a),
            *static_cast<BvPt*>(v), *static_cast<NiBoundingVolume*>(b), *static_cast<BvPt*>(w),
            *time, *static_cast<BvPt*>(point), normals, *static_cast<BvPt*>(n0), *static_cast<BvPt*>(n1));
    }

    bool __cdecl FindHalfBox(float t, void* a, void* v, void* b, void* w,
        float* time, void* point, bool normals, void* n0, void* n1)
    {
        return NiHalfSpaceBV_HalfSpaceBoxFindIntersect(t, *static_cast<NiHalfSpaceBV*>(a),
            *static_cast<NiPoint3*>(v), *static_cast<S9d540_BoxBV*>(b), *static_cast<NiPoint3*>(w),
            *time, *static_cast<NiPoint3*>(point), normals, *static_cast<NiPoint3*>(n0), *static_cast<NiPoint3*>(n1));
    }

    bool __cdecl FindHalfHalf(float t, void* a, void* v, void* b, void* w,
        float* time, void* point, bool normals, void* n0, void* n1)
    {
        return IntersectPlanes(t, static_cast<NiHalfSpaceBV*>(a), static_cast<Pt*>(v),
            static_cast<NiHalfSpaceBV*>(b), static_cast<Pt*>(w), time,
            static_cast<Pt*>(point), normals, static_cast<Pt*>(n0), static_cast<Pt*>(n1));
    }
}
