#include "../../include/FnvFloatConstants.h"
#include "fnv_setting_globals.h"
#include "menu_storage.h"
#include <new>
#include <memory>
#include <cstring>
#include "fnv_native_tile_lookup.h"
#include "../../include/Interface.h"
#include "../../include/NiTMapItem.h"

// src/bsmenu/tile_ob1_variant.cpp - flag-variant unit created 2026-10-17 for tile.cpp functions whose originals inline helpers (/Od /Ob1).
// tile.cpp itself cannot take /Ob1 (its 50 accepted functions call those helpers out of line), so these come from a
// different object; same declarations as tile.cpp. Move them to their real unit once identified.

#include "../../include/BSStringT.h"
#include <cstdio>
#include "../../include/NiTListItem.h"
#include "../../include/NiTPointerListBase.h"
#include "../../include/TileShaderProperty.h"
#include "../../include/NiTexture.h"
#include "../../include/NiLayoutCheck.h"

#include "../../include/Tile__FloatAction.h"
#include "../../include/AutoMemContext.h"
#include "../../include/BSAudio.h"
#include "../../include/BSSoundHandle.h"
#include "../../include/Bound.h"
#include "../../include/NiAVObject.h"
#include "../../include/NiFixedString.h"
#include "../../include/NiNode.h"
#include "../../include/NiPoint3.h"
#include "../../include/Tile.h"
#include "../../include/Tile3D.h"
#include "../../include/TileImage.h"
#include "../../include/TileMenu.h"
#include "../../include/TileRect.h"
#include "../../include/TileText.h"
#include "../../include/NiPoint3.h"

class Script;
#include "../../include/BSSimpleList.h"
// Preserve the pointer operations that this unit inlined through layout_support.h.
template <class T> inline NiPointer<T>::NiPointer() { m_pObject = 0; if (m_pObject != 0) m_pObject->IncRefCount(); }
template <class T> inline NiPointer<T>::NiPointer(T* pkNew) { m_pObject = pkNew; if (m_pObject != 0) m_pObject->IncRefCount(); }
template <class T> inline NiPointer<T>::NiPointer(const NiPointer<T>& kSrc) { m_pObject = kSrc.m_pObject; if (m_pObject != 0) m_pObject->IncRefCount(); }
template <class T> inline NiPointer<T>::~NiPointer() { if (m_pObject != 0) m_pObject->DecRefCount(); }
template <class T> inline NiPointer<T>::operator T*() const { return m_pObject; }
template <class T> inline T* NiPointer<T>::operator->() const { return m_pObject; }
template <class T> inline NiPointer<T>& NiPointer<T>::operator=(T* pkNew) {
    if (m_pObject != pkNew) {
        if (m_pObject != 0) m_pObject->DecRefCount();
        m_pObject = pkNew;
        if (m_pObject != 0) m_pObject->IncRefCount();
    }
    return *this;
}
template <class T> inline NiPointer<T>& NiPointer<T>::operator=(const NiPointer<T>& kSrc) {
    if (m_pObject != kSrc.m_pObject) {
        if (m_pObject != 0) m_pObject->DecRefCount();
        m_pObject = kSrc.m_pObject;
        if (m_pObject != 0) m_pObject->IncRefCount();
    }
    return *this;
}
#include "../../include/Menu.h"
#include "../../include/GO.h"
#include "../../include/MemoryManager.h"

template <class T> inline const T* BSStringT<T>::String() const { return pString; }

class NiProperty;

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

inline ChildArray<ChildPtr<NiAVObject> >& NiNode::GetChildren() { return *(ChildArray<ChildPtr<NiAVObject> >*)((char*)this + 0xa0); }
struct PropHelper { TileShaderProperty* GetProperty(unsigned int auType); };
struct FUN_00a08720_t {
    void Tile_FadeIn3D(NiAVObject* apObject, float afPct);
};

// @fnv 0x00a08720
// src: COMMUNITY 0x00a08720
// pdb: LoadingMenu::FadeIn3D | LoadingMenu.obj | retail, call graph, low
// pdb note: debug build links it to Tile::FadeIn3D
// pdb params: apObject, afPct
// pdb locals: pnode, i, ptsp
void FUN_00a08720_t::Tile_FadeIn3D(NiAVObject* apObject, float afPct)
{
    NiNode* pnode2;
    unsigned int i;
    TileShaderProperty* ptsp;
    if (!apObject)
        return;
    pnode2 = apObject->IsSceneNode();
    for (i = 0; pnode2 && i < ((ChildArray<ChildPtr<NiAVObject> >*)((char*)pnode2 + 0xa0))->m_usSize; i++)
        Tile_FadeIn3D(((ChildArray<ChildPtr<NiAVObject> >*)((char*)pnode2 + 0xa0))->GetAt(i), afPct);
    if (apObject->IsGeometry()) {
        ptsp = ((PropHelper*)apObject)->GetProperty(3);
        if (ptsp)
            ptsp->fAlpha = afPct;
    }
}

typedef char _sizecheck_BSSoundHandle[sizeof(BSSoundHandle) == 12 ? 1 : -1];
struct FUN_00a0b110_shell : public Tile {
    void Tile_PlayTileSound(int);
};

struct FUN_00a011f0_shell {
    char const* Tile_GetString(int);
};

inline BSSoundHandle::BSSoundHandle() : iSoundID(0xffffffff), bAssumeSuccess(false), eState(ASSUMED_STATE_INITIALIZED) {}
inline BSSoundHandle::~BSSoundHandle() {}
inline BSSoundHandle& BSSoundHandle::operator=(const BSSoundHandle& rhs) {
    iSoundID = rhs.iSoundID;
    bAssumeSuccess = rhs.bAssumeSuccess;
    eState = rhs.eState;
    return *this;
}
// BSAudio still declares the legacy handle return type for this factory.
// Expose the same game entry point with the shared handle type.
class TileAudio : public BSAudio {
public:
    BSSoundHandle GetSoundHandleByEditorID(const char* apSoundName, unsigned int aiTypeFlags);
};
extern BSAudio* DAT_011f6d98;

inline BSAudio* GetAudio() {
    return DAT_011f6d98;
}

// @fnv 0x00a0b110
// src: XBOX_PDB 0x00a0b110
// pdb: Tile::PlayTileSound | Tile.obj | retail, upstream name already matches, high
// pdb params: aiSoundType
// pdb locals: strSoundName, soundHand, pmenu
void FUN_00a0b110_shell::Tile_PlayTileSound(int aiSoundType) {
    BSSoundHandle soundHand;
    const char* strSoundName = reinterpret_cast<FUN_00a011f0_shell*>(this)->Tile_GetString(aiSoundType);
    Menu* pmenu = GetMenu();

    if (pmenu && pmenu->xFadeState == 1 && strSoundName && *strSoundName) {
        soundHand = static_cast<TileAudio*>(GetAudio())->GetSoundHandleByEditorID(strSoundName, 0x121);
        soundHand.Play(false);
    }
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
// @fnv 0x00a0d390
// src: GUESS 0x00a0d390 (confidence: low)
// pdb: NiTStringTemplateMap<NiTPointerMap<char const *,int>,int>::IsKeysEqual | Tile.obj | debug, object-file run extension, low
// pdb params: pcKey1, pcKey2
void S00a0d390::ReleaseStorage_00a0d390()
{
    int pad1;
    int pad2;
    f0 = &DAT_01094e1c;
    ClearAll();
    _NiFreeAlias(f8);
}

struct EmptyPolymorphicObject {
    void* __vecDelDtor(unsigned int);
    char _pad_0[1];
};
typedef char _sizecheck_AutoTileLock[sizeof(EmptyPolymorphicObject) == 1 ? 1 : -1];
void __cdecl AutoTileLock_AutoTileLock();
void __cdecl _FUN_00a04500();

// AutoTileLock.h is not provided yet; retain the lock RAII definition until it is shared.
// pdb: class AutoTileLock, size 0x1, 0 members
struct AutoTileLock {
    AutoTileLock() { AutoTileLock_AutoTileLock(); }
    ~AutoTileLock() { _FUN_00a04500(); }
};

// @fnv 0x00a03c90
// src: COMMUNITY 0x00a03c90
// pdb: Tile::GetMenu | Tile.obj | retail, upstream name already matches, high
// pdb locals: __my_auto_tile_lock, ptile, pmenu
Menu* Tile::GetMenu()
{
    AutoTileLock lock;
    Tile* root = GetMenuTile();
    return root && root->GetType() == eMenu ? static_cast<TileMenu*>(root)->pMenu : nullptr;
}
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

// @fnv 0x00a0abe0
// pdb: Tile::Extra::~Extra | Tile.obj | debug, call graph, medium
FUN_00a0abe0::~FUN_00a0abe0() {
    void* arg;
    void* local1;
    void* local2;
    if (member_0c) {
        local2 = member_10->member_18;
        member_0c->member_28 = Tile_GetTileFromNode(local2);
        Member0C* p = member_0c;
        p->member_2c = 0;
    }
    member_0c = 0;
}

extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);
extern int EmptyFS;

// @fnv 0x00a0c190
Tile__TileTemplate::~Tile__TileTemplate()
{
    Clear();
}

// @fnv 0x00a012d0
void Tile::Set(int trait, float value, bool clearActions)
{
    if (auto* target = GetOrCreateTraitValue(trait)) {
        AutoTileLock lock;
        target->SetFloat(value, clearActions);
    }
}

// @fnv 0x00a01350
void Tile::Set(int trait, const char* text, bool clearActions)
{
    if (auto* target = GetOrCreateTraitValue(trait)) {
        AutoTileLock lock;
        target->SetString(text, clearActions);
    }
}
class ScrapHeapBuffer;
// @fnv 0x00a01860
// src: XBOX_PDB 0x00a01860
// pdb: Tile::TextToTrait | Tile.obj | retail, upstream name already matches, high
// pdb params: apText
// pdb locals: __my_auto_tile_lock, iret
int Tile_TextToTrait(const char* apText)
{
    AutoTileLock __my_auto_tile_lock;
    int iret = 0x80000000;
    MenuTraits().GetAt(apText, iret);
    return iret;
}

// @fnv 0x00a03da0
// Child selectors compare names exactly. Full-tree searches use _stricmp.
Tile* Tile::GetChildByName(const char* name)
{
    AutoTileLock lock;
    if (!name)
        return nullptr;
    for (auto* link = xChildren.m_pkHead; link; link = link->next) {
        Tile* child = link->tile;
        if (child->xName.pString && strcmp(child->xName.pString, name) == 0)
            return child;
        if (auto* nested = child->GetChildByName(name))
            return nested;
    }
    return nullptr;
}
namespace fnv_00a03f70 {
struct EmptyPolymorphicObject {
    void* __vecDelDtor(unsigned int);
    char _pad_0[1];
};
typedef char _sizecheck_AutoTileLock[sizeof(EmptyPolymorphicObject) == 1 ? 1 : -1];
struct FUN_00a03f70_shell : public Tile {
    Tile* Tile_GetFirstRefCopy(int, int*);
};

struct TileParent_00a03f70 {
    char pad[0x28];
    Tile* pParent;
    Tile* GetParent() { return pParent; }
};
struct TileAction_00a03f70 {
    virtual void v0();
    virtual Tile::Value* GetValue();
    int m_iValueId;
    TileAction_00a03f70* pNext;
};

// @fnv 0x00a03f70
// src: COMMUNITY 0x00a03f70
// pdb: Tile::GetFirstRefCopy | Tile.obj | retail, upstream name already matches, high
// pdb params: aiTrait, aiType
// pdb locals: __my_auto_tile_lock, pvalue, preturnTile, bfound, pcurrAction
Tile* FUN_00a03f70_shell::Tile_GetFirstRefCopy(int aiTrait, int* aiType)
{
    AutoTileLock __my_auto_tile_lock;
    Tile::Value* pvalue = GetValue(aiTrait);
    Tile* preturnTile = 0;
    if (pvalue) {
        TileAction_00a03f70* pcurrAction = *(TileAction_00a03f70**)((char*)pvalue + 0x10);
        bool bfound = false;
        while (pcurrAction && !bfound) {
            if (pcurrAction->m_iValueId == 0x7e7 && pcurrAction->GetValue()) {
                preturnTile = pcurrAction->GetValue()->pTile;
                *aiType = pcurrAction->GetValue()->m_iValueId;
                bfound = true;
            }
            pcurrAction = pcurrAction->pNext;
        }
    }
    else if (((TileParent_00a03f70*)this)->GetParent()) {
        return ((FUN_00a03f70_shell*)((TileParent_00a03f70*)this)->GetParent())->Tile_GetFirstRefCopy(aiTrait, aiType);
    }
    return preturnTile;
}
}  // namespace fnv_00a03f70

struct FUN_00a087d0_shell : public Tile {
    void Tile_SetParent(Tile*, Tile*);
};

NiTListItem<Tile*>* NewItem_00a087d0();
template<> inline void* NiTListBase<NiTPointerAllocator<unsigned int>, Tile*>::GetHeadPos() const { return m_pkHead; }
template<> inline Tile*& NiTPointerListBase<NiTPointerAllocator<unsigned int>, Tile*>::GetNext(void*& kPos) {
        Tile** pElement = &((NiTListItem<Tile*>*)kPos)->m_element;
        kPos = ((NiTListItem<Tile*>*)kPos)->m_pkNext;
        return *pElement;
}
template<> inline void* NiTPointerListBase<NiTPointerAllocator<unsigned int>, Tile*>::InsertAfter(void* kPos, Tile* const& element) {
        NiTListItem<Tile*>* pkNode = NewItem_00a087d0();
        NiTListItem<Tile*>* pkA = 0;
        NiTListItem<Tile*>* pkB = 0;
        NiTListItem<Tile*>* pkC = 0;
        pkNode->m_element = element;
        NiTListItem<Tile*>* pkPrev = (NiTListItem<Tile*>*)kPos;
        pkA = pkB = pkC = pkPrev;
        pkNode->m_pkPrev = pkPrev;
        pkNode->m_pkNext = pkPrev->m_pkNext;
        if (pkPrev->m_pkNext) pkPrev->m_pkNext->m_pkPrev = pkNode; else m_pkTail = pkNode;
        pkPrev->m_pkNext = pkNode;
        m_kItemCount.m_uiCount++;
        return pkNode;
    }
template<> inline void NiTPointerListBase<NiTPointerAllocator<unsigned int>, Tile*>::AddTail(Tile* const& element) {
        NiTListItem<Tile*>* pkNode = NewItem_00a087d0();
        NiTListItem<Tile*>* pkA = 0;
        NiTListItem<Tile*>* pkB = 0;
        NiTListItem<Tile*>* pkC = 0;
        NiTListItem<Tile*>* pkD = 0;
        pkA = pkB = pkC = pkD = pkNode;
        pkNode->m_element = element;
        pkNode->m_pkNext = 0;
        pkNode->m_pkPrev = m_pkTail;
        if (m_pkTail) m_pkTail->m_pkNext = pkNode; else m_pkHead = pkNode;
        m_pkTail = pkNode;
        m_kItemCount.m_uiCount++;
    }

struct TileFlags_00a087d0 {
    char pad[0x30];
    unsigned int uiFlags;
    bool GetFlag(unsigned int uiFlag) const { return !!(uiFlags & uiFlag); }
};
template<> inline Script* NiTPointerListBase<NiTPointerAllocator<unsigned int>, Script*>::Remove(Script* const& element) {
        NiTListItem<Script*>* pkNode = m_pkHead;
        NiTListItem<Script*>* pkFound = 0;
        NiTListItem<Script*>* pkPrev = 0;
        NiTListItem<Script*>* pkNext = 0;
        Script* pResult = 0;
        unsigned int ItemUpdateArray = 0;
        while (pkNode) {
            if ((Script*)pkNode->m_element == element) { pkFound = pkNode; break; }
            pkNode = pkNode->m_pkNext;
        }
        if (!pkFound) return 0;
        pkPrev = pkFound->m_pkPrev;
        pkNext = pkFound->m_pkNext;
        if (pkPrev) pkPrev->m_pkNext = pkNext; else m_pkHead = pkNext;
        if (pkNext) pkNext->m_pkPrev = pkPrev; else m_pkTail = pkPrev;
        pResult = (Script*)pkFound->m_element;
        ItemUpdateArray = m_kItemCount.m_uiCount;
        m_kItemCount.m_uiCount = ItemUpdateArray - 1;
        NewItem_00a087d0();
        return pResult;
    }

typedef NiTPointerListBase<NiTPointerAllocator<unsigned int>, Script*> ScriptList_00a087d0;

