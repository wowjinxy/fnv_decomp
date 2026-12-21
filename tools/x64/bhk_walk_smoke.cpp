// Use the same in-memory scene, reference counting and streams as the tile test.
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiStream.h"
#include "NiNode.h"
#include "NiUpdateData.h"
#include "NiStringExtraData.h"
#include "NiPropertyState.h"
#include "RecursiveSpinLock.h"
#include "NiMathTolerance.h"
#include "bhkNiCollisionObject.h"
#include "fnv_native_allocator.h"
#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include <vector>
#include "fnv_native_binary_stream.inl"
#include "fnv_native_nirefobject.inl"
#include "archive_nif_test_stream.inl"
#include "fnv_native_collision_lookup.inl"
#include "bhk_walk_body.inl"

NiFile* NiFile::GetFile(const char*, OpenMode, unsigned) { std::abort(); }
NiFixedString* DAT_011f34cc = nullptr;

// The walk only queries the collision type. No simulation slots may run.
bhkNiCollisionObject::~bhkNiCollisionObject() = default;
#define UNUSED_SLOT(n) void bhkNiCollisionObject::vf##n() { std::abort(); }
UNUSED_SLOT(40)
UNUSED_SLOT(41)
UNUSED_SLOT(42)
UNUSED_SLOT(43)
UNUSED_SLOT(44)
UNUSED_SLOT(45)
UNUSED_SLOT(46)
UNUSED_SLOT(47)
UNUSED_SLOT(48)
#undef UNUSED_SLOT

namespace {
constexpr unsigned initial = 0xa5000019u;
constexpr unsigned changed = 0xa500000fu;

struct Probe final : bhkNiCollisionObject
{
    bhkNiCollisionObject* result = this;
    mutable unsigned queries = 0;
    explicit Probe(NiAVObject& owner) { owner.AssignCollisionObject(this); }
    bhkNiCollisionObject* IsBhkNiCollisionObject() const override
    {
        assert(m_pkSceneObject->m_uFlags == initial);
        ++queries;
        return result;
    }
    void Unk_24(NiUpdateData&) override { std::abort(); }
    void Unk25() override { std::abort(); }
};

struct Walk
{
    CollisionObjectCountContext context{};
    std::vector<NiCollisionObject*> visited;
    NiNode* root;
    Probe* extendAt;
    NiAVObject* extra;

    static void Visit(NiCollisionObject* collision, CollisionObjectCountContext* data)
    {
        auto& walk = *static_cast<Walk*>(data->pCurrentObject);
        assert(data == &walk.context);
        assert(collision->m_pkSceneObject->m_uFlags == (data->uiTraversalFlags ? initial : changed));
        walk.visited.push_back(collision);
        if (collision == walk.extendAt)
            walk.root->AttachChildInAvailableSlot(walk.extra, false);
    }
};

void Check(unsigned operation, bool recurse)
{
    NiNode root(3);
    auto* branch = new NiNode(0);
    auto* leaf = new NiAVObject;
    auto* bare = new NiAVObject;
    auto* tail = new NiAVObject;
    NiPointer<NiAVObject> extra(new NiAVObject);
    root.ReplaceNthObject(0, branch);
    root.ReplaceNthObject(2, tail);
    branch->ReplaceNthObject(1, leaf);
    branch->ReplaceNthObject(2, bare);
    assert(root.m_kChildren.m_usSize == 3 && !root.m_kChildren.m_pBase[1].m_pObject);
    root.m_uFlags = branch->m_uFlags = leaf->m_uFlags = bare->m_uFlags = tail->m_uFlags = extra->m_uFlags = initial;

    auto* start = new Probe(root);
    auto* rejected = new Probe(*branch);
    rejected->result = nullptr;
    auto* nested = new Probe(*leaf);
    auto* last = new Probe(*tail);
    auto* appended = new Probe(*extra);
    // Return a distinct collision to distinguish the query result from its receiver.
    NiAVObject other;
    other.m_uFlags = operation ? initial : changed;
    auto* redirected = new Probe(other);
    last->result = redirected;

    Walk walk{{}, {}, &root, nested, extra};
    walk.context.pCurrentObject = &walk;
    walk.context.bRecurse = recurse;
    walk.context.uiTraversalFlags = operation;
    bhkWorld_DoObjectRec(nullptr, &walk.context, Walk::Visit);
    assert(walk.visited.empty());
    bhkWorld_DoObjectRec(&root, &walk.context, Walk::Visit);

    std::vector<NiCollisionObject*> expected{start};
    if (recurse)
        expected.insert(expected.end(), {nested, redirected, appended});
    assert(walk.visited == expected);
    assert(start->queries == 1 && redirected->queries == 0);
    assert(root.m_kChildren.m_usSize == (recurse ? 4 : 3));
    for (auto* probe : {rejected, nested, last, appended})
        assert(probe->queries == (recurse ? 1u : 0u));
    assert(root.m_uFlags == (operation ? initial : changed));
    for (auto* object : {static_cast<NiAVObject*>(branch), leaf, bare, tail, extra.m_pObject})
        assert(object->m_uFlags == (recurse && !operation ? changed : initial));
}
}

int main()
{
    const auto before = NiRefObject::ms_lObjectCount;
    for (unsigned operation : {0u, 12u})
        for (bool recurse : {false, true})
            Check(operation, recurse);
    assert(NiRefObject::ms_lObjectCount == before);
    std::puts("Win32 bhkWorld walk: query, flags, sparse recursion, live child growth and lifetimes passed");
}
