#include "../../include/NiTMapItem.h"
// src/bsmenu/tile_ob1_variant_helpers_variant.cpp - helper variant unit created 2026-11-01 by helper_variants.py: the reworked code of these functions uses the
// approved helpers of fnv_asm_helpers.h, which src/bsmenu/tile_ob1_variant.cpp cannot include without changing its accepted functions.
// Same flags (/MT /Od /Oy- /GS /EHsc /Gy /Ob1); declarations copied from that unit's skeleton.
#include "fnv_asm_helpers.h"


// src/bsmenu/tile_ob1_variant.cpp - flag-variant unit created 2026-10-17 for tile.cpp functions whose originals inline helpers (/Od /Ob1).
// tile.cpp itself cannot take /Ob1 (its 50 accepted functions call those helpers out of line), so these come from a
// different object; same declarations as tile.cpp. Move them to their real unit once identified.
#include "../../include/NiAVObject.h"
#include "../../include/NiNode.h"
#include "../../include/StrMem.h"
#include "../../include/BSSimpleList.h"
#include "../../include/BSAudio.h"
#include "../../include/BSSoundHandle.h"
#include "../../include/GO.h"
#include "../../include/MemoryManagerGlobals.h"
#include "../../include/NiFixedString.h"
#include "../../include/NiPoint3.h"
#include "../../include/TileWorkList.h"

class Script;
#include "../../include/BSStringT.h"
#include "../../include/NiTListItem.h"
#include "../../include/NiTPointerAllocator.h"
#include "../../include/NiTPointerListBase.h"
#include "../../include/TileShaderProperty.h"
#include "../../include/Tile.h"
#include "../../include/TileMenu.h"

template<class T> class ChildPtr {
public:
    T* m_pObject;
    __forceinline operator T*() const { return m_pObject; }
};
template<class T> class ChildArray {
public:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    __forceinline T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }
};
inline ChildArray<ChildPtr<NiAVObject> >& NiNode::GetChildren() {
    return *(ChildArray<ChildPtr<NiAVObject> >*)((char*)&m_kChildren + sizeof(void*));
}
struct PropHelper { TileShaderProperty* GetProperty(unsigned int auType); };
struct FUN_00a08720_t {
    void Tile_FadeIn3D(NiAVObject* apObject, float afPct);
};
typedef char _sizecheck_BSSoundHandle[sizeof(BSSoundHandle) == 12 ? 1 : -1];
struct FUN_00a0b110_shell : public Tile {
    void Tile_PlayTileSound(int);
};
struct FUN_00a011f0_shell {
    char const* Tile_GetString(int);
};
extern BSAudio* DAT_011f6d98;
inline BSAudio* GetAudio() {
    return DAT_011f6d98;
}
extern int DAT_01094e1c;
void _NiFreeAlias(void*);
struct S00a0d390
{
    void* f0;
    int f4;
    void* f8;
    void ClearAll();
    void ReleaseStorage_00a0d390();
};
struct FUN_00a03c90_shell : public Tile {
    Menu* Tile_GetMenu();
};
void __cdecl AutoTileLock_AutoTileLock();
void __cdecl _FUN_00a04500();
struct FUN_00a03d40_shell {
    Tile* Tile_GetMenuTile();
};
struct Tile_Helper {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual int GetType();
};
int __cdecl Tile_GetTileFromNode(void*);
void __fastcall _FUN_00a7b300(void*);
struct Member0C {
    char pad[0x28];
    int member_28;
    GO member_2c;
};
struct Member10 {
    char pad[0x18];
    void* member_18;
};
struct __declspec(novtable) Base_00a0abe0 {
    virtual ~Base_00a0abe0() {
        _FUN_00a7b300(this);
    }
};
struct FUN_00a0abe0 : Base_00a0abe0 {
    char pad_04[0x08];
    Member0C* member_0c;
    Member10* member_10;

    virtual ~FUN_00a0abe0();
};
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);
#include "menu_storage.h"
struct TileValue_00a0a270 {
    void Tile_Value_SetFloat_00a0a270(float afValue, bool abClearActions);
};
struct TileValueOwner_00a01000 {
    TileValue_00a0a270* GetOrCreateTraitValue(int aiTrait);
};
struct FUN_00a012d0_t {
    void Tile_Set(int aiTrait, float afValue, bool abClearActions);
};
class ScrapHeapBuffer;
int Tile_TextToTrait(const char* apText);
struct FUN_00a087d0_shell : public Tile {
    void Tile_SetParent(Tile*, Tile*);
};
struct TileFlags_00a087d0 {
    char pad[0x30];
    unsigned int uiFlags;
    bool GetFlag(unsigned int uiFlag) const { return !!(uiFlags & uiFlag); }
};
typedef NiTPointerListBase<NiTPointerAllocator<unsigned int>, Script*> ScriptList_00a087d0;
extern MemoryManager _g_memoryManager;
int __cdecl Tile_AddUserTrait(char const* apString, int aiIndex);
struct TileNode;
struct TileObject {
    void* unk00;
    TileNode* unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    unsigned int uiFlags;
    bool GetFlag(unsigned int uiFlag) const { return !!(uiFlags & uiFlag); }
    void Tile_SetMenuDeleting();
};
struct TileNode {
    TileNode* pkNext;
    TileNode* pkPrev;
    TileObject* pTile;
};
const char* __cdecl Tile_TraitToText(int aiTrait);
void __cdecl AutoTileLock_AutoTileLock();
void __cdecl _FUN_00a04500();
struct TileLockGuard {
    TileLockGuard() { AutoTileLock_AutoTileLock(); }
    ~TileLockGuard() { _FUN_00a04500(); }
};
struct FlaggedTile {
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
    unsigned int uiFlags;
    bool GetFlag(unsigned int uiFlag) const { return (uiFlags & uiFlag) != 0; }
    template<unsigned int F> void SetFlag(bool abSet) {
        abSet ? (uiFlags |= F) : (uiFlags &= ~F);
    }
};
NiTListItem<FlaggedTile*>* NewTileListNode();
void FreeTileListNode(NiTListItem<FlaggedTile*>* apNode);
typedef NiTPointerListBase<NiTPointerAllocator<unsigned int>, FlaggedTile*> TileList;
extern TileList g_kPendingTiles;
extern TileList g_kRemovedTiles;
void __cdecl Tile_AddDirtyTile(FlaggedTile* apTile);
class A0B1F0Tile {
public:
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
    ChildPtr<NiNode> m_spNode;

