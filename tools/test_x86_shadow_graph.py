"""Win32 graph detachment: borrowed reciprocal entries, order and array moves."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_shadow_graph import DECL, HINGE, MOVE, SHADER


def run():
    shader, hinge = source(SHADER), source(HINGE)
    assert f'{MOVE}(this, 0,' in hinge and 'FUN_00b5aea0_self' not in hinge
    arrays = shader[shader.index(DECL):shader.index('struct FUN_00b5aea0_self')]
    graph = shader[shader.index('namespace fnv_00b5ddf0 {'):shader.index('}  // namespace fnv_00b5ddf0')] + '}'
    check('shadow_graph', SETUP + method(shader, 'void __fastcall ' + MOVE + '(void* self,') +
          '\n' + arrays + graph + TEST)


SETUP = r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include <string>
static std::string events;
struct TestLock {
    char id;
    void Unlock() { events += char(id + 32); }
};
struct QueueLock : TestLock { void Lock(void*) { events += id; } };
QueueLock g_shadowLightQueueLock{{'L'}}, g_shadowObjectQueueLock{{'O'}};
struct Queue {
    char id;
    void RemoveAll() { events += id; }
};
struct ShadowSceneNode {
    void* pBSPortalGraph;
    bool bAllowLightRemoveQueues;
    Queue lLightQueueAdd{'1'}, lLightQueueRemove{'2'}, lLightQueueUpdate{'3'},
        lObjectQueueUpdate{'4'}, lObjectQueueUpdateActiveOnly{'5'};
    void RemoveAllLights() {
        assert(bAllowLightRemoveQueues && pBSPortalGraph);
        events += 'X';
    }
};
'''

TEST = r'''
using namespace fnv_00b5ddf0;
static unsigned fresh[8], allocs, frees;
void* FUN_00b5ade0_arr::vfn_00() { abort(); }
void* FUN_00b5ade0_arr::Alloc(unsigned n) {
    assert(n == 8 && !allocs++);
    return fresh;
}
void FUN_00b5ade0_arr::Free(void* p) {
    assert(p && p == data);
    ++frees;
}
int main()
{
    unsigned slots[]{1,2,3,4,5};
    BSSimpleArray_ShadowSceneLight_1024_MoveItems(nullptr, 0, slots+1, slots, 4);
    assert(slots[0]==1 && slots[1]==1 && slots[2]==2 && slots[3]==3 && slots[4]==4);
    BSSimpleArray_ShadowSceneLight_1024_MoveItems(nullptr, 0, slots, slots+1, 4);
    BSSimpleArray_ShadowSceneLight_1024_MoveItems(nullptr, 0, slots, slots, 4);
    assert(slots[0]==1 && slots[1]==2 && slots[2]==3 && slots[3]==4 && slots[4]==4);
    LocalGeometry room{};
    LocalLight portal{};
    LocalLightData view{};
    LocalObject shared{}, other{};
    LocalLink<LocalGeometry> last{nullptr,nullptr,&room}, skip{&last,nullptr,nullptr};
    LocalLink<LocalLight> link{nullptr,nullptr,&portal};
    LocalContext old{};
    old.geometries=&skip;
    room.lights=&link;
    portal.data=&view;
    unsigned objects[]{unsigned(&shared),unsigned(&other)};
    unsigned lights[]{unsigned(&shared)};
    room.objects.data=objects; room.objects.capacity=room.objects.count=2;
    view.objects.data=lights; view.objects.capacity=view.objects.count=1;

    unsigned rooms[]{5,unsigned(&room),7,unsigned(&room)};
    unsigned portals[16]{10,unsigned(&portal),12,13};
    shared.geometryLinks.data=rooms;
    shared.geometryLinks.count=shared.geometryLinks.capacity=4;
    shared.lightLinks.data=portals;
    shared.lightLinks.count=4; shared.lightLinks.capacity=16;
    unsigned missing[]{1};
    other.geometryLinks.data=missing;
    other.geometryLinks.count=other.geometryLinks.capacity=1;
    ShadowSceneNode scene{&old,true};
    SetPortalGraph(&scene,0,&old);
    assert(events.empty() && !frees && !allocs);
    SetPortalGraph(&scene,0,nullptr);
    assert(events=="LO12345loX" && scene.pBSPortalGraph==nullptr);
    assert(frees==3 && allocs==1 && shared.geometryLinks.count==3);
    assert(rooms[0]==5 && rooms[1]==7 && rooms[2]==unsigned(&room));
    assert(shared.lightLinks.data==fresh && shared.lightLinks.capacity==8 && shared.lightLinks.count==3);
    assert(fresh[0]==10 && fresh[1]==12 && fresh[2]==13);
    assert(!room.objects.data && !room.objects.count && !room.objects.capacity);
    assert(!view.objects.data && !view.objects.count && !view.objects.capacity);
    assert(other.geometryLinks.count==1 && other.geometryLinks.data==missing);
    SetPortalGraph(&scene,0,nullptr);
    assert(frees==3 && events=="LO12345loX");
}
'''


if __name__ == '__main__':
    run()
