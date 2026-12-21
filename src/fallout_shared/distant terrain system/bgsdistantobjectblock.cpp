#define FNV64_NIPOINTER_INLINE_BODIES
#include "../../../include/MEM_CONTEXT.h"
#include "../../../include/TES.h"
#include "../../../include/AutoMemContext.h"
#include "../../../include/BSStream.h"
#include "../../../include/BSMultiBoundNode.h"
#include "../../../include/BSMultiBound.h"
#include "../../../include/BSMultiBoundShape.h"
#include "../../../include/BGSTerrainChunkList.h"
#include "../../../include/BSShaderProperty.h"
#include "../../../include/NiAlphaProperty.h"
#include "../../../include/NiGeometry.h"
#include "../../../include/NiGeometryData.h"
#include "../../../include/NiUpdateData.h"
#include "../../../include/NiRenderer.h"
#include "../../../include/BSShader.h"
#include "../../../include/NiDX9ShaderDeclaration.h"
#include "../../../include/TESObjectCELL.h"
#include "../../../include/TESWorldSpace.h"
#include "../../../include/BGSDistantObjectBlock.h"
#include "../../../include/NiNode.h"


// src/fallout_shared/distant terrain system/bgsdistantobjectblock.cpp - unit created 2026-10-16 from the whole-binary attribution (360 source path: d:/_fallout3/platforms/common/code/fallout shared/distant terrain system/bgsdistantobjectblock.cpp).
// Functions are listed by their @fnv annotations; compile flags inferred from the PC code.

#include "../../bssystem/filefinder_filefinder_decls.h"
#include <cstdio>

void* __cdecl operator new(size_t size);
void __cdecl operator delete(void* object);



// Formats a NIF path into apOutput from the world's high-priority stinger block file name, level and cell coordinates.
// @fnv 0x006f5730
// src: XBOX_RETAIL_PDB 0x006f5730
// pdb: BGSDistantObjectBlock::BuildStingerBlockFileNameHighPriority | BGSDistantObjectBlock.obj | retail, string-set bridge, high
// pdb params: apOutput, apWorld, aiLevel, asCellX, asCellY
void __cdecl BGSDistantObjectBlock_BuildStingerBlockFileNameHighPriority(char* apOutput, TESWorldSpace* apWorld, int aiLevel, short asCellX, short asCellY)
{
    sprintf_s(apOutput, 0x104, "Data\\Meshes\\Landscape\\LOD\\%s\\Stinger\\%s.Level%i.High.X%i.Y%i.NIF",
               apWorld->GetName(), apWorld->GetName(), aiLevel,
               asCellX, asCellY);
}

// @fnv 0x006f6070
bool BGSDistantObjectBlock::IsHighPriority() const
{
    return highPriority;
}

class PlayerCharacter;
extern PlayerCharacter* g_thePlayer;

// @fnv 0x006f6520
// The PC player flag selects the alternate object mesh, not the terrain mesh.
bool PlayerUsesPostApocalypseLOD(const PlayerCharacter* player)
{
    return reinterpret_cast<const unsigned char*>(player)[0xdf2] != 0;
}

// @fnv 0x006f71a0
void BGSDistantObjectBlockLoadTask::Cancel(BS_TASK_STATE previous, void* taskOwner)
{
    if (bCanceled)
        return;
    bCanceled = 1;
    QueuedFile::Cancel(previous, taskOwner);
}

// @fnv 0x006f73b0
void BGSDistantObjectBlock::MarkHighPriorityFailed()
{
    highPriorityFailed = true;
}

// Formats a landscape LOD block NIF path from the worldspace's stinger block file name, level and cell coordinates into apOutput.
// @fnv 0x006f55f0
// src: XBOX_RETAIL_PDB 0x006f55f0
// pdb: BGSDistantObjectBlock::BuildBlockFileName | BGSDistantObjectBlock.obj | retail, string-set bridge, high
// pdb params: apOutput, apWorld, aiLevel, asCellX, asCellY
void BGSDistantObjectBlock_BuildBlockFileName(char* apOutput, TESWorldSpace* apWorld, int aiLevel, short asCellX, short asCellY)
{
    sprintf_s(apOutput, 0x104, "Data\\Meshes\\Landscape\\LOD\\%s\\Blocks\\%s.Level%i.X%i.Y%i.NIF",
               apWorld->GetName(), apWorld->GetName(), aiLevel,
               asCellX, asCellY);
}

