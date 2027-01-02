"""Exercise the PC manager with native NiNode children, allocator and Win32 tasklets."""
from build_x64 import ROOT
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_media_access import GLOBALS
from x86_sky_roots import MAIN
from test_x86_master_particle import BOUNDARIES, MASTER_TEST


def run():
    native = (ROOT / 'tools/x64/fnv_native_node.inl').read_text()
    body = (ROOT / 'tools/x64/fnv_win32_particle_manager.inl').read_text()
    master = (ROOT / 'tools/x64/fnv_win32_master_particle.h').read_text()
    implementation = (ROOT / 'tools/x64/fnv_win32_master_particle.inl').read_text()
    emitter = (ROOT / 'tools/x64/fnv_win32_multi_emitter.inl').read_text()
    body = body.replace('#include "fnv_win32_master_particle.h"', master[master.index('#include "NiTListItem.h"'):])
    header = (ROOT / 'tools/x64/fnv_win32_particle_manager.h').read_text()
    main = source(MAIN)
    tes = source('src/fallout_shared/tes.cpp')
    assert '::g_TES->PreloadAddonNodes();' in main
    assert '::g_TES->UnloadAddonNodes();' in source('src/fallout_shared/bgssceneinfo.cpp')
    assert 'reinterpret_cast<::TES*>(this)->UnloadAddonNodes();' in source('src/staging/blk_00440000_od.cpp')
    assert 'if (IsMasterParticleSystem())' in source('src/fallout_shared/bgsaddonnode.cpp')
    lock = source('tools/x64/fnv_native_actor_messages.inl')
    slot = 'NiPointer<NiNode> g_011ded58(0);'
    assert source(GLOBALS).count(slot) == 1
    shutdown = source('tools/x64/fnv_native_main.inl')
    clear = '    g_011ded58 = nullptr;'
    assert shutdown.index('    g_011deda4 = nullptr;') < shutdown.index(clear) < shutdown.index('    g_011deb00 = nullptr;')
    assert 'DAT_011ded58' not in main
    assert 'Main_GetMasterParticleSystemManager()->ClearAllParticles();' in source(
        'src/fallout/misc/saveload/bgssaveloadglobaldata.cpp')
    getter = method(source('src/staging/blk_00440000_od.cpp'),
                    'BSParticleSystemManager* __cdecl Main_GetMasterParticleSystemManager()')
    attach = '    p->AddObjectAt(5, g_011ded58.m_pObject);'
    create = main[main.index('    g_011ded58 = new'):main.index(attach) + len(attach)]
    # Supply only the unrelated scene surface; execute production child array
    # growth, attachment, virtual wrappers, smart pointers and group lifecycle.
    check('particle_manager', '\n'.join([
        PRELUDE, native[native.index('template<> ChildArrayBase::NiTArray'):native.index('NiObject* NiNode_CreateObject')],
        native[native.index('NiNode::~NiNode()'):native.index('#if defined(_M_IX86)')],
        '#include "fnv_win32_node_children.inl"',
        BOUNDARIES,
        header[header.index('class BSWin32TaskletGroupData;'):],
        body[body.index('#include "fnv_native_tasklets.h"'):], slot, getter,
        implementation[implementation.index('using ParticleArray ='):],
        method(emitter, 'NiAVObject* BSMasterParticleSystem::NextEmitter()'),
        MASTER_TEST,
        'void stop() {', clear, '}',
        next(l for l in main.splitlines() if 'constexpr char str_01082c28' in l),
        'void start(NiNode* p) {', create, '}', ADDON_FIXTURE,
        method(tes, 'static void AssignPreloadQueue('),
        method(tes, 'void TES::PreloadForms()'),
        method(tes, 'void TES::UnPreloadForms()'),
        method(tes, 'void TES::UnloadAddonNodes()'),
        method(tes, 'void TES::PreloadAddonNodes()'), TEST,
    ]), headers=['include/' + name + '.h' for name in (
        'NiPointer', 'NiTListItem', 'MemoryManager', 'BSWin32TaskletData', 'LockPrimitive', 'AutoMemContext')],
        companions=[source('src/bssystem/console/bsconsoletaskletmanager.cpp') + '\n' +
                    '\n'.join(line for line in lock.splitlines() if line.startswith('LockPrimitive::'))],
        native_allocator=True)


