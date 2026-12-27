#include <cassert>
#include <cstddef>
#include <cstring>
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkMemoryRouter.h"
#include "hkArray.h"
#include "hkVector4.h"
#include "fnv_native_havok_memory.h"
#include "arrays.inl"

static_assert(sizeof(S00c70de0_ArrayLocalForm) == 12 && sizeof(ArrayVectorLocal_00c70de0) == 16);
static_assert(sizeof(MeshArray<int>) == 12 && sizeof(MeshTriangle) == 16);

struct Heap : bhkMemoryAllocator {
    int allocations = 0, releases = 0, oldBytes = 0;
    void* blockAlloc(int bytes) override {
        ++allocations;
        return bhkMemoryAllocator::blockAlloc(bytes);
    }
    void* bufAlloc(int& bytes) override {
        bytes += 4;
        void* p = blockAlloc(bytes);
        std::memset(p, 0x5a, bytes);
        return p;
    }
    void* bufRealloc(void* old, int previous, int& bytes) override {
        oldBytes = previous;
        return hkMemoryAllocator::bufRealloc(old, previous, bytes);
    }
    void blockFree(void* p, int bytes) override {
        if (p) ++releases;
        bhkMemoryAllocator::blockFree(p, bytes);
    }
};

template<int Stride>
static void checkVertexGrowth(Heap& heap) {
    struct Item { unsigned char bytes[Stride]; };
    Item input[3]{};
    input[1].bytes[Stride-1] = 0x27;
    hkArrayBase<Item> data(input, 2, 3);
    const int allocated = heap.allocations, freed = heap.releases;
    data.GrowArrayCapacity(heap, 3);
    assert(data.m_data == input && heap.allocations == allocated);
    data.GrowArrayCapacity(heap, 4);
    assert(data.m_data != input && data.getSize() == 2 && data.getCapacity() == 6 + 4/Stride);
    assert(data.m_data[1].bytes[Stride-1] == 0x27 && data.m_data[2].bytes[0] == 0x5a);
    assert(heap.releases == freed);
    const int old = data.getCapacity();
    data._setSize(heap, 2 * old + 1);
    assert(data.getSize() == 2 * old + 1 && data.getCapacity() == data.getSize() + 4/Stride);
    assert(heap.oldBytes == old * Stride && data.m_data[1].bytes[Stride-1] == 0x27);
    heap.bufFree(data.m_data, data.getCapacity() * Stride);
    assert(heap.allocations == allocated + 2 && heap.releases == freed + 2);
}

template<class T>
static void checkTagGrowth(Heap& heap) {
    T local[] = {T(12), T(63), T(47)};
    TagArray<T> values;
    values.data = local;
    values.size = 2;
    values.capacity = int(0x80000003u);
    const int freed = heap.releases;
    values.reserve(&heap, 3);
    assert(values.data == local);
    values.reserve(&heap, 5);
    assert(values.data != local && values.size == 2);
    assert(values.capacity == 6 + int(4 / sizeof(T)));
    assert(values.data[0] == T(12) && values.data[1] == T(63));
    assert(reinterpret_cast<unsigned char*>(values.data + 2)[0] == 0x5a);
    assert(heap.releases == freed && local[2] == T(47));
    values.release(&heap);
    assert(heap.releases == freed + 1 && !values.size);
}

static void checkWeld(bool preserveOrder) {
    MeshVertex points[5];
    points[0].quad = _mm_setr_ps(3, 0, 0, 11);
    points[1].quad = _mm_setr_ps(-2, 0, 0, 12);
    points[2].quad = _mm_setr_ps(-1, 0, 0, 13); // exactly at tolerance
    points[3].quad = _mm_setr_ps(-2, 0, 1.001f, 14);
    points[4].quad = _mm_setr_ps(3, 0, 0, 15); // ignore w for distance
    MeshTriangle triangles[] = {{1,2,3,19}, {1,3,4,29}, {0,1,4,39}};
    ScriptProgram mesh{{points,5,int(0x80000005u)}, {triangles,3,int(0x80000003u)}};
    MeshArray<int> vertices{nullptr,0,int(0x80000000u)}, faces = vertices;
    hkMemoryAllocator_ProcessEntries_00da12b0(&mesh, 1.f, preserveOrder, &vertices, &faces);
    assert(vertices.size == 5 && faces.size == 3);
    assert(mesh.vertices.data == points && mesh.vertices.size == 3);
    assert(mesh.triangles.data == triangles && mesh.triangles.size == 1);
    int a = preserveOrder ? 0 : 2, b = preserveOrder ? 1 : 0, c = preserveOrder ? 2 : 1;
    assert(vertices[0] == a && vertices[1] == b && vertices[2] == b);
    assert(vertices[3] == c && vertices[4] == a);
    assert(points[a].quad.m128_f32[3] == 11 && points[b].quad.m128_f32[3] == 12);
    assert(points[c].quad.m128_f32[3] == 14);
    assert(faces[0] == -1 && faces[1] == 0 && faces[2] == -1);
    assert(triangles[0].a == b && triangles[0].b == c && triangles[0].c == a);
    assert(triangles[0].material == 29);
    vertices.reset();
    faces.reset();
}