// @fnv 0x00a087d0
// src: XBOX_PDB 0x00a087d0
// pdb: Tile::SetParent | Tile.obj | retail, upstream name already matches, high
// pdb params: apParent, apReplacedTile
// pdb locals: xelem, xlast_elem, got_it, pitem
void FUN_00a087d0_shell::Tile_SetParent(Tile* apParent, Tile* apReplacedTile)
{
    if (*(Tile**)((char*)this + 0x28) && !((TileFlags_00a087d0*)*(Tile**)((char*)this + 0x28))->GetFlag(0x2000)) {
        (*(Tile**)((char*)this + 0x28))->Set(0xfb6, (float)((*(Tile**)((char*)this + 0x28))->GetFloat(0xfb6) - 1.0), true);
        ((ScriptList_00a087d0*)((char*)*(Tile**)((char*)this + 0x28) + 4))->Remove((Script*)(Tile*)this);
    }
    *(Tile**)((char*)this + 0x28) = apParent;
    if (*(Tile**)((char*)this + 0x28)) {
        (*(Tile**)((char*)this + 0x28))->Set(0xfb6, (float)((*(Tile**)((char*)this + 0x28))->GetFloat(0xfb6) + 1.0), true);
        if (apReplacedTile) {
            void* xelem;
            void* xlast_elem;
            bool got_it = false;
            xlast_elem = 0;
            xelem = ((NiTPointerListBase<NiTPointerAllocator<unsigned int>, Tile*>*)((char*)*(Tile**)((char*)this + 0x28) + 4))->GetHeadPos();
            while (xelem) {
                xlast_elem = xelem;
                Tile* pitem = ((NiTPointerListBase<NiTPointerAllocator<unsigned int>, Tile*>*)((char*)*(Tile**)((char*)this + 0x28) + 4))->GetNext(xelem);
                if (pitem == apReplacedTile) {
                    ((ScriptList_00a087d0*)((char*)*(Tile**)((char*)this + 0x28) + 4))->Remove((Script*)(Tile*)this);
                    ((NiTPointerListBase<NiTPointerAllocator<unsigned int>, Tile*>*)((char*)*(Tile**)((char*)this + 0x28) + 4))->InsertAfter(xlast_elem, this);
                    got_it = true;
                    break;
                }
            }
            if (!got_it)
                ((NiTPointerListBase<NiTPointerAllocator<unsigned int>, Tile*>*)((char*)*(Tile**)((char*)this + 0x28) + 4))->AddTail(this);
        } else {
            ((NiTPointerListBase<NiTPointerAllocator<unsigned int>, Tile*>*)((char*)*(Tile**)((char*)this + 0x28) + 4))->AddTail(this);
        }
    }
}

extern MemoryManager _g_memoryManager;
// @fnv 0x00a0ad40
// pdb: Tile::BuildStorage::~BuildStorage | Tile.obj | retail, call graph, high
// pdb locals: plist, ptemp
TileBuildStorage::~TileBuildStorage()
{
    delete current;
    subTemplate = nullptr;
    // The first list link lives inside BuildStorage. Only the subsequent
    // links are allocated separately; template ownership may pass to Menu.
    for (Link* link = &templates; link; ) {
        Link* next = link->next;
        if (ownsTemplates)
            delete link->item;
        if (link != &templates)
            delete link;
        link = next;
    }
}

// PC 011f329c and 011f32dc: the ten spare tokens and their live count.
static Tile__TileTemplateItem* spareTokens[10]{};
static unsigned spareCount = 0;
// @fnv 0x00a0b8d0
// src: XBOX_PDB 0x00a0b8d0
// pdb: Tile::TileTemplate::ThrowAway | Tile.obj | retail, upstream name already matches, high
// pdb params: apItem
void __cdecl Tile_TileTemplate_ThrowAway(Tile__TileTemplateItem* item)
{
    if (spareCount < 10)
        spareTokens[spareCount++] = item;
    else
        delete item;
}
// @fnv 0x00a0bb00
static bool IsUserTrait(const char* name)
{
    return name && (name[0] == '_' || (name[0] == '&' && name[1] == '_'));
}
static int DAT_011a6d74 = 10000; // initial PC user trait ID

// @fnv 0x00a00940
// src: XBOX_PDB 0x00a00940
// pdb: Tile::AddUserTrait | Tile.obj | retail, upstream name already matches, high
// pdb params: apString, aiIndex
// pdb locals: __my_auto_tile_lock, iret
int __cdecl Tile_AddUserTrait(char const* apString, int aiIndex)
{
    AutoTileLock __my_auto_tile_lock;
    int existing;
    if (MenuTraits().GetAt(apString, existing))
        return existing;
    if (aiIndex == -1)
    {
        aiIndex = DAT_011a6d74;
        DAT_011a6d74 = DAT_011a6d74 + 1;
    }

    if (aiIndex >= 10000 && IsUserTrait(apString))
    {
        Tile_AddToTable(apString, aiIndex);
        return aiIndex;
    }

    return 0x80000000;
}

// @fnv 0x009ff8a0
// src: COMMUNITY 0x009ff8a0
// pdb: Tile::AddToTable | Tile.obj | retail, upstream name already matches, high
// pdb params: apText, aiIndex
// pdb locals: __my_auto_tile_lock, iextradata
void __cdecl Tile_AddToTable(char const* apText, int aiIndex)
{
    if (!apText || !*apText)
        return;
    AutoTileLock lock;
    MenuTraits().SetAt(apText, aiIndex);
    if (IsUserTrait(apText) && aiIndex >= 10000) {
        if (DAT_011a6d74 <= aiIndex)
            DAT_011a6d74 = aiIndex + 1;
        const int index = Tile_GetExtraDataFromTraitName(apText);
        if (index != 0)
            SetMenuTraitIndex(aiIndex, index);
    }
}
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
// @fnv 0x00a00b50
// src: COMMUNITY 0x00a00b50
// pdb: Tile::SetMenuDeleting | Tile.obj | retail, upstream name already matches, high
// pdb locals: __my_auto_tile_lock, xelem
void TileObject::Tile_SetMenuDeleting() {
    AutoTileLock lock;
    if (!GetFlag(0x2000) && !GetFlag(0x4000)) {
        uiFlags |= 0x4000;
        TileNode* iter = unk04;
        TileNode* current = iter;
        while (current) {
            TileObject** pChild = &current->pTile;
            current = current->pkNext;
            (*pChild)->Tile_SetMenuDeleting();
        }
    }
}

// @fnv 0x00a01a70
// src: COMMUNITY 0x00a01a70
// pdb: Tile::TraitToText | Tile.obj | retail, upstream name already matches, high
// pdb params: aiTrait
// pdb locals: piter, pkey, itrait
const char* __cdecl Tile_TraitToText(int aiTrait)
{
    auto& traits = MenuTraits();
    auto* pos = traits.GetFirstPos();
    while (pos) {
        const char* key;
        int value;
        traits.GetNext(pos, key, value);
        if (value == aiTrait)
            return key;
    }
    return nullptr;
}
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

struct TileList {
    NiTListItem<FlaggedTile*>* m_pkHead;
    NiTListItem<FlaggedTile*>* m_pkTail;
    unsigned int m_uiCount;
    void AddTail(FlaggedTile* const& element) {
        NiTListItem<FlaggedTile*>* pkNode = NewTileListNode();
        NiTListItem<FlaggedTile*>* pkA = 0;
        pkA = pkNode;
        pkNode->m_element = element;
        pkNode->m_pkNext = 0;
        pkNode->m_pkPrev = m_pkTail;
        if (m_pkTail) m_pkTail->m_pkNext = pkNode; else m_pkHead = pkNode;
        m_pkTail = pkNode;
        m_uiCount++;
    }
    FlaggedTile* Remove(FlaggedTile*& element) {
        NiTListItem<FlaggedTile*>* pkNode = m_pkHead;
        NiTListItem<FlaggedTile*>* pkFound = 0;
        NiTListItem<FlaggedTile*>* pkPrev = 0;
        NiTListItem<FlaggedTile*>* pkNext = 0;
        FlaggedTile* pResult = 0;
        unsigned int ItemUpdateArray = 0;
        NiTListItem<FlaggedTile*>* pkX = 0;
        NiTListItem<FlaggedTile*>* pkY = 0;
        NiTListItem<FlaggedTile*>* pkZ = 0;
        pkX = pkY = pkZ = pkFound;
        while (pkNode) {
            if (pkNode->m_element == element) { pkFound = pkNode; break; }
            pkNode = pkNode->m_pkNext;
        }
        if (!pkFound) return 0;
        pkPrev = pkFound->m_pkPrev;
        pkNext = pkFound->m_pkNext;
        if (pkPrev) pkPrev->m_pkNext = pkNext; else m_pkHead = pkNext;
        if (pkNext) pkNext->m_pkPrev = pkPrev; else m_pkTail = pkPrev;
        pResult = pkFound->m_element;
        ItemUpdateArray = m_uiCount;
        m_uiCount = ItemUpdateArray - 1;
        FreeTileListNode(pkFound);
        return pResult;
    }
};

extern TileList g_kPendingTiles;
extern TileList g_kRemovedTiles;

// @fnv 0x00a07690
// src: XBOX_PDB 0x00a07690
// pdb: Tile::AddDirtyTile | Tile.obj | retail, upstream name already matches, high
// pdb params: apTile
// pdb locals: __my_auto_tile_lock
void __cdecl Tile_AddDirtyTile(FlaggedTile* apTile) {
    if (!apTile) return;
    TileLockGuard kLock;
    if (!apTile->GetFlag(0x400)) {
        g_kPendingTiles.AddTail(apTile);
        apTile->SetFlag<0x400>(true);
    }
    if (apTile->GetFlag(0x800)) {
        g_kRemovedTiles.Remove(apTile);
        apTile->SetFlag<0x800>(false);
    }
}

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

// @fnv 0x00a0b1f0
// src: XBOX_PDB 0x00a0b1f0
// pdb: Tile::GetShaderProperty | Tile.obj | debug, upstream name already matches, high
// pdb locals: pmodel, ptsp, pgeom
TileShaderProperty* A0B1F0Tile::Tile_GetShaderProperty() {
    TileShaderProperty* pkProperty = 0;
    NiNode* pkNode = GetNode();
    NiAVObject* pkCurrentObject = pkNode ? A0B1F0GetChild(pkNode, 0) : 0;
    if (pkCurrentObject)
        pkProperty = reinterpret_cast<PropHelper*>(pkCurrentObject)->GetProperty(3);
    return pkProperty;
}

extern int DAT_01094d9c;

extern MemoryManager DAT_011f6238;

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

// @fnv 0x00a0d220
// pdb: Tile::MenuStringMap::`scalar deleting destructor' | Tile.obj | retail, vtable slot, high
FUN_00a0d220_cls* FUN_00a0d220_cls::FUN_00a0d220(unsigned int auiFlags)
{
    FUN_00a0d220_frame frame;
    m_vptr = (int)&DAT_01094d9c;
    BaseCleanup();
    if (auiFlags & 1) {
        DAT_011f6238.Deallocate(this);
    }
    return this;
}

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

// @fnv 0x00a0d280
// src: GUESS 0x00a0d280 (confidence: low)
void FUN_00a0d280_cls::ProcessState_00a0d280()
{
    TileScratch_00a0d280 scratch;
    (void)scratch;
    m_sub.NiGeometry_AddProperty();
}


extern MemoryManager g_mm;


// @fnv 0x00a0ae70
Tile__TileTemplate* TileBuildStorage::NewSubTemplate(const char* name)
{
    Link* tail = &templates;
    while (tail->next)
        tail = tail->next;
    if (tail->item)
        tail = tail->next = new Link{};
    tail->item = new Tile__TileTemplate(name, this);
    return tail->item;
}
struct NiTexture;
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
// @fnv 0x00a0b020
// src: XBOX_PDB 0x00a0b020
// pdb: Tile::ForceTextureRelease | Tile.obj | retail, upstream name already matches, high
// pdb locals: xelem, xnode, ptsp, ptile
void A0B020Tile::Tile_ForceTextureRelease()
{
    NiTListItem<A0B020Child*>* pos2;
    NiAVObject* pNewkChild;
    TileShaderProperty* pkProp;
    A0B020Child* pkTile;
    if (GetNode())
    {
        pNewkChild = A0B1F0GetChild(GetNode(), 0);
        if (GetType() == 0x386 && pNewkChild)
        {
            pkProp = ((PropHelper*)pNewkChild)->GetProperty(3);
            if (pkProp)
            {
                pkProp->SetTileTexture(0);
                reinterpret_cast<Tile*>(this)->Tile_SetChangeFlag(0x20);
            }
        }
    }
    pos2 = m_kChildList.GetHeadPos();
    while (pos2)
    {
        pkTile = m_kChildList.GetNext(pos2);
        if (!reinterpret_cast<Tile*>(pkTile)->GetMenu()) pkTile->v07();
    }
}

// @fnv 0x00a0ba50
void __cdecl Tile_DeleteGlobalItems()
{
    while (spareCount) {
        delete spareTokens[--spareCount];
        spareTokens[spareCount] = nullptr;
    }
}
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

// @fnv 0x00a03eb0
// src: XBOX_PDB 0x00a03eb0
// pdb: Tile::GetChildByID | Tile.obj | retail, upstream name already matches, high
// pdb params: aiID
// pdb locals: __my_auto_tile_lock, xelem, ptile
Tile* TileFloatList::Tile_GetChildByID(int aiID)
{
    TileSearchLock kLock;
    NiTListItem<Tile*>* kPos = GetHeadPos();
    while (kPos) {
        Tile* pkTile = GetNext(kPos);
        if (pkTile->GetFloat(0xfaa) == aiID)
            return pkTile;
    }
    return 0;
}


// @fnv 0x00a0ac80
// pdb: Tile::BuildStorage::BuildStorage | Tile.obj | retail, call graph, high
TileBuildStorage::TileBuildStorage()
    : current(new Tile__TileTemplate("main", this)), templates{},
      subTemplate(nullptr), ownsTemplates(true)
{
}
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

class TileV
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

// @fnv 0x00a0b420
// src: GUESS 0x00a0b420 (confidence: low)
// pdb: Tile::RecursiveColorUpdate | Tile.obj | debug, object-file gap fill, medium
// pdb params: pColorIDList, afInheritedVal
// pdb locals: piter, fval
void TileV::ProcessEntries_00a0b420(TileValueV* pValues, float fValue)
{
    FnvTileLock aKLock;
    float f = GetFloat(0xff4);
    if (f == 0.0)
        f = fValue;
    {
    int iValue3 = (int)f;
    if (HasValue(pValues, iValue3))
        reinterpret_cast<Tile*>(this)->Tile_SetChangeFlag(8);
    }
    NiTListItem<TileV*>* pkIter = GetHeadPos();
    while (pkIter)
        GetNext(pkIter)->ProcessEntries_00a0b420(pValues, f);
}