PRELUDE = r'''
#include <cassert>
#include <cstring>
#include <intrin.h>
#include "fnv_native_allocator.h"
#include "fnv_native_nirefobject.inl"
#include "NiRTTI.h"
NiRTTI::NiRTTI(const char* n, const NiRTTI* p) : m_pcName(n), m_pkBaseRTTI(p) {}
#define FNV64_NIPOINTER_INLINE_BODIES
#include "fnv_win32_portal_children.h"
using ChildPointer = NiPointer<NiAVObject>;
using ChildArrayBase = NiTArray<ChildPointer, NiTNewInterface<ChildPointer>>;
using NiFixedString = const char*;
class NiViewerStringsArray { public: unsigned count=0; };
class CloningProcess {};
class NiNode;
class NiParticles;
struct NiStream;
struct NiUpdateData {float fTime;};
class NiObject : public NiRefObject {
public:
    virtual bool IsEqual(NiObject* p) const {return p!=nullptr;}
    virtual bool RegisterStreamables(NiStream&){return true;}
    virtual void LoadBinary(NiStream&){}
    virtual void LinkObject(NiStream&){}
    virtual void SaveBinary(NiStream&){}
    virtual void PostLinkObject(NiStream&){}
};
class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {
public:
    virtual const NiRTTI* GetRTTI() const { return nullptr; }
    virtual NiParticles* IsParticlesGeom() const {return nullptr;}
    virtual NiNode* IsSceneNode() const {return nullptr;}
    NiNode* m_pkParent = nullptr;
    const char* name = nullptr;
    struct {const char* m_kHandle=nullptr;} m_kName;
    enum { APP_CULLED=1 };
    unsigned m_uFlags=0;
    unsigned char pad[0x9c-24]{};
};
static unsigned copies, viewers;
static float times[3];
static unsigned passFlags;
class NiNode : public NiAVObject {
public:
    static const NiRTTI ms_kRTTI;
    NiNode(unsigned short = 0);
    ~NiNode() override;
    void SetName(const char* s) { name=s; }
    NiNode* IsSceneNode() const override {return const_cast<NiNode*>(this);}
    virtual void UpdateDownwardPass(NiUpdateData& d,unsigned f){times[0]=d.fTime;passFlags=f;}
    virtual void UpdateSelectedDownwardPass(NiUpdateData& d,unsigned f){times[1]=d.fTime;passFlags=f;}
    virtual void UpdateRigidDownwardPass(NiUpdateData&,unsigned){assert(false);}
    virtual NiObject* MakeClone(CloningProcess&) { assert(false); return nullptr; }
    virtual void GetViewerStrings(NiViewerStringsArray*) { ++viewers; }
    void CopyMemberData(NiNode* target, CloningProcess&) {
        assert(this != target);
        ++copies;
        target->SetName(name);
        if(m_kChildren.m_usSize)
            target->ReplaceNthObject(0, m_kChildren.m_pBase[0].m_pObject);
    }
    virtual void AttachChildInAvailableSlot(NiAVObject*, bool);
    virtual void AddObjectAt(unsigned, NiAVObject*);
    virtual void RemoveObject2(NiAVObject*, NiAVObject**);
    virtual void RemoveObject(NiAVObject*);
    virtual void RemoveNthObject2(unsigned, NiAVObject**);
    virtual void RemoveNthObject(unsigned);
    virtual void ReplaceNthObject2(unsigned, NiAVObject*, NiAVObject**);
    virtual void ReplaceNthObject(unsigned, NiAVObject*);
    NiTObjectArray<ChildPointer> m_kChildren;
};
const NiRTTI NiNode::ms_kRTTI("NiNode", nullptr);
'''

