"""Check the PC pre-attachment scope with the Win32 traversal bodies."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_scene_state import AV


def run():
    av = source(AV)
    check('scene_pre_attach', '\n'.join((r'''
#include <cassert>
#include <cstddef>
#include <new>
#include <string>
static std::string events;
struct NiNode {};
struct NiPropertyState {
    int state[7];
    NiPropertyState() { events += 'C'; }
    void NiPropertyState_dtor() { events += 'D'; }
};
static_assert(sizeof(NiPropertyState) == 0x1c);
struct Memory {
    bool fail = false;
    void* Allocate(size_t n) {
        assert(n == 0x1c);
        events += 'A';
        return fail ? nullptr : ::operator new(n);
    }
    void Deallocate(void* p) { events += 'F'; ::operator delete(p); }
} g_memoryManager;
struct LockView {
    bool held = false;
    void Lock(void* arg) { assert(!arg && !held); held = true; events += 'L'; }
    void Unlock() { assert(held); held = false; events += 'U'; }
} g_scenePropertyLock;
struct NiAVObject {
    int padding[5];
    NiNode* m_pkParent;
    virtual void PreAttachUpdateProperties(NiNode*);
    virtual void UpdatePropertiesDownwardPass(NiPropertyState*) = 0;
    void UpdateProperties();
};
static_assert(offsetof(NiAVObject, m_pkParent) == 0x18);
static NiNode* expected;
static NiAVObject* current;
static void NiNode_UpdatePropertiesUpward(NiNode* parent, int flag, NiPropertyState*& state)
{
    assert(g_scenePropertyLock.held && !flag && !state && parent == expected);
    assert(current->m_pkParent == parent);
    events += 'P';
    state = new NiPropertyState;
}
struct Scene final : NiAVObject {
    void UpdatePropertiesDownwardPass(NiPropertyState* p) override {
        assert(g_scenePropertyLock.held && m_pkParent == expected);
        assert((p != nullptr) == !g_memoryManager.fail);
        events += 'V';
    }
};
''', method(av, 'void NiAVObject::UpdateProperties()'),
        method(av, 'void NiAVObject::PreAttachUpdateProperties('), r'''
__declspec(noinline) void runThroughSlot(NiAVObject* object, NiNode* node)
{
    current = object;
    expected = node;
    object->PreAttachUpdateProperties(node);
    assert(!object->m_pkParent && !g_scenePropertyLock.held);
}
int main()
{
    Scene scene;
    NiNode prior, next;
    scene.m_pkParent = &prior;
    runThroughSlot(&scene, &next);
    assert(events == "LPCVDFU");
    events.clear();
    runThroughSlot(&scene, nullptr);
    assert(events == "LACVDFU");
    events.clear();
    g_memoryManager.fail = true;
    runThroughSlot(&scene, nullptr);
    assert(events == "LAVU");
}
''')))


if __name__ == '__main__':
    run()