    NiNode* GetNode() const { return m_spNode; }
    TileShaderProperty* Tile_GetShaderProperty();
};
static inline NiAVObject* A0B1F0GetChild(NiNode* pkNode, unsigned int uiIndex) {
    if (uiIndex >= pkNode->GetChildren().m_usSize)
        return 0;
    else
        return pkNode->GetChildren().GetAt(uiIndex);
}
extern int DAT_01094d9c;
class FUN_00a0d220_pool {
public:
    void MemoryManager_Deallocate(void* apMem);
};
extern FUN_00a0d220_pool DAT_011f6238;
struct FUN_00a0d220_frame {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
};
struct FUN_00a0d220_cls {
    int m_vptr;
    int unk04;

    void BaseCleanup();

    FUN_00a0d220_cls* FUN_00a0d220(unsigned int auiFlags);
};
// Claim: clm_0814eff69ec3418ebf5d -> FUN_00a0d280 (0x00a0d280, 24 bytes)
// Flags: /MT /Od /Oy- /GS /EHsc /Gy /Ob1
//
// Shape: a tiny __thiscall member of the tile-template class.  The body only
// forwards to a method of the sub-object that lives at this+0x0C.  MSVC /Od
// spills 'this' into the frame (the slot sits below every named local) and
// reloads it with the sub-object adjustment right before the call:
//
//   push ebp / mov ebp,esp / sub esp,0x20
//   mov  [ebp-0x20],ecx
//   mov  ecx,[ebp-0x20]
//   add  ecx,0x0C
//   call FUN_0043a010
//
// The 0x20 frame comes from the 0x1C-byte scratch area the original kept in
// the frame, so the same-sized local is declared here.
// Callee reached through the embedded sub-object at this+0x0C.
struct Sub_0043a010 {
    void NiGeometry_AddProperty();
};
// 0x1C bytes of scratch space held in the caller's frame.
struct TileScratch_00a0d280 {
    int m_iScratch00;
    int m_iScratch04;
    int m_iScratch08;
    int m_iScratch0C;
    int m_iScratch10;
    int m_iScratch14;
    int m_iScratch18;
};
// Stand-in for the owning class: 0x0C bytes of leading members, then the
// embedded sub-object whose method is invoked.
struct FUN_00a0d280_cls {
    int m_00;
    int m_04;
    int m_08;
    Sub_0043a010 m_sub;

    void ProcessState_00a0d280();
};
struct MM {
    void* Allocate(unsigned int auiSize);
};
extern MM g_mm;
class TileTemplate_00a0ae70 {
public:
    NiFixedString m_name;
    void* m_pOwnerObject;
    int m_unk08;
    int m_unk0c;
    int m_unk10;

    TileTemplate_00a0ae70(const char* apName, void* apOwner) {
        m_unk10 = 0;
        m_unk08 = 0;
        m_unk0c = 0;
        m_name = apName;
        m_pOwnerObject = apOwner;
    }
    static void* operator new(size_t auiSize) { return g_mm.Allocate(auiSize); }
};
struct TemplateList_00a0ae70 {
    TileTemplate_00a0ae70* m_item;
    TemplateList_00a0ae70* m_pkNext;

    TemplateList_00a0ae70(TileTemplate_00a0ae70* apItem) : m_item(apItem), m_pkNext(0) {}
    static void* operator new(size_t auiSize) { return g_mm.Allocate(auiSize); }

    void AddTail(TileTemplate_00a0ae70** apItem) {
        if (*apItem == 0) return;
        TemplateList_00a0ae70* pkNode = this;
        while (pkNode->m_pkNext != 0) {
            pkNode = pkNode->m_pkNext;
        }
        if (pkNode->m_item != 0) {
            TemplateList_00a0ae70* pkNew = new TemplateList_00a0ae70(*apItem);
            pkNode->m_pkNext = pkNew;
        } else {
            pkNode->m_item = *apItem;
        }
    }
};
struct Storage_00a0ae70 {
    int m_unk00;
    TemplateList_00a0ae70 m_kNode;
    TileTemplate_00a0ae70* m_pTileTemplate;
    bool m_owns;

    TileTemplate_00a0ae70* Tile_BuildStorage_NewSubTemplate(const char* pName);
};
struct NiTexture;
struct FUN_00a07530_shell { void Tile_SetChangeFlag(int); };
struct A0B020Child {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
};
struct A0B020List {
    NiTListItem<A0B020Child*>* m_pkHead;
    NiTListItem<A0B020Child*>* GetHeadPos() const { return m_pkHead; }
    A0B020Child*& GetNext(NiTListItem<A0B020Child*>*& pos) { A0B020Child*& r = pos->m_element; pos = pos->m_pkNext; return r; }
};
class A0B020Tile {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual int GetType();
    A0B020List m_kChildList;
    int unk, unk0C, unkCur, unkValue, uNewnk, unk1C, uTmpnk, unk24, unk28;
    ChildPtr<NiNode> m_spNode;
    NiNode* GetNode() const { return m_spNode; }
    void Tile_ForceTextureRelease();
};
extern int DAT_011f32dc;
extern void* DAT_011f329c[];
struct Item_00a0ba50 {
    int unk00;
    int unk04;
    StrMem m_str;
    int unk10;
    int unk14;

    ~Item_00a0ba50()
    {
        // The string helper's own frame slots stay reserved when its body is inlined away.
        char* pNewData;
        unsigned int uiNewLen;
        unsigned int uiOldLen;
        unsigned int uiMaxLen;
        char* pReferenceEntry;
        char* pNewText;
        int iExtra;
        int iAllocSize;
        m_str.Set(0, 0);
    }

