namespace FnvCollision
{
    bool __cdecl HalfSphere(float t, void* a, void* v, void* b, void* w)
    {
        return NiHalfSpaceBV_HalfSpaceSphereTestIntersect(t, static_cast<NiHalfSpaceBV*>(a),
            static_cast<LocalVec3*>(v), static_cast<Sphere*>(b), static_cast<LocalVec3*>(w));
    }

    bool __cdecl HalfBox(float t, void* a, void* v, void* b, void* w)
    {
        return fnv_00e9cde0::IsIntersectingFogPlane(t, *static_cast<NiBoundingVolume*>(a),
            *static_cast<LocalVec3*>(v), *static_cast<NiBoundingVolume*>(b), *static_cast<LocalVec3*>(w));
    }

    bool __cdecl HalfCapsule(float t, void* a, void* v, void* b, void* w)
    {
        return NiHalfSpaceBV_HalfSpaceCapsuleTestIntersect(t, static_cast<NiHalfSpaceBV*>(a),
            static_cast<V3*>(v), static_cast<PB*>(b), static_cast<V3*>(w));
    }

    bool __cdecl HalfHalf(float t, void* a, void* v, void* b, void* w)
    {
        return NiHalfSpaceBV_HalfSpaceHalfSpaceTestIntersect(t, static_cast<NiHalfSpaceBV*>(a),
            static_cast<NiPoint3*>(v), static_cast<NiHalfSpaceBV*>(b), static_cast<NiPoint3*>(w));
    }

    bool __cdecl UnionOther(float t, void* a, void* v, void* b, void* w)
    {
        return NiUnionBV_UnionOtherTestIntersect(t, static_cast<D_00e9e980*>(a), v, b, w);
    }
}