ADDON_FIXTURE = r'''
#include "AutoMemContext.h"
static int queues, closed;
static const char DAT_01017874[] = "TES.cpp";
struct QueuedFile {
    int refs = 0;
    explicit QueuedFile(int priority) { assert(priority==5 && FnvMemory::Context()==7); ++queues; }
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs>0); if (!--refs) { ++closed; delete this; } }
};
struct TES {
    QueuedFile* spPreloadedAddonNodes = nullptr;
    QueuedFile* spPreloadedForms = nullptr;
    void PreloadForms();
    void UnPreloadForms();
    void PreloadAddonNodes();
    void UnloadAddonNodes();
};
struct TESModel {};
struct BGSAddonNode : TESModel {
    unsigned iIndex, iMasterParticleSystemIndex;
    struct { unsigned short m_usAddonNodeIndex; } Data;
    const char* path;
    bool IsMasterParticleSystem() { return path != nullptr; }
    const char* GetModelFilePath() { return path; }
};
#include "IO_TASK_PRIORITY.h"
static int visits;
static QueuedFile* formTask;
struct BGSPreloadable {
    virtual void QueueResourceLoad(IO_TASK_PRIORITY, QueuedFile*) = 0;
};
struct Part : BGSPreloadable {
    int order;
    explicit Part(int n) : order(n) {}
    void QueueResourceLoad(IO_TASK_PRIORITY priority, QueuedFile* task) override {
        assert(priority==5 && FnvMemory::Context()==7 && task && task->refs==1);
        if (!visits) formTask=task;
        assert(formTask==task && ++visits==order);
    }
};
struct Parts { Part* m_item; Parts* m_pkNext; };
struct Weapon {
    void QueueResourceLoad(int p, QueuedFile* q, bool scope) {
        assert(p==5 && !scope && visits==2 && q==formTask);
        ++visits;
    }
};
static Weapon* DAT_011ca278;
struct Handler {
    BGSAddonNode* slots[4];
    Parts* parts = nullptr;
    Parts* GetBGSBodyPartDataList() { return parts; }
    unsigned GetAddonNodeCount() { return 4; }
    BGSAddonNode* GetAddonNodeByIndex(unsigned i) { assert(i<4); return slots[i]; }
};
static Handler* g_dataHandler;
struct Loader {
    NiNode* model;
    QueuedFile* borrowed = nullptr;
    int loads = 0, releases = 0;
    NiNode* LoadFile(const char* s, int lod, bool a, bool b, bool c, bool d) {
        assert(s==g_dataHandler->slots[loads+2]->path && !lod && a && !b && !c && !d);
        return ++loads==1 ? nullptr : model;
    }
    void ReleaseModel(const char* s, bool a, unsigned b) {
        assert(s==g_dataHandler->slots[releases+2]->path && a && b==1);
        if (++releases==2) assert(model->m_pkParent==Main_GetMasterParticleSystemManager());
    }
    void ProcessModelRequest(TESModel* m, int p, QueuedFile* q, int lod, bool a, bool b, bool c) {
        assert(!borrowed && m==g_dataHandler->slots[1] && p==5 && !lod && a && !b && !c);
        assert(q && q->refs==1); borrowed=q;
    }
};
static Loader* g_modelLoader;
'''