    static void operator delete(void* apMemory) { DAT_011f6238.MemoryManager_Deallocate(apMemory); }
};
void __cdecl Tile_DeleteGlobalItems();
void __cdecl AutoTileLock_AutoTileLock();
extern "C" void __cdecl Object___imp__LeaveCriticalSection_Thunk();
struct TileSearchLock {
    TileSearchLock() { AutoTileLock_AutoTileLock(); }
    ~TileSearchLock() { Object___imp__LeaveCriticalSection_Thunk(); }
};
struct TileFloatList {
    void* m_vtbl;
    NiTListItem<Tile*>* m_pkHead;
    NiTListItem<Tile*>* GetHeadPos() const { return m_pkHead; }
    Tile*& GetNext(NiTListItem<Tile*>*& kPos) {
        Tile*& element = kPos->m_element;
        kPos = kPos->m_pkNext;
        return element;
    }
    Tile* Tile_GetChildByID(int aiID);
};
void AutoTileLock_AutoTileLock();
void Object___imp__LeaveCriticalSection_Thunk();
class TileV;
class TileValueV
{
public:
    int m_iValueId;
    TileValueV* m_pkNext;
    float fValue;
    const char* pString;
};
class FnvTileLock
{
public:
    FnvTileLock() { AutoTileLock_AutoTileLock(); }
    ~FnvTileLock() { Object___imp__LeaveCriticalSection_Thunk(); }
};
inline bool HasValue(TileValueV* pList, int m_iValueId)
{
    while (pList != 0 && pList->m_iValueId != m_iValueId)
        pList = pList->m_pkNext;
    return pList != 0;
}
class TileV : public FUN_00a07530_shell
{
public:
    int unk00;
    NiTListItem<TileV*>* m_pkChildList;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    unsigned int unk30;
    NiTListItem<TileV*>* GetHeadPos() { return m_pkChildList; }
    TileV*& GetNext(NiTListItem<TileV*>*& pos) { TileV*& element = pos->m_element; pos = pos->m_pkNext; return element; }
    float GetFloat(int);
    void ProcessEntries_00a0b420(TileValueV* pValues, float fValue);
};
void NiSinCos_004169a0(float,float&,float&);
struct Mat { float m00,m01,m02,m10,m11,m12,m20,m21,m22; void FUN_0043f850(float fAngle) { float sn,cs; NiSinCos_004169a0(fAngle,sn,cs); float negativeSin=-sn; float cosine=cs; m00=cosine; m01=0; m02=negativeSin; m10=0; m11=1; m12=0; m20=sn; m21=0; m22=cosine; } NiPoint3 FUN_004b4500(const NiPoint3* v) { return NiPoint3(m00*v->x+m01*v->y+m02*v->z,m10*v->x+m11*v->y+m12*v->z,m20*v->x+m21*v->y+m22*v->z); } };
extern const NiPoint3 NiPoint3_ZERO;
extern const double DAT_0106f290;
struct Rtti { const char* name; Rtti* parent; };
extern Rtti g_011f4a40;
struct Scene {
 virtual void v0(); virtual void v1(); virtual Rtti* GetRTTI();
 int unk04;
 int unk08;
 int unk0c;
 int unk10;
 int unk14;
 int unk18;
 int unk1c;
 int unk20;
 int unk24;
 int unk28;
 int unk2c;
 int unk30;
 Mat rotation; NiPoint3 translation;
 int unk64;
 int unk68;
 int unk6c;
 int unk70;
 int unk74;
 int unk78;
 int unk7c;
 int unk80;
 int unk84;
 int unk88;
 int unk8c;
 int unk90;
 int unk94;
 int unk98;
 int unk9c;
 Scene** children; unsigned short capacity; unsigned short size; unsigned short count;
 __forceinline Scene*& At(unsigned index) { return children[index]; }
 __forceinline unsigned Count() { return count; }
};
__forceinline void TranslateScene(Scene* object, Mat& rotation, const NiPoint3& center, const NiPoint3& pivot) {
 object->translation=(center+pivot)-rotation.FUN_004b4500(&pivot);
}
__forceinline void ReadSceneType(Scene* object, Rtti*& type, bool& valid) {
 type=object->GetRTTI();
 while(type) { if(type==&g_011f4a40) {valid=true;return;} type=type->parent; }
 valid=false;
}
struct Link { Link* next; Link* prev; TileWork* item; };
struct TileWork {
 virtual void v0(); virtual void v1(); virtual void v2(); virtual int Kind();
 Link* children;
 int unk08;
 int unk0c;
 int unk10;
 int unk14;
 int unk18;
 int unk1c;
 int unk20;
 int unk24;
 int unk28;
 Scene* model;
 __forceinline Scene* Model() {return model;}
 float ReadTrait(int);
 bool ReadBooleanTrait(int);
 void WriteTrait(int,float,bool);
 void Tile_ApplyRotationOnChildren();
};
unsigned int BSStringLength(const char*);
inline unsigned int BSStringCapacityMaximum(unsigned int a, unsigned int b) { return a > b ? a : b; }
void* __cdecl memcpy(void*, const void*, size_t);
void* operator new(size_t size);
void operator delete(void* memory);
struct ReuseNode {
    int trait;
    float value;
    BSStringT<char> text;
    int flags;
    int owner;
    ReuseNode(int a, float f, const char* s, int b, int c) {
        trait = a;
        value = f;
        text.Set(s, 31);
        flags = b;
        owner = c;
    }
    void Init(int a, float f, const char* s, int b, int c) {
        trait = a;
        value = f;
        text = s;
        flags = b;
        owner = c;
    }
};
void operator delete(void* memory);
ReuseNode* Tile_TileTemplate_GetItem(int aiCmd, float afVal, const char* apStr, int aiTA, int aiLine);
struct Sub_00a0c020 {
    int unk00;
    int unk04;
    float unk08;

    float GetVal() { return unk08; }
};
struct Target_00a0c020 {
    int unk00;
    int unk04;
    int unk08;
    Sub_00a0c020* unk0c;