// Formats a landscape LOD block NIF path from the worldspace's stinger block file name, level, and cell coordinates into apOutput.
// @fnv 0x006f5640
// src: XBOX_RETAIL_PDB 0x006f5640
// pdb: BGSDistantObjectBlock::BuildBlockFileNameHighPriority | BGSDistantObjectBlock.obj | retail, string-set bridge, high
// pdb params: apOutput, apWorld, aiLevel, asCellX, asCellY
void __cdecl BGSDistantObjectBlock_BuildBlockFileNameHighPriority(char* apOutput, TESWorldSpace* apWorld, int aiLevel, short asCellX, short asCellY)
{
    sprintf_s(apOutput, 0x104, "Data\\Meshes\\Landscape\\LOD\\%s\\Blocks\\%s.Level%i.High.X%i.Y%i.NIF",
               apWorld->GetName(), apWorld->GetName(), aiLevel,
               asCellX, asCellY);
}

// Formats a landscape LOD block NIF path into apOutput from the worldspace's stinger block file name, level, and cell coordinates.
// @fnv 0x006f5690
// src: XBOX_RETAIL_PDB 0x006f5690
// pdb: BGSDistantObjectBlock::BuildBlockFileNamePA | BGSDistantObjectBlock.obj | retail, string-set bridge, high
// pdb params: apOutput, apWorld, aiLevel, asCellX, asCellY
void __cdecl BGSDistantObjectBlock_BuildBlockFileNamePA(char* apOutput, TESWorldSpace* apWorld, int aiLevel, short asCellX, short asCellY)
{
    sprintf_s(apOutput, 0x104, "Data\\Meshes\\Landscape\\LOD\\%s\\Blocks\\%s.Level%i.X%i.Y%i.PostApocalypse.NIF",
               apWorld->GetName(), apWorld->GetName(), aiLevel,
               asCellX, asCellY);
}

// @fnv 0x006f57c0
// src: XBOX_PDB 0x006f57c0
// pdb: BGSDistantObjectBlock::BuildBlockNormalTextureFileName | BGSDistantObjectBlock.obj | retail, string-set bridge, high
// pdb params: apOutput, apWorld
void __cdecl BGSDistantObjectBlock_BuildBlockNormalTextureFileName(char* apOutput, TESWorldSpace* apWorld)
{
    sprintf_s(apOutput, 0x104, "Data\\Textures\\Landscape\\LOD\\%s\\Blocks\\%s.Buildings_n.dds",
               apWorld->GetName(), apWorld->GetName());
}

// @fnv 0x006f5800
NiAVObject* BGSDistantObjectBlock::GetNode(bool stingerVersion)
{
    return stingerVersion ? stinger.m_pObject : node.m_pObject;
}

// PC 6629F0 -> 43B230 -> 528820 assumes a non-null LOD root here is a
// multi-bound node with a bound and shape. This is not true of arbitrary
// NiStream nodes, so don't use this on unprepared stream output.
static void ClearDistantCullResult(NiAVObject* object)
{
    if (object)
    {
        BSMultiBound* bound = static_cast<BSMultiBoundNode*>(object)->spMultiBound;
        bound->GetShape()->flags = 0;
    }
}

#ifndef _WIN64
static_assert(sizeof(BGSDistantObjectBlock) == 0x2c, "LOD block storage");
static_assert(offsetof(BGSDistantObjectBlock, node) == 8, "LOD node");
static_assert(offsetof(BGSDistantObjectBlock, stinger) == 0x10, "LOD stinger");
static_assert(offsetof(BGSDistantObjectBlock, flag21) == 0x21, "LOD attachment");
static_assert(offsetof(BGSDistantObjectBlock, flag22) == 0x22, "LOD preparation");
static_assert(offsetof(BGSDistantObjectBlock, highPriorityFailed) == 0x24, "LOD failure");
static_assert(offsetof(BSMultiBoundNode, spMultiBound) == 0xac, "LOD node bound");
static_assert(offsetof(BSMultiBound, spShape) == 0xc, "LOD bound shape");
static_assert(offsetof(BSMultiBoundShape, flags) == 8, "LOD shape cull result");
#endif

// @fnv 0x006f5840
void BGSDistantObjectBlock::ResetCullResults()
{
    for (auto* entry = &g_011d8524; entry; entry = entry->GetNext())
    {
        auto* block = entry->GetItem();
        if (block && !block->highPriorityFailed)
        {
            ClearDistantCullResult(block->GetNode(false));
            ClearDistantCullResult(block->GetNode(true));
        }
    }
}

// @fnv 0x006f6090
void BGSDistantObjectBlock::AddSelfToGlobalList()
{
    auto* block = this;
    g_011d8524.AddTail(block);
}

