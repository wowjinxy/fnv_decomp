// Link the native Tile and TileText lifecycle to the actual graph and heap.
// Keep unrelated rendering, string and interface dependencies test-only.
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiStream.h"
#include "NiNode.h"
#include "NiBound.h"
#include "NiDefaultBound.h"
#if defined(_M_IX86)
#include "fnv_scene_bound_reads.h"
#endif
#include "NiUpdateData.h"
#include "NiStringExtraData.h"
#include "fnv_native_extradata.h"
#include "TileText.h"
#include "fnv_menu_visibility.h"
#include "fnv_cell_scene.h"
#include "fnv_scene_names.h"
#include "fnv_cell_physics.h"
#include "NiTListItem.h"
#include "NiTPointerListBase.h"
#include "fnv_collision_lookup.h"
#include "fnv_contact_event.h"
#include "fnv_contact_cause.inl"
#include "fnv_contact_queue.h"
#include "fnv_contact_sound.h"
#include "fnv_contact_values.inl"
#include "ContactArray289.h"
#include "fnv_marker_overlap.h"
#include "fnv_native_tile_action.h"
#include "fnv_native_tile_lookup.h"
#include "fnv_native_allocator.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <new>
#include <vector>
#include "fnv_native_binary_stream.inl"
#include "fnv_native_nirefobject.inl"
#if defined(_M_IX86)
#include "NiRTTI.h"
#include "fnv_win32_av_flags.h"
#include "fnv_win32_tile_list.h"
#include "fnv_native_pointer_pool.inl"
#include "scene_draw_bodies.inl"
#endif
#include "archive_nif_test_stream.inl"

// File access is not part of an in-memory graph test.
NiFile* NiFile::GetFile(const char*, OpenMode, unsigned) { std::abort(); }
NiFixedString* DAT_011f34cc = nullptr;

template<> BSStringT<char>::BSStringT() : pString(nullptr), sLen(0), sMaxLen(0) {}
template<> BSStringT<char>::~BSStringT() { if (pString) std::abort(); }
struct Focus {
    Tile* pActiveTile;
    Tile* pActiveMenu;
    Tile* pTile0D4;
    Tile* pMenu0D8;
    Tile* pActiveTileAlt;
} focus{};
unsigned notifications, warnings;
std::vector<NiPointer<NiRefObject>> garbage;
void Warning_005b5e40(const char*, ...) { ++warnings; }
void NiObjectGarbage_Add(NiRefObject* object) { garbage.emplace_back(object); }
void Interface_TileIsBeingDeleted(Tile* tile)
{
    ++notifications;
    FnvTile::ForgetTile(&focus, tile);
}
void Tile::Set(int id, float value, bool) { GetOrCreateTraitValue(id)->fValue = value; }
void TileText::Init(Tile*, const char*, Tile*) { std::abort(); }
NiNode* TileText::CalculateNode() { std::abort(); }
int TileText::GetType() { return eText; }
const char* TileText::GetTypeStr() { std::abort(); }
Tile* TileText::SetTraitValue(int, float, const char*) { std::abort(); }
void Tile::Init(Tile*, const char*, Tile*) { std::abort(); }
NiNode* Tile::CalculateNode() { std::abort(); }
int Tile::GetType() { std::abort(); }
const char* Tile::GetTypeStr() { std::abort(); }
bool Tile::Unk_05(float, float) { std::abort(); }
Tile* Tile::SetTraitValue(int, float, const char*) { std::abort(); }
void Tile::ClearTextures() { std::abort(); }
TileShaderProperty* Tile::GetShaderProperty() { std::abort(); }
void Tile::SetAlphaAndOverlayColor(NiNode*, float, NiColorAlpha*) { std::abort(); }

#define CHECK(expr) do { if (!(expr)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #expr); std::exit(1); } } while (false)

int DAT_011d60cc = 40;
static bool loadingCauses;
static int freedWitnesses;
bool FnvContact::SaveLoading() { return loadingCauses; }
void FnvContact::FreeWitness(DetectionViewData*) { ++freedWitnesses; }
void FnvContact::CaptureOrigin(Actor*, NiPoint3&, Witnesses*&) { std::abort(); }

void CheckContactCauses()
{
    using namespace FnvContact;
    NiPointer<ActorCause> first(new ActorCause(nullptr));
    NiPointer<ActorCause> second(new ActorCause(nullptr));
    auto* cause = first.m_pObject;
    CHECK(cause->m_14 == 40 && cause->GetCount() == 1 && !cause->pActor);
    CHECK(ActorCause_GetActorCauseByID(40) == cause && !ActorCause_GetActorCauseByID(-1));
    CHECK(ActorCause_GetActorCauseByID(41) == second.m_pObject);
    cause->pWitnesses = new Witnesses;
    cause->pWitnesses->m_item = reinterpret_cast<DetectionViewData*>(cause);
    cause->pWitnesses->m_pkNext = new Witnesses;
    cause->pWitnesses->m_pkNext->m_item = reinterpret_cast<DetectionViewData*>(second.m_pObject);
    {
        NiPointer<ActorCause> extra(cause);
        CHECK(cause->GetCount() == 2);
        first = static_cast<ActorCause*>(nullptr);
        CHECK(cause->GetCount() == 1 && ActorCause_GetActorCauseByID(40) == cause);
    }
    CHECK(!ActorCause_GetActorCauseByID(40) && freedWitnesses == 2);
    CHECK(ActorCause_GetActorCauseByID(41) == second.m_pObject);
    loadingCauses = true;
    second.m_pObject->m_iFadeIndex = -1;
    second = static_cast<ActorCause*>(nullptr);
    CHECK(ActorCause::ms_kActorCauseList.m_item != nullptr);
    Unlink(ActorCause::ms_kActorCauseList);
    loadingCauses = false;
    CHECK(!ActorCause::ms_kActorCauseList.m_item && !ActorCause::ms_kActorCauseList.m_pkNext);
}

