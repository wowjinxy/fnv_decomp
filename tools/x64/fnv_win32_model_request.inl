namespace fnv_00447080 { static void SetFaceGenModel(void*, unsigned char); }

namespace {
struct ModelRequest {
    QueuedModel* task = nullptr;
    ModelRequest() = default;
    ModelRequest(const ModelRequest&) = delete;
    ~ModelRequest() { if (task) task->DecRefCount(); }
};

void AssignModelRequest(QueuedModel*& dest, QueuedModel* next)
{
    if (dest == next) return;
    if (dest) dest->DecRefCount();
    dest = next;
    if (dest) dest->IncRefCount();
}

// 443DC0 / 4440D0. A cache hit with no parent only takes the optional
// manual hold. Do not dispatch or call back under the cache lock.
bool CachedModelRequest(ModelLoader& loader, const char* path, QueuedModel*& out,
                        int priority, QueuedFile* parent, bool add)
{
    auto& table = ModelLoader::Loaded::Get(loader);
    ModelLoader::Loaded::Guard guard(table);
    auto* entry = table.Slot(path);
    if (!entry) return false;
    if (add)
        entry->model->IncManualRefCount();
    if (parent)
        AssignModelRequest(out, new QueuedModel(entry->model, priority));
    return true;
}

void QueueModelRequest(ModelLoader& loader, TESModel* form, QueuedModel*& out,
                       int priority, QueuedFile* parent, int lod, bool prepare,
                       bool add, bool faceGen, float distance)
{
    ModelRequest local;
    const bool cached = CachedModelRequest(loader, form->GetModelFilePath(), local.task, priority, parent, add);
    if (cached && !parent) {
        AssignModelRequest(out, nullptr);
        return;
    }
    if (!cached)
        AssignModelRequest(local.task, new QueuedModel(form, priority, lod, prepare, add));
    auto* task = local.task;
    task->distance = distance;
    task->SetParent(parent);
    if (cached)
        task->OnChildCompletion();
    else {
        fnv_00447080::SetFaceGenModel(task, faceGen);
        task->DispatchToManager();
    }
    AssignModelRequest(out, task);
}

// 4440D0 takes a filename, not a TESModel. There is no distance override
// and the face flag is set before registering a new task with its parent.
void QueueModelRequest(ModelLoader& loader, const char* path, QueuedModel*& out,
                       int priority, QueuedFile* parent, int lod, bool prepare,
                       bool add, bool faceGen)
{
    ModelRequest local;
    if (CachedModelRequest(loader, path, local.task, priority, parent, add)) {
        if (parent) {
            local.task->SetParent(parent);
            local.task->OnChildCompletion();
        }
    } else {
        AssignModelRequest(local.task, new QueuedModel(path, priority, lod, prepare, add));
        fnv_00447080::SetFaceGenModel(local.task, faceGen);
        local.task->SetParent(parent);
        local.task->DispatchToManager();
    }
    AssignModelRequest(out, local.task);
}
}

// 444040
void ModelLoader::QueueModel(const char* path, int priority, QueuedFile* parent,
                             int lod, bool prepare, bool add, bool faceGen)
{
    ModelRequest out;
    QueueModelRequest(*this, path, out.task, priority, parent, lod, prepare, add, faceGen);
}

// 443D30
void ModelLoader::ProcessModelRequest(TESModel* form, int priority, QueuedFile* parent,
                                      int lod, bool prepare, bool add, bool faceGen)
{
    ModelRequest out;
    QueueModelRequest(*this, form, out.task, priority, parent, lod, prepare, add, faceGen, 0.f);
}