// Formats a landscape LOD stinger NIF path from the worldspace's stinger block file name, level and cell coordinates into apOutput.
// @fnv 0x006f56e0
// src: XBOX_RETAIL_PDB 0x006f56e0
// pdb: BGSDistantObjectBlock::BuildStingerBlockFileName | BGSDistantObjectBlock.obj | retail, string-set bridge, high
// pdb params: apOutput, apWorld, aiLevel, asCellX, asCellY
void BGSDistantObjectBlock_BuildStingerBlockFileName(char* apOutput, TESWorldSpace* apWorld, int aiLevel, short asCellX, short asCellY)
{
    sprintf_s(apOutput, 0x104, "Data\\Meshes\\Landscape\\LOD\\%s\\Stinger\\%s.Level%i.X%i.Y%i.NIF",
               apWorld->GetName(), apWorld->GetName(), aiLevel,
               asCellX, asCellY);
}

// Formats a DDS path for the worldspace's high-priority stinger block buildings LOD texture into apOutput.
// @fnv 0x006f5780
// src: XBOX_RETAIL_PDB 0x006f5780
// pdb: BGSDistantObjectBlock::BuildBlockDiffuseTextureFileName | BGSDistantObjectBlock.obj | retail, string-set bridge, high
// pdb params: apOutput, apWorld
void __cdecl BGSDistantObjectBlock_BuildBlockDiffuseTextureFileName(char* apOutput, TESWorldSpace* apWorld)
{
    sprintf_s(apOutput, 0x104, "Data\\Textures\\Landscape\\LOD\\%s\\Blocks\\%s.Buildings.dds",
               apWorld->GetName(), apWorld->GetName());
}

// @fnv 0x006f60c0
void BGSDistantObjectBlock::RemoveFromGlobalList()
{
    // Remove only unlinks one instance, but the PC checks for more.
    while (IsInGlobalList())
        g_011d8524.Remove(this);
}

// @fnv 0x006f6100
bool BGSDistantObjectBlock::IsInGlobalList()
{
    for (auto* entry = &g_011d8524; entry; entry = entry->GetNext())
        if (entry->GetItem() == this)
            return true;
    return false;
}

// Formats the block's X, Y and level into apDescription with sprintf_s and returns true.
// @fnv 0x006f74b0
// pdb: BGSDistantObjectBlockLoadTask::GetDescription | BGSDistantObjectBlock.obj | retail, string-set bridge, high
// pdb params: apDescription, aiBufferSize
bool BGSDistantObjectBlockLoadTask::GetDescription(char* apDescription, unsigned int aiBufferSize)
{
    sprintf_s(apDescription, aiBufferSize, "Object LOD Task for block ( %i, %i ) at level ( %i )", iX, iY, iLevel);
    return true;
}

extern TES* g_TES;

// @fnv 0x006f58e0
void BGSDistantObjectBlock::EnableStingerRenderAll(NiAVObject* object, bool show)
{
    if (object)
        object->SetAppCulled(!show);
    if (object->IsSceneNode())
    {
        auto* node = object->IsSceneNode();
        for (unsigned int i = 0; i < node->NiNode_GetChildCount(); ++i)
            EnableStingerRenderAll(node->NiNode_GetAtChecked(i), show);
    }
}

// @fnv 0x006f5970
void BGSDistantObjectBlock::UpdateStingerVisibility(NiAVObject* object, int level, unsigned short x, unsigned short y)
{
    if (object->IsSceneNode())
    {
        auto* node = object->IsSceneNode();
        for (unsigned int i = 0; i < node->NiNode_GetChildCount(); ++i)
            if (auto* child = node->NiNode_GetAtChecked(i))
                UpdateStingerVisibility(child, level, x, y);
    }
    else
    {
        const NiPoint3 position = object->m_kWorld.m_Translate;
        auto* cell = g_TES->pWorldSpace->GetCellFromWorldCoord(position);
        EnableStingerRenderAll(object, !(g_TES->IsCellBuffered(cell, true) && cell->GetLODFadeState()));
    }
}

// @fnv 0x006f5a70
void BGSDistantObjectBlock::EnableAllStingerVisibility(NiAVObject* object)
{
    if (object)
        object->SetAppCulled(false);
    if (object->IsSceneNode())
    {
        auto* node = object->IsSceneNode();
        for (unsigned int i = 0; i < node->NiNode_GetChildCount(); ++i)
            EnableAllStingerVisibility(node->NiNode_GetAtChecked(i));
    }
}

int DAT_011d8510 = 0;
int DAT_011d8514 = 0;

