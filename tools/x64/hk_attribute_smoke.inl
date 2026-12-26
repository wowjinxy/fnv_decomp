// Real registry, class descriptors, tagged names, array views and refcount operations.
static void checkAttributeCleanup(bool owned) {
    struct Recorder : bhkMemoryAllocator {
        void* buffers[2];
        int freed = 0;
        void bufFree(void* p, int bytes) override {
            assert(freed < 2 && p == buffers[freed]);
            assert(bytes == (freed == 0 ? 24 : 32));
            ++freed;
            bhkMemoryAllocator::bufFree(p, bytes);
        }
    } heap;
    auto& router = hkMemoryRouter::getInstance();
    auto* previous = &router.heap();
    router.setHeap(&heap);
    hkReferencedObject sample;
    sample.m_memSizeAndFlags = sizeof(sample);
    alignas(hkxAttribute) unsigned char a[24];
    alignas(hkxAttributeGroup) unsigned char b[32];
    int sizeA = sizeof(a), sizeB = sizeof(b);
    heap.buffers[0] = owned ? heap.bufAlloc(sizeA) : a;
    heap.buffers[1] = owned ? heap.bufAlloc(sizeB) : b;
    assert(sizeA == 24 && sizeB == 32);
    {
        hkxAttributeHolder holder(FinishingFlag(0));
        auto* item = ::new(heap.buffers[0]) hkxAttribute;
        sample.addReference();
        item->m_value.m_pRetainedObject = &sample;
        auto* group = ::new(heap.buffers[1]) hkxAttributeGroup;
        const unsigned flags = owned ? 0x40000000u : 0x80000000u;
        group->m_attributes.m_data = item;
        group->m_attributes.m_iElementCount = 1;
        group->m_attributes.m_iCapacityState = flags | 3;
        holder.m_attributeGroups.m_data = group;
        holder.m_attributeGroups.m_iElementCount = 1;
        holder.m_attributeGroups.m_iCapacityState = flags | 2;
        assert(sample.getReferenceCount() == 2);
    }
    assert(sample.getReferenceCount() == 1 && heap.freed == (owned ? 2 : 0));
    router.setHeap(previous);
}

static void checkSceneCleanup() {
    struct Recorder : bhkMemoryAllocator {
        int count = 0;
        int order[5]{};
        void blockFree(void* p, int bytes) override {
            assert(count < 5);
            order[count++] = bytes;
            bhkMemoryAllocator::blockFree(p, bytes);
        }
    } heap;
    auto& router = hkMemoryRouter::getInstance();
    auto* previous = &router.heap();
    router.setHeap(&heap);
    auto initialize = [](void* storage) {
        // Finish-loaded arrays point at packed (non-owned) buffers.
        std::memset(storage, 0, sizeof(hkxNode));
        auto* n = ::new(storage) hkxNode(FinishingFlag(1));
        n->m_memSizeAndFlags = sizeof(hkxNode);
        n->m_referenceCount = 1;
        n->m_attributeGroups.m_iCapacityState = n->m_children.m_iCapacityState =
            n->m_annotations.m_iCapacityState = n->m_keyFrames.m_iCapacityState = 0x80000000u;
        return n;
    };
    alignas(hkxNode) unsigned char childBytes[sizeof(hkxNode)];
    auto* child = initialize(childBytes);
    auto* node = initialize(heap.blockAlloc(sizeof(hkxNode)));
    void* vtable;
    std::memcpy(&vtable, node, sizeof(vtable));
    assert(vtable == Object_ProcessAndReturnValue_00dfd800());
    node->m_object.object = child;
    child->addReference();
    hkxNode* kids[] = {child, nullptr, child};
    child->addReference();
    child->addReference();
    node->m_children._useExternalArray(kids, 3);
    node->m_children.m_iElementCount = 3;
    hkArrayUtil::_reserve(heap, &node->m_keyFrames, 2, sizeof(SceneMatrix));
    hkArrayUtil::_reserve(heap, &node->m_annotations, 1, sizeof(SceneAnnotation));
    auto* ann = ::new(node->m_annotations.m_data) SceneAnnotation;
    ann->description = "note";
    node->m_annotations.m_iElementCount = 1;
    hkArrayUtil::_reserve(heap, &node->m_attributeGroups, 1, sizeof(hkxAttributeGroup));
    ::new(node->m_attributeGroups.m_data) hkxAttributeGroup;
    node->m_attributeGroups.m_iElementCount = 1;
    assert(child->getReferenceCount() == 4);
    delete static_cast<hkReferencedObject*>(node);
    assert(!kids[0] && !kids[1] && !kids[2] && child->getReferenceCount() == 1);
    assert(heap.count == 4 && heap.order[0] == 8 && heap.order[1] == 128 &&
           heap.order[2] == 16 && heap.order[3] == sizeof(hkxNode));
    child->~hkxNode();
    assert(heap.count == 4);
    router.setHeap(previous);
}