template<class T>
static void testSplice(Heap& heap) {
    T initial[] = {3,4,5,6,7,8,9,10,11};
    T more[] = {31,32,33,34,35};
    HkSpliceArray<T> a{initial, 6, 0x80000008u};
    const int old = heap.allocations;
    a.insertRange(heap, 1, more, 2);
    assert(a.data == initial && a.count == 8 && a.data[1] == 31 && a.data[7] == 8);
    assert(initial[8] == 11 && heap.allocations == old);
    a.splice(heap, 2, 3, more + 2, 1);
    assert(a.count == 6 && a.data[2] == 33 && a.data[3] == 6 && a.data[5] == 8);
    a.splice(heap, 1, 1, more, 5);
    assert(a.data != initial && a.count == 10 && a.capacity == 16 + 4 / sizeof(T));
    assert(a.data[5] == 35 && a.data[6] == 33 && a.data[9] == 8 && initial[8] == 11);
    heap.bufFree(a.data, a.capacity * sizeof(T));
}

static void testCallers(Heap& heap) {
    testSplice<int>(heap);
    testSplice<short>(heap);
    int one[] = {8,9}, two[] = {12,13};
    ItemCD17 items[] = {{ {}, one, 2 }, { {}, two, 2 }};
    EntryCD17 entries[] = {{0,items}, {0,nullptr}, {0,items+1}};
    FUN_00cd1710_C debugger{};
    debugger.m_pEntries = entries;
    debugger.m_iNumEntries = 3;
    SinkCD17 sink{{nullptr,0,0x80000000u}};
    debugger.hkVisualDebugger_getCurrentProcesses(&sink);
    assert(sink.count == 4 && sink.data[0] == 8 && sink.data[3] == 13);
    heap.bufFree(sink.data, sink.capacity * 4);
    P154Array merged;
    merged.append(one[1]);
    merged.insert(two, 0, 2);
    assert(merged.count == 3 && merged.data[0] == 12 && merged.data[2] == 9);
    merged.clear();
    CE6Array vertices;
    vertices.resize(7);
    assert(vertices.size == 7 && vertices.capacity == 7 && sizeof(*vertices.data) == 16);
    vertices.resize(8);
    assert(vertices.capacity == 14 && heap.oldBytes == 112);

    alignas(hkaSkeleton) unsigned char bytes[sizeof(hkaSkeleton)]{};
    auto* skeleton = reinterpret_cast<hkaSkeleton*>(bytes);
    short parents[] = {-1, 0, 1, 2, -1};
    skeleton->m_parentIndices.m_data = parents;
    short storage[6] = {};
    ScanObj chain{{storage,0,0x80000006u}};
    unsigned char ok = 0;
    assert(WalkChainUntilLimit(&ok, skeleton, 1, 3, &chain) == &ok && ok);
    assert(chain.count == 3 && storage[0] == 1 && storage[1] == 2 && storage[2] == 3);
    chain.count = 0;
    WalkChainUntilLimit(&ok, skeleton, -1, 4, &chain);
    assert(!ok && chain.count == 2 && storage[0] == -1 && storage[1] == 4);
    chain.count = 0;
    WalkChainUntilLimit(&ok, skeleton, 0, 0, &chain);
    assert(ok && chain.count == 1 && storage[0] == 0);
}

static void checkGeometry(Heap& heap) {
    using namespace fnv_00e237b0;
    int a, b;
    void* borrowed[] = {&a};
    FUN_00e237b0_Owner owner{nullptr, {borrowed, 1, 0x80000001u}};
    FUN_00e237b0_Input leaf{};
    leaf.entry = &b;
    const int before = heap.releases;
    assert(owner.hkgpMeshInternals_SimpleCollector_addLeaf(&leaf) == 1.0);
    assert(owner.list.size == 2 && owner.list.data != borrowed && heap.releases == before);
    assert(owner.list.data[0] == &a && owner.list.data[1] == &b && borrowed[0] == &a);
    heap.bufFree(owner.list.data, 4 * owner.list.capacityAndFlags);

    FUN_00e25ba0_cls mesh{};
    mesh.hkgpTriangulatorType_struct_hkgpTriangulatorBase_VertexBase_struct_hkgpTriangulatorBase_TriangleBase_struct_hkgpTriangulatorBase_DefaultEdgeData_struct_hkContainerHeapAllocator_struct_hkContainerHeapAllocator_1_createEdgeDataHashTable();
    auto* t = mesh.m_pTable;
    assert(t && t->m_uiItemCount == 0x407 && t->m_cap == 0x407 && !t->m_unk0C);
    for (int i = 0; i < 0x407; ++i) {
        auto& slot = t->m_pSlots[i];
        assert(!slot.m_pData && !slot.m_unk04 && unsigned(slot.m_flags) == 0x80000000u);
    }
    const int freed = heap.releases;
    heap.bufFree(t->m_pSlots, t->m_cap * 12);
    heap.blockFree(t, 16);
    assert(heap.releases == freed + 2);

    FUN_00e22970_Item items[3]{};
    items[2].m_data[11] = 909;
    FUN_00e22970_Cls store{items, 1, int(0x80000001u)};
    store.AppendItems(&heap, items + 1, 2);
    assert(store.m_uiItemCount == 3 && store.m_pItems[2].m_data[11] == 909);
    heap.bufFree(store.m_pItems, store.m_pRayCursor * 48);

    S00e22640_Pair pairs[] = {{1,2},{3,4}};
    S00e22640_Arr array{{nullptr,0,int(0x80000000u)}};
    array.hkArrayBase_struct_hkgpMeshBase_Edge_append(&heap, pairs, 2);
    assert(array.m_iElementCount == 2 && array.m_data[0].lo == 1 && array.m_data[1].hi == 4);
    heap.bufFree(array.m_data, array.getCapacity() * 8);

    S_e1ce10_ArrayLocalForm<S_e1ce10_ArrayLocalForm<int*>> buckets;
    buckets.SetSizeAndGrow(0x2000);
    buckets[8191].SetSizeAndGrow(2, &a);
    buckets[8191].AddBack(&b);
    assert(buckets[8191][1] == &a && buckets[8191][2] == &b);
}