    float Tile_RefValueAction_QFloat();
};
extern void* DAT_010173f0;
struct S00ac5490_Str {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    int unk18;
    void Init(int a, int b);
    S00ac5490_Str* Set(const S00ac5490_Str* src, int a, void* g);
    void Free(int a, int b);
    __forceinline S00ac5490_Str(const S00ac5490_Str& o) {
        int e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15, e16, e17;
        Init(0, 0);
        Set(&o, 0, DAT_010173f0);
    }
    ~S00ac5490_Str() { int g1, g2, g3, g4, g5; Free(1, 0); }
};
struct S00ac5490_Base {
    int unk04;
    S00ac5490_Base(S00ac5490_Str a_fileId);
    virtual ~S00ac5490_Base();
};
struct FUN_00ac5490 : public S00ac5490_Base {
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
    FUN_00ac5490(S00ac5490_Str apString);
};
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(_RTL_CRITICAL_SECTION*);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile*);
class FUN_009ff340;
struct S009ff340_List { int FUN_0057c730(FUN_009ff340* const& p); };
extern char DAT_011f3330;
extern S009ff340_List DAT_011f3318;
extern S009ff340_List DAT_011f3324;
extern int DAT_011f32d8;
extern char str_01093f44[];
void Warning_005b5e40(const char*, ...);
struct S009ff340_RefObj {
    virtual ~S009ff340_RefObj();
    virtual void DeleteThis();
    long m_iObjectReferenceCount;
    void DecRefCount() { if (!InterlockedDecrement(&m_iObjectReferenceCount)) DeleteThis(); }
};
void NiObjectGarbage_Add(S009ff340_RefObj*);
struct S009ff340_Ptr {
    S009ff340_RefObj* m_obj;
    ~S009ff340_Ptr() { if (m_obj) m_obj->DecRefCount(); }
};
struct S009ff340_Str {
    int unk00;
    int unk04;
    int unk08;
    void FUN_004037f0(int, int);
    ~S009ff340_Str() { int scratch[13]; FUN_004037f0(0, 0); }
};
struct S009ff340_M10 {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    void InitAndClear();
    ~S009ff340_M10() { InitAndClear(); }
};
struct S009ff340_Empty {
    int unk00;
    ~S009ff340_Empty() {}
};
struct S009ff340_Base04 {
    int unk00;
    int unk04;
    S009ff340_Empty e;
    void FUN_004ed900();
    ~S009ff340_Base04() { FUN_004ed900(); }
};
inline void S009ff340_Detach(S009ff340_RefObj* p) { int scratch[10]; NiObjectGarbage_Add(p); }
class FUN_009ff340 : public S009ff340_Base04 {
public:
    virtual ~FUN_009ff340();
    S009ff340_M10 m10;
    S009ff340_Str m20;
    S009ff340_Ptr m2c;
    unsigned int flags;
    bool GetFlag(unsigned int m) { return (flags & m) != 0; }
    template<unsigned int M> void SetFlag(bool b) { b ? (flags |= M) : (flags &= ~M); }
    void Tile_Release();
    
};
void Interface_TileIsBeingDeleted(FUN_009ff340*);
namespace tileext {

class ExtraObject {
public:
    virtual ~ExtraObject();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;
    int unk08;
    int m_iValue;
    void IncRefCount() { InterlockedIncrement((volatile long*)&m_uiRefCount); }
    void DecRefCount() { if (!InterlockedDecrement((volatile long*)&m_uiRefCount)) DeleteThis(); }
};

extern const char* DAT_011f34cc;

void AutoTileLock_AutoTileLock();
void Object___imp__LeaveCriticalSection_Thunk();

struct TileListLock {
    TileListLock() { AutoTileLock_AutoTileLock(); }
    ~TileListLock() { Object___imp__LeaveCriticalSection_Thunk(); }
};

struct ExtraNode {
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    ExtraNode* m_pParentNode;

    ExtraNode* GetParent() { return m_pParentNode; }
    static const char* GetKey() { return DAT_011f34cc; }
    ExtraObject* FUN_00a5bdd0(const char* kKey);
};

// @fnv 0x00a01630
// src: COMMUNITY 0x00a01630
// pdb: Tile::GetTileFromNode | Tile.obj | retail, upstream name already matches, high
// pdb params: apNode
// pdb locals: __my_auto_tile_lock, ptile, spextra
int Tile_GetTileFromNode(ExtraNode* apNode)
{
    TileListLock kLock;
    int iValue = 0;
    if (apNode)
    {
        NiPointer<ExtraObject> spExtra = apNode->FUN_00a5bdd0(ExtraNode::GetKey());
        if (!spExtra && apNode->GetParent())
            spExtra = apNode->GetParent()->FUN_00a5bdd0(ExtraNode::GetKey());
        if (spExtra)
            iValue = spExtra->m_iValue;
    }
    return iValue;
}

}
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(long volatile* lpAddend);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile* lpAddend);
void __cdecl AutoTileLock_AutoTileLock();
void __cdecl Object___imp__LeaveCriticalSection_Thunk();
class MenuLockA01 {
public:
    MenuLockA01() { AutoTileLock_AutoTileLock(); }
    ~MenuLockA01() { Object___imp__LeaveCriticalSection_Thunk(); }
};
class RefObjectA01 {
public:
    virtual ~RefObjectA01();
    virtual void DeleteThis();

    void IncRefCount() { InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if (!InterlockedDecrement(&m_uiRefCount))
            DeleteThis();
    }

    long m_uiRefCount;
};
class ActionA01;
class ActionA01 : public RefObjectA01 {
public:
    int m_unk08;
    void* m_pkOwnerManager;
};
class ListA01 {
public:
    RefObjectA01* FUN_00a5bdd0(void* kKey);
    unsigned short GetCount() const { return m_usElementCount; }
    ActionA01* FindA(void* pKey) { return (ActionA01*)FUN_00a5bdd0(pKey); }
    ActionA01* FindN(void* pKey);
    RefObjectA01* FindR(void* pKey) { return FUN_00a5bdd0(pKey); }

