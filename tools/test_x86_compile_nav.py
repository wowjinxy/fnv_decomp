"""Check Win32 CompileFiles navigation-map gates and repeated lookup."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    tes = source('src/fallout_shared/tes.cpp')
    handler = source('src/fallout_shared/tesdatahandler.cpp')
    start = handler.index('    if (g_TES->GetNavMeshInfoMap())')
    end = handler.index('->InitItem();', start) + len('->InitItem();')
    assert handler.count('::ProgramFlow("Unable to find masterfile:') == 2
    assert handler.count('::ProgramFlow("Too many selected files to compile!")') == 2
    check('compile_nav', '\n'.join([r'''
#include <cassert>
static int constructed, initialized;
struct TESDataHandler {
    bool bSaveLoad;
    bool GetSaveLoad();
} handler, *g_dataHandler;
struct NavMeshInfoMap {
    NavMeshInfoMap() { ++constructed; }
    virtual void InitItem() { ++initialized; }
};
struct TES {
    NavMeshInfoMap* pNavMeshInfoMap;
    NavMeshInfoMap* GetNavMeshInfoMap();
} world, *g_TES = &world;
''', method(tes, 'bool TESDataHandler::GetSaveLoad('),
        method(tes, 'NavMeshInfoMap* TES::GetNavMeshInfoMap('),
        'void runLookup() {', handler[start:end], '}', r'''
int main() {
    runLookup();
    assert(!constructed && !initialized && !world.pNavMeshInfoMap);
    g_dataHandler = &handler;
    handler.bSaveLoad = true;
    runLookup();
    assert(!constructed && !initialized && !world.pNavMeshInfoMap);
    handler.bSaveLoad = false;
    runLookup();
    auto* cached = world.pNavMeshInfoMap;
    assert(cached && constructed == 1 && initialized == 1);
    handler.bSaveLoad = true;
    runLookup();
    g_dataHandler = nullptr;
    runLookup();
    assert(constructed == 1 && initialized == 3 && cached == world.GetNavMeshInfoMap());
    delete cached;
}
''']))


if __name__ == '__main__':
    run()