void CheckContactEvents()
{
    CheckContactCauses();
    const void* shape = nullptr;
    hkpCdBody a(shape, nullptr), b(shape, nullptr), leaf(shape, nullptr);
    a.m_shapeKey = 0x80000002u;
    leaf.m_parent = &a;
    unsigned keys[] = {42, 100};
    FnvContact::ShapeKeys(&leaf, keys, 1);
    CHECK(keys[0] == a.m_shapeKey && keys[1] == 100);
    CHECK(FnvContact::Root(&leaf) == &a && !FnvContact::Root(nullptr));
    struct Heap {
        int live = 0;
        void* bufAlloc(int& bytes)
        {
            ++live;
            return std::malloc(bytes);
        }
        void bufFree(void* p, int) { --live; std::free(p); }
    } heap;
    void* borrowed[] = {&a};
    struct WorldList { void** m_data; int m_iElementCount, m_iCapacityState; };
    WorldList world{borrowed, 1, static_cast<int>(0x80000001u)};
    FnvContact::Append(world, &b, heap);
    FnvContact::Append(world, &leaf, heap);
    CHECK(world.m_data != borrowed && borrowed[0] == &a && heap.live == 1);
    CHECK(world.m_iElementCount == 3 && world.m_iCapacityState == 4);
    CHECK(world.m_data[0] == &a && world.m_data[1] == &b && world.m_data[2] == &leaf);
    heap.bufFree(world.m_data, 0);
    CHECK(!heap.live);
    CHECK(FnvContact::Friction(-1, DAT_010c7948) == 0);
    CHECK(FnvContact::Friction(1.e9f, DAT_010c7948) == 255);
    for (int i = 0; i < 256; ++i)
        CHECK(FnvContact::Friction(DAT_010c7948[i], DAT_010c7948) == i);

    GPContact event(&leaf, &b, nullptr, nullptr, nullptr, -12.f, nullptr, nullptr, nullptr, 0.5f);
    CHECK(event.kind == 0 && event.time == 0.5f && event.pBodyA == &leaf && !event.source);
    struct List { void* m_data; unsigned short m_iElementCount; };
    void* initial[] = {&a, nullptr, &b};
    void* grown[] = {nullptr, nullptr, &b, &leaf};
    List list{initial, 3};
    int calls = 0;
    FnvContact::Dispatch(list, event, nullptr, [&](void* receiver, GPContact& value) {
        CHECK(receiver == &b && !value.source);
        ++calls;
        list = List{grown, 4}; // callback unregisters A and adds a new listener
        value.velocity = -4.f;
    });
    CHECK(calls == 1 && list.m_iElementCount == 2 && grown[0] == &b && grown[1] == &leaf);
    int removed = 0;
    float velocity = -12.f;
    CHECK(event.FinishToi(velocity, [&] { ++removed; }) == 0 && velocity == -4.f && !removed);
    auto* source = reinterpret_cast<hkpEntity*>(&b);
    FnvContact::Dispatch(list, event, source, [&](void* receiver, GPContact& value) {
        CHECK(value.source == source && receiver == (calls == 1 ? &leaf : &b));
        ++calls;
        value.iFlag = 1;
        value.velocity = 7.f;
    });
    CHECK(calls == 3 && event.FinishToi(velocity, [&] { ++removed; }) == 1);
    CHECK(velocity == -4.f && removed == 1);
    event.SetManifold(81, false, 7);
    CHECK(event.kind == 1 && event.manifold.id == 81 && !event.manifold.delay);
    event.SetManifold(1, true, 65535);
    CHECK(event.manifold.delay == 65535);
}

void CheckPendingContacts()
{
    struct Held {
        int& live;
        int id;
        Held(int& count, int n) : live(count), id(n) { ++live; }
        ~Held() { --live; }
    };
    int live = 0;
    {
        FnvContact::Pending<Held> requests;
        requests.Push(live, 1);
        requests.Push(live, 2);
        CHECK(live == 2);
        int order = 0;
        requests.Drain([&](Held& item) {
            order = order * 10 + item.id;
            if (item.id == 2)
                requests.Push(live, 3);
        });
        CHECK(!live && order == 231);
        requests.Push(live, 4);
        requests.Push(live, 5);
    }
    CHECK(!live);
    CHECK(!FnvContact::Audible(9.f, 10.f) && FnvContact::Audible(10.f, 10.f));
    CHECK(!FnvContact::Audible(.9f, .5f));
    CHECK(FnvContact::Suppress(8, 29) && !FnvContact::Suppress(2, 8));
    CHECK(FnvContact::Suppress(2, 0x1111du) && !FnvContact::Suppress(8, 0x1111du));

    struct Ref {
        unsigned iFormFlags;
        bool projectile;
        bool IsProjectile() const { return projectile; }
    };
    Ref target{0x1000000u, false}, source{0, false};
    float a = 2, b = 0;
    int stored = 0;
    const auto tryStore = [&] {
        FnvContact::StoreImpact(5.f, &a, &b, &target, &source, [](float* other) { return *other; },
            [](float mass, float speed) { return mass * speed; },
            [&](float* body, float damage, Ref* from) {
                CHECK(body == &a && from == &source && damage == (b ? b * 5.f : 50000.f));
                ++stored;
            });
    };
    tryStore();
    b = 3;
    tryStore();
    source.projectile = true;
    tryStore();
    source.projectile = false;
    target.iFormFlags |= 0x800000;
    tryStore();
    CHECK(stored == 2);
    std::puts("Contacts: callback mutation, TOI, friction, material keys, ownership and shutdown passed.");
}

void CheckCollisionLookup()
{
    CheckContactEvents();
    CheckPendingContacts();
    const NiRTTI base("bhkNiCollisionObject", &NiObject::ms_RTTI);
    const NiRTTI child("bhkCollisionObject", &base);
    const NiRTTI duplicate("bhkNiCollisionObject", &NiObject::ms_RTTI);
    CHECK(FnvCollision::IsKindOf(&child, &base));
    CHECK(FnvCollision::IsKindOf(&child, &child));
    CHECK(!FnvCollision::IsKindOf(&base, &child));
    CHECK(!FnvCollision::IsKindOf(&child, &duplicate));
    CHECK(!FnvCollision::IsKindOf(nullptr, &base));
    struct Property { const NiRTTI* m_key; unsigned long long m_uiFilterValue; };
    Property values[] = { { &duplicate, 0 }, { &base, ~0ull } };
    struct { Property* m_data; int m_iElementCount; } properties{values, 2};
    int sentinel = 0;
    int* pointer = &sentinel;
    std::memcpy(&values[1].m_uiFilterValue, &pointer, sizeof pointer);
    CHECK(FnvCollision::Lookup<int>(properties, &base) == pointer);
    CHECK(!FnvCollision::Lookup<int>(properties, &child));
    CHECK(!FnvCollision::Lookup<int>(properties, &duplicate));
    properties.m_iElementCount = 0;
    CHECK(!FnvCollision::Lookup<int>(properties, &base));
    struct Collider { signed char m_ownerOffset; };
    struct Owner { int value; Collider part; } owner{};
    owner.part.m_ownerOffset = -static_cast<int>(offsetof(Owner, part));
    RootContact289 contacts[2]{};
    contacts[0].rootA = &owner.part;
    contacts[1].rootB = &owner.part;
    contacts[1].position = {2, -3, 4, 12};
    contacts[1].normal = {-1, 0, 1, -8};
    struct Hits { RootContact289* data; int count; } hits{contacts, 2};
    FnvCollision::DecalHit hit{};
    auto resolve = [&](int i) {
        return FnvCollision::ContactOwner<Collider>(hits, i, hit, [](float v) { return v * 3; });
    };
    CHECK(!resolve(-1) && !resolve(0) && !resolve(2));
    CHECK(resolve(1) == &owner);
    CHECK(hit.position[0] == 6 && hit.position[1] == -9 && hit.position[2] == 12);
    CHECK(hit.normal[0] == -3 && hit.normal[1] == 0 && hit.normal[2] == 3);
    hits.data = nullptr;
    CHECK(!resolve(1));
    std::puts("Collision: RTTI, native properties, signed owner, contact stride and conversion passed.");
}