    int m_unk00;
    int m_unk04;
    int m_unk08;
    int m_unk0c;
    int m_unk10;
    unsigned short m_usElementCount;
};
extern void* DAT_011f34cc;
inline void* GetActionKeyA01() { return DAT_011f34cc; }
inline void IncRefA01(ActionA01*& pkObject) { pkObject->IncRefCount(); }
inline void DecRefA01(ActionA01*& pkObject) { pkObject->DecRefCount(); }
inline ActionA01* ListA01::FindN(void* pKey)
{
    ActionA01* pkFound = (ActionA01*)FUN_00a5bdd0(pKey);
    return pkFound;
}
struct ClipRect { int left, top, right, bottom; };
struct ClipProperty {
    unsigned int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c;
    unsigned int unk20, unk24, unk28, unk2c, unk30, unk34, unk38, unk3c;
    unsigned int unk40, unk44, unk48, unk4c, unk50, unk54, unk58, unk5c;
    unsigned int unk60, unk64, unk68, unk6c, unk70, unk74, unk78, unk7c;
    unsigned int unk80, unk84, unk88, unk8c, unk90, unk94, unk98;
    ClipRect clip;
    void TileShaderProperty_SetUseScissorTest(bool);
};
struct ClipGeometry { ClipProperty* GetProperty(unsigned int); };
struct ClipArray;
inline void __fastcall FUN_004afc80(ClipArray*);
void __fastcall TrimTrailingNullPointers(void*);
struct ClipPointer {
    ClipGeometry* pointer;
    __forceinline ClipGeometry* operator->() { return pointer; }
};
struct ClipArray {
    void* vtable;
    ClipPointer* data;
    unsigned short capacity, size, count, grow;
    __forceinline ClipPointer& At(unsigned int index) { return data[index]; }
};
ClipPointer* __cdecl AllocateClipArray(unsigned int);
void __cdecl FreeClipArray(ClipPointer*);
inline void __fastcall FUN_004afc80(ClipArray* array) {
    ClipPointer* oldData;
    unsigned short source;
    unsigned short destination;
    if (array->count == array->size) return;
    if (array->count) {
        destination = 0;
        for (source = 0; source < array->size; ++source) {
            if (array->data[source].pointer) {
                if (source != destination) array->data[destination] = array->data[source];
                ++destination;
            }
        }
    }
    oldData = array->data;
    array->capacity = array->size = array->count;
    if (array->capacity) {
        array->data = AllocateClipArray(array->capacity);
        for (source = 0; source < array->size; ++source)
            array->data[source] = oldData[source];
    } else array->data = 0;
    FreeClipArray(oldData);
}
struct ClipNode {
    unsigned int unk00, unk04, unk08, unk0c, unk10, unk14, unk18, unk1c;
    unsigned int unk20, unk24, unk28, unk2c, unk30, unk34, unk38, unk3c;
    unsigned int unk40, unk44, unk48, unk4c, unk50, unk54, unk58, unk5c;
    unsigned int unk60, unk64, unk68, unk6c, unk70, unk74, unk78, unk7c;
    unsigned int unk80, unk84, unk88, unk8c, unk90, unk94, unk98;
    ClipArray children;
};
struct ClipTile;
struct ClipListNode { ClipListNode* next; void* prev; ClipTile* item; };
struct ClipTile {
    void* vtable; ClipListNode* children;
    unsigned int unk08, unk0c, unk10, unk14, unk18, unk1c, unk20, unk24, unk28;
    ClipNode* model;
    __forceinline ClipNode* Model() { return model; }
    bool IsTraitNonZero(int);
    bool FUN_00a03c60();
    void Tile_ReClipChildren(float afx, float afy, float afx2, float afy2);
};
float __cdecl FUN_00706e40();
float __cdecl FUN_00706e10();
float __cdecl retn1280_0();
float __cdecl CalculateScaledHeight();
__forceinline float ClipMax(float a, float b) { return a > b ? a : b; }
class SceneRefObject {
public:
    virtual ~SceneRefObject();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;
    void IncRefCount() { InterlockedIncrement((volatile long*)&m_uiRefCount); }
    void DecRefCount() { if (!InterlockedDecrement((volatile long*)&m_uiRefCount)) DeleteThis(); }
};
class SceneNode;
class SceneParent {
public:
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
    virtual void InsertChild(SceneNode* pkChild);
};
class SceneNode : public SceneRefObject {
public:
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    SceneParent* m_pParentNode;
    SceneParent* GetParent() { return m_pParentNode; }
};
class SceneNodeOwner {
public:
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    NiPointer<SceneNode> m_spNode;
    SceneNode* GetNode() { return m_spNode; }
    void Tile_SeverExtraData();
    void Tile_DeleteModel();
};
struct MenuArray {
    void* vtbl;
    int* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
    unsigned int GetSize() { return m_usSize; }
    int& GetAt(unsigned int index) { return m_pBase[index]; }
};
extern MenuArray DAT_011f3508;
int __cdecl Tile_GetMenuByClass(int id);
void __cdecl AutoTileLock_AutoTileLock();
void __cdecl Object___imp__LeaveCriticalSection_Thunk();
extern const double _gModifierZero;
class MenuLockB35 {
public:
    MenuLockB35() { AutoTileLock_AutoTileLock(); }
    ~MenuLockB35() { Object___imp__LeaveCriticalSection_Thunk(); }
};
unsigned int __cdecl BSstrlen(const char* text);
unsigned int __cdecl BSMAX(unsigned int a, unsigned int b);
void* __cdecl FormHeap_Allocate(unsigned int size);
void __cdecl FormHeapFreeAndLog_00401030(void* p);
void* __cdecl FUN_00401460(void* dst, const void* src, unsigned int size);
template <> inline void BSStringT<char>::SetLength(unsigned int length)
{
    sLen = length <= 0xFFFF ? (unsigned short)length : 0xFFFF;
}
template <> inline void BSStringT<char>::SetMaxLength(unsigned int length)
{
    sMaxLen = length <= 0xFFFF ? (unsigned short)length : 0xFFFF;
}
template <> inline BSStringT<char>::BSStringT()
{
    pString = 0;
    SetLength(0);
    SetMaxLength(0);
}
template <> inline bool BSStringT<char>::Set(const char* apString, unsigned int aiMaxLen)
{
    unsigned int srcLen = apString ? BSstrlen(apString) : 0;
    unsigned int newLen = BSMAX(srcLen, aiMaxLen);
    unsigned int maxLen = MaxLength();
    if (newLen > maxLen) {
        char* oldString = pString;
        char* newString = (char*)FormHeap_Allocate(newLen + 1);
        pString = newString;
        if (apString)
            FUN_00401460(pString, apString, srcLen + 1);
        else
            *pString = 0;
        if (oldString) {
            char* p = oldString;
            FormHeapFreeAndLog_00401030(p);
        }
        SetMaxLength(newLen);
    } else if (newLen) {
        if (apString)
            FUN_00401460(pString, apString, srcLen + 1);
        else
            *pString = 0;
    } else {
        if (pString) {
            char* p = pString;
            FormHeapFreeAndLog_00401030(p);
        }
        pString = 0;
        newLen = 0;
        SetMaxLength(newLen);
    }
    SetLength(srcLen);
    bool result = srcLen != 0;
    return result;
}
class FUN_00a0c220 {
public:
    FUN_00a0c220(int aiType, float afValue, const char* apText, int aiParam1, int aiParam2);
    int m_iType;
    float m_fValue;
    BSStringT<char> m_kText;
    int m_iParam1;
    int m_iParam2;
};
void __cdecl NiFreeD3C0(void* pvMem);
extern MemoryManager g_kMemoryManagerD3C0;

