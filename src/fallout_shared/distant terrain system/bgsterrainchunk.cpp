
// src/fallout_shared/distant terrain system/bgsterrainchunk.cpp - unit created 2026-10-16 from the whole-binary attribution (360 source path: d:/_fallout3/platforms/common/code/fallout shared/distant terrain system/bgsterrainchunk.cpp).
// Functions are listed by their @fnv annotations; compile flags inferred from the PC code.

#define FNV64_NIPOINTER_INLINE_BODIES
#include "../../../include/BGSTerrainChunk.h"
#include "../../../include/BGSTerrainChunkList.h"
#include "../../../include/BGSTerrainManager.h"
#include "../../../include/BGSTerrainNode.h"
#include "../../../include/BSSegmentedTriShape.h"
#include "../../../include/TESWorldSpace.h"
#include <cstdio>
#include "../../../include/BSMultiBound.h"
#include "../../../include/GO.h"
#include "../../../include/IOManager.h"
#include "../../../include/IOTask.h"
#include "../../../include/NiAVObject.h"
#include "../../../include/NiNode.h"
#include "../../../include/NiFixedString.h"
#include "../../../include/NiGeometry.h"
#include "../../../include/NiGeometryData.h"
#include "../../../include/NiProperty.h"
#include "../../../include/BSShaderProperty.h"
#include "../../../include/BSShader.h"
#include "../../../include/NiDX9ShaderDeclaration.h"
#include "../../../include/NiRenderer.h"
#include "../../../include/BGSDistantObjectBlockLoadTask.h"
#include "../../../include/ModelLoader.h"
#include "../../../include/NiPoint3.h"
// In-class bodies of the former Point stand-in.
__forceinline NiPoint3::NiPoint3(float px, float py, float pz) : x(px), y(py), z(pz)
{}
inline NiPoint3 NiPoint3::operator-() const
{
    return NiPoint3(-x, -y, -z);
}
__forceinline NiPoint3 NiPoint3::operator*(float scalar) const
{
    return NiPoint3(scalar * x, scalar * y, scalar * z);
}
__forceinline NiPoint3 NiPoint3::operator/(float scalar) const
{
    float inverse = 1.0f / scalar;
    return NiPoint3(x * inverse, y * inverse, z * inverse);
}
inline bool NiPoint3::operator==(const NiPoint3& other) const
{
    return other.x == x && other.y == y && other.z == z;
}
#include "../../../include/QueuedFile.h"
#include "../../../include/QueuedFileEntry.h"

// @fnv 0x006fa840
bool BGSTerrainNode::IsSplit() const
{
    return m_bNodeInitialized;
}

// @fnv 0x006fb150
bool BGSTerrainNode::IsPersistent() const
{
    return m_bPersistent;
}

// @fnv 0x006fb6e0
void BGSTerrainChunk::Hide()
{
    if (terrain.m_pObject)
        terrain->SetAppCulled(true);
    if (water.m_pObject)
        water->SetAppCulled(true);
    if (reflectiveWater.m_pObject)
        reflectiveWater->SetAppCulled(true);
}

// This terrain property operation is not declared on the shared NiProperty base.
// Keep its declaration here without duplicating any shared class layout.
struct TerrainChunkProperty : NiProperty
{
    void BSShaderPPLightingProperty_SetLODTexParams(float a, float b, float c);
};

// Stores the three float arguments at offsets 0xf0, 0xf4 and 0xf8 of this object.
// @fnv 0x006fb940
// src: COMMUNITY 0x006fb940
void TerrainChunkProperty::BSShaderPPLightingProperty_SetLODTexParams(float a, float b, float c)
{
    *(float*)((char*)this + 0xf0) = a;
    *(float*)((char*)this + 0xf4) = b;
    *(float*)((char*)this + 0xf8) = c;
}

// Formats the chunk's X, Y and level into apDescription using sprintf_s and returns true.
// @fnv 0x006fc400
// src: XBOX_PDB 0x006fc400
// pdb: BGSTerrainChunkLoadTask::GetDescription | BGSTerrainChunk.obj | retail, string-set bridge, high
// pdb params: apDescription, aiBufferSize
bool BGSTerrainChunkLoadTask::GetDescription(char* apDescription, unsigned int aiBufferSize)
{
    sprintf_s(apDescription, aiBufferSize, "Terrain LOD Task for chunk ( %i, %i ) at level ( %i )", this->iX, this->iY,
               this->iLevel);
    return true;
}

