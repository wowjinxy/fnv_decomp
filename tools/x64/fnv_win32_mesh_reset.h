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

// E14A90. These pools store 80-byte vertices and faces. The individual
// operations describe different fields of those records; copy just the
// links and mark so the callers do not have to alias each other's types.
template<class T>
T meshField(const void* record, unsigned offset)
{
    T value;
    std::memcpy(&value, static_cast<const unsigned char*>(record) + offset, sizeof(value));
    return value;
}

template<class T>
void setMeshField(void* record, unsigned offset, T value)
{
    std::memcpy(static_cast<unsigned char*>(record) + offset, &value, sizeof(value));
}

template<class Block, class Vertex, class Attachment>
int removeOrphanVertices(Block** blocks, int& numBlocks, Vertex*& head, int& items,
                         const void* faces, Attachment*& attachment, void (*reportForeign)())
{
    static_assert(sizeof(Vertex*) == 4 && sizeof(float) == 4);
    for (auto* v = head; v; v = meshField<Vertex*>(v, 0))
        setMeshField(v, 0x30, 0.0f);
    for (auto* face = faces; face; face = meshField<const void*>(face, 0)) {
        for (unsigned offset = 8; offset <= 16; offset += 4)
            setMeshField(meshField<Vertex*>(face, offset), 0x30, 1.0f);
    }

    int removed = 0;
    for (auto* v = head; v;) {
        auto* next = meshField<Vertex*>(v, 0);
        if (meshField<float>(v, 0x30) == 0.0f) {
            auto* prev = meshField<Vertex*>(v, 4);
            if (next)
                setMeshField(next, 4, prev);
            if (prev)
                setMeshField(prev, 0, next);
            else
                head = next;
            --items;
            if (!releaseMeshItem(blocks, numBlocks, v))
                reportForeign();
            ++removed;
        }
        v = next;
    }
    if (removed)
        releaseMeshAttachment(attachment);
    return removed;
}

// E13750 and E1D960 initialize the hkReferencedObject size field in
// unconstructed storage. Do not treat the full mesh as a hull builder.
inline void* allocateMeshObject(unsigned bytes)
{
    auto* storage = static_cast<unsigned char*>(hkMemoryRouter::getInstancePtr()->heap().blockAlloc(bytes));
    const auto size = static_cast<unsigned short>(bytes);
    std::memcpy(storage + 4, &size, sizeof(size));
    return storage;
}

// E12640 reads the next pointer and four position lanes, not a whole
// vertex. The remaining bytes of each pool slot are caller-specific.
struct MeshPositionNode {
    MeshPositionNode* next;
    unsigned char padding[12];
    float position[4];
};
static_assert(offsetof(MeshPositionNode, position) == 0x10);

template<class Array>
int appendMeshPositions(MeshPositionNode* const& head, const int& count,
                        Array& output)
{
    static_assert(sizeof(*output.data) == 16 && sizeof(Array) == 12);
    static_assert(offsetof(Array, data) == 0 && offsetof(Array, size) == 4 && offsetof(Array, capacity) == 8);
    const int added = count;
    auto& heap = hkMemoryRouter::getInstancePtr()->heap();
    const int first = output.size;
    const int needed = first + added;
    const int capacity = output.capacity & 0x3fffffff;
    if (capacity < needed) {
        const int doubled = capacity * 2;
        hkArrayUtil::_reserve(heap, &output, needed < doubled ? doubled : needed, sizeof(*output.data));
    }
    output.size += added;
    int index = first;
    for (auto* vertex = head; vertex; vertex = vertex->next)
        std::memcpy(output.data + index++, vertex->position, sizeof(*output.data));
    return count;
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
