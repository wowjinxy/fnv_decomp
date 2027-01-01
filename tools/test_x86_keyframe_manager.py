"""Win32 keyframe manager: actual pooled map, sequence, allocator and KF paths."""
from test_x86_actor_stop import ROOT, method, source
from test_x86_pair_map import check
from x86_keyframe_manager import MANAGER


def run():
    native = ROOT / 'tools/x64'
    unit = source(MANAGER)
    manager = (native / 'fnv_win32_keyframe_manager.inl').read_text()
    kf = (native / 'fnv_win32_keyframe_file.inl').read_text()
    header = (native / 'fnv_win32_sequence.h').read_text()
    seq = (native / 'fnv_win32_sequence.inl').read_text()
    extras = (native / 'fnv_native_objectnet_stream.inl').read_text()
    # Record file and stream operations, supplying small objects at the
    # unrelated controller and extra-data boundaries.
    code = '\n'.join([r'''
#include <cassert>
#include <cstring>
#include <cctype>
#include "MemoryManagerGlobals.h"
#include "NiMemObject.h"
#include "fnv_native_allocator.h"
#include "fnv_native_pointer_pool.inl"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
#include "NiTPrimitiveArray.h"
#include "fnv_win32_screen_arrays.h"
struct NiRTTI { const char* name; const NiRTTI* parent;
    NiRTTI(const char* n,const NiRTTI* p) : name(n),parent(p) {} };
NiRTTI DAT_011f49e4("NiTimeController",nullptr);
struct NiStream;
struct NiUpdateData {};
struct NiObject : NiMemObject {
    unsigned refs=0;
    static const NiRTTI ms_RTTI;
    virtual ~NiObject() = default;
    virtual const NiRTTI* GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream&) {}
    virtual void LinkObject(NiStream&) {}
    NiObject* DynamicCast(const NiRTTI* r) { return GetRTTI()==r?this:nullptr; }
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs); if (!--refs && GetRTTI()!=&ms_RTTI) OnZero(); }
    virtual void OnZero() { delete this; }
};
const NiRTTI NiObject::ms_RTTI("NiObject",nullptr);
static int loads,links;
struct NiTimeController : NiObject {
    NiPointer<NiTimeController> m_spNext;
    char pad[40];
    virtual void Update(NiUpdateData&) {}
    virtual bool TargetIsRequiredType() const=0;
    bool HasAVObjectTarget() const { return true; }
    void LoadBinary(NiStream&) override { ++loads; }
    void LinkObject(NiStream&) override { ++links; }
};
struct NiTransformController : NiTimeController {
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
    bool TargetIsRequiredType() const override { return true; }
    void OnZero() override {}
};
struct NiTextKeyExtraData : NiObject {
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
    void OnZero() override {}
};
const NiRTTI NiTransformController::ms_RTTI("transform",nullptr);
const NiRTTI NiTextKeyExtraData::ms_RTTI("keys",nullptr);
struct Key { const char* m_kHandle; };
const NiRTTI textType("string",nullptr);
const NiRTTI* NiStringExtraDataRTTI() { return &textType; }
struct NiStringExtraData : NiObject {
    Key m_kString;
    const NiRTTI* GetRTTI() const override { return &textType; }
    void OnZero() override;
};
using NiRefObject = NiObject;
struct NiObjectNET : NiObject {
    Key m_kName;
    NiObject** m_ppkExtra;
    unsigned short m_usExtraDataSize,m_usMaxSize;
    NiTimeController* m_spControllers;
};
''', extras[extras.index('using ExtraDataMutex = std::recursive_mutex;'):extras.index('#else', extras.index('using ExtraDataMutex'))],
        method(extras, 'ExtraDataMutex& ExtraDataLock()'),
        method(extras, 'void RemoveSequenceHelperExtra('), method(extras, 'void ClearSequenceHelperExtras('),
        r'''
static NiObjectNET* owner;
static unsigned releases;
void NiStringExtraData::OnZero() {
    assert(owner && owner->m_usExtraDataSize==2-releases);
    assert(owner->m_ppkExtra[owner->m_usExtraDataSize-1]==this);
    ++releases;
}
struct NiSequenceStreamHelper : NiObjectNET {
    static const NiRTTI ms_RTTI;
    const NiRTTI* GetRTTI() const override { return &ms_RTTI; }
};
const NiRTTI NiSequenceStreamHelper::ms_RTTI("helper",nullptr);
static NiObject* top;
static unsigned version=0x04010003;
struct NiStream {
    unsigned m_uiNifFileVersion=version;
    NiPointer<NiObject> slot;
    struct { NiPointer<NiObject>* m_pBase; unsigned m_uiSize; } m_kTopObjects{&slot,1};
    unsigned numbers[12]{},pos=0;
    const char* strings[6]{};
    NiObject* linksIn[4]{};
    unsigned next=0,ids=0,block=99,read=0;
    bool Load(const char* path) {
        if (strcmp(path,"run.kf")) return false;
        slot=top;
        return true;
    }
    void ReadCString(char*& s) {
        assert(!s && next<6);
        const char* name=strings[next++];
        unsigned n=strlen(name)+1;
        s=static_cast<char*>(_NiMalloc_00aa1070(n));
        strcpy_s(s,n,name);
    }
    void ReadLinkID() { ++ids; }
    void SetLinkIDCount(unsigned n) { assert(n==ids); block=n; }
    unsigned GetLinkID() { assert(block!=99); return block; }
    NiObject* GetLoadedObject() { assert(read<ids && links); return linksIn[read++]; }
};
namespace FnvStartup {
template<class T> void ReadStreamValue(NiStream& s,T& v) {
    assert(loads && s.pos<12); v=static_cast<T>(s.numbers[s.pos++]);
}
}
''', header[header.index('class NiTextKeyExtraData;'):],
        seq[seq.index('const NiRTTI NiSequence::ms_RTTI'):],
        method(source('src/gamebryo2.2/corelibs/nisystem/console/nisystem.cpp'), 'int NiStricmp('),
        unit[:unit.index('#include "fnv_win32_keyframe_manager.inl"')],
        r'''
using IdArray=NiTArray<unsigned,NiTMallocInterface<unsigned>>;
template<> IdArray::NiTArray(unsigned capacity,unsigned growth)
    :m_pBase(nullptr),m_usMaxSize(0),m_usSize(0),m_usESize(0),m_usGrowBy(growth) { assert(!capacity); }
template<> IdArray::~NiTArray() { _NiFree_00aa10f0(m_pBase); }
template<> void IdArray::SetSize(unsigned count) {
    assert(count==1 && !m_pBase);
    m_pBase=static_cast<unsigned*>(_NiMalloc_00aa1070(4));
    m_usMaxSize=1;
}
''', manager[manager.index('using FnvPooledValue'):],
        kf[kf.index('void ClearSequenceHelperExtras'):], unit[unit.index('// 00A4DB60'):],
        r'''
NiSequence* Find(NiKeyframeManager& manager,const char* key) {
    auto& map=manager.m_kMap;
    auto* node=map.m_ppkHashTable[map.KeyToHashIndex(key)];
    while(node && strcmp(node->m_key,key)) node=node->m_pkNext;
    assert(node && node->m_val.m_pObject->m_pcName==node->m_key);
    return node->m_val.m_pObject;
}
int main() {
    assert(FnvMemory::Initialize());
    NiPointer<NiSequence> sequence(new NiSequence("old",12,12));
    NiPointer<NiSequence> other(new NiSequence("run",12,12));
    top=sequence.m_pObject;
    {
        auto* manager=static_cast<NiKeyframeManager*>(NiKeyframeManager_CreateObject());
        assert(manager->GetRTTI()->parent==&DAT_011f49e4);
        assert(manager->m_kMap.m_uiHashSize==37 && !manager->m_kMap.m_bCopy);
        assert(!manager->Add("missing.kf","no",0) && !manager->Add("run.kf","no",1));
        NiStream s;
        s.numbers[0]=2; s.numbers[1]=1; s.numbers[2]=0; s.numbers[3]=0;
        s.strings[0]="run"; s.strings[1]="run.kf"; s.linksIn[0]=other.m_pObject;
        manager->LoadBinary(s);
        assert(loads==1 && s.ids==1 && s.block==1 && s.pos==4 && s.next==2);
        assert(Find(*manager,"run")==top && top->refs==2);
        manager->LinkObject(s);
        assert(links==1 && s.read==1 && top->refs==1 && other.m_pObject->refs==2);
        assert(Find(*manager,"run")==other.m_pObject && manager->m_kMap.m_kItemCount.m_uiCount==1);
        delete manager;
        assert(other.m_pObject->refs==1);
    }
    NiTextKeyExtraData keys;
    NiTransformController a,b;
    {
        NiKeyframeManager m;
        NiStream empty;
        m.LoadBinary(empty);
        m.LinkObject(empty);
        assert(empty.block==0 && !empty.read);
        NiObject wrong;
        top=&wrong;
        assert(!m.Add("run.kf",nullptr,0) && !wrong.refs);
        top=nullptr;
        assert(!m.Add("run.kf",nullptr,0));
        NiStream legacy;
        legacy.m_uiNifFileVersion=0x04010002;
        legacy.numbers[0]=1; legacy.numbers[1]=0; legacy.numbers[2]=38; legacy.numbers[3]=2;
        legacy.strings[0]="turn"; legacy.strings[1]="left"; legacy.strings[2]="right";
        legacy.linksIn[0]=&keys; legacy.linksIn[1]=&a; legacy.linksIn[2]=&b;
        m.LoadBinary(legacy);
        assert(legacy.block==99 && legacy.next==3 && legacy.ids==3);
        m.LinkObject(legacy);
        auto* x=Find(m,"turn");
        assert(!pending && legacy.read==3 && x->m_uiSequenceValue==38 && x->refs==1);
        assert(x->m_spTextKeyData.m_pObject==&keys && keys.refs==1);
        assert(!strcmp(x->m_kStringArray.m_pBase[1],"right") && x->m_kControllers.m_pBase[0].m_pObject==&a);
    }
    assert(!keys.refs && !a.refs && !b.refs);
    {
        NiKeyframeManager m;
        NiSequenceStreamHelper helper;
        helper.IncRefCount();
        version=0x04010002; top=&helper;
        NiStringExtraData n1,n2;
        n1.m_kString={"first"}; n2.m_kString={"second"};
        owner=&helper;
        helper.m_ppkExtra=static_cast<NiObject**>(_NiMalloc_00aa1070(3*sizeof(NiObject*)));
        helper.m_kName={"walk"}; helper.m_usExtraDataSize=helper.m_usMaxSize=3;
        n1.IncRefCount(); n2.IncRefCount(); keys.IncRefCount();
        helper.m_ppkExtra[0]=&n1; helper.m_ppkExtra[1]=&keys; helper.m_ppkExtra[2]=&n2;
        helper.m_spControllers=&a; a.m_spNext=&b;
        assert(m.Add("run.kf",nullptr,0) && !helper.m_usExtraDataSize && !a.m_spNext.m_pObject);
        assert(releases==2 && !helper.m_ppkExtra && !helper.m_usMaxSize);
        auto* x=Find(m,"walk");
        assert(!x->m_uiSequenceValue && x->m_spTextKeyData.m_pObject==&keys);
        assert(x->m_kControllers.m_pBase[1].m_pObject==&b && !strcmp(x->m_kStringArray.m_pBase[0],"first"));
        assert(helper.refs==1 && keys.refs==1 && a.refs==1 && b.refs==1);
    }
    assert(!keys.refs && !a.refs && !b.refs);
}
'''])
    check('keyframe_manager', code, native_allocator=True,
          companions=((native / 'fnv_native_global_new.cpp').read_text(),))


if __name__ == '__main__':
    run()