// @fnv 0x006fd1a0
void BGSTerrainManager::ShowMinimumDetail()
{
    BGSTerrainChunk::ShowMinimumDetail();
}

// The PC function builds the mesh path; the task constructor calls it at 0x006fb980.
// @fnv 0x006faad0
void BGSTerrainChunk_BuildChunkFileName(char* output, TESWorldSpace* world, int level, short cellX, short cellY)
{
    sprintf_s(output, 0x104, "Data\\Meshes\\Landscape\\LOD\\%s\\%s.Level%i.X%i.Y%i.NIF",
              world->GetName(), world->GetName(), level, cellX, cellY);
}

// Formats a landscape LOD normal-map .dds path from a2's string, level a3 and coordinates a4/a5 into buffer a1.
// @fnv 0x006fab70
// src: XBOX_DEBUG_PDB 0x006fab70
// pdb: BGSTerrainChunk::BuildChunkNormalTextureFileName | BGSTerrainChunk.obj | debug, unique string literal, high
// pdb params: apOutput, apWorld, aiLevel, asCellX, asCellY
void __cdecl BGSTerrainChunk_BuildChunkNormalTextureFileName(char* apOutput, TESWorldSpace* apWorld, int aiLevel, short asCellX, short asCellY)
{
    std::sprintf(apOutput, "Data\\Textures\\Landscape\\LOD\\%s\\Normals\\%s.n.Level%i.X%i.Y%i.dds", apWorld->GetName(),
             apWorld->GetName(), aiLevel, asCellX, asCellY);
}

// @fnv 0x006fb760
void BGSTerrainChunk::Show()
{
    if (terrain.m_pObject)
        terrain->SetAppCulled(false);
    if (water.m_pObject)
        water->SetAppCulled(false);
    if (reflectiveWater.m_pObject)
        reflectiveWater->SetAppCulled(false);
}

// @fnv 0x006fbcd0
// pdb: BGSTerrainChunkLoadTask::Cancel | BGSTerrainChunk.obj | debug, vtable slot, medium
// pdb params: aePreviousState, apTaskOwner
void BGSTerrainChunkLoadTask::Cancel(BS_TASK_STATE previous, void* taskOwner)
{
    bCanceled = true;
    QueuedFile::Cancel(previous, taskOwner);
}

// @fnv 0x006fbfe0
unsigned int BSSegmentedTriShape::GetSegmentCount() const
{
    return singleSegment ? 1u : segmentCount;
}

extern IOManager* DAT_01202d98;

// PC 006F7140 is shared by the two LOD vtables. Cached children can finish
// synchronously while dispatch is still adding their siblings.
static void FinishLODChildren(QueuedFile& task, bool dispatched)
{
    if (!task.GetAllChildrenFinished() || !dispatched)
        return;
    if (task.eState == BS_TASK_STATE_PENDING)
        DAT_01202d98->AddTask(&task);
    else
        task.QueuedFile::OnChildCompletion();
}

// @fnv 0x006f7140
void BGSTerrainChunkLoadTask::OnChildCompletion()
{
    FinishLODChildren(*this, unk30);
}

void BGSDistantObjectBlockLoadTask::OnChildCompletion()
{
    FinishLODChildren(*this, bFadeQueuedCur);
}

// Formats a landscape LOD diffuse texture path from the object's string, level, and X/Y coordinates into buf.
// @fnv 0x006fab20
// src: XBOX_DEBUG_PDB 0x006fab20
// pdb: BGSTerrainChunk::BuildChunkDiffuseTextureFileName | BGSTerrainChunk.obj | debug, unique string literal, high
// pdb params: apOutput, apWorld, aiLevel, asCellX, asCellY
void __cdecl BGSTerrainChunk_BuildChunkDiffuseTextureFileName(char* apOutput, TESWorldSpace* apWorld, int aiLevel, short asCellX, short asCellY)
{
    std::sprintf(apOutput, "Data\\Textures\\Landscape\\LOD\\%s\\Diffuse\\%s.n.Level%i.X%i.Y%i.dds", apWorld->GetName(),
             apWorld->GetName(), aiLevel, asCellX, asCellY);
}

