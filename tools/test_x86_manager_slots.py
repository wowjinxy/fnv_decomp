"""Win32 startup ownership: lazy creation and non-creating cache lookup."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_manager_slots import FACE


def run():
    face = source(FACE)
    code = r'''
#include <cassert>
struct BSFaceGenModelMap {} cache;
static int created, destroyed, contexts;
enum MEM_CONTEXT {};
struct AutoMemContext {
    AutoMemContext(MEM_CONTEXT id, bool enter, const char*, int line) {
        assert(id==0x37 && enter && line==0x316);
        ++contexts;
    }
    ~AutoMemContext() { --contexts; }
};
class BSFaceGenManager {
public:
    BSFaceGenManager();
    ~BSFaceGenManager();
    BSFaceGenModelMap* m_pModelCache;
    static BSFaceGenManager* GetFaceGenManager();
    static BSFaceGenModelMap* GetModelMap();
};
'''
    slot = 'BSFaceGenManager* DAT_011d59e8 = nullptr;'
    assert face.count(slot) == 1
    code += slot + r'''
BSFaceGenManager::BSFaceGenManager() : m_pModelCache(&cache) {
    assert(contexts==1 && !DAT_011d59e8);
    ++created;
}
BSFaceGenManager::~BSFaceGenManager() {
    assert(!contexts && DAT_011d59e8==this);
    ++destroyed;
}
'''
    for signature in ('void BSFaceGenManager_InitializeSystem()\n',
                      'void __cdecl BSFaceGenManager_DestroySystem()\n',
                      'BSFaceGenManager* BSFaceGenManager::GetFaceGenManager()\n',
                      'BSFaceGenModelMap* BSFaceGenManager::GetModelMap()\n'):
        code += method(face, signature) + '\n'
    check('manager_slots', code + r'''
int main() {
    BSFaceGenManager_DestroySystem();
    for (int i=1; i<=2; ++i) {
        assert(!BSFaceGenManager::GetModelMap() && !DAT_011d59e8);
        auto* p=BSFaceGenManager::GetFaceGenManager();
        assert(p && BSFaceGenManager::GetModelMap()==&cache);
        BSFaceGenManager_InitializeSystem();
        assert(BSFaceGenManager::GetFaceGenManager()==p && created==i && !contexts);
        BSFaceGenManager_DestroySystem();
        BSFaceGenManager_DestroySystem();
        assert(!DAT_011d59e8 && destroyed==i);
    }
}
''')


if __name__ == '__main__':
    run()
