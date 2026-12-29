"""Win32 startup: exercise the production init, reload, model and water routines."""
from build_x64 import ROOT
from test_x86_actor_stop import source, method
from test_x86_pair_map import check


def run():
    def extract(path, start):
        s = (ROOT / 'tools/x64' / path).read_text()
        return s[s.index(start):]

    def unit(path, start):
        return method(source('src/' + path), start)

    code = r'''
#include <cassert>
#include <cmath>
#include <cfloat>
#include <cfenv>
#include <string>
std::string events;
struct NiPoint3 {
    float x, y, z;
    NiPoint3(float x, float y, float z): x(x), y(y), z(z) {}
};
struct TESObjectCELL {
    struct Node { void* m_item; Node* m_pkNext; } references{};
    unsigned cCellState{};
    bool wet = false;
    float water = 0;
    int x = -7, y = 5;
    bool HasWater() { return wet; }
    float GetWaterHeight() { assert(wet); return water; }
    int GetCellGridX(){return x;}
    int GetCellGridY(){return y;}
};
struct GridCell { TESObjectCELL* pCell; };
struct Grid {
    GridCell cells[4]{};
    unsigned visited = 0;
    int cx, cy;
    void DetachAllCells() { events += 'D'; }
    void SetGridPosition(int x,int y) {cx=x; cy=y; events+='P';}
    GridCell* Get(unsigned x, unsigned y) { ++visited; return cells + 2*x + y; }
    bool IsOutdoorCell(unsigned x, unsigned y) {
        auto* c = Get(x,y)->pCell;
        return c && c->cCellState == 6;
    }
} grid;
struct Setting { int value=2; int* Int(){return &value;} } g_011c63cc;
struct TESObjectREFR {
    NiPoint3 position{12,13,14};
    const NiPoint3* GetPos() const {events+='V';return &position;}
} player, *_g_thePlayer=&player;
struct Terrain {
    void UnloadAll_006fce00(){events+='U';}
    void Update_006fca90(const NiPoint3& v,int mask) {
        assert(&v==&player.position && mask==15); events+='T';
    }
} terrain;
struct TESWorldSpace {
    TESObjectCELL* cells[4]{};
    int loads=0, firstX, firstY;
    Terrain* GetWorldTerrainManager(){events+='t';return &terrain;}
    TESObjectCELL* LoadExteriorCell(int x, int y) {
        if (!loads) {firstX=x;firstY=y;}
        ++loads; return cells[loads-1];
    }
} map;
struct Handler {
    bool saving=false;
    int misses=0;
    bool GetSaveLoad() {return saving;}
    TESWorldSpace* m_item=&map;
    Handler* GetTESWorldSpaceList(){return this;}
    TESObjectCELL* GetCellAtGridPosition(int,int,TESWorldSpace* w,bool create) {
        assert(w==&map && create); ++misses; return nullptr;
    }
    void CloseAllTES(){events+='C';}
} data, *g_dataHandler=&data;
struct Save {bool loading=false; bool GetLoading(){return loading;}} save, *g_TESSaveLoadGame=&save;
struct TESWaterListener {
    bool enabled=true;
    float* levels;
    float maximum;
    unsigned dimension=2;
    int originX=91, originY=92;
    void SetWaterHeight(float,int,int);
    static TESWaterListener* GetExteriorListener();
    static void RefreshExteriorWaterHeights();
};
float storage[6] = {77,0,0,0,0,88};
TESWaterListener* exterior;
struct IO {void LoadQueuedPriority(int n){assert(n==4);events+='Q';}} io,*DAT_01202d98=&io;
struct Processes {
    void PlaceActorsinBedsOrChairs(){events+='B';}
    void UpdateHighProcess(){events+='H';}
} g_processLists;
struct NiUpdateData {NiUpdateData(float t,bool a,bool b){assert(!t&&!a&&!b);}};
struct NiAVObject { void Update(NiUpdateData&){events+='N';}} root;
struct TES {
    bool interior=false, traveling=false;
    Grid* pGridCellA=&grid;
    TESWorldSpace* pWorldSpace=nullptr;
    NiAVObject* pObjLandRoot=&root;
    int iCurrentGridX=2,iCurrentGridY=3,iCurrentQueuedX=0,iCurrentQueuedY=0;
    unsigned iPlaceableWaterCount=0;
    bool GetInteriorCell(){return interior;}
    TESWorldSpace* GetParentWorldSpace(){return pWorldSpace;}
    GridCell* GetGridCell_00457050(int x,int y){return grid.Get(x,y);}
    void FreeExteriorBuffer(bool b, void* w){assert(!b&&!w);events+='E';}
    void SetTESActive(bool active){assert(!active);events+='A';}
    void GridArrayLoad(){events+='G';}
    void GetLandHeightAt(const NiPoint3& p,float& z){assert(p.z==2);z=42;events+='L';}
    bool IsTraveling(){return traveling;}
    void ProcessItemNodes(){events+='I';}
    void RunScripts(){events+='S'; ReloadGridCells(nullptr,false);}
    void InitModelsToLoad(int);
    void ReloadGridCells(const NiPoint3*,bool);
    void TES_InitGridCells(const NiPoint3*,bool);
    void RefreshWorldState(bool a,TESWorldSpace* w,bool b){assert(a&&w==&map&&!b);events+='M';}
} world,*g_TES=&world;
namespace FnvStartup {
void SetWorldSpace(TES* w,TESWorldSpace* value){assert(w==&world);w->pWorldSpace=value;events+='W';}
void FadeGridToBlack(float v){assert(v==3);events+='F';}
}
namespace FnvGame {
struct Speed {float v=3; float* Setting_Float_00403e20(){return &v;}} Float16;
}
void GridCellArray_SetRecreateCanopyShadowMaskTexture(unsigned n){assert(n==1);events+='K';}
void BSShaderManager_SetProjectedShadowMaskTexture(void* p){assert(!p);events+='Z';}
void TallGrassShaderProperty_SetUseBackgroundLoading(int b){events+=b?'1':'0';}
namespace TerrainLOD {
void TESTerrainLODManager_UpdateGrass(NiPoint3 p, NiPoint3 d, float scale) {
    assert(p.z==42 && !d.x && d.y==1 && !d.z && scale==1); events+='R';
}
}
'''
    code += '\n'.join([
        method(extract('fnv_asm_helpers.h', 'inline int fnv_FloatToInt('), 'inline int fnv_FloatToInt('),
        unit('fallout_shared/tesland_od_variant.cpp', 'int __cdecl FloatToInt(float fValue)'),
        unit('staging/blk_004a0000_od.cpp', 'float NI2HK_004a3e90('),
        unit('fallout_shared/havok/teswaterlistener.cpp', 'void TESWaterListener::SetWaterHeight('),
        method(extract('fnv_native_world_factory.inl', 'TESWaterListener* TESWaterListener::GetExteriorListener()'),
               'TESWaterListener* TESWaterListener::GetExteriorListener()'),
        extract('fnv_win32_exterior_water.inl', '// @fnv 0x0062f460'),
        extract('fnv_win32_start_models.inl', '// @fnv 0x00457be0'),
        'static bool gridReloading;',
        extract('fnv_win32_grid_reload.inl', '// @fnv 0x004512c0'),
        extract('fnv_win32_start_grid.inl', '// @fnv 0x004515a0'),
    ])
    code += r'''
int main() {
    NiPoint3 position(4095.75f,-4096.75f,2.f);
    g_dataHandler=nullptr;
    world.TES_InitGridCells(&position,true);
    g_dataHandler=&data;
    data.saving=true;
    world.TES_InitGridCells(&position,true);
    data.saving=false; world.interior=true;
    world.TES_InitGridCells(&position,true);
    assert(events.empty() && !exterior);
    world.interior=false;
    auto& water = *TESWaterListener::GetExteriorListener();
    assert(&water == TESWaterListener::GetExteriorListener());
    water.levels=storage+1;
    TESObjectCELL attached, loaded, wet;
    attached.cCellState=6;
    loaded.cCellState=3;
    loaded.references.m_item=&loaded;
    wet.wet=true; wet.water=16;
    TESObjectCELL::Node tail{&wet,nullptr};
    wet.references.m_pkNext=&tail;
    map.cells[0]=&loaded; map.cells[1]=&wet;
    grid.cells[0].pCell=&attached;
    grid.cells[1].pCell=&wet;
    grid.cells[2].pCell=&loaded;
    world.TES_InitGridCells(&position,true);
    assert(events=="WDKZtUVtTPEAMGQL0R1FIBHSNAC" && !gridReloading);
    assert(grid.cx==1 && grid.cy==-2 && world.iCurrentQueuedX==1 && world.iCurrentQueuedY==-2);
    assert(grid.visited==9 && map.loads==3 && data.misses==1);
    assert(map.firstX==0 && map.firstY==-2);
    assert(water.enabled && water.maximum==16 && water.originX==-7 && water.originY==5);
    assert(storage[0]==77 && storage[5]==88);
    for(int i=1;i<=4;++i) assert(storage[i]==NI2HK_004a3e90(i==3?16.f:-FLT_MAX));
    grid.cells[0].pCell=nullptr;
    wet.wet=false; world.iPlaceableWaterCount=1;
    events.clear();
    world.TES_InitGridCells(nullptr,false);
    assert(events=="PGSNAC" && map.loads==3 && grid.cx==1 && grid.cy==-2 && grid.visited==18);
    assert(water.enabled && water.maximum==-FLT_MAX && water.originX==-7 && water.originY==5);
    world.iPlaceableWaterCount=0;
    TESWaterListener::RefreshExteriorWaterHeights();
    assert(!water.enabled);
    wet.wet=true; wet.water=-90.f;
    TESWaterListener::RefreshExteriorWaterHeights();
    assert(!water.enabled && water.maximum==-90.f);
    map.loads=0; map.cells[1]=nullptr;
    world.traveling=true; events.clear();
    world.TES_InitGridCells(&position,true);
    assert(events=="DKZtUVtTPEAGQL0R1IBHSNAC");
    data.saving=true; save.loading=true;
    events.clear();
    assert(!fesetround(FE_DOWNWARD));
    world.TES_InitGridCells(&position,false);
    assert(events=="PGSNAC" && grid.cx==0 && grid.cy==-2);
    assert(!fesetround(FE_TONEAREST));
    delete exterior;
}
'''
    check('start_grid', code)


if __name__ == '__main__':
    run()