void CheckCellPhysics()
{
    using namespace FnvCellPhysics;
    {
        struct Record
        {
            unsigned id;
            const void* body;
            unsigned* deleted;
            bool queued = false;
            Record(unsigned value, const void* owner, unsigned* count) : id(value), body(owner), deleted(count) {}
            Record(const Record& other) : id(other.id), body(other.body), deleted(other.deleted), queued(true) {}
            ~Record() { if (queued) CHECK(id == ++*deleted); }
        };
        using Link = NiTListItem<Record*>;
        struct Pool
        {
            unsigned freed = 0;
            void* Allocate() { return ::operator new(sizeof(Link)); }
            void Deallocate(Link* link)
            {
                CHECK(link->m_element->id == ++freed);
                delete link;
            }
        };
        NiTPointerListBase<Pool, Record*> pending{};
        unsigned removed = 0, deleted = 0;
        auto drain = [&] {
            DrainWaterRemovals(pending, [&](Record* record) {
                CHECK(record->id == removed + 1 && deleted == removed);
                CHECK(pending.m_pkHead->m_element == record && !pending.m_pkHead->m_pkPrev);
                CHECK(pending.m_kItemCount.m_uiCount == 2 - removed);
                ++removed;
            });
            CHECK(!pending.m_pkHead && !pending.m_pkTail && !pending.m_kItemCount.m_uiCount);
        };
        drain();
        QueueWaterRemoval(pending, Record{2, &deleted, &deleted});
        QueueWaterRemoval(pending, Record{1, &removed, &deleted});
        QueueWaterRemoval(pending, Record{3, &removed, &deleted});
        CHECK(pending.m_pkTail->m_pkPrev == pending.m_pkHead && pending.m_kItemCount.m_uiCount == 2);
        drain();
        drain();
        CHECK(removed == 2 && deleted == 2 && pending.m_kItemCount.freed == 2);
    }
    const auto before = NiRefObject::ms_lObjectCount;
    struct World : NiRefObject {};
    struct Mesh : NiRefObject
    {
        explicit Mesh(World* owner) : expectedOwner(owner) {}
        ~Mesh() override { CHECK(expectedOwner->GetRefCount() != 0); }
        World* expectedOwner;
    };
    struct Entry : References<World, Mesh>
    {
        using References::References;
        World* GetHavokWorld() { return m_pHavokWorld.m_pObject; }
        void SetHavokWorld(World* world) { m_pHavokWorld = world; }
        Mesh* GetCellMopp() { return spCellMopp.m_pObject; }
        void SetCellMopp(Mesh* mesh) { spCellMopp = mesh; }
    };
    static_assert(sizeof(Entry) == 2 * sizeof(void*));
    {
        NiPointer<World> outside(new World);
        Entry* first = nullptr;
        auto insert = [&](Entry* record) { CHECK(!first); first = record; };
        auto exterior = [&] { return outside.m_pObject; };
        SetMesh(first, static_cast<Mesh*>(nullptr), insert);
        CHECK(!first);
        SetMesh(first, new Mesh(outside), insert);
        CHECK(first && !first->GetHavokWorld());
        CHECK(ResolveWorld<World>(false, *first, exterior) == outside.m_pObject);
        CHECK(!ResolveWorld<World>(true, *first, exterior));
        Entry second(nullptr);
        second.spCellMopp = new Mesh(outside);
        delete first;
        CHECK(second.spCellMopp->GetRefCount() == 1 && outside->GetRefCount() == 1);
        Entry interior(new World);
        auto* local = ResolveWorld<World>(true, interior, exterior);
        CHECK(local && local != outside.m_pObject);
        SetMesh(&interior, new Mesh(local), insert);
        SetMesh(&interior, static_cast<Mesh*>(nullptr), insert);
        CHECK(!interior.spCellMopp.m_pObject && local->GetRefCount() == 1);
        SetMesh(&interior, new Mesh(local), insert);
        SetMesh(&interior, new Mesh(local), insert);
        CHECK(interior.spCellMopp->GetRefCount() == 1);
    }
    CHECK(NiRefObject::ms_lObjectCount == before);
    {
        NiPointer<World> outside(new World);
        Entry exterior(nullptr), interior(nullptr), loaded(new World);
        int worlds = 0, finishes = 0, meshes = 0;
        auto init = [&](Entry& entry, bool local) {
            Initialize(local, entry, [&] { ++worlds; return new World; },
                [&](World* world) {
                    CHECK(entry.GetHavokWorld() == world && world->GetRefCount() == 1);
                    ++finishes;
                },
                [&] {
                    ++meshes;
                    CHECK(worlds == finishes);
                    return new Mesh(local ? entry.GetHavokWorld() : outside.m_pObject);
                });
        };
        init(exterior, false);
        init(exterior, false);
        CHECK(!exterior.GetHavokWorld() && worlds == 0 && meshes == 1);
        init(loaded, true);
        CHECK(worlds == 0 && meshes == 2 && loaded.GetCellMopp()->expectedOwner == loaded.GetHavokWorld());
        init(interior, true);
        init(interior, true);
        CHECK(worlds == 1 && finishes == 1 && meshes == 3);
        CHECK(interior.GetCellMopp() != exterior.GetCellMopp());
        loaded.SetCellMopp(nullptr);
        init(loaded, true);
        CHECK(worlds == 1 && finishes == 1 && meshes == 4);
    }
    CHECK(NiRefObject::ms_lObjectCount == before);
    struct Point { float x, y, z; };
    struct Island { unsigned a; };
    struct Entity { unsigned b; };
    struct Listener : Island, Entity {} active{}, neighbor{};
    struct Callbacks { void* m_data[3]; int m_iElementCount; };
    auto* island = static_cast<Island*>(&active);
    auto* entity = static_cast<Entity*>(&active);
    Callbacks islands{{nullptr, island, &neighbor}, 3};
    Callbacks entities{{entity, &neighbor, nullptr}, 3};
    Detach(entities, island);
    CHECK(entities.m_data[0] == entity);
    Detach(islands, island);
    Detach(entities, entity);
    Detach(entities, entity);
    CHECK(!islands.m_data[1] && islands.m_data[2] == &neighbor && islands.m_iElementCount == 3);
    CHECK(!entities.m_data[0] && entities.m_data[1] == &neighbor && entities.m_iElementCount == 3);
    Bounds box(100);
    CHECK(!box.populated && box.Mid(0) == 0 && !box.TooWide());
    CHECK(!box.Includes(30) && !box.Includes(42) && !box.Includes(45) && box.Includes(46));
    CHECK(!box.Add(Point{30001, 1, 1}) && !box.Add(Point{0, -30000, 0}, true));
    CHECK(box.Add(Point{-110, -60, -50}) && box.Add(Point{-20, -40, -30}));
    CHECK(box.Mid(0) == -65 && box.Mid(1) == -50 && box.Mid(2) == -40);
    CHECK(!box.Add(Point{-120, -65, 61}) && box.Span(0) == 90);
    CHECK(box.Add(Point{35, -50, -40}, true) && box.TooWide());
    std::puts("CELL physics: initialization, independent meshes, reference bounds and release order passed.");
}