// @fnv 0x006f5af0
void BGSDistantObjectBlock::Detach()
{
    RemoveFromGlobalList();
    if (node.m_pObject || mesh.m_pObject || stinger.m_pObject)
        --DAT_011d8510;
    if (node.m_pObject || mesh.m_pObject)
    {
        owner->pManager->GetLODObjectRoot()->RemoveObject(node.m_pObject);
        owner->pManager->GetLODObjectRoot()->RemoveObject(mesh.m_pObject);
        owner->pManager->GetLODObjectRoot()->RemoveObject(previousMesh.m_pObject);
        node = nullptr;
        mesh = nullptr;
        previousMesh = nullptr;
        primaryTask = nullptr;
    }
    if (stinger.m_pObject)
    {
        owner->pManager->GetLODObjectRoot()->RemoveObject(stinger.m_pObject);
        stinger = nullptr;
        previousStinger = nullptr;
        stingerTask = nullptr;
    }
    highPriorityFailed = false;
}

template <class Task>
static void PublishDistantObjects(BGSDistantObjectBlock& block, NiPointer<Task>& primaryTask,
                                  NiPointer<Task>& stingerTask, bool update)
{
    // PC 00449110 tests >= 4, including canceled tasks.
    if (primaryTask.m_pObject && primaryTask->eState >= BS_TASK_STATE_FINISHED)
    {
        if (update)
        {
            block.mesh = primaryTask->spMesh;
            block.node = primaryTask->spNode;
        }
        primaryTask = nullptr;
        if (!stingerTask.m_pObject)
            block.completed = true;
    }
    if (stingerTask.m_pObject && stingerTask->eState >= BS_TASK_STATE_FINISHED)
    {
        if (update)
            block.stinger = stingerTask->spNode;
        stingerTask = nullptr;
        if (!primaryTask.m_pObject)
            block.completed = true;
    }
}

// @fnv 0x006f6150
void BGSDistantObjectBlock::UpdateReferences(bool update)
{
    PublishDistantObjects(*this, primaryTask, stingerTask, update);
}

// Clears the loaded node references before destroying the queued file entry.
// @fnv 0x006f6fe0
// pdb: BGSDistantObjectBlockLoadTask::~BGSDistantObjectBlockLoadTask | BGSDistantObjectBlock.obj | retail, upstream name already matches, high
BGSDistantObjectBlockLoadTask::~BGSDistantObjectBlockLoadTask()
{
    spMesh = 0;
    spNode = 0;
}

static void RetainDistantObjects(NiStream& stream, NiPointer<NiAVObject>& mesh, NiPointer<NiAVObject>& parent)
{
    NiAVObject* root = stream.GetObjectAt(0);
    if (NiNode* node = root->IsSceneNode())
    {
        parent = root;
        mesh = node->NiNode_GetAtChecked(0u);
    }
    else
        mesh = root;
}

// Preserve the original stack protection for the stream object.
#pragma strict_gs_check(on)
// @fnv 0x006f71e0
// pdb: BGSDistantObjectBlockLoadTask::Run | BGSDistantObjectBlock.obj | retail, vtable slot, high
// pdb locals: pfile, iload, tempMemContext, stream, pobj
void BGSDistantObjectBlockLoadTask::Run()
{
    AutoMemContext mode(
        (MEM_CONTEXT)MEM_CONTEXT_MEM_CONTEXT_LODBUILDINGS, true,
        "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\Distant Terrain System\\BGSDistantObjectBlock.cpp",
        922);
    BSFile* file = GetFile(0, 1);
    const bool canLoad = file || FileFinder::Exist(GetFileName(), nullptr, 6, 1) != FileFinder::NOTFOUND;
    BSStream stream;
    // The two-argument overload consumes the file even if parsing fails.
    if (canLoad && stream.BSStream_Load(GetFileName(), file))
        RetainDistantObjects(stream, spMesh, spNode);
    else if (pBlock->IsHighPriority())
        pBlock->MarkHighPriorityFailed();
}
#pragma strict_gs_check(off)