// Test display sink for the external virtual calls, never linked into the port.
static void* removed[2];
static int observed;
void VObj::v00() { assert(false); }
void VObj::v01() { assert(false); }
void VObj::v02() { assert(false); }
void VObj::v03() { assert(false); }
void VObj::v04() { assert(false); }
void VObj::v05(void* object, void* tag, int flag) {
    assert(observed < 2 && tag == hkpConvexRadiusViewer_m_tag && !flag);
    removed[observed++] = object;
}

static void checkViewer(Heap& heap, Heap& temp) {
    int h = heap.allocations, t = temp.allocations;
    TaskArray<ProbeEntry, TempPolicy> normal, high;
    normal.reserve(2);
    high.reserve(3);
    normal.pushBackUnchecked({nullptr, 37, 99});
    normal.reserve(5);
    assert(normal[0].firstIndex == 37 && normal[0].secondIndex == 99);
    assert(temp.oldBytes == 16 && temp.allocations == t + 3 && heap.allocations == h);
    high.closeArray();
    normal.closeArray();
    normal.closeArray();
    assert(temp.releases == t + 3);

    PlaneVector local[2]{};
    local[0].quad = _mm_setr_ps(1,2,3,4);
    hkArrayBase<PlaneVector> planes(local, 1, 2);
    PlaneArray_reserve(planes, 3);
    assert(planes.getCapacity() == 4 && planes.m_data != local);
    assert(planes.m_data[0].m128_f32[3] == 4 && heap.releases == h);
    PlaneArray_release(planes);
    int count = 7;
    PlaneVector* data = allocatePlaneItems(heap, count);
    assert(count == 7 && data);
    heap.bufFree(data, count * 16);
    OutputArray shapes{nullptr,0,0x80000000u};
    shapes.append(nullptr);
    assert(shapes.m_iElementCount == 1 && shapes.m_data && !shapes.m_data[0]);
    heap.bufFree(shapes.m_data, shapes.m_iCapacityState * 4);

    VObj display;
    hkpConvexRadiusViewer_m_tag = &display;
    void* buffer[] = {&normal, &high};
    SpawnItem item{0, {buffer, 2, 0x80000002u}};
    SpawnItem* items[] = {&item};
    FUN_00d68b20_cls viewer{};
    viewer.m_18 = &display;
    viewer.m_30 = items;
    viewer.hkpConvexRadiusViewer_removeAllGeometries(0);
    assert(!item.arr.size && item.arr.data == buffer && item.arr.m_iCapacity == 0x80000002u);
    viewer.hkpConvexRadiusViewer_removeAllGeometries(0);
    assert(observed == 2 && removed[0] == &normal && removed[1] == &high);
    hkpConvexRadiusViewer_m_tag = nullptr;
    assert(heap.allocations == h + 3 && heap.allocations == heap.releases);
    assert(temp.allocations == t + 3);
}

template<class T> static void checkExport(T value) {
    HullTest::ExportArray<T> items;
    T scratch[2]{};
    items.init(scratch, 2);
    items.AddBack(value);
    items.reserve(3);
    assert(items.data != scratch && items.size == 1 && items.data[0] == value);
    assert(items.getCapacity() == 4 + 4/sizeof(T));
    items.clearAndFree();
}

