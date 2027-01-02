#pragma once
#include "IO_TASK_PRIORITY.h"

class BSFileEntry;
class NiNode;
class NiControllerSequence;
class TESAnimGroup;
class TESModel;
class TESObjectREFR;
class Task43E;
class QueuedFile;
class Model;
struct Root490;
namespace fnv_0043baf0 { struct FUN_0043baf0; }
template<class T> class NiPointer;
template<class T> class BSSimpleList;

class KFModel
{
public:
    KFModel(const char*, NiControllerSequence*, TESAnimGroup*);
    ~KFModel();
    TESAnimGroup* GetAnimGroup() const { return group; }
    NiControllerSequence* GetControllerSequence() const { return sequence; }
    operator const char*() const;
    void AcquireReference();
    void IncRefCount();
    void DecRefCount();
    KFModel(const KFModel&) = delete;
    KFModel& operator=(const KFModel&) = delete;
private:
    char* filename;
    NiControllerSequence* sequence;
    TESAnimGroup* group;
    volatile long references;
};

class ModelLoader
{
public:
#if defined(_M_IX86)
    struct Secondary;
    Secondary& SecondaryTasks(Secondary* (*create)(), void (*destroy)(Secondary*));
    struct Loaded;
    void LoadModelTree(struct RecursiveModelNode*);
    Loaded& LoadedModels(Loaded* (*create)(), void (*destroy)(Loaded*));
    bool AddModel(const char*, Model*);
    bool FindModel(const char*, NiPointer<Model>&);
    NiNode* LoadFile(const char*, int, bool, bool, bool, bool);
    void ReleaseModel(const char*, bool, unsigned);
    void ReleaseFile(const char*);

    // Separate outstanding queue/locking calls from the synchronous
    // LoadFile and ReleaseFile paths. Preserve their existing ABIs.
    void ModelLoader_QueueModel_00444040(const char*, IO_TASK_PRIORITY,
                                        struct FUN_00441ba0_shell*, int, bool, bool, bool);
    void QueueModelFilePath(const char*, int, QueuedFile*);
    void QueueModelFilePath(const char*, IO_TASK_PRIORITY, QueuedFile*);
    void QueueEGMFile(TESModel*, int, QueuedFile*, unsigned);
    void QueueTRIFile(TESModel*, int, QueuedFile*, unsigned);
    void ProcessModelRequest(TESModel*, int, QueuedFile*, int, bool, bool, bool);
    void QueueTextureFile(BSFileEntry*, int, QueuedFile*);
    void CallContainedObject();
    void ModelLoader_UnlockModelMap();
#endif
    ModelLoader();
    ~ModelLoader();
    ModelLoader(const ModelLoader&) = delete;
    ModelLoader& operator=(const ModelLoader&) = delete;
    KFModel* LoadKF(const char*);
    KFModel* FindKFModel(const char*);
    KFModel* PublishKF(KFModel*);
    void NewItem(void*);
    void ModelLoader_ClearUnusedModels(bool);
    void CancelAllFiles_00448420();
    BSSimpleList<const char*>* GetModelFileList(const char*, bool, bool, int);
    bool EnqueueFile(const char*, IO_TASK_PRIORITY, QueuedFile*);
    bool DispatchVirtualCall(char*, fnv_0043baf0::FUN_0043baf0*);
    void ForwardToVTableSlot(BSFileEntry*);
    bool GetModel(char*, NiPointer<Model>&);
    void LoadModel(const char*, NiPointer<Model>&);
    void ProcessModelRequest(TESModel*, int, Task43E*, int, bool, int, int);
    void QueueFileList(BSSimpleList<const char*>*, IO_TASK_PRIORITY, QueuedFile*, const char*);
    void ProcessQueuedFile();
    static void UpdateLoadingStatusCallback();
    void UpdateLoadingStatus();
    void DispatchAnimIdle(QueuedFile*);
    void UpdateReferenceNode(TESObjectREFR*, NiNode*);
    void UpdateModelNode(NiNode*);
    void LockFreeStringMap_Model_LockFreeStringMapIterator_dtor();
    void LockFreeStringMap_KFModel_LockFreeStringMapIterator_dtor();
    void Object_SetVirtualTable_00449940();
    void Object_SetVirtualTable_004499a0();
private:
    struct Cache;
    Cache* cache;
};
extern ModelLoader* g_modelLoader;