extern "C" void* __cdecl memcpy(void*, const void*, size_t);
#pragma intrinsic(memcpy)
inline NiPoint3::NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
inline NiPoint3 NiPoint3::operator-(const NiPoint3& kRhs) const { return NiPoint3(x-kRhs.x,y-kRhs.y,z-kRhs.z); }
inline NiPoint3 NiPoint3::operator+(const NiPoint3& kRhs) const { return NiPoint3(x+kRhs.x,y+kRhs.y,z+kRhs.z); }
void NiSinCos_004169a0(float,float&,float&);
struct Mat { float m00,m01,m02,m10,m11,m12,m20,m21,m22; void FUN_0043f850(float fAngle) { float sn,cs; NiSinCos_004169a0(fAngle,sn,cs); float negativeSin=-sn; float cosine=cs; m00=cosine; m01=0; m02=negativeSin; m10=0; m11=1; m12=0; m20=sn; m21=0; m22=cosine; } NiPoint3 FUN_004b4500(const NiPoint3* v) { return NiPoint3(m00*v->x+m01*v->y+m02*v->z,m10*v->x+m11*v->y+m12*v->z,m20*v->x+m21*v->y+m22*v->z); } };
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
 memcpy(&object->translation, &((center+pivot)-rotation.FUN_004b4500(&pivot)), sizeof(NiPoint3));
}
__forceinline void ReadSceneType(Scene* object, Rtti*& type, bool& valid) {
 type=object->GetRTTI();
 while(type) { if(type==&g_011f4a40) {valid=true;return;} type=type->parent; }
 valid=false;
}
struct TileWork;
struct Link { Link* next; Link* prev; TileWork* item; };
// TileWorkLinkList: unit-local list of TileWork links whose First/Next 0x00a0b520 inlines (/Ob1), not the shared TileWorkList (out-of-line First/Next)
struct TileWorkLinkList { Link* head; __forceinline Link* First() { return head; }
__forceinline TileWork* Next(Link*& pos) { TileWork** data=&pos->item; pos=pos->next; return *data; } };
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
// @fnv 0x00a0b520
// src: COMMUNITY 0x00a0b520
// pdb: Tile::RecursiveRotationUpdate | Tile.obj | debug, object-file gap fill, medium
// pdb locals: Itor, pChildTile, fParentY, fParentRotateAxisY, fChildY, fChildX, fParentRotateAxisX, fParentX, xpos, fdepth, pnode, a, mrot, axisPoint, ptri
void TileWork::Tile_ApplyRotationOnChildren() {
 float local37;
 float local35;
 bool valid_31;
 Rtti* type3;
 Scene* objectX;
 Scene** sceneEntryX;
 Scene* model_2;
 Scene* node1;
 TileWork** local14;
 Link* first;
 Mat rotationA;
 NiPoint3 pivotA;
 Scene* found;
 unsigned indexB;
 NiPoint3 center;
 float depth_;
 Scene* rootUpdate6;
 float yg1;
 float heightSquaredX;
 float cy5;
 float cx2;
 float widthTmp;
 float x15;
 TileWork* childVal5;
 Link* pos2;
 first=children; pos2=first;
 while(pos2) {
 local14=&pos2->item; pos2=pos2->next; childVal5=*local14;
 if(childVal5) {
 x15=ReadTrait(4001);
 yg1=ReadTrait(4002);
 widthTmp=ReadTrait(4091);
 heightSquaredX=ReadTrait(4092);
 cx2=childVal5->ReadTrait(4001);
 cy5=childVal5->ReadTrait(4002);
 if(ReadBooleanTrait(4008)) { cx2+=x15; cy5+=yg1; }
 childVal5->WriteTrait(4091,x15+widthTmp-cx2,true);
 childVal5->WriteTrait(4092,yg1+heightSquaredX-cy5,true);
 childVal5->WriteTrait(4090,ReadTrait(4090),true);
 if(childVal5->ReadBooleanTrait(4008) && childVal5->Kind()==902) {
 depth_=childVal5->ReadTrait(4013);
 center = NiPoint3::ZERO;
 node1=childVal5->model; memcpy(&node1->translation, &center, sizeof(center));
 center.x+=childVal5->ReadTrait(4001);
 center.z+=-childVal5->ReadTrait(4002);
 center.y+=depth_*DAT_0106f290;
 model_2=childVal5->model; rootUpdate6=model_2;
 for(indexB=0;rootUpdate6 && indexB<rootUpdate6->count;++indexB) {
 sceneEntryX=&rootUpdate6->children[indexB]; objectX=*sceneEntryX;
 if(!objectX) found=0;
 else {
 ReadSceneType(objectX,type3,valid_31);
 found=valid_31?objectX:0;
 }
 local37=childVal5->ReadTrait(4091);
 local35=-childVal5->ReadTrait(4092);
 {pivotA.x=local37; pivotA.y=0; pivotA.z=local35;}

 rotationA.FUN_0043f850(childVal5->ReadTrait(4090));
 if(found) {
 found->rotation=rotationA;
 TranslateScene(found,rotationA,center,pivotA);
 }
 }
 }
 childVal5->Tile_ApplyRotationOnChildren();
 }
 }
}

// Token text uses the same BSStringT<char> allocation and cleanup as Core.
// @fnv 0x00a0b950
Tile__TileTemplateItem* Tile_TileTemplate_GetItem(int command, float value, const char* text, int integer, unsigned line)
{
    const bool reuse = spareCount != 0;
    auto* item = reuse ? spareTokens[--spareCount] : new Tile__TileTemplateItem;
    item->kind = command;
    item->value = value;
    item->text.Set(text, reuse ? 0 : 31);
    item->integer = integer;
    item->line = line;
    return item;
}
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

// @fnv 0x00a0c020
// src: XBOX_PDB 0x00a0c020
// pdb: Tile::RefValueAction::QFloat | Tile.obj | debug, upstream name already matches, high
float Target_00a0c020::Tile_RefValueAction_QFloat() {
    return unk0c ? unk0c->GetVal() : 0.0f;
}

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

// @fnv 0x00ac5490
// pdb: BSFaceGenBinaryFile::BSFaceGenBinaryFile | binaryFile.obj | retail, object-file run extension, high
// pdb params: apString
FUN_00ac5490::FUN_00ac5490(S00ac5490_Str apString) : S00ac5490_Base(apString)
{
    int d1;
    unk40 = 0;
    unk44 = 0;
}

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

// @fnv 0x009ff340
// pdb: Tile::~Tile | Tile.obj | retail, string-set bridge, high
FUN_009ff340::~FUN_009ff340()
{
    EnterCriticalSection((_RTL_CRITICAL_SECTION*)&DAT_011f3330);
    Interface_TileIsBeingDeleted(this);
    if (!GetFlag(0x2000)) {
        Warning_005b5e40(str_01093f44);
        Tile_Release();
    }
    if (GetFlag(0x400))
        DAT_011f3318.FUN_0057c730(this);
    SetFlag<0x400>(false);
    if (DAT_011f3324.FUN_0057c730(this) && GetFlag(0x800))
        --DAT_011f32d8;
    SetFlag<0x800>(false);
    SetFlag<0x1000>(false);
    S009ff340_Detach(m2c.m_obj);
    LeaveCriticalSection((_RTL_CRITICAL_SECTION*)&DAT_011f3330);
}

namespace fnv_009ff690 {
extern __declspec(thread) int DAT_012722b4;
__forceinline int GetMemoryContext() { return DAT_012722b4; }
__forceinline void SetMemoryContext(int context) { DAT_012722b4 = context; }
struct MemoryContextGuard {
    int previous;
    __forceinline MemoryContextGuard(int context) {
        previous = GetMemoryContext();
        SetMemoryContext(context);
    }
    __forceinline ~MemoryContextGuard() { SetMemoryContext(previous); }
};
void __cdecl AutoTileLock_AutoTileLock();
void __cdecl Object___imp__LeaveCriticalSection_Thunk();
struct TileReleaseLock { __forceinline ~TileReleaseLock() { Object___imp__LeaveCriticalSection_Thunk(); } };
extern MemoryManager DAT_011f6238;
struct ReleaseValue {
    __forceinline ~ReleaseValue();
    static __forceinline void operator delete(void* memory) {
        DAT_011f6238.Deallocate(memory);
    }
};
struct ReleaseArray {
    void* vtable;
    ReleaseValue** buffer;
    unsigned int size;
    unsigned int capacity;
    __forceinline unsigned int GetSize() { return size; }
    inline void DestroyElements(ReleaseValue**, unsigned int count) {
        for (unsigned int index = 0; index < count; ++index) {}
    }
    void FreeStorage();
    inline void FUN_008454f0(bool freeMemory) {
        if (buffer) {
            DestroyElements(buffer, size);
            if (freeMemory) { FreeStorage(); buffer = 0; capacity = 0; }
            size = 0;
        }
    }
};
struct ReleaseNode {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void RemoveObject(ReleaseNode*);
    unsigned int references;
    void* name;
    void* extraData;
    unsigned short extraSize;
    unsigned short extraCapacity;
    unsigned int flags;
    ReleaseNode* parent;
    __forceinline ReleaseNode* GetParent() { return parent; }
};
struct ReleaseChild { virtual ~ReleaseChild(); };
struct ReleaseLink { ReleaseLink* next; ReleaseLink* prev; ReleaseChild* value; };
struct ChildPoolBlock { ChildPoolBlock* next; void* data; };
extern ChildPoolBlock* DAT_011c5f58;
unsigned int __cdecl gm_GetCurrentThreadId();
int __cdecl BSAtomicCompareExchange(volatile long*, long, long);
void __cdecl BSSleep(unsigned long);
void __cdecl ProgramFlow();
struct ChildPoolLock {
    volatile long thread;
    unsigned int depth;
    inline void Lock(const char*) {
        unsigned int id = gm_GetCurrentThreadId();
        if (thread == id) ++depth;
        else {
            unsigned int retries = 0;
            while (BSAtomicCompareExchange(&thread, 0, id)) {
                ++retries;
                if (retries > 10000) BSSleep(1);
                else BSSleep(0);
            }
            ProgramFlow();
            depth = 1;
        }
    }
    void Unlock();
};
extern ChildPoolLock g_011c5f80;
struct ChildAllocator {
    unsigned int count;
    __forceinline void Deallocate(void* pointer) {
        g_011c5f80.Lock(0);
        ChildPoolBlock* block = (ChildPoolBlock*)pointer;
        block->data = 0;
        block->next = DAT_011c5f58;
        DAT_011c5f58 = block;
        g_011c5f80.Unlock();
    }
};
struct ReleaseChildren {
    ReleaseLink* head; ReleaseLink* tail; ChildAllocator allocator;
    __forceinline unsigned int GetCount() { return allocator.count; }
    __forceinline void DeleteItem(ReleaseLink* item) {
        item->value = 0;
        allocator.Deallocate(item);
    }
    inline ReleaseChild* PopFrontScript() {
        ReleaseLink* old = head;
        head = head->next;
        if (head) head->prev = 0;
        else tail = 0;
        ReleaseChild* value = old->value;
        DeleteItem(old);
        --allocator.count;
        return value;
    }
};
struct ReleaseTile {
    void* vtable;
    ReleaseChildren children;
    ReleaseArray values;
    BSStringT<char> name;
    Tile* parent;
    NiPointer<ReleaseNode> node;
    unsigned int flags;
    void Tile_SetMenuDeleting();
    void Tile_SeverExtraData();
    void Tile_SetParent(Tile*, Tile*);
    void RemoveFadeItemsForTile(unsigned int);
    void Tile_Release();
};
void __cdecl Interface_TileIsBeingDeleted(ReleaseTile*);
// @fnv 0x009ff690
// src: COMMUNITY 0x009ff690
// pdb: Tile::Release | Tile.obj | retail, upstream name already matches, high
// pdb locals: __my_auto_tile_lock, tempMemContext, i
void ReleaseTile::Tile_Release() {
    unsigned int i;
    MemoryContextGuard guard(13);
    AutoTileLock_AutoTileLock();
    TileReleaseLock lock;
    Tile_SetMenuDeleting();
    Interface_TileIsBeingDeleted(this);
    flags |= 0x2000;
    Tile_SeverExtraData();
    Tile_SetParent(0, 0);
    for (i = 0; i < values.GetSize(); ++i) {
        delete values.buffer[i];
    }
    values.FUN_008454f0(true);
    RemoveFadeItemsForTile(0x80000000);
    if (node && node->GetParent()) {
        node->GetParent()->RemoveObject(node);
    }
    while (children.GetCount()) {
        delete children.PopFrontScript();
    }
}
}  // namespace fnv_009ff690

namespace fnv_00a00a30 {

extern MemoryManager DAT_011f6238;

void __cdecl AutoTileLock_AutoTileLock(); // EnterCriticalSection on the menu lock
void __cdecl Object___imp__LeaveCriticalSection_Thunk(); // LeaveCriticalSection

class TileTemplateA00 {
public:
    ~TileTemplateA00(); // FUN_00a0bb50
    static void operator delete(void* pvMem) { DAT_011f6238.Deallocate(pvMem); }
};

class FadeNodeA00 {
public:
    static void operator delete(void* pvMem) { DAT_011f6238.Deallocate(pvMem); }
};

template <class T> class SimpleListA00 {
public:
    static void operator delete(void* pvMem) { DAT_011f6238.Deallocate(pvMem); }
    ~SimpleListA00() {}

// src: GUESS 0x00ae83e0 (confidence: low)
    void ProcessEntries_00ae83e0()
    {
        while (m_pkNext)
        {
            SimpleListA00<T>* pkNext = m_pkNext->m_pkNext;
            m_pkNext->m_pkNext = 0;
            delete m_pkNext;
            m_pkNext = pkNext;
        }
        m_item = 0;
    }

    T m_item;
    SimpleListA00<T>* m_pkNext;
};

extern SimpleListA00<TileTemplateA00*> DAT_011f3350;
extern SimpleListA00<FadeNodeA00*> DAT_011f3348;

class MenuLockA00 {
public:
    MenuLockA00() { AutoTileLock_AutoTileLock(); }
    ~MenuLockA00() { Object___imp__LeaveCriticalSection_Thunk(); }
};

// @fnv 0x00a00a30
// src: COMMUNITY 0x00a00a30
// pdb: Tile::FreeTraitList | Tile.obj | retail, upstream name already matches, high
// pdb locals: __my_auto_tile_lock, pcurrEntry, premove
void __cdecl Tile_FreeTraitList()
{
    MenuLockA00 kLock;
    ClearMenuTraits();

    for (SimpleListA00<TileTemplateA00*>* pkIter = &DAT_011f3350; pkIter && pkIter->m_item; pkIter = pkIter->m_pkNext)
    {
        delete pkIter->m_item;
    }
    DAT_011f3350.ProcessEntries_00ae83e0();

    for (SimpleListA00<FadeNodeA00*>* pkIter2 = &DAT_011f3348; pkIter2 && pkIter2->m_item; pkIter2 = pkIter2->m_pkNext)
    {
        delete pkIter2->m_item;
    }
    DAT_011f3348.ProcessEntries_00ae83e0();
}
}  // namespace fnv_00a00a30

namespace fnv_00a00c20 {
extern MemoryManager DAT_011f6238;
}
__forceinline TileRect::TileRect() {}
__forceinline TileMenu::TileMenu() : unk3c(0) {}
__forceinline TileText::TileText(Tile3D* parent) {
    if (parent) SetParent(parent, 0);
    unk48 = 0;
}

namespace fnv_00a00c20 {
struct NodeRef { void Assign(int); int value; };
struct SmallArray {
    void* data; unsigned short size; unsigned short capacity;
    __forceinline SmallArray(unsigned int count=0, unsigned int limit=0) {
        void* initialData = 0;
        unsigned int elementLimit = 0xffff;
        unsigned int initialSize = count > elementLimit ? elementLimit : count;
        unsigned int initialCapacity = limit > elementLimit ? elementLimit : limit;
        data = initialData; size = (unsigned short)initialSize; capacity = (unsigned short)initialCapacity;
    }
    ~SmallArray();
};

// Tile3D as the factory allocates it (0x50 bytes, constructor 0x00a0bc80). The shared Tile3D now has the same layout,
// but on it the factory's frame is 40 bytes short of the original's 0x74, space this view's inline constructors
// account for, so the factory keeps the view under its own name.
namespace tile_factory {
struct Tile3D_FactoryView : ::Tile {
    static __forceinline void* operator new(unsigned int bytes) {
        return DAT_011f6238.Allocate(bytes);
    }
    static __forceinline void operator delete(void* memory) {
        DAT_011f6238.Deallocate(memory);
    }
    inline Tile3D_FactoryView() { reinterpret_cast<NodeRef*>(&spModel)->Assign(0); m_pParent=0; unk3c=0; }
    void* m_pParent;
    int unk3c;
    SmallArray first;
    SmallArray second;
};
}
struct FUN_00a21660 : TileImage {
    FUN_00a21660();
};
// @fnv 0x00a00c20
// src: COMMUNITY 0x00a00c20
// pdb: Tile::BuildTile | Tile.obj | debug, object-file gap fill, medium
// pdb params: aeTiletype
Tile* __cdecl Tile_CreateByID(int aiType)
{
    switch (aiType) {
    case 0x385: return (Tile*)new TileRect;
    case 0x386:
    case 0x38a: return (Tile*)new TileImage;
    case 0x388: return (Tile*)new tile_factory::Tile3D_FactoryView;
    case 0x387: return (Tile*)new TileText;
    case 0x389: return (Tile*)new TileMenu;
    case 0x38c: return (Tile*)new FUN_00a21660;
    }
    return 0;
}
}  // namespace fnv_00a00c20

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

// Tile's node at +0x2c supplies the extra-data list; only this unshared method is added.
class UpdateRegistration : public Tile {
public:
    ListA01* GetList() const { return reinterpret_cast<ListA01*>(spModel.m_pObject); }
    void Tile_SeverExtraData();
};

inline void IncRefA01(ActionA01*& pkObject) { pkObject->IncRefCount(); }
inline void DecRefA01(ActionA01*& pkObject) { pkObject->DecRefCount(); }

inline ActionA01* ListA01::FindN(void* pKey)
{
    ActionA01* pkFound = (ActionA01*)FUN_00a5bdd0(pKey);
    return pkFound;
}

// @fnv 0x00a01750
// src: XBOX_PDB 0x00a01750
// pdb: Tile::SeverExtraData | Tile.obj | retail, upstream name already matches, high
// pdb locals: __my_auto_tile_lock, spextra
void UpdateRegistration::Tile_SeverExtraData()
{
    MenuLockA01 kLock;
    if (!GetList() || !GetList()->GetCount())
        return;

    NiPointer<ActionA01> spAction = (ActionA01*)GetList()->FUN_00a5bdd0(GetActionKeyA01());
    if (spAction)
        spAction->m_pkOwnerManager = 0;
}

