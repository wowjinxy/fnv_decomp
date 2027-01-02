"""Run the Win32 model cache, terminal acquisition and release with controlled file IO."""

from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_terminal_geometry import LOADER, MENU, RELEASE, TERMINAL


def run():
    native = source('tools/x64/fnv_native_model_loader.cpp')
    model = source(LOADER)
    assert model.count('fnv_00447080::SetFaceGenModel(') == 1
    assert source('tools/x64/fnv_win32_model_request.inl').count('fnv_00447080::SetFaceGenModel(') == 2
    assert 'QueuedModel_SetFaceGenModel(' not in model and 'QueuedModel_SetForceLoad(' not in model
    terminal = source(TERMINAL)
    menu = source(MENU)
    cleanup = source(RELEASE)
    close = method(source('src/fallout/interface/menus/lovetestermenu.cpp'),
                   'void __cdecl LoveTesterMenu_Close()')
    # Stop after the actual two scene updates; tile counters and click
    # groups are independent of the scene and loader under test.
    close = close[:close.index('    DAT_011da2c8->counter5c')] + '}'
    getter = source('src/gamebryo2.2/corelibs/nimain/niadditionalgeometrydata.cpp')
    code = [SETUP, native[native.index('struct ModelLoader::Cache {'):
                          native.index('void ModelLoader::CancelAllFiles_00448420()')],
            method(model, 'Model::Model(const char*'), method(model, 'Model::~Model()'),
            method(source('src/fallout_shared/tes.cpp'), 'void ModelLoader::ReleaseFile('),
            method(model, 'void MLSetFlag_16(bool'), method(model, 'void SetFlag20(unsigned char'),
            model[model.index('namespace fnv_00447080 {'):model.index('namespace fnv_00447a40 {')],
            method(menu, 'float __fastcall GetRenderedMenuFieldB4('),
            cleanup[cleanup.index('const char FnvTerminal::Path[]'):cleanup.index('// @fnv 0x007ffe00')],
            method(cleanup, 'void FORenderedTerminal_ReleaseStaticGeometry()'),
            'void InitializeGeometry() {',
            terminal[terminal.index('    bool createdCur = false;'):terminal.index('    Resource* screenX = ')],
            '}', method(source('tools/x64/fnv_win32_splatter.inl'),
                        'void NiNode::NiNode_RemoveAllChildren()'),
            method(getter, 'ShadowSceneNode* NiAdditionalGeometryData::GetShadowSceneNodeForIndex('),
            close, TEST]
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
    struct {
        NiPointer<NiNode>* m_pBase;
        unsigned short m_usMaxSize, m_usSize, m_usESize, m_usGrowBy;
    } m_kChildren{};
    void NiNode_RemoveAllChildren();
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
class ShadowSceneNode : public NiNode {
public:
    int clears = 0;
    void RemoveAllLights() {
        assert(!m_kChildren.m_usSize && !m_kChildren.m_usESize);
        ++clears;
    }
};
ShadowSceneNode* DAT_011f91c8[4];
struct NiAdditionalGeometryData { static ShadowSceneNode* GetShadowSceneNodeForIndex(int); };
struct Tile {};
static Tile* activeTile;
static void* LoveTesterMenu_GetClassStatic() { return nullptr; }
static Tile* Tile_GetMenuByClass(void*) { return activeTile; }
class BSFadeNode : public NiNode { public: float fLastFade; };
class Model;
class QueuedModel {
public:
    unsigned char unused[0x30];
    struct { Model* m_pObject; } model;
    unsigned pad[2];
    unsigned char flags;
    float distance;
    QueuedModel(const char*, int, int, bool, bool);
    ~QueuedModel();
    void Run();
    void Finish();
};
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
static int step;
QueuedModel::QueuedModel(const char* path, int priority, int lod, bool prepare, bool increment)
    : model{nullptr}, flags(0x85), distance(17.5f) {
    assert(!strcmp(path, "missing") && priority == 0 && lod == 4 && prepare && !increment);
    assert(step++ == 0);
}
void QueuedModel::Run() {
    assert(step++ == 1 && flags == 0xb5 && distance == 17.5f);
}
void QueuedModel::Finish() { assert(step++ == 2); }
QueuedModel::~QueuedModel() { assert(step++ == 3); }