// @fnv 0x006f5ca0
void BGSDistantObjectBlock::Attach()
{
    if ((!mesh.m_pObject && !stinger.m_pObject) || flag21)
        return;

    RemoveFromGlobalList();
    if (previousMesh.m_pObject)
    {
        if (node.m_pObject)
        {
            owner->pManager->GetLODObjectRoot()->RemoveObject(previousMesh.m_pObject->m_pkParent);
            owner->pManager->GetLODObjectRoot()->AttachChildInAvailableSlot(node.m_pObject, true);
        }
        else
        {
            owner->pManager->GetLODObjectRoot()->RemoveObject(previousMesh.m_pObject);
            owner->pManager->GetLODObjectRoot()->AttachChildInAvailableSlot(mesh.m_pObject, true);
        }
    }
    else if (node.m_pObject || mesh.m_pObject)
        owner->pManager->GetLODObjectRoot()->AttachChildInAvailableSlot(
            node.m_pObject ? node.m_pObject : mesh.m_pObject, true);

    if (stinger.m_pObject)
    {
        if (previousStinger.m_pObject)
            owner->pManager->GetLODObjectRoot()->RemoveObject(previousStinger.m_pObject);
        owner->pManager->GetLODObjectRoot()->AttachChildInAvailableSlot(stinger.m_pObject, true);
    }

    const bool high = IsHighPriority();
    if (previousMesh.m_pObject || previousStinger.m_pObject)
        --(high ? DAT_011d8510 : DAT_011d8514);
    if (mesh.m_pObject || stinger.m_pObject)
        ++(high ? DAT_011d8514 : DAT_011d8510);

    Prepare();
    if ((mesh.m_pObject || stinger.m_pObject) && !IsInGlobalList())
        AddSelfToGlobalList();
    previousMesh = nullptr;
    previousStinger = nullptr;
    flag21 = true;
}

// FUN_006f6250: __thiscall (this in ecx), callee pops 4 bytes (1 stack parameter)
struct FUN_006e5cc0_shell
{
    void __thiscall FUN_006e5cc0(void* apObject);
};

// The shared task header does not yet declare this one-argument member.
struct FUN_006f6250_shell
{
    void BGSDistantObjectBlockLoadTask_GetWaterGeometry(FUN_006e5cc0_shell* apObject);
};

// @fnv 0x006f6250
// src: COMMUNITY 0x006f6250
void FUN_006f6250_shell::BGSDistantObjectBlockLoadTask_GetWaterGeometry(FUN_006e5cc0_shell* apObject)
{
    apObject->FUN_006e5cc0((void*)((char*)this + 0x4c));
}

namespace fnv_006f6270 {
extern char str_0106da18[];

struct VObj
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
};

struct FUN_006e5cc0_shell
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    void FUN_006e5cc0(void* p);
};

struct FUN_00559450_shell
{
    unsigned int unk00;
    unsigned int unk04;
    VObj* Modelloader_GetReferencedThis();
    void AssignTaskReference(BGSDistantObjectBlockLoadTask* p);
};

struct FUN_00404ee0_shell
{
    void FUN_00404eb0(unsigned int a, int b, const char* c, unsigned int d);
    void FUN_00404ee0();
};

struct ScopeLock : FUN_00404ee0_shell
{
    void FUN_00404eb0_unused();
    unsigned int unk00;
    ScopeLock(unsigned int memContext, int overridable, const char* c, unsigned int aiLine);
    __forceinline ~ScopeLock()
    {
        FUN_00404ee0();
    }
};


struct BlockLoader
{
    unsigned int unk00;
    unsigned int m_04;
    unsigned int unk08;
    FUN_006e5cc0_shell m_0c;
    FUN_00559450_shell m_18;
    unsigned char m_20;
    unsigned char m_21;

    void BGSDistantObjectBlock_CreateApocalypseTask(TESWorldSpace* world, int level, short asX, short asY);
};

// @fnv 0x006f6270
// src: COMMUNITY 0x006f6270
void BlockLoader::BGSDistantObjectBlock_CreateApocalypseTask(TESWorldSpace* world, int level, short asX, short asY)
{
    ScopeLock lock(0x24, 1, str_0106da18, 0x240);
    m_0c.FUN_006e5cc0(&m_04);
    m_18.AssignTaskReference(new BGSDistantObjectBlockLoadTask(
        reinterpret_cast<BGSDistantObjectBlock*>(this), world, asX, asY, level, true, true, false));
    m_18.Modelloader_GetReferencedThis()->V8();
    m_20 = 0;
    m_21 = 0;
}
}  // namespace fnv_006f6270

struct S_006f6370_AutoMem
{
    int unk00;
    S_006f6370_AutoMem(int memContext, bool overridable, const char* file, int aiLine);
    ~S_006f6370_AutoMem();
};

struct S_006f6370_Obj
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
};

struct S_006f6370_Ptr
{
    S_006f6370_Obj* unk00;
    operator S_006f6370_Obj*() const;
    S_006f6370_Obj* operator->() const;
    S_006f6370_Ptr& operator=(const S_006f6370_Ptr& other);
    S_006f6370_Ptr& operator=(S_006f6370_Obj* p);
};

struct S_006f6370_Mgr;


struct S_006f6370_Streamer
{
    void BSTaskManager_CancelTask(S_006f6370_Obj* apTask, int apTaskOwner);
};

extern S_006f6370_Streamer* DAT_01202d98;

