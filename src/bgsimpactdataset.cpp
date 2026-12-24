// bgsimpactdataset.cpp: BGSImpactDataSet, ImpactSwap and related routines (25 functions)

#include "../include/BGSImpactData.h"
#include "../include/BGSImpactDataSet.h"
#include "../include/BGSPreloadable.h"
#include "../include/TESFile.h"
#include "../include/BGSTextureSet.h"
#include "../include/DummyPointerMap.h"
#include "../include/TESModel.h"
#include "../include/NiTPointerMap.h"
#include "../include/TESDataHandler.h"
#include "../include/TESForm.h"

// pdb: class ImpactSwap, size 0x15c (here 0x1), 2 members
class ImpactSwap
{
  public:
    const char* GetAltFootstepMaterialName(int);
    BGSImpactData* GetSwappedImpactData(int, BGSImpactData*);
};
extern ImpactSwap* DAT_011ca834;
void __cdecl SetGlobalPointerAtOffset(int, const char*);
void __cdecl ResetFootstepSounds();

extern "C" void* __cdecl memset(void*, int, size_t);

// @fnv 0x0058e810
// pdb: BGSImpactDataSet::BGSImpactDataSet | BGSImpactDataSet.obj | retail, upstream name already matches, high
BGSImpactDataSet::BGSImpactDataSet()
{
    SetFormType((ENUM_FORM_ID)0x5f);
    ResetFormData();
}

// @fnv 0x0058eb10
// pdb: BGSImpactDataSet::InitializeData | BGSImpactDataSet.obj | debug, object-file gap fill, medium
void BGSImpactDataSet::ResetFormData()
{
    memset(ppImpactData, 0, sizeof(ppImpactData));
}

#include <malloc.h>
void* __cdecl operator new(unsigned int);
extern TESDataHandler* g_dataHandler;
int __cdecl Warning(const char*, ...);
// pdb: class ModelLoader, size 0x30 (here 0x1), 12 members
class ModelLoader
{
  public:
    void ProcessModelRequest(TESModel*, int aePriority, QueuedFile*, bool, bool, bool, bool);
};
extern ModelLoader* g_modelLoader;
template <int N> struct EndianSizeTag
{
};
void __cdecl BSEndian(float*, EndianSizeTag<4>);

// Looks up the form with ref ID 0x276; if missing, creates a BGSImpactDataSet, sets its ref ID and editor ID, and adds it to the data handler.
// @fnv 0x0058ea10
// src: XBOX_RETAIL_PDB 0x0058ea10
// pdb: BGSImpactDataSet::CreateDefaultImpactDataSet | BGSImpactDataSet.obj | retail, string-set bridge, high
void BGSImpactDataSet::CreateDefaultImpactDataSet()
{
    ms_pImpactDataSet = dynamic_cast<BGSImpactDataSet*>(TESForm::GetFormByID(0x276));
    if (!ms_pImpactDataSet)
    {
        ms_pImpactDataSet = new BGSImpactDataSet;
        ms_pImpactDataSet->SetRefID(0x276, true);
        ms_pImpactDataSet->SetEditorID_AtRuntime("DefaultImpactDataSet");
        g_dataHandler->AddFormToDataHandler(ms_pImpactDataSet);
    }
}

// Validates the TESForm type is 0x5f, loads the record header, then reads EDID, OBND and DATA chunks until no chunk remains.
// @fnv 0x0058ec00
// pdb: BGSImpactDataSet::Load | BGSImpactDataSet.obj | retail, upstream name already matches, high
// pdb params: apFile
// pdb locals: chunkid, pMessage, i
bool BGSImpactDataSet::Load(TESFile* apFile)
{
    // This record loader uses the original full-register form-type return ABI.
    typedef ENUM_FORM_ID (TESFile::*GetTESFormFn)();
    if ((apFile->*reinterpret_cast<GetTESFormFn>(&TESFile::GetTESForm))() != 0x5f)
        return false;
    LoadRecordHeader(apFile);
    unsigned int uiChunkID;
    while ((uiChunkID = apFile->GetChunkID()) != 0)
    {
        switch (uiChunkID)
        {
        case 0x44494445: {
            char* editorID = (char*)_alloca(apFile->GetChunkSize());
            apFile->GetChunkData(editorID, 0x200);
            SetEditorID_AtRuntime(editorID);
            break;
        }
        case 0x444e424f:
            readOBNDSubRecord(apFile);
            break;
        case 0x41544144:
            apFile->GetChunkData(ppImpactData, sizeof(ppImpactData));
            if (apFile->GetChunkData())
            {
                for (int i = 0; i < 12; ++i)
                    BSEndian((float*)&ppImpactData[i], EndianSizeTag<4>());
            }
            break;
        }
        if (!apFile->NextChunk())
            break;
    }
    return true;
}

