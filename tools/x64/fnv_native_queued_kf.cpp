// 0x004446a0, 0x0043e2a0, 0x0043e4b0: load off-thread, publish
// on completion. The synchronous LoadKF path uses the same operations.
#include "fnv_model_loader.h"
#include "fnv_world_loading.h"
#include "fnv_animation_paths.h"
#include "fnv_native_nistream.h"
#include "IOManager.h"
#include "MEM_CONTEXT.h"
#define FNV64_NIPOINTER_INLINE_BODIES
#include "QueuedKF.h"
#include "NiStream.h"
#include "BSFile.h"
#include "BSAnimGroupSequence.h"
#include "TESAnimGroup.h"
#include <cstring>
#include <memory>

extern IOManager* DAT_01202d98;
namespace fnv_005f3a20 {
TESAnimGroup* TESAnimGroup_LoadAnimGroup(NiControllerSequence*, const char*);
}

namespace {
KFModel* LoadKeyframe(const char* name, BSFile* input)
{
    if (!input)
        return nullptr;
    std::unique_ptr<BSFile> file(input);
    NiStream stream;
    if (!stream.BSStream_Load(name, file.release()))
        return nullptr;
    auto* sequence = dynamic_cast<NiControllerSequence*>(stream.GetRootObject(0));
    if (!sequence)
        return nullptr;

    // 0x0043b640: group parsing uses the embedded sequence name before
    // the first underscore. Playback uses the complete file name.
    if (const char* embedded = sequence->m_kName.m_kHandle)
        if (const char* suffix = std::strchr(embedded, '_'))
            FnvNif::AssignFixedString(sequence->m_kName,
                NiFixedString(std::string(embedded, suffix).c_str()));
    NiPointer<TESAnimGroup> group(fnv_005f3a20::TESAnimGroup_LoadAnimGroup(sequence, name));
    if (!group.m_pObject)
        return nullptr;
    if (auto* typed = dynamic_cast<BSAnimGroupSequence*>(sequence))
        typed->m_spAnimGroup = group;
    FnvNif::AssignFixedString(sequence->m_kName, NiFixedString(name));
    return new KFModel(name, sequence, group.m_pObject);
}
}

QueuedKF::QueuedKF(const char* name, int priority)
    : QueuedFileEntry(priority), model(nullptr), cached(false)
{
    SetFileName(name);
    LookupFileEntry(0);
}
QueuedKF::QueuedKF(KFModel* found, int priority)
    : QueuedFileEntry(priority), model(found), cached(true)
{
    SetFileName(static_cast<const char*>(*model));
    model->IncRefCount();
}
QueuedKF::~QueuedKF() { if (model) model->DecRefCount(); }
void QueuedKF::QueuedKF_SetAlreadyInKFMap(bool value) { cached = value; }
void QueuedKF::Run() { QueuedKF_Run(); }
void QueuedKF::QueuedKF_Run()
{
    if (model)
        return;
    model = g_modelLoader->FindKFModel(pFileName);
    cached = model != nullptr;
    if (!model)
        model = LoadKeyframe(pFileName, GetFile(0, 1));
    if (model)
        model->IncRefCount();
}
void QueuedKF::Finish() { QueuedKF_Finish(); }
void QueuedKF::QueuedKF_Finish()
{
    if (model && !cached)
    {
        auto* shared = g_modelLoader->PublishKF(model);
        if (shared != model)
        {
            if (shared)
                shared->IncRefCount();
            model->DecRefCount();
            model = shared;
        }
        cached = model != nullptr;
    }
    OnChildCompletion();
}
unsigned char QueuedKF::GetFileIndex()
{
    const auto index = QueuedFileEntry::GetFileIndex();
    return index ? index : 1;
}
bool QueuedKF::GetDescription(char* out, unsigned capacity)
{
    char label[] = "KF";
    return QueuedFileEntry::GetDescription(out, capacity, label);
}
void QueuedKF::DispatchToManager()
{
    if (!DAT_01202d98 || !DAT_01202d98->AddTask(this))
        Cancel(eState, nullptr);
}

bool ModelLoader::EnqueueFile(const char* name, IO_TASK_PRIORITY priority, QueuedFile* parent)
{
    if (!DAT_01202d98 || (parent && parent->BSTask_int64_GetTaskCanceled()) ||
        unsigned(priority) > IO_TASK_PRIORITY_IO_TASK_PRIORITY_LOWEST ||
        FnvStartup::ModelKey(name).empty())
        return false;
    auto* found = FindKFModel(name);
    if (found && !parent)
        return false;
    NiPointer<QueuedKF> file(found ? new QueuedKF(found, priority) : new QueuedKF(name, priority));
    if (found)
    {
        file->SetParent(parent);
        file->eState = BS_TASK_STATE_COMPLETED;
        file->OnChildCompletion();
        return true;
    }
    return FnvStartup::SubmitNewFile(*DAT_01202d98, file.m_pObject, parent);
}

KFModel* ModelLoader::LoadKF(const char* name)
{
    if (FnvStartup::ModelKey(name).empty())
        return nullptr;
    if (auto* found = FindKFModel(name))
        return found;
    NiPointer<QueuedKF> file(new QueuedKF(name, IO_TASK_PRIORITY_IO_TASK_PRIORITY_CRITICAL));
    file->Run();
    file->eState = BS_TASK_STATE_FINISHED;
    file->Finish();
    return file->model;
}
