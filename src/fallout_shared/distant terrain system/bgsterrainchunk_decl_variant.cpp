#define FNV64_NIPOINTER_INLINE_BODIES
#include "../../../include/BSMultiBound.h"
#include "../../../include/BGSTerrainChunkLoadTask.h"
#include "../../../include/NiGeometry.h"
#include "../../../include/NiGeometryData.h"
#include "../../../include/QueuedFile.h"
#include "../../../include/QueuedFileEntry.h"
#include "../../../include/GO.h"
#include "../../../include/IOManager.h"
#include "../../../include/IOTask.h"
#include "../../../include/NiFixedString.h"
#include "../../../include/NiProperty.h"
#include "../../../include/NiPoint3.h"
#include "../../../include/NiTPointerMap.h"
#include "../../../include/NiRenderer.h"

// src/fallout_shared/distant terrain system/bgsterrainchunk_decl_variant.cpp - declaration variant unit created 2026-10-26 by decl_variants.py for paused function 0x006fb980: the skeleton of src/fallout_shared/distant terrain system/bgsterrainchunk.cpp
// Shared declarations now supply the corrected polymorphic bases; no private base definition remains.

// src/fallout_shared/distant terrain system/bgsterrainchunk.cpp - unit created 2026-10-16 from the whole-binary attribution (360 source path: d:/_fallout3/platforms/common/code/fallout shared/distant terrain system/bgsterrainchunk.cpp).
// Functions are listed by their @fnv annotations; compile flags inferred from the PC code.
struct FUN_006fa840_shell
{
    unsigned char GetByteAt5D();
};
struct FUN_006fb150_shell
{
    unsigned char GetByteAtOffset5C();
};
struct Flt
{
    operator unsigned int() const;
};
struct FUN_006fb6e0_shell
{
    void BGSTerrainChunk_Hide();
};
struct FUN_006fb940_shell
{
    void BSShaderPPLightingProperty_SetLODTexParams(float a, float b, float c);
};
extern "C" void __cdecl UpdateListItems();
void __cdecl BGSTerrainManager_ShowMinimumDetail();
struct FUN_006fb760_shell
{
    void BGSTerrainChunk_Show();
};
void __cdecl _Deallocate(void*);
struct FUN_006fbfe0_shell
{
    unsigned int GetFlagOrValue();
};
class BSSoundHandle;
extern IOManager* DAT_01202d98;
struct GO;
struct FUN_006fea10_Class
{
    unsigned char BGSTerrainNode_CheckMeshSolidUnderMe(bool);
};
struct SoundListView
{
    bool _ref_008256d0();
    GO** _ref_006815c0();
    SoundListView* _ref_00726070();
};
extern SoundListView g_011d8624;
void UpdateSoundListItems();
extern "C" char DAT_011d85ec;
// NiPoint3: FUN_00439680 at 0x00439680 takes const NiPoint3& in Bound and bgsautowater.
struct FUN_0043d410
{
    int a, b, c;
    FUN_0043d410(float, bool, bool);
};
struct TESObjectDoorController
{
    static void* operator new(size_t);
    static void operator delete(void*);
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
    void BGSTerrainChunk_InitializeShaderProperty();
    void AddSelfToList();
    void BGSTerrainChunk_Hide();
};
struct B5D0Status
{
    unsigned char GetByteAtOffset5C();
};
struct B5D0Item
{
    B5D0Status* Modelloader_GetReferencedThis();
    void BGSTerrainChunk_Show();
    void BGSTerrainChunk_Hide();
};
struct B5D0List
{
    bool FUN_008256d0();
    B5D0Item** FUN_006815c0();
    B5D0List* FUN_00726070();
};
void __cdecl UpdateListItems();
struct PropState
{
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
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void* v70(NiGeometry*, NiProperty*);
};
int NiShadeProperty_GetType();
void __cdecl FUN_00b57e30(NiGeometry*, int, int);
NiRenderer* NiXenonRenderer_GetRenderer();
class TerrainChunk
{
  public:
    int unk00;
    NiPointer<NiGeometry> m_spGeom;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    int unk1C;
    int unk20;
    int unk24;
    short unk28;
    bool m_bFlag;
    char unk2B;
    NiPointer<NiNode> m_spProperty;

    void BGSTerrainChunk_InitializeShaderProperty();
};
// @fnv 0x006fb980
BGSTerrainChunkLoadTask::BGSTerrainChunkLoadTask(BGSTerrainChunk* block, TESWorldSpace* space, int x, int y, int level)
    : QueuedFileEntry(3), unk30(false), iX(x), iY(y), iLevel(level), owner(block), world(space),
      terrain(nullptr), water(nullptr), reflectiveWater(nullptr), root(nullptr), bCanceled(false)
{
    char fileName[260];
    BGSTerrainChunk_BuildChunkFileName(fileName, world, level, static_cast<short>(x), static_cast<short>(y));
    SetFileName_00c3cee0(fileName + 5);
    LookupFileEntryByArchive(0);
}