// @fnv 0x0058edd0
// pdb: BGSImpactDataSet::InitItem | BGSImpactDataSet.obj | retail, string-set bridge, high
// pdb locals: i, itempint
void BGSImpactDataSet::InitItem()
{
    if (IsFormInitialized())
        return;
    for (int i = 0; i < 12; ++i)
    {
        unsigned int formID = (unsigned int)ppImpactData[i];
        if (formID)
        {
            RemapFormIDForFile(formID, GetFile(-1));
            ppImpactData[i] = dynamic_cast<BGSImpactData*>(GetFormByID(formID));
            if (ppImpactData[i])
            {
            }
            else
                Warning("MASTERFILE: Unable to find impact data (%08X) on impact data set %s (%08X).", formID,
                        GetName(), GetFormID());
        }
    }
    SetInitializationState(true);
}

// @fnv 0x0058ef10
// pdb: BGSImpactDataSet::QueueFiles | BGSImpactDataSet.obj | retail, vtable slot, high
// pdb params: aePriority, apParent
// pdb locals: i, pimpactData, ptexset
void BGSImpactDataSet::QueueResourceLoad(IO_TASK_PRIORITY aePriority, QueuedFile* apParent)
{
    for (int i = 0; i < 12; ++i)
    {
        BGSImpactData* data = GetImpactDataForMaterial(i);
        if (data)
        {
            if (static_cast<const BGSImpactData*>(data)->GetModelLength())
                g_modelLoader->ProcessModelRequest(data, aePriority, apParent, true, true, false, false);
            BGSTextureSet* textureSet = data->GetDecalTextureSet();
            if (textureSet)
                textureSet->QueueTextureSet(aePriority, apParent, false);
        }
    }
}

// @fnv 0x0058e9d0
// pdb: BGSImpactDataSet::GetImpactData | BGSImpactDataSet.obj | debug, call graph, high
// pdb params: aeType
BGSImpactData* BGSImpactDataSet::GetImpactDataForMaterial(int aeType)
{
    if (DAT_011ca834)
        return DAT_011ca834->GetSwappedImpactData(aeType, ppImpactData[aeType]);
    return ppImpactData[aeType];
}

// Stores swap in DAT_011ca834, then for each of 10 indices passes the swap's alt footstep material name (or 0) to SetGlobalPointerAtOffset and calls FUN_00837500.
// @fnv 0x0058eeb0
// pdb: BGSImpactDataSet::ApplyImpactSwap | BGSImpactDataSet.obj | debug, call graph, high
// pdb params: apSwap
// pdb locals: i
void BGSImpactDataSet::RefreshImpactData(ImpactSwap* apSwap)
{
    DAT_011ca834 = apSwap;
    for (int i = 0; i < 10; ++i)
    {
        if (apSwap)
            SetGlobalPointerAtOffset(i, apSwap->GetAltFootstepMaterialName(i));
        else
            SetGlobalPointerAtOffset(i, 0);
    }
    ResetFootstepSounds();
}

struct FUN_0040f2a0
{
    void NiTPointerMap_DeleteImpactDataMaps();
    void* DeleteThis(unsigned int flags);
};
// Calls FUN_0058f010, frees this when flags has bit 0 set, and returns this.
// @fnv 0x0040f2a0
// pdb: ImpactSwap::~ImpactSwap | BGSImpactDataSet.obj | retail, call graph (shared callers), low
// pdb note: debug build links it to NiRefObject::DeleteThis
// pdb locals: i
void* FUN_0040f2a0::DeleteThis(unsigned int flags)
{
    NiTPointerMap_DeleteImpactDataMaps();
    if (flags & 1)
        operator delete(this);
    return this;
}

// @fnv 0x0058e8c0
// pdb: BGSImpactDataSet::~BGSImpactDataSet | BGSImpactDataSet.obj | debug, upstream name already matches, high
BGSImpactDataSet::~BGSImpactDataSet()
{}