struct S_006f6370_Mgr
{
    int unk00;
    S_006f6370_Ptr unk04;
    int unk08;
    S_006f6370_Ptr unk0c;
    S_006f6370_Ptr unk10;
    S_006f6370_Ptr unk14;
    S_006f6370_Ptr unk18;
    S_006f6370_Ptr unk1c;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    int unk24;
    int unk28;
    void ResetAndCreateTask(TESWorldSpace* world, int level, short x, short y);
};

// @fnv 0x006f6370
void S_006f6370_Mgr::ResetAndCreateTask(TESWorldSpace* world, int level, short x, short y)
{
    S_006f6370_AutoMem ctx(
        0x24, true,
        "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\Distant Terrain System\\BGSDistantObjectBlock.cpp",
        0x250);
    unk0c = unk04;
    unk14 = unk10;
    if (unk18)
    {
        DAT_01202d98->BSTaskManager_CancelTask(unk18, 0);
        unk18 = 0;
    }
    if (unk1c)
    {
        DAT_01202d98->BSTaskManager_CancelTask(unk1c, 0);
        unk1c = 0;
    }
    unk18 = reinterpret_cast<S_006f6370_Obj*>(new BGSDistantObjectBlockLoadTask(
        reinterpret_cast<BGSDistantObjectBlock*>(this), world, x, y, level,
        PlayerUsesPostApocalypseLOD(g_thePlayer), false, false));
    unk28 = 0;
    unk18->vf20();
    unk20 = 0;
    unk21 = 0;
    unk23 = 0;
    unk22 = 0;
}

namespace fnv_006f6540 {
extern char str_0106da18[];

struct VObj
{
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
};

struct FUN_006e5cc0_shell
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    void FUN_006e5cc0(void* p);
};

struct FUN_00559450_shell
{
    unsigned int unk00;
    unsigned int unk04;
    VObj* Modelloader_GetReferencedThis();
    void AssignTaskReference(BGSDistantObjectBlockLoadTask* p);
};

struct FUN_00404ee0_shell
{
    void FUN_00404eb0(unsigned int a, int b, const char* c, unsigned int d);
    void FUN_00404ee0();
};

struct ScopeLock : FUN_00404ee0_shell
{
    void FUN_00404eb0_unused();
    unsigned int unk00;
    ScopeLock(unsigned int memContext, int overridable, const char* c, unsigned int aiLine);
    __forceinline ~ScopeLock()
    {
        FUN_00404ee0();
    }
};



struct FUN_0044ac40_owner
{
    void BSTaskManager_CancelTask(VObj* apTask, int apTaskOwner);
};
extern FUN_0044ac40_owner* DAT_01202d98;

struct FUN_006f6540_cls
{
    unsigned int unk00;
    unsigned int m_04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned char m_20;
    unsigned char m_21;
    unsigned char m_22;
    unsigned char m_23;
    unsigned int unk24;
    unsigned int m_28;

    void BGSDistantObjectBlock_SwitchToHigh(TESWorldSpace* apWorld, int aiLevel, short asCellX, short asCellY);
};

// @fnv 0x006f6540
// src: COMMUNITY 0x006f6540
// pdb: BGSDistantObjectBlock::SwitchToHigh | BGSDistantObjectBlock.obj | retail, upstream name already matches, high
// pdb params: apWorld, aiLevel, asCellX, asCellY
// pdb locals: tempMemContext
void FUN_006f6540_cls::BGSDistantObjectBlock_SwitchToHigh(TESWorldSpace* apWorld, int aiLevel, short asCellX, short asCellY)
{
    ScopeLock lock(0x24, 1, str_0106da18, 0x272);
    ((FUN_006e5cc0_shell*)&unk0C)->FUN_006e5cc0(&m_04);
    ((FUN_006e5cc0_shell*)&unk14)->FUN_006e5cc0(&unk10);
    if (((FUN_00559450_shell*)&unk18)->Modelloader_GetReferencedThis())
    {
        DAT_01202d98->BSTaskManager_CancelTask(((FUN_00559450_shell*)&unk18)->Modelloader_GetReferencedThis(), 0);
        ((FUN_00559450_shell*)&unk18)->AssignTaskReference(0);
    }
    if (((FUN_00559450_shell*)&unk1C)->Modelloader_GetReferencedThis())
    {
        DAT_01202d98->BSTaskManager_CancelTask(((FUN_00559450_shell*)&unk1C)->Modelloader_GetReferencedThis(), 0);
        ((FUN_00559450_shell*)&unk1C)->AssignTaskReference(0);
    }
    ((FUN_00559450_shell*)&unk18)->AssignTaskReference(new BGSDistantObjectBlockLoadTask(
        reinterpret_cast<BGSDistantObjectBlock*>(this), apWorld, asCellX, asCellY, aiLevel, false, true, false));
    m_28 = 0;
    ((FUN_00559450_shell*)&unk18)->Modelloader_GetReferencedThis()->V8();
    m_20 = 0;
    m_21 = 0;
    m_23 = 1;
    m_22 = 0;
}
}  // namespace fnv_006f6540