namespace fnv_00a01e20 {
extern MemoryManager DAT_011f6238;
static unsigned char DAT_011f32c8; // shared parse error, also checked by ReadFile
extern const char DAT_01094a08[];
extern const char DAT_01094a3c[];
extern const char DAT_010949f0[];
extern const char DAT_010949d8[];
extern const char DAT_010949b0[];
extern const char DAT_0109498c[];
extern const char DAT_01094970[];
extern const char DAT_01094934[];
extern const char DAT_01094904[];
extern const char DAT_010948dc[];
unsigned int __cdecl FUN_00ec6130(const char*);
bool __cdecl Interface_TestConstantForGameSettings(const char*, char*);
void __cdecl Warning_005b5e40(const char*, ...);
// @fnv 0x00a01e20
// src: XBOX_PDB 0x00a01e20
// pdb: Tile::ParseFile | Tile.obj | retail, string-set bridge, high
// pdb params: apName, apData, apSize
// pdb locals: bendtag, pBuild, ibufsize, collect, flag, data, bquotes, b, pxmlstorage, datalen, mode, itrait, a, tag, ilinenum, bis_gamesetting, new_collect
TileBuildStorage* __cdecl Tile_ParseFile(const char* apName, const char* apData, unsigned int apSize)
{
    TileBuildStorage* root3 = new TileBuildStorage;
    MenuValueDescriptor* sourceFile3 = nullptr;
    const char* text_2 = 0;
    unsigned int length = 0;
    int tokenLimit4 = 0x1000;
    int tokenLength3 = 0;
    if (apData != 0) {
        text_2 = apData;
        length = apSize;
    } else {
        sourceFile3 = Menu_GetXML(apName, 0);
        if (sourceFile3 != 0) {
            Tile_InsertIncludedFiles(sourceFile3);
            text_2 = sourceFile3->data;
            length = sourceFile3->length;
        }
    }
    char value5[4096];
    char converted7[4096];
    char tag[128];
    value5[0] = 0;
    int aState = 0;
    int parameterType4 = 0;
    bool hasWhitespace8 = false;
    bool quotedB = false;
    bool kClosing = false;
    unsigned int line5 = 1;
    unsigned int offset_ = 0;
    for (offset_ = 0; offset_ < length; offset_++) {
        if (aState == 0) {
            if (text_2[offset_] == '<') {
                if (offset_ + 3 < length && text_2[offset_ + 1] == '!' &&
                    text_2[offset_ + 2] == '-' && text_2[offset_ + 3] == '-') {
                    hasWhitespace8 = false;
                    aState = 4;
                } else {
                    aState = 1;
                    tag[0] = 0;
                    kClosing = false;
                    tokenLength3 = 0;
                }
            }
        } else if (aState == 1) {
            if (tag[0] == 0 && text_2[offset_] == '/') {
                kClosing = true;
            } else if (text_2[offset_] == '>' ||
                       (offset_ + 1 < length && text_2[offset_] == '/' && text_2[offset_ + 1] == '>')) {
                if (tag[0] != 0 && kClosing) {
                    root3->Active()->AddPair(1, tag, line5, 0);
                } else if (tag[0] != 0 && !kClosing) {
                    root3->Active()->AddPair(0, tag, line5, 0);
                } else if (!hasWhitespace8) {
                    Warning_005b5e40(DAT_01094a08, DAT_01094a3c, apName, line5);
                    DAT_011f32c8 = 1;
                    return 0;
                }
                tokenLength3 = 0;
                if (text_2[offset_] == '/')
                    aState = 2;
                else
                    aState = 3;
                hasWhitespace8 = false;
                line5++;
            } else if ((unsigned char)text_2[offset_] <= ' ') {
                if (tag[0] != 0) {
                    if (kClosing)
                        root3->Active()->AddPair(1, tag, line5, 0);
                    else
                        root3->Active()->AddPair(0, tag, line5, 0);
                    tokenLength3 = 0;
                    hasWhitespace8 = true;
                    line5++;
                }
            } else if (hasWhitespace8) {
                offset_--;
                aState = 5;
                hasWhitespace8 = false;
            } else {
                tag[tokenLength3] = text_2[offset_];
                tokenLength3++;
                tag[tokenLength3] = 0;
            }
        } else if (aState == 4) {
            if (offset_ + 2 < length && text_2[offset_] == '-' &&
                text_2[offset_ + 1] == '-' && text_2[offset_ + 2] == '>') {
                offset_ += 2;
                aState = 3;
                hasWhitespace8 = false;
            }
        } else if (aState == 5) {
            if (text_2[offset_] == '>' ||
                (offset_ + 1 < length && text_2[offset_] == '/' && text_2[offset_ + 1] == '>')) {
                Warning_005b5e40(DAT_01094a08, DAT_010949f0, apName, line5);
                DAT_011f32c8 = 1;
                return 0;
            } else if (text_2[offset_] == '=') {
                if (value5[0] == 0) {
                    Warning_005b5e40(DAT_01094a08, DAT_010949d8, apName, line5);
                    DAT_011f32c8 = 1;
                    return 0;
                }
                parameterType4 = Tile_TextToTrait(value5);
                value5[0] = 0;
                tokenLength3 = 0;
                aState = 6;
                hasWhitespace8 = false;
            } else if ((unsigned char)text_2[offset_] <= ' ') {
                if (value5[0] != 0) {
                    parameterType4 = Tile_TextToTrait(value5);
                    value5[0] = 0;
                    tokenLength3 = 0;
                    hasWhitespace8 = true;
                }
            } else if (hasWhitespace8) {
                Warning_005b5e40(DAT_01094a08, DAT_010949b0, apName, line5);
                DAT_011f32c8 = 1;
                return 0;
            } else {
                value5[tokenLength3] = text_2[offset_];
                tokenLength3++;
                value5[tokenLength3] = 0;
                if (tokenLength3 > tokenLimit4)
                    Warning_005b5e40(DAT_0109498c);
            }
        } else if (aState == 6) {
            if (text_2[offset_] == '"') {
                quotedB = !quotedB;
            } else if (quotedB) {
                value5[tokenLength3] = text_2[offset_];
                tokenLength3++;
                value5[tokenLength3] = 0;
                if (tokenLength3 > tokenLimit4)
                    Warning_005b5e40(DAT_0109498c);
            } else if (text_2[offset_] == '>' ||
                       (offset_ + 1 < length && text_2[offset_] == '/' && text_2[offset_ + 1] == '>')) {
                if (value5[0] != 0) {
                    root3->Active()->AddPair(parameterType4, value5, line5, 0);
                } else if (!hasWhitespace8) {
                    Warning_005b5e40(DAT_01094a08, DAT_01094970, apName, line5);
                    DAT_011f32c8 = 1;
                    return 0;
                }
                value5[0] = 0;
                tokenLength3 = 0;
                if (text_2[offset_] == '/')
                    aState = 2;
                else
                    aState = 3;
                hasWhitespace8 = false;
            } else if ((unsigned char)text_2[offset_] <= ' ') {
                if (value5[0] != 0) {
                    root3->Active()->AddPair(parameterType4, value5, line5, 0);
                    value5[0] = 0;
                    tokenLength3 = 0;
                    hasWhitespace8 = true;
                }
            } else if (hasWhitespace8) {
                offset_--;
                aState = 5;
                hasWhitespace8 = false;
            } else {
                value5[tokenLength3] = text_2[offset_];
                tokenLength3++;
                value5[tokenLength3] = 0;
                if (tokenLength3 > tokenLimit4)
                    Warning_005b5e40(DAT_0109498c);
            }
        } else if (aState == 2) {
            if (text_2[offset_] == '>') {
                root3->Active()->AddPair(1, tag, line5, 0);
                aState = 3;
                tag[0] = 0;
            } else {
                Warning_005b5e40(DAT_01094a08, DAT_01094934, apName, line5);
                DAT_011f32c8 = 1;
                return 0;
            }
        } else if (aState == 3) {
            if (text_2[offset_] == '<') {
                if (offset_ + 3 < length && text_2[offset_ + 1] == '!' &&
                    text_2[offset_ + 2] == '-' && text_2[offset_ + 3] == '-') {
                    hasWhitespace8 = false;
                    aState = 4;
                } else {
                    if (value5[0] != 0) {
                        for (tokenLength3 = FUN_00ec6130(value5) - 1;
                             (unsigned int)tokenLength3 >= 0 && (unsigned char)value5[tokenLength3] <= ' ';
                             tokenLength3--) {
                        }
                        value5[tokenLength3 + 1] = 0;
                        if (value5[0] == '&') {
                            if (value5[1] == '-') {
                                bool ok2 = Interface_TestConstantForGameSettings(value5, converted7);
                                if (ok2)
                                    root3->Active()->AddPair(0xbb9, converted7, line5, 0);
                            } else {
                                root3->Active()->AddPair(0xbb9, value5, line5, 0);
                            }
                        } else if (value5[0] != 0) {
                            root3->Active()->AddPair(0xbb9, value5, line5, 1);
                        }
                    }
                    value5[0] = 0;
                    tokenLength3 = 0;
                    hasWhitespace8 = false;
                    kClosing = false;
                    aState = 1;
                    tag[0] = 0;
                }
            } else if (offset_ + 1 < length && text_2[offset_] == '/' && text_2[offset_ + 1] == '>') {
                Warning_005b5e40(DAT_01094a08, DAT_01094904, apName, line5);
                DAT_011f32c8 = 1;
                return 0;
            } else if (text_2[offset_] == '>') {
                Warning_005b5e40(DAT_01094a08, DAT_010948dc, apName, line5);
                DAT_011f32c8 = 1;
                return 0;
            } else if ((unsigned char)text_2[offset_] > ' ' || hasWhitespace8 == true) {
                value5[tokenLength3] = text_2[offset_];
                tokenLength3++;
                value5[tokenLength3] = 0;
                if (tokenLength3 > tokenLimit4)
                    Warning_005b5e40(DAT_0109498c);
                hasWhitespace8 = true;
            }
        }
    }
    if (sourceFile3)
        delete sourceFile3;
    return root3;
}
}  // namespace fnv_00a01e20

namespace fnv_00a04200 { extern __declspec(thread) int g_tlsMemContext; }
inline int GetTileMemoryContext() { return fnv_00a04200::g_tlsMemContext; }
inline void SetTileMemoryContext(int value) { fnv_00a04200::g_tlsMemContext = value; }
__forceinline AutoMemContext::AutoMemContext(int value) { iOldMemContext = (MEM_CONTEXT)GetTileMemoryContext(); SetTileMemoryContext(value); }
__forceinline AutoMemContext::~AutoMemContext() { SetTileMemoryContext(iOldMemContext); }

namespace fnv_00a04200 {
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern char DAT_011f3330;
void __cdecl Tile_CheckHibernatingTiles();

struct UpdateTreeNode {
    void* vtable;
    void* children;
    void* childTail;
    unsigned int childCount;
    void* values;
    unsigned int valueCount;
    unsigned int reservedValues;
    const char* name;
    void* unknown20;
    void* unknown24;
    void* pParent;
    void* GetParent() { void* parent = pParent; return parent; }
    void* model;
    unsigned int flags;
    unsigned char changed;
    bool Tile_UpdateTile(bool);
    float FUN_00a011b0(int);
    void Tile_Set(int, float, bool);
};
struct UpdateManager {
    void AddTileToUpdateList(UpdateTreeNode*);
    void InterfaceManager_UpdateTileModels();
};
extern UpdateManager* DAT_011d8a80;
extern void* DAT_011f3320;
inline void* GetPendingTiles() { void* pending = DAT_011f3320; return pending; }
extern bool DAT_011f32c9;
UpdateTreeNode* __cdecl Tile_GetNextDirtyTile(bool);
void* __cdecl FUN_00706cd0();
bool __cdecl FUN_00706d70();
void __cdecl Interface_SetIsEmergencyTextureRelease(bool);
void __cdecl BSTexturePalette_PurgeUnusedTextures();

// @fnv 0x00a04200
// src: XBOX_PDB 0x00a04200
// pdb: Tile::UpdateAll | Tile.obj | retail, upstream name already matches, high
// pdb params: abDoNiUpdate
// pdb locals: tempMemContext, bnodeNeedsUpdating, ptile
void __cdecl Tile_UpdateAll(bool abDoNiUpdate)
{
    AutoMemContext autoMemContext(13);
    EnterCriticalSection(&DAT_011f3330);
    bool changed = false;
    DAT_011f32c9 = false;
    UpdateTreeNode* pTile;
    while (GetPendingTiles()) {
        pTile = Tile_GetNextDirtyTile(true);
        if (!pTile || (pTile->flags & 0x6800) || !(pTile->flags & 0x3ff))
            continue;
        changed = pTile->Tile_UpdateTile(true);
        pTile->changed = pTile->changed | changed;
        if (changed)
            DAT_011d8a80->AddTileToUpdateList(pTile);
        if (pTile->GetParent() == FUN_00706cd0()) {
            if (pTile->FUN_00a011b0(0xfa7) == 102.0)
                pTile->Tile_Set(0xfa7, 6006.0f, true);
            else if (pTile->FUN_00a011b0(0xfa7) == 103.0)
                pTile->Tile_Set(0xfa7, 6007.0f, true);
        }
    }
    if (DAT_011f32c9) {
        Tile_CheckHibernatingTiles();
        Tile_UpdateAll(abDoNiUpdate);
        LeaveCriticalSection(&DAT_011f3330);
        return;
    }
    if (abDoNiUpdate) {
        AutoMemContext kRenderContext(13);
        DAT_011d8a80->InterfaceManager_UpdateTileModels();
    }
    if (FUN_00706d70()) {
        AutoMemContext refreshContext(13);
        Interface_SetIsEmergencyTextureRelease(false);
        BSTexturePalette_PurgeUnusedTextures();
    }
    LeaveCriticalSection(&DAT_011f3330);
}
}  // namespace fnv_00a04200

namespace fnv_00a07580 {
void __cdecl AutoTileLock_AutoTileLock();
void __cdecl Object___imp__LeaveCriticalSection_Thunk();

struct LockGuard_00a07580 {
    LockGuard_00a07580() { ::AutoTileLock_AutoTileLock(); }
    ~LockGuard_00a07580() { ::Object___imp__LeaveCriticalSection_Thunk(); }
};

struct TileResult_00a07580 {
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
    int unk2c;
    unsigned int flags;
    void SetFlag(bool set) {
        int a1; int a2; int a3;
        set ? (flags |= 0x400) : (flags &= ~0x400);
    }
};


} // namespace fnv_00a07580

template<> inline bool NiTListBase<NiTPointerAllocator<unsigned int>, fnv_00a07580::TileResult_00a07580*>::IsEmpty() const { return m_kItemCount.m_uiCount == 0; }
template<> inline fnv_00a07580::TileResult_00a07580* const& NiTPointerListBase<NiTPointerAllocator<unsigned int>, fnv_00a07580::TileResult_00a07580*>::GetHead() const { return m_pkHead->m_element; }

namespace fnv_00a07580 {

extern NiTPointerListBase<NiTPointerAllocator<unsigned int>, TileResult_00a07580*> DAT_011f3318;

// @fnv 0x00a07580
// src: COMMUNITY 0x00a07580
// pdb: Tile::GetNextDirtyTile | Tile.obj | retail, upstream name already matches, high
// pdb params: abRemove
// pdb locals: __my_auto_tile_lock, ptile
TileResult_00a07580* Tile_GetNextDirtyTile(bool abRemove) {
    LockGuard_00a07580 guard;
    if (DAT_011f3318.IsEmpty()) {
        return 0;
    } else if (abRemove) {
        TileResult_00a07580* tile = DAT_011f3318.RemoveHead();
        if (tile) {
            tile->SetFlag(false);
        }
        return tile;
    } else {
        return DAT_011f3318.GetHead();
    }
}
}  // namespace fnv_00a07580