void __cdecl TESForm_AddChunkArray_00485710(unsigned int, unsigned int*, unsigned int);
// @fnv 0x0058ed50
// pdb: BGSImpactDataSet::Save | BGSImpactDataSet.obj | retail, upstream name already matches, high
// pdb locals: pids, i
void BGSImpactDataSet::Save()
{
    int iIndex;
    unsigned int auiFormIDs[12];
    TESForm::BeginFormRecord();
    for (iIndex = 0; iIndex < 12; iIndex++)
    {
        if (ppImpactData[iIndex])
            auiFormIDs[iIndex] = ppImpactData[iIndex]->GetFormID();
        else
            auiFormIDs[iIndex] = 0;
    }
    TESForm_AddChunkArray_00485710(0x41544144, auiFormIDs, 12);
    TESForm::FinishFormRecord();
}

struct FUN_0058efd0
{
    char a[0x30];
    char b[0x12c];
    FUN_0058efd0();
};
// Zero-initializes the two embedded buffers a and b of the object.
// @fnv 0x0058efd0
// pdb: ImpactSwap::ImpactSwap | BGSImpactDataSet.obj | retail, call graph, high
FUN_0058efd0::FUN_0058efd0()
{
    memset(a, 0, sizeof(a));
    memset(b, 0, sizeof(b));
}

// Deletes each of the 12 item pointers in the array and sets them to null.
// @fnv 0x0058f010
// src: GUESS 0x0058f010 (confidence: medium)
// pdb: ImpactSwap::~ImpactSwap | BGSImpactDataSet.obj | debug, object-file gap fill, medium
// pdb locals: i
void __fastcall NiTPointerMap_DeleteImpactDataMaps(NiTPointerMap<BGSImpactData*, BGSImpactData*>** apItems)
{
    for (int i = 0; i < 12; i++)
    {
        delete apItems[i];
        apItems[i] = 0;
    }
}

struct ContainerItemExtraFileData
{
    void Endian();
};
struct ImpactDataSwapExtraData : ContainerItemExtraFileData
{
    unsigned int type;
    BGSImpactData* orig;
    BGSImpactData* repl;
};
bool __cdecl TESForm_QEndianSwapOnSave();
void __cdecl AppendChunk(unsigned int, void*, unsigned int);
void __cdecl TESForm_AddChunkArray(unsigned int, void*, unsigned int);
struct FUN_0058f080
{
    NiTPointerMap<BGSImpactData*, BGSImpactData*>* m_pData[12];
    void ImpactSwap_Save();
};
// @fnv 0x0058f080
// src: XBOX_DEBUG_PDB 0x0058f080
// pdb: ImpactSwap::Save | BGSImpactDataSet.obj | debug, call graph, high
// pdb locals: i, iter, data
void FUN_0058f080::ImpactSwap_Save()
{
    void* cur;
    int i;
    ImpactDataSwapExtraData data;
    for (i = 0; i < 12; i++)
    {
        if (m_pData[i])
        {
            cur = m_pData[i]->GetFirstPos();
            while (cur)
            {
                data.type = i;
                m_pData[i]->GetNext(cur, data.orig, data.repl);
                if (data.orig)
                    data.orig = (BGSImpactData*)data.orig->GetFormID();
                if (data.repl)
                    data.repl = (BGSImpactData*)data.repl->GetFormID();
                if (TESForm_QEndianSwapOnSave())
                    data.Endian();
                AppendChunk(0x53504d49, &data, 12);
                if (TESForm_QEndianSwapOnSave())
                    data.Endian();
            }
        }
    }
    TESForm_AddChunkArray(0x46504d49, (char*)this + 0x30, 300);
}

namespace fnv_0058f180 {
struct ContainerItemExtraFileData
{
    void Endian();
};
struct ImpactDataSwapExtraData : ContainerItemExtraFileData
{
    unsigned int a;
    unsigned int b;
    unsigned int c;
};
struct FUN_0058f740
{
    void Add(unsigned int, unsigned int, unsigned int);
};
struct FUN_0058f180
{
    void Load(TESFile* apFile);
};
// Reads an IMPS chunk into a ContainerItemExtraFileData, byte-swaps it, and adds its three values; an IMPF chunk is read directly into the object at offset 0x30.
// @fnv 0x0058f180
void FUN_0058f180::Load(TESFile* apFile)
{
    ImpactDataSwapExtraData data;
    switch (apFile->GetChunkID())
    {
    case 0x53504d49:
        memset(&data, 0, 12);
        apFile->GetChunkData(&data, 12);
        if (apFile->GetChunkData())
            data.Endian();
        ((FUN_0058f740*)this)->Add(data.a, data.b, data.c);
        break;
    case 0x46504d49:
        apFile->GetChunkData((char*)this + 0x30, 300);
        break;
    }
}
}  // namespace fnv_0058f180