// @fnv 0x006fb640
void BGSTerrainChunk::ShowNormalDetail()
{
    for (auto* link = &g_011d8624; link && !link->IsEmpty(); link = link->GetNext())
    {
        auto* chunk = link->GetItem();
        auto* node = chunk->owner;
        if (node->IsPersistent() && node->IsSplit() && node->BGSTerrainNode_CheckMeshSolidUnderMe(false))
            chunk->Hide();
        else
            chunk->Show();
    }
}

// Builds diffuse and normal texture file names from the chunk's level and coordinates, queues both with g_modelLoader, sets a flag at offset 0x30 and calls f10.
// @fnv 0x006fbbd0
// pdb: BGSTerrainChunkLoadTask::QueueMe | BGSTerrainChunk.obj | retail, vtable slot, high
// pdb locals: pdiffuseTextureFileName, pnormalTextureFileName
void BGSTerrainChunkLoadTask::DispatchToManager()
{
    char pdiffuseTextureFileName[260];
    char pnormalTextureFileName[260];

    BGSTerrainChunk_BuildChunkDiffuseTextureFileName(
        pdiffuseTextureFileName,
        world, iLevel, static_cast<short>(iX), static_cast<short>(iY));

    g_modelLoader->QueueTexture(pdiffuseTextureFileName, IOTask_GetIOTaskPriority(), this);

    BGSTerrainChunk_BuildChunkNormalTextureFileName(
        pnormalTextureFileName,
        world, iLevel, static_cast<short>(iX), static_cast<short>(iY));

    g_modelLoader->QueueTexture(pnormalTextureFileName, IOTask_GetIOTaskPriority(), this);

    unk30 = true;

    OnChildCompletion();
}

// @fnv 0x006fbb10
// pdb: BGSTerrainChunkLoadTask::~BGSTerrainChunkLoadTask | BGSTerrainChunk.obj | retail, upstream name already matches, high
BGSTerrainChunkLoadTask::~BGSTerrainChunkLoadTask()
{
    terrain = nullptr;
    water = nullptr;
    reflectiveWater = nullptr;
}