class MapBaseD3C0 {
public:
    static void operator delete(void* pvMem) { g_kMemoryManagerD3C0.Deallocate(pvMem); }
    virtual ~MapBaseD3C0()
    {
        RemoveAll();
        NiFreeD3C0(m_ppkHashTable);
    }
    virtual unsigned int KeyToHashIndex(const char* key) const;
    virtual bool IsKeysEqual(const char* key1, const char* key2) const;
    virtual void SetValue(NiTMapItem<const char*, void*>* pkItem, const char* key, void* val);
    virtual void ClearValue(NiTMapItem<const char*, void*>* pkItem);
    virtual NiTMapItem<const char*, void*>* NewItem();
    virtual void DeleteItem(NiTMapItem<const char*, void*>* pkItem);
    void RemoveAll()
    {
        for (unsigned int i = 0; i < m_uiHashSize; i++) {
            while (m_ppkHashTable[i]) {
                NiTMapItem<const char*, void*>* pkSave = m_ppkHashTable[i];
                m_ppkHashTable[i] = m_ppkHashTable[i]->m_pkNext;
                ClearValue(pkSave);
                DeleteItem(pkSave);
            }
        }
        m_uiCount = 0;
    }
    unsigned int m_uiHashSize;
    NiTMapItem<const char*, void*>** m_ppkHashTable;
    unsigned int m_uiCount;
};
class FUN_00a0d3c0 : public MapBaseD3C0 {
public:
    virtual ~FUN_00a0d3c0();
};
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(long volatile* value);
extern int DAT_0109b220;
extern const void* DAT_01094cfc[];
extern "C" char* __cdecl FUN_00a5b690(const char* text);
class FUN_00a7b2e0
{
public:
    const void** vtable;
    ~FUN_00a7b2e0();
    int m_04;
    int m_08;
    FUN_00a7b2e0();
};
class FUN_00a1f610 : public FUN_00a7b2e0
{
public:
    int m_0c;
    int m_10;
    FUN_00a1f610(int a, int b);
    void AssignFixedString(const NiFixedString& name);
};
// Scalar deleting destructor of a Tile subclass: its inline destructor releases the tile's
// resources unless flag 0x2000 is set, then the Tile base destructor runs and the memory goes
// back to the game heap.
struct TileBaseA0BBF0 {
    virtual ~TileBaseA0BBF0();
    int unk04; int unk08; int unk0C; int unk10; int unk14; int unk18; int unk1C;
    int unk20; int unk24; int unk28; int unk2C;
    unsigned int uiFlags;

    bool GetFlag(unsigned int uiFlag) const { return (uiFlags & uiFlag) != 0; }
    void Release();
    static void operator delete(void* p) { _g_memoryManager.Deallocate(p); }
};
struct FUN_00a0bbf0 : TileBaseA0BBF0 {
// @fnv 0x00a0bbf0
// pdb: TileText::`scalar deleting destructor' | Tile.obj | debug, vtable slot, medium
    virtual ~FUN_00a0bbf0()
    {
        if (!GetFlag(0x2000))
            Release();
    }
};
TileBaseA0BBF0* CreateTileA0BBF0()
{
    return new FUN_00a0bbf0;
}
void __cdecl _NiFree_00aa10f0(void* p);

struct A0D2A0_MapBase
{
    virtual ~A0D2A0_MapBase() { int unused[4]; (void)unused; ClearAll(); _NiFree_00aa10f0(m_ppkHashTable); }
    virtual void ClearAll();
    unsigned int m_uiHashSize;
    NiTMapItem<const char*, void*>** m_ppkHashTable;
    unsigned int m_uiCount;
};
struct A0D2A0_Map : A0D2A0_MapBase
{
    virtual ~A0D2A0_Map() { ClearAll(); }
};
struct A0D2A0_StringMap : A0D2A0_Map
{
    bool m_bCopy;
    virtual ~A0D2A0_StringMap();
};
void __cdecl S_00a04150_Free(void*);
struct S_00a04150_Elem {
    virtual ~S_00a04150_Elem();
};
struct S_00a04150_Class {
    int unk00;
    NiTPointerListBase<NiTPointerAllocator<unsigned int>, S_00a04150_Elem*> m_kNode;
    void Tile_DeleteChildren();
};

#include <math.h>
#include <cstdio>
#include <cstring>
#include "fnv_native_tile_action.h"
void __cdecl NotifyHandlersByKey(Tile::Value* source);

