// Real Model fields from 00443190/0043B230. Object references and
// manual file holds are independent; dropping one is not a delete.
#include "fnv_win32_atomic_counts.h"
#include "fnv_model_loader.h"
#include "NiPointer.h"
class BSStream;
void __cdecl BSSleep(unsigned long);
namespace FnvContact { bool SaveLoading(); }

class Model
{
public:
    void* pFilename;
    long objectRefs, manualRefs;
    NiPointer<NiNode> spObject3D;
    Model(const char*, BSStream*, bool, bool);
    ~Model();
    void LoadModelFromStream(const char*, BSStream*, bool, bool);
    void IncRefCount() { FnvAtomic::Increment(&objectRefs); }
    void DecRefCount() { FnvAtomic::Decrement(&objectRefs); }
    void IncManualRefCount() { FnvAtomic::Increment(&manualRefs); }
    void DecManualRefCount() { if (manualRefs > 0) FnvAtomic::Decrement(&manualRefs); }
    unsigned GetCombinedValue() const { return unsigned(objectRefs) + unsigned(manualRefs); }
    NiNode* GetObject3D() const { return spObject3D.m_pObject; }

    // 0043B410: retry the observed count, yielding only on contention.
    void ModManualRefCount(int change)
    {
        volatile long& slot = manualRefs;
        for (;;) {
            const long old = slot;
            if (FnvWin32InterlockedCompareExchange(&slot, long(unsigned(old) + change), old) == old)
                return;
            BSSleep(0);
        }
    }
};
static_assert(sizeof(Model) == 0x10 && offsetof(Model, objectRefs) == 4 &&
              offsetof(Model, manualRefs) == 8 && offsetof(Model, spObject3D) == 0x0c);

// 0044AED0: the assignment releases the old model before publishing the next.
#ifndef FNV64_NIPOINTER_INLINE_BODIES
template<> NiPointer<Model>::NiPointer(Model* p) : m_pObject(p) { if (p) p->IncRefCount(); }
template<> NiPointer<Model>::~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
template<> NiPointer<Model>& NiPointer<Model>::operator=(Model* p)
{
    if (p != m_pObject) {
        if (m_pObject) m_pObject->DecRefCount();
        m_pObject = p;
        if (p) p->IncRefCount();
    }
    return *this;
}
template<> NiPointer<Model>::operator Model*() const { return m_pObject; }
template<> Model* NiPointer<Model>::operator->() const { return m_pObject; }
#endif

#include "fnv_image_reader_lock.h"
#include "FnvWarning.h"
#include <string.h>

// The native cache owns this table, not the PC loader's inline offsets.
// 004492F0/00449750 fold ASCII case only. The KF path normalizer would
// incorrectly merge different keys such as meshes\x.nif and x.nif.
struct ModelLoader::Loaded
{
    struct Entry {
        char* key;
        Model* model;
        Entry* next;

        Entry(const char* path, Model* p, Entry* tail)
            : key(new char[strlen(path) + 1]), model(p), next(tail)
        {
            size_t i = 0;
            do { key[i] = Lower(path[i]); } while (path[i++]);
        }
        ~Entry() { delete[] key; }
        bool Matches(const char* path) const
        {
            for (size_t i = 0; ; ++i) {
                if (key[i] != Lower(path[i])) return false;
                if (!key[i]) return true;
            }
        }
    };
    static_assert(sizeof(Entry) == 12);
    static char Lower(char c) { return c >= 'A' && c <= 'Z' ? char(c + 32) : c; }
    static unsigned Bucket(const char* p)
    {
        unsigned h = 0;
        while (*p) h = h * 33 + static_cast<unsigned char>(Lower(*p++));
        return h % 1009;
    }
    Entry* buckets[1009]{};
    bool deferred = false;
    unsigned long lock[6];
    _RTL_CRITICAL_SECTION* Section() { return reinterpret_cast<_RTL_CRITICAL_SECTION*>(lock); }
    struct Guard {
        _RTL_CRITICAL_SECTION* cs;
        explicit Guard(Loaded& table) : cs(table.Section()) { EnterCriticalSection(cs); }
        ~Guard() { LeaveCriticalSection(cs); }
    };
    Loaded() { InitializeCriticalSection(Section()); }
    ~Loaded()
    {
        // 00442AA0: at loader shutdown even entries with outstanding holds go away.
        for (auto& head : buckets)
            while (head) {
                Entry* e = head;
                head = e->next;
                delete e->model;
                delete e;
            }
        DeleteCriticalSection(Section());
    }
    static Loaded* Create() { return new Loaded; }
    static void Destroy(Loaded* t) { delete t; }
    static Loaded& Get(ModelLoader& loader) { return loader.LoadedModels(Create, Destroy); }
    Entry*& Slot(const char* path)
    {
        auto** link = &buckets[Bucket(path)];
        while (*link && !(*link)->Matches(path)) link = &(*link)->next;
        return *link;
    }

    // 00448920: unlink before dropping the node. Do not hold the table
    // lock through deletion, as a scene destructor may call the loader.
    Model* UnlinkUnused(Entry*& slot)
    {
        if (slot->model->GetCombinedValue()) return nullptr;
        if (FnvContact::SaveLoading()) {
            deferred = true;
            return nullptr;
        }
        auto* old = slot;
        slot = old->next;
        auto* model = old->model;
        delete old;
        return model;
    }
};

// @fnv 0x00447010
bool ModelLoader::AddModel(const char* path, Model* model)
{
    auto& table = Loaded::Get(*this);
    Loaded::Guard guard(table);
    auto& entry = table.Slot(path);
    if (entry) return false;
    entry = new Loaded::Entry(path, model, nullptr);
    return true;
}

// @fnv 0x004472a0
bool ModelLoader::FindModel(const char* path, NiPointer<Model>& out)
{
    out = nullptr;
    auto& table = Loaded::Get(*this);
    Loaded::Guard guard(table);
    auto* entry = table.Slot(path);
    if (!entry) return false;
    out = entry->model;
    return true;
}

// @fnv 0x00445300
void ModelLoader::ReleaseModel(const char* path, bool remove, unsigned count)
{
    auto& table = Loaded::Get(*this);
    Model* dead = nullptr;
    {
        Loaded::Guard guard(table);
        auto& slot = table.Slot(path);
        if (!slot) return;
        if (count == 1) slot->model->DecManualRefCount();
        else slot->model->ModManualRefCount(-static_cast<short>(count));
        if (remove) dead = table.UnlinkUnused(slot);
    }
    delete dead;
}