void CheckCellScene()
{
    using namespace FnvCellScene;
    const auto before = NiRefObject::ms_lObjectCount;
    NiPointer<NiNode> survivor;
    {
        Tree tree;
        CHECK(!tree.Create(0, [](unsigned q) -> NiNode* { return q == 2 ? nullptr : new NiNode(0); }));
        CHECK(!tree.root.m_pObject && !tree.secondary[0].m_pObject && NiRefObject::ms_lObjectCount == before);
        CHECK(tree.Create(0x215, [](unsigned) { return new NiNode(0); }));
        auto* root = tree.root.m_pObject;
        CHECK(root && (root->m_uFlags & 0x2800) == 0x2800);
#if defined(_M_IX86)
        // 545CF0 makes 11 attach calls, but A59D00 detaches each of the
        // last two children from this same parent before reattaching it.
        CHECK(root->GetNumChildren() == 9 && root->m_kChildren.m_usESize == 9);
#else
        CHECK(root->GetNumChildren() == RootSlots);
#endif
        unsigned extraCalls = 0;
        CHECK(tree.Create(0, [&extraCalls](unsigned) -> NiNode* { ++extraCalls; return nullptr; }));
        CHECK(!extraCalls);
        CHECK(root == tree.root.m_pObject);
        auto* terrain = root->GetChildAt(Terrain)->IsSceneNode();
        CHECK(terrain && terrain->GetNumChildren() == Blocks && (terrain->m_uFlags & 1));
        for (unsigned q = 0; q < Blocks; ++q)
            CHECK(terrain->GetChildAt(q) && terrain->GetChildAt(q)->m_pkParent == terrain);
        CHECK(root->GetChildAt(0)->m_uFlags & 1);
        CHECK(!(root->GetChildAt(4)->m_uFlags & 1));
        CHECK(root->GetChildAt(1)->m_uFlags & 0x200000);
        CHECK(tree.secondary[0]->m_uFlags & 1);
        CHECK(!(tree.secondary[1]->m_uFlags & 1));
        CHECK(tree.secondary[0]->m_pkParent == root->GetChildAt(1));
#if defined(_M_IX86)
        for (unsigned i = 0; i < 9; ++i) {
            auto* child = root->GetChildAt(i);
            CHECK(child && child->m_pkParent == root && child->GetRefCount() == 1);
            for (unsigned j = 0; j < i; ++j)
                CHECK(root->GetChildAt(j) != child);
        }
        CHECK(!root->GetChildAt(9) && !root->GetChildAt(10));
#else
        CHECK(root->GetChildAt(7) == root->GetChildAt(8));
        CHECK(root->GetChildAt(9) == root->GetChildAt(10));
        CHECK(root->GetChildAt(7)->GetRefCount() == 2);
#endif
        survivor = root->GetChildAt(7)->IsSceneNode();
    }
    CHECK(survivor->GetRefCount() == 1 && !survivor->m_pkParent);
    survivor = nullptr;
    struct Graph : NiRefObject { NiPointer<NiNode> root; };
    void* world = nullptr;
    Graph* a = nullptr;
    Graph* b = nullptr;
    Graph* inside = nullptr;
    CHECK(AcquireGraph(a, &world) == AcquireGraph(b, &world));
    CHECK(AcquireGraph(a, &world)->GetRefCount() == 3);
    CHECK(AcquireGraph(inside, nullptr) != a);
    auto* common = EnsurePortalRoot(a->root);
    CHECK(common == EnsurePortalRoot(b->root) && common != EnsurePortalRoot(inside->root));
    ReleaseGraph(a);
    ReleaseGraph(world);
    CHECK(b->GetRefCount() == 1 && common == b->root.m_pObject);
    ReleaseGraph(b);
    ReleaseGraph(inside);
    CHECK(NiRefObject::ms_lObjectCount == before);
    {
        struct Ref { Ref* parent = nullptr; bool valid = true; };
        Ref first, child{&first}, orphan, invalid{nullptr, false}, second, cyclic{&second};
        second.parent = &cyclic;
        orphan.parent = &invalid;
        Markers<Ref, NiNode> markers;
        auto make = [](Ref& ref) { return ref.valid ? new NiNode(0) : nullptr; };
        auto* leaf = markers.Resolve(&child, make);
        markers.DeferParent(&child);
        markers.DeferParent(&orphan);
        markers.DeferParent(&second);
        markers.DeferParent(&cyclic);
        markers.Connect([](Ref& r) { return r.parent; }, make);
        CHECK(leaf && leaf == markers.Resolve(&child, make));
        CHECK(leaf->m_pkParent == markers.Resolve(&first, make));
        CHECK(!markers.Resolve(&invalid, make));
        CHECK(markers.Resolve(&cyclic, make)->m_pkParent == markers.Resolve(&second, make));
        NiPointer<NiNode> bucket(new NiNode(0));
        markers.AttachRoots(*bucket.m_pObject);
        markers.AttachRoots(*bucket.m_pObject);
        CHECK(bucket->GetNumChildren() == 3);
        CHECK(markers.Resolve(&orphan, make)->m_pkParent == bucket.m_pObject);
    }
    CHECK(NiRefObject::ms_lObjectCount == before);
    std::puts("CELL markers: late parent, missing parent, cycle, repeated attach and release passed.");
    {
        struct Vec { float x, y, z; };
        const Vec center{ -10, 2048, 120 }, extent{ 4, 20, 2 };
        const float identity[3][3]{{1,0,0},{0,1,0},{0,0,1}};
        const float turn[3][3]{{0,1,0},{-1,0,0},{0,0,1}};
        const Box box(center, extent);
        const Box rotated(center, extent, turn);
        const Vec border{0, 2048, 120};
        CHECK(box.Classify(center, 2) == 2 && box.Classify(center, 3) == 1);
        CHECK(!box.Classify(border, 1) && rotated.Classify(border, 1) == 2);
        CHECK(rotated.Classify(Vec{10.005f, 2048, 120}, 0, 0.01f) == 2);
        CHECK(!rotated.Classify(Vec{10.02f, 2048, 120}, 0, 0.01f));
        CHECK(box.Contains(Box(center, Vec{1,1,1})) && !box.Contains(rotated));
        CHECK(std::fabs(box.Radius() - std::sqrt(420.0f)) < 0.0001f);
        struct Planes {
            struct { Vec m_kNormal; float m_fConstant; } m_akPlanes[6];
            unsigned m_uiActivePlaneMask;
        } planes{};
        planes.m_akPlanes[1].m_kNormal = {1, 0, 0};
        CHECK(box.Visible(planes));
        planes.m_uiActivePlaneMask = 2;
        CHECK(!box.Visible(planes) && rotated.Visible(planes));
        planes.m_akPlanes[1].m_fConstant = 10;
        CHECK(rotated.Visible(planes));
        planes.m_akPlanes[1].m_fConstant = 11;
        CHECK(!rotated.Visible(planes));
        Overlaps<int> index;
        int marker1 = 1, marker2 = 2, cell = 0;
        CHECK(index.Grid(-0.5f, cell) && !cell);
        CHECK(index.Grid(-4097.0f, cell) && cell == -2);
        CHECK(index.Key(-1, 1) == 0xffff0001u && index.Key(1, -1) == 0x1ffffu);
        CHECK(!index.Grid(134217728.0f, cell));
        auto crosses = [](int x, int y, Projection::Point p, Projection::Point q) {
            CHECK(x == 0 && y == 0);
            return (p.x >= 0) != (q.x >= 0);
        };
        index.Add(&marker1, center, extent, identity, crosses);
        CHECK(index.cells.empty());
        index.Add(&marker1, center, extent, turn, crosses);
        index.Add(&marker1, center, extent, turn, crosses);
        index.Add(&marker2, center, extent, turn, crosses);
        CHECK(!index.Find(-1, 0) && index.cells.size() == 1);
        auto* list = index.Find(0, 0);
        CHECK(list && list->size() == 2 && list->front() == &marker1 && list->back() == &marker2);
    }
    std::puts("CELL neighbors: signed keys, rotation, crossing and duplicate suppression passed.");
    std::puts("CELL scene: 11 slots, 4 terrain nodes, culling, shared portals, rollback and release passed.");
}