// Slot 44 is virtual on the PC. PPLighting may replace the current property;
// other implementations return null. Keep the original dispatch until the
// full BSShaderProperty virtual layout has been recovered.
struct DistantShaderDispatch
{
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual BSShaderProperty* ClarifyShader(NiGeometry* geometry, bool first, bool second);
};

static void SetDistantAlpha(NiAVObject* geometry)
{
    geometry->RemoveProperty(NiProperty::ALPHA);
    auto* alpha = new NiAlphaProperty;
    alpha->SetFlag512(true);
    alpha->NiAlphaProperty_SetAlphaBlending(false);
    alpha->NiAlphaProperty_SetTestRef(0x80);
    alpha->SetTestMode(4);
    geometry->AttachProperty(alpha);
}

static BSShaderProperty* SelectDistantShader(NiGeometry* geometry, BSShaderProperty* shader)
{
    auto* dispatch = reinterpret_cast<DistantShaderDispatch*>(shader);
    if (auto* replacement = dispatch->ClarifyShader(geometry, false, true))
    {
        geometry->RemoveProperty(NiProperty::SHADE);
        geometry->AttachProperty(static_cast<NiObject*>(replacement));
        shader = replacement;
    }
    geometry->m_spShader = BSShaderManager::GetShader(static_cast<unsigned int>(shader->iShader));
    return shader;
}

static void SetDistantGeometryFlags(NiGeometry* geometry)
{
    geometry->NiGeometry_GetModelData()->SetByteAtOffset38(static_cast<unsigned char>(0));
    geometry->NiGeometry_GetModelData()->SetDataConsistency(NiGeometryData::STATIC);
    geometry->NiGeometry_GetModelData()->SetCompressFlags(static_cast<unsigned char>(1));
}

NiRenderer* __cdecl NiXenonRenderer_GetRenderer();

static void PrecacheDistantGeometry(NiGeometry* geometry, BSShaderProperty* shader)
{
    auto* material = static_cast<BSShader*>(geometry->m_spShader);
    NiXenonRenderer_GetRenderer()->PrecacheGeometry(geometry, 0, 0,
        material->GetShaderDeclaration(geometry, shader));
}

// @fnv 0x006f66e0
// pdb: BGSDistantObjectBlock::Prepare | BGSDistantObjectBlock.obj | debug, object-file gap fill, medium
// pdb locals: bprepare, bprepareStinger, pnewbssprop, palpha, pshadeProp, foo
void BGSDistantObjectBlock::Prepare()
{
    const bool rebuildMesh = !flag22 || (mesh.m_pObject && previousMesh.m_pObject &&
        mesh.m_pObject != previousMesh.m_pObject);
    const bool rebuildStinger = !flag22 || (stinger.m_pObject && previousStinger.m_pObject &&
        stinger.m_pObject != previousStinger.m_pObject);
    if (rebuildMesh && mesh.m_pObject)
    {
        auto* geometry = static_cast<NiGeometry*>(mesh.m_pObject);
        SetDistantAlpha(geometry);
        auto* shader = static_cast<BSShaderProperty*>(geometry->GetProperty(NiProperty::SHADE));
        shader->SetFlag(0x22, true);
        shader->SetFlag(0x21, false);
        shader->SetFlag(0, false);
        shader = SelectDistantShader(geometry, shader);
        NiUpdateData update(0.0f, false, false);
        geometry->UpdateProperties();
        geometry->Update(update);
        owner->BGSTerrainNode_UpdateBlockVisibility(false);
        SetDistantGeometryFlags(geometry);
        PrecacheDistantGeometry(geometry, shader);
        NiXenonRenderer_GetRenderer()->NiDX9Renderer_PerformPrecache();
        flag22 = true;
    }
    if (rebuildStinger && stinger.m_pObject)
    {
        PrepareStingerObject(stinger.m_pObject);
        NiXenonRenderer_GetRenderer()->NiDX9Renderer_PerformPrecache();
        flag22 = true;
    }
}