// PC 011D85EC counts attached chunks; both attach and teardown use a dword.
int DAT_011d85ec = 0;
struct FUN_0043d410
{
    int a, b, c;
    FUN_0043d410(float, bool, bool);
};
struct TESObjectDoorController
{
    static void* operator new(size_t);
    static void operator delete(void*, size_t);
};
struct Obj006fac;
struct Ref006fac
{
    Obj006fac* Modelloader_GetReferencedThis();
    void FUN_0066b0d0(void*);
    int data;
};
struct Obj006fac
{
    Obj006fac* Modelloader_GetReferencedThis();
    Obj006fac* BGSTerrainManager_GetLODLandRoot();
    Obj006fac* FUN_006629f0();
    Obj006fac* NiObjectNET_GetControllers();
    NiPoint3& GetOffsetC();
    NiPoint3& FUN_00500940();
    float GetFieldCC();
    void FUN_00439920(void*);
    void UpdateProperties();
    void NiAVObject_Update(const FUN_0043d410&);
    unsigned char GetByteAtOffset5C();
    unsigned char GetByteAt5D();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void attach(Obj006fac*, int);
};
struct FUN_00c37ec0 : TESObjectDoorController
{
    int pad[8];
    FUN_00c37ec0();
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void position(const NiPoint3&);
    void BSMultiBound_SetHalfExtents(const NiPoint3&);
};
struct FUN_00c46970 : TESObjectDoorController
{
    int pad[45];
    FUN_00c46970();
};
struct Target006fac
{
    Obj006fac* root;
    Ref006fac r4, r8, rc, r10, r14, r18;
    int p1c, p20, p24;
    unsigned char enabled, done;
    void BGSTerrainChunk_Attach();
    Obj006fac* Modelloader_GetReferencedThis();
    void UpdateWaterReferences(int);
    void AddSelfToList();
    void BGSTerrainChunk_Hide();
};
// @fnv 0x006facb0
// src: COMMUNITY 0x006facb0
// pdb: BGSTerrainChunk::Attach | BGSTerrainChunk.obj | retail, upstream name already matches, high
// pdb locals: foobar, bar, pwaterMB, he, pbound, c, pMB
void Target006fac::BGSTerrainChunk_Attach()
{
    if (enabled && !done)
    {
        FUN_00c37ec0* p = 0;
        ++DAT_011d85ec;
        if (r10.Modelloader_GetReferencedThis())
        {
            Modelloader_GetReferencedThis()->Modelloader_GetReferencedThis()->BGSTerrainManager_GetLODLandRoot()->attach(r10.Modelloader_GetReferencedThis(), 1);
            Obj006fac* i = r10.Modelloader_GetReferencedThis()->FUN_006629f0()->NiObjectNET_GetControllers();
            NiPoint3 s = i->GetOffsetC();
            NiPoint3 eb = i->FUN_00500940();
            BSMultiBound* f;
            p = new FUN_00c37ec0;
            s.z = root->Modelloader_GetReferencedThis()->Modelloader_GetReferencedThis()->GetFieldCC();
            eb.z = 0.0f;
            p->position(s);
            p->BSMultiBound_SetHalfExtents(eb);
            r14.FUN_0066b0d0(new FUN_00c46970);
            f = new BSMultiBound;
            f->BSMultiBound_SetShape(p);
            r14.Modelloader_GetReferencedThis()->FUN_00439920(f);
            p = new FUN_00c37ec0;
            s.z = root->Modelloader_GetReferencedThis()->Modelloader_GetReferencedThis()->GetFieldCC();
            eb.z = 0.0f;
            p->position(s);
            p->BSMultiBound_SetHalfExtents(eb);
            r18.FUN_0066b0d0(new FUN_00c46970);
            f = new BSMultiBound;
            f->BSMultiBound_SetShape(p);
            r18.Modelloader_GetReferencedThis()->FUN_00439920(f);
        }
        else
        {
            Modelloader_GetReferencedThis()->Modelloader_GetReferencedThis()->BGSTerrainManager_GetLODLandRoot()->attach(r4.Modelloader_GetReferencedThis(), 1);
        }
        r4.Modelloader_GetReferencedThis()->UpdateProperties();
        FUN_0043d410 a(0.0f, false, false);
        r4.Modelloader_GetReferencedThis()->NiAVObject_Update(a);
        UpdateWaterReferences(0);
        FUN_0043d410 h(0.0f, false, false);
        Modelloader_GetReferencedThis()->Modelloader_GetReferencedThis()->BGSTerrainManager_GetLODLandRoot()->NiAVObject_Update(h);
        reinterpret_cast<BGSTerrainChunk*>(this)->Prepare();
        AddSelfToList();
        done = 1;
        if (root->GetByteAtOffset5C() && root->GetByteAt5D())
            BGSTerrainChunk_Hide();
    }
}

// @fnv 0x006fb5d0
void BGSTerrainChunk::ShowMinimumDetail()
{
    for (auto* link = &g_011d8624; link && !link->IsEmpty(); link = link->GetNext())
    {
        auto* chunk = link->GetItem();
        if (chunk->owner->IsPersistent())
            chunk->Show();
        else
            chunk->Hide();
    }
}

class NiNode;

void __cdecl FUN_00b57e30(NiGeometry*, int, int);
NiRenderer* NiXenonRenderer_GetRenderer();

// @fnv 0x006fb7e0
void BGSTerrainChunk::Prepare()
{
    if (prepared || !terrain.m_pObject)
        return;

    auto* geometry = static_cast<NiGeometry*>(terrain.m_pObject);
    auto* property = static_cast<BSShaderProperty*>(geometry->GetProperty(NiProperty::SHADE));
    property->SetFlag(0x21, true);
    reinterpret_cast<TerrainChunkProperty*>(property)->BSShaderPPLightingProperty_SetLODTexParams(0.0f, 0.0f, 1.0f);
    FUN_00b57e30(geometry, 0, 0);
    shader = property;
    geometry->NiGeometry_GetModelData()->SetByteAtOffset38(static_cast<unsigned char>(0));
    geometry->NiGeometry_GetModelData()->SetDataConsistency(NiGeometryData::STATIC);
    geometry->NiGeometry_GetModelData()->SetCompressFlags(static_cast<unsigned char>(1));
    auto* material = static_cast<BSShader*>(geometry->m_spShader);
    NiXenonRenderer_GetRenderer()->PrecacheGeometry(geometry, 0, 0,
        material->GetShaderDeclaration(geometry, property));
    NiXenonRenderer_GetRenderer()->NiDX9Renderer_PerformPrecache();
    prepared = true;
}