void CheckTiles()
{
    NiPointer<NiNode> root(new NiNode(0)), child(new NiNode(0)), leaf(new NiNode(0));
    root->AddObjectAt(0, child);
    child->AddObjectAt(0, leaf);
    const NiFixedString name("Bip01 Spine");
    FnvSetSceneName(leaf.m_pObject, name);
    CHECK(FnvFindSceneObject<NiNode>(root.m_pObject, &name) == leaf.m_pObject);
    CHECK(!FnvFindSceneObject<NiNode>(root.m_pObject, nullptr));
    CHECK(!FnvFindSequence(nullptr, name));
    CHECK(!BSUtilities_GetObjectByName_00c4b470(nullptr, name, true));
    CHECK(!BSUtilities_GetObjectByName_00c4b470(root, NiFixedString(), true));
    CHECK(!BSUtilities_GetObjectByName_00c4b470(root, name, false));
    CHECK(!BSUtilities_GetObjectByName_004ade00(root.m_pObject, NiFixedString("Absent")));
    CHECK(BSUtilities_GetObjectByName_004ade00(root.m_pObject, name) == leaf.m_pObject);
    CHECK(BSUtilities_GetObjectByName_004ade00(static_cast<NiAVObject*>(leaf.m_pObject), name) == leaf.m_pObject);
    std::puts("Scene names: self, descendant, missing name, null input and palette-only search passed.");
    Tile parent, local;
    CHECK(local.IsVisible());
    parent.spModel = root;
    local.spModel = child;
    root->m_uFlags |= 1u;
    CHECK(!local.IsVisible());
    Tile_AddHibernatingTile(&local);
    Tile_CheckHibernatingTiles();
    CHECK(FnvTile::HibernatingCount() == 1 && !FnvTile::PendingCount());
    root->m_uFlags &= ~1u;
    child->m_uFlags |= 1u;
    CHECK(!local.IsVisible());
    child->m_uFlags &= ~1u;
    CHECK(local.IsVisible());
    Tile_CheckHibernatingTiles();
    CHECK(!FnvTile::HibernatingCount() && Tile_GetNextDirtyTile(true) == &local);
    CHECK(!FnvTile::PendingCount());
    std::puts("Visibility: culled parent or model blocked the update; visible model queued once.");
    AttachTileExtra(nullptr, root);
    AttachTileExtra(&parent, nullptr);
    CHECK(root->m_usExtraDataSize == 0);
    AttachTileExtra(&parent, root);
    CHECK(!Tile::GetTileFromNode(root)); // menu key not initialized

    NiFixedString key("Tileptr");
    DAT_011f34cc = &key;
    CHECK(!Tile::GetTileFromNode(nullptr));
    CHECK(Tile::GetTileFromNode(root) == &parent);
    CHECK(Tile::GetTileFromNode(child) == &parent);
    CHECK(!Tile::GetTileFromNode(leaf)); // not a recursive search
    local.SeverExtraData();
    CHECK(Tile::GetTileFromNode(root) == &parent);
    NiPointer<NiStringExtraData> other(new NiStringExtraData);
    other->SetName(key);
    CHECK(child->AddExtraData(other));
    CHECK(!Tile::GetTileFromNode(child)); // wrong payload type must not become a Tile*
    CHECK(child->RemoveExtraDataAt(0));
    AttachTileExtra(&local, child);
    AttachTileExtra(&parent, child);
    CHECK(parent.spModel.m_pObject == root.m_pObject);
    CHECK(child->m_usExtraDataSize == 1 && Tile::GetTileFromNode(child) == &local);
    CHECK(Tile::GetTileFromNode(leaf) == &local);
    const auto refs = child->NiRefObject::GetRefCount();
    std::printf("Lookup: root=parent child=local leaf=local; child references=%u\n", refs);
    {
        auto pin = child->FindExtraData(key);
        CHECK(pin && pin->GetRefCount() == 2);
        CHECK(!child->RemoveExtraDataAt(1));
        CHECK(child->RemoveExtraDataAt(0));
        CHECK(pin->GetRefCount() == 1 && local.spModel.m_pObject == child.m_pObject);
        CHECK(Tile::GetTileFromNode(child) == &parent);
    }
    CHECK(!local.spModel && local.pParent == &parent && child->NiRefObject::GetRefCount() == refs - 1);
    std::printf("Unpin: parent repaired, model released; child references=%u\n",
                child->NiRefObject::GetRefCount());
    local.spModel = child;
    AttachTileExtra(&local, child);
    local.SeverExtraData();
    CHECK(!Tile::GetTileFromNode(child)); // present but severed: do not fall back
    CHECK(child->RemoveExtraDataAt(0) && local.spModel.m_pObject == child.m_pObject);
    CHECK(root->RemoveExtraDataAt(0) && !parent.spModel);
    local.Release();
    parent.Release();
    DAT_011f34cc = nullptr;
}