static void checkConvexOutput(Heap& heap) {
    using namespace GeometryTest;
    S_00d76410_Vertex points[4]{};
    for (int i = 0; i < 3; ++i) {
        points[i].m_pObservedSource.m_vComponents = _mm_setr_ps(7, 8, float(i), 1);
        points[i].m_uiX = i;
        if (i < 2) points[i].m_next = points + i + 1;
    }
    S_00d76410_Triangle face{nullptr, 0, points + 2, points, points + 1};
    S_00d76410_Hull hull{};
    hull.m_iStridedVertexCount = 3;
    hull.m_kVertices = points;
    hull.m_iTriangleCount = 1;
    hull.m_uiTriangleCount = &face;
    hull.m_vScale.m_vComponents = _mm_set1_ps(2);
    hull.m_offset.m_vComponents = _mm_set1_ps(10);
    S_00d76410_Builder build{0, 0, &hull};
    hkVector4 prefix;
    prefix.m_vComponents = _mm_set1_ps(99);
    S_00d76410_Geometry out{{&prefix,1,int(0x80000001u)},{nullptr,0,int(0x80000000u)}};
    build.generateConvex(true, out);
    auto& verts = out.m_kVertices;
    auto& faces = out.m_uiTriangleCount;
    assert(verts.GetLogicalSize() == 4 && faces.GetLogicalSize() == 1);
    assert(!std::memcmp(verts.m_data, &prefix, 16));
    assert(!std::memcmp(verts.m_data + 3, &points[2].m_pObservedSource, 16));
    assert(faces.m_data[0].m_kPointA == 3 && faces.m_data[0].m_kPointB == 1);
    assert(faces.m_data[0].m_iThirdValue == 2 && faces.m_data[0].m_iMaterialIndex == -1);
    face.m_vertex2 = points + 3;
    build.generateConvex(false, out);
    assert(verts.GetLogicalSize() == 7 && faces.GetLogicalSize() == 2);
    assert(verts.m_data[6].m_vComponents.m128_f32[0] == 14);
    assert(faces.m_data[1].m_kPointA == 6 && faces.m_data[1].m_iThirdValue == -1);
    heap.bufFree(verts.m_data, verts.getCapacity() * 16);
    heap.bufFree(faces.m_data, faces.getCapacity() * 16);
}

static void checkCentroid() {
    using namespace FnvHavok;
    CentroidNode a{}, b{};
    a.next = &b;
    a.point = _mm_setr_ps(2, 7, -1, 18);
    b.point = _mm_setr_ps(6, -3, -5, 22);
    CentroidCache cache{};
    cache.head = &a;
    cache.count = 2;
    HullView hull{{}, reinterpret_cast<HullStateView*>(&cache)};
    const float invalid = 3.40282e38f;
    assert(DAT_0104e138 == static_cast<double>(invalid));
    cache.value = _mm_setr_ps(9, 8, 7, 0x1.fffffep127f);
    const auto* result = static_cast<const __m128*>(hull.centroid());
    assert(result == &cache.value && result->m128_f32[0] == 9);
    cache.value.m128_f32[3] = invalid;
    assert(hull.centroid() == result);
    assert(result->m128_f32[0] == 4 && result->m128_f32[1] == 2);
    assert(result->m128_f32[2] == -3 && result->m128_f32[3] == 0);
    assert(a.next == &b && cache.head == &a && cache.count == 2);
    cache.head = nullptr;
    cache.count = 0;
    assert(hull.centroid() == result && result->m128_f32[0] == 4);
    cache.value.m128_f32[3] = invalid;
    assert(hull.centroid() == result);
    for (float v : result->m128_f32) assert(v == 0);
}

static void checkHullReads() {
    using namespace FnvHavok;
    HullStateView state{};
    HullView hull{{}, &state};
    int face[5]{}, next[5]{};
    face[0] = reinterpret_cast<int>(next);
    state.firstFace = face;
    state.faceCount = 9;
    state.dimension = -1;
    state.vertexCount = 3;
    assert(hull.implementation() == &state && hull.dimension() == -1);
    assert(!hull.firstVertex() && hull.vertexCount() == 3);
    assert(hull.firstFace() == face && hull.faceCount() == 9);
    assert(Object_ReadPointedValue_00d75200(face) == face[0]);
    assert(!Object_ReadPointedValue_00d75200(next));
    state.dimension = 3;
    assert(hull.dimension() == 3);

    Impl impl{};
    Self shape{0, 0, &impl};
    PointNode a{}, b{};
    a.next = &b;
    a.source.getQuad() = _mm_setr_ps(7, 1, -4, 0);
    b.source.getQuad() = _mm_setr_ps(-2, 9, 3, 0);
    a.x = 1; a.y = -3; a.z = 6;
    b.x = 4; b.y = 2; b.z = -2;
    assert(Object_ReadPointedValue_00d75120(reinterpret_cast<int*>(&a)) == reinterpret_cast<int>(&b));
    assert(!Object_ReadPointedValue_00d75120(reinterpret_cast<int*>(&b)));
    assert(static_cast<void*>(Hkgpconvexhull_GetPayloadAddress(reinterpret_cast<PayloadOwner*>(&a))) == &a.source);
    for (auto& box : impl.boxes) {
        box.lo.getQuad() = _mm_set1_ps(1);
        box.hi.getQuad() = _mm_set1_ps(-1);
    }
    impl.u24 = impl.u28 = 0;
    auto empty = shape.ProcessEntries_00d75920(0, 1, 0);
    assert(empty.lo.x == 1 && empty.hi.x == -1);
    impl.u24 = reinterpret_cast<int>(&a);
    impl.u28 = 2;
    impl.scale.getQuad() = _mm_set1_ps(2);
    impl.offset.getQuad() = _mm_set1_ps(10);
    auto raw = shape.ProcessEntries_00d75920(0, 1, 0);
    assert(raw.lo.x == -2 && raw.lo.y == 1 && raw.lo.z == -4);
    assert(raw.hi.x == 7 && raw.hi.y == 9 && raw.hi.z == 3);
    auto transformed = shape.ProcessEntries_00d75920(1, 1, 0);
    assert(transformed.lo.x == 12 && transformed.lo.y == 4 && transformed.lo.z == 6);
    assert(transformed.hi.x == 18 && transformed.hi.y == 14 && transformed.hi.z == 22);
    assert(a.next == &b && !b.next && impl.u28 == 2);
    a.source.x = -100;
    assert(shape.ProcessEntries_00d75920(0, 1, 0).lo.x == -2);
}