struct FUN_0058f6f0
{
    DummyPointerMap* m[1];
    unsigned int Get(unsigned int aeType, unsigned int apOrigImpactData);
};
// Looks up idx in the pointer map and returns the stored value for def, or def itself when the slot is null.
// @fnv 0x0058f6f0
// pdb: ImpactSwap::GetSwappedImpactData | BGSImpactDataSet.obj | debug, call graph (shared callers), high
// pdb params: aeType, apOrigImpactData
// pdb locals: pnewdata
unsigned int FUN_0058f6f0::Get(unsigned int aeType, unsigned int apOrigImpactData)
{
    unsigned int result = 0;
    if (m[aeType])
        static_cast<const DummyPointerMap*>(m[aeType])->GetAt(apOrigImpactData, result);
    else
        result = apOrigImpactData;
    return result;
}

struct FUN_0058f820
{
    int m0, m1, m2, m3;
    FUN_0058f820(int);
    void SetAt(BGSImpactData*, BGSImpactData*);
};
struct FUN_0058f740
{
    FUN_0058f820* m_pData[12];
    void Add(unsigned int aeType, BGSImpactData* apOrig, BGSImpactData* apNew);
};
// If apOrig differs from apNew, lazily creates the slot for aeType and records the replacement via SetAt.
// @fnv 0x0058f740
void FUN_0058f740::Add(unsigned int aeType, BGSImpactData* apOrig, BGSImpactData* apNew)
{
    if (apOrig != apNew)
    {
        if (!m_pData[aeType])
            m_pData[aeType] = new FUN_0058f820(0x25);
        m_pData[aeType]->SetAt(apOrig, apNew);
    }
}

struct ShadowLightData
{
    static void SetTargetMaskForSelection(unsigned int, unsigned __int64);
};
struct FUN_006233c0
{
    void DecalCaster_SetCustomPickCollisions(int aeCustomPick);
};
// @fnv 0x006233c0
// src: XBOX_DEBUG_PDB 0x006233c0
// pdb: DecalCaster::SetCustomPickCollisions | DecalCaster.obj | debug, call graph, high
// pdb params: aeCustomPick
// pdb locals: uimultiLayer
void FUN_006233c0::DecalCaster_SetCustomPickCollisions(int aeCustomPick)
{
    switch (aeCustomPick)
    {
    case 0: {
        unsigned __int64 a = 0x26636;
        ShadowLightData::SetTargetMaskForSelection(0x27, a);
        break;
    }
    case 1: {
        unsigned __int64 b = 0x20000100;
        ShadowLightData::SetTargetMaskForSelection(0x27, b);
        break;
    }
    }
}


int __cdecl _memcmp(const void*, const void*, unsigned int);

struct FUN_0058f5c0_shell
{
    bool ImpactSwap_Compare(ImpactSwap* apSwap);
};

// Compares 12 map entries and their impact data against apSwap, returning true if any entry, form ID, mapped data or trailing 0x12c bytes differ.
// @fnv 0x0058f5c0
// src: XBOX_DEBUG_PDB 0x0058f5c0
// pdb: ImpactSwap::Compare | BGSImpactDataSet.obj | debug, call graph, high
// pdb params: apSwap
// pdb locals: i, iter, pnewdata, polddata
bool FUN_0058f5c0_shell::ImpactSwap_Compare(ImpactSwap* apSwap)
{
    int i;

    if (!apSwap)
        return true;

    for (i = 0; i < 12; ++i)
    {
        if (reinterpret_cast<NiTPointerMap<BGSImpactData*, BGSImpactData*>**>(this)[i] && reinterpret_cast<NiTPointerMap<BGSImpactData*, BGSImpactData*>**>(apSwap)[i])
        {
            void* iter;

            if (reinterpret_cast<TESForm*>(reinterpret_cast<NiTPointerMap<BGSImpactData*, BGSImpactData*>**>(this)[i])->GetFormID() !=
                reinterpret_cast<TESForm*>(reinterpret_cast<NiTPointerMap<BGSImpactData*, BGSImpactData*>**>(apSwap)[i])->GetFormID())
                return true;

            iter = reinterpret_cast<NiTPointerMap<BGSImpactData*, BGSImpactData*>**>(this)[i]->GetFirstPos();
            while (iter)
            {
                BGSImpactData* pnewdata;
                {
                    BGSImpactData* polddata;

                    pnewdata = 0;
                    polddata = 0;
                    reinterpret_cast<NiTPointerMap<unsigned int, void*>*>(reinterpret_cast<NiTPointerMap<BGSImpactData*, BGSImpactData*>**>(this)[i])
                        ->GetNext(iter, reinterpret_cast<unsigned int&>(pnewdata), reinterpret_cast<void*&>(polddata));

                    if (apSwap->GetSwappedImpactData(i, pnewdata) != polddata)
                        return true;
                }
            }
        }
        else if (reinterpret_cast<NiTPointerMap<BGSImpactData*, BGSImpactData*>**>(this)[i] || reinterpret_cast<NiTPointerMap<BGSImpactData*, BGSImpactData*>**>(apSwap)[i])
        {
            return true;
        }
    }

    if (_memcmp(reinterpret_cast<const void*>(reinterpret_cast<const char*>(this) + 0x30),
                reinterpret_cast<const void*>(reinterpret_cast<const char*>(apSwap) + 0x30), 0x12c) != 0)
        return true;

    return false;
}

