#include <cassert>
#include <cstring>
#include <intrin.h>
#include <fnv_native_havok_memory.h>
#include <fnv_native_havok_base.h>
#include <hkMonitorStream.h>
#include <hkRotation.h>
#include "tree.inl"

alignas(16) static unsigned char request[128], outputBytes[0x3090], track[32], ctx[112], quality[64], motion[176], filter[48];
alignas(16) static unsigned scratchKeys[4097];
static void *va[14], *vb[14], *vf[3];
struct Shape { void** table; };
static Shape first{va}, second{vb};
static hkpCdBody a(&first, motion), b(&second, motion);
static int count, phase;
static bool cached;
static S00da6eb0_List children{};
static bool listMode;

template<class T> static T& field(unsigned char* p, int offset) {
    return *reinterpret_cast<T*>(p + offset);
}

// Test virtual methods: ECX carries this, EDX unused; remaining arguments are on the stack.
static void __fastcall bounds(Shape* self, void*, const hkTransform& t, float tol, float* box) {
    assert(self == &first && phase++ == 0 && tol == 1);
    auto xyz = reinterpret_cast<const float*>(&t) + 12;
    if (!cached) assert(xyz[0] == -2 && xyz[1] == -3 && xyz[2] == 4);
    for (int i=0; i<4; ++i) { box[i]=-1; box[i+4]=1; }
}

static int __fastcall keys(Shape* self, void*, const float* box, unsigned* dst, int cap) {
    assert(self == &second && phase++ == 1 && dst == scratchKeys && cap == 4096);
    assert(hkMemoryRouter::getInstance().stack().m_next.val() == dst+cap);
    assert(box[0] == -1 && box[4] == 1);
    const unsigned values[] = {0x80000001u, 0, 3, 3, 2};
    if (count < cap) std::memcpy(dst, values, count * sizeof(unsigned));
    return count;
}

static int __fastcall filterHits(void* self, void*, const void* input, const hkpCdBody* lhs,
        const hkpCdBody* rhs, const void* shape, const float*, unsigned* dst, int cap) {
    assert(self == filter+12 && phase++ == 2 && input == ctx && lhs == &a && rhs == &b);
    assert(shape == &second && dst == scratchKeys && cap == 4096);
    for (int i=0; i<cap; ++i) dst[i] = cap-i;
    return cap+8;
}

static const hkpShapeContainer* __fastcall container(Shape* self, void*) {
    assert(self == &second && phase++ == (count == 4096 ? 3 : 2));
    return reinterpret_cast<const hkpShapeContainer*>(&second);
}

