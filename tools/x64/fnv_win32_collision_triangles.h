#pragma once

// E9CA10/E9CA50: time, volume and velocity, three vertices and velocity.
// The contact path also forwards time/point outputs, a flag and two normals.
namespace FnvCollision
{
    using TriTest = bool __cdecl(float, void*, void*, void*, void*, void*, void*);
    using TriFind = bool __cdecl(float, void*, void*, void*, void*, void*, void*,
                                 float*, void*, bool, void*, void*);
    TriTest TestSphereTriangle, TestBoxTriangle, TestCapsuleTriangle, TestUnionTriangle, TestHalfTriangle;
    TriFind FindSphereTriangle, FindBoxTriangle, FindCapsuleTriangle, FindUnionTriangle, FindHalfTriangle;
}

FnvCollision::TriTest NiBoundingVolume_TestTriIntersect;
FnvCollision::TriFind NiBoundingVolume_FindTriIntersect;