struct ClipRect { int left, top, right, bottom; };
// The shared header does not yet declare the clipping entry point at 0x00bb79d0.
struct TileShaderClipping : TileShaderProperty { void TileShaderProperty_SetUseScissorTest(bool); };
struct ClipGeometry { TileShaderProperty* GetProperty(unsigned int); };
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
struct ClipTile {
    void* vtable; NiTListItem<ClipTile*>* children;
    unsigned int unk08, unk0c, unk10, unk14, unk18, unk1c, unk20, unk24, unk28;
    ClipNode* model;
    __forceinline ClipNode* Model() { return model; }
    bool IsTraitNonZero(int);
    bool FUN_00a03c60();
    void Tile_ReClipChildren(float afx, float afy, float afx2, float afy2);
};
float __cdecl retn1280_0();
float __cdecl CalculateScaledHeight();
__forceinline float ClipMax(float a, float b) { return a > b ? a : b; }
// @fnv 0x00a07a40
// src: COMMUNITY 0x00a07a40
// pdb: Tile::ReClipChildren | Tile.obj | retail, upstream name already matches, high
// pdb params: afx, afy, afx2, afy2
// pdb locals: xelem, pitem, a, ptsp, scissorRect, fscreenH, fscreenW
void ClipTile::Tile_ReClipChildren(float afx, float afy, float afx2, float afy2)
{
    NiTListItem<ClipTile*>* position;
    ClipTile* child;
    unsigned int index;
    TileShaderProperty* property;
    float width;
    float height;
    {
    ClipRect rect;
    NiTListItem<ClipTile*>* head = children;
    position = head;
    while (position) {
        ClipTile*& entry = position->m_element;
        position = position->m_pkNext;
        child = entry;
        if (child->IsTraitNonZero(0xfae)) {
            ClipNode* modelCheck = child->model;
            if (modelCheck) {
            index = 0;
            ClipNode* modelCompact = child->model;
            FUN_004afc80(&modelCompact->children);
            TrimTrailingNullPointers(&modelCompact->children);

            {
            while (index < child->Model()->children.count) {
                {
                property = child->Model()->children.At(index)->GetProperty(3);
                if (property) {
                    width = Interface::GetRealScreenWidth();
                    height = Interface::GetRealScreenHeight();
                    if (FUN_00a03c60()) {
                        width = retn1280_0();
                        height = CalculateScaledHeight();
                    }
                    rect.left = (int)ClipMax(afx, 0.0f);
                    rect.top = (int)ClipMax(afy, 0.0f);
                    rect.right = (int)(afx2 < width ? afx2 : width);
                    rect.bottom = (int)(afy2 < height ? afy2 : height);
                    *reinterpret_cast<ClipRect*>(property->ScissorRect) = rect;
                    static_cast<TileShaderClipping*>(property)->TileShaderProperty_SetUseScissorTest(true);
                }
                }
                ++index;
            }
        }
        }
        }
        child->Tile_ReClipChildren(afx, afy, afx2, afy2);
    }
    }
}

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

// @fnv 0x00a08a20
// src: COMMUNITY 0x00a08a20
// pdb: Tile::DeleteModel | Tile.obj | retail, upstream name already matches, high
// pdb locals: pmodel, sptemp
void SceneNodeOwner::Tile_DeleteModel()
{
    SceneNode* pkNode = GetNode();
    if (!pkNode)
        return;
    Tile_SeverExtraData();
    if (pkNode->GetParent())
        pkNode->GetParent()->InsertChild(pkNode);
    NiPointer<SceneNode> spHold = pkNode;
    m_spNode = 0;
    spHold = 0;
}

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

// @fnv 0x00a09030
// src: XBOX_PDB 0x00a09030
// pdb: Tile::SearchForTileByName | Tile.obj | retail, object-file run extension, low
// pdb note: debug build links it to Tile::GetMenuByClass
// pdb params: apTarget, apName
// pdb locals: xelem, pitem
int __cdecl Tile_GetMenuByClass(int id)
{
    int result;
    if (id >= 0x3e9 && id <= 0x43c && DAT_011f3508.GetSize() > (unsigned int)(id - 0x3e9)) {
        result = DAT_011f3508.GetAt(id - 0x3e9);
    } else {
        result = 0;
    }
    return result;
}

namespace fnv_00a0a130 {
extern MemoryManager DAT_011f6238;

struct ListNode_a0a130 {
    int m_item;
    ListNode_a0a130* m_pkNext;
    ListNode_a0a130() { m_item = 0; m_pkNext = 0; }
    static void* operator new(unsigned int uiSize) { return DAT_011f6238.Allocate(uiSize); }
    static void operator delete(void* pvMem)
    {
        int unused[5];   // frame space the original's inlined pool free reserves (never touched)
        DAT_011f6238.Deallocate(pvMem);
    }
};

struct ListMap_a0a130 {
    bool FUN_00a1e380(int iKey, ListNode_a0a130*& rpkNode);
    void InsertOrUpdate(int iKey, ListNode_a0a130* pkCur);
};
extern ListMap_a0a130 DAT_011f3358;

// @fnv 0x00a0a130
// src: COMMUNITY 0x00a0a130
// pdb: Tile::AddReaction | Tile.obj | retail, upstream name already matches, high
// pdb params: apRefVal, apDependantVal
// pdb locals: pnewReaction, pfoundReactionListA, bfound
void __cdecl Tile_AddReaction(int apRefVal, int apDependantVal)
{
    ListNode_a0a130* pkNew = new ListNode_a0a130;
    ListNode_a0a130* pkCur = 0;
    pkNew->m_item = apDependantVal;
    if (DAT_011f3358.FUN_00a1e380(apRefVal, pkCur)) {
        bool bFound = pkCur->m_item == apDependantVal;
        while (pkCur->m_pkNext) {
            pkCur = pkCur->m_pkNext;
            bFound = pkCur->m_item == apDependantVal;
        }
        if (!bFound)
            pkCur->m_pkNext = pkNew;
        else
            delete pkNew;
    } else {
        DAT_011f3358.InsertOrUpdate(apRefVal, pkNew);
    }
}
}  // namespace fnv_00a0a130

void __cdecl AutoTileLock_AutoTileLock();
void __cdecl Object___imp__LeaveCriticalSection_Thunk();

class MenuLockB35 {
public:
    MenuLockB35() { AutoTileLock_AutoTileLock(); }
    ~MenuLockB35() { Object___imp__LeaveCriticalSection_Thunk(); }
};

class ChildTraitInvalidator;

class ChildTraversal {
public:
    NiTListItem<ChildTraitInvalidator*>* GetHeadPos() const { return m_pkHead; }
    ChildTraitInvalidator*& GetNext(NiTListItem<ChildTraitInvalidator*>*& pkPos)
    {
        ChildTraitInvalidator*& pkElement = pkPos->m_element;
        pkPos = pkPos->m_pkNext;
        return pkElement;
    }

    NiTListItem<ChildTraitInvalidator*>* m_pkHead;
};

// Tile's child list starts at +4; inherit that layout and add only the unshared traversal method.
class ChildTraitInvalidator : public Tile {
public:
    void Cmd_SetSystemColor_Execute(int iValue, float fDefault);
};

// @fnv 0x00a0b350
// src: COMMUNITY 0x00a0b350
// pdb: Tile::RecursiveColorUpdate | Tile.obj | debug, object-file gap fill, medium
// pdb params: aiColorID, afInheritedVal
// pdb locals: piter, fval
void ChildTraitInvalidator::Cmd_SetSystemColor_Execute(int iValue, float fDefault)
{
    MenuLockB35 kLock;
    float fValue = ((Tile*)this)->GetFloat(0xff4);
    if (fValue == DAT_01012060)
        fValue = fDefault;
    if ((float)iValue == fValue)
        Tile_SetChangeFlag(8);

    NiTListItem<ChildTraitInvalidator*>* pkPos = reinterpret_cast<ChildTraversal*>(&xChildren)->GetHeadPos();
    while (pkPos)
        reinterpret_cast<ChildTraversal*>(&xChildren)->GetNext(pkPos)->Cmd_SetSystemColor_Execute(iValue, fValue);
}

unsigned int __cdecl BSstrlen(const char* text);
unsigned int __cdecl BSMAX(unsigned int a, unsigned int b);
void* __cdecl FormHeap_Allocate(unsigned int size);
void __cdecl FormHeapFreeAndLog_00401030(void* p);
void* __cdecl FUN_00401460(void* dst, const void* src, unsigned int size);

class FUN_00a0c220 {
public:
    FUN_00a0c220(int aiType, float afValue, const char* apText, int aiParam1, int aiParam2);
    int m_iType;
    float m_fValue;
    BSStringT<char> m_kText;
    int m_iParam1;
    int m_iParam2;
};

// @fnv 0x00a0c220
// pdb: Tile::TileTemplateItem::TileTemplateItem | Tile.obj | debug, call graph, medium
// pdb params: aiCmd, afVal, axStr, aiTA, aiLine
FUN_00a0c220::FUN_00a0c220(int aiType, float afValue, const char* apText, int aiParam1, int aiParam2)
{
    m_iType = aiType;
    m_fValue = afValue;
    m_kText.Set(apText, 0x1F);
    m_iParam1 = aiParam1;
    m_iParam2 = aiParam2;
}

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

// @fnv 0x00a0d3c0
// pdb: NiTStringTemplateMap<NiTPointerMap<char const *,int>,int>::SetValue | Tile.obj | debug, object-file run extension, low
// pdb params: pkItem, pcKey, val
// pdb locals: uiLen
FUN_00a0d3c0::~FUN_00a0d3c0()
{
    RemoveAll();
}

// @fnv 0x00a1e1d0
// src: COMMUNITY 0x00a1e1d0
// pdb: Tile::BuildStorage::SetTemplate | Menu.obj | debug, upstream name already matches, high
// pdb params: apTemplate
void TileBuildStorage::SetTemplate(Tile__TileTemplate* value)
{
    delete current;
    current = value;
}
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

// @fnv 0x00a1f610
// pdb: Tile::Extra::Extra | TileRect.obj | retail, call graph, medium
// pdb params: t, n
FUN_00a1f610::FUN_00a1f610(int a, int b)
    : FUN_00a7b2e0()
{
    vtable = DAT_01094cfc;
    m_0c = a;
    m_10 = b;
    AssignFixedString(NiFixedString("Tileptr"));
}

namespace fnv_00aaa7d0 {
// FUN_00aaa7d0 -- reads the "FRCTL001" fractal header through the archive stream.
//
// NOTE on the frame: the original reserves 0x54 bytes of frame that no instruction
// references.  They are the frames of two /Ob1 inline candidates that the compiler
// started to inline and then declined (it allocates their locals in the caller's
// frame anyway, see the "declined inline" reservation behaviour of VC9 /Od+/Ob1):
//   * the FUN_00ac5490 constructor (12 dwords) -- reserved after the bool temps,
//     which is what puts the argument-address temp at [ebp-0xc0] (-0x30).
//   * FractalHeader::FUN_00aaa720 (9 dwords) -- reserved after it, which is what
//     puts the discarded call-result temps at [ebp-0xe8..-0xf1] (-0x54).
// Both bodies below are therefore sized to reproduce those reservations (and are
// big enough that the inliner declines them instead of expanding them).
extern const unsigned int DAT_010173f0;
namespace std {
template<class T> struct char_traits {};
template<class T> struct allocator {};
template<class T, class Traits, class Alloc> struct basic_string {
    unsigned int allocator;
    union Storage { char buffer[16]; char* pointer; } storage;
    unsigned int length;
    unsigned int capacity;
    basic_string(const char*);
    void _Tidy(bool, unsigned int);
    basic_string& assign(const basic_string&, unsigned int, unsigned int);
    __forceinline basic_string(const basic_string& rhs) {
        _Tidy(false, 0);
        assign(rhs, 0, DAT_010173f0);
    }
    __forceinline ~basic_string() { _Tidy(true, 0); }
};

}
typedef std::basic_string<char, std::char_traits<char>, std::allocator<char> > GameString;

extern void* DAT_010a2c38[];
struct FUN_00aaaa80 {
    GameString signature;
    GameString filename;
    unsigned int flags;
    FUN_00aaaa80();
    virtual ~FUN_00aaaa80();
};
struct FUN_00ac5490 : FUN_00aaaa80 {
    void* file;
    void* archive;
    FUN_00ac5490(GameString apString);
    bool BSFaceGenBinaryFile_openForRead(GameString apFileName, bool abCTLFile);
    bool BSFaceGenBinaryFile_readHeader(void* buffer, unsigned int size, unsigned int num);
    void ClearHolders();
    __forceinline ~FUN_00ac5490() {
        ClearHolders();
    }
};
struct FractalHeader {
    unsigned int width;
    unsigned int height;
    unsigned int values[2][2];
    void nullsub_321();
};
struct FractalReaderA { bool FanLinCtlGrpS_readFromFile(FUN_00ac5490*, unsigned int (*)[2]); };
struct FractalReaderB { bool FanGenCtlsGrpC_readFromFile(FUN_00ac5490*, unsigned int (*)[2]); };

inline FUN_00ac5490::FUN_00ac5490(GameString apString)
{
    int c00, c01, c02, c03, c04, c05, c06, c07, c08, c09, c10;
    c00 = (int)&apString; c01 = c00 + 1; c02 = c01 + 1; c03 = c02 + 1;
    c04 = c03 + 1; c05 = c04 + 1; c06 = c05 + 1; c07 = c06 + 1;
    c08 = c07 + 1; c09 = c08 + 1; c10 = c09 + 1;
}

// src: COMMUNITY 0x00aaa720
inline void FractalHeader::nullsub_321()
{
    int u00, u01, u02, u03, u04, u05, u06, u07, u08;
    u00 = 0; u01 = 1; u02 = 2; u03 = 3; u04 = 4; u05 = 5; u06 = 6; u07 = 7; u08 = 8;
    u00 = u01 + u02; u01 = u02 + u03; u02 = u03 + u04; u03 = u04 + u05; u04 = u05 + u06;
    u05 = u06 + u07; u06 = u07 + u08; u07 = u08 + u00; u08 = u00 + u01; u00 = u01 * u02;
    u01 = u02 * u03; u02 = u03 * u04; u03 = u04 * u05; u04 = u05 * u06; u05 = u06 * u07;
    u06 = u07 * u08; u07 = u08 * u00; u08 = u00 + u01; u00 = u01 + u02; u01 = u02 + u03;
}

// @fnv 0x00aaa7d0
// src: COMMUNITY 0x00aaa7d0
// pdb: fanReadCtlFile | FanCtlFile.obj | retail, upstream name already matches, high
// pdb params: fname, basisKeyGeo, basisKeyTex, basisSize, linCtl, genCtl
// pdb locals: hdr, bfile, tt, ss
bool __cdecl fanReadCtlFile(const GameString& fname, unsigned int* basisKeyGeo,
    unsigned int* basisKeyTex, unsigned int basisSize[2][2], FractalReaderA* linCtl, FractalReaderB* genCtl)
{
    FUN_00ac5490 stream("FRCTL001");
    if (!stream.BSFaceGenBinaryFile_openForRead(fname, true))
        return false;
    FractalHeader header;
    if (!stream.BSFaceGenBinaryFile_readHeader(&header, 1, 24))
        return false;
    header.nullsub_321();
    *basisKeyGeo = header.width;
    *basisKeyTex = header.height;
    for (unsigned int i = 0; i < 2; i++)
        for (unsigned int j = 0; j < 2; j++)
            basisSize[i][j] = header.values[i][j];
    if (!linCtl->FanLinCtlGrpS_readFromFile(&stream, basisSize))
        return false;
    if (!genCtl->FanGenCtlsGrpC_readFromFile(&stream, basisSize))
        return false;
    return true;
}
}  // namespace fnv_00aaa7d0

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