void CheckRelease(bool early)
{
    const auto context = FnvMemory::Context();
    const auto start = notifications;
    const auto warned = warnings;
    NiPointer<NiNode> root(new NiNode(0)), model(new NiNode(0));
    root->AddObjectAt(0, model);
    TileText neighbor;
    Tile* tile = new TileText;
    tile->SetParent(&neighbor, nullptr);
    tile->spModel = model;
    AttachTileExtra(tile, model);
    CHECK(Tile::GetTileFromNode(model) == tile && model->NiRefObject::GetRefCount() == 3);
    CHECK(neighbor.xChildren.m_kItemCount.m_uiCount == 1 && neighbor.GetFloat(0xfb6) == 1);
    focus = {tile, tile, &neighbor, &neighbor, tile};
    FnvTile::QueueModel(tile);
    FnvTile::QueueModel(&neighbor);
    FnvTile::QueueModel(tile);
    Tile_AddDirtyTile(tile);
    Tile_AddHibernatingTile(tile);
    CHECK(FnvTile::ModelCount() == 2 && FnvTile::HibernatingCount() == 1);
    CHECK(Tile_GetNextDirtyTile(false) == tile);
    auto* buffer = tile->xTraits.pBuffer;
    CHECK(FnvMemory::Size(buffer) >= 16 * sizeof(Tile::Value*));
    for (int i = 21; i >= 0; --i)
        tile->GetOrCreateTraitValue(i)->fValue = static_cast<float>(i);
    CHECK(tile->xTraits.iSize == 22 && tile->GetFloat(17) == 17);
    auto* value = tile->GetValue(17);
    value->pString = static_cast<char*>(FnvMemory::Allocate(25));
    auto* text = value->pString;
    auto* dependent = neighbor.GetOrCreateTraitValue(31);
    dependent->AppendFloatAction(Tile::VA_COPY, 2.5f);
    dependent->Tile_Value_AddRefValueAction(Tile::VA_ADD, tile, 17);
    CHECK(dependent->actions->GetFloat() == 2.5f);
    auto* reference = dependent->actions->next;
    CHECK(reference->GetReference() == value && reference->GetFloat() == 17);
    value->Tile_Value_AddRefValueAction(Tile::VA_ADD, &neighbor, 31);
    value->Tile_Value_AddRefValueAction(Tile::VA_ADD, tile, 17);
    for (auto* owner : {tile, static_cast<Tile*>(&neighbor), tile}) {
        auto* fade = FnvTile::NewFade();
        *fade = {0, 1, 0, 1, 17, owner, 0};
        FnvTile::AddFade(fade);
    }
    buffer = tile->xTraits.pBuffer;
    if (early) {
        tile->Release();
        tile->Release();
        CHECK(notifications == start + 1 && (tile->uiFlags & 0x6000) == 0x6000);
        CHECK(!tile->xTraits.pBuffer && !tile->pParent);
        CHECK(tile->spModel.m_pObject == model.m_pObject && !model->m_pkParent);
        CHECK(!Tile::GetTileFromNode(model) && garbage.empty());
    }
    delete tile;
    CHECK(warnings == warned && notifications == start + 2 && FnvMemory::Context() == context);
    CHECK(!reference->GetReference() && !reference->GetFloat());
    CHECK(!FnvMemory::Size(buffer) && !FnvMemory::Size(value) && !FnvMemory::Size(text));
    CHECK(!focus.pActiveTile && !focus.pActiveMenu && !focus.pActiveTileAlt);
    CHECK(focus.pTile0D4 == &neighbor && focus.pMenu0D8 == &neighbor);
    CHECK(!neighbor.xChildren.m_kItemCount.m_uiCount && neighbor.GetFloat(0xfb6) == 0);
    CHECK(FnvTile::ModelCount() == 1 && FnvTile::ModelAt(0) == &neighbor);
    CHECK(!FnvTile::PendingCount() && !FnvTile::HibernatingCount());
    CHECK(FnvTile::fades.item && FnvTile::fades.item->tile == &neighbor && !FnvTile::fades.next);
    CHECK(!model->m_pkParent && !Tile::GetTileFromNode(model));
    CHECK(garbage.size() == 1 && garbage.front().m_pObject == model.m_pObject);
    CHECK(model->NiRefObject::GetRefCount() == 2);
    garbage.clear();
    CHECK(model->NiRefObject::GetRefCount() == 1);
    neighbor.Release();
    CHECK(!focus.pTile0D4 && !focus.pMenu0D8 && !FnvTile::ModelCount() && !FnvTile::fades.item);
    std::printf("TileText (%s): one release, one base cleanup, one deferred model.\n", early ? "pre-released" : "fresh");
}

void CheckShutdown(NiFixedString& key)
{
    NiPointer<NiNode> model(new NiNode(0));
    Tile* owner = new TileText;
    owner->spModel = model;
    AttachTileExtra(owner, model);
    {
        TileText other;
        other.spModel = model;
        other.SeverExtraData();
        CHECK(Tile::GetTileFromNode(model) == owner);
    }
    DAT_011f34cc = nullptr;
    delete owner;
    DAT_011f34cc = &key;
    CHECK(!Tile::GetTileFromNode(model));
    CHECK(model->RemoveExtraDataAt(0));
    garbage.clear();
    CHECK(model->NiRefObject::GetRefCount() == 1);
    std::puts("Shared model and menu shutdown cleanup passed.");
}

void CheckSkyLifetime();
void CheckCombatStorage();

#if defined(_M_IX86)
static void CheckSceneTransforms()
{
    NiNode receiver(0);
    NiAVObject& av = receiver;
    const NiAVObject& view = av;
    const auto flags = av.m_uFlags;
    av.m_kLocal.m_Translate.x = -31.0f;
    av.m_kWorld.m_fScale = 3.5f;
    av.m_kWorld.m_Rotate.m_pEntry[2][2] = 12.0f;
    auto& rotation = av.NiAVObject_GetRotate_006a9540();
    CHECK(&rotation == &av.m_kLocal.m_Rotate);
    CHECK(&rotation == &view.GetRotate() && &rotation == &av.GetLocalRotateStub());
    rotation.m_pEntry[2][2] = -4.0f;
    const auto& world = view.NiAVObject_GetWorldRotate();
    const auto& translation = av.NiAVObject_GetWorldTranslate();
    CHECK(&world == &av.m_kWorld && &translation == &world.m_Translate);
    NiPoint3 next;
    next.x = 1.25f; next.y = -7.0f; next.z = 19.5f;
    av.NiAVObject_SetWorldTranslate(&next);
    next.z = 0.0f;
    CHECK(translation.x == 1.25f && translation.y == -7.0f && translation.z == 19.5f);
    CHECK(av.m_kLocal.m_Translate.x == -31.0f && view.GetRotate().m_pEntry[2][2] == -4.0f);
    CHECK(world.m_Rotate.m_pEntry[2][2] == 12.0f && world.m_fScale == 3.5f);
    CHECK(av.m_uFlags == flags);
}

static void CheckAlwaysDraw()
{
    struct Redirect final : NiNode {
        Redirect() : NiNode(0) {}
        unsigned installs = 0;
        const NiRTTI* GetRTTI() const override {
            static const NiRTTI derived("Redirect", &NiNode::ms_kRTTI);
            return &derived;
        }
        void SetObjectBound(NiBound* incoming) override {
            CHECK(incoming != nullptr);
            auto* other = ::new (FnvMemory::Allocate(sizeof(NiBound))) NiBound;
            other->m_kCenter.x = other->m_kCenter.y = other->m_kCenter.z = 7.0f;
            other->m_fRadius = 8.0f;
            FnvMemory::Free(incoming);
            ++installs;
            NiNode::SetObjectBound(other);
        }
    } node;
    node.m_uFlags |= 0x800;
    auto old = node.m_uFlags;
    node.NiAVObject_SetAlwaysDraw(false);
    CHECK(node.installs == 1 && node.m_uFlags == ((old & ~0x800u) | 0x80000u));
    auto& bound = node.GetBoundingVolume();
    CHECK(!bound.m_kCenter.x && !bound.m_kCenter.y && !bound.m_kCenter.z && !bound.m_fRadius);
    bound.m_kCenter.y = 19;
    NiPointer<NiNode> child(new NiNode(0)), leaf(new NiNode(0));
    node.AddObjectAt(2, child);
    child->AddObjectAt(0, leaf);
    auto before = leaf->GetRefCount();
    BSUtilities_SetAlwaysDraw(nullptr);
    BSUtilities_SetAlwaysDraw(&node);
    CHECK(node.installs == 1 && &node.GetBoundingVolume() == &bound && bound.m_kCenter.y == 19);
    CHECK(leaf->GetRefCount() == before);
    for (auto* n : {static_cast<NiNode*>(&node), child.m_pObject, leaf.m_pObject}) {
        CHECK((n->m_uFlags & 0x2800) == 0x2800 && n->GetBoundingVolume().m_fRadius == 1.0f);
    }
    bound.m_fRadius = 11;
    node.NiAVObject_SetAlwaysDraw(false);
    CHECK(node.installs == 1 && (node.m_uFlags & 0x2800) == 0x2000 && bound.m_fRadius == 11);
}

