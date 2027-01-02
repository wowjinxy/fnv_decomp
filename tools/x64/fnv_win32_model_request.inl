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

// 443DC0. On a cache hit with no parent, only the optional manual
// hold survives. Do not dispatch or call back under the cache lock.
void QueueModelRequest(ModelLoader& loader, TESModel* form, QueuedModel*& out,
                       int priority, QueuedFile* parent, int lod, bool prepare,
                       bool add, bool faceGen, float distance)
{
    ModelRequest local;
    const char* path = form->GetModelFilePath();
    bool cached = false;
    {
        auto& table = ModelLoader::Loaded::Get(loader);
        ModelLoader::Loaded::Guard guard(table);
        if (auto* entry = table.Slot(path)) {
            cached = true;
            if (add)
                entry->model->IncManualRefCount();
            if (parent)
                AssignModelRequest(local.task, new QueuedModel(entry->model, priority));
        }
    }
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
}

// 443D30
void ModelLoader::ProcessModelRequest(TESModel* form, int priority, QueuedFile* parent,
                                      int lod, bool prepare, bool add, bool faceGen)
{
    ModelRequest out;
    QueueModelRequest(*this, form, out.task, priority, parent, lod, prepare, add, faceGen, 0.f);
}