static void checkHullGeometry(Heap& heap, Heap& temp) {
    using namespace GeometryTest;
    int triangle[] = {90, 91, 101, 102, 103};
    for (int i = 0; i < 3; ++i)
        assert(hkgpConvexHull_getVertex(triangle, i) == 101 + i);
    HullFace records[5]{};
    FaceArea areas[] = {{records, 1}, {records+1, 3}, {records+2, 2}, {records+3, 3}, {records+4, 0}};
    hkAlgorithm_quickSortRecursive_struct_hkgpConvexHullImpl_SortedTriangle_class_hkAlgorithm_less_struct_hkgpConvexHullImpl_SortedTriangle(
        areas, 0, 4, FaceLess{});
    assert(areas[0].m_area == 3 && areas[1].m_area == 3 && areas[0].m_face != areas[1].m_face);
    assert((areas[0].m_face == records+1 || areas[0].m_face == records+3) &&
           (areas[1].m_face == records+1 || areas[1].m_face == records+3));
    assert(areas[2].m_face == records+2 && areas[3].m_face == records && areas[4].m_face == records+4);
    const int oldHeap = heap.allocations, oldTemp = temp.allocations;
    HullFace face{};
    HullIndexMap<HullFace> map;
    assert(map.GetLogicalSize() == 0 && map.lookup(&face) == -1);
    map.reserve(3);
    // The low three bits of (key >> 4) match in the eight-slot map.
    struct Bucket { HullFace value; char padding[128 - sizeof(HullFace)]; };
    static_assert(sizeof(Bucket) == 128);
    Bucket keys[2]{};
    map.insert(&keys[0].value, 0);
    map.insert(&keys[1].value, 9);
    map.insert(&keys[0].value, 7);
    assert(map.GetLogicalSize() == 2 && map.lookup(&keys[0].value) == 7);
    assert(map.lookup(&keys[1].value) == 9 && map.lookup(&face) == -1);
    map.reserve(12);
    assert(map.lookup(&keys[0].value) == 7 && map.lookup(&keys[1].value) == 9);
    map.release();
    assert(heap.allocations == oldHeap + 3 && heap.allocations == heap.releases);
    const int afterMap = heap.allocations;
    HullArray<IndexEdge> stack;
    HullArray<LocalM128> planes;
    PushEdge(stack, IndexEdge(&face, 2));
    assert(stack[0].m_face == &face && stack[0].m_ucOperationType == 2);
    assert(temp.allocations == oldTemp + 1 && heap.allocations == afterMap);
    const LocalM128 plane = _mm_setr_ps(1,2,3,4);
    PushPlane(&planes, plane);
    assert(heap.allocations == afterMap + 1 && temp.allocations == oldTemp + 1);
    assert(!std::memcmp(&planes[0], &plane, 16));
    heap.bufFree(planes.m_data, planes.m_capAndFlags * 16);
    temp.bufFree(stack.m_data, stack.m_capAndFlags * 8);
    S_00d76410_ArrayLocalForm<int> indices{nullptr, 0, int(0x80000000u)};
    indices.expandBy(3)[2] = 91;
    auto next = indices.expandBy(2);
    assert(next == indices.m_data + 3 && indices.m_data[2] == 91);
    heap.bufFree(indices.m_data, 4 * indices.getCapacity());
    S_00d77380_ArrayLocalForm projection;
    projection.SetSizeAndGrow(3);
    projection.SetSizeAndGrow(4);
    assert(projection.getCapacity() == 6 && projection.m_iElementCount == 4);
    S83_Array<int> cuts;
    cuts.AddBack(27);
    cuts.reserve(10);
    assert(cuts.m_data[0] == 27 && cuts.getCapacity() == 11);
    static_assert(sizeof(S00d81510_Vertex) == 64);
    S00d81510_construct<S00d81510_Vertex>(nullptr, 1, S00d81510_TypeIsClass{});
    alignas(16) unsigned char raw[64];
    std::memset(raw, 0xa5, sizeof raw);
    auto slot = reinterpret_cast<S00d81510_Vertex*>(raw);
    S00d81510_construct(slot, 1, S00d81510_TypeIsClass{});
    for (int i = 0; i < 64; ++i)
        assert(raw[i] == (i >= 0x2c && i < 0x30 ? 0 : i >= 0x34 && i < 0x38 ? 0xff : 0xa5));
    slot->~S00d81510_Vertex();
    S00d81510_Array<S00d81510_Vertex, S00d81510_TypeIsClass> vertices;
    vertices.SetSizeAndGrow(3);
    vertices[2].m_uiEdgeIndex = 51;
    vertices.SetSizeAndGrow(4);
    assert(vertices.getCapacity() == 6 && vertices[2].m_uiEdgeIndex == 51);
    assert(vertices[3].m_uiEdgeIndex == -1 && vertices[3].m_2c == 0.0f);
}