// @fnv 0x006fc020
void BGSTerrainChunkLoadTask::Finish()
{
    if (!terrain.m_pObject)
        return;
    if (bCanceled)
    {
        terrain = nullptr;
        water = nullptr;
        reflectiveWater = nullptr;
        return;
    }

    const auto name = [this](NiAVObject* object, const char* format) {
        char buffer[260];
        std::sprintf(buffer, static_cast<const char*>(NiFixedString(format)), iLevel, iX, iY,
                     iX + iLevel - 1, iY + iLevel - 1);
        object->SetName(NiFixedString(static_cast<const char*>(buffer)));
    };
    name(terrain.m_pObject, "Terrain LOD | Level %i | Cells (%i,%i)-(%i,%i)");
    if (water.m_pObject)
        name(water.m_pObject, "Water LOD | Level %i | Cells (%i,%i)-(%i,%i)");
    if (reflectiveWater.m_pObject)
        name(reflectiveWater.m_pObject, "Water LOD w/ refl.) | Level %i | Cells (%i,%i)-(%i,%i)");
    owner->OnLoadFinished();
}

struct E14
{
    virtual void v0(), v1(), v2(), v3(), v4();
    virtual void* F14();
};
struct C43
{
    E14* FUN_0043b4a0();
};
struct Ec
{
    virtual void v0(), v1(), v2();
    virtual C43* Fc(int a);
};
struct E1d0
{
    virtual void v0(), v1(), v2(), v3(), v4(), v5(), v6(), v7(), v8(), v9(), v10(), v11(), v12(), v13(), v14(), v15(),
        v16(), v17(), v18(), v19(), v20(), v21(), v22(), v23(), v24(), v25(), v26(), v27(), v28(), v29(), v30(), v31(),
        v32(), v33(), v34(), v35(), v36(), v37(), v38(), v39(), v40(), v41(), v42(), v43(), v44(), v45(), v46(), v47(),
        v48(), v49(), v50(), v51(), v52(), v53(), v54(), v55(), v56(), v57(), v58(), v59(), v60(), v61(), v62(), v63(),
        v64(), v65(), v66(), v67(), v68(), v69(), v70(), v71(), v72(), v73(), v74(), v75(), v76(), v77(), v78(), v79(),
        v80(), v81(), v82(), v83(), v84(), v85(), v86(), v87(), v88(), v89(), v90(), v91(), v92(), v93(), v94(), v95(),
        v96(), v97(), v98(), v99(), v100(), v101(), v102(), v103(), v104(), v105(), v106(), v107(), v108(), v109(),
        v110(), v111(), v112(), v113(), v114(), v115();
    virtual Ec* F1d0();
};
struct R4e
{
    E1d0* CreateWaterReference();
};
struct TaskX
{
    void ResetRecordSelection();
};
struct Q28
{
    virtual void v0(), v1(), v2(), v3(), v4(), v5(), v6(), v7(), v8(), v9();
    virtual TaskX* F28();
};
struct PQ
{
    void* p;
    Q28* Modelloader_GetReferencedThis();
};
struct G3
{
};
struct G2
{
    G3* Modelloader_GetReferencedThis();
    int NiObjectNET_GetControllers();
};
struct G1
{
    G2* Modelloader_GetReferencedThis();
};
struct G0
{
    void* p;
    G1* Modelloader_GetReferencedThis();
};
struct PS
{
    void* p;
    void* Modelloader_GetReferencedThis();
    void FUN_0066b0d0(void* p);
};
struct MgrX
{
    R4e* DetailedActorPathHandler_GetCurrentNodeIndex(Q28* a, G3* b, int c, void* d, int e);
};
extern MgrX* g_pkMgr;
bool DAT_0119f154 = true;
class SelfX
{
  public:
    G0 m0;
    int m4;
    PQ m8;
    PQ mc;
    int m10;
    PS m14;
    PS m18;
    E1d0* m1c;
    E1d0* m20;
    void UpdateWaterReferences(bool bForce);
};
// If LOD water is enabled or bForce is set, recreate m20 and m1c water references via g_pkMgr, update m18 and m14, and reset record selection on mc and m8.
// @fnv 0x006fb170
// pdb: BGSTerrainChunk::AddWaterToSystem | BGSTerrainChunk.obj | retail, object-file run extension, low
// pdb params: abForce
void SelfX::UpdateWaterReferences(bool bForce)
{
    if (DAT_0119f154 || bForce)
    {
        if (mc.Modelloader_GetReferencedThis())
        {
            m20 = g_pkMgr
                      ->DetailedActorPathHandler_GetCurrentNodeIndex(mc.Modelloader_GetReferencedThis(), m0.Modelloader_GetReferencedThis()->Modelloader_GetReferencedThis()->Modelloader_GetReferencedThis(),
                                     m0.Modelloader_GetReferencedThis()->Modelloader_GetReferencedThis()->NiObjectNET_GetControllers(), m18.Modelloader_GetReferencedThis(), 1)
                      ->CreateWaterReference();
            m18.FUN_0066b0d0(0);
            if (m20)
                m18.FUN_0066b0d0(m20->F1d0()->Fc(0)->FUN_0043b4a0()->F14());
            if (mc.Modelloader_GetReferencedThis()->F28())
                mc.Modelloader_GetReferencedThis()->F28()->ResetRecordSelection();
        }
        if (m8.Modelloader_GetReferencedThis())
        {
            m1c = g_pkMgr
                      ->DetailedActorPathHandler_GetCurrentNodeIndex(m8.Modelloader_GetReferencedThis(), m0.Modelloader_GetReferencedThis()->Modelloader_GetReferencedThis()->Modelloader_GetReferencedThis(),
                                     m0.Modelloader_GetReferencedThis()->Modelloader_GetReferencedThis()->NiObjectNET_GetControllers(), m14.Modelloader_GetReferencedThis(), 0)
                      ->CreateWaterReference();
            m14.FUN_0066b0d0(0);
            if (m1c)
                m14.FUN_0066b0d0(m1c->F1d0()->Fc(0)->FUN_0043b4a0()->F14());
            if (m8.Modelloader_GetReferencedThis()->F28())
                m8.Modelloader_GetReferencedThis()->F28()->ResetRecordSelection();
        }
    }
}

