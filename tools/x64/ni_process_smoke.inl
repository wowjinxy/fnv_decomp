namespace {
struct ProcessTable final : TrackProcessMap {
    TrackProcessEntry entries[8]{};
    TrackProcessEntry* bucket = nullptr;
    unsigned used = 0;
    ProcessTable() : TrackProcessMap(1) { m_ppkHashTable = &bucket; }
    TrackProcessEntry* NewItem() override { assert(used < 8); return &entries[used++]; }
};
struct ProcessProperty final : NiProperty {
    unsigned calls = 0;
    enum NiProperty::Type GetType() const override { return SHADE; }
    void ProcessClone(CloningProcess& ctx) override {
        ++calls;
        NiObject::ProcessClone(ctx);
    }
};
struct ProcessChild final : NiNode {
    NiNode* expected;
    explicit ProcessChild(NiNode* parent) : NiNode(0), expected(parent) {}
    void ProcessClone(CloningProcess& ctx) override {
        // The unused clone-map lookup occurs after collision and before children.
        assert(static_cast<CloneTestTable*>(ctx.m_pCloneMap)->key == expected);
        NiObject::ProcessClone(ctx);
    }
};

void checkProcessClone()
{
    const auto live = NiRefObject::ms_lObjectCount;
    {
        CloneTestTable clones;
        ProcessTable seen;
        auto* table = static_cast<TrackProcessMap*>(&seen);
        CloningProcess ctx{&clones, nullptr, NiObjectNET::COPY_NONE, '#'};
        std::memcpy(&ctx.m_pProcessMap, &table, sizeof(table));
        NiPointer<NiNode> node(new NiNode(3));
        NiPointer<ProcessProperty> a(new ProcessProperty), b(new ProcessProperty), skip(new ProcessProperty);
        NiPointer<NiCollisionObject> collision(new NiCollisionObject);
        auto* first = new ProcessChild(node.m_pObject);
        auto* last = new ProcessChild(node.m_pObject);
        node->ReplaceNthObject(0, first);
        node->ReplaceNthObject(2, last);
        node->AssignCollisionObject(collision.m_pObject);
        AddPropertyLink(*node.m_pObject, *a.m_pObject);
        AddPropertyLink(*node.m_pObject, *skip.m_pObject);
        AddPropertyLink(*node.m_pObject, *a.m_pObject);
        AddPropertyLink(*node.m_pObject, *b.m_pObject);
        skip->NiObject::ProcessClone(ctx);
        seen.entries[0].m_val = false;
        node->ProcessClone(ctx);
        assert(a->calls == 1 && b->calls == 1 && !skip->calls);
        assert(!seen.entries[0].m_val && seen.used == 7);
        assert(seen.entries[1].m_key == node.m_pObject && seen.entries[2].m_key == a.m_pObject);
        assert(seen.entries[3].m_key == b.m_pObject && seen.entries[4].m_key == collision.m_pObject);
        assert(seen.entries[5].m_key == first && seen.entries[6].m_key == last);
        node->ProcessClone(ctx);
        assert(a->calls == 1 && b->calls == 1 && !skip->calls && seen.used == 7);
    }
    assert(live == NiRefObject::ms_lObjectCount);
    std::puts("Win32 scene ProcessClone: reverse property order, presence, collision and children passed");
}
}