static void CheckSceneBounds()
{
    NiNode receiver(0);
    NiAVObject& av = receiver;
    const NiAVObject& view = receiver;
    av.SetObjectBound(nullptr);
    const auto flags = av.m_uFlags;
    CHECK(&av.GetBoundingVolume() == &DAT_011f4288);
    CHECK(&view.NiAVObject_GetWorldBound() == &DAT_011f4288);
    CHECK(receiver.NiAVObject_GetWorldBound() == &DAT_011f4288);
    CHECK(FnvScene::WorldBound(&receiver) == &DAT_011f4288);
    CHECK(FnvScene::WorldBound(&view) == &DAT_011f4288);
    CHECK(&FnvScene::WorldCenter(&receiver) == &DAT_011f4288.m_kCenter);
    CHECK(av.m_uFlags == flags && !av.m_kWorldBound);
    av.EnsureWorldBound();
    auto& attached = av.GetBoundingVolume();
    const auto& borrowed = view.NiAVObject_GetWorldBound();
    CHECK(&attached == &borrowed && &borrowed != &DAT_011f4288);
    CHECK(receiver.NiAVObject_GetWorldBound() == &attached);
    CHECK(FnvScene::WorldBound(&receiver) == &attached);
    CHECK(FnvScene::WorldBound(&view) == &attached);
    CHECK(&attached.GetNavMeshData() == &borrowed.m_kCenter);
    CHECK(attached.FUN_006815c0() == &attached.m_kCenter);
    attached.GetNavMeshData().z = 2.5f;
    CHECK(borrowed.m_kCenter.z == 2.5f);
    for (float radius : {-1.25f, 0.0f, 41.25f}) {
        attached.m_fRadius = radius;
        CHECK(attached.GetRadius() == radius && borrowed.GetRadius() == radius);
        CHECK(receiver.GetWorldBoundRadius() == radius);
        CHECK(FnvScene::WorldBound(&receiver)->GetRadius() == radius);
        CHECK(attached.FUN_0084d030() == radius && borrowed.FUN_0084d030() == radius);
    }
    struct PointView { float x, y, z; };
    struct Position { PointView center; unsigned guard; } position = {{}, 0xabcdef01u};
    attached.m_kCenter.x = -4.0f;
    attached.m_kCenter.y = 7.0f;
    const auto& center = FnvScene::WorldCenter(&receiver);
    CHECK(&center == &attached.m_kCenter);
    const auto actor = FnvScene::Snapshot(&receiver);
    const auto decal = FnvScene::Snapshot<PointView>(&receiver);
    FnvScene::CopyCenter(position.center, center);
    FnvScene::CopyCenter(attached.m_kCenter, position.center);
    attached.m_kCenter.z = 18.0f;
    attached.m_fRadius = 0.0f;
    CHECK(center.z == 18.0f && receiver.GetWorldBoundRadius() == 0.0f);
    CHECK(position.guard == 0xabcdef01u && position.center.z == 2.5f);
    av.SetObjectBound(nullptr);
    CHECK(actor.center.x == -4.0f && actor.center.y == 7.0f && actor.center.z == 2.5f && actor.radius == 41.25f);
    CHECK(decal.center.x == -4.0f && decal.center.y == 7.0f && decal.center.z == 2.5f && decal.radius == 41.25f);
    CHECK(&av.GetBoundingVolume() == &DAT_011f4288);

    auto set = [](NiBound& s, float x, float y, float z, float r) {
        s.m_kCenter.x = x; s.m_kCenter.y = y; s.m_kCenter.z = z; s.m_fRadius = r;
    };
    NiBound a, b;
    set(a, 0, 0, 0, 5);
    set(b, 3, 0, 0, 2);
    a.Merge(&b);
    CHECK(a.m_fRadius == 5 && a.m_kCenter.x == 0);
    b.Merge(&a);
    CHECK(b.m_fRadius == 5 && b.m_kCenter.x == 0);
    b.Merge(&b);
    CHECK(b.m_fRadius == 5 && b.m_kCenter.x == 0);
    for (float d : {0.5e-6f, 1.0e-6f, 2.0e-6f}) {
        set(a, 0, 0, 0, 1);
        set(b, d, 0, 0, 1);
        a.Merge(&b);
        CHECK(a.m_kCenter.x == (d > 1.0e-6f ? d * 0.5f : 0.0f));
        CHECK(a.m_fRadius > 1 && b.m_fRadius == 1 && b.m_kCenter.x == d);
    }
    NiNode parent(4);
    parent.EnsureWorldBound();
    auto& result = *reinterpret_cast<NiBound*>(parent.m_kWorldBound);
    set(result, 10, 11, 12, 13);
    auto attach = [&](unsigned index) -> NiBound& {
        auto* node = new NiNode(0);
        node->EnsureWorldBound();
        parent.AddObjectAt(index, node);
        return *reinterpret_cast<NiBound*>(node->m_kWorldBound);
    };
    set(attach(1), 100, 100, 100, 0);
    parent.UpdateWorldBound();
    CHECK(result.m_fRadius == 13);
    set(attach(2), 1, 2, 3, 1);
    set(attach(3), 1, 5, 7, 2);
    parent.m_uFlags |= 0x2000u;
    parent.UpdateWorldBound();
    CHECK(result.m_fRadius == 13);
    parent.m_uFlags &= ~0x2000u;
    parent.UpdateWorldBound();
    CHECK(result.m_fRadius == 4 && result.m_kCenter.x == 1);
    CHECK(std::fabs(result.m_kCenter.y - 3.8f) < 1e-6f);
    CHECK(std::fabs(result.m_kCenter.z - 5.4f) < 1e-6f);
}

static void CheckScenePasses()
{
    struct Probe final : NiNode {
        Probe() : NiNode(0) {}
        NiNode* nextParent = nullptr;
        NiUpdateData* input = nullptr;
        unsigned normal = 0, selected = 0, upward = 0;
        void UpdateDownwardPass(NiUpdateData& data, unsigned flags) override {
            CHECK(&data == input && flags == 0);
            ++normal;
            m_pkParent = nextParent;
        }
        void UpdateSelectedDownwardPass(NiUpdateData& data, unsigned flags) override {
            CHECK(&data == input && flags == 0);
            ++selected;
            m_pkParent = nextParent;
        }
        void UpdateUpwardPass() override { ++upward; }
    };
    Probe child, a, b;
    NiUpdateData data;
    child.input = &data;
    child.nextParent = &a;
    child.Update(data);
    CHECK(child.normal == 1 && !child.selected && a.upward == 1);
    child.nextParent = &b;
    child.UpdateSelected(data);
    CHECK(child.normal == 1 && child.selected == 1 && a.upward == 1 && b.upward == 1);
    child.nextParent = nullptr;
    child.Update(data);
    child.UpdateSelected(data);
    CHECK(child.normal == 2 && child.selected == 2 && a.upward == 1 && b.upward == 1);

    struct BoundProbe final : NiNode {
        BoundProbe() : NiNode(0) {}
        NiNode* nextParent = nullptr;
        unsigned calls = 0;
        void UpdateWorldBound() override {
            ++calls;
            m_pkParent = nextParent;
        }
    } bounds;
    bounds.m_pkParent = &a;
    bounds.nextParent = &b;
    bounds.UpdateUpwardPass();
    CHECK(bounds.calls == 1 && a.upward == 2 && b.upward == 1);
    bounds.nextParent = nullptr;
    bounds.UpdateUpwardPass();
    bounds.UpdateUpwardPass();
    CHECK(bounds.calls == 3 && a.upward == 2 && b.upward == 2);
    unsigned char snapshot[sizeof(bounds)];
    std::memcpy(snapshot, &bounds, sizeof(bounds));
    for (bool value : {true, false}) {
        bounds.SetMaterialNeedsUpdate(value);
        bounds.SetDefaultMaterialNeedsUpdateFlag(value);
        bounds.UpdateEffectsDownward(nullptr);
        CHECK(!std::memcmp(snapshot, &bounds, sizeof(bounds)));
    }
}