namespace fnv_00447080 {
void check_flags() {
    for (unsigned initial=0; initial<256; ++initial) {
        for (unsigned value : {0u, 1u, 2u, 255u}) {
            unsigned char bytes[0x44];
            memset(bytes, 0xa5, sizeof(bytes));
            bytes[0x3c] = static_cast<unsigned char>(initial);
            SetFaceGenModel(bytes, static_cast<unsigned char>(value));
            assert(bytes[0x3c] == (value ? (initial | 0x20) : (initial & ~0x20)));
            bytes[0x3c] = static_cast<unsigned char>(initial);
            SetForceLoad(bytes, value != 0);
            assert(bytes[0x3c] == (value ? (initial | 0x10) : (initial & ~0x10)));
            for (unsigned i=0; i<sizeof(bytes); ++i) assert(i==0x3c || bytes[i]==0xa5);
        }
    }
}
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
    fnv_00447080::check_flags();
    assert(!loader.LoadFile("missing", 4, true, false, true, false) && step == 4);
    NiPointer<Model> ref(nullptr);
    assert(loader.FindModel(a, ref) && ref.m_pObject == x && x->objectRefs == 1);
    assert(!loader.FindModel("Terminals/Test5.NIF", ref) && !ref.m_pObject && !x->objectRefs);
    assert(!loader.FindModel("Meshes\\Terminals\\Test5.NIF", ref));
    assert(loader.FindModel(b, ref) && y->objectRefs == 1 && ref.m_pObject == y);
    assert(loader.LoadFile(b, 0, true, false, false, true) == &second && !y->manualRefs);
    loader.ReleaseFile(b);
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
    // A debris release drops the last hold without evicting the cached
    // node. Two subsequent loads each own one hold through ReleaseFile.
    assert(loader.LoadFile(b, 0, true, false, false, false) == &second);
    loader.ReleaseModel(b, false, 1);
    assert(!y->manualRefs && second.refs == 1 && loader.FindModel(b, ref));
    ref = nullptr;
    assert(loader.LoadFile(b, 0, true, false, false, false) == &second);
    assert(loader.LoadFile(b, 0, true, false, false, false) == &second);
    loader.ReleaseFile(b);
    assert(y->manualRefs == 1 && second.refs == 1);
    loader.ReleaseFile(b);
    loader.ReleaseFile(b);
    assert(!second.refs && !loader.FindModel(b, ref));

    const char activate[] = "Meshes\\architecture\\Goodsprings\\NV_VitoMaticVigorTester_Activate.NIF";
    const char cabinet[] = "Meshes\\architecture\\Goodsprings\\NV_VitoMaticVigorTester_Cabinet.NIF";
    assert(loader.AddModel(activate, Make(first)) && loader.AddModel(cabinet, Make(second)));
    assert(loader.LoadFile(activate, 0, true, false, false, false) == &first);
    assert(loader.LoadFile(cabinet, 0, true, false, false, false) == &second);
    ShadowSceneNode world, menu;
    DAT_011f91c8[0] = &world;
    DAT_011f91c8[1] = &menu;
    NiPointer<NiNode> nodes[3];
    nodes[0] = &first;
    nodes[2] = &second;
    menu.m_kChildren = { nodes, 3, 3, 2, 7 };
    LoveTesterMenu_Close();
    assert(first.refs == 2 && second.refs == 2 && !menu.clears);
    Tile tile;
    activeTile = &tile;
    LoveTesterMenu_Close();
    assert(!loader.FindModel(activate, ref) && !loader.FindModel(cabinet, ref));
    assert(!first.refs && !second.refs && !world.clears && menu.clears == 1);
    assert(menu.m_kChildren.m_pBase == nodes && menu.m_kChildren.m_usMaxSize == 3);
    assert(menu.m_kChildren.m_usGrowBy == 7);
}
'''


if __name__ == '__main__':
    run()