static void checkHullStorage(Heap& heap, Heap& temp) {
    using namespace HullTest;
    const int oldHeap = heap.allocations, oldTemp = temp.allocations;
    {
        BlendArray sum{nullptr, 0, int(0x80000000u)};
        *sum.AllocatePair() = _mm_set1_ps(18);
        assert(sum.count == 1 && temp.allocations == oldTemp + 1 && heap.allocations == oldHeap);
        D78ea0Arr compound;
        hkArrayUtil::_reserve(heap, &compound, 3, 16);
        assert(compound.m_pRayCursor == 3 && heap.allocations == oldHeap + 1);
        compound.clear();
        assert(heap.releases == oldHeap + 1 && temp.releases == oldTemp);
    }
    assert(temp.releases == oldTemp + 1);
    checkExport<unsigned char>(0xf7);
    checkExport<unsigned short>(0xf70a);
    checkExport<void*>(&heap);
    PolygonArray<int> indices;
    indices.AddBack(90);
    indices.reserve(8);
    assert(indices.data[0] == 90 && indices.capacity() == 9);
    indices.release();
    PlanePointArray points;
    points.reserve(3);
    HullTest::PlaneVector v;
    v.set(1, 2, 3, 4);
    for (int i = 0; i < 4; ++i)
        points.append(v);
    assert(points.getCapacity() == 6 && !std::memcmp(&v, points.m_data + 3, 16));
    S00d76120_ArrLocalForm copy{nullptr, 0, int(0x80000000u)};
    copy.expandBy(3)[0].m_vComponents = v.value;
    auto extra = copy.expandBy2(1);
    assert(extra == copy.m_data + 3 && copy.getCapacity() == 6 && !std::memcmp(&v, copy.m_data, 16));
    heap.bufFree(copy.m_data, copy.getCapacity() * 16);
}

static void checkHull(Heap& heap) {
    using namespace HullTest;
    const int freed = heap.releases;
    LocalM128 plane = _mm_setr_ps(1, 2, 3, 4);
    OffsetArray planes;
    planes.init();
    planes.reserve(1);
    planes.AddBack(plane);
    planes.AddBack(plane);
    assert(planes.size == 2 && !std::memcmp(&plane, planes.data + 1, 16));
    planes.clearAndFree();
    S00d79ab0_Array<hkVector4> vectors;
    vectors.reserveExactly(3);
    vectors.reserveExactly(4);
    assert(vectors.getCapacity() == 4);
    S00d79ab0_Array<void*> cells;
    cells.AddBack(&plane);
    assert(cells[0] == &plane && cells.GetLogicalSize() == 1);
    S00d82ad0_VecArr verts;
    verts.expandBy(3)[0].m_vComponents = plane;
    auto next = verts.expandBy(1);
    assert(verts.m_capFlags == 6 && next == verts.m_data + 3);
    assert(!std::memcmp(&plane, verts.m_data, 16));
    verts.destroy();
    verts.destroy();
    S00d82ad0_EdgeArr edges;
    edges.reserve(3);
    edges.reserve(4);
    assert(edges.m_capFlags == 4);
    for (int i = 0; i < 5; ++i)
        edges.AllocatePair().m_uiEdgeIndex = i;
    assert(edges.m_capFlags == 8 && edges.m_data[3].m_uiEdgeIndex == 3);
    edges.destroy();
    edges.destroy();
    assert(heap.releases == freed + 8);
}

