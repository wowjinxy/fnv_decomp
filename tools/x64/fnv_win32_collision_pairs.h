#pragma once

// PC E9C8C0. Each payload is a pointer; EAX's low byte is the result.
// Concrete views stay in their defining unit (notably two unrelated V3s).
namespace FnvCollision
{
    using Pair = bool (__cdecl*)(float, void*, void*, void*, void*);
    bool __cdecl SphereSphere(float, void*, void*, void*, void*);
    bool __cdecl BoxSphere(float, void*, void*, void*, void*);
    bool __cdecl BoxCapsule(float, void*, void*, void*, void*);
    bool __cdecl BoxBox(float, void*, void*, void*, void*);
    bool __cdecl CapsuleSphere(float, void*, void*, void*, void*);
    bool __cdecl CapsuleCapsule(float, void*, void*, void*, void*);
    bool __cdecl HalfSphere(float, void*, void*, void*, void*);
    bool __cdecl HalfBox(float, void*, void*, void*, void*);
    bool __cdecl HalfCapsule(float, void*, void*, void*, void*);
    bool __cdecl HalfHalf(float, void*, void*, void*, void*);
    bool __cdecl UnionOther(float, void*, void*, void*, void*);
    bool __cdecl UnionUnion(float, void*, void*, void*, void*);

    // E9C950 forwards both normal outputs, even when not requested.
    using Contact = bool __cdecl(float, void*, void*, void*, void*, float*, void*, bool, void*, void*);
    Contact FindSphereSphere, FindHalfSphere, FindHalfBox, FindHalfCapsule, FindHalfHalf;
    Contact FindUnionOther, FindUnionUnion, FindBoxBox;
    Contact FindCapsuleSphere, FindCapsuleCapsule;
    Contact FindBoxSphere, FindBoxCapsule;
}

bool __cdecl NiBoundingVolume_TestIntersect(float, void*, void*, void*, void*);
FnvCollision::Contact DispatchPairHandler;