static void checkAttributes(Reports& log) {
    checkSceneCleanup();
    checkAttributeCleanup(false);
    checkAttributeCleanup(true);
    hkVtableClassRegistry registry;
    assert(!DAT_01269b10);
    DAT_01269b10 = &registry;
    {
        hkReferencedObject a, b;
        a.m_memSizeAndFlags = b.m_memSizeAndFlags = sizeof(a);
        {
            hkRootLevelContainerNamedVariant rows[3];
            hkRootLevelContainer root;
            root.m_namedVariants._useExternalArray(rows, 3);
            root.m_namedVariants.m_iElementCount = 3;
            rows[1].set("same", &a, nullptr);
            rows[2].set("same", &b, nullptr);
            rows[1].m_pClassName = "fallback";
            rows[2].m_pClassName = "fallback";
            rows[1].m_pReferencedResource.FUN_00d47770(&a, nullptr);
            assert(root.findObjectByName("same", nullptr) == &a);
            assert(root.findObjectByName("same", &a) == &b);
            assert(!root.findObjectByName("same", &root));
            assert(!root.findObjectByName("Same", nullptr));
            assert(root.findObjectByType("fallback", &a) == &b);
            assert(!root.findObjectByType("same", nullptr));
            assert(!root.findObjectByType("fallback", &b));
            assert(a.getReferenceCount() == 2 && b.getReferenceCount() == 2);
            rows[2].m_pReferencedResource.FUN_00d47770(nullptr, nullptr);
            assert(b.getReferenceCount() == 1);
            root.m_namedVariants.m_iElementCount = 0; // rows own their destructors
        }
        assert(a.getReferenceCount() == 1 && b.getReferenceCount() == 1);
    }
    struct Sample : hkReferencedObject {
        const void* values;
        unsigned spare[5]{};
        HkAttributes::Enum* table;
    } sample;
    static_assert(offsetof(Sample, values) == 8 && offsetof(Sample, table) == 0x20);
    sample.m_memSizeAndFlags = sizeof(sample);
    const void* vtable;
    std::memcpy(&vtable, &sample, sizeof(vtable));
    auto select = [&](const hkClass& type, const void* data) {
        registry.RegisterVtable(vtable, &type);
        sample.values = data;
    };
    // Borrowed storage: only the holder destroys the elements.
    struct Groups { hkxAttributeGroup items[2]; };
    struct Entries { hkxAttribute items[2]; };
    alignas(Groups) unsigned char groupBytes[sizeof(Groups)];
    alignas(Entries) unsigned char entryBytes[sizeof(Entries)];
    auto* groups = (::new(groupBytes) Groups)->items;
    hkxAttributeGroup& group = groups[1];
    group.m_name = "Bones";
    log.count = 0;
    assert(group.getMatrixValue("transform", false, nullptr) == 1 && !log.count);
    assert(group.getMatrixValue("transform", true, nullptr) == 1 && log.count);
    assert(std::strstr(log.first, "Matrix attribute transform not found in Bones attribute group"));

    auto* entries = (::new(entryBytes) Entries)->items;
    entries[0].m_name = "Scale";
    assert(reinterpret_cast<unsigned>(entries[0].m_name.m_stringAndFlag) & 1);
    alignas(2) static const char key[] = "scale";
    entries[1].m_name.m_stringAndFlag = key;
    entries[0].m_value.m_pRetainedObject = &sample;
    group.m_attributes.m_data = entries;
    group.m_attributes.m_iElementCount = 2;
    group.m_attributes.m_iCapacityState = 0x80000002u;

    hkxAttributeHolder holder(FinishingFlag(0));
    holder.m_attributeGroups.m_data = groups;
    holder.m_attributeGroups.m_iElementCount = 2;
    holder.m_attributeGroups.m_iCapacityState = 0x80000002u;
    assert(holder.findAttributeGroupByName("bones") == &group);
    {
        hkxAttributeHolder copy(holder);
        assert(copy.getReferenceCount() == 1 && sample.getReferenceCount() == 2);
        auto& cloned = copy.m_attributeGroups.m_data[1];
        assert(copy.findAttributeGroupByName("BONES") == &cloned && &cloned != &group);
        assert(cloned.m_name.cString() != group.m_name.cString());
        auto& rows = cloned.m_attributes;
        assert(rows.m_iElementCount == 2 && rows.m_data != entries);
        assert(rows.m_data[0].m_name.cString() != entries[0].m_name.cString());
        assert(rows.m_data[1].m_name.cString() != key);
        assert(cloned.findAttributeObjectByName(key, nullptr) == &sample);
        auto& heap = hkMemoryRouter::getInstance().heap();
        rows._insertAt(heap, 0, entries + 1, 1);
        assert(rows.m_iElementCount == 3 && sample.getReferenceCount() == 2);
        assert(rows.m_data[1].m_value.m_pRetainedObject == &sample);
        rows._spliceInto(heap, 0, 1, nullptr, 0);
        assert(rows.m_iElementCount == 2 && sample.getReferenceCount() == 2);
        assert(rows.m_data[0].m_value.m_pRetainedObject == &sample);
        auto* storage = rows.m_data;
        cloned = group;
        assert(rows.m_data == storage && sample.getReferenceCount() == 2);
        cloned = cloned;
        assert(!rows.m_iElementCount && rows.m_data == storage && sample.getReferenceCount() == 1);
        cloned = group;
        assert(rows.m_iElementCount == 2 && sample.getReferenceCount() == 2);
    }
    assert(sample.getReferenceCount() == 1 && group.m_attributes.m_data == entries);
    assert(!holder.findAttributeGroupByName(nullptr) && !holder.findAttributeGroupByName("missing"));
    assert(!holder.findAttributeObjectByName(nullptr, nullptr));
    assert(group.findAttributeIndexByName("SCALE") == 0 && group.findAttributeIndexByName("sc") == -1);
    assert(group.findAttributeObjectByName(key, nullptr) == &sample && sample.getReferenceCount() == 1);
    {
        auto retained = holder.findAttributeVariantByName(key);
        assert(retained.m_pRetainedObject == &sample && sample.getReferenceCount() == 2);
    }
    alignas(16) float numbers[16], result[17]{};
    for (int i = 0; i < 16; ++i) numbers[i] = i + 0.25f;
    select(hkxAnimatedMatrixClass, numbers);
    assert(!holder.findAttributeObjectByName(key, &hkxAnimatedFloatClass));
    assert(holder.findAttributeObjectByName(key, &hkxAnimatedMatrixClass) == &sample);
    assert(sample.getReferenceCount() == 1);
    assert(!group.getMatrixValue(key, false, result));
    assert(!std::memcmp(result, numbers, sizeof(numbers)) && result[16] == 0);
    result[4] = 73;
    select(hkxAnimatedVectorClass, numbers);
    assert(!group.getVectorValue(key, false, result) && !std::memcmp(result, numbers, 16));
    assert(group.getMatrixValue(key, false, result) == 1 && result[4] == 73);
    select(g_0126ea80, numbers + 4);
    assert(!group.getQuaternionValue(key, false, result) && !std::memcmp(result, numbers + 4, 16));
    assert(result[4] == 73);
    select(hkxAnimatedFloatClass, numbers);
    assert(!group.getFloatValue(key, false, result) && *result == numbers[0]);

    unsigned char b = 17, small[2]{0, 86};
    unsigned integer = 0;
    select(hkxSparselyAnimatedBoolClass, &b);
    assert(!group.getBoolValue(key, false, small) && small[0] == 17 && small[1] == 86);
    assert(!group.getIntValue(key, false, &integer) && integer == 1);
    int value = -2;
    select(g_0126e5b8, &value);
    assert(!group.getUnsignedValue(key, false, &integer) && integer == unsigned(-2));
    assert(!group.getBoolValue(key, false, small) && small[0] == 1);
    value = 0;
    assert(!group.getBoolValue(key, false, small) && !small[0]);

    hkStringPtr str;
    str = "Text";
    const char* text = nullptr;
    select(hkxSparselyAnimatedStringClass, &str);
    assert(!group.getStringValue(key, false, &text) && text == str.cString());
    HkAttributes::EnumItem items[2];
    items[0].value = items[1].value = 5;
    items[0].name = "Five";
    items[1].name = "Other";
    HkAttributes::Enum table;
    table.items.m_data = items;
    table.items.m_iElementCount = 2;
    table.items.m_iCapacityState = 0x80000002u;
    sample.table = &table;
    select(hkxSparselyAnimatedEnumClass, &value);
    assert(!group.getStringValue(key, false, &text) && text == str.cString());
    value = 5;
    assert(!group.getStringValue(key, false, &text) && text == items[0].name.cString());
    assert(!group.getIntValue(key, false, &integer) && integer == 5);
    assert(sample.getReferenceCount() == 1);
    entries[0].m_value.m_pRetainedObject = nullptr;
    assert(!group.findEnum(key));
    DAT_01269b10 = nullptr;
}