TEST = r'''
struct Master : BSMasterParticleSystem {
    const NiRTTI* type = &masterParticleSystemType;
    explicit Master(unsigned index) { id=index; }
    const NiRTTI* GetRTTI() const override { return type; }
};
int main() {
    assert(!Main_GetMasterParticleSystemManager());
    {
        NiNode root(0);
        start(&root);
        auto* mgr = Main_GetMasterParticleSystemManager();
        NiNode* node = mgr;
        assert(node && node->GetRefCount()==2 && root.m_kChildren.m_pBase[5].m_pObject==node);
        assert(node->GetRTTI()==&BSParticleSystemManager::ms_kRTTI);
        assert(!std::strcmp(node->name,"Master Particle Systems"));
        node->GetViewerStrings(nullptr);
        assert(viewers==1 && mgr->capacity==10);
        for (unsigned i=0;i<10;++i) assert(mgr->childIndices[i]==~0u);
        auto* group = *mgr->group;
        assert(group && GetTaskletManager().OpenTaskletGroup(group));
        assert(GetTaskletManager().CloseTaskletGroup(group));
        GetTaskletManager().WaitForCompletion(group);
        NiRTTI derived("derived", &masterParticleSystemType);
        NiPointer<Master> a(new Master(1)), b(new Master(19)), c(new Master(1));
        Master* first = a.m_pObject;
        Master* second = b.m_pObject;
        Master* other = c.m_pObject;
        other->type = &derived;
        mgr->AddMasterParticleSystem(nullptr);
        mgr->AddMasterParticleSystem(other);
        other->type = &masterParticleSystemType;
        other->id = ~0u;
        mgr->AddMasterParticleSystem(other);
        assert(!mgr->m_kChildren.m_usSize);
        other->id = 1;
        BGSAddonNode normal{{},42,54,{71},nullptr}, missing{{},4,7,{9},"missing"}, ok{{},82,1,{0xf123},"master"};
        Handler data{{nullptr,&normal,&missing,&ok}};
        Loader loader{first};
        g_dataHandler=&data;
        g_modelLoader=&loader;
        first->id=~0u;
        first->unknownBE[0]=77;
        TES world;
        const int context = FnvMemory::Context();
        world.PreloadAddonNodes();
        world.PreloadAddonNodes();
        assert(first->id==1 && first->index==82 && first->addonIndex==0xf123 && first->unknownBE[0]==77);
        assert(FnvMemory::Context()==context && queues==1 && loader.loads==2 && loader.releases==2);
        assert(world.spPreloadedAddonNodes==loader.borrowed && loader.borrowed->refs==1);
        AssignPreloadQueue(world.spPreloadedAddonNodes,loader.borrowed);
        assert(!closed && loader.borrowed->refs==1);
        Part partOne(1), partTwo(2);
        Parts end{nullptr,nullptr}, tail{&partTwo,&end}, gap{nullptr,&tail}, head{&partOne,&gap};
        data.parts=&head;
        Weapon fists;
        DAT_011ca278=&fists;
        world.PreloadForms();
        world.PreloadForms();
        assert(visits==3 && queues==2 && world.spPreloadedForms==formTask);
        assert(formTask!=loader.borrowed && formTask->refs==1 && FnvMemory::Context()==context);
        world.UnPreloadForms();
        world.UnPreloadForms();
        assert(!world.spPreloadedForms && closed==1 && loader.borrowed->refs==1);
        data.parts=nullptr;
        DAT_011ca278=nullptr;
        world.PreloadForms();
        assert(queues==3 && visits==3 && world.spPreloadedForms->refs==1);
        world.UnloadAddonNodes();
        world.UnloadAddonNodes();
        assert(!world.spPreloadedAddonNodes && closed==2 && world.spPreloadedForms->refs==1);
        world.UnPreloadForms();
        assert(!world.spPreloadedForms && closed==3);
        mgr->AddMasterParticleSystem(other);
        assert(first->GetRefCount()==2 && other->GetRefCount()==1);
        mgr->AddMasterParticleSystem(second);
        assert(mgr->capacity==30 && mgr->childIndices[1]==0 && mgr->childIndices[19]==1);
        assert(mgr->childIndices[18]==~0u && mgr->childIndices[29]==~0u);
        CloningProcess proc;
        auto* clone = static_cast<BSParticleSystemManager*>(node->MakeClone(proc));
        assert(copies==1 && clone->name==node->name && !clone->m_kChildren.m_usSize);
        assert(clone->group!=mgr->group && *clone->group!=group && *clone->group);
        assert(clone->childIndices!=mgr->childIndices && clone->capacity==10);
        delete clone;
        assert(*mgr->group==group && first->GetRefCount()==2);
        ChildPointer result(other);
        node->RemoveNthObject2(0,&result.m_pObject);
        assert(!result.m_pObject && other->GetRefCount()==1);
        result = other;
        node->ReplaceNthObject2(0,other,&result.m_pObject);
        assert(!result.m_pObject && other->GetRefCount()==1 && first->m_pkParent==node);
        node->RemoveObject2(first,&result.m_pObject);
        assert(!first->m_pkParent && result.m_pObject==first && first->GetRefCount()==2);
        assert(mgr->childIndices[1]==~0u && mgr->FindChildIndex(second)==~0u);
        unsigned char system[0xda]{}, untouched[0xda]{};
        second->systems.SetSize(3);
        second->systems.SetAt(0,nullptr);
        second->systems.SetAt(1,reinterpret_cast<NiParticles*>(system));
        second->systems.m_pBase[2]=reinterpret_cast<NiParticles*>(untouched);
        system[0xd7]=45;
        system[0xd9]=82;
        mgr->ClearAllParticles();
        assert(system[0xd7]==45 && system[0xd8]==1 && system[0xd9]==82 && !untouched[0xd8]);
        mgr->AddMasterParticleSystem(other);
        assert(mgr->childIndices[1]==0 && mgr->FindChildIndex(second)==1);
        node->RemoveObject(other);
        assert(other->GetRefCount()==1 && mgr->childIndices[1]==~0u);
        stop();
        stop();
        assert(!Main_GetMasterParticleSystemManager() && node->GetRefCount()==1);
        root.RemoveObject(node);
        assert(second->GetRefCount()==1 && !second->m_pkParent);
    }
    assert(!NiRefObject::ms_lObjectCount);
    testMaster();
    assert(!NiRefObject::ms_lObjectCount);
}
'''


if __name__ == '__main__':
    run()