void __cdecl operator delete(void*);

struct SomeClass
{
    FUN_0058f820* m_pData[12];
    void ImpactSwap_InitItem(TESForm* apOwner);
};

struct Entry
{
    unsigned int unk00;
    BGSImpactData* oldImpact;
    BGSImpactData* newImpact;
};

void __cdecl ResolveFormID(unsigned int*, TESFile*);
TESForm* __cdecl TESForm_GetFormByNumericID(unsigned int);

// For each of the 12 maps, collects old/new impact pairs, resolves their form IDs against apForm's file, warns on missing impacts, and reinserts them.
// @fnv 0x0058f210
// src: XBOX_RETAIL_PDB 0x0058f210
// pdb: ImpactSwap::InitItem | BGSImpactDataSet.obj | retail, unique string literal, high
// pdb params: apOwner
// pdb locals: i, icount, iindex, pdataarray, iter, pnewdata, polddata, itempint
void SomeClass::ImpactSwap_InitItem(TESForm* apOwner)
{
    int i6;
    void* posVal;
    Entry* entries3;
    unsigned int j_;
    unsigned int count4;
    BGSImpactData* oldImpact6;
    BGSImpactData* newImpact;
    unsigned int oldFormID;
    unsigned int newFormID4;

    for (i6 = 0; i6 < 12; i6++)
    {
        if (m_pData[i6])
        {
            j_ = 0;
            count4 = ((TESForm*)m_pData[i6])->GetFormID();
            entries3 = new Entry[count4];
            posVal = ((NiTPointerMap<BGSImpactData*, BGSImpactData*>*)m_pData[i6])->GetFirstPos();
            while (posVal)
            {
                ((NiTPointerMap<BGSImpactData*, BGSImpactData*>*)m_pData[i6])->GetNext(posVal, entries3[j_].oldImpact, entries3[j_].newImpact);
                j_++;
            }
            ((NiTPointerMap<unsigned int, unsigned int>*)m_pData[i6])->RemoveAll();

            for (j_ = 0; j_ < count4; j_++)
            {
                oldImpact6 = 0;
                if (entries3[j_].oldImpact)
                {
                    oldFormID = (unsigned int)entries3[j_].oldImpact;
                    ResolveFormID(&oldFormID, apOwner->GetFile(-1));
                    oldImpact6 = dynamic_cast<BGSImpactData*>(TESForm_GetFormByNumericID(oldFormID));
                    if (!oldImpact6)
                    {
                        Warning("Could not find old ImpactData (%08X) for ImpactSwap on '%s' (%08X).", oldFormID,
                                apOwner->GetName(), apOwner->GetFormID());
                    }
                }

                newImpact = 0;
                if (entries3[j_].newImpact)
                {
                    newFormID4 = (unsigned int)entries3[j_].newImpact;
                    ResolveFormID(&newFormID4, apOwner->GetFile(-1));
                    newImpact = dynamic_cast<BGSImpactData*>(TESForm_GetFormByNumericID(newFormID4));
                    if (!newImpact)
                    {
                        Warning("Could not find new ImpactData (%08X) for ImpactSwap on '%s' (%08X).", newFormID4,
                                apOwner->GetName(), apOwner->GetFormID());
                    }
                }

                if (oldImpact6 || newImpact)
                {
                    m_pData[i6]->SetAt(oldImpact6, newImpact);
                }
            }

            delete[] entries3;

            if (((TESForm*)m_pData[i6])->GetFormID() == 0)
            {
                delete ((NiTPointerMap<BGSImpactData*, BGSImpactData*>*)m_pData[i6]);
                m_pData[i6] = 0;
            }
        }
    }
}