namespace fnv_00a09410 {
extern __declspec(thread) int DAT_012722b4;
__forceinline int GetMemoryContext() { return DAT_012722b4; }
__forceinline void SetMemoryContext(int value) { DAT_012722b4=value; }
struct ValueContext {
 int saved;
 __forceinline ValueContext() { saved=GetMemoryContext(); SetMemoryContext(13); }
 __forceinline ~ValueContext() { SetMemoryContext(saved); }
};
__forceinline float Minimum(float a,float b) { return a<b?a:b; }
__forceinline float Maximum(float a,float b) { return a>b?a:b; }
__forceinline float FloorValue(float a) { return (float)floor(a); }
__forceinline float CeilValue(float a) { return (float)ceil(a); }
__forceinline float AbsValue(float a) { return (float)fabs(a); }
__forceinline double RoundMultiple(float a,const float& b) { float quotient=a/b; return ((int)quotient+(quotient-(int)quotient<0.5?0:1))*b; }
}  // namespace fnv_00a09410
// @fnv 0x00a09410
// src: COMMUNITY 0x00a09410
// pdb: Tile::Value::SetFloat | Tile.obj | retail, upstream name already matches, high
// pdb params: afValue, abClearActions
// pdb locals: bforceUpdate
void Tile::Value::Evaluate(bool update)
{
 using namespace fnv_00a09410;
 if(!pTile || (pTile->uiFlags & 0x4000)) return;
 if((pTile->uiFlags & 0x10000) && m_iValueId!=4004) return;
 char* newNumberText_;
 char* oldNumberTextTmp;
 char* newText;
 int remaining;
 int digits2;
 int numberTmp;
 unsigned lengthVal3;
 float saved9;
 Value* resolvedA;
 int lookup4;
 Value* reference5;
 float operandTmp;
 const char* text3;
 int operationX;
 NativeTileAction* action43;
 bool changedVal3;
 float oldValue9;
 ValueContext context4_2;
 action43=actions;
 oldValue9=fValue;
 std::vector<float> stackVal;
 changedVal3=false;
 while(action43) {
  operandTmp=action43->GetFloat();
  text3=0;
  if(action43->GetReference()) {
   reference5=action43->GetReference();
   lookup4=0;
   text3=reference5->pString;
   if(reference5->m_iValueId>=10000) lookup4=MenuTraitIndex(reference5->m_iValueId);
   if(lookup4==-1) {
    resolvedA=reference5->pTile->GetIndexedTraitValue(reference5->m_iValueId,fnv_FloatToInt(fValue));
    if(resolvedA) { operandTmp=resolvedA->fValue; text3=resolvedA->pString; }
   }
  }
  operationX=action43->operation;
  if(operationX==2024) { stackVal.push_back(fValue); fValue=0; }
  else if(operationX==2025) {
   if(stackVal.empty()) return;
   saved9=stackVal.back();
   operationX=fnv_FloatToInt(action43->GetFloat());
   operandTmp=fValue;
   fValue=saved9;
   stackVal.pop_back();
  }
  switch(operationX) {
   case 2000:
    if(text3) {
     lengthVal3=strlen(text3);
     changedVal3=!pString || strcmp(pString,text3);
     newText=(char*)g_memoryManager.Allocate(lengthVal3+1);
     strcpy_s(newText,lengthVal3+1,text3);
     if(pString) g_memoryManager.Deallocate(pString);
     pString=newText;
    } else fValue=operandTmp;
    break;
   case 2001: fValue+=operandTmp; break;
   case 2002: fValue-=operandTmp; break;
   case 2003: fValue*=operandTmp; break;
   case 2004: if(operandTmp!=0.0) fValue/=operandTmp; break;
   case 2005: fValue=Minimum(fValue,operandTmp); break;
   case 2006: fValue=Maximum(fValue,operandTmp); break;
   case 2007: {
    // A nonzero float can round to zero. Check the actual integer divisor,
    // and avoid the signed division trap for INT_MIN % -1.
    const int divisor=fnv_FloatToInt(operandTmp);
    if(divisor!=0)
     fValue=divisor==-1 ? 0.0f : static_cast<float>(fnv_FloatToInt(fValue)%divisor);
   } break;
   case 2008: fValue=(double)FloorValue(fValue+operandTmp); break;
   case 2009: fValue=(double)CeilValue(fValue+operandTmp); break;
   case 2010: fValue=(double)AbsValue(fValue+operandTmp); break;
   case 2011: if(operandTmp!=0.0f) fValue=RoundMultiple(fValue,operandTmp); break;
   case 2012: fValue=fValue>operandTmp?1:0; break;
   case 2013: fValue=fValue>=operandTmp?1:0; break;
   case 2014: fValue=fValue==operandTmp?1:0; break;
   case 2015: fValue=fValue!=operandTmp?1:0; break;
   case 2016: fValue=fValue<operandTmp?1:0; break;
   case 2017: fValue=fValue<=operandTmp?1:0; break;
   case 2018:
    if(text3) fValue=fValue!=0.0 && text3?1:0;
    else fValue=fValue!=0.0 && operandTmp!=0.0?1:0;
    break;
   case 2019:
    if(text3) fValue=fValue!=0.0 || text3?1:0;
    else fValue=fValue!=0.0 || operandTmp!=0.0?1:0;
    break;
   case 2020:
    if(text3) fValue=!text3;
    else fValue=operandTmp==0.0?1:0;
    break;
   case 2021: if(operandTmp==0.0 && !text3) fValue=0; break;
   case 2022: if(operandTmp!=0.0 || text3) fValue=0; break;
  }
  action43=action43->next;
 }
 if(!pString) changedVal3=oldValue9!=fValue;
 if(oldValue9!=fValue && m_iValueId==4036) {
  numberTmp=fnv_FloatToInt(fValue);
  digits2=numberTmp==0;
  for(remaining=numberTmp;remaining;remaining/=10) ++digits2;
  if(numberTmp<0) ++digits2;
  if(!pString || (pString && strlen(pString)!=digits2)) {
   oldNumberTextTmp=pString; g_memoryManager.Deallocate(oldNumberTextTmp);
   newNumberText_=(char*)g_memoryManager.Allocate(digits2+1); pString=newNumberText_;
  }
  sprintf_s(pString,digits2+1,"%d",numberTmp);
  changedVal3=true;
 }
 if(changedVal3 || update) {
  NotifyHandlersByKey(this);
  if(pTile && !(pTile->uiFlags & 0x2000)) {
   if(!pTile->SetTraitValue(m_iValueId,fValue,pString)) pTile->FinalPostParse(m_iValueId,fValue,pString);
  }
 }
}