// @fnv 0x006f6a90
// pdb: BGSDistantObjectBlock::PrepareStingerObject | BGSDistantObjectBlock.obj | debug, object-file gap fill, medium
// pdb params: apGeom
// pdb locals: pNode, child_iter, pLightProp, palpha, pGeom, pshadeProp, foo, pnewbssprop
void BGSDistantObjectBlock::PrepareStingerObject(NiAVObject* object)
{
    if (!object)
        return;
    if (object->IsSceneNode())
    {
        NiNode* node = object->IsSceneNode();
        for (unsigned int i = 0; i < node->NiNode_GetChildCount(); ++i)
            PrepareStingerObject(node->NiNode_GetAtChecked(i));
    }
    else
    {
        auto* geometry = object->IsGeometry();
        // The stinger looks up shade twice, both times before replacing alpha.
        geometry->GetProperty(NiProperty::SHADE);
        auto* shader = static_cast<BSShaderProperty*>(geometry->GetProperty(NiProperty::SHADE));
        SetDistantAlpha(geometry);
        shader->SetFlag(0x22, true);
        shader->SetFlag(0x37, true);
        shader = SelectDistantShader(geometry, shader);
        NiUpdateData update(0.0f, false, false);
        geometry->UpdateProperties();
        geometry->Update(update);
        owner->BGSTerrainNode_UpdateBlockVisibility(false);
        SetDistantGeometryFlags(geometry);
        PrecacheDistantGeometry(geometry, shader);
    }
}

// @fnv 0x006f6d10
BGSDistantObjectBlockLoadTask::BGSDistantObjectBlockLoadTask(
    BGSDistantObjectBlock* block, TESWorldSpace* world, int x, int y, int level,
    bool postApocalypse, bool highPriority, bool stingerVersion)
    : QueuedFileEntry(3), bFadeQueuedCur(false), iX(x), iY(y), iLevel(level), pBlock(block), pWorldSpace(world),
      spMesh(0), spNode(0), bCanceled(0), bSkipLoad(stingerVersion)
{
    char path[260];
    const short cellX = static_cast<short>(x);
    const short cellY = static_cast<short>(y);
    if (stingerVersion)
    {
        if (highPriority)
            BGSDistantObjectBlock_BuildStingerBlockFileNameHighPriority(path, world, level, cellX, cellY);
        else
            BGSDistantObjectBlock_BuildStingerBlockFileName(path, world, level, cellX, cellY);
    }
    else
    {
        const bool alternate = postApocalypse || PlayerUsesPostApocalypseLOD(g_thePlayer);
        if (highPriority)
            BGSDistantObjectBlock_BuildBlockFileNameHighPriority(path, world, level, cellX, cellY);
        else if (alternate)
        {
            BGSDistantObjectBlock_BuildBlockFileNamePA(path, world, level, cellX, cellY);
            if (FileFinder::Exist(path, nullptr, 0, 0xffffffffu) == FileFinder::NOTFOUND)
                BGSDistantObjectBlock_BuildBlockFileName(path, world, level, cellX, cellY);
        }
        else
            BGSDistantObjectBlock_BuildBlockFileName(path, world, level, cellX, cellY);
    }
    SetFileName_00c3cee0(path + 5);
    LookupFileEntryByArchive(0);
}

#include "../../../include/ModelLoader.h"

// @fnv 0x006f7070
// pdb: BGSDistantObjectBlockLoadTask::QueueMe | BGSDistantObjectBlock.obj | retail, vtable slot, high
// pdb locals: pdiffuseTextureFileName, pnormalTextureFileName
void BGSDistantObjectBlockLoadTask::DispatchToManager()
{
    char acFirstPath[260];
    char acSecondPath3[260];
    if (!bSkipLoad)
    {
        BGSDistantObjectBlock_BuildBlockDiffuseTextureFileName(acFirstPath, pWorldSpace);
        g_modelLoader->QueueTexture(acFirstPath, IOTask_GetIOTaskPriority(), this);
        BGSDistantObjectBlock_BuildBlockNormalTextureFileName(acSecondPath3, pWorldSpace);
        g_modelLoader->QueueTexture(acSecondPath3, IOTask_GetIOTaskPriority(), this);
    }
    bFadeQueuedCur = true;
    OnChildCompletion();
}

// The retail warning routine ignores its diagnostic arguments.
int __cdecl Warning_005b5e40();

// @fnv 0x006f73d0
void BGSDistantObjectBlockLoadTask::Finish()
{
    if (!spMesh.m_pObject)
    {
        if (!bCanceled && pBlock)
            pBlock->UpdateReferences(false);
        return;
    }
    if (bCanceled)
    {
        spMesh = nullptr;
        spNode = nullptr;
        return;
    }
    pBlock->UpdateReferences(true);
    pBlock->owner->pManager->bNeedsImmediateUpdate = true;
    if (!spMesh->IsSegmentedTriShape())
        Warning_005b5e40();
}
