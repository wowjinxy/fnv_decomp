"""Win32 pass merge and two-list alpha sorting with observed renderer boundaries."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_render_merge import BATCH, ACCUM


def run():
    batch, accum = source(BATCH), source(ACCUM)
    check('render_merge', '\n'.join([r'''
#include <cassert>
#include <initializer_list>
#include "fnv_win32_render_merge.h"

struct NiPoint3 {
    float x,y,z;
    float Dot(const NiPoint3& p) const { return x*p.x + y*p.y + z*p.z; }
};
struct NiBound { NiPoint3 m_kCenter; float m_fRadius; };
const NiBound DAT_011f4288{};
static bool DAT_011ffe35, DAT_011f94a6;
static const NiCamera* DAT_011ffe38;
static unsigned ends, invalidated, resets;
struct Lighting30Shader { static void InvalidateShaderConstants() { ++invalidated; } };
void BSBatchRenderer_EndPass() { ++ends; }
struct BSBatchRenderer__PassList {
    void *pHead, *pTail;
    void ResetPassList() { ++resets; }
    void SortList(int(__cdecl*)(const void*,const void*));
};
struct BSBatchRenderer__GeometryGroup {
    BSBatchRenderer* m_pGroupRenderer;
    BSBatchRenderer__PassList PassTextureSlotCollection;
    unsigned clears;
    void ClearPassTextureSlots() { ++clears; }
};
struct Entry { unsigned id; int bucket; bool first; };
struct Event { BSBatchRenderer* owner; unsigned id; bool skip,alpha; };
static Event logEntries[32];
static int pos;
class BSBatchRenderer {
public:
    BSBatchRenderer__GeometryGroup *pAlphaGroupA[2], *pGeometryGroupsA[13];
    unsigned uiCurrentFirstPass,uiCurrentLastPass;
    Entry entries[16];
    int cursor;
    bool FindPassBucket(unsigned& key, int& bucket, bool& first) {
        const auto& entry = entries[cursor++];
        if (!entry.id) return false;
        assert(uiCurrentFirstPass <= entry.id && uiCurrentLastPass >= entry.id);
        key=entry.id; bucket=entry.bucket; first=entry.first;
        return true;
    }
};
bool __fastcall BSBatchRenderer_RenderNextRenderPass(BSBatchRenderer* b,int,unsigned& p,int& i,bool& f,int alpha) {
    logEntries[pos++] = {b,p,false,alpha != 0};
    return b->FindPassBucket(p,i,f);
}
bool __fastcall fnv_00b9a3c0::BSBatchRenderer_SkipNextRenderPass(BSBatchRenderer* b,int,unsigned& p,int& i,bool& f,bool flag) {
    assert(!flag);
    logEntries[pos++] = {b,p,true,false};
    return b->FindPassBucket(p,i,f);
}
struct BSShaderAccumulator {
    BSBatchRenderer *pBatchRenderer[2];
    unsigned uiBatchRendererCount, puicurrentPassA[2];
    int picurrentBucketA[2];
    bool pbcurrentFirstPassA[2], pbcurrentActiveA[2];
    bool bWaterReflection, bWaterRefraction, m_bSortByClosestPoint;
    const NiCamera* m_pkCamera;
    void RenderBatches(unsigned,unsigned,bool,int);
    void SortAlphaPasses();
};
''',
        batch[batch.index('struct SortCamera\n'):batch.index('// @fnv 0x00b98b20')],
        batch[batch.index('struct Node\n'):batch.index('// Bottom-up merge sort')],
        method(batch, 'int __cdecl CompareSortPassesByDepth(const void* apA,'),
        method(batch, 'void BSBatchRenderer__PassList::SortList('),
        method(batch, 'void __fastcall BSBatchRenderer_SortAlphaPasses('),
        method(accum, 'void BSShaderAccumulator::SortAlphaPasses('),
        method(accum, 'void BSShaderAccumulator::RenderBatches('),
        r'''
int main() {
    BSBatchRenderer left{}, right{}, g0{}, g1{};
    BSShaderAccumulator a{};
    a.uiBatchRendererCount=2;
    a.pBatchRenderer[0]=&left; a.pBatchRenderer[1]=&right;
    BSBatchRenderer__GeometryGroup groups[2]{};
    left.pGeometryGroupsA[9]=&groups[0]; right.pGeometryGroupsA[9]=&groups[1];
    groups[0].m_pGroupRenderer=&g0; groups[1].m_pGroupRenderer=&g1;
    g0.entries[0]={2,1,false}; g0.entries[1]={5,0,false}; g0.entries[2]={6,2,true};
    g1.entries[0]={2,0,false}; g1.entries[1]={5,0,true}; g1.entries[2]={6,2,false};
    DAT_011f94a6=true;
    a.RenderBatches(2,6,true,9);
    assert(pos==6 && ends==1 && invalidated==1 && !left.cursor && !right.cursor);
    BSBatchRenderer* expected[]{&g1,&g0,&g1,&g0,&g0,&g1};
    for(int i=0;i<6;++i) assert(logEntries[i].owner==expected[i] && logEntries[i].alpha && !logEntries[i].skip);
    assert(groups[0].clears==1 && groups[1].clears==1);
    DAT_011f94a6=false;
    a.pBatchRenderer[0]=nullptr;
    int n=0;
    for (unsigned start : {0x1c4u,0x231u,0x284u})
        for (unsigned key : {start-1,start,start+3,start+4}) right.entries[n++]={key,0,false};
    for (int pass=0;pass<3;++pass) {
        pos=right.cursor=0;
        a.bWaterReflection=pass==1;
        a.bWaterRefraction=pass==2;
        a.RenderBatches(1,0x2f1,false,-1);
        assert(pos==12 && ends==pass+2 && invalidated==1);
        for (int i=0;i<pos;++i) {
            assert(logEntries[i].owner==&right && logEntries[i].id==right.entries[i].id);
            assert(logEntries[i].skip == (pass!=0 && (i%4==1 || i%4==2)));
        }
    }

    SortCamera camera{};
    camera.m10=1; camera.m01=-10;
    a.m_pkCamera=reinterpret_cast<const NiCamera*>(&camera);
    a.pBatchRenderer[0]=&left;
    BSBatchRenderer__GeometryGroup alpha[4]{};
    left.pAlphaGroupA[0]=alpha; left.pAlphaGroupA[1]=alpha+1;
    right.pAlphaGroupA[0]=alpha+2; right.pAlphaGroupA[1]=alpha+3;
    NiBound bounds[3]{{{0,3,0},0},{{0,5,0},3},{{0,3,0},0}};
    SortGeom geom[3]{};
    SortPass items[3]{};
    Node nodes[4][3]{};
    for(int j=0;j<3;++j) {
        geom[j].pWorldBound=bounds+j;
        items[j].pGeom=geom+j;
    }
    for(int i=0;i<4;++i) {
        auto& list=alpha[i].PassTextureSlotCollection;
        auto row=nodes[i];
        for(int j=0;j<3;++j) row[j]={j<2?row+j+1:nullptr,j?row+j-1:nullptr,items+j};
        list.pHead=row; list.pTail=row+2;
    }
    for(bool closest : {false,true}) {
        a.m_bSortByClosestPoint=closest;
        a.SortAlphaPasses();
        for(int i=0;i<4;++i) {
            auto& list=alpha[i].PassTextureSlotCollection;
            auto row=nodes[i];
            Node *first=row+(closest?0:1), *second=row+(closest?2:0), *last=row+(closest?1:2);
            assert(list.pHead==first && list.pTail==last);
            assert(!first->m_pkPrev && first->m_pkNext==second && second->m_pkPrev==first);
            assert(second->m_pkNext==last && last->m_pkPrev==second && !last->m_pkNext);
        }
    }
    assert(resets==8);
}
''']))


if __name__ == '__main__':
    run()