static void checkPackArrays(Heap& heap, hkMemoryRouter& router) {
    int local[] = {11, 22, 33};
    PackTest::ArrayBase<int> fixups{local, 2, int(0x80000003u)};
    fixups.resize(4, -1);
    assert(fixups.size == 4 && fixups.capacity == 7);
    assert(fixups[1] == 22 && fixups[2] == -1 && fixups[3] == -1);
    fixups.clear();
    fixups.clear();
    assert(!fixups.data && !fixups.size);
    PackTest::S_00db8670_ArrayLocalForm<int> patch;
    patch.SetSizeAndGrow(4, -1);
    patch[1] = 3;
    patch.SetSizeAndGrow(8, 77);
    assert(patch[1] == 3 && patch[3] == -1 && patch[4] == 77 && patch[7] == 77);
    short parents[2] = {3, 1};
    hkArrayBase<short> bones(parents, 2, 2);
    PackTest::Array_resize(bones, 3, short(-1));
    assert(bones.getSize() == 3 && bones[0] == 3 && bones[2] == -1);
    heap.bufFree(bones.m_data, bones.getCapacity() * sizeof(short));
    struct Hit { unsigned words[28]; };
    Hit first{};
    first.words[27] = 91;
    PackTest::PointArray<Hit> contacts{&first, 1, 0x80000001u};
    contacts.append(first);
    assert(contacts.count == 2 && contacts.data != &first);
    assert(contacts.data[0].words[27] == 91 && contacts.data[1].words[27] == 91);
    heap.bufFree(contacts.data, contacts.capacity * sizeof(Hit));
    alignas(16) unsigned char scratch[128];
    auto& stack = router.m_stack.m_next.m_storage;
    auto previous = stack;
    stack = scratch;
    const unsigned short used[] = {1, 3, 0xffff, 3};
    SomeFilter filter{};
    filter.unk0c = used;
    filter.unk10 = 4;
    filter.unk1c = 6;
    short found[4]{};
    hkArray<short, MyArrayPolicy> result(found, 0, 4);
    CollectUnusedIndices(&filter, result);
    assert(stack == scratch && result.getSize() == 4 && result.m_data == found);
    assert(found[0] == 0 && found[1] == 2 && found[2] == 4 && found[3] == 5);
    stack = previous;
}

static void checkEdgesAndKnots(Heap& heap) {
    struct Ref { void* node; int index; };
    Ref refs[3]{};
    refs[1].index = 71;
    const int freed = heap.releases;
    EdgeArray<Ref> edges;
    edges.data = refs;
    edges.size = 2;
    edges.capacity = int(0x80000003u);
    edges.grow();
    assert(edges.data == refs);
    edges.reserve(4);
    assert(edges.getCapacity() == 6 && edges.data[1].index == 71);
    assert(heap.releases == freed);
    edges.size = 6;
    edges.grow();
    assert(edges.getCapacity() == 12 && edges.data[1].index == 71);
    EdgeArray<float> scores;
    scores.reserve(6);
    assert(scores.getCapacity() == 7); // test allocator returns four extra bytes
    scores.clear();
    edges.clear();
    edges.clear();
    assert(!edges.data && !edges.getCapacity() && heap.releases == freed + 3);
    struct Point { float x,y,z,w; };
    Point local[3]{{1,2,3,4}};
    KnotArray<Point> points{local, 1, int(0x80000003u)};
    points.resize(4);
    assert(points.capacity == 6 && points.size == 4 && points.data[0].w == 4);
    float values[3]{1,2,3};
    KnotArray<float> knots{values, 3, int(0x80000003u)};
    knots.resize(2);
    assert(knots.data == values && knots.size == 2);
    knots.resize(9);
    assert(knots.capacity == 10 && knots.size == 9 && knots.data[1] == 2);
    assert(heap.releases == freed + 3);
    heap.bufFree(points.data, points.capacity * sizeof(Point));
    heap.bufFree(knots.data, knots.capacity * sizeof(float));
}

static void checkCapsule(Heap& heap) {
    hkVector4 local[3];
    local[0].m_vComponents = _mm_setr_ps(10, 20, 30, 40);
    const int freed = heap.releases;
    {
        CapsuleVertices vertices;
        auto& a = vertices.array;
        a = {local, 1, int(0x80000003u)};
        reserveArray(a, 3);
        assert(a.m_data == local);
        reserveArray(a, 4);
        assert(a.m_data != local && a.m_iCapacityState == 4);
        assert(!std::memcmp(a.m_data, local, 16) && heap.releases == freed);
        for (int i = 1; i <= 4; ++i)
            addBack(a, local[0]);
        assert(a.m_iElementCount == 5 && a.m_iCapacityState == 8);
        assert(heap.releases == freed + 1);
        CapsuleArrayView<hkVector4> copy{local, 1, int(0x80000003u)};
        assignArray(copy, a);
        assert(copy.m_iCapacityState == 5 && copy.m_iElementCount == 5);
        assert(!std::memcmp(copy.m_data, a.m_data, 80) && heap.releases == freed + 1);
        auto* saved = copy.m_data;
        assignArray(copy, a);
        assert(saved == copy.m_data);
        addBack(a, local[0]);
        assignArray(copy, a);
        assert(heap.releases == freed + 2 && copy.m_iCapacityState == 6);
        assert(!std::memcmp(copy.m_data, a.m_data, 96));
        releaseArray(copy, heap);
    }
    assert(heap.releases == freed + 4);
}