struct ObjB
{
    short FUN_0047d3f0();
    short FUN_004a8ae0();
    int FUN_00726070();
};
struct ObjC
{
    int FUN_00441110();
    ObjC* FUN_00a59d30(int);
    int GetElement(int);
    int GetFltValue(int);
};
struct Sub4
{
    ObjC* Modelloader_GetReferencedThis();
};
struct Cls6fabc0
{
    ObjB* m_iWordAt00;
    Sub4 m_iWordAt04;
    int BGSTerrainChunk_GetTexture(int aTexType);
};

extern int NiShadeProperty_GetType();
extern "C" int DAT_0106e180;
int __cdecl Warning_005b5e40(void*, int, int, int);

// @fnv 0x006fabc0
// src: XBOX_PDB 0x006fabc0
// pdb: BGSTerrainChunk::GetTexture | BGSTerrainChunk.obj | retail, upstream name already matches, high
// pdb params: aTexType
// pdb locals: ptex, psp, pplp
int Cls6fabc0::BGSTerrainChunk_GetTexture(int aTexType)
{
    int result = 0;
    if (m_iWordAt04.Modelloader_GetReferencedThis())
    {
        ObjC* q = m_iWordAt04.Modelloader_GetReferencedThis()->FUN_00a59d30(NiShadeProperty_GetType());
        ObjC* p = (q == 0 ? 0 : (q->FUN_00441110() >= 8 && q->FUN_00441110() <= 0xc)) ? q : 0;
        if (p)
        {
            if (aTexType == 0)
            {
                result = p->GetElement(0);
            }
            else
            {
                result = p->GetFltValue(0);
            }
        }
        else
        {
            Warning_005b5e40(&DAT_0106e180, m_iWordAt00->FUN_00726070(), m_iWordAt00->FUN_004a8ae0(), m_iWordAt00->FUN_0047d3f0());
        }
    }
    return result;
}

