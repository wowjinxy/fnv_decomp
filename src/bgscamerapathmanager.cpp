// bgscamerapathmanager.cpp: CameraPathManager (8 functions)

#include "../include/BSStringT.h"
#include "../include/NiTMallocInterface.h"
#include "CameraPathManager.h"
#include "../include/BGSCameraPath.h"
#include "../include/CameraPathState.h"
#include "../include/CameraShotData.h"
#include "../include/NiFormArray.h"
#include "../include/TESForm.h"
#include "../include/NiFile.h"

void* __cdecl operator new(size_t);

BGSCameraPath* g_forcedCameraPath = 0;
BGSCameraPath* g_queuedCameraPath = 0;
BGSCameraPath* g_currentCameraPath = 0;

// Constructs a NiTPrimitiveArray<BGSCameraPath*> by forwarding maxSize and growBy to the NiTArray base constructor.
// @fnv 0x0058bc30
// pdb: NiTPrimitiveArray<BGSCameraPath *>::NiTPrimitiveArray<BGSCameraPath *> | BGSCameraPathManager.obj | debug, call graph, medium
// pdb params: uiMaxSize, uiGrowBy
template <>
NiTPrimitiveArray<BGSCameraPath*>::NiTPrimitiveArray(unsigned int maxSize, unsigned int growBy)
    : NiTArray<BGSCameraPath*, NiTMallocInterface<BGSCameraPath*> >(maxSize, growBy)
{}

// @fnv 0x0058b850
// src: XBOX_RETAIL_PDB 0x0058b850
// pdb: BGSCameraPathManager::CreateDefaultPath | BGSCameraPathManager.obj | retail, string-set bridge, high
void CameraPathManager::CreateDefaultPath()
{
    if (!ms_pDefaultCameraPath)
    {
        ms_pDefaultCameraPath = dynamic_cast<BGSCameraPath*>(TESForm::GetFormByID(0x16));
        if (!ms_pDefaultCameraPath)
        {
            ms_pDefaultCameraPath = new BGSCameraPath;
            ms_pDefaultCameraPath->SetRefID(0x16, true);
            ms_pDefaultCameraPath->SetEditorID_AtRuntime("DefaultCameraPath");
            PathArray.SetFormAtIndex(PathArray.GetSize(), ms_pDefaultCameraPath);
        }
    }
}

// @fnv 0x0058b960
BGSCameraPath* CameraPathManager::GetTextureResourcePath()
{
    return ms_pDefaultCameraPath;
}

// @fnv 0x0058b970
void CameraPathManager::UpdateCameraPaths()
{
    unsigned int size = m_kCameraPathList.GetSize();
    for (unsigned int i = 0; i < size; ++i)
    {
        BGSCameraPath* path = m_kCameraPathList.GetAt(i);
        if (path && !path->IsFormInitialized())
        {
            path->InitItem();
            if (path->InitParents())
            {
                BGSCameraPath* empty = 0;
                m_kCameraPathList.SetAt(i, empty);
            }
        }
        else
        {
            BGSCameraPath* empty = 0;
            m_kCameraPathList.SetAt(i, empty);
        }
    }
    m_kCameraPathList.Compact();
}

// @fnv 0x0058bb50
// src: COMMUNITY 0x0058bb50
// pdb: BGSCameraPathManager::GetCameraPathToPlay | BGSCameraPathManager.obj | retail, upstream name already matches, high
// pdb params: apActionRef, apTargetRef
// pdb locals: pretpath, icount, i, ppath
BGSCameraPath* CameraPathManager::GetCameraPathToPlay(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef)
{
    BGSCameraPath* result = 0;
    if (apActionRef)
    {
        unsigned int count = PathArray.GetSize();
        for (unsigned int i = 0; i < count; ++i)
        {
            BGSCameraPath* path = static_cast<BGSCameraPath*>(PathArray.GetFormAt(i));
            if (path)
                result = path->GetCameraPathToPlay(apActionRef, apTargetRef);
            if (result)
                break;
        }
    }
    // The PC checks the first selected path after the loop, without retrying.
    if (result && result->IsFlag80Set() && !result->GetShotList()->IsEmpty())
        result = 0;
    return result;
}

