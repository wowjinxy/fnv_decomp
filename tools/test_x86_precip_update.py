"""Win32 precipitation: queue arguments, weather blending and root lifetime."""
from build_x64 import ROOT
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_world_sky import PRECIP, STAGING


def run():
    raw = (ROOT / 'tools/x64/fnv_win32_precip_update.inl').read_text()
    unit = source(PRECIP)
    staging = source(STAGING)
    assert 'RainSystem::Precipitation_Update' not in staging
    assert 'static float DAT_011ae5d0 = 10.0f;' in staging
    assert 'fnv_win32_precip_update.inl' in unit
    slots = '\n'.join(f'    virtual void slot{i}() {{ assert(false); }}'
                      if i != 35 else '    virtual void SetVertices(int n) { vertices=n; ++writes; }'
                      for i in range(41))
    check('precip_update', '\n'.join([
        FIXTURE.replace('    // SLOTS', slots),
        method(staging, 'void AddToGlobal(float value)'),
        method(unit, 'void Precipitation::FlushAll()'),
        raw[raw.index('static unsigned ModelLength'):],
        TEST,
    ]))


FIXTURE = r'''
#include <cassert>
#include <cstring>
#include "fnv_win32_model_queue.h"
struct Point { float z; };
struct Camera {
    Point location;
    Point& NiAVObject_GetWorldTranslate(){return location;}
} camera;
namespace FnvStartup { Camera* WorldCameraRoot(){return &camera;} }
struct Cell { bool water; bool HasWater() const {return water;} } cell;
struct Player { Cell* pParentCell; float GetRelevantWaterHeight(){return 7;} } player{&cell}, *_g_thePlayer=&player;
struct SaveGame { bool loading; bool GetLoading(){return loading;} } save, *g_TESSaveLoadGame=&save;
struct TESModel {
    struct Text {
        const char* path = "";
        unsigned Length(){return strlen(path);}
    } m_kModelFilePath;
    const char* GetModelFilePath() {return m_kModelFilePath.path;}
};
struct TESWeather {
    TESModel precipNIF;
    float GetWeatherData(int i, float hi, float lo) {
        if (i==6) {assert(hi==.999f && lo==0); return .25f;}
        assert(i==7 && hi==1 && lo==.001f); return .75f;
    }
};
struct Sky {
    unsigned eMode=2,flags=0;
    TESWeather* pCurrentWeather{}, *pLastWeather{};
    float fCurrentWeatherPct{};
    static Sky* GetInstance(){static Sky instance; return &instance;}
};
float DAT_011ae5d0=10;
struct RainResource {
    static int live;
    RainResource(int zero){assert(!zero);++live;}
    ~RainResource(){--live;}
};
int RainResource::live;
const char* queued;
QueueHelper queue;
QueueHelper* g_modelLoader=&queue;
void QueueHelper::ModelLoader_QueueModel_00444040(int path, int a, int b, int c, bool d, bool e, bool f) {
    assert(!a && !b && !c && !d && !e && !f);
    queued=reinterpret_cast<const char*>(path);
}
int BSstricmp(const char* a, const char* b){return _stricmp(a,b);}
bool available;
const char* loaded[8];
int loads, releases;
struct RainManager {
    bool ModelLoader_FindModel(const char*, RainResource*) {assert(RainResource::live==1);return available;}
    void ModelLoader_ReleaseFile(const char* path) {
        assert(RainResource::live==1 && loads && loaded[loads-1]==path);++releases;
    }
};
struct NiTriBasedGeomData {
    // SLOTS
    virtual void Set(int n){active=n;}
    virtual unsigned short Get(){return active;}
    unsigned short active{},m_usTriangles{40},m_usVertices{64},vertices{},writes{};
};
struct NiShadeProperty { int iShaderPropertyType=0x12; char padding[0x5c]{}; int count=8; };
struct NiAVObject {
    NiShadeProperty* prop{};
    NiShadeProperty* GetProperty(unsigned n){assert(n==3);return prop;}
};
struct NiGeometry : NiAVObject { struct { NiTriBasedGeomData* m_pObject; } m_spModelData; };
struct FUN_0043b370_cls {
    int flags=8;
    void NiAVObject_SetBit(bool set, unsigned mask) {
        assert(mask==1);
        if(set)flags|=mask; else flags&=~mask;
    }
};
struct NiNode : FUN_0043b370_cls, NiAVObject {
    int refs=1;
    struct Children { struct Slot { NiAVObject* m_pObject; } m_pBase[6]{}; } m_kChildren;
    NiNode* removed[4]{};
    int count{};
    void RemoveObject(NiAVObject* child) {
        auto* n=static_cast<NiNode*>(child);
        assert(n->refs==1);
        removed[count++]=n;
    }
};
template<class T> struct NiPointer {
    T* m_pObject{};
    operator T*() const {return m_pObject;}
    void operator=(T* n){assert(!n && m_pObject); --m_pObject->refs; m_pObject=n;}
};
struct Precipitation {
    NiPointer<NiNode> spCurrentPrecipRoot,spLastPrecipRoot;
    NiNode* pParent{};
    float fBirthRate{};
    TESModel* pQueuedModel{};
    void QueuePrecipitationObject(TESModel*);
    void Load(const char* path){loaded[loads++]=path;}
    void Update(float);
    void FlushAll();
};
'''