namespace detach6fb {
struct D6Object
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual ~D6Object();
};
struct D6Child
{
    int unk00;
};
struct D6Node
{
    virtual void v000();
    virtual void v004();
    virtual void v008();
    virtual void v00c();
    virtual void v010();
    virtual void v014();
    virtual void v018();
    virtual void v01c();
    virtual void v020();
    virtual void v024();
    virtual void v028();
    virtual void v02c();
    virtual void v030();
    virtual void v034();
    virtual void v038();
    virtual void v03c();
    virtual void v040();
    virtual void v044();
    virtual void v048();
    virtual void v04c();
    virtual void v050();
    virtual void v054();
    virtual void v058();
    virtual void v05c();
    virtual void v060();
    virtual void v064();
    virtual void v068();
    virtual void v06c();
    virtual void v070();
    virtual void v074();
    virtual void v078();
    virtual void v07c();
    virtual void v080();
    virtual void v084();
    virtual void v088();
    virtual void v08c();
    virtual void v090();
    virtual void v094();
    virtual void v098();
    virtual void v09c();
    virtual void v0a0();
    virtual void v0a4();
    virtual void v0a8();
    virtual void v0ac();
    virtual void v0b0();
    virtual void v0b4();
    virtual void v0b8();
    virtual void v0bc();
    virtual void v0c0();
    virtual void v0c4();
    virtual void v0c8();
    virtual void v0cc();
    virtual void v0d0();
    virtual void v0d4();
    virtual void v0d8();
    virtual void v0dc();
    virtual void v0e0();
    virtual void v0e4();
    virtual void InsertChild(D6Child* child);
};
struct D6Root;
struct D6Ref
{
    D6Root* Modelloader_GetReferencedThis();
    D6Node* NiObjectNET_GetControllers();
};
struct D6Owner
{
    D6Ref* Modelloader_GetReferencedThis();
};
struct D6ChildPtr
{
    D6Child* p;
    D6Child* Modelloader_GetReferencedThis();
};
struct D6Queue
{
    void DetachRef(D6Object* object, D6Root* root, D6Node* node);
};
struct D6Manager
{
    D6Queue* DetailedActorPathHandler_GetCurrentNodeIndex();
};
struct D6Detacher
{
    D6Owner* pOwner;
    int unk04;
    D6ChildPtr kChildA;
    D6ChildPtr kChildB;
    int unk10;
    D6ChildPtr kAttachA;
    D6ChildPtr kAttachB;
    D6Object* pObjectA;
    D6Object* pObjectB;
    D6Owner* Modelloader_GetReferencedThis();
    void BGSTerrainChunk_RemoveWaterFromSystem(bool abForce);
};
}
using namespace detach6fb;
extern D6Manager* DAT_011dea10;

// Detaches and deletes pObjectA and pObjectB from the owner node, reattaching their children, when the global flag or force is set.
// @fnv 0x006fb3d0
// src: COMMUNITY 0x006fb3d0
// pdb: BGSTerrainChunk::RemoveWaterFromSystem | BGSTerrainChunk.obj | retail, upstream name already matches, high
// pdb params: abForce
void D6Detacher::BGSTerrainChunk_RemoveWaterFromSystem(bool abForce)
{
    if (DAT_0119f154 || abForce)
    {
        if (kChildA.Modelloader_GetReferencedThis() && pObjectA)
        {
            if (DAT_011dea10->DetailedActorPathHandler_GetCurrentNodeIndex())
            {
                DAT_011dea10->DetailedActorPathHandler_GetCurrentNodeIndex()->DetachRef(pObjectA, pOwner->Modelloader_GetReferencedThis()->Modelloader_GetReferencedThis(),
                                                        pOwner->Modelloader_GetReferencedThis()->NiObjectNET_GetControllers());
            }
            if (kAttachA.Modelloader_GetReferencedThis())
            {
                Modelloader_GetReferencedThis()->Modelloader_GetReferencedThis()->NiObjectNET_GetControllers()->InsertChild(kAttachA.Modelloader_GetReferencedThis());
            }
            delete pObjectA;
            pObjectA = 0;
        }
        if (kChildB.Modelloader_GetReferencedThis() && pObjectB)
        {
            if (DAT_011dea10->DetailedActorPathHandler_GetCurrentNodeIndex())
            {
                DAT_011dea10->DetailedActorPathHandler_GetCurrentNodeIndex()->DetachRef(pObjectB, pOwner->Modelloader_GetReferencedThis()->Modelloader_GetReferencedThis(),
                                                        pOwner->Modelloader_GetReferencedThis()->NiObjectNET_GetControllers());
            }
            if (kAttachB.Modelloader_GetReferencedThis())
            {
                Modelloader_GetReferencedThis()->Modelloader_GetReferencedThis()->NiObjectNET_GetControllers()->InsertChild(kAttachB.Modelloader_GetReferencedThis());
            }
            delete pObjectB;
            pObjectB = 0;
        }
    }
}
