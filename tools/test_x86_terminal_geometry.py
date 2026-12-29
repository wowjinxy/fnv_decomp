"""Run the Win32 model cache, terminal acquisition and release with controlled file IO."""

from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_terminal_geometry import LOADER, MENU, RELEASE, TERMINAL


def run():
    native = source('tools/x64/fnv_native_model_loader.cpp')
    model = source(LOADER)
    terminal = source(TERMINAL)
    menu = source(MENU)
    cleanup = source(RELEASE)
    code = [SETUP, native[native.index('struct ModelLoader::Cache {'):
                          native.index('void ModelLoader::CancelAllFiles_00448420()')],
            method(model, 'Model::Model(const char*'), method(model, 'Model::~Model()'),
            model[model.index('namespace fnv_00447080 {'):model.index('namespace fnv_00447a40 {')],
            method(menu, 'float __fastcall GetRenderedMenuFieldB4('),
            cleanup[cleanup.index('const char FnvTerminal::Path[]'):cleanup.index('// @fnv 0x007ffe00')],
            method(cleanup, 'void FORenderedTerminal_ReleaseStaticGeometry()'),
            'void InitializeGeometry() {',
            terminal[terminal.index('    bool createdCur = false;'):terminal.index('    Resource* screenX = ')],
            '}', TEST]
    check('terminal_geometry', '\n'.join(code))


SETUP = r'''
#include <cassert>
#include <mutex>
#include <memory>
#include <string>
#include <unordered_map>
#include "fnv_x64.h"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "fnv_win32_terminal_geometry.h"
static bool saving;
static int dead, warnings, marked;
void __cdecl BSSleep(unsigned long) { assert(false); }
int Warning(const char*, ...) { ++warnings; return 0; }
namespace FnvContact { bool SaveLoading() { return saving; } }
class NiNode {
public:
    int refs = 0;
    bool checkRelease = false;
    void IncRefCount() { ++refs; }
    void DecRefCount() {
        if (checkRelease) {
            assert(FnvTerminal::Geometry() == this);
            if (refs == 2) { assert(!dead); ++dead; }
            else assert(refs == 1 && dead == 1);
        }
        --refs;
    }
};
class BSFadeNode : public NiNode { public: float fLastFade; };
class FORenderedMenu;
struct Resource;
static void MarkLoaded(Resource* node) {
    assert(node == reinterpret_cast<Resource*>(FnvTerminal::Geometry()));
    ++marked;
}
#include "fnv_win32_loaded_models.inl"
void KFModel::DecRefCount() { assert(false); }
ModelLoader* g_modelLoader;
NiPointer<NiNode> g_011db63c(0);
static BSFadeNode* scene;
void Model::LoadModelFromStream(const char*, BSStream*, bool, bool) {
    pFilename = nullptr;
    manualRefs = objectRefs = 0;
    spObject3D = scene;
}
'''

TEST = r'''
// File IO and queue workers are boundaries, not simulated success.
namespace fnv_00447080 {
static int step;
using Pending = FUN_0043c6e0::FUN_0043c830;
FUN_0043c6e0::FUN_0043c830::FUN_0043c830(char* path, int priority, int lod, bool prepare, int increment)
    : model(nullptr) {
    assert(!strcmp(path, "missing") && priority == 0 && lod == 4 && prepare && !increment);
    assert(step++ == 0);
}
void FUN_00443ff0Class::QueuedModel_SetFaceGenModel(unsigned char face) { assert(step++ == 1 && face); }
void FUN_00447190_dummy::QueuedModel_SetForceLoad(unsigned char force) { assert(step++ == 2 && force); }
void FUN_0043ccf0_s::QueuedModel_Run() { assert(step++ == 3); }
void FUN_0043d180_s::QueuedModel_Finish() { assert(step++ == 4); }
FUN_0043c6e0::FUN_0043c830::~FUN_0043c830() { assert(step++ == 5); }
}

static Model* Make(BSFadeNode& node) {
    scene = &node;
    return new Model("fixture", nullptr, false, false);
}

int main()
{
    BSFadeNode first, second;
    ModelLoader loader;
    g_modelLoader = &loader;
    assert(GetRenderedMenuFieldB4(nullptr) == 1.0f);
    FORenderedTerminal_ReleaseStaticGeometry();
    auto* model = Make(first);
    first.fLastFade = 0.375f;
    assert(loader.AddModel("TERMINALS\\terminalinterface01.nif", model));
    assert(!loader.AddModel(FnvTerminal::Path, model));
    assert(!model->GetCombinedValue() && first.refs == 1);
    InitializeGeometry();
    InitializeGeometry();
    assert(warnings == 1 && marked == 1 && model->manualRefs == 1 && !model->objectRefs);
    assert(first.refs == 2 && GetRenderedMenuFieldB4(nullptr) == 0.375f);
    first.checkRelease = true;
    FORenderedTerminal_ReleaseStaticGeometry();
    FORenderedTerminal_ReleaseStaticGeometry();
    assert(!first.refs && !FnvTerminal::Geometry() && dead == 1);
    first.checkRelease = false;

    using Table = ModelLoader::Loaded;
    auto& table = Table::Get(loader);
    const char a[] = "Terminals\\Test5.NIF", b[] = "Terminals\\Test50.NIF";
    assert(Table::Bucket(a) == Table::Bucket(b));
    Model* x = Make(first), *y = Make(second);
    assert(loader.AddModel(a, x) && loader.AddModel(b, y) && !loader.AddModel(a, y));
    assert(!loader.LoadFile("missing", 4, true, false, true, false) && fnv_00447080::step == 6);
    NiPointer<Model> ref(nullptr);
    assert(loader.FindModel(a, ref) && ref.m_pObject == x && x->objectRefs == 1);
    assert(!loader.FindModel("Terminals/Test5.NIF", ref) && !ref.m_pObject && !x->objectRefs);
    assert(!loader.FindModel("Meshes\\Terminals\\Test5.NIF", ref));
    assert(loader.FindModel(b, ref) && y->objectRefs == 1 && ref.m_pObject == y);
    assert(loader.LoadFile(b, 0, true, false, false, true) == &second && !y->manualRefs);
    loader.ReleaseModel(b, true, 1);
    assert(!y->manualRefs && y->objectRefs == 1 && second.refs == 1);
    ref = nullptr;
    x->manualRefs = 3;
    loader.ReleaseModel(a, false, 0x10002);
    assert(x->manualRefs == 1);
    saving = true;
    loader.ReleaseModel(a, true, 1);
    assert(!x->manualRefs && table.deferred && first.refs == 1);
    saving = false;
    loader.ReleaseModel(a, true, 1);
    assert(!first.refs && !loader.FindModel(a, ref) && loader.FindModel(b, ref));
    ref = nullptr;
    loader.ReleaseModel(b, true, 1);
    assert(!second.refs && !loader.FindModel(b, ref));
}
'''


if __name__ == '__main__':
    run()