int main() {
    Heap heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    hkMemoryRouter::replaceInstance(&router);
    {
        S00c70de0_ArrayLocalForm hull;
        hull.reserve(18);
        assert(hull.getCapacity() == 18 && !hull.m_iElementCount);
        ArrayVectorLocal_00c70de0 point{};
        for (int i = 0; i < 19; ++i) {
            point.component(0) = float(i);
            hull.AddBack(point);
        }
        assert(hull.getCapacity() == 36 && hull.m_iElementCount == 19);
        assert(heap.oldBytes == 18 * 16 && heap.releases == 1);
        for (int i = 0; i < 19; ++i)
            assert(hull.m_data[i].component(0) == float(i));
    }
    assert(heap.releases == 2);
    int borrowed[] = {13, 29, 41};
    MeshArray<int> map{borrowed, 2, int(0x80000003u)};
    map.reserve(&heap, 3);
    assert(map.data == borrowed && heap.allocations == 2);
    map.reserve(&heap, 4);
    assert(map.data != borrowed && map.size == 2 && map.cap == 7);
    assert(map[0] == 13 && map[1] == 29 && map[2] == 0x5a5a5a5a);
    assert(borrowed[2] == 41 && heap.releases == 2);
    map.reset();
    map.reset();
    MeshArray<MeshTriangle> faces{nullptr, 0, int(0x80000000u)};
    faces.SetSizeAndGrow(3);
    assert(faces.size == 3 && faces.cap == 3);
    faces[2] = {3, 4, 5, 11};
    faces.SetSizeAndGrow(8);
    assert(faces.cap == 8 && heap.oldBytes == 48 && faces[2].material == 11);
    faces.destroy();
    assert(heap.allocations == 5 && heap.releases == 5);
    static_assert(sizeof(CollisionAgentMapRecord) == 8 && sizeof(KeyAgentPairA) == 8);
    AgentArray agents{};
    agents.init();
    agents.reserve(4);
    auto records = agents.expandByUnchecked(4);
    assert(records == agents.m_kStorage && heap.allocations == 5);
    records[3].m_key = 42;
    agents.reserve(5);
    assert(agents.getCapacity() == 8 && agents.m_data != records);
    assert(agents.m_data[3].m_key == 42 && agents.m_iElementCount == 4);
    assert(heap.releases == 5 && records[3].m_key == 42);
    heap.bufFree(agents.m_data, 64);
    KeyAgentPairA first{37, nullptr};
    AgentPairArrayLocalForm pairs{&first, 1, int(0x80000001u)};
    pairs.AllocatePair() = {71, nullptr};
    assert(pairs[0].m_key == 37 && pairs[1].m_key == 71 && pairs.getCapacity() == 2);
    pairs.removeAt(0);
    assert(pairs.GetLogicalSize() == 1 && pairs[0].m_key == 71 && first.m_key == 37);
    heap.bufFree(pairs.m_data, 16);
    assert(heap.allocations == 7 && heap.releases == 7);
    checkVertexGrowth<1>(heap);
    checkVertexGrowth<2>(heap);
    checkVertexGrowth<4>(heap);
    checkVertexGrowth<16>(heap);
    checkVertexGrowth<224>(heap);
    checkTagGrowth<char>(heap);
    checkTagGrowth<float>(heap);
    assert(heap.allocations == 19 && heap.releases == 19);
    Heap temp;
    router.setTemp(&temp);
    checkWeld(false);
    checkWeld(true);
    assert(temp.allocations == 6 && temp.releases == 6);
    MeshVertex point;
    point.quad = _mm_setr_ps(1, 2, 3, 4);
    MeshArray<MeshVertex> input{&point,0,int(0x80000001u)};
    MeshArray<MeshVertex> output{nullptr,0,int(0x80000000u)};
    MeshArray<int> indices{nullptr,0,int(0x80000000u)};
    hkWeldVertices(&input, &output, &indices, 0);
    assert(!output.size && !indices.size && !output.data && !indices.data);
    input.size = 1;
    hkWeldVertices(&input, &output, &indices, 0);
    assert(output.size == 1 && !std::memcmp(&output[0], &point, sizeof point));
    assert(indices.size == 1 && indices[0] == 0);
    indices.reset();
    output.reset();
    assert(temp.allocations == 9 && temp.releases == 9);
    testCallers(heap);
    checkGeometry(heap);
    checkViewer(heap, temp);
    checkCapsule(heap);
    checkEdgesAndKnots(heap);
    checkPackArrays(heap, router);
    checkHull(heap);
    checkHullStorage(heap, temp);
    checkHullGeometry(heap, temp);
    checkHullReads();
    checkCentroid();
    checkConvexOutput(heap);
    assert(heap.allocations > 19 && heap.allocations == heap.releases);
    router.setTemp(nullptr);
    hkMemoryRouter::replaceInstance(nullptr);
}
