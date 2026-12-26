#include <cassert>
#include <cstring>
#include <fnv_native_havok_memory.h>
#include <hkMemoryRouter.h>
#include <hkArray.h>
#include <AgentSectorPointerArray.h>
#include <hkpAgent1nSector.h>
#include <xmmintrin.h>
#include <hkVector4.h>
#include <fnv_win32_hk_child_time.h>
#include <fnv_win32_hk_child_track.h>
#include "child.inl"

struct S_00da40e0_ContactMgr {};
struct S_00da40e0_ConstraintOwner {};
static S_00da40e0_ContactMgr manager;
static S_00da40e0_ConstraintOwner owner;
static S_00da40e0_Dispatcher dispatcher{};
static unsigned events[32], n;
static void record(unsigned value) {
    assert(n<32);
    events[n++]=value;
}

struct Heap : bhkMemoryAllocator {
    void* live[2]{};
    int allocated=0, freed=0;
    void* array=nullptr;
    void* blockAlloc(int bytes) override {
        void* p=bhkMemoryAllocator::blockAlloc(bytes);
        if (bytes==512) {
            assert(allocated<2);
            live[allocated++]=p;
            std::memset(p,0x5a,bytes);
        }
        return p;
    }
    void blockFree(void* p, int bytes) override {
        if (bytes==512) {
            assert(freed<allocated && live[freed]==p);
            record(100+freed++);
        }
        bhkMemoryAllocator::blockFree(p,bytes);
    }
    void* bufAlloc(int& bytes) override {
        assert(!array && bytes==16);
        bytes=24;
        return array=bhkMemoryAllocator::bufAlloc(bytes);
    }
    void bufFree(void* p, int bytes) override {
        assert(array && p==array && bytes==24);
        record(200);
        array=nullptr;
        bhkMemoryAllocator::bufFree(p,bytes);
    }
};

static void __cdecl release(S_00da40e0_Entry* entry, S_00da40e0_AgentData* payload,
        S_00da40e0_ContactMgr* mgr, S_00da40e0_ConstraintOwner& constraintOwner,
        S_00da40e0_Dispatcher* disp) {
    assert(mgr==&manager && &constraintOwner==&owner && disp==&dispatcher);
    unsigned kind=entry->m_ucAgentType;
    unsigned offset=(kind==4 || kind==5 || kind==12 || kind==13) ? 32 : 16;
    assert(reinterpret_cast<char*>(payload)==reinterpret_cast<char*>(entry)+offset);
    record(kind);
}

static void checkReset(const BlockPoolArrayLocalForm& track) {
    assert(!track.m_data && !track.m_iElementCount && unsigned(track.m_iCapacityState)==0x80000000u);
}

class CollisionAgentContext { public: unsigned char* dispatcher; };
alignas(16) static unsigned char table[0x1800];
static CollisionAgentContext context{table};
static unsigned timingCalls;

static void checkPayload(void* entry, void* payload) {
    auto* bytes=static_cast<unsigned char*>(entry);
    int kind=bytes[0];
    bool timed=kind==4 || kind==5 || kind==12 || kind==13;
    assert(bytes[1]==1 && payload==bytes+(timed ? 32 : 16));
    ++timingCalls;
}

static void __cdecl warp(void* entry, void* payload, float a, float b, const CollisionAgentContext& input) {
    assert(a==3 && b==8 && &input==&context);
    checkPayload(entry,payload);
}

static void __cdecl invalidate(FourByteState* entry, void* payload, const CollisionAgentContext& input) {
    assert(&input==&context);
    checkPayload(entry,payload);
}