extern int DAT_01032748;
struct ActorCombatGroup;
#include "../include/NiTMallocInterface.h"
struct FUN_0058bc00_obj
{
    void* vtbl;
    ActorCombatGroup** data;
};
// Sets the object's vtbl to DAT_01032748 and deallocates its data array via NiTMallocInterface.
// @fnv 0x0058bc00
// src: XBOX_DEBUG_PDB 0x0058bc00
// pdb: NiTArray<BGSCameraPath *,NiTMallocInterface<BGSCameraPath *> >::~NiTArray<BGSCameraPath *,NiTMallocInterface<BGSCameraPath *> > | BGSCameraPathManager.obj | debug, call graph (shared callers), high
void __fastcall NiTArray_BGSCameraPath_NiTMallocInterface_BGSCameraPath_dtor(FUN_0058bc00_obj* self)
{
    self->vtbl = &DAT_01032748;
    NiTMallocInterface<ActorCombatGroup*>::Deallocate(self->data);
}

struct Arr
{
    unsigned int GetSize();
    unsigned int* GetAt(int index);
};

struct GlobalObject_00869b10
{
    void RemoveAll();
};

struct FUN_00863db0_class
{
    void ClearItems();
};

// @fnv 0x0058ba40
// pdb: BGSCameraPathManager::DestroyRootPathArrayForms | BGSCameraPathManager.obj | retail, object-file run extension, low
// pdb locals: icount, isize, i, ppath
void CameraPathManager::DestroyCameraPaths()
{
    unsigned int count = PathArray.GetSize();
    for (unsigned int index = 0; index < count; ++index)
    {
        BGSCameraPath* path =
            dynamic_cast<BGSCameraPath*>(PathArray.GetFormAt(index));
        delete path;
    }

    unsigned int childCount = reinterpret_cast<Arr*>(reinterpret_cast<unsigned char*>(this) + 0x18)->GetSize();
    for (unsigned int childIndex = 0; childIndex < childCount; ++childIndex)
    {
        BGSCameraPath* childPath = reinterpret_cast<BGSCameraPath*>(
            *reinterpret_cast<Arr*>(reinterpret_cast<unsigned char*>(this) + 0x18)->GetAt(childIndex));
        delete childPath;
    }

    reinterpret_cast<GlobalObject_00869b10*>(reinterpret_cast<unsigned char*>(this) + 0x18)->RemoveAll();
    CameraPathManager::ms_pDefaultCameraPath = 0;
    reinterpret_cast<FUN_00863db0_class*>(this)->ClearItems();
}

struct SceneNode
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int IsRootCandidate();
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    int unk64;
    int unk68;
    int unk6C;
    int unk70;
    int unk74;
    int unk78;
    int unk7C;
    int unk80;
    int unk84;
    int unk88;
    int unk8C;
    int unk90;
    int unk94;
    int unk98;
    int unk9C;
    int unkA0;
    int unkA4;
    int unkA8;
    SceneNode(unsigned short childCount);
    static void* operator new(size_t size);
    static void operator delete(void* p, size_t size);
    SceneNode* NiAVObject_GetParent();
    void NiAVObject_SetWorldTranslate(void* arg);
};

void* __fastcall NiAVObject_GetWorldTranslate(SceneNode* node);

template <class T> struct NodePtr
{
    T* m_pObject;
    NodePtr<T>& operator=(T* object);
    operator T*() const;
};

extern bool DAT_011e07c3;

struct FUN_0058ccf0_Class
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    int unk58;
    int unk5C;
    int unk60;
    NodePtr<SceneNode> node64;
    int unk68;
    int unk6C;
    NodePtr<SceneNode> node70;
    bool IsFlag2Set() const;
    void SetSceneNode(SceneNode* node);
};

// @fnv 0x0058ccf0
void FUN_0058ccf0_Class::SetSceneNode(SceneNode* node)
{
    if (node == 0)
    {
        node64 = 0;
        node70 = 0;
        return;
    }
    if (IsFlag2Set())
    {
        node64 = node;
    }
    else
    {
        node64 = new SceneNode(0);
        ((SceneNode*)node64)->NiAVObject_SetWorldTranslate(NiAVObject_GetWorldTranslate(node));
    }
    SceneNode* root = node;
    while (root != 0 && root->IsRootCandidate() == 0)
    {
        root = root->NiAVObject_GetParent();
    }
    if (root != 0)
    {
        node70 = root;
    }
    else
    {
        node70 = node;
    }
    DAT_011e07c3 = true;
}