// @fnv 0x00a0c0c0
Tile__TileTemplate::Tile__TileTemplate(const char* text, TileBuildStorage* storage)
    : name(text), owner(storage), items{}
{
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
// @fnv 0x00a0d2a0
// pdb: NiTStringTemplateMap<NiTPointerMap<char const *,int>,int>::~NiTStringTemplateMap<NiTPointerMap<char const *,int>,int> | Tile.obj | retail, call graph, medium
// pdb locals: i, pkItem, pkSave
A0D2A0_StringMap::~A0D2A0_StringMap()
{
    if (m_bCopy) {
        for (unsigned int i = 0; i < m_uiHashSize; i++) {
            NiTMapItem<const char*, void*>* item = m_ppkHashTable[i];
            while (item) {
                NiTMapItem<const char*, void*>* save = item;
                item = item->m_pkNext;
                _NiFree_00aa10f0((void*)save->m_key);
            }
        }
    }
}

void __cdecl S_00a04150_Free(void*);
struct S_00a04150_Elem {
    virtual ~S_00a04150_Elem();
};


template<> inline void* NiTListBase<NiTPointerAllocator<unsigned int>, S_00a04150_Elem*>::GetHeadPos() const { return m_pkHead; }
inline S_00a04150_Elem* GetNextClearedTileElement(void*& kPos) {
        S_00a04150_Elem*& element = ((NiTListItem<S_00a04150_Elem*>*)kPos)->m_element;
        kPos = ((NiTListItem<S_00a04150_Elem*>*)kPos)->m_pkNext;
        return element;
}
template<> inline void NiTPointerListBase<NiTPointerAllocator<unsigned int>, S_00a04150_Elem*>::RemoveAll() {
        NiTListItem<S_00a04150_Elem*>* pkDel;
        NiTListItem<S_00a04150_Elem*>* pkNext;
        NiTListItem<S_00a04150_Elem*>* pkPrev;
        NiTListItem<S_00a04150_Elem*>* pkCur;
        unsigned int ItemUpdateArray;
        while (m_pkHead) {
            pkDel = m_pkHead;
            pkCur = pkDel;
            pkNext = pkCur->m_pkNext;
            pkPrev = pkCur->m_pkPrev;
            m_pkHead = pkNext;
            if (pkNext) pkNext->m_pkPrev = pkPrev;
            pkDel->m_element = 0;
            S_00a04150_Free(pkDel);
            ItemUpdateArray = m_kItemCount.m_uiCount;
            m_kItemCount.m_uiCount = ItemUpdateArray - 1;
        }
        m_pkTail = 0;
    }

struct S_00a04150_Class {
    int unk00;
    NiTPointerListBase<NiTPointerAllocator<unsigned int>, S_00a04150_Elem*> m_kNode;
    void Tile_DeleteChildren();
};

// @fnv 0x00a04150
// src: XBOX_PDB 0x00a04150
// pdb: Tile::DeleteChildren | Tile.obj | retail, upstream name already matches, high
// pdb locals: __my_auto_tile_lock, xelem
void S_00a04150_Class::Tile_DeleteChildren()
{
    AutoTileLock kLock;
    void* kPos = m_kNode.GetHeadPos();
    while (kPos) {
        delete GetNextClearedTileElement(kPos);
    }
    m_kNode.RemoveAll();
}

namespace fnv_00a01b00 {
struct TileManager {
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
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int criticalSection;
    void Enter() { fnv_00a04200::EnterCriticalSection(&criticalSection); }
    void Leave() { fnv_00a04200::LeaveCriticalSection(&criticalSection); }
};
extern TileManager* DAT_011f4748;
}  // namespace fnv_00a01b00
// @fnv 0x00a01b00
// src: XBOX_PDB 0x00a01b00
// pdb: Tile::ReadFile | Tile.obj | retail, upstream name already matches, high
// pdb params: apName
// pdb locals: tempAutoPause, tempMemContext, pmenu, pParsedBuild, bdontDelete, ptile, plist
Tile* Tile::ReadFile(const char* apName)
{
    AutoMemContext context(0xd);
    using fnv_00a01e20::DAT_011f32c8;
    DAT_011f32c8 = 0;
    std::unique_ptr<TileBuildStorage> parsed(fnv_00a01e20::Tile_ParseFile(apName, nullptr, 0));
    if (!parsed || DAT_011f32c8 || !parsed->Active())
        return nullptr;

    Tile* first = BuildAndNameTree(parsed->Active());
    if (!first || DAT_011f32c8)
        return nullptr;
    first->ConnectTraitsToTree(parsed->Active());
    if (DAT_011f32c8)
        return nullptr;

    if (Menu* menu = first->GetMenu()) {
        for (auto* link = &parsed->templates; link && link->item; link = link->next) {
            menu->Menu_AddTemplate(link->item);
            menu->bDeleteTemplates = true;
            // Transfer each template once. The parser still owns the list nodes.
            link->item->owner = nullptr;
            link->item = nullptr;
            if (DAT_011f32c8)
                return nullptr;
        }
    }
    parsed.reset();

    auto* manager = fnv_00a01b00::DAT_011f4748;
    manager->Enter();
    first->UpdateChildren(false);
    manager->Leave();
    DAT_011f32c8 = 0;
    return first;
}
template <> inline bool BSStringT<char>::Set(const BSStringT<char>& rhs) {
    return this == &rhs ? sLen != 0 : Set(rhs.String(), 0);
}
template <> inline BSStringT<char>& BSStringT<char>::operator=(const BSStringT<char>& rhs) {
    Set(rhs);
    return *this;
}

inline BSStringT<char>& AssignParsedText(BSStringT<char>& destination, const char* source) {
    return destination = source;
}
namespace fnv_00a0a410 {
void Warning_005b5e40(const char*, ...);
}
// Use the same pool for linked parser tokens and Clear(). PopTail undoes the
// most recent append; destruction walks the opposite end (00a0ab70).
void Tile__TileTemplate::Append(Tile__TileTemplateItem* item)
{
    items.Push(item);
}

Tile__TileTemplateItem* Tile__TileTemplate::PopTail()
{
    return items.PopBack();
}
// @fnv 0x00a0a410
void Tile__TileTemplate::AddPair(int aiCmd, const char* apStr, unsigned aiLine, bool aiPreserveStrings)
{
    using fnv_00a0a410::Warning_005b5e40;
    auto* parent = owner;
    // 01094ba8/01094cf4 are the int-min sentinel, not a valid trait.
    constexpr float unknown = -2147483648.0f;
    float value = unknown;
    if (!aiPreserveStrings)
        value = (float)Tile_TextToTrait(apStr);
    if (value == unknown && (apStr[0] == '_' || (apStr[0] == '&' && apStr[1] == '_')))
        value = (float)Tile_AddUserTrait(apStr, -1);
    auto* createdToken16 = Tile_TileTemplate_GetItem(aiCmd, value, apStr, (int)value, aiLine);
    bool isNumericX = true;
    for (unsigned i = 0; apStr[i]; ++i) {
        if ((apStr[i] < '0' || apStr[i] > '9') && apStr[i] != '-' && apStr[i] != '.') {
            isNumericX = false;
            break;
        }
    }
    if (isNumericX) {
        if (value == unknown)
            std::sscanf(apStr, "%f", &value);
        if (value == 0.0f)
            std::sscanf(apStr, "%f", &value);
        createdToken16->text = "";
        createdToken16->value = value;
        createdToken16->integer = (int)value;
    }
    auto* last = items.m_pkTail;
    auto* prev = last ? last->m_pkPrev : nullptr;
    auto* lastToken15 = last ? last->m_element : nullptr;
    auto* previousToken2 = prev ? prev->m_element : nullptr;
    auto* thirdToken12 = prev && prev->m_pkPrev ? prev->m_pkPrev->m_element : nullptr;
    if (aiCmd == 3002 && lastToken15 && lastToken15->kind == 0 && lastToken15->value == 999) {
        if (parent->subTemplate) {
            Warning_005b5e40("MENUS: Can't have nested template definitions in an XML file.");
        } else {
            parent->subTemplate = parent->FindTemplateByName(apStr);
            if (!parent->subTemplate) {
                parent->subTemplate = parent->NewSubTemplate(apStr);
            }
        }
        Tile_TileTemplate_ThrowAway(PopTail());
        Tile_TileTemplate_ThrowAway(createdToken16);
    } else if (aiCmd == 1 && value == 999 && parent->subTemplate) {
        parent->subTemplate = nullptr;
        Tile_TileTemplate_ThrowAway(createdToken16);
    } else if (aiCmd == 3002 && lastToken15 && lastToken15->kind == 0 &&
               lastToken15->value >= 901 && lastToken15->value <= 908) {
        lastToken15->kind = 6;
        AssignParsedText(lastToken15->text, apStr);
        Tile_TileTemplate_ThrowAway(createdToken16);
    } else if (aiCmd == 3002) {
        createdToken16->kind = 8;
        createdToken16->integer = 3002;
        Append(createdToken16);
    } else if (aiCmd == 1 && lastToken15 && lastToken15->kind == 3001 && previousToken2 &&
               (previousToken2->kind == 4 || previousToken2->kind == 2) && previousToken2->value == value) {
        if ((createdToken16->value >= 4001 && createdToken16->value <= 4125) || createdToken16->integer >= 10000)
            previousToken2->kind = 8;
        else if (createdToken16->value >= 2000 && createdToken16->value <= 2025)
            previousToken2->kind = 9;
        else {
            previousToken2->kind = -1;
            Warning_005b5e40("MENUS: Bad trait/action type in XML");
        }
        previousToken2->integer = (int)previousToken2->value;
        previousToken2->value = lastToken15->value;
        previousToken2->text = lastToken15->text;
        Tile_TileTemplate_ThrowAway(PopTail());
        Tile_TileTemplate_ThrowAway(createdToken16);
    } else if (aiCmd == 1 && lastToken15 && lastToken15->kind == 3004 && previousToken2 &&
               previousToken2->kind == 3003 && thirdToken12 && thirdToken12->kind == 2 && thirdToken12->value == value) {
        thirdToken12->kind = 10;
        thirdToken12->integer = (int)thirdToken12->value;
        thirdToken12->value = lastToken15->value;
        thirdToken12->text = previousToken2->text;
        Tile_TileTemplate_ThrowAway(PopTail());
        Tile_TileTemplate_ThrowAway(PopTail());
        Tile_TileTemplate_ThrowAway(createdToken16);
    } else {
        if ((createdToken16->integer >= 4001 && createdToken16->integer <= 4125) || createdToken16->integer >= 10000) {
            if (createdToken16->kind == 0)
                createdToken16->kind = 4;
            else if (createdToken16->kind == 1)
                createdToken16->kind = 5;
        } else if (createdToken16->integer >= 2000 && createdToken16->integer <= 2025) {
            if (createdToken16->kind == 0)
                createdToken16->kind = 2;
            else if (createdToken16->kind == 1 && lastToken15)
                createdToken16->kind = 3;
        } else if (createdToken16->kind == 1 && createdToken16->value >= 901 && createdToken16->value <= 908) {
            createdToken16->kind = 7;
        }
        Append(createdToken16);
    }
}

int __cdecl Tile_TextToTraitAndParam(const char*, char*);
Tile* __cdecl Tile_SearchForTileByName(Tile*, const char*);
Tile* __cdecl FUN_00706cd0();
namespace tile_path_resolver {
// The interface module, outside BSMenu, supplies the global string root.
struct UITile;
UITile* Interface_GetStringRoot();
}

// @fnv 0x00a08b20
Tile* Tile_GetTileByName(Tile* target, const char* path)
{
    char name[0x800] = {};
    Tile* parent = target ? target->pParent : nullptr;
    switch (Tile_TextToTraitAndParam(path, name)) {
    case 0x1391: return parent ? parent->pParent : nullptr;
    case 0x1389: return parent;
    case 0x138a: return target;
    case 0x1390: {
        Menu* menu = target ? target->GetMenu() : nullptr;
        return menu ? menu->pMenu : nullptr;
    }
    case 0x138c: {
        auto* first = parent ? parent->xChildren.m_pkHead : nullptr;
        for (auto* link = first; link; link = link->next) {
            if (!*name && link->tile == target)
                return link->next ? link->next->tile : first->tile;
            const char* candidate = link->tile->xName.pString;
            if (*name && candidate && !_stricmp(candidate, name))
                return link->tile;
        }
        return !*name && first ? first->tile : nullptr;
    }
    case 0x138d:
        if (!target || !target->xChildren.m_pkHead)
            return nullptr;
        return *name ? target->GetChildByName(name) : target->xChildren.m_pkHead->tile;
    case 0x138e: return FUN_00706cd0();
    case 0x138f: return reinterpret_cast<Tile*>(tile_path_resolver::Interface_GetStringRoot());
    default:
        return Tile_SearchForTileByName(target ? target->GetMenuTile() : FUN_00706cd0(), path);
    }
}
__declspec(dllimport) unsigned long __stdcall GetTickCount();
extern "C" double __cdecl fabs(double);

struct FadeTile {
    virtual void V0(); virtual void V1(); virtual void V2(); virtual int GetType();
    int field04; int field08; int field0c; int field10; int field14; int field18; int field1c;
    int field20; int field24; FadeTile* parent; NiAVObject* model;
    float FUN_00a011b0(int);
    void Tile_Set(int,float,bool);
    void Tile_FadeIn3D(NiAVObject*,float);
};
struct FadePtr { FadeTile* ptr; inline FadeTile* operator->() const { return ptr; } };
struct FadeRecord {
    float start; float end; unsigned int time; float duration; int trait; FadeTile* tile; unsigned int type;
};
extern MemoryManager g_memoryManager;
struct FadeList {
    FadeRecord* item; FadeList* next;
    static void operator delete(void* p) { g_memoryManager.Deallocate(p); }
    ~FadeList() { RemoveAll(); }
    inline void RemoveAll() { while (next) { FadeList* after=next->next; next->next=0; delete next; next=after; } item=0; }
// src: GUESS 0x00a0cbe0 (confidence: low)
    inline void ProcessEntries_00a0cbe0(FadeRecord*& p) {
        if (!p || (!next && !item)) return;
        FadeList* cur=this; FadeList* prev=this;
        while(cur && cur->item != p) { prev=cur; cur=cur->next; }
        if(!cur) return;
        if(cur==this) { if(next) { prev=next; next=prev->next; item=prev->item; prev->next=0; delete prev; } else item=0; }
        else { prev->next=cur->next; cur->next=0; delete cur; }
    }
};
extern FadeList DAT_011f3348;
int __cdecl Tile_TextToTrait(const char*);
struct FUN_00ae83e0 {
    FadeRecord* item; FUN_00ae83e0* next;
    static void* operator new(unsigned int size) {return g_memoryManager.Allocate(size);}
    static void operator delete(void* p) {g_memoryManager.Deallocate(p);}
    ~FUN_00ae83e0();
    inline void RemoveAll() { while (next) { FUN_00ae83e0* after=next->next; next->next=0; delete next; next=after; } item=0; }
    inline void AddToHead(FadeRecord*& p) {
        if (!p) return;
        if (item) { FUN_00ae83e0* fresh = new FUN_00ae83e0; FUN_00ae83e0* node=fresh; node->item=item; node->next=0; node->next=next; next=node; }
        item=p;
    }

};
typedef FUN_00ae83e0 FadePending;
struct FadePendingClear { void ProcessEntries_00ae83e0(); };
extern const float DAT_01094c18;
extern const float DAT_01094c0c;
extern const double DAT_01011590;
inline NiAVObject* modelOf(FadeTile* tile) { NiAVObject* model=tile->model; return model; }
inline unsigned tick() { unsigned time=GetTickCount(); return time; }
inline float minFloat(float a, float b) { return a < b ? a : b; }
inline float linear(float x, float x0, float x1, float y0, float y1) { return ((x-x0)/(x1-x0)) * (y1-y0) + y0; }
// @fnv 0x00a080d0
// src: COMMUNITY 0x00a080d0
// pdb: Tile::UpdateFadeControls | Tile.obj | retail, upstream name already matches, high
// pdb locals: pfade, removeList, fpercentComplete, fendValue, itrait, fstartValue, efade, ftotalFlashCount, fflashCount, fnewValue, fabsHalfScale, premove, ptoBeDeleted
void __cdecl Tile_UpdateFadeControls()
{
    if ((unsigned char)((DAT_011f3348.next == 0 && DAT_011f3348.item == 0) ? 1 : 0)) return;
    float fraction5;
    FadeList* list6 = reinterpret_cast<FadeList*>(&DAT_011f3348);
    FadePending local2 = {0,0};
    FadeList* local1;
    float start13, local11, count1, total5, valueA9, valueB6, blend;
    int trait2;
    unsigned int type2;
    FadePending* pending3;
    FadeRecord* item;
    FadeRecord* local18;
    for (local1 = reinterpret_cast<FadeList*>(&DAT_011f3348); local1 && local1->item; local1=local1->next) {
        local11 = local1->item->end;
        start13 = local1->item->start;
        trait2 = local1->item->trait;
        switch (local1->item->type) {
        case 0: {
            fraction5 = (tick()-local1->item->time)/local1->item->duration;
            fraction5 = minFloat(fraction5, 1.0f);
            if (static_cast<FadeTile* volatile&>(local1->item->tile)->GetType() == 0x388 && trait2 == 0xfa9) {
                local1->item->tile->Tile_FadeIn3D(modelOf(local1->item->tile),(start13+(local11-start13)*fraction5)/255.0);
            }
            local1->item->tile->Tile_Set(trait2,start13+(local11-start13)*fraction5,true);
            if (fraction5 >= 1.0) local2.AddToHead(local1->item);
            break;
        }
        case 1: case 2: case 3: {
            type2 = local1->item->type;
            count1 = local1->item->tile->FUN_00a011b0(Tile_TextToTrait("_FlashCount"));
            total5 = local1->item->tile->FUN_00a011b0(Tile_TextToTrait("_TotalFlashCount"));
            fraction5 = (tick()-local1->item->time)/local1->item->duration;
            if (fraction5 >= 1.0) {
                if ((type2==2 && count1 < 3.0) || (type2==3 && count1 < total5) || type2==1) {
                    local1->item->time=tick();
                    fraction5=0.0f;
                }
                if (type2==2 || type2==3) {
                    local1->item->tile->Tile_Set(Tile_TextToTrait("_FlashCount"),count1+1.0,true);
                    if (type2==2 && count1 > 3.0) local1->item->tile->Tile_Set(trait2,local11,true);
                    else if (type2==3 && count1>total5) {
                        local1->item->tile->Tile_Set(trait2,start13,true);
                        local2.AddToHead(local1->item);
                    }
                }
            }
            if (type2==2 && count1 >= 3.0) {
                valueA9 = start13+(local11-start13)*fraction5;
                local1->item->tile->Tile_Set(trait2,valueA9 > local11 ? local11:valueA9,true);
                if (valueA9 >= local11) local2.AddToHead(local1->item);
            } else {
                blend = 1.0f-(float)fabs((double)(float)(fraction5*DAT_01011590-1.0));
                valueB6 = start13+(local11-start13)*blend;
                local1->item->tile->Tile_Set(trait2,valueB6,true);
            }
            break;
        }
        case 4: {
            fraction5=(tick()-local1->item->time)/local1->item->duration;
            if (fraction5 < 0.16665999591350555) {
                local1->item->tile->Tile_Set(trait2,linear(fraction5,0.0f,DAT_01094c18,start13,local11),true);
            } else if (fraction5 < 0.8333399891853333) {
                local1->item->tile->Tile_Set(trait2,local11,true);
            } else if (fraction5 >= 1.0) {
                local1->item->tile->Tile_Set(trait2,start13,true);
                local2.AddToHead(local1->item);
            } else {
                local1->item->tile->Tile_Set(trait2,linear(fraction5,DAT_01094c0c,1.0f,local11,start13),true);
            }
            break;
        }
        }
    }
    for (pending3=&local2; pending3 && pending3->item; pending3=pending3->next) {
        item=pending3->item;
        reinterpret_cast<FadeList*>(&DAT_011f3348)->ProcessEntries_00a0cbe0(item);
        local18=item;
        g_memoryManager.Deallocate(local18);
    }
    local2.RemoveAll();
}

// 1 Nov: fnv_FloatToInt / fnv_SinCos for functions added below (0x00a033b0, contributor flag). Included last: an include above
// the accepted functions renumbers their string literals ($SG...), which the manifest binds.
#include "fnv_asm_helpers.h"

void __cdecl _FNV_Warning(const char*, ...);

// @fnv 0x00a033b0
// The first pass bound each opening token to a tile. Only now are forward
// references resolvable. A closing token forces evaluation in trait order.
void Tile::ConnectTraitsToTree(Tile__TileTemplate* source)
{
    Tile* current = nullptr;
    int trait = 0;
    for (auto* link = source->items.m_pkHead; link; link = link->m_pkNext) {
        auto* item = link->m_element;
        switch (item->kind) {
        case 6:
            current = item->tile;
            // The PC calls the ordinary flag setter (which ignores masks > 0x3ff).
            current->Tile_SetChangeFlag(0x10000);
            break;
        case 7:
            if (!current)
                break;
            current->uiFlags &= ~0x10000u;
            {
                AutoTileLock lock;
                for (unsigned i = 0; i < current->xTraits.iSize; ++i) {
                    Value* value = current->xTraits.pBuffer[i];
                    if (value && value->m_iValueId != 4004)
                        value->Evaluate(true);
                }
            }
            current = current->pParent;
            break;
        case 8:
            if (!current) {
                _FNV_Warning("MENUS: Trait defined outside of any tile.");
            } else if ((item->value == -2147483648.0f && item->text.sLen != 0)
                       || item->integer == 0xfc4 || item->integer == 0xfcc) {
                if (item->integer == 0xbba) {
                    current->xName = item->text;
                } else {
                    const bool image = item->integer == 0xfcc && current->GetType() == eImage;
                    current->Set(item->integer, item->text.String(), true);
                    if (image)
                        current->Tile_SetChangeFlag(0x20);
                }
            } else {
                current->Set(item->integer, item->value, true);
            }
            break;
        case 4:
            trait = static_cast<int>(item->value);
            break;
        case 5:
            trait = 0;
            break;
        case 9:
            if (!trait || !current)
                _FNV_Warning("MENUS: Action defined outside of any trait.");
            else if (auto* target = current->GetOrCreateTraitValue(trait))
                target->AppendFloatAction(item->integer, item->value);
            break;
        case 10:
            if (!trait || !current) {
                _FNV_Warning("MENUS: Action link defined outside of any trait.");
            } else if (auto* other = Tile_GetTileByName(current, item->text.String())) {
                if (auto* target = current->GetOrCreateTraitValue(trait))
                    target->Tile_Value_AddRefValueAction(item->integer, static_cast<void*>(other),
                                                         fnv_FloatToInt(item->value));
            }
            break;
        case 2:
        case 3:
            if (!trait || !current) {
                _FNV_Warning(item->kind == 2 ? "MENUS: Action begun outside of any trait."
                                             : "MENUS: Action ended outside of any trait.");
            } else if (auto* target = current->GetOrCreateTraitValue(trait)) {
                target->AppendFloatAction(item->kind == 2 ? VA_LEFT_PAREN : VA_RIGHT_PAREN,
                                          static_cast<float>(fnv_FloatToInt(item->value)));
            }
            break;
        }
    }
}
__declspec(dllimport) void __stdcall EnterCriticalSection(void*);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
int __cdecl FUN_00ec6da0(const char*,const char*);
__declspec(dllimport) long __stdcall InterlockedIncrement(long volatile*);
__declspec(dllimport) long __stdcall InterlockedDecrement(long volatile*);

struct RenderTLS { int unk000; int unk004; int unk008; int unk00c; int unk010; int unk014; int unk018; int unk01c; int unk020; int unk024; int unk028; int unk02c; int unk030; int unk034; int unk038; int unk03c; int unk040; int unk044; int unk048; int unk04c; int unk050; int unk054; int unk058; int unk05c; int unk060; int unk064; int unk068; int unk06c; int unk070; int unk074; int unk078; int unk07c; int unk080; int unk084; int unk088; int unk08c; int unk090; int unk094; int unk098; int unk09c; int unk0a0; int unk0a4; int unk0a8; int unk0ac; int unk0b0; int unk0b4; int unk0b8; int unk0bc; int unk0c0; int unk0c4; int unk0c8; int unk0cc; int unk0d0; int unk0d4; int unk0d8; int unk0dc; int unk0e0; int unk0e4; int unk0e8; int unk0ec; int unk0f0; int unk0f4; int unk0f8; int unk0fc; int unk100; int unk104; int unk108; int unk10c; int unk110; int unk114; int unk118; int unk11c; int unk120; int unk124; int unk128; int unk12c; int unk130; int unk134; int unk138; int unk13c; int unk140; int unk144; int unk148; int unk14c; int unk150; int unk154; int unk158; int unk15c; int unk160; int unk164; int unk168; int unk16c; int unk170; int unk174; int unk178; int unk17c; int unk180; int unk184; int unk188; int unk18c; int unk190; int unk194; int unk198; int unk19c; int unk1a0; int unk1a4; int unk1a8; int unk1ac; int unk1b0; int unk1b4; int unk1b8; int unk1bc; int unk1c0; int unk1c4; int unk1c8; int unk1cc; int unk1d0; int unk1d4; int unk1d8; int unk1dc; int unk1e0; int unk1e4; int unk1e8; int unk1ec; int unk1f0; int unk1f4; int unk1f8; int unk1fc; int unk200; int unk204; int unk208; int unk20c; int unk210; int unk214; int unk218; int unk21c; int unk220; int unk224; int unk228; int unk22c; int unk230; int unk234; int unk238; int unk23c; int unk240; int unk244; int unk248; int unk24c; int unk250; int unk254; int unk258; int unk25c; int unk260; int unk264; int unk268; int unk26c; int unk270; int unk274; int unk278; int unk27c; int unk280; int unk284; int unk288; int unk28c; int unk290; int unk294; int unk298; int unk29c; int unk2a0; int unk2a4; int unk2a8; int unk2ac; int unk2b0; int heapIndex; };
extern __declspec(thread) RenderTLS renderTLS;
struct RenderHeapScope {
    int saved;
    __forceinline RenderHeapScope() { { int current = renderTLS.heapIndex; saved = current; } renderTLS.heapIndex = 13; }
    __forceinline ~RenderHeapScope() { int restore = saved; renderTLS.heapIndex = restore; }
};
struct RenderPoint2 { float x,y; __forceinline RenderPoint2(float a,float b):x(a),y(b){} };
struct RenderPoint3 {
    float x,y,z;
    __forceinline RenderPoint3() {}
    __forceinline RenderPoint3(float a,float b,float c):x(a),y(b),z(c){}
    RenderPoint3 operator+(const RenderPoint3&) const;
    RenderPoint3 operator-(const RenderPoint3&) const;
};
__forceinline void RenderSinCos(float angle,float& sine2,float& cosine2) {
    fnv_SinCos(angle,sine2,cosine2);
}

struct RenderMatrix { float xx,xy,xz,yx,yy,yz,zx,zy,zz;
    RenderPoint3 operator*(const RenderPoint3& point) const {
        RenderPoint3 product;
        product.x=xx*point.x+xy*point.y+xz*point.z;
        product.y=yx*point.x+yy*point.y+yz*point.z;
        product.z=zx*point.x+zy*point.y+zz*point.z;
        return product;
    }
    __forceinline void SetRotation(float angle) {
        float sine2,cosine2; RenderSinCos(angle,sine2,cosine2);
        xx=cosine2; xy=0.0f; xz=-sine2;
        yx=0.0f; yy=1.0f; yz=0.0f;
        zx=sine2; zy=0.0f; zz=cosine2;
    }
};
struct RenderRect { float left,right,top,bottom; __forceinline RenderRect():left(0),right(0),top(0),bottom(0){} };
struct RenderColor { float r,g,b,a; void Scale(float); };
struct RenderRTTI { void* name; RenderRTTI* parent; };
extern RenderRTTI renderTriShapeRTTI;
__forceinline NiTexture* RenderShaderTexture(TileShaderProperty* property) {
    return property->spTileTexture.m_pObject;
}
struct RenderData {
    int unk000,unk004; unsigned short vertexCount,unk00a,unk00c,flags;
    Bound bound;
    RenderPoint3* vertices; int unk024,unk028; RenderPoint2* uvs;
    void SetFlags(int); void Update(bool);
    __forceinline RenderPoint3* Vertices() { RenderPoint3* points=vertices; return points; }
    __forceinline RenderPoint2* UVs() { RenderPoint2* points=uvs; return points; }
    __forceinline unsigned short VertexCount() { return vertexCount; }
};
struct RenderObject;
struct RenderObjectRef {
    RenderObject* object;
    RenderObjectRef(RenderObject* value=0);
    ~RenderObjectRef();
    bool operator!=(const RenderObjectRef&) const;
    RenderObjectRef& operator=(const RenderObjectRef&);
};
RenderObjectRef* RenderAllocateChildren(unsigned int);
void RenderFreeChildren(RenderObjectRef*);
struct RenderObject {
    virtual void v0(); virtual void v1(); virtual RenderRTTI* GetRTTI(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual RenderObject* AsGeometry(); virtual void v8(); virtual RenderObject* AsNode();
    int unk004; int unk008; int unk00c; int unk010; int unk014; int unk018; int unk01c; int unk020; int unk024; int unk028; int unk02c; unsigned int flags;
    RenderMatrix rotation; RenderPoint3 translation;
    int unk064; int unk068; int unk06c; int unk070; int unk074; int unk078; int unk07c; int unk080; int unk084; int unk088; int unk08c; int unk090; int unk094; int unk098;
    struct Children {
        void* vtable; RenderObjectRef* buffer; unsigned short capacity,size,end,grow;
        void Begin() {
            if(end==size) return;
            unsigned short index;
            if(end) {
                unsigned short output=0;
                for(index=0;index<size;++index) {
                    if(buffer[index]!=RenderObjectRef(0)) {
                        if(buffer[output]!=buffer[index]) buffer[output]=buffer[index];
                        ++output;
                    }
                }
            }
            RenderObjectRef* old=buffer;
            size=end; capacity=size;
            if(capacity>0) {
                buffer=RenderAllocateChildren(capacity);
                for(index=0;index<size;++index) buffer[index]=old[index];
            } else buffer=0;
            RenderFreeChildren(old);
        }
        void End() {
            while(size>0) {
                if(buffer[size-1]!=RenderObjectRef(0)) break;
                --size;
            }
        }
        __forceinline RenderObject* At(unsigned int idx) {
            RenderObjectRef* slot=buffer+idx; RenderObject* item=slot->object; return item;
        }
    } children;
    int unk0ac; int unk0b0; int unk0b4; RenderData* data;
    __forceinline void Transform(const RenderMatrix& matrix,const RenderPoint3& position,const RenderPoint3& center) {
        rotation=matrix; translation=RenderPoint3((position+center)-(matrix*center));
    }
    __forceinline void PrepareChildren() { children.Begin(); children.End(); }
    __forceinline RenderObject* GetAt(unsigned int idx) { return children.At(idx); }
    TileShaderProperty* GetProperty(unsigned int);
    __forceinline RenderData* Data() { RenderData* result=data; return result; }
    __forceinline unsigned int ChildCount() { return children.end; }
    __forceinline RenderObject* GetChild(unsigned int idx) { if (children.size <= idx) return 0; else return children.At(idx); }
    __forceinline bool Hidden() { return (flags & 1)!=0; }
    __forceinline void SetHidden(bool value, unsigned int bit=1) { if (value) flags |= bit; else flags &= ~bit; }
};
__forceinline bool RenderHasType(RenderRTTI* type) {
    while(type) {
        if(type==&renderTriShapeRTTI) return true;
        type=type->parent;
    }
    return false;
}
__forceinline RenderObject* RenderAsShape(RenderObject* object) {
    if(!object) return 0;
    return RenderHasType(object->GetRTTI()) ? object : 0;
}
__forceinline float RenderMaximum(float a,float b) { return b > a ? b : a; }
__forceinline float RenderMinimum(float a,float b) { return a < b ? a : b; }
struct RenderValue { int trait; void* owner; float value; char* string; void* extra; };
struct RenderTile {
    virtual void v0(); virtual void v1(); virtual void* HasModel(); virtual int Type();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8();
    virtual void SetColor(RenderObject*,float,RenderColor*);
    int unk004; int unk008; int unk00c; int unk010; int unk014; int unk018; int unk01c; const char* name; int unk024;
    RenderTile* parent; RenderObject* model; unsigned int flags;
    unsigned char unk034; bool speechFailure; unsigned short unk036;
    float textureScale; NiPointer<NiTexture> cachedTexture;
    float GetFloat(int); bool GetBool(int); RenderValue* GetValue(int); char* GetString(int);
    void Set(int,const char*,bool); void Set(int,float,bool); bool IsVisible();
    void Tile_DeleteModel(); void SetImageFlags(int); void UpdateChildrenPosition(); void Tile3D_UpdateNIF();
    bool IsRenderedMenu(); void* GetMenu(); float PositionX(); float PositionY();
    void SetBounds(float,float,float,float);
    __forceinline RenderObject* Model() { RenderObject* result=model; return result; }
    __forceinline bool Flag(unsigned int bit) { return (flags & bit)!=0; }
    __forceinline float TextureScale() { float scale=textureScale; return scale; }
    __forceinline RenderPoint3 Center() {
        float x=GetFloat(0xffb); float y=-GetFloat(0xffc);
        return RenderPoint3(x,0.0f,y);
    }
    __forceinline void UpdateText() { RenderTile* text=this; text->Tile3D_UpdateNIF(); }
    __forceinline RenderTile* Parent() { RenderTile* result=parent; return result; }
    __forceinline bool SpeechFailure() { bool result=speechFailure; return result; }
    __forceinline const char* Name() { const char* result=name; return result; }
    bool Tile_UpdateTile(bool abClearUpdateFlags);
};
FNV_NI_LAYOUT_CHECK(RenderTile_scale, offsetof(RenderTile, textureScale), 0x38, 0x50);
FNV_NI_LAYOUT_CHECK(RenderTile_texture, offsetof(RenderTile, cachedTexture), 0x3c, 0x58);
extern bool renderVisibilityChanged;
extern int renderUpdateCount;
bool RenderResetTextures(); void RenderTextChanged(bool); void RenderQueue(RenderTile*);
RenderTile* RenderRoot();
float RenderMenuWidth(); float RenderMenuHeight();
float RenderAspect(); bool RenderWideMenu(void*);
void RenderParseAtlas(const char*,const char*,BSStringT<char>*,RenderRect*);
struct RenderColorManager { bool GetColor(int,RenderColor&); static RenderColorManager* GetSingleton(); };
static RenderPoint3 ZeroRenderPoint()
{
    return RenderPoint3(NiPoint3::ZERO.x, NiPoint3::ZERO.y, NiPoint3::ZERO.z);
}
extern const double renderDepthScale;
extern float renderSpeechRed;
extern const char renderDefaultTexture[];
extern const char renderEmpty[];
extern const char renderHighlight[];
extern const char* volatile renderDefaultAtlas;

// @fnv 0x00a04640
// src: XBOX_PDB 0x00a04640
// pdb: Tile::UpdateTile | Tile.obj | retail, upstream name already matches, high
// pdb params: abClearUpdateFlags
// pdb locals: bupdated, textureAtlasCoords, tempMemContext, bstatic, bis_image, bwas_culled, xnode, ptsp, ptexture, pactionlist, pimage, bcheckTexAtlas, pvalue, pstr, strTAIFilename, strAtlasTextureFilename, zoom, ftextureWidth, ptemp, ftextureHeight, pgeom, pgeomData, fwidth, foffsety ...
bool RenderTile::Tile_UpdateTile(bool abClearUpdateFlags) {
    EnterCriticalSection(&DAT_011f3330);
    bool changed=false;
    bool imageB;
    bool dynamicGeometry;
    if (flags & 0x3ff) {
        RenderHeapScope var1C;
        if (flags & 2) {
            Tile_DeleteModel();
            if (HasModel()) {
                if (Type()==0x387) RenderTextChanged(true);
                changed=true;
                if(abClearUpdateFlags && (flags & 2)) flags ^= 2;
            }
        }
        if ((flags & 4) && Model()) {
            bool oldHiddenTmp=Model()->Hidden();
            Model()->SetHidden(GetFloat(0xfa3)==0.0);
            changed=true;
            if(oldHiddenTmp && oldHiddenTmp!=Model()->Hidden()) renderVisibilityChanged=true;
            if(abClearUpdateFlags && (flags & 4)) flags ^= 4;
        }
        if (RenderResetTextures() && Model()) {
            RenderObject* childVal5=Model()->GetChild(0);
            if(Type()==0x386 && childVal5) {
                TileShaderProperty* var28=childVal5->GetProperty(3);
                if(var28) { var28->SetTileTexture(0); SetImageFlags(0x20); }
            }
        }
        imageB=(Type()==0x386 || Type()==0x38a);
        RenderRect sheet_2;
        sheet_2.bottom=-1.0f; sheet_2.left=-1.0f; sheet_2.right=-1.0f; sheet_2.top=-1.0f;
        if (imageB && (flags & 0x20) && Model()) {
            RenderObject* varE9=Model()->GetChild(0);
            if (imageB && varE9 && (Flag(0x1000) || IsVisible())) {
                TileShaderProperty* varF9=varE9->GetProperty(3);
                if (varF9) {
                    RenderTile* tileA=this;
                    NiPointer<NiTexture> textureCheck9(nullptr);
                    RenderValue* valueX2=GetValue(0xfcc);
                    void* extra11=0;
                    const char* var6c9=0;
                    bool fallbackX=false;
                    if(valueX2) { extra11=valueX2->extra; var6c9=valueX2->string; }
                    if((!var6c9 || !*var6c9) && !extra11) {
                        Set(0xfcc,"Interface\\Shared\\empty.dds",true);
                        var6c9=GetString(0xfcc);
                        fallbackX=true;
                    }
                    if(var6c9 && *var6c9) {
                        if(fallbackX || GetValue(0xff9)) {
                            BSStringT<char> resolved4("");
                            const char* sheetName_=fallbackX ? g_011f3368.GetString() : GetString(0xff9);
                            RenderParseAtlas(sheetName_,GetString(0xfcc),&resolved4,&sheet_2);
                            TileImage::AddToTesTextures(resolved4.String(),tileA->textureScale,textureCheck9,tileA->GetFloat(0xfb8),tileA->cachedTexture);
                        }
                        if(!textureCheck9) {
                            TileImage::AddToTesTextures(var6c9,tileA->textureScale,textureCheck9,tileA->GetFloat(0xfb8),tileA->cachedTexture);
                        }
                    }
                    if(textureCheck9) {
                        varF9->SetTileTexture(textureCheck9.m_pObject);
                        if(GetBool(0xfb5)) varF9->TexClampMode=2; else varF9->TexClampMode=0;
                        float var4=GetFloat(0xfb8);
                        const char* pathY=GetString(0xfcc);
                        float width2=(float)textureCheck9->GetWidth();
                        float heightSquaredX=(float)textureCheck9->GetHeight();
                        if(GetFloat(0xfb5)==-1.0) {
                            if(!pathY || !*pathY || (*pathY==' ' && !pathY[1])) {
                                Set(0xfcd,width2,true); Set(0xfce,heightSquaredX,true);
                            } else {
                                Set(0xfcd,width2/tileA->textureScale,true); Set(0xfce,heightSquaredX/tileA->textureScale,true);
                            }
                            SetImageFlags(0x10);
                            var4=-1.0f;
                        }
                        if(var4>=0.0) {
                            if(var4==0.0) var4=100.0f;
                            if(!pathY || !*pathY || (*pathY==' ' && !pathY[1])) {
                                Set(0xfcd,width2*(var4/100.0),true); Set(0xfce,heightSquaredX*(var4/100.0),true);
                            } else {
                                Set(0xfcd,width2*(var4/100.0)/tileA->textureScale,true);
                                Set(0xfce,heightSquaredX*(var4/100.0)/tileA->textureScale,true);
                            }
                            SetImageFlags(0x10);
                        }
                        changed=true;
                        if(abClearUpdateFlags && (flags & 0x20)) flags ^= 0x20;
                    } else if(abClearUpdateFlags && !GetBool(0xfa3) && (flags & 0x20)) flags ^= 0x20;
                }
            }
        }
        dynamicGeometry=false;
        if ((flags & 0x10) && Model()) {
            RenderObject* childNode4=Model()->GetChild(0);
            RenderObject* geometryX=childNode4 ? childNode4->AsGeometry() : 0;
            RenderData* var8c3=geometryX ? geometryX->Data() : 0;
            if(var8c3 && (var8c3->flags & 0x7000)==0x4000) dynamicGeometry=true;
        }
        if ((flags & 0x10) && Model()) {
            RenderObject* childB=Model()->GetChild(0);
            float widthX=GetFloat(0xfb1);
            float var4cVal=GetFloat(0xfb0);
            float var64=GetFloat(0xfc0);
            float var8=GetFloat(0xfbf);
            RenderObject* geometry9=childB;
            if(geometry9 && Type()==0x386) {
                if(!dynamicGeometry && geometry9->Data()->Vertices()) {
                    RenderPoint3* verticesTmp=geometry9->Data()->Vertices();
                    verticesTmp[0]=RenderPoint3(0.0f,0.0f,0.0f);
                    verticesTmp[1]=RenderPoint3(0.0f,0.0f,-var4cVal);
                    verticesTmp[2]=RenderPoint3(widthX,0.0f,0.0f);
                    verticesTmp[3]=RenderPoint3(widthX,0.0f,-var4cVal);
                }
                float textureWidth4=widthX;
                float textureHeight2=var4cVal;
                TileShaderProperty* propA=childB->GetProperty(3);
                if(propA && imageB && RenderShaderTexture(propA)) {
                    if(GetFloat(0xfb5)!=0.0) propA->TexClampMode=2; else propA->TexClampMode=0;
                    float zoom=GetFloat(0xfb8);
                    if(GetFloat(0xfb5)==-1.0) {
                        textureWidth4=RenderShaderTexture(propA)->GetWidth()*(var4cVal/RenderShaderTexture(propA)->GetHeight());
                    } else if(zoom>=0.0) {
                        if(zoom==0.0) zoom=100.0f;
                        const char* path2=GetString(0xfcc);
                        if(!path2 || !*path2 || (*path2==' ' && !path2[1])) {
                            textureWidth4=RenderShaderTexture(propA)->GetWidth()*(zoom/100.0);
                            textureHeight2=RenderShaderTexture(propA)->GetHeight()*(zoom/100.0);
                        } else {
                            RenderTile* tile14=this;
                            textureWidth4=RenderShaderTexture(propA)->GetWidth()*(zoom/100.0)/tile14->TextureScale();
                            textureHeight2=RenderShaderTexture(propA)->GetHeight()*(zoom/100.0)/tile14->TextureScale();
                        }
                    } else { textureWidth4=widthX; textureHeight2=var4cVal; }
                }
                RenderPoint2* var6c=geometry9->Data()->UVs();
                if(var6c) {
                    float left8=var64/textureWidth4;
                    float top2=var8/textureHeight2;
                    float uWidth4=widthX/textureWidth4;
                    float vHeight4=var4cVal/textureHeight2;
                    if(GetValue(0xff9)) {
                        RenderRect subrect4;
                        float sheetWidthXEx=0.0f;
                        float varC7=0.0f;
                        if(sheet_2.right!=-1.0 && sheet_2.bottom!=-1.0) subrect4=sheet_2;
                        else RenderParseAtlas(GetString(0xff9),GetString(0xfcc),0,&subrect4);
                        sheetWidthXEx=subrect4.right-subrect4.left;
                        varC7=subrect4.bottom-subrect4.top;
                        if(sheetWidthXEx>0.0 && varC7>0.0) {
                            left8=left8*sheetWidthXEx+subrect4.left;
                            top2=top2*varC7+subrect4.top;
                            uWidth4=sheetWidthXEx; vHeight4=varC7;
                        }
                        float var14=GetFloat(0xfb8);
                        if(var14>0.0) {
                            var14=(float)(var14/100.0);
                            uWidth4=(GetFloat(0xfb1)/GetFloat(0xfcd))*var14;
                            vHeight4=(GetFloat(0xfb0)/GetFloat(0xfce))*var14;
                        }
                    }
                    var6c[0]=RenderPoint2(left8,top2);
                    var6c[1]=RenderPoint2(left8,top2+vHeight4);
                    var6c[2]=RenderPoint2(left8+uWidth4,top2);
                    var6c[3]=RenderPoint2(left8+uWidth4,top2+vHeight4);
                }
                if(!dynamicGeometry) {
                    if(geometry9->Data()) geometry9->Data()->SetFlags(9);
                    RenderPoint3* verticesCheck2=geometry9->Data()->Vertices();
                    geometry9->Data()->bound.Recalculate(geometry9->Data()->VertexCount(),verticesCheck2);
                }
                changed=true;
                RenderData* data8=geometry9->Data();
                if(data8) data8->Update(false);
            }
            if(abClearUpdateFlags && (flags & 0x10)) flags ^= 0x10;
        }
        if((flags & 0x40) && Model()) {
            if(Type()==0x388) { RenderTile* text_=this; text_->Tile3D_UpdateNIF(); }
            changed=true;
            if(abClearUpdateFlags && (flags & 0x40)) flags ^= 0x40;
        }
        if((flags & 1) && Model()) {
            if(GetBool(0xfa8) || parent==RenderRoot()) {
                float depth_=GetFloat(0xfad);
                RenderPoint3 position22=ZeroRenderPoint();
                position22.x=GetFloat(0xfa1);
                position22.z=-GetFloat(0xfa2);
                position22.y=(float)(depth_*renderDepthScale);
                if(parent==RenderRoot()) {
                    position22.x-=Interface::GetScreenWidth()/2.0;
                    position22.z=(float)((position22.z+Interface::GetScreenHeight())-Interface::GetScreenHeight()/2.0);
                }
                Model()->translation=position22;
                if(flags & 0x200) {
                    RenderObject* node1=Model();
                    for(unsigned int index1=0; node1 && index1<node1->ChildCount(); ++index1) {
                        RenderObject* childValA=node1->GetChild(index1);
                        RenderObject* childNodeA=childValA ? childValA->AsNode() : 0;
                        if(childNodeA && !Flag(0x8000)) childNodeA->translation=ZeroRenderPoint();
                    }
                }
                UpdateChildrenPosition();
            } else {
                float varCA=GetFloat(0xfad);
                RenderPoint3 position5=ZeroRenderPoint();
                Model()->translation=position5;
                position5.x+=GetFloat(0xfa1);
                position5.z+=-GetFloat(0xfa2);
                position5.y+=varCA*renderDepthScale;
                RenderObject* node7=Model();
                for(unsigned int indexA6=0; node7 && indexA6<node7->ChildCount(); ++indexA6) {
                    RenderObject* shapeB=RenderAsShape(node7->children.At(indexA6));
                    RenderPoint3 center3=Center();
                    RenderMatrix rotationW5;
                    rotationW5.SetRotation(GetFloat(0xffa));
                    if(shapeB) shapeB->Transform(rotationW5,position5,center3);
                }
            }
            changed=true;
            if(abClearUpdateFlags && (flags & 1)) flags ^= 1;
        }
        if(abClearUpdateFlags && (flags & 0x200)) flags ^= 0x200;
        if(Model() && (flags & 0x80)) {
            float widthTmp=Interface::GetRealScreenWidth();
            float var50=Interface::GetRealScreenHeight();
            if(IsRenderedMenu()) { widthTmp=RenderMenuWidth(); var50=RenderMenuHeight(); }
            float scaleX3=widthTmp/Interface::GetScreenWidth();
            float varF6=var50/Interface::GetScreenHeight();
            if(RenderWideMenu(GetMenu())) scaleX3*=RenderAspect();
            float leftNode7=PositionX();
            float topic2=PositionY();
            float rightA=(leftNode7+GetFloat(0xfb1))*scaleX3;
            float varE7=(topic2+GetFloat(0xfb0))*varF6;
            leftNode7*=scaleX3; topic2*=varF6;
            SetBounds(leftNode7,topic2,rightA,varE7);
            changed=true;
            if(abClearUpdateFlags && (flags & 0x80)) flags ^= 0x80;
        }
        if(Model() && (flags & 0x100)) {
            RenderTile* clipParent=parent;
            while(clipParent) {
                if(clipParent->GetBool(0xfa6)) break;
                clipParent=clipParent->parent;
            }
            if(clipParent) {
                float widthTmp=Interface::GetRealScreenWidth();
                float var114=Interface::GetRealScreenHeight();
                if(IsRenderedMenu()) { widthTmp=RenderMenuWidth(); var114=RenderMenuHeight(); }
                float varF2=widthTmp/Interface::GetScreenWidth();
                float var70=var114/Interface::GetScreenHeight();
                if(RenderWideMenu(GetMenu())) varF2*=RenderAspect();
                float leftNodeA=clipParent->PositionX();
                float topicCount8=clipParent->PositionY();
                float right5=(leftNodeA+clipParent->GetFloat(0xfb1))*varF2;
                float var4c=(topicCount8+clipParent->GetFloat(0xfb0))*var70;
                leftNodeA*=varF2; topicCount8*=var70;
                unsigned int indexB_=0;
                Model()->PrepareChildren();
                while(indexB_<Model()->ChildCount()) {
                    RenderObject* child_=Model()->GetAt(indexB_);
                    TileShaderProperty* _prop=child_->GetProperty(3);
                    if(_prop) {
                        ClipRect rect24 = {
                            (int)RenderMaximum(0.0f,leftNodeA), (int)RenderMaximum(0.0f,topicCount8),
                            (int)RenderMinimum(right5,widthTmp), (int)RenderMinimum(var4c,var114)
                        };
                        *reinterpret_cast<ClipRect*>(_prop->ScissorRect)=rect24;
                        static_cast<TileShaderClipping*>(_prop)->TileShaderProperty_SetUseScissorTest(true);
                    }
                    ++indexB_;
                }
            }
            changed=true;
            if(abClearUpdateFlags && (flags & 0x100)) flags ^= 0x100;
        }
        if(flags & 8) {
            RenderColor color9;
            color9.r=1.0f; color9.g=1.0f; color9.b=1.0f; color9.a=1.0f;
            float alphaB=(float)(GetFloat(0xfa9)/255.0);
            float brightness_=GetFloat(0xff5);
            if(brightness_>=0.0) brightness_=(float)(brightness_/255.0);
            if(brightness_>=0.0) {
                int colorID5=0;
                RenderTile* ancestor3=this;
                while(ancestor3 && !ancestor3->GetValue(0xff4) && ancestor3->GetFloat(0xfaa)!=111.0) {
                    if(ancestor3->Parent() && ancestor3->Parent()->Parent() && !ancestor3->Parent()->Parent()->Parent() && ancestor3->GetFloat(0xfaa)==110.0) {
                        colorID5=(int)ancestor3->GetFloat(0xff4);
                        if(!colorID5) colorID5=(int)ancestor3->Parent()->GetFloat(0xff4);
                        if(!colorID5) colorID5=1;
                        ancestor3=0; break;
                    }
                    ancestor3=ancestor3->parent;
                }
                if(ancestor3) colorID5=(int)ancestor3->GetFloat(0xff4);
                if(RenderColorManager::GetSingleton()->GetColor(colorID5,color9)) color9.Scale(brightness_);
                else brightness_=-1.0f;
            }
            if(brightness_==-1.0) {
                color9.r=(float)(GetFloat(0xfb2)/255.0);
                color9.g=(float)(GetFloat(0xfb3)/255.0);
                color9.b=(float)(GetFloat(0xfb4)/255.0);
            }
            if(SpeechFailure()) {
                if(FUN_00ec6da0(Name(),"lb_highlight_box")==0) {
                    color9.r=renderSpeechRed; color9.g=0.0f; color9.b=0.0f; alphaB=0.2f;
                } else if(Parent() && FUN_00ec6da0(Parent()->Name(),"lb_highlight_box")==0) {
                    color9.r=renderSpeechRed; color9.g=0.0f; color9.b=0.0f; alphaB=1.0f;
                }
            }
            SetColor(Model(),alphaB,&color9);
            if(abClearUpdateFlags && (flags & 8)) flags ^= 8;
        }
    }
    if(abClearUpdateFlags && (flags & 0x3ff)) RenderQueue(this); else ++renderUpdateCount;
    LeaveCriticalSection(&DAT_011f3330);
    return changed;
}
