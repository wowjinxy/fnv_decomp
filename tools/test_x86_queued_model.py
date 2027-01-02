"""Win32 queued models: production queue, cache and dependencies with controlled IO."""

from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_terminal_geometry import LOADER


def run():
    model = source(LOADER)
    native = source('tools/x64/fnv_native_model_loader.cpp')
    files = source('tools/x64/fnv_native_queued_files.cpp')
    updates = source('src/gamebryo2.2/corelibs/nimain/nitmapbase.inl')
    code = [
        SETUP,
        source('include/QueuedFile.h').replace('#include "NiAVObject.h"', ''),
        source('include/QueuedFileEntry.h').replace('#include "QueuedFile.h"', ''),
        source('include/QueuedModel.h').replace('#include "QueuedFileEntry.h"', ''),
        BOUNDARIES,
        files[files.index('namespace {\nstd::atomic<unsigned> serial'):files.index('// Publish a new file')],
        files[files.index('void QueuedFile::OnChildCompletion()'):],
        native[native.index('struct ModelLoader::Cache {'):native.index('void ModelLoader::CancelAllFiles_00448420()')],
        method(model, 'Model::Model(const char*'), method(model, 'Model::~Model()'),
        method(model, 'void MLSetFlag_16(bool'), method(model, 'void SetFlag20(unsigned char'),
        method(model, 'void QueuedModel::GenerateKey()'),
        model[model.index('namespace fnv_00447080 {'):model.index('namespace fnv_00447a40 {')],
        updates[updates.index('NiUpdateData::NiUpdateData(float time, bool'):updates.index('// @fnv 0x004b9ba0')],
        TEST,
    ]
    check('queued_model', '\n'.join(code), ['include/BSTask.h', 'include/IOTask.h',
                                           'include/BSFileEntry.h', 'include/NiUpdateData.h'])


SETUP = r'''
#include <algorithm>
#include <atomic>
#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>
#include "fnv_x64.h"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "NiPointer.h"
#include "NiUpdateData.h"
#include "IO_TASK_PRIORITY.h"
#include "BSFileEntry.h"
enum MEM_CONTEXT { QueueContext = 9 };
namespace FnvMemory { int Context() { return 9; } }
struct AutoMemContext {
    AutoMemContext(int context, bool enter, const char* name, int line) {
        assert(context == 9 && enter && strstr(name, "ModelLoader.cpp"));
        assert(line == 0x3b8 || line == 997);
    }
};
'''

BOUNDARIES = r'''
IOTask::IOTask(IO_TASK_PRIORITY priority) { ChangePriority(priority); }
struct Manager {
    NiPointer<QueuedFile> pending;
    unsigned calls = 0;
    void Post(IOTask*) { assert(false); }
    void Cancel(QueuedFile*, QueuedFile*) { assert(false); }
    void AddTask(QueuedFile* task) {
        assert(task->eState == BS_TASK_STATE_PENDING && !pending.m_pObject);
        assert(task->GetAllChildrenFinished());
        task->SetState(BS_TASK_STATE_QUEUED);
        pending = task;
        ++calls;
    }
} io;
Manager* DAT_01202d98 = &io;
class BSFile {} input;
struct NiFile { enum { READ_ONLY }; };
static bool found, decoded, prepared, faceGen;
static unsigned opens, reads, warnings, made, updates, bounds;
namespace FnvStartup {
constexpr unsigned BsaDataOffsetMask = 0x7fffffff;
std::string ModelKey(const char* name) { return name; }
bool CopyArchiveEntry(const char* path, unsigned type, BSFileEntry& entry, unsigned char& index) {
    assert(type == 1);
    if (!strstr(path, "packed")) return false;
    entry.iOffset = 38;
    index = 6;
    return true;
}
BSFile* OpenQueuedArchiveFile(int, BSFileEntry*, unsigned) { assert(false); return nullptr; }
BSFile* OpenGameFile(const char* name, int mode, unsigned, int flags) {
    assert(strstr(name, "Data\\Meshes\\") == name && mode == NiFile::READ_ONLY && flags == 1);
    ++opens;
    return found ? &input : nullptr;
}
}
class NiStream {
public:
    bool BSStream_Load(const char* name, BSFile* file) { assert(name && file == &input); ++reads; return decoded; }
};
class BSStream : public NiStream {};

class BSFadeNode;
class NiAVObject {
public:
    int refs = 0;
    void Update(NiUpdateData& u) { assert(!u.fTime && !u.pad1 && !u.pad2); ++updates; }
    void IncRefCount() { ++refs; }
    void DecRefCount() { assert(refs > 0); --refs; }
};
class NiNode : public NiAVObject {
public:
    BSFadeNode* fade = nullptr;
    BSFadeNode* IsFadeNode() { return fade; }
};
class BSFadeNode : public NiNode {
public:
    char reserved[0xc4 - sizeof(NiNode)];
    int eMultType = -1;
    float radius = 3, start = 0, end = 0;
    float GetRadius() { return radius; }
    void SetRange(float a, float b) { start = a; end = b; }
};
namespace FnvScene { BSFadeNode* WorldBound(BSFadeNode* f) { return f; } }
namespace fnv_0043d180 {
struct Obj43;
struct Bound { float x, y, z; };
Bound TESObjectREFR_GetBoundMax(Obj43*) { ++bounds; return {16, 32, 8}; }
}
struct Setting {
    float f;
    float* Float() { return &f; }
    unsigned GetUInt() { return unsigned(f); }
} g_011c3be4{3}, g_011c3bb8{0.5f}, g_011c63cc{5};
class FileEntryList {
public:
    unsigned char cTextureCount = 0;
    BSFileEntry** pTextureOffsetArray = nullptr;
};
class TESModelTextureSwap;
class TESModel {
public:
    const char* path;
    TESModelTextureSwap* swap = nullptr;
    unsigned reserved = 0;
    FileEntryList TextureList;
    unsigned tail = 0;
    const char* GetModelFilePath() { return path; }
    TESModelTextureSwap* GetAsModelMaterialSwap() { return swap; }
};
struct Slot { unsigned textureID; };
struct Item { Slot* m_item; Item* m_pkNext; };
class TESModelTextureSwap : public TESModel {
public:
    Item textureList;
};
int Warning(const char*, ...) { ++warnings; return 0; }
namespace FnvContact { bool SaveLoading() { return false; } }
void __cdecl BSSleep(unsigned long) { assert(false); }
#include "fnv_win32_loaded_models.inl"
void KFModel::DecRefCount() { assert(false); }
ModelLoader* g_modelLoader;
static NiNode* scene;
static BSFileEntry fileA, fileB;
static int enqueued;
static NiPointer<QueuedFile> texture;
void ModelLoader::QueueTextureFile(BSFileEntry* file, int priority, QueuedFile* parent) {
    assert(parent && priority == 2);
    assert((file == &fileA && enqueued == 0) || (file == &fileB && enqueued == 1));
    if (!enqueued) {
        texture = new QueuedFile(priority);
        texture->SetParent(parent);
    }
    ++enqueued;
}
struct BGSTextureSet {
    void QueueTextureSet(int priority, QueuedFile* parent, bool flag) {
        assert(enqueued == 2 && priority == 2 && parent && !flag);
        ++enqueued;
    }
};
'''