static void CheckPostLink()
{
    NiStream stream;
    for (unsigned version : {0x0500000au, 0x0500000bu, 0x14020007u}) {
        stream.m_uiNifFileVersion = version;
        NiPointer<NiNode> node(new NiNode(0));
        NiPointer<NiExtraData> first(static_cast<NiExtraData*>(NiVertWeightsExtraData_CreateObject()));
        NiPointer<NiExtraData> last(static_cast<NiExtraData*>(NiVertWeightsExtraData_CreateObject()));
        NiPointer<NiExtraData> keep(new NiStringExtraData);
        if (version < 0x0500000b) {
            node->m_ppkExtra = reinterpret_cast<NiExtraData**>(first.m_pObject);
            first->m_kName.m_kHandle = reinterpret_cast<char*>(keep.m_pObject);
            keep->m_kName.m_kHandle = reinterpret_cast<char*>(last.m_pObject);
        } else {
            CHECK(node->AddExtraData(first) && node->AddExtraData(keep) && node->AddExtraData(last));
            CHECK(first->GetRefCount() == 2 && last->GetRefCount() == 2);
        }
        NiObject* object = node.m_pObject;
        object->PostLinkObject(stream);
        CHECK(node->m_usExtraDataSize == 1 && node->m_ppkExtra[0] == keep.m_pObject);
        CHECK(keep->m_kName.m_kHandle && node->GetExtraData(keep->m_kName) == keep.m_pObject);
        CHECK(first->GetRefCount() == 1 && last->GetRefCount() == 1 && keep->GetRefCount() == 2);
        CHECK(node->RemoveExtraDataAt(0) && keep->GetRefCount() == 1);
    }
}
#endif

int main()
{
    CHECK(FnvMemory::Initialize());
    // Force a free block on either side of an occupancy-word boundary.
    for (unsigned bytes : {1008u, 1024u, 1040u, 2048u, 2064u}) {
        void* block = FnvMemory::Allocate(bytes);
        void* tail = FnvMemory::Allocate(4096);
        CHECK(block && tail);
        FnvMemory::Free(block);
        void* reuse = FnvMemory::Allocate(bytes);
        CHECK(reuse == block);
        FnvMemory::Free(reuse);
        FnvMemory::Free(tail);
    }
    CHECK(!FnvMenu::IsVisible(1007));
    for (int id : {1000, 1001, 1007, 1084, 1085})
        FnvMenu::SetVisible(id, true);
    CHECK(!FnvMenu::IsVisible(1000) && !FnvMenu::IsVisible(1085));
    CHECK(FnvMenu::IsVisible(1001) && FnvMenu::IsVisible(1084) && FnvMenu::IsVisible(1007));
    FnvMenu::SetVisible(1007, false);
    CHECK(!FnvMenu::IsVisible(1007) && FnvMenu::IsVisible(1001) && FnvMenu::IsVisible(1084));
    FnvMenu::SetVisible(1001, false);
    FnvMenu::SetVisible(1084, false);
    std::puts("Menu visibility: loading state, independent entries and ID bounds passed.");
    NiGlobalStringTable__SDMInit();
    const auto before = NiRefObject::ms_lObjectCount;
#if defined(_M_IX86)
    CheckScenePasses();
    CheckSceneBounds();
    CheckAlwaysDraw();
    CheckSceneTransforms();
    CHECK(NiRefObject::ms_lObjectCount == before);
    CheckPostLink();
    CHECK(NiRefObject::ms_lObjectCount == before);
#endif
    CheckCombatStorage();
    CHECK(NiRefObject::ms_lObjectCount == before);
    CheckSkyLifetime();
    CHECK(NiRefObject::ms_lObjectCount == before);
    CheckCellScene();
    CheckCellPhysics();
    CheckCollisionLookup();
    CheckTiles();
    garbage.clear();
    {
        NiFixedString key("Tileptr");
        DAT_011f34cc = &key;
        CheckRelease(false);
        CheckRelease(true);
        CheckShutdown(key);
#if defined(_M_IX86)
        {
            TileText root, outside;
            auto& list = root.xChildren;
            auto* last = new TileText;
            auto* first = new TileText;
            auto* middle = new TileText;
            last->SetParent(&root, nullptr);
            first->SetParent(&root, &outside);
            middle->SetParent(&root, first);
            CHECK(list.m_kItemCount.m_uiCount == 3 && list.m_pkTail->tile == last);
            CHECK(FnvTile::RemoveChild(list, &outside) == &outside && list.m_kItemCount.m_uiCount == 3);
            auto* pos = list.m_pkHead;
            CHECK(&FnvTile::NextTile(pos) == &list.m_pkHead->tile && list.m_pkHead->tile == first);
            auto* slot = pos;
            CHECK(FnvTile::NextTile(pos) == middle && pos == list.m_pkTail);
            CHECK(FnvTile::RemoveChild(list, middle) == middle && list.m_kItemCount.m_uiCount == 2);
            CHECK(list.m_pkHead->next == pos && pos->previous == list.m_pkHead);
            NiTPointerAllocator<unsigned> pool;
            void* reused = pool.Allocate();
            CHECK(reused == slot);
            pool.Deallocate(reused);
            delete middle;
            CHECK(FnvTile::NextTile(pos) == last && !pos);
            delete FnvTile::RemoveChild(list, last);
            CHECK(list.m_pkHead == list.m_pkTail && !list.m_pkTail->next);
            delete FnvTile::RemoveChild(list, first);
            CHECK(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount);
            CHECK(root.GetFloat(0xfb6) == 0.0f);
        }
#endif
        const auto start = notifications;
        Tile* tree = new TileText;
        Tile* child = new TileText;
        Tile* leaf = new TileText;
        child->SetParent(tree, nullptr);
        leaf->SetParent(child, nullptr);
        delete tree;
        CHECK(notifications == start + 6 && !warnings);
        CHECK(!FnvMemory::Size(tree) && !FnvMemory::Size(child) && !FnvMemory::Size(leaf));
        DAT_011f34cc = nullptr;
    }
    { Tile fallback; }
    CHECK(warnings == 1);
    std::puts("Recursive child release and base-only fallback passed.");
    CHECK(NiRefObject::ms_lObjectCount == before);
    NiGlobalStringTable__SDMShutdown();
    std::printf("Sever: no fallback, model preserved; net live objects=%u\n",
                NiRefObject::ms_lObjectCount - before);
}
