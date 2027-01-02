#include "NiUpdateData.h"
static_assert(offsetof(BSFadeNode, eMultType) == 0xc4);
static_assert(offsetof(TESModel, TextureList) == 0x0c);
static_assert(offsetof(TESModelTextureSwap, textureList) == 0x18);
static_assert(BS_TASK_STATE_PENDING == 0 && BS_TASK_STATE_COMPLETED == 5);
extern Setting g_011c3be4, g_011c3bb8, g_011c63cc;
extern "C" const char DAT_01016840[] = R"(D:\_Fallout3\Platforms\Common\Code\Fallout Shared\ModelLoader.cpp)";

// PC 43C6E0 / 43C890 / 43C960. A cached task owns an object
// reference, distinct from the manual hold taken by the queue request.
QueuedModel::QueuedModel(const char* name, int priority, int mult, bool prepare, bool add)
    : QueuedFileEntry(priority), model(nullptr), source(nullptr), lod(mult), flags(0)
{
    SetFileName(name);
    LookupFileEntry(0);
    if (prepare) flags |= Prepare;
    if (add) flags |= AddManual;
    distance = 0.f;
}

QueuedModel::QueuedModel(TESModel* form, int priority, int mult, bool prepare, bool add)
    : QueuedFileEntry(priority), model(nullptr), source(form), lod(mult), flags(0)
{
    SetFileName(form->GetModelFilePath());
    LookupFileEntry(0);
    if (prepare) flags |= Prepare;
    if (add) flags |= AddManual;
    distance = 0.f;
}

QueuedModel::QueuedModel(Model* loaded, int priority)
    : QueuedFileEntry(priority), model(loaded), source(nullptr), lod(0), flags(0), distance(0.f)
{
    SetState(BS_TASK_STATE_COMPLETED);
}

QueuedModel::~QueuedModel() = default;

bool QueuedModel::GetDescription(char* out, unsigned capacity)
{
    char label[] = "model";
    return QueuedFileEntry::GetDescription(out, capacity, label);
}

unsigned char QueuedModel::GetFileIndex()
{
    const auto index = QueuedFileEntry::GetFileIndex();
    return index ? index : 1;
}

// 43CB10/43CB50: a TESModel owns a FileEntryList at +0C, not a spell list.
void QueuedModel::DispatchToManager()
{
    QueueTextureFiles(source ? &source->TextureList : nullptr);
}

void QueuedModel::QueueTextureFiles(FileEntryList* textures)
{
    if (textures) {
        const unsigned count = textures->cTextureCount;
        auto** files = textures->pTextureOffsetArray;
        for (unsigned i = 0; i < count; ++i)
            if (files[i])
                g_modelLoader->QueueTextureFile(files[i], IOTask_GetIOTaskPriority(), this);
    }
    if (source) {
        if (auto* swaps = source->GetAsModelMaterialSwap()) {
            for (auto* p = &swaps->textureList; p; p = p->m_pkNext) {
                auto* slot = p->m_item;
                if (slot && slot->textureID)
                    reinterpret_cast<BGSTextureSet*>(slot->textureID)->QueueTextureSet(
                        IOTask_GetIOTaskPriority(), this, false);
            }
        }
    }
    flags |= DoneQueuing;
    OnChildCompletion();
}

void QueuedModel::OnChildCompletion()
{
    if (!(flags & DoneQueuing))
        QueuedFile::OnChildCompletion();
    else if (GetAllChildrenFinished()) {
        if (eState == BS_TASK_STATE_PENDING)
            DAT_01202d98->AddTask(this);
        else
            QueuedFile::OnChildCompletion();
    }
}

// 43CCF0. BSStream_Load takes ownership of the open BSFile.
static const char* currentModelPath; // 011F94C0
void QueuedModel::Run()
{
    AutoMemContext memory(static_cast<int>(eContext), true, DAT_01016840, 0x3b8);
    if (!pFileName || !*pFileName)
        return;
    if (g_modelLoader->FindModel(pFileName, model)) {
        flags |= Cached;
        return;
    }
    auto* file = GetFile(0, 1);
    BSStream stream;
    currentModelPath = pFileName;
    if ((file && stream.NiStream::BSStream_Load(pFileName, file)) || (flags & Force))
        model = new Model(pFileName, &stream, (flags & Prepare) != 0, (flags & FaceGen) != 0);
    else
        Warning("MODEL ERROR: Could not %s file '%s'.", file ? "load" : "find", pFileName);
    currentModelPath = nullptr;
}

// 43D180. Publication can lose a race. Replace the task's hold before
// notifying the parent, not after the synchronous loader reads the result.
void QueuedModel::Finish()
{
    AutoMemContext memory(static_cast<int>(eContext), true, DAT_01016840, 997);
    if (auto* held = model.m_pObject) {
        if (flags & AddManual)
            held->IncManualRefCount();
        if (!(flags & Cached) && held->GetObject3D()) {
            auto* root = held->GetObject3D();
            if (auto* fade = root->IsFadeNode()) {
                NiUpdateData update(0.f, false, false);
                fade->NiAVObject::Update(update);
                float radius = FnvScene::WorldBound(fade)->GetRadius();
                if (radius < 0.0010000000474974513)
                    radius = fnv_0043d180::TESObjectREFR_GetBoundMax(
                        reinterpret_cast<fnv_0043d180::Obj43*>(root)).z * 0.5;
                const float maximum = float((g_011c63cc.GetUInt() << 12) * 0.5 - (radius + 2048.0));
                const float scaled = radius * *g_011c3be4.Float();
                float range = radius != 0.f && scaled < maximum ? scaled : maximum;
                if (distance != 0.f)
                    range = distance;
                fade->SetRange(range * *g_011c3bb8.Float(), range);
                fade->eMultType = lod;
            }
            if (!g_modelLoader->AddModel(pFileName, held))
                g_modelLoader->FindModel(pFileName, model);
        }
    }
    QueuedFile::Finish();
}