static void exerciseTime(BlockPoolArrayLocalForm& track) {
    struct Record { char head[16]; BlockPoolArrayLocalForm data; };
    Record record{{},track};
    *reinterpret_cast<Da35FuncPtr*>(table+0x16d4+80)=warp;
    *reinterpret_cast<InvalidateTimFunc*>(table+0x16d0+80)=invalidate;
    auto visit=[&](int pass) {
        for (int b=0; b<2; ++b) {
            auto* p=reinterpret_cast<unsigned char*>(track.m_data[b])+16;
            for (int i=0; i<6; ++i,p+=48) {
                float& timestamp=*reinterpret_cast<float*>(p+12);
                // Leave one timed entry without a callback: the PC still updates the fields.
                p[1]=p[0]==13 ? 0 : 1;
                bool timed=p[0]==4 || p[0]==5 || p[0]==12 || p[0]==13;
                float initial=p[0]==5 ? 4.f : 3.f;
                if (!pass) timestamp=initial;
                else {
                    float expected=initial;
                    if (pass>=2 && timed) expected=(pass==3 || initial!=3) ? -1.f : 8.f;
                    assert(timestamp==expected);
                    for (int j=16; j<32; ++j) assert(p[j]==(pass==3 && timed ? 0 : 0x5a));
                    assert(p[32]==0x5a);
                }
            }
        }
    };
    visit(0);
    record.head[11]=0x20;
    hkConvexListAgent3_warpTime(0,&record,3,8,context);
    CallIfNotFlagged(0,reinterpret_cast<int>(&record),reinterpret_cast<int>(&context));
    assert(!timingCalls);
    visit(1);
    record.head[11]=0;
    hkConvexListAgent3_warpTime(0,&record,3,8,context);
    assert(timingCalls==9);
    visit(2);
    CallIfNotFlagged(0,reinterpret_cast<int>(&record),reinterpret_cast<int>(&context));
    assert(timingCalls==18);
    visit(3);
    for (int b=0; b<2; ++b)
        for (int j=0; j<6; ++j) reinterpret_cast<unsigned char*>(track.m_data[b])[17+j*48]=0;
}

static void exercise(Heap& heap) {
    struct Storage { BlockPoolArrayLocalForm track; unsigned guard; };
    Storage s{{nullptr, 0, 0}, 0xabcdef12};
    auto& t=s.track;
    assert(InitAndReturnTail(nullptr,nullptr,&s)==reinterpret_cast<char*>(&s)+16);
    assert(t.m_iElementCount==1 && t.m_iCapacityState==6 && t.m_data==heap.array);
    auto* block=t.m_data[0];
    assert(block==heap.live[0] && block->unk00==16 && block->unk10==1 && block->unk13==16);
    assert(block->unk11==0x5a && block->unk12==0x5a && block->unk14==-1 && block->unk18==-1);
    Object_HkAgent1nMachine_Destroy_Thunk(nullptr,&t,&manager,&owner,&dispatcher);
    checkReset(t);
    assert(n==2 && events[0]==100 && events[1]==200 && !heap.array && s.guard==0xabcdef12);
    n=0;
    heap.allocated=heap.freed=0;
    BlockPoolBlock* slots[4]{};
    t.m_data=slots;
    t.m_iCapacityState=int(0x80000004u);
    hkAgent1nMachine_Create(&t);
    assert(!heap.array && t.m_data==slots && t.m_iElementCount==1);
    slots[1]=new (heap.blockAlloc(512)) BlockPoolBlock;
    t.m_iElementCount=2;
    dispatcher.m_kAgent3FunctionTable[0].m_pAgent3DestroyFuncs=release;
    const unsigned char commands[2][6]={{0,2,3,4,5,6},{10,11,12,13,14,1}};
    for (int b=0; b<2; ++b) {
        auto* ptr=reinterpret_cast<char*>(slots[b])+16;
        slots[b]->unk00=6*48;
        for (int i=0; i<6; ++i) {
            auto* entry=reinterpret_cast<S_00da40e0_Entry*>(ptr+i*48);
            entry->m_ucAgentType=commands[b][i];
            entry->m_ucNnTrackType=0;
            entry->m_iElementCount=48;
        }
    }
    exerciseTime(t);
    hkAgent1nMachine_Destroy(&t,&dispatcher,&manager,owner);
    checkReset(t);
    const unsigned sequence[]={2,3,4,5,6,100,10,11,12,13,14,101};
    assert(n==12 && !std::memcmp(events,sequence,sizeof(sequence)));
    assert(heap.freed==2 && !heap.array && s.guard==0xabcdef12);
}

int main() {
    bhkMemoryAllocator base;
    hkMemoryRouter router;
    router.setHeap(&base);
    router.setDebug(&base);
    assert(!hkBaseSystem_initThread(&router));
    Heap heap;
    router.setHeap(&heap);
    exercise(heap);
    router.setHeap(&base);
    assert(!hkBaseSystem_quitThread());
    return 0;
}