TEST = r'''
#include "fnv_win32_queued_model.inl"
#include "fnv_win32_model_request.inl"

void Model::LoadModelFromStream(const char* path, BSStream* stream, bool prepare, bool face) {
    assert(!stream || (currentModelPath && !strcmp(path, currentModelPath)));
    prepared = prepare;
    faceGen = face;
    pFilename = nullptr;
    manualRefs = objectRefs = 0;
    spObject3D = scene;
    ++made;
}

struct Parent : QueuedFile {
    Parent() : QueuedFile(2) {}
    int notifications = 0;
    Model* expected;
    void HandleChildCompletion(QueuedFile* child) override {
        ++notifications;
        assert(static_cast<QueuedModel*>(child)->model.m_pObject == expected);
        assert(!child->spParent.m_pObject);
        NiPointer<Model> check;
        assert(g_modelLoader->FindModel("Packed", check) && check.m_pObject == expected);
        QueuedFile::HandleChildCompletion(child);
    }
};

int main()
{
    BSFadeNode first, second;
    first.fade = &first;
    second.fade = &second;
    scene = &first;
    ModelLoader loader;
    g_modelLoader = &loader;
    TESModel form{"packed"};
    BSFileEntry* files[] = { &fileA, nullptr, &fileB };
    form.TextureList = {3, files};
    TESModelTextureSwap swap{};
    BGSTextureSet set;
    Slot empty{}, full{reinterpret_cast<unsigned>(&set)};
    Item last{&full, nullptr}, missing{nullptr, &last};
    swap.textureList = {&empty, &missing};
    form.swap = &swap;
    NiPointer<Parent> parent(new Parent);
    ModelRequest out;
    QueueModelRequest(loader, &form, out.task, 2, parent.m_pObject, 7, true, true, true, 88);
    auto* job = out.task;
    assert(job && job->source == &form && job->lod == 7 && job->distance == 88);
    assert(job->flags == 0x27 && enqueued == 3 && !io.calls);
    assert(job->GetFileIndex() == 6 && job->GetChildCount() == 1);
    job->GenerateKey();
    assert((static_cast<unsigned long long>(job->Key) >> 56) == 6 && job->GetPriority() == 2);
    char description[96];
    assert(job->GetDescription(description, sizeof description) && strstr(description, "model packed"));
    texture->SetState(BS_TASK_STATE_COMPLETED);
    texture->Finish();
    texture = nullptr;
    assert(io.pending.m_pObject == job && io.calls == 1 && !parent->notifications);
    found = decoded = true;
    job->SetState(BS_TASK_STATE_RUNNING);
    job->Run();
    auto* saved = job->model.m_pObject;
    assert(saved && made == 1 && reads == 1 && prepared && faceGen && !currentModelPath);
    parent->expected = saved;
    job->SetState(BS_TASK_STATE_FINISHED);
    job->Finish();
    assert(first.start == 44 && first.end == 88 && first.eMultType == 7 && updates == 1);
    assert(parent->notifications == 1 && saved->manualRefs == 1 && saved->objectRefs == 1);
    io.pending = nullptr;
    parent = nullptr;
    QueueModelRequest(loader, &form, out.task, 2, nullptr, 2, true, true, false, 0);
    assert(!out.task && saved->manualRefs == 2 && !saved->objectRefs && io.calls == 1);
    loader.ProcessModelRequest(&form, 2, nullptr, 3, true, false, true);
    assert(saved->manualRefs == 2 && !saved->objectRefs);
    parent = new Parent;
    parent->expected = saved;
    QueueModelRequest(loader, &form, out.task, 2, parent.m_pObject, 7, true, false, true, 17);
    assert(out.task && out.task->eState == BS_TASK_STATE_COMPLETED && out.task->distance == 17);
    assert(!out.task->flags && !out.task->source && !out.task->lod);
    assert(parent->notifications == 1 && saved->objectRefs == 1);
    parent = nullptr;
    AssignModelRequest(out.task, nullptr);
    assert(saved->objectRefs == 0 && enqueued == 3 && io.calls == 1);
    {
        QueuedModel hot("PACKED", 3, 1, false, false);
        hot.Run();
        hot.Finish();
        assert(hot.flags == QueuedModel::Cached && hot.model.m_pObject == saved);
        assert(reads == 1 && updates == 1);
    }
    loader.QueueModel("PACKED", 5, nullptr, 3, true, true, false);
    assert(saved->manualRefs == 3 && !saved->objectRefs && io.calls == 1);
    parent = new Parent;
    parent->expected = saved;
    QueueModelRequest(loader, "packed", out.task, 5, parent.m_pObject, 7, true, false, true);
    assert(out.task && out.task->eState == BS_TASK_STATE_COMPLETED && out.task->distance == 0);
    assert(!out.task->flags && !out.task->source && !out.task->lod);
    assert(parent->notifications == 1 && saved->objectRefs == 1);
    parent = nullptr;
    QueueModelRequest(loader, "packed", out.task, 5, nullptr, 0, false, false, true);
    assert(!out.task && !saved->objectRefs && saved->manualRefs == 3 && io.calls == 1);
    loader.ReleaseModel("packed", true, 3);
    assert(!first.refs);

    {
        QueuedModel bad("missing", 1, 0, false, false);
        assert(bad.GetFileIndex() == 1);
        found = false;
        bad.Run();
        assert(!bad.model.m_pObject && warnings == 1 && !currentModelPath);
        found = true;
        decoded = false;
        bad.Run();
        assert(!bad.model.m_pObject && warnings == 2 && !currentModelPath);
    }
    first.radius = 0;
    found = false;
    assert(loader.LoadFile("forced", 1, false, false, false, false) == &first);
    assert(!prepared && !faceGen && bounds == 1 && first.start == 6 && first.end == 12);
    loader.ReleaseModel("forced", true, 1);
    assert(!first.refs && warnings == 2 && !currentModelPath);
    // Another request publishes between Run and Finish.
    found = decoded = true;
    Model* lost;
    {
        QueuedModel race("race", 1, 0, true, false);
        race.Run();
        lost = race.model.m_pObject;
        scene = &second;
        auto* winner = new Model("race", nullptr, true, false);
        assert(loader.AddModel("race", winner));
        race.Finish();
        assert(!lost->objectRefs && race.model.m_pObject == winner && winner->objectRefs == 1);
    }
    delete lost; // fixture owns the unlinked contender
    loader.ReleaseModel("race", true, 0);
    assert(!first.refs && !second.refs && !io.pending.m_pObject);
    loader.QueueModel("plain", 5, nullptr, 9, true, true, true);
    auto* plain = static_cast<QueuedModel*>(io.pending.m_pObject);
    assert(plain && plain->flags == 0x27 && !plain->source && !plain->GetChildCount());
    assert(plain->lod == 9 && plain->GetPriority() == 5 && plain->distance == 0 && io.calls == 2);
    plain->SetState(BS_TASK_STATE_RUNNING);
    plain->Run();
    plain->SetState(BS_TASK_STATE_FINISHED);
    plain->Finish();
    assert(plain->model.m_pObject && plain->model->manualRefs == 1 && prepared && faceGen);
    io.pending = nullptr;
    loader.ReleaseModel("plain", true, 1);
    assert(!second.refs && enqueued == 3);
}
'''


if __name__ == '__main__':
    run()
