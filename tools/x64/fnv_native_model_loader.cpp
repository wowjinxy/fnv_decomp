// ModelLoader owns the cache. The queue and an animation using a model
// each hold their own independent reference.
#include "fnv_model_loader.h"
#include "fnv_animation_paths.h"
#include "fnv_bsa_hash.h"
#include "NiControllerSequence.h"
#include "TESAnimGroup.h"
#include "IOManager.h"
#include <cstring>
#include <intrin.h>
#include <memory>
#include <mutex>
#include <unordered_map>

extern IOManager* DAT_01202d98;

namespace FnvStartup {
std::string ModelKey(const char* name)
{
    auto key = BsaNormalize(name ? name : "");
    if (key.compare(0, 12, "data\\meshes\\") == 0)
        key.erase(0, 12);
    else if (key.compare(0, 7, "meshes\\") == 0)
        key.erase(0, 7);
    return ValidMeshPath(key) ? key : std::string();
}
}

KFModel::KFModel(const char* name, NiControllerSequence* root, TESAnimGroup* anim)
    : filename(new char[std::strlen(name) + 1]), sequence(root), group(anim), references(0)
{
    std::memcpy(filename, name, std::strlen(name) + 1);
    sequence->IncRefCount();
    group->IncRefCount();
}
KFModel::~KFModel()
{
    group->DecRefCount();
    sequence->DecRefCount();
    delete[] filename;
}
KFModel::operator const char*() const { return filename; }
void KFModel::AcquireReference() { IncRefCount(); }
void KFModel::IncRefCount() { _InterlockedIncrement(&references); }
void KFModel::DecRefCount()
{
    if (!_InterlockedDecrement(&references))
        delete this;
}

struct ModelLoader::Cache {
    struct Release { void operator()(KFModel* p) const { p->DecRefCount(); } };
    std::mutex lock;
    std::unordered_map<std::string, std::unique_ptr<KFModel, Release>> models;
#if defined(_M_IX86)
    std::shared_ptr<Secondary> secondary;
    std::shared_ptr<Loaded> loaded;
#endif
};

#if defined(_M_IX86)
// Construct only on first use. The cache owns this storage, while the
// loader unit supplies the concrete types and their matching deleter.
ModelLoader::Secondary& ModelLoader::SecondaryTasks(Secondary* (*create)(), void (*destroy)(Secondary*))
{
    std::lock_guard<std::mutex> guard(cache->lock);
    if (!cache->secondary)
        cache->secondary.reset(create(), destroy);
    return *cache->secondary;
}

// The PC's model map (+00) is separate from the animation cache (+04).
// The loader unit owns the complete Model type and its matching deleter.
ModelLoader::Loaded& ModelLoader::LoadedModels(Loaded* (*create)(), void (*destroy)(Loaded*))
{
    std::lock_guard<std::mutex> guard(cache->lock);
    if (!cache->loaded)
        cache->loaded.reset(create(), destroy);
    return *cache->loaded;
}
#endif

ModelLoader::ModelLoader() : cache(new Cache) {}
ModelLoader::~ModelLoader() { delete cache; }
void ModelLoader::CancelAllFiles_00448420()
{
    if (DAT_01202d98)
        DAT_01202d98->CancelAllTasks();
}

KFModel* ModelLoader::FindKFModel(const char* filename)
{
    auto key = FnvStartup::ModelKey(filename);
    std::lock_guard<std::mutex> guard(cache->lock);
    const auto found = cache->models.find(key);
    return found == cache->models.end() ? nullptr : found->second.get();
}
KFModel* ModelLoader::PublishKF(KFModel* model)
{
    if (!model)
        return nullptr;
    auto key = FnvStartup::ModelKey(*model);
    if (key.empty())
        return nullptr;
    std::lock_guard<std::mutex> guard(cache->lock);
    auto& slot = cache->models[key];
    if (!slot)
    {
        model->IncRefCount();
        slot.reset(model);
    }
    return slot.get();
}