TEST = r'''
int main() {
    Sky* sky=Sky::GetInstance();
    TESWeather a,b;
    a.precipNIF.m_kModelFilePath.path="rain.nif";
    b.precipNIF.m_kModelFilePath.path="snow.nif";
    sky->pCurrentWeather=&a;
    sky->pLastWeather=&b;
    Precipitation rain;
    rain.QueuePrecipitationObject(nullptr);
    assert(loads==1 && !loaded[0]);
    sky->flags=2;
    rain.Update(.5f);
    assert(queued==a.precipNIF.GetModelFilePath() && rain.pQueuedModel==&a.precipNIF);
    sky->flags=0;
    rain.Update(.5f);
    assert(!RainResource::live && !releases && loads==1 && rain.pQueuedModel);
    sky->pCurrentWeather=&b;
    rain.Update(.5f);
    assert(queued==b.precipNIF.GetModelFilePath() && rain.pQueuedModel==&b.precipNIF);
    available=true;
    rain.Update(.5f);
    assert(loads==2 && releases==1 && !rain.pQueuedModel && !RainResource::live);
    assert(DAT_011ae5d0==10 && rain.fBirthRate==0);

    NiNode parent,now,old;
    rain.pParent=&parent;
    rain.spCurrentPrecipRoot.m_pObject=&now;
    rain.spLastPrecipRoot.m_pObject=&old;
    sky->pCurrentWeather=&a;
    NiShadeProperty shade,wrong;
    wrong.iShaderPropertyType=0x11;
    NiTriBasedGeomData current,previous;
    NiGeometry geom,prev,other;
    geom.prop=prev.prop=&shade;
    geom.m_spModelData.m_pObject=&current;
    prev.m_spModelData.m_pObject=&previous;
    other.prop=&wrong;
    now.m_kChildren.m_pBase[0].m_pObject=&other;
    now.m_kChildren.m_pBase[1].m_pObject=&geom;
    now.m_kChildren.m_pBase[3].m_pObject=&prev;
    old.m_kChildren.m_pBase[0].m_pObject=&prev;
    sky->fCurrentWeatherPct=.25f;
    rain.Update(.5f);
    assert(current.writes==0 && previous.active==25 && previous.vertices==64);
    assert(rain.fBirthRate>5.32f && rain.fBirthRate<5.34f && DAT_011ae5d0==10.5f);
    queued=nullptr;
    rain.QueuePrecipitationObject(&a.precipNIF);
    assert(!queued);
    cell.water=true;
    camera.location.z=6;
    sky->fCurrentWeatherPct=.75f;
    rain.Update(.5f);
    assert(current.active==25 && current.vertices==64 && !previous.active && !previous.vertices);
    assert(now.flags==9 && old.flags==9);
    camera.location.z=7;
    rain.Update(.5f);
    assert(current.writes==1 && previous.writes==2 && now.flags==8 && old.flags==8);
    sky->eMode=1;
    sky->fCurrentWeatherPct=1;
    rain.Update(.5f);
    assert(!old.refs && now.refs==1 && parent.count==1 && parent.removed[0]==&old);
    assert(current.active==40 && rain.fBirthRate==8 && now.flags==9);
    save.loading=true;
    rain.Update(.5f);
    assert(!now.refs && parent.count==2 && parent.removed[1]==&now);
    assert(loads==4 && loaded[2]==b.precipNIF.GetModelFilePath() && loaded[3]==a.precipNIF.GetModelFilePath());
    assert(!rain.fBirthRate && DAT_011ae5d0==12.0f);
}
'''


if __name__ == '__main__':
    run()
