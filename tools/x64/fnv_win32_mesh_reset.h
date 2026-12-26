#pragma once
#include "fnv_win32_mesh_pool.h"

// PC E114C0: the object stays published during its deleting destructor.
namespace FnvHavok {
template<class T>
void releaseMeshAttachment(T*& object)
{
    if (object)
        object->Release(1);
    object = nullptr;
}

// E157F0. Use fields rather than reinterpreting the constructor, destructor
// and reset receivers as interchangeable classes.
template<class Mesh, class Packet>
void resetMesh(Mesh& mesh, const Packet& zero)
{
    static_assert(offsetof(Mesh, vertices) == 8 && offsetof(Mesh, triangles) == 0x20);
    static_assert(offsetof(Mesh, attachment) == 0xe4 && offsetof(Mesh, vector) == 0xf0);
    static_assert(offsetof(Mesh, flag0) == 0x100 && offsetof(Mesh, flag1) == 0x101);
    static_assert(sizeof(mesh.vector) == 16 && sizeof(zero) == 16);
    releaseMeshAttachment(mesh.attachment);
    mesh.vector = zero;
    mesh.vertices.reset();
    mesh.triangles.reset();
    mesh.flag0 = false;
    mesh.flag1 = false;
}
}