// Maps selected integer values to integers 0–9; returns 4 for all other values.
// @fnv 0x0058e8f0
// src: XBOX_PDB 0x0058e8f0
// pdb: BGSImpactDataSet::GetImpactMaterialType | BGSImpactDataSet.obj | debug, upstream name already matches, high
// pdb params: aehkMatType
// pdb locals: eretval
int BGSImpactDataSet_GetImpactMaterialType(int aehkMatType)
{
    int result = 4;
    switch (aehkMatType)
    {
    case 0:
    case 10:
    case 19:
        result = 0;
        break;
    case 2:
    case 18:
        result = 1;
        break;
    case 4:
        result = 2;
        break;
    case 3:
    case 24:
        result = 3;
        break;
    case 5:
    case 11:
    case 13:
    case 14:
    case 15:
    case 20:
    case 21:
    case 26:
    case 27:
        result = 4;
        break;
    case 16:
    case 17:
    case 22:
    case 23:
    case 25:
    case 28:
    case 29:
        result = 9;
        break;
    case 9:
    case 12:
    case 30:
    case 31:
        result = 5;
        break;
    case 6:
    case 7:
        result = 6;
        break;
    case 8:
        result = 8;
        break;
    case 1:
        result = 7;
        break;
    }
    return result;
}

#include <string.h>
// Copies impact data from apCopy after casting it to BGSImpactDataSet.
// @fnv 0x0058eb30
// pdb: BGSImpactDataSet::Copy | BGSImpactDataSet.obj | retail, upstream name already matches, high
// pdb params: apCopy
// pdb locals: pcopy
void BGSImpactDataSet::Copy(TESForm* apCopy)
{
    BGSImpactDataSet* pSource = dynamic_cast<BGSImpactDataSet*>(apCopy);
    if (!pSource)
        return;
    TESForm::CopyFrom(pSource);
    memcpy(ppImpactData, pSource->ppImpactData, sizeof(ppImpactData));
}

// Returns true if apCompare is not a BGSImpactDataSet, TESForm::Compare returns true, or the impact-data arrays differ.
// @fnv 0x0058eb90
// pdb: BGSImpactDataSet::Compare | BGSImpactDataSet.obj | retail, upstream name already matches, high
// pdb params: apCompare
// pdb locals: pcomp
bool BGSImpactDataSet::Compare(TESForm* apCompare)
{
    BGSImpactDataSet* pcomp = dynamic_cast<BGSImpactDataSet*>(apCompare);
    if (!pcomp)
        return true;
    if (((TESForm*)this)->TESForm::Compare(pcomp))
        return true;
    if (memcmp(((BGSImpactDataSet*)this)->ppImpactData, pcomp->ppImpactData, sizeof(pcomp->ppImpactData)))
        return true;
    return false;
}

extern "C" void* __cdecl memcpy(void*, const void*, size_t);
struct ImpactSwapMaps
{
    NiTPointerMap<BGSImpactData*, BGSImpactData*>* m_pData[12];
    void ImpactSwap_Copy(ImpactSwapMaps* apSwap);
};
// Deletes this object's 12 map entries, adds entries from apSwap's maps, then copies 300 bytes from offset 0x30.
// @fnv 0x0058f4c0
// src: COMMUNITY 0x0058f4c0
// pdb: ImpactSwap::Copy | BGSImpactDataSet.obj | retail, upstream name already matches, high
// pdb params: apSwap
// pdb locals: i, iter, pnewdata, polddata
void ImpactSwapMaps::ImpactSwap_Copy(ImpactSwapMaps* apSwap)
{
    for (int i = 0; i < 12; i++)
    {
        delete (NiTPointerMap<BGSImpactData*, BGSImpactData*>*)m_pData[i];
        m_pData[i] = 0;
    }
    for (int i = 0; i < 12; i++)
    {
        if (apSwap->m_pData[i])
        {
            void* iter = apSwap->m_pData[i]->GetFirstPos();
            while (iter)
            {
                BGSImpactData* pnewdata;
                BGSImpactData* polddata = 0;
                pnewdata = 0;
                apSwap->m_pData[i]->GetNext(iter, polddata, pnewdata);
                ((FUN_0058f740*)this)->Add(i, polddata, pnewdata);
            }
        }
    }
    memcpy((char*)this + 0x30, (char*)apSwap + 0x30, 300);
}
