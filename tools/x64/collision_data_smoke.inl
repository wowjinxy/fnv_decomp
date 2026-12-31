// Test-only volume records when the world copy is made and released.
static int destroyed[2];
struct ProbeVolume final : NiBoundingVolume {
    int id;
    explicit ProbeVolume(int index) : id(index) {}
    ~ProbeVolume() override { ++destroyed[id]; }
    int F3() const override { return 4; }
    void v5(NiBoundingVolume*, void*) override { std::abort(); }
    NiBoundingVolume* v6() override {
        assert(id == 0);
        return new (FnvMemory::Allocate(sizeof(ProbeVolume))) ProbeVolume(1);
    }
    NiBoundingVolume* Clone() override { std::abort(); }
    void Copy(const NiBoundingVolume&) override { std::abort(); }
    int IsEqual(const NiBoundingVolume&) const override { std::abort(); }
    bool IsDifferent(NiBoundingVolume*) override { std::abort(); }
    void AddViewerStrings(char*, NiTPrimitiveArray<char*>*) override { std::abort(); }
};

static unsigned char bytes[48];
static unsigned read(NiBinaryStream* b, void* out, unsigned n, unsigned* size, unsigned count)
{
    assert(*size==n && count==1 && b->GetPosition()+n<=sizeof(bytes));
    std::memcpy(out, bytes+b->GetPosition(), n);
    return n;
}
static unsigned write(NiBinaryStream* b, const void* in, unsigned n, unsigned* size, unsigned count)
{
    assert(*size==n && count==1 && b->GetPosition()+n<=sizeof(bytes));
    std::memcpy(bytes+b->GetPosition(), in, n);
    return n;
}

static void roundtrip(FnvNif::Factory create, unsigned version, bool hasVolume)
{
    NiStream s{};
    NiBinaryStream input, output;
    input.m_pfnRead = read;
    output.m_pfnWrite = write;
    s.m_pkIstr = &input;
    s.m_pkOstr = &output;
    s.m_uiNifFileVersion = version;
    NiAVObject scene;
    unsigned char flags[0x40]{};
    flags[0x37]=0x99; flags[0x38]=0x80; flags[0x39]=0xab;
    scene.data=flags;
    scene.geometry=true;
    s.loaded=&scene;
    const bool old = version < 0x0a000106;
    const bool group = version < 0x0a010072;
    const unsigned offset = group ? 4 : 0;
    std::memset(bytes, 0, sizeof(bytes));
    bytes[offset]=4; // mode zero for newer streams, default three for old
    bytes[offset+(old ? 4 : 8)]=hasVolume;
    bytes[offset+(old ? 5 : 9)]=4;
    NiObject* root=create();
    assert(root && root->GetRTTI()==&NiCollisionData::ms_RTTI);
    auto* p=static_cast<NiCollisionData*>(root);
    assert(p->GetRefCount()==0 && !p->m_pkSceneObject && !p->m_pkOBBRoot);
    assert(p->m_ePropagationMode==2 && p->m_eCollisionMode==3);
    assert(!p->m_pkModelABV && !p->m_pkWorldABV && !p->m_pkWorldVertex && !p->m_pkWorldNormal);
    assert(!std::memcmp(&p->m_kLocalVelocity,&NiPoint3::ZERO,12));
    assert(!std::memcmp(&p->m_kWorldVelocity,&NiPoint3::ZERO,12));
    p->IncRefCount();
    root->LoadBinary(s);
    assert(s.reads==1 && s.links==0 && !p->m_pkSceneObject);
    assert(input.GetPosition()==offset+(old?5:9)+(hasVolume?4:0));
    assert(p->m_ePropagationMode==4 && p->m_eCollisionMode==(old?3:0));
    assert(bool(p->m_pkModelABV)==hasVolume && bool(p->m_pkWorldABV)==hasVolume);
    if (hasVolume) assert(p->m_pkModelABV!=p->m_pkWorldABV);
    root->LinkObject(s);
    assert(s.links==1 && p->m_pkSceneObject==&scene);
    assert(flags[0x38]==(!old && version<0x0a000110 ? 0xb3:0x80));
    assert(flags[0x37]==0x99 && flags[0x39]==0xab);
    assert(!root->RegisterStreamables(s));
    s.accept=true;
    assert(root->RegisterStreamables(s));
    std::memset(bytes,0xcc,sizeof(bytes));
    root->SaveBinary(s);
    assert(s.saves==1 && s.saved==&scene);
    const unsigned char expected[]={4,0,0,0,static_cast<unsigned char>(old?3:0),0,0,0,
                                    static_cast<unsigned char>(hasVolume),4,0,0,0};
    const unsigned size=hasVolume ? 13 : 9;
    assert(output.GetPosition()==size && bytes[size]==0xcc && !std::memcmp(bytes,expected,size));
    const int before=destroyed[0];
    p->m_pkWorldVertex=FnvMemory::Allocate(16);
    p->m_pkWorldNormal=FnvMemory::Allocate(16);
    p->DecRefCount();
    assert(destroyed[0]==before+hasVolume && destroyed[1]==destroyed[0]);
}

int main()
{
    assert(!FnvNif::FindFactory("NiCollisionData"));
    install();
    auto create=FnvNif::FindFactory("NiCollisionData");
    assert(create==NiCollisionData_CreateObject);
    assert(NiCollisionData::ms_RTTI.m_pcName==g_0126fab4_arg0);
    assert(NiCollisionData::ms_RTTI.m_pkBaseRTTI==&NiCollisionObject::ms_RTTI);
    FnvCollision::tables.loaders[4]=[](NiStream&)->NiBoundingVolume* {
        return new (FnvMemory::Allocate(sizeof(ProbeVolume))) ProbeVolume(0);
    };
    for (unsigned v : {0x0a000105u,0x0a000106u,0x0a00010fu,0x0a000110u,0x14020007u})
        for (bool has : {false,true}) roundtrip(create,v,has);
    assert(destroyed[0]==5 && destroyed[1]==5 && !NiRefObject::ms_lObjectCount);
    auto* a=static_cast<NiCollisionData*>(create());
    auto* b=static_cast<NiCollisionData*>(create());
    NiCollisionObject* base=a;
    NiAVObject scene;
    scene.geometry=true;
    unsigned char flags[0x40]{};
    scene.data=flags;
    a->m_eCollisionMode=1;
    struct { NiAVObject* obj; int mode; int make; NiStream* stream; } init{&scene,1,0,nullptr};
    base->InitializeCollision(&init);
    assert(scene.m_spCollisionObject.m_pObject==a && flags[0x38]==0x33 && a->m_ePropagationMode==1);
    base->UpdateCollisionVersion(0x0a000106,0);
    assert(a->m_ePropagationMode==1);
    base->UpdateCollisionVersion(0x0a000105,0);
    assert(a->m_ePropagationMode==3 && a->m_eCollisionMode==1);
    b->SetSceneObject(&scene);
    assert(!a->IsEqual(b));
    b->m_ePropagationMode=3; b->m_eCollisionMode=1;
    assert(a->IsEqual(b));
    delete a;
    delete b;
    NiStream::UnregisterObjectLoader("NiCollisionData");
    assert(!FnvNif::FindFactory("NiCollisionData"));
}