typedef unsigned short U16_02D40;
extern char str_01094a64[], str_01094a4c[], str_01021184[];
extern "C" char* __cdecl FUN_00ec7750(const char*, const char*);
extern "C" char* __cdecl FUN_00ec7690(const char*, int);
extern "C" void* __cdecl FUN_00ec61c0(void*, int, unsigned int);
extern "C" int __cdecl FUN_00ec8d5f(char*, unsigned int, const char*, unsigned int);
extern "C" int __cdecl FUN_00ec65a6(char*, unsigned int, const char*);
extern "C" char* __cdecl FUN_00ecc5f8(char*, const char*, char**);
extern "C" unsigned int __cdecl FUN_00ec6130(const char*);
extern void* __cdecl FormHeap_Allocate(unsigned);
extern void __cdecl FormHeapFreeAndLog_00401030(void*);
extern void* __cdecl FUN_00401460(void*, const void*, unsigned);
__forceinline int RenderCopyData(char* dest, unsigned capacity, const char* source) { return FUN_00ec65a6(dest, capacity, source); }
__forceinline void CopyPrefix(char* dest, const char* source, const char* begin) {
    unsigned length = begin - source;
    FUN_00ec8d5f(dest, length + 1, source, length);
}
__forceinline void CopyMiddle(char* dest, const char* begin, unsigned skip, const char* next) {
    unsigned length = next - begin - skip;
    FUN_00ec8d5f(dest, length + 1, begin + skip, length);
}
template<class T> __forceinline unsigned StringLength(const T* text) { return FUN_00ec6130(text); }
__forceinline unsigned CapacityMaximum(unsigned a, unsigned b) { return a > b ? a : b; }
__forceinline void StrMem::SetLength(unsigned int n) { length = n <= 65535U ? (unsigned short)n : 65535; }
__forceinline void StrMem::SetCapacity(unsigned int n) { capacity = n <= 65535U ? (unsigned short)n : 65535; }
__forceinline unsigned StrMem::MaxLength() const { return capacity; }
__forceinline void StrMem::Init() { text = 0; SetLength(0); SetCapacity(0); }
__forceinline StrMem::StrMem() { Init(); }
__forceinline StrMem::~StrMem() { Set(0, 0); }
__forceinline const char* StrMem::String() const { return text; }
__forceinline unsigned int StrMem::Length() const { return length == 65535 ? StringLength(text) : length; }
inline bool StrMem::Set(const char* apString, unsigned int aiMaxLen) {
    unsigned int length = apString ? StringLength(apString) : 0;
    unsigned int needed = CapacityMaximum(length, aiMaxLen);
    unsigned int previousCapacity = MaxLength();
    char* previousBuffer = this->text;
    if (needed <= previousCapacity) {
        if (needed) {
            if (apString) FUN_00401460(previousBuffer, apString, length + 1);
            else previousBuffer[0] = 0;
        } else {
            if (previousBuffer) delete[] previousBuffer;
            this->text = 0;
            needed = 0;
            SetCapacity(needed);
        }
    } else {
        char* old = previousBuffer;
        this->text = new char[needed + 1];
        if (apString) FUN_00401460(this->text, apString, length + 1);
        else this->text[0] = 0;
        if (old) delete[] old;
        SetCapacity(needed);
    }
    SetLength(length);
    return length != 0;
}
inline StrMem& StrMem::FUN_00404820(const char* apString) {
    if (apString) {
        const char* current = String();
        if (current) {
            unsigned int extra = apString ? StringLength(apString) : 0;
            unsigned int needed = Length() + extra;
            if (needed > MaxLength()) Set(current, needed);
            FUN_00401460(this->text + Length(), apString, extra + 1);
            SetLength(needed);
        } else Set(apString, 0);
    }
    return *this;
}
extern int __cdecl BSStringT_char_SPrintF(StrMem*, const char*, ...);
// @fnv 0x00a02d40
// src: XBOX_PDB 0x00a02d40
// pdb: Tile::InsertIncludedFiles | Tile.obj | retail, string-set bridge, high
// pdb params: apFile
// pdb locals: pstartIndex, pincludeIndex, strfinalVersion, bdone, strtempSize, strtemp, ptmpXML, strincludeFilename, iincludeTagLength, ptokenContext, pincludeIndex2
bool __cdecl Tile_InsertIncludedFiles(MenuValueDescriptor* apFile) {
    char* source3 = apFile->data;
    char* begin_2 = FUN_00ec7750(source3, str_01094a64);
    if (begin_2) {
        StrMem i;
        unsigned int h = apFile->length + 1;
        char* p9 = new char[h];
        FUN_00ec61c0(p9, 0, h);
        CopyPrefix(p9, source3, begin_2);
        i.Set(p9, 0x4000);
        bool a = false;
        while (!a) {
            StrMem tokenA;
            unsigned int skip = FUN_00ec7690(begin_2, '>') - begin_2 + 1;
            FUN_00ec61c0(p9, 0, h);
            char* context_2;
            FUN_00ecc5f8(begin_2, str_01021184, &context_2);
            BSStringT_char_SPrintF(&tokenA, str_01094a4c, FUN_00ecc5f8(0, str_01021184, &context_2));
            MenuValueDescriptor* record = Menu_GetXML(tokenA.String(), false);
            if (!record) {
                delete[] p9;
                return false;
            }
            i.FUN_00404820(record->data);
            delete record;
            char* next9 = FUN_00ec7750(begin_2 + skip, str_01094a64);
            FUN_00ec61c0(p9, 0, h);
            if (next9) {
                CopyMiddle(p9, begin_2, skip, next9);
                begin_2 = next9;
            } else {
                FUN_00ec65a6(p9, h, begin_2 + skip);
                a = true;
            }
            i.FUN_00404820(p9);

        }
        delete[] apFile->data;
        apFile->data = new char[i.Length() + 1];
        RenderCopyData(apFile->data, i.Length() + 1, i.String());
        apFile->length = i.Length();
        delete[] p9;
        Tile_InsertIncludedFiles(apFile);
        return true;
    }
    return false;
}