void __cdecl fnv_00da4aa0::hkAgent1nMachine_Process(AgentSectorPointerArray& list, const Q14& in,
        const hkpShapeContainer* ptr, const unsigned* hits, Q6& out) {
    assert(static_cast<void*>(&list)==track && static_cast<const void*>(&in)==request);
    if (listMode) {
        assert(static_cast<const void*>(ptr)==&children.unk10 && phase++==0);
        assert(static_cast<void*>(&out)==outputBytes && hits==scratchKeys);
        int size=children.m_uiSize;
        assert(hkMemoryRouter::getInstance().stack().m_next.val()==hits+((size+32)/32)*32);
        int k=0;
        for (int j=0; j<size; ++j)
            if (j==0 || j==31 || j==32 || j>=255) assert(hits[k++]==unsigned(j));
        assert(hits[k]==~0u && hits[k+1]==0x55555555);
        return;
    }
    assert(static_cast<void*>(&out)==outputBytes && static_cast<const void*>(ptr)==&second);
    assert(hits == scratchKeys && phase++ == (count == 4096 ? 4 : 3));
    assert(hkMemoryRouter::getInstance().stack().m_next.val()==scratchKeys+4096);
    const unsigned sorted[] = {0,2,3,3,0x80000001u};
    if (count == 4096) {
        for (int i=0; i<4095; ++i) assert(hits[i] == i+2);
        assert(hits[4095]==~0u);
    } else {
        if (count == 5) assert(!std::memcmp(hits, sorted, sizeof(sorted)));
        if (count == 1) assert(hits[0]==sorted[4]);
        assert(hits[count]==~0u && hits[count+1]==0x55555555);
    }
}
int main() {
    SpawnedObject obj{};
    hkpShapeBuffer buf{};
    hkpCdBody body(&obj, motion);
    obj.m_ptr18=&first;
    obj.m_ptr34=&second;
    auto collection = [&]() -> const void* { return hkBvTreeAgent3::GetCollectionFromBody(&body,buf); };
    assert(!collection());
    obj.m_kind=8;
    assert(!collection());
    obj.m_flag=1;
    assert(collection()==&first);
    obj.m_flag=2;
    assert(!collection());
    obj.m_kind=10;
    assert(collection()==&second);

    va[7]=reinterpret_cast<void*>(&bounds);
    vb[4]=reinterpret_cast<void*>(&container);
    vb[13]=reinterpret_cast<void*>(&keys);
    vf[2]=reinterpret_cast<void*>(&filterHits);
    field<void**>(filter,12)=vf;
    field<void*>(ctx,12)=filter;
    field<void*>(ctx,0x60)=quality;
    field<float>(ctx,8)=2;
    field<void*>(request,0)=&a;
    field<void*>(request,4)=&b;
    field<void*>(request,12)=ctx;
    for (int i=0; i<3; ++i)
        field<float>(motion,i*20)=field<float>(request,32+i*20)=1;
    field<float>(request,80)=2;
    field<float>(request,84)=3;
    field<float>(request,88)=-4;

    bhkMemoryAllocator heap;
    hkMemoryRouter router;
    router.setHeap(&heap);
    router.setDebug(&heap);
    router.stack().m_next=scratchKeys;
    assert(!hkBaseSystem_initThread(&router));
    auto& mon=hkMonitorStream::getInstance();
    mon.resize(128);
    const int cases[]={0,1,5,4096};
    for (int n : cases) {
        count=n;
        phase=0;
        mon.reset();
        std::memset(scratchKeys,0x55,sizeof(scratchKeys));
        auto* child=reinterpret_cast<char*>(track);
        assert(hkBvTreeAgent3_process(reinterpret_cast<char*>(request),0,child,0,
            reinterpret_cast<int>(outputBytes))==child+16);
        assert(phase==(n==4096 ? 5 : 4) && scratchKeys[4096]==0x55555555);
        assert(router.stack().m_next.val()==scratchKeys);
        const char* start=mon.m_start.val();
        assert(mon.m_end.val()==start+40);
        auto command=[&](int i) { return *reinterpret_cast<const char* const*>(start+i); };
        assert(!std::strcmp(command(0),"LtBvTree3") && !std::strcmp(command(12),"StQueryTree"));
        assert(!std::strcmp(command(16),"StNarrow") && !std::strcmp(command(28),"lt"));
    }
    cached=true;
    phase=0;
    alignas(16) float region[8]={-10,-10,-10,-10,10,10,10,10};
    scratchKeys[0]=912;
    assert(hkBvTreeAgent3_calcAabbAndQueryTree(a,b,field<hkTransform>(request,32),
        field<hkVector4>(request,112),field<GskAgentInput>(ctx,0),
        reinterpret_cast<hkAabb*>(region),scratchKeys,4096)==-1);
    assert(phase==1 && scratchKeys[0]==912);
    listMode=true;
    S00da6eb0_Router shapeRef{&children};
    field<void*>(request,4)=&shapeRef;
    children.m_uiHash[0]=0x80000001;
    children.m_uiHash[1]=1;
    children.m_uiHash[7]=0x80000000;
    const int sizes[]={0,1,31,32,33,255,256,259};
    for (int size : sizes) {
        phase=0;
        children.m_uiSize=size;
        mon.reset();
        std::memset(scratchKeys,0x55,sizeof(scratchKeys));
        assert(hkListAgent3_process(request,nullptr,track,nullptr,outputBytes)==track+16);
        assert(phase==1 && router.stack().m_next.val()==scratchKeys);
        const char* start=mon.m_start.val();
        assert(mon.m_end.val()==start+24);
        assert(!std::strcmp(*reinterpret_cast<const char* const*>(start),"TtList3"));
        assert(!std::strcmp(*reinterpret_cast<const char* const*>(start+12),"Et"));
    }
    assert(!hkBaseSystem_quitThread());
    return 0;
}
