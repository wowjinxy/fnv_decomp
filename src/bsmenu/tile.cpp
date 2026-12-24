#include "fnv_setting_globals.h"
#include "menu_storage.h"
#include "fnv_native_controls.h"
#include "../../include/Interface.h"
#include "fnv_native_tile_lookup.h"
#include "fnv_native_tile_action.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../../include/BSSimpleArray.h"
// bsmenu/tile.cpp: Tile, Tile__FloatAction, LoadingMenu, TileListBoxCalls_tile and more (86 functions)
#include "../../include/Tile__FloatAction.h"
// TileListBoxCalls_tile: local type (was include/TileListBoxCalls.h, which had no evidence of one real class); its methods are 0x00a011b0 Tile::GetFloat
#include "../../include/Tile.h"
#include "../../include/Tile3D.h"
#include "../../include/NiTMapItem.h"
#include "../../include/NiTListItem.h"
#include "../../include/NiTPointerAllocator.h"
#include "../../include/NiTPointerListBase.h"
#include "../../include/NiTPointerList.h"

class TileListBoxCalls_tile : public Tile
{
  public:
    float GetFloat(int trait);
};
#include "../../include/NiColorA.h"
#include "../../include/NiPoint2.h"
#include "../../include/StrMem.h"
#include "../../include/TileText.h"
#include "../../include/Menu.h"
#include "../../include/LoadingMenu.h"
#include "../../include/VATSMenu.h"
#include "../../include/MemoryManager.h"
#include "../../include/NiFixedString.h"

struct _RTL_CRITICAL_SECTION;

// @fnv 0x00a0c000
float Tile__FloatAction::GetStoredFloatValue()
{
    return fValue;
}

// @fnv 0x00a01530
float Tile::GetInterfaceScale()
{
    return Menu::GetMenuScale();
}

// @fnv 0x00a0bae0
bool Tile::IsPointInside(float x,float y)
{
    return true;
}

// @fnv 0x0071aa80
bool Tile::GetSpeechChallengeFailure()
{
    return bSpeechChallengeFailure;
}

// @fnv 0x00a04620
// src: XBOX_DEBUG_PDB 0x00a04620
// pdb: Tile::UpdateChildren | Tile.obj | debug, call graph, high
// pdb params: abParentWillUpdate
void Tile::UpdateChildren(bool abParentWillUpdate)
{
    UpdateAll(false);
}

// Sets the given trait to the integer value cast to float, delegating to the float overload with the third argument true.
// @fnv 0x00700320
// pdb: Tile::Set | Tile.obj | retail, call graph, high
// pdb params: aiTrait, aiValue
void Tile::Set(int trait,int value)
{
    Set(trait,(float)value,true);
}

// @fnv 0x00a03c60
// pdb: Tile::GetRenderedMenu | Tile.obj | debug, object-file gap fill, medium
bool Tile::IsMenuRendered()
{
    Menu* menu=GetMenu(); bool rendered=menu->bRenderedMenu; return rendered;
}

// Returns true if the bit at position trait is set in usFlags.
// @fnv 0x00458110
bool LoadingMenu::GetFloat(int trait) { return (usFlags & (1 << trait)) != 0; }

// Returns the element of the given list item and advances pos to the item's previous node.
// @fnv 0x00683520
// pdb: NiTPointerListBase<NiTPointerAllocator<unsigned int>,Tile *>::GetPrev | Interface.obj | debug, call graph, medium
// pdb params: kPos
// pdb locals: element
template <>
Tile* const& NiTPointerListBase<NiTPointerAllocator<unsigned int>, Tile*>::GetPrev(void*& pos) const
{
    Tile* const& result=static_cast<NiTListItem<Tile*>*>(pos)->m_element;
    pos=static_cast<NiTListItem<Tile*>*>(pos)->m_pkPrev;
    return result;
}

// Sets the given trait to the given unsigned value by forwarding to the float overload with the third argument true.
// @fnv 0x00715c60
// pdb: Tile::Set | InterfaceManager.obj | debug, call graph, high
// pdb params: aiTrait, aiValue
void Tile::Set(int aiTrait,unsigned int aiValue)
{
    Set(aiTrait,(float)aiValue,true);
}

// Returns the float value of the tile's value for the given trait, or 0.0f if no such value exists.
// @fnv 0x00a011b0
float TileListBoxCalls_tile::GetFloat(int trait)
{
    Tile::Value* value=GetValue(trait);
    if (value) { float result=value->fValue; return result; }
    return 0.0f;
}

typedef char _sizecheck_NiPoint2[sizeof(NiPoint2) == 8 ? 1 : -1];

// Returns a copy of this NiPoint2 with pt's x and y subtracted from it.
// @fnv 0x004e8880
NiPoint2 NiPoint2::Subtract(const NiPoint2& aPoint) const
{
    NiPoint2 result = *this;
    result.x -= aPoint.x;
    result.y -= aPoint.y;
    return result;
}

void* __cdecl operator new(unsigned int);
void __cdecl operator delete(void*);

extern "C" void* __fastcall FUN_00718c90(void*);

struct Dummy_00718c90 {
    char pad[0x10];
    Dummy_00718c90() {
        FUN_00718c90(this);
    }
};

extern Dummy_00718c90* DAT_011d8a88;

// Returns the global Dummy_00718c90 instance, allocating and constructing it first if it is null.
// @fnv 0x00718b60
// src: XBOX_PDB 0x00718b60
// pdb: SystemColorManager::GetInstance | InterfaceManager.obj | retail, upstream name already matches, high
Dummy_00718c90* __cdecl SystemColorManager_GetInstance()
{
    if (!DAT_011d8a88)
        DAT_011d8a88 = new Dummy_00718c90;
    return DAT_011d8a88;
}

// @fnv 0x00a011f0
// src: XBOX_PDB 0x00a011f0
// pdb: Tile::GetString | Tile.obj | retail, upstream name already matches, high
// pdb params: aiTrait
// pdb locals: pvalue
const char* Tile::GetString(int trait)
{
    Value* value = GetValue(trait);
    return value ? value->pString : nullptr;
}
struct FUN_00a01230_shell : public Tile {
    bool IsTraitNonZero(int);
};

// Looks up the Value for aeTrait and returns whether its fValue is non-zero, or false if no Value exists.
// @fnv 0x00a01230
// pdb: Tile::IsTrue | Tile.obj | retail, call graph, high
// pdb params: aeTrait
// pdb locals: pvalue
bool FUN_00a01230_shell::IsTraitNonZero(int aeTrait)
{
    Value* pvalue = GetValue(aeTrait);
    if (pvalue)
    {
        float fval = pvalue->fValue;
        return fval != 0.0;
    }
    return false;
}

struct FUN_00a01290_shell : public Tile {
    void SetTraitAndReset(int, float);
};

// Sets the given trait to afValue and then immediately resets it to 0.0f, both with the third argument true.
// @fnv 0x00a01290
// pdb: Tile::Poke | Tile.obj | retail, call graph, high
// pdb params: aiTrait, afValue
void FUN_00a01290_shell::SetTraitAndReset(int aiTrait, float afValue)
{
    Set(aiTrait, afValue, true);
    Set(aiTrait, 0.0f, true);
}

struct FUN_00a013d0_shell : public Tile {
    float GetTotalFloat();
};

// Sums GetFloat(0xfa1) for this tile and each linked tile whose GetFloat(0xfa8) is nonzero, returning the total.
// @fnv 0x00a013d0
// pdb: Tile::GetRealX | Tile.obj | debug, call graph, high
// pdb locals: fx, ptile
float FUN_00a013d0_shell::GetTotalFloat()
{
    float fTotal = GetFloat(0xfa1);
    Tile* ptile = *(Tile**)((char*)this + 0x28);
    while (ptile)
    {
        if (ptile->GetFloat(0xfa8) != 0.0)
        {
            fTotal += ptile->GetFloat(0xfa1);
        }
        ptile = *(Tile**)((char*)ptile + 0x28);
    }
    return fTotal;
}

struct FUN_00a01440_shell : public Tile {
    float GetAccumulatedFloat();
};

extern const double gModifierZero;

// Sums GetFloat(0xfa2) over this tile and its 0x28-linked chain, adding each linked tile's 0xfa2 when its 0xfa8 differs from gModifierZero.
// @fnv 0x00a01440
// pdb: Tile::GetRealY | Tile.obj | retail, call graph, high
// pdb locals: fy, ptile
float FUN_00a01440_shell::GetAccumulatedFloat()
{
    float fTotal = GetFloat(0xfa2);
    Tile* ptile = *(Tile**)((char*)this + 0x28);
    while (ptile != 0)
    {
        if (ptile->GetFloat(0xfa8) != gModifierZero)
        {
            fTotal = ptile->GetFloat(0xfa2) + fTotal;
        }
        ptile = *(Tile**)((char*)ptile + 0x28);
    }
    return fTotal;
}

int __cdecl Tile_TextToTrait(const char*);

// Copies characters before '(' into text and characters inside parentheses into apParam, then passes text to FUN_00a01860 and returns its result.
// @fnv 0x00a018d0
// src: XBOX_RETAIL_PDB 0x00a018d0
// pdb: Tile::TextToTraitAndParam | Tile.obj | retail, call graph, high
// pdb params: apText, apParam
// pdb locals: isubindex, text, a
int __cdecl Tile_TextToTraitAndParam(const char* apText, char* apParam)
{
    if (!apText || !*apText || !apParam)
        return 0x80000000;

    int iParamIndex = -1;
    char text[256];
    *apParam = 0;
    text[0] = 0;

    for (int a = 0; a < 0xff && apText[a]; ++a)
    {
        apParam[a + 1] = 0;
        text[a + 1] = 0;
        if (apText[a] == '(')
        {
            iParamIndex = 0;
        }
        else if (apText[a] == ')')
        {
            a = 0x100;
        }
        else if (iParamIndex >= 0)
        {
            apParam[iParamIndex] = apText[a];
            ++iParamIndex;
        }
        else
        {
            text[a] = apText[a];
        }
    }

    return Tile_TextToTrait(text);
}

// An empty suffix denotes a reference indexed by the destination value.
// @fnv 0x00a01a20
// src: COMMUNITY 0x00a01a20
// pdb: Tile::GetExtraDataFromTraitName | Tile.obj | retail, upstream name already matches, high
// pdb params: apTraitName
// pdb locals: plast_
int __cdecl Tile_GetExtraDataFromTraitName(const char* apTraitName)
{
    const char* suffix = std::strrchr(apTraitName, '_');
    if (!suffix)
        return 0;
    return suffix[1] ? static_cast<int>(std::strtol(suffix + 1, nullptr, 10)) : -1;
}

extern int DAT_011f3330;
__declspec(dllimport) void __stdcall EnterCriticalSection(void* lpCriticalSection);

// @fnv 0x00a044f0
// src: XBOX_PDB 0x00a044f0
// pdb: AutoTileLock::AutoTileLock | Tile.obj | debug, upstream name already matches, high
void __cdecl AutoTileLock_AutoTileLock()
{
    EnterCriticalSection(&DAT_011f3330);
}

namespace fnv_00a04500 {
extern _RTL_CRITICAL_SECTION DAT_011f3330;
extern void (__stdcall * const __imp__LeaveCriticalSection)(_RTL_CRITICAL_SECTION *);

// @fnv 0x00a04500
// src: GUESS 0x00a04500 (confidence: medium)
// pdb: AutoTileLock::~AutoTileLock | Tile.obj | debug, call graph, medium
void __cdecl Object___imp__LeaveCriticalSection_Thunk()
{
    __imp__LeaveCriticalSection(&DAT_011f3330);
}
}  // namespace fnv_00a04500

struct FUN_00a074d0_shell : public Tile {
    void Tile_SetNeedsUpdate(int);
};

void __cdecl Tile_AddDirtyTile(Tile*);

// @fnv 0x00a074d0
// src: XBOX_PDB 0x00a074d0
// pdb: Tile::SetNeedsUpdate | Tile.obj | debug, upstream name already matches, high
// pdb params: aiFlag
// pdb locals: iold
void FUN_00a074d0_shell::Tile_SetNeedsUpdate(int aiFlag)
{
    if ((unsigned int)aiFlag > 0x3ff) {
        return;
    }
    unsigned int iold = *(unsigned int*)((char*)this + 0x30);
    *(unsigned int*)((char*)this + 0x30) &= 0xfffffc00;
    *(unsigned int*)((char*)this + 0x30) |= aiFlag;
    if (*(unsigned int*)((char*)this + 0x30) != iold) {
        Tile_AddDirtyTile(this);
    }
}

// ORs aiFlag into the flags at offset 0x30 when aiFlag is at most 0x3ff, and calls FUN_00a07690 if the flags changed.
// @fnv 0x00a07530
// src: COMMUNITY 0x00a07530
// pdb: Tile::AddNeedsUpdate | Tile.obj | debug, call graph, medium
// pdb params: aiFlag
// pdb locals: iold
void Tile::Tile_SetChangeFlag(int aiFlag)
{
    if (static_cast<unsigned>(aiFlag) > 0x3ff)
        return;
    const unsigned previous = uiFlags;
    uiFlags |= aiFlag;
    if (uiFlags != previous)
        Tile_AddDirtyTile(this);
}
struct FUN_00a07ed0_shell : public Tile {
    bool Tile_HasFadeControl(int);
};

struct FadeControlItem {
    char pad[0x10];
    int m_iValueId;
    Tile* pTile;
};

struct FadeControlNode {
    FadeControlItem* m_item;
    FadeControlNode* m_pkNext;
};

extern FadeControlNode DAT_011f3348;

// Walks the DAT_011f3348 fade-control list and returns true if an item matches aiTrait and points to this tile.
// @fnv 0x00a07ed0
// src: XBOX_PDB 0x00a07ed0
// pdb: Tile::HasFadeControl | Tile.obj | debug, upstream name already matches, high
// pdb params: aiTrait
// pdb locals: pfade
bool FUN_00a07ed0_shell::Tile_HasFadeControl(int aiTrait)
{
    for (FadeControlNode* pfade = &DAT_011f3348; pfade && pfade->m_item; pfade = pfade->m_pkNext) {
        if (pfade->m_item->m_iValueId == aiTrait && pfade->m_item->pTile == this) {
            return true;
        }
    }
    return false;
}

namespace fnv_00a07f30 {
struct FUN_00a07f30_shell : public Tile {
    float GetTraitFloat(int);
};

struct FadeItem_00a07f30 {
    int pad0;
    float m_fAlpha;
    int pad8;
    int padC;
    int m_iValueId;
    Tile* pTile;
};

struct FadeNode_00a07f30 {
    FadeItem_00a07f30* m_item;
    FadeNode_00a07f30* m_pkNext;
};

extern FadeNode_00a07f30 DAT_011f3348;

// @fnv 0x00a07f30
// pdb: Tile::GetFadeEndFor | Tile.obj | retail, call graph (shared callers), high
// pdb params: aiTrait
// pdb locals: iendValue, pfade
float FUN_00a07f30_shell::GetTraitFloat(int aiTrait)
{
    int iendValue = -1;
    for (FadeNode_00a07f30* pfade = &DAT_011f3348; pfade && pfade->m_item; pfade = pfade->m_pkNext) {
        if (pfade->m_item->m_iValueId == aiTrait && pfade->m_item->pTile == this) {
            iendValue = pfade->m_item->m_fAlpha;
        }
    }
    return iendValue == -1.0 ? GetFloat(aiTrait) : iendValue;
}
}  // namespace fnv_00a07f30

namespace fnv_00a07fc0 {
struct FUN_00a07fc0_shell : public Tile {
    bool Tile_GetFadeFinished(int);
};

__declspec(dllimport) unsigned long __stdcall timeGetTime();

struct FadeControlDummy {
    float fStart;             // +0x00
    float m_fEndValue;               // +0x04
    unsigned int m_uiState; // +0x08
    float fDuration;          // +0x0c
    int m_iValueId;               // +0x10
    Tile* pTile;              // +0x14
    int iType;                // +0x18
};

struct FadeListDummy {
    FadeControlDummy* m_item;
    FadeListDummy* m_pkNext;
};

extern FadeListDummy DAT_011f3348;

// @fnv 0x00a07fc0
// src: XBOX_PDB 0x00a07fc0
// pdb: Tile::GetFadeFinished | Tile.obj | retail, upstream name already matches, high
// pdb params: aiTrait
// pdb locals: pfade
bool FUN_00a07fc0_shell::Tile_GetFadeFinished(int aiTrait)
{
    for (FadeListDummy* pfade = &DAT_011f3348; pfade && pfade->m_item; pfade = pfade->m_pkNext)
    {
        if (pfade->m_item->m_iValueId == aiTrait && pfade->m_item->pTile == this)
        {
            if (pfade->m_item->iType != 1)
            {
                unsigned int now = timeGetTime();
                return ((float)(now - pfade->m_item->m_uiState) / pfade->m_item->fDuration >= 1.0) ? true : false;
            }
            else
            {
                return false;
            }
        }
    }
    return true;
}
}  // namespace fnv_00a07fc0

// Walks up the parent chain until a tile with a non-null NiNode is found and returns that NiNode, or null if none exists.
// @fnv 0x00a089c0
// pdb: Tile::GetParentModel | Tile.obj | debug, call graph, high
// pdb locals: ptile
NiNode* Tile::GetUnderlyingNode()
{
    Tile* ptile = this;
    NiNode* m;
    while (ptile && (m = ptile->spModel.m_pObject, !m)) {
        ptile = ptile->pParent;
    }
    if (ptile) {
        NiNode* a = ptile->spModel.m_pObject;
        if (a) {
            NiNode* b = ptile->spModel.m_pObject;
            return b;
        }
    }
    return 0;
}

const char* __cdecl Tile_TraitToText(int);
int __cdecl Tile_TextToTrait(const char*);

// Builds a value name from the base trait name and ID, then returns the value looked up by that name.
// @fnv 0x00a0a0b0
// src: GUESS 0x00a0a0b0 (confidence: high)
// pdb: Tile::GetUnderscoreValue | Tile.obj | debug, object-file run extension, low
// pdb params: aiBaseTrait, aiID
// pdb locals: strValueName, strBaseName
Tile::Value* Tile::GetIndexedTraitValue(int aiBaseTrait, int aiID)
{
    char strValueName[260];
    const char* strBaseName = Tile_TraitToText(aiBaseTrait);
    if (!strBaseName || _snprintf_s(strValueName, sizeof(strValueName), _TRUNCATE,
                                    "%s%d", strBaseName, aiID) < 0)
        return nullptr;
    return GetValue(Tile_TextToTrait(strValueName));
}

extern MemoryManager g_memoryManager;
// A one-word aggregate keeps the deleting-destructor flag on the stack in the thiscall ABI.
struct TileDeletionFlags { unsigned int value; };
// Calls FUN_00a20650, deallocates this via g_memoryManager when flags has bit 1 set, and returns this.
// @fnv 0x00a0bde0
// pdb: Tile3D::`scalar deleting destructor' | Tile.obj | retail, vtable slot, high
Tile3D* __fastcall DeleteTile3D(Tile3D* self, TileDeletionFlags flags)
{
    self->Tile3D::~Tile3D();
    if (flags.value & 1)
        g_memoryManager.Deallocate(self);
    return self;
}

namespace fnv_00a0be10 {
struct MenuValueDescriptor {
    void* __vecDelDtor(unsigned int);
    unsigned int m_uiValueId;
    char* m_pName;
};
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 567
typedef char _sizecheck_MenuValueDescriptor[sizeof(MenuValueDescriptor) == 8 ? 1 : -1];
#endif
#line 568

extern MemoryManager g_memoryManager;
// 0x00a0be10 frees the +4 buffer of an eight-byte XML record (XmlFile in tile_ob1_variant), not an XMLStorage class.
struct OwnedXmlBuffer : public MenuValueDescriptor {
    MenuValueDescriptor* XMLStorage_ScalarDtor(unsigned int flags);
};
// @fnv 0x00a0be10
// src: XBOX_DEBUG_PDB 0x00a0be10
// pdb: XMLStorage::`scalar deleting destructor' | Tile.obj | debug, call graph, high
MenuValueDescriptor* OwnedXmlBuffer::XMLStorage_ScalarDtor(unsigned int flags)
{
    if (m_pName) {
        char* p = m_pName;
        g_memoryManager.Deallocate(p);
    }
    m_pName = 0;
    if (flags & 1) {
        g_memoryManager.Deallocate(this);
    }
    return this;
}
}  // namespace fnv_00a0be10

void __cdecl Tile_AddDirtyTile(Tile*);
struct TV { bool IsVisible(); };
struct XL { void* head; void* RemovePos(void*&); };
extern XL DAT_011f3324;
// Iterates the tile list, and for each visible tile clears flags 0x800 and 0x1000, calls FUN_00a07690, and removes it from the list.
// @fnv 0x00a078e0
// src: COMMUNITY 0x00a078e0
// pdb: Tile::CheckHibernatingTiles | Tile.obj | retail, upstream name already matches, high
// pdb locals: xelem, ptile
void Tile_CheckHibernatingTiles()
{
    void* xelem = DAT_011f3324.head;
    while (xelem) {
        Tile* ptile = *(Tile**)((char*)xelem + 8);
        char pad[0x20];
        if (((TV*)ptile)->IsVisible()) {
            0 ? (*(unsigned int*)((char*)ptile + 0x30) |= 0x800) : (*(unsigned int*)((char*)ptile + 0x30) &= ~0x800);
            0 ? (*(unsigned int*)((char*)ptile + 0x30) |= 0x1000) : (*(unsigned int*)((char*)ptile + 0x30) &= ~0x1000);
            Tile_AddDirtyTile(ptile);
            DAT_011f3324.RemovePos(xelem);
        } else {
            xelem = xelem ? *(void**)xelem : 0;
        }
    }
}

struct FUN_00a079d0_shell : public Tile {
    void UpdateTileChildren();
};

struct ListNode_00a079d0 {
    ListNode_00a079d0* next;
    void* prev;
    Tile* item;
};

// Walks the linked list at this+4 and, for each Tile, calls FUN_00a07530(0x80) if IsTraitNonZero(0xfa6) is true, otherwise recurses into UpdateTileChildren.
// @fnv 0x00a079d0
// pdb: Tile::UpdateClipwindows | Tile.obj | debug, object-file gap fill, medium
// pdb locals: xelem, pitem
void FUN_00a079d0_shell::UpdateTileChildren()
{
    ListNode_00a079d0* kPos;
    Tile* pitem;
    {
        ListNode_00a079d0* head = *(ListNode_00a079d0**)((char*)this + 4);
        kPos = head;
    }
    while (kPos) {
        Tile** xelem = &kPos->item;
        kPos = kPos->next;
        pitem = *xelem;
        if (((FUN_00a01230_shell*)pitem)->IsTraitNonZero(0xfa6))
            reinterpret_cast<Tile*>(pitem)->Tile_SetChangeFlag(0x80);
        else
            ((FUN_00a079d0_shell*)pitem)->UpdateTileChildren();
    }
}

// @fnv 0x00a0a270
// src: XBOX_PDB 0x00a0a270
void Tile::Value::SetFloat(float value, bool clearActions)
{
    const bool changed = fValue != value || pString != nullptr;
    fValue = value;
    if (pString) {
        g_memoryManager.Deallocate(pString);
        pString = nullptr;
    }
    if (clearActions)
        ClearActions();
    Evaluate(changed);
}
struct FUN_009ff600_shell : public Tile {
    void InitTile(Tile*, char*, Tile*);
};

struct NP_0081c630 { NP_0081c630& operator=(void*); };
struct TileStandIn_009ff600 { void SetParent(Tile*, Tile*); };

// @fnv 0x009ff600
// pdb: Tile::Init | Tile.obj | retail, vtable slot, high
// pdb params: apParent, apName, apReplacedTile
void FUN_009ff600_shell::InitTile(Tile* apParent, char* apName, Tile* apReplacedTile)
{
    *(Tile**)((char*)this + 0x28) = 0;
    ((NP_0081c630*)((char*)this + 0x2c))->operator=(0);
    {
        int aiPad1[10];
        StrMem* pName = (StrMem*)((char*)this + 0x20);
        pName->Set("", 0);
    }
    *((char*)this + 0x35) = 0;
    *(unsigned int*)((char*)this + 0x30) = 0;
    if (apParent)
        ((TileStandIn_009ff600*)this)->SetParent(apParent, apReplacedTile);
    if (apName)
    {
        int aiPad1[8];
        StrMem* pName = (StrMem*)((char*)this + 0x20);
        pName->Set(apName, 0);
    }
}

struct FUN_00a00e90_shell : public Tile {
    void* FindTraitValue(int);
};

extern int DAT_011f3330;
__declspec(dllimport) void __stdcall EnterCriticalSection(void*);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
// @fnv 0x00a00e90
// pdb: Tile::GetValueQ | Tile.obj | retail, call graph, high
// pdb params: aiTrait
// pdb locals: pret, i
void* FUN_00a00e90_shell::FindTraitValue(int aiTrait)
{
 unsigned int uiIndex;
 {
 Tile::Value* pFoundValue;
 {
 unsigned int uiSizeA;
 {
 unsigned int uiSizeB;
    pFoundValue = 0;
    uiIndex = 0;
    EnterCriticalSection(&DAT_011f3330);
    while ((uiSizeA = *(unsigned int*)((char*)this + 0x18), uiIndex < uiSizeA)
           && (*(Tile::Value***)((char*)this + 0x14))[uiIndex]->m_iValueId < aiTrait)
        uiIndex++;
    if ((uiSizeB = *(unsigned int*)((char*)this + 0x18), uiIndex < uiSizeB)
        && (*(Tile::Value***)((char*)this + 0x14))[uiIndex]->m_iValueId == aiTrait)
        pFoundValue = (*(Tile::Value***)((char*)this + 0x14))[uiIndex];
    LeaveCriticalSection(&DAT_011f3330);
    return pFoundValue;
 }
 }
 }
}

namespace fnv_00a01000 {
struct FUN_00a01000_shell : public Tile {
    void* GetOrCreateTraitValue(int);
};

extern MemoryManager g_memoryManager;
struct P09Value { int m_uiSoundID; void* pParent; float fValue; void* p0c; void* p10; };
int __cdecl Tile_ValueSortFunc(const void*, const void*);
void __cdecl FUN_00fda2a0();
int __cdecl _atexit(void (__cdecl*)());
struct P09Traits {
    unsigned int BinarySearch(P09Value*&, int (__cdecl*)(const void*, const void*));
    void InsertInSortedOrder(P09Value*&, int (__cdecl*)(const void*, const void*));
};
extern int DAT_011f3330;
__declspec(dllimport) void __stdcall EnterCriticalSection(void*);
__declspec(dllimport) void __stdcall LeaveCriticalSection(void*);
extern int DAT_011f338c;
extern void* DAT_011f3390;
extern float DAT_011f3394;
extern void* DAT_011f3398;
extern void* DAT_011f339c;
extern unsigned int DAT_011f33a0;
// Looks up a P09Value by aiTrait in the map at this+0x10, allocating and inserting a new one if absent, under a critical section.
// @fnv 0x00a01000
// pdb: Tile::GetOrCreateValue | Tile.obj | retail, call graph, high
// pdb params: aiTrait
// pdb locals: preturnVal, uifoundIndex
void* FUN_00a01000_shell::GetOrCreateTraitValue(int aiTrait)
{
    P09Value* preturnVal = 0;
    EnterCriticalSection(&DAT_011f3330);
    if (!(DAT_011f33a0 & 1)) {
        DAT_011f33a0 |= 1;
        DAT_011f338c = 0x80000000;
        DAT_011f3390 = 0;
        DAT_011f3394 = 0.0f;
        DAT_011f3398 = 0;
        DAT_011f339c = 0;
        _atexit(FUN_00fda2a0);
    }
    unsigned int uifoundIndex = (unsigned int)-1;
    DAT_011f338c = aiTrait;
    {
        P09Value* pSearchKey = (P09Value*)&DAT_011f338c;
        uifoundIndex = ((P09Traits*)((char*)this + 0x10))->BinarySearch(pSearchKey, Tile_ValueSortFunc);
    }
    if (uifoundIndex != (unsigned int)-1) {
        preturnVal = (*(P09Value***)((char*)this + 0x14))[uifoundIndex];
    } else {
        P09Value* pNew = (P09Value*)g_memoryManager.Allocate(0x14);
        P09Value* pInitValue = pNew ? (pNew->m_uiSoundID = 0x80000000, pNew->pParent = 0, pNew->fValue = 0.0f,
            pNew->p0c = 0, pNew->p10 = 0, pNew) : 0;
        preturnVal = pInitValue;
        preturnVal->m_uiSoundID = aiTrait;
        preturnVal->pParent = this;
        ((P09Traits*)((char*)this + 0x10))->InsertInSortedOrder(preturnVal, Tile_ValueSortFunc);
    }
    LeaveCriticalSection(&DAT_011f3330);
    return preturnVal;
}
}  // namespace fnv_00a01000

void __cdecl _FNV_Warning(const char*, ...);
// @fnv 0x00a031b0
// src: XBOX_RETAIL_PDB 0x00a031b0
// pdb: Tile::BuildAndNameTree | Tile.obj | retail, string-set bridge, high
// pdb params: apTemplate
// pdb locals: pparent, xelem, pitem, pfirst_tile, ptile
Tile* Tile::BuildAndNameTree(Tile__TileTemplate* source)
{
    Tile* parent = this;
    Tile* first = nullptr;
    for (auto* link = source->items.m_pkHead; link; link = link->m_pkNext) {
        auto* item = link->m_element;
        if (item->kind == 6) {
            Tile* child = fnv_00a00c20::Tile_CreateByID(static_cast<int>(item->value));
            if (!child) {
                _FNV_Warning("MENUS: Unable to create tile. Aborting menu creation.");
                return nullptr;
            }
            child->Init(parent, item->text.pString, nullptr);
            if (item->value == 906.0f) {
                child->Set(0xfaa, -1.0f, true);
                child->Set(0xfaf, 1.0f, true);
                child->Set(0xff5, -1.0f, true);
                child->Set(0xfb2, 255.0f, true);
                child->Set(0xfb3, 255.0f, true);
                child->Set(0xfb4, 255.0f, true);
                child->Set(0xfa9, 0.0f, true);
                child->Set(0xfcc, "solid.dds", true);
                child->Set(0xff9, g_011f3368.GetString(), true);
                child->Tile_SetChangeFlag(0x20);
            }
            if (!first)
                first = child;
            // The second pass can now resolve references to later siblings.
            item->tile = child;
            parent = child;
        } else if (item->kind == 7 && parent) {
            parent = parent->pParent;
        }
    }
    return first;
}
struct EmptyPolymorphicObject {
    void* __vecDelDtor(unsigned int);
    char _pad_0[1];
};
typedef char _sizecheck_AutoTileLock[sizeof(EmptyPolymorphicObject) == 1 ? 1 : -1];
void __cdecl AutoTileLock_AutoTileLock();
namespace fnv_00a04500 { void __cdecl Object___imp__LeaveCriticalSection_Thunk(); }

// @fnv 0x00a03d40
// src: XBOX_PDB 0x00a03d40
// pdb: Tile::GetMenuTile | Tile.obj | retail, upstream name already matches, high
// pdb locals: __my_auto_tile_lock, ptile
Tile* Tile::GetMenuTile()
{
    AutoTileLock_AutoTileLock();
    Tile* tile = this;
    while (tile->pParent && tile->pParent->pParent)
        tile = tile->pParent;
    fnv_00a04500::Object___imp__LeaveCriticalSection_Thunk();
    return tile;
}
namespace fnv_00a077c0 {
// 0x011f332c is the list count/allocator at list+8; 0x0043a010 is NiTPointerAllocator::Allocate.
extern NiTListBase<NiTPointerAllocator<unsigned int>, Tile*>::AntiBloatAllocator DAT_011f332c;
struct FUN_004ed8c0_shell_00a077c0 { void NiTListBase_NiTPointerAllocator_unsigned_int_BSFaceGenKeyframe_AddNodeTail(void*); };
extern FUN_004ed8c0_shell_00a077c0 DAT_011f3324;
extern int DAT_011f32d8;
extern void** DAT_011f3328;

// If apTile is valid, lacks flag 0x800 and is not the excluded list entry, adds it to DAT_011f332c, increments DAT_011f32d8, sets flag 0x800 and clears 0x1000.
// @fnv 0x00a077c0
// src: COMMUNITY 0x00a077c0
// pdb: Tile::AddHibernatingTile | Tile.obj | retail, upstream name already matches, high
// pdb params: apTile
void Tile_AddHibernatingTile(Tile* apTile)
{
    void* pNode;
    {
    int iUnused;
    {
    Tile* pTile1;
    {
    Tile* pTile2;
    {
    unsigned int uiFlags1;
    {
    unsigned int uiFlags2;
    if (apTile && !(bool)(int)((*(unsigned int*)((char*)apTile + 0x30) & 0x800) != 0)
        && ((bool)(int)(DAT_011f332c.m_uiCount == 0) || apTile != DAT_011f3328[2]))
    {
        DAT_011f32d8++;
        pNode = DAT_011f332c.Allocate();
        ((void**)pNode)[2] = apTile;
        DAT_011f3324.NiTListBase_NiTPointerAllocator_unsigned_int_BSFaceGenKeyframe_AddNodeTail(pNode);
        pTile1 = apTile;
        if (1)
        {
            *(unsigned int*)((char*)pTile1 + 0x30) |= 0x800;
            uiFlags1 = *(unsigned int*)((char*)pTile1 + 0x30);
        }
        else
        {
            *(unsigned int*)((char*)pTile1 + 0x30) &= ~0x800;
            uiFlags1 = *(unsigned int*)((char*)pTile1 + 0x30);
        }
        pTile2 = apTile;
        if (0)
        {
            *(unsigned int*)((char*)pTile2 + 0x30) |= 0x1000;
            uiFlags2 = *(unsigned int*)((char*)pTile2 + 0x30);
        }
        else
        {
            *(unsigned int*)((char*)pTile2 + 0x30) &= ~0x1000;
            uiFlags2 = *(unsigned int*)((char*)pTile2 + 0x30);
        }
    }
    }
    }
    }
    }
    }
}
}  // namespace fnv_00a077c0

namespace fnv_00a07c60 {
struct FUN_00a07c60_shell : public Tile {
    void StartFade(int, float, float, float, int);
};

extern MemoryManager g_memoryManager;
struct P09Fade { float fStart; float m_fEndValue; unsigned long m_uiState; float fScaleMultiplier; int m_iValueId; Tile* pTile; int eType; };
struct FUN_00a0c7c0_Helper { void AddToHead(P09Fade**); };
extern FUN_00a0c7c0_Helper DAT_011f3348;
struct P09TileFade { void UpdateTrait(int); };
int __cdecl GetTileValueID(const char*, int);
extern double DAT_01011588;
extern double _gModifierZero;
__declspec(dllimport) unsigned long __stdcall GetTickCount();
// Starts a fade on this tile: allocates a P09Fade, fills start/end/length/type and tick, sets flash traits for types 2 and 3, then queues it via DAT_011f3348.
// @fnv 0x00a07c60
// pdb: Tile::AddFadeControl | Tile.obj | retail, call graph, high
// pdb params: aiTrait, afStart, afEnd, afLength, aeFadeType
// pdb locals: pnewFade, ftotalFlashes
void FUN_00a07c60_shell::StartFade(int aiTrait, float afStart, float afEnd, float afLength, int aeFadeType)
{
    P09Fade* pFade;
    if (afStart != afEnd && afLength > _gModifierZero) {
        float ftotalFlashes;
        ((P09TileFade*)this)->UpdateTrait(aiTrait);
        {
            void* pMem = g_memoryManager.Allocate(0x1c);
            pFade = (P09Fade*)pMem;
        }
        pFade->pTile = this;
        pFade->m_iValueId = aiTrait;
        pFade->fStart = afStart;
        pFade->m_fEndValue = afEnd;
        pFade->fScaleMultiplier = afLength * 1000.0;
        {
            unsigned long ulFadeStartTimeTick = GetTickCount();
            pFade->m_uiState = ulFadeStartTimeTick;
        }
        pFade->eType = aeFadeType;
        if (aeFadeType == 3) {
            ftotalFlashes = afLength / DAT_01011588;
            int iFlash = GetTileValueID("_FlashCount", -1);
            Set(iFlash, 0.0f, true);
            Set(GetTileValueID("_TotalFlashCount", -1), ftotalFlashes - 2.0, true);
            pFade->fScaleMultiplier = afLength / ftotalFlashes * 1000.0;
        }
        if (aeFadeType == 2) {
            int iFlash2 = GetTileValueID("_FlashCount", -1);
            Set(iFlash2, 0.0f, true);
        }
        DAT_011f3348.AddToHead(&pFade);
        {
            int iPad0, iPad1, iPad2;
        }
    }
}
}  // namespace fnv_00a07c60

namespace fnv_00a07dc0 {
struct FUN_00a07dc0_shell : public Tile {
    void RemoveFadeItemsForTile(int);
};

extern MemoryManager g_memoryManager;
struct P03FadeItem { char pad[0x10]; int m_iValueId; Tile* pTile; };
struct P03FadeNode { P03FadeItem* item; P03FadeNode* next; };
struct P03FadeList { P03FadeItem* item; P03FadeNode* next; void ProcessEntries_00a0cbe0(P03FadeItem**); };
extern P03FadeList DAT_011f3348;
struct FUN_00a0c7c0_Helper { void AddToHead(Tile__TileTemplate**); };
struct FUN_00ae83e0 { P03FadeItem* item; P03FadeNode* next; ~FUN_00ae83e0(); };
// @fnv 0x00a07dc0
// pdb: Tile::RemoveFadeControl | Tile.obj | retail, call graph, high
// pdb params: aiTrait
// pdb locals: removeList, pfade, premove, ptoBeDeleted
void FUN_00a07dc0_shell::RemoveFadeItemsForTile(int aiTrait)
{
    FUN_00ae83e0 ptoBeDeleted = { 0, 0 };
    P03FadeNode* removeList;
    P03FadeNode* pDel;
    P03FadeItem* pfade;
    void* premove;
    for (removeList = (P03FadeNode*)&DAT_011f3348; removeList && removeList->item; removeList = removeList->next) {
        if ((removeList->item->m_iValueId == aiTrait || aiTrait == (int)0x80000000) && removeList->item->pTile == this)
            ((FUN_00a0c7c0_Helper*)&ptoBeDeleted)->AddToHead((Tile__TileTemplate**)removeList);
    }
    for (pDel = (P03FadeNode*)&ptoBeDeleted; pDel && pDel->item; pDel = pDel->next) {
        pfade = pDel->item;
        DAT_011f3348.ProcessEntries_00a0cbe0(&pfade);
        premove = pfade;
        g_memoryManager.Deallocate(premove);
    }
    { struct P03Pad { int a[18]; } aiPad; }
    ((BSSimpleList<unsigned char*>*)&ptoBeDeleted)->RemoveAll();
}
}  // namespace fnv_00a07dc0

// @fnv 0x00a08f20
// src: XBOX_DEBUG_PDB 0x00a08f20
// pdb: Tile::SearchForTileByName | Tile.obj | debug, call graph, high
// pdb params: apTarget, apName
// pdb locals: xelem, pitem
Tile* __cdecl Tile_SearchForTileByName(Tile* root, const char* name)
{
    if (!root || !name)
        return nullptr;
    if (root->xName.pString && !_stricmp(root->xName.pString, name))
        return root;
    for (auto* link = root->xChildren.m_pkHead; link; link = link->next) {
        if (auto* match = Tile_SearchForTileByName(link->tile, name))
            return match;
    }
    return nullptr;
}
extern MemoryManager g_memoryManager;
extern void* DAT_01094c2c;
extern void* DAT_01094c38;
struct P03Value { void AppendFloatAction(int aiActionType, float afActionVal); };
// Allocates a Tile__FloatAction with the given action type and value, then appends it to the end of the action list at this+0x10 or sets it as the head.
// @fnv 0x00a09080
// pdb: Tile::Value::AddAction | Tile.obj | retail, call graph, high
// pdb params: aiActionType, afActionVal
// pdb locals: ptail, pnewAction
void P03Value::AppendFloatAction(int aiActionType, float afActionVal)
{
    Tile__Action* pNew = *(Tile__Action**)((char*)this + 0x10);
    Tile__FloatAction* pMem;
    void* ptail = g_memoryManager.Allocate(0x10);
    Tile__FloatAction* pnewAction = ptail ? (((Tile__Action*)ptail)->m_ppVirtualMethodTable = (void**)&DAT_01094c38,
        ((Tile__Action*)ptail)->eActionType = (Tile::VALUE_ACTION)2000,
        ((Tile__Action*)ptail)->m_pActionSuccessor = 0,
        ((Tile__Action*)ptail)->m_ppVirtualMethodTable = (void**)&DAT_01094c2c,
        (Tile__FloatAction*)ptail) : 0;
    pMem = pnewAction;
    pMem->eActionType = (Tile::VALUE_ACTION)aiActionType;
    pMem->fValue = afActionVal;
    if (pNew) {
        while (pNew->m_pActionSuccessor)
            pNew = pNew->m_pActionSuccessor;
        pNew->m_pActionSuccessor = pMem;
    } else {
        *(Tile__Action**)((char*)this + 0x10) = pMem;
    }
}

namespace fnv_00a09200 {
extern MemoryManager g_memoryManager;
struct Value_00a09200;
struct Reaction_00a09200 { Value_00a09200* pValue; Reaction_00a09200* pNext; };
struct Action_00a09200 {
    virtual void v0();
    virtual unsigned long GetRef();
    int iType;
    Action_00a09200* pNext;
};
struct BSMapBase_00a09200 {
    bool GetAt(unsigned long, Reaction_00a09200*&);
    void FUN_00a1e240(unsigned long);
    void InsertOrUpdate(unsigned long, Reaction_00a09200*);
};
extern BSMapBase_00a09200 DAT_011f3358;
struct Value_00a09200 {
    void RemoveFromReactions();
};

// Walks the action list, removes this value from each referenced reaction list, updates or clears the map entry, and deletes the actions.
// @fnv 0x00a09200
// pdb: Tile::Value::ClearActions | Tile.obj | retail, call graph, high
// pdb locals: ppcurrAction, pcurrAction, preactionListA, pprevhead, ppcurrReaction, pcurrReaction
void Value_00a09200::RemoveFromReactions()
{
    Action_00a09200* pcurrAction;
    {
    Action_00a09200** ppcurrAction;
    {
    Reaction_00a09200* preactionListA;
    {
    Reaction_00a09200* pcurrReaction;
    {
    Reaction_00a09200** ppcurrReaction;
    {
    Reaction_00a09200* pOriginalHead;
    {
    void* pDeletedReaction;
    {
    void* pDeletedAction;
    {
    int aiPad[8];
    {
    int iActionIndex;
    ppcurrAction = (Action_00a09200**)((char*)this + 0x10);
    while ((pcurrAction = *ppcurrAction) != 0)
    {
        if (pcurrAction->GetRef())
        {
            preactionListA = 0;
            if (DAT_011f3358.GetAt(pcurrAction->GetRef(), preactionListA))
            {
                ppcurrReaction = &preactionListA;
                pOriginalHead = *ppcurrReaction;
                while ((pcurrReaction = *ppcurrReaction) != 0)
                {
                    if (pcurrReaction->pValue != this)
                    {
                        ppcurrReaction = &pcurrReaction->pNext;
                    }
                    else
                    {
                        *ppcurrReaction = pcurrReaction->pNext;
                        pDeletedReaction = pcurrReaction;
                        g_memoryManager.Deallocate(pDeletedReaction);
                    }
                }
                if (!preactionListA)
                    DAT_011f3358.FUN_00a1e240(pcurrAction->GetRef());
                else if (preactionListA != pOriginalHead)
                    DAT_011f3358.InsertOrUpdate(pcurrAction->GetRef(), preactionListA);
            }
        }
        *ppcurrAction = pcurrAction->pNext;
        pDeletedAction = pcurrAction;
        g_memoryManager.Deallocate(pDeletedAction);
    }
    }
    }
    }
    }
    }
    }
    }
    }
    }
}
}  // namespace fnv_00a09200

// @fnv 0x00a0ab70
// Tile::TileTemplate::Clear removes the head before destroying its string.
void Tile__TileTemplate::Clear()
{
    while (items.m_pkHead)
        delete items.PopFront();
}
int __cdecl FUN_00ec6da0(const char*, const char*);
// @fnv 0x00a0af10
Tile__TileTemplate* TileBuildStorage::FindTemplateByName(const char* text)
{
    NiFixedString name(text);
    for (Link* p = &templates; p && p->item; p = p->next) {
        if (name.m_kHandle == p->item->name.m_kHandle)
            return p->item;
    }
    return nullptr;
}
struct NiNode;
struct NiStream;
struct NiTexture;
struct TileShaderProperty;
struct blob4 { char b[4]; };
struct FUN_00a0b280_shell : public Tile {
    void ApplyAlphaAndColorToChildren(NiNode*, float, NiColorA*);
};

struct PropHelper { void* GetProperty(unsigned int); };
struct OH3Child {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual PropHelper* v6();
};
// @fnv 0x00a0b280
// pdb: Tile::SetAlphaAndColor | Tile.obj | retail, vtable slot, high
// pdb params: apNode, afAlpha, aColor
// pdb locals: ui, pchild, pgeom, ptsp, pprop
void FUN_00a0b280_shell::ApplyAlphaAndColorToChildren(NiNode* apNode, float afAlpha, NiColorA* aColor)
{
    if (!apNode)
        return;
    for (unsigned int ui = 0; ui < *(unsigned short*)((char*)apNode + 0xa6); ui++) {
        OH3Child* pchild;
        PropHelper* pgeom;
        {
            void* pprop;
            char* ptsp;
            {
                OH3Child** pa = &(*(OH3Child***)((char*)apNode + 0xa0))[ui];
                {
                    OH3Child* pv = *pa;
                    pchild = pv;
                }
            }
            pgeom = pchild ? pchild->v6() : 0;
            if (pgeom) {
                pprop = pgeom->GetProperty(3);
                ptsp = (char*)pprop;
                *(float*)(ptsp + 0x78) = afAlpha;
                *(NiColorA*)(ptsp + 0x68) = *aColor;
            }
        }
    }
}

struct FUN_00a00f30_shell : public Tile {
    void* Tile_GetValue(int);
};

extern int DAT_011f3330;
int __cdecl _atexit(void (__cdecl*)());
int __cdecl Tile_ValueSortFunc(const void*, const void*);
void __cdecl FUN_00fda290();
extern void (__stdcall *DAT_00fdf05c)(void*);
extern void (__stdcall *DAT_00fdf100)(void*);
extern unsigned int DAT_011f3388;
extern unsigned int DAT_011f3374;
extern int DAT_011f3378;
extern float DAT_011f337c;
extern int DAT_011f3380;
extern int DAT_011f3384;



// Locks a global, stores aiTrait in it, looks up the matching Tile::Value in the array at offset 0x10 and returns it, or null if not found.
// @fnv 0x00a00f30
// src: XBOX_PDB 0x00a00f30
// pdb: Tile::GetValue | Tile.obj | retail, upstream name already matches, high
// pdb params: aiTrait
// pdb locals: preturnVal, uifoundIndex
void* FUN_00a00f30_shell::Tile_GetValue(int aiTrait)
{
    Tile::Value* preturnVal = 0;
    DAT_00fdf05c(&DAT_011f3330);
    if (!(DAT_011f3388 & 1)) {
        DAT_011f3388 |= 1;
        DAT_011f3374 = 0x80000000;
        DAT_011f3378 = 0;
        DAT_011f337c = 0.0f;
        DAT_011f3380 = 0;
        DAT_011f3384 = 0;
        _atexit(FUN_00fda290);
    }
    unsigned int uifoundIndex = 0xffffffff;
    DAT_011f3374 = aiTrait;
    {
        Tile::Value* pkey = (Tile::Value*)&DAT_011f3374;
        uifoundIndex = ((BSSimpleArray<Tile::Value*,8>*)((char*)this + 0x10))->BinarySearch(pkey, Tile_ValueSortFunc);
    }
    if (uifoundIndex != 0xffffffff)
        preturnVal = (*(Tile::Value***)((char*)this + 0x14))[uifoundIndex];
    DAT_00fdf100(&DAT_011f3330);
    return preturnVal;
}

namespace fnv_00a09330 {
extern MemoryManager g_memoryManager;
struct ScrapHeapBuffer;
template<class K, class V> struct BSMapBase {
    bool GetAt(K, V&);
    void FUN_00a1e240(K);
};
extern BSMapBase<unsigned long, ScrapHeapBuffer*> DAT_011f3358;
struct Action_00a09330 {
    virtual void v0();
    virtual void* GetValue();
    int pad4;
    Action_00a09330* pNext;
    void* pValue;
};
struct Reaction_00a09330 { char pad[0x10]; Action_00a09330* pActions; };
struct Node_00a09330 { Reaction_00a09330* pData; Node_00a09330* pNext; };
struct FUN_00a09330_shell {
    int m_iValueId;
    int iVal4;
    float fValue;
    void* pBuf;
    void RemoveFromReactions();
    void ClearActionsAndFreeBuffer();
};
// Calls RemoveFromReactions, clears matching action values and frees the preaction list nodes, then frees pBuf and resets fValue and iVal4.
// @fnv 0x00a09330
// pdb: Tile::Value::~Value | Tile.obj | retail, call graph, low
// pdb note: debug build links it to BSSimpleArray<Tile::Value *,8>::operator[]
// pdb locals: preactionListA, pcurrAction, premove
void FUN_00a09330_shell::ClearActionsAndFreeBuffer()
{
    Node_00a09330* preactionListA = 0;
    RemoveFromReactions();
    if (DAT_011f3358.GetAt((unsigned long)this, (ScrapHeapBuffer*&)preactionListA)) {
        while (preactionListA) {
            Action_00a09330* pcurrAction = preactionListA->pData->pActions;
            while (pcurrAction) {
                if (pcurrAction->GetValue() == this)
                    pcurrAction->pValue = 0;
                pcurrAction = pcurrAction->pNext;
            }
            Node_00a09330* premove = preactionListA;
            preactionListA = preactionListA->pNext;
            {
                void* pMem = premove;
                g_memoryManager.Deallocate(pMem);
            }
        }
        DAT_011f3358.FUN_00a1e240((unsigned long)this);
    }
    if (pBuf) {
        void* pMem = pBuf;
        int unused[6];
        g_memoryManager.Deallocate(pMem);
    }
    fValue = 0.0f;
    iVal4 = 0;
}
}  // namespace fnv_00a09330

struct FUN_00a0c900_shell {
    virtual void v0();
    virtual unsigned int KeyToHashIndex(const char*);
    virtual bool IsKeysEqual(const char*, const char*);
    virtual void SetValue(NiTMapItem<const char*, int>*, const char*, int);
    unsigned int m_uiHashSize;
    NiTMapItem<const char*, int>** m_ppkHashTable;
    unsigned int m_uiCount;
    bool m_bCopy;
    void NiTStringPointerMap_XMLStorage_SetAt(const char* pcKey, int val);
};
// @fnv 0x00a0c900
// src: COMMUNITY 0x00a0c900
// pdb: NiTStringTemplateMap<NiTPointerMap<char const *,NiShader *>,NiShader *>::SetAt | NiD3DShaderFactory.obj | retail, call graph (shared callers), low
// pdb note: debug build links it to NiTStringTemplateMap<NiTPointerMap<char const *,int>,int>::SetAt
// pdb params: pcKey, val
// pdb locals: pkItem, uiIndex, uiDepth
void FUN_00a0c900_shell::NiTStringPointerMap_XMLStorage_SetAt(const char* pcKey, int val)
{
    unsigned int uiIndex = KeyToHashIndex(pcKey);
    NiTMapItem<const char*, int>* pkItem = m_ppkHashTable[uiIndex];
    unsigned int uiDepth = 0;
    while (pkItem) {
        uiDepth++;
        if (IsKeysEqual(pcKey, pkItem->m_key)) {
            int unused[7];
            if (!m_bCopy)
                pkItem->m_key = pcKey;
            pkItem->m_val = val;
            return;
        }
        pkItem = pkItem->m_pkNext;
    }
    pkItem = (NiTMapItem<const char*, int>*)((NiTPointerAllocator<unsigned int>*)&m_uiCount)->Allocate();
    SetValue(pkItem, pcKey, val);
    pkItem->m_pkNext = m_ppkHashTable[uiIndex];
    m_ppkHashTable[uiIndex] = pkItem;
    m_uiCount++;
}

struct FUN_007000b0_shell {
    void HasFlag(int);
    void AnimatingText_GetDisplayMode();
};
// @fnv 0x007000b0
// src: XBOX_PDB 0x007000b0
// pdb: AnimatingText::GetDisplayMode | AnimatingText.obj | debug, upstream name already matches, high
void FUN_007000b0_shell::AnimatingText_GetDisplayMode()
{
    HasFlag(1);
}

struct FUN_007000d0_shell {
    void HasFlag(int);
    void AnimatingText_GetFlashMode();
};
// @fnv 0x007000d0
// src: XBOX_PDB 0x007000d0
// pdb: AnimatingText::GetFlashMode | AnimatingText.obj | debug, upstream name already matches, high
void FUN_007000d0_shell::AnimatingText_GetFlashMode()
{
    HasFlag(2);
}

struct FUN_007000f0_shell {
    bool HasFlag(int mask);
};
// @fnv 0x007000f0
bool FUN_007000f0_shell::HasFlag(int mask)
{
    return (*(unsigned char*)((char*)this + 0x28) & mask) != 0;
}

int __cdecl GetTileValueID(const char* apName, int aiIndex);

// @fnv 0x007267c0
// src: XBOX_PDB 0x007267c0
int VATSMenu::ListBox_enum_MiscStatManager_MiscStatID_NumUnfiltered()
{
    static int iNumFilteredTrait = GetTileValueID("_num_filtered", -1);
    return GetSelectedTargetIndex() - (unsigned int)reinterpret_cast<Tile*>(xTemplates.m_pkNext)->GetFloat(iNumFilteredTrait);
}

// @fnv 0x00a01160
// src: COMMUNITY 0x00a01160
int __cdecl Tile_ValueSortFunc(int** pFirst, int** pSecond)
{
    int** pa = pFirst;
    int** pb = pSecond;
    if (**pa < **pb)
        return -1;
    if (**pa > **pb)
        return 1;
    return 0;
}

extern "C" void __cdecl Object___imp__LeaveCriticalSection_Thunk();

struct FUN_00a0baf0_class {
    void ForwardCall_00a0baf0();
};

// @fnv 0x00a0baf0
// src: GUESS 0x00a0baf0 (confidence: low)
void FUN_00a0baf0_class::ForwardCall_00a0baf0()
{
    Object___imp__LeaveCriticalSection_Thunk();
}

// @fnv 0x00a0bbe0
// src: COMMUNITY 0x00a0bbe0
const char* TileText::GetTypeName_00a0bbe0()
{
    return "TEXT";
}

// @fnv 0x00a0bdd0
// src: COMMUNITY 0x00a0bdd0
const char* __thiscall Tile3D::GetTypeName_00a0bdd0()
{
    return "3DAN";
}

struct FUN_00a0c060_shell {
    int GetField0C();
};
// @fnv 0x00a0c060
int FUN_00a0c060_shell::GetField0C()
{
    return *(int*)((char*)this + 0xc);
}

extern const char g_011c7820_arg1[];
struct FUN_00a0c080_shell {
    const char* GetArg1String();
};
// @fnv 0x00a0c080
const char* FUN_00a0c080_shell::GetArg1String()
{
    return g_011c7820_arg1;
}

void __cdecl __Dummy_00b6fef0(void*, unsigned int);

struct FUN_00a0c090_Class {
    void FUN_00a0abe0();
    void* FUN_00a0c090(unsigned int flags);
};

// Calls FUN_00a0abe0, then if bit 0 of flags is set calls __Dummy_00b6fef0 with this and 0x14, and returns this.
// @fnv 0x00a0c090
// pdb: Tile::Extra::`scalar deleting destructor' | Tile.obj | retail, vtable slot, high
void* FUN_00a0c090_Class::FUN_00a0c090(unsigned int flags)
{
    this->FUN_00a0abe0();
    if (flags & 1)
        __Dummy_00b6fef0(this, 0x14);
    return this;
}

struct FUN_00a0d260_Class {
    int m_iWordAt00;
    int m_iWordAt04;
    unsigned int Modulo(unsigned int param);
};

// @fnv 0x00a0d260
// pdb: Tile::MenuStringMap::~MenuStringMap | Tile.obj | debug, object-file run extension, low
unsigned int __thiscall FUN_00a0d260_Class::Modulo(unsigned int auiValue) {
    return auiValue % m_iWordAt04;
}

struct FUN_00a04100_shell {
    int unk[10];
    Tile* pTile;
    bool ScanTileChainAndReturnFalse();
};
// Walks the Tile chain via offset 0x28, checking GetFloat(0xfaa) against 110.0, and always returns false.
// @fnv 0x00a04100
// src: GUESS 0x00a04100 (confidence: medium)
// pdb: Tile::IsInGlowBranch | Tile.obj | debug, object-file gap fill, medium
// pdb locals: pparent
bool FUN_00a04100_shell::ScanTileChainAndReturnFalse()
{
    Tile* t = pTile;
    while (t) {
        if (t->GetFloat(0xfaa) == 110.0)
            t = *(Tile**)((char*)t + 0x28);
    }
    return false;
}

void _NiFreeAlias(void*);

struct NiTMapItem_ {
    char const* m_key;
    int m_uiFilterValue;
};

struct NiTStringTemplateMap_ {
    void* m_map;
    char pad[12];
    bool m_bCopy;
    void ReleaseStorage_00a0d4a0(NiTMapItem_* pkItem);
};

// @fnv 0x00a0d4a0
// src: GUESS 0x00a0d4a0 (confidence: medium)
void NiTStringTemplateMap_::ReleaseStorage_00a0d4a0(NiTMapItem_* pkItem)
{
    if (m_bCopy)
        _NiFreeAlias((void*)(pkItem->m_uiFilterValue));
}

struct FUN_00a011b0_cls {
    float __thiscall FUN_00a011b0(int value);
};

struct FUN_0072ccd0_cls {
    int unk00;
    int unk04;
    int unk08;
    FUN_00a011b0_cls* m_0c;
    int GetRaceCount();
    int GetUnfilteredRaceCount();
};

int __cdecl Tile_AddUserTrait(const char* name, int len);

// Returns GetRaceCount() minus the value FUN_00a011b0 computes from the static _num_filtered setting via m_0c.
// @fnv 0x0072ccd0
// src: GUESS 0x0072ccd0 (confidence: medium)
int FUN_0072ccd0_cls::GetUnfilteredRaceCount()
{
    static int numFiltered = Tile_AddUserTrait("_num_filtered", -1);
    return GetRaceCount() - (unsigned int)m_0c->FUN_00a011b0(numFiltered);
}

namespace fnv_0075b020 {
struct FUN_00a011b0_cls {
    float __thiscall FUN_00a011b0(int value);
};

struct FUN_0075b020_cls {
    int unk00;
    int unk04;
    int unk08;
    FUN_00a011b0_cls* m_0c;
    int GetRaceCount();
    int ListBox_TERMINAL_MENU_ITEM_NumUnfiltered();
};

int __cdecl Tile_AddUserTrait(const char* name, int len);

// Returns the result of GetRaceCount minus the value FUN_00a011b0 computes from the cached _num_filtered setting.
// @fnv 0x0075b020
// src: XBOX_PDB 0x0075b020
int FUN_0075b020_cls::ListBox_TERMINAL_MENU_ITEM_NumUnfiltered()
{
    static int numFiltered = Tile_AddUserTrait("_num_filtered", -1);
    return GetRaceCount() - (unsigned int)m_0c->FUN_00a011b0(numFiltered);
}
}  // namespace fnv_0075b020

namespace fnv_007a71b0 {
struct FUN_00a011b0_cls {
    float __thiscall FUN_00a011b0(int value);
};

struct FUN_007a71b0_cls {
    int unk00;
    int unk04;
    int unk08;
    FUN_00a011b0_cls* m_0c;
    int GetRaceCount();
    int GetUnfilteredRaceCount();
};

int __cdecl Tile_AddUserTrait(const char* name, int len);

// Returns the result of GetRaceCount minus the value FUN_00a011b0 computes from the cached "_num_filtered" setting.
// @fnv 0x007a71b0
// src: GUESS 0x007a71b0 (confidence: medium)
// pdb: ListBox<TESObjectREFR *>::NumUnfiltered | MapMenu.obj | retail, object-file run extension, low
int FUN_007a71b0_cls::GetUnfilteredRaceCount()
{
    static int numFiltered = Tile_AddUserTrait("_num_filtered", -1);
    return GetRaceCount() - (unsigned int)m_0c->FUN_00a011b0(numFiltered);
}
}  // namespace fnv_007a71b0

struct RecurseItem;
struct RecurseNode;

extern const double DAT_01012060;

float __cdecl Object_ProcessEntries_00a01540(RecurseItem* self);

struct RecurseItem {
    void* unk00;
    RecurseNode* m_pkChildren;
    float FUN_00a011b0(int ordinal);
};

struct RecurseNode {
    RecurseNode* m_pkNext;
    void* unk04;
    RecurseItem* m_pInventoryEntryData;
};

// @fnv 0x00a01540
// src: GUESS 0x00a01540 (confidence: low)
float __cdecl Object_ProcessEntries_00a01540(RecurseItem* self)
{
    float result2 = self->FUN_00a011b0(0xfad);
    RecurseItem* child_ = 0;
    RecurseNode* pos5 = self->m_pkChildren;
    RecurseNode* cur = pos5;
    while (cur != 0) {
        RecurseItem* const& element3 = cur->m_pInventoryEntryData;
        cur = cur->m_pkNext;
        child_ = element3;
        if (self->FUN_00a011b0(0xfa8) != DAT_01012060) {
            float childF = self->FUN_00a011b0(0xfad) + Object_ProcessEntries_00a01540(child_);
            result2 = result2 > childF ? result2 : childF;
        } else {
            float childF = Object_ProcessEntries_00a01540(child_);
            result2 = result2 > childF ? result2 : childF;
        }
    }
    return result2;
}

struct FNVSearchItem {
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int m_iKey10;
    void* m_pOwner14;
    int m_iValue18;
};

struct FNVSearchNode {
    FNVSearchItem* m_pInventoryEntryData;
    FNVSearchNode* m_pNext;
};

extern FNVSearchNode g_fnvSearchHead;

class FNVSearchOwner {
public:
    int FindValueByKey(int aiTrait);
};

// Walks the global search list and returns m_iValue18 of the first item whose m_iKey10 equals key and whose m_pOwner14 is this, else 0.
// @fnv 0x00a08070
// pdb: Tile::GetFadeType | Tile.obj | debug, call graph, high
// pdb params: aiTrait
// pdb locals: pfade
int FNVSearchOwner::FindValueByKey(int aiTrait) {
    for (FNVSearchNode* node = &g_fnvSearchHead; node != 0 && node->m_pInventoryEntryData != 0; node = node->m_pNext) {
        if (node->m_pInventoryEntryData->m_iKey10 == aiTrait && node->m_pInventoryEntryData->m_pOwner14 == (void*)this) {
            return node->m_pInventoryEntryData->m_iValue18;
        }
    }
    return 0;
}

struct TileNode; struct TileNodeList { TileNodeList* next; TileNode* parent; TileNode* child; };
struct TileNode { void* virtualTable; TileNodeList* children; float __thiscall FUN_00a011b0(int trait); };
// Recursively searches root and its child nodes for the first TileNode whose trait 0xFAA equals target, returning it or null.
// @fnv 0x00a08fb0
// pdb: Tile::SearchForTileByID | Tile.obj | debug, object-file gap fill, medium
// pdb params: apTarget, aiID
// pdb locals: xelem, pitem
TileNode* __cdecl FindTileNodeByTrait(TileNode* root, int target) {
    TileNodeList* cursor;
    {
        TileNode* found;
        {
            if (root && root->FUN_00a011b0(0xFAA) == target) return root;
            TileNodeList* head = root->children;
            cursor = head;
            while (cursor) {
                TileNode** ppLink = &cursor->child;
                cursor = cursor->next;
                found = FindTileNodeByTrait(*ppLink, target);
                if (found) return found;
            }
        }
    }
    return 0;
}

// Look up the handler list registered for a key and notify every handler in it.

// @fnv 0x00a0a220
// Notify in registration order. The PC list insertion at 00a0a130 skips
// consecutive duplicates, not all repeated references in the expression.
void __cdecl NotifyHandlersByKey(Tile::Value* source)
{
    auto& reactions = FnvTile::ReactionsBySource();
    auto found = reactions.find(source);
    if (found == reactions.end())
        return;

    std::vector<Tile::Value*> pending;
    for (auto* action : found->second) {
        if (pending.empty() || pending.back() != action->dependent)
            pending.push_back(action->dependent);
    }
    // A callback can detach itself or another listener. Never retain a map
    // iterator, a pointer to an action, or a vector reference across it.
    for (auto* target : pending) {
        auto live = reactions.find(source);
        if (live == reactions.end())
            break;
        for (auto* action : live->second) {
            if (action->dependent == target) {
                target->Evaluate(false);
                break;
            }
        }
    }
}
class InventoryMenuSetting {
public:
    const char* FUN_00403df0();
};
class GlobalObject_0040c150 : public InventoryMenuSetting {};
extern GlobalObject_0040c150 g_011d4378;
extern InventoryMenuSetting DAT_011d29b8;
extern InventoryMenuSetting DAT_011d4d50;
extern InventoryMenuSetting DAT_011d40b4;
extern InventoryMenuSetting DAT_011d2acc;
extern GlobalObject_0040c150 g_011d4918;
namespace tile_crt { int __cdecl strcpy_s(char*, unsigned int, const char*); }
void __cdecl BSstrupr(char*, int);
struct FUN_0055d520_shell { char* TESObjectREFR_GetFullName(); };
// 0x007301f0 is bound as BarterMenu::UpdateTileText by bartermenu.cpp; +0x34/+0x9c/+0xa0 are barter category fields, not base Menu fields.
struct BarterCategoryLabelView {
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
    Tile* primaryTile;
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
    FUN_0055d520_shell* selectedObject;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    int primaryCategory;
    int secondaryCategory;
    void BarterMenu_SetFilterModeTitle(Tile* apTitleTile);
};

// @fnv 0x007301f0
// src: XBOX_DEBUG_PDB 0x007301f0
// pdb: BarterMenu::SetFilterModeTitle | BarterMenu.obj | debug, call graph, high
// pdb params: apTitleTile
// pdb locals: bFIGS, emode, strtemp
void BarterCategoryLabelView::BarterMenu_SetFilterModeTitle(Tile* apTitleTile)
{
    char text[260] = {};
    int selection = apTitleTile == primaryTile ? primaryCategory : secondaryCategory;
    const char* language = g_011c3cb4.String();
    const bool isLocalized = !language || std::strcmp(language, "ENGLISH") != 0;
    switch (selection) {
    case 0:
        if (apTitleTile == primaryTile) {
            tile_crt::strcpy_s(text, 260, g_011d4378.FUN_00403df0());
            if (!isLocalized)
                BSstrupr(text, 260);
        } else {
            tile_crt::strcpy_s(text, 260, selectedObject->TESObjectREFR_GetFullName());
        }
        break;
    case 1:
        tile_crt::strcpy_s(text, 260, DAT_011d29b8.FUN_00403df0());
        if (!isLocalized)
            BSstrupr(text, 260);
        break;
    case 2:
        tile_crt::strcpy_s(text, 260, DAT_011d4d50.FUN_00403df0());
        if (!isLocalized)
            BSstrupr(text, 260);
        break;
    case 3:
        tile_crt::strcpy_s(text, 260, DAT_011d40b4.FUN_00403df0());
        if (!isLocalized)
            BSstrupr(text, 260);
        break;
    case 4:
        tile_crt::strcpy_s(text, 260, DAT_011d2acc.FUN_00403df0());
        if (!isLocalized)
            BSstrupr(text, 260);
        break;
    case 5:
        tile_crt::strcpy_s(text, 260, g_011d4918.FUN_00403df0());
        if (!isLocalized)
            BSstrupr(text, 260);
        break;
    }
    apTitleTile->Set(0xfc4, text, true);
}

// @fnv 0x009ff970
// PC order matters: the controller traits query availability separately.
void __cdecl Tile_LoadTextTable()
{
    Tile_AddToTable("&generic;", -1);
    Tile_AddToTable("&false;", 0);
    Tile_AddToTable("&true;", 1);
    Tile_AddToTable("&left;", 1);
    Tile_AddToTable("&center;", 2);
    Tile_AddToTable("&right;", 4);
    Tile_AddToTable("&up;", 5);
    Tile_AddToTable("&down;", 6);
    Tile_AddToTable("&scale;", -1);
    Tile_AddToTable("&click_past;", 101);
    Tile_AddToTable("&no_click_past;", 102);
    Tile_AddToTable("&does_not_stack;", 6008);
    Tile_AddToTable("&mixed_menu;", 103);
    Tile_AddToTable("&xenon;", FnvInput::ControllerAvailable());
    Tile_AddToTable("&console;", 0);
    Tile_AddToTable("&xbox;", FnvInput::ControllerAvailable());
    Tile_AddToTable("&highdef;", 1);
    Tile_AddToTable("&widescreen;", Interface::IsWideScreen());
    Tile_AddToTable("&glow_branch;", 110);
    Tile_AddToTable("&noglow_branch;", 111);
    Tile_AddToTable("&pipboymenu;", 112);
    Tile_AddToTable("&uselocalcolor;", -1);
    Tile_AddToTable("&nosystemcolor;", 0);
    Tile_AddToTable("&nosound;", -1);
    Tile_AddToTable("&default_accept;", 9);
    Tile_AddToTable("&xbuttona;", 9);
    Tile_AddToTable("&xbuttonb;", 10);
    Tile_AddToTable("&xbuttonx;", 11);
    Tile_AddToTable("&xbuttony;", 12);
    Tile_AddToTable("&xbuttonlt;", 13);
    Tile_AddToTable("&xbuttonrt;", 14);
    Tile_AddToTable("&xbuttonlb;", 15);
    Tile_AddToTable("&xbuttonrb;", 16);
    Tile_AddToTable("&xbuttonls;", 17);
    Tile_AddToTable("&xbuttonrs;", 18);
    Tile_AddToTable("&xbuttonl;", 17);
    Tile_AddToTable("&xbuttonr;", 18);
    Tile_AddToTable("image", 902);
    Tile_AddToTable("menu", 905);
    Tile_AddToTable("3d", 904);
    Tile_AddToTable("nif", 904);
    Tile_AddToTable("rect", 901);
    Tile_AddToTable("hotrect", 906);
    Tile_AddToTable("template", 999);
    Tile_AddToTable("text", 903);
    Tile_AddToTable("window", 907);
    Tile_AddToTable("radial", 908);
    Tile_AddToTable("&AudioMenu;", 1017);
    Tile_AddToTable("&BookMenu;", 1026);
    Tile_AddToTable("&CharGenMenu;", 1048);
    Tile_AddToTable("&ContainerMenu;", 1008);
    Tile_AddToTable("&DialogMenu;", 1009);
    Tile_AddToTable("&GameplayMenu;", 1020);
    Tile_AddToTable("&HUDMainMenu;", 1004);
    Tile_AddToTable("&InventoryMenu;", 1002);
    Tile_AddToTable("&LoadingMenu;", 1007);
    Tile_AddToTable("&LockPickMenu;", 1014);
    Tile_AddToTable("&MapMenu;", 1023);
    Tile_AddToTable("&MessageMenu;", 1001);
    Tile_AddToTable("&TutorialMenu;", 1059);
    Tile_AddToTable("&TextEditMenu;", 1051);
    Tile_AddToTable("&StartMenu;", 1013);
    Tile_AddToTable("&QuantityMenu;", 1016);
    Tile_AddToTable("&RaceSexMenu;", 1036);
    Tile_AddToTable("&SleepWaitMenu;", 1012);
    Tile_AddToTable("&StatsMenu;", 1003);
    Tile_AddToTable("&VideoMenu;", 1018);
    Tile_AddToTable("&LevelUpMenu;", 1027);
    Tile_AddToTable("&RepairMenu;", 1035);
    Tile_AddToTable("&ItemModMenu;", 1061);
    Tile_AddToTable("&RepairServicesMenu;", 1058);
    Tile_AddToTable("&CreditsMenu;", 1047);
    Tile_AddToTable("&BarterMenu;", 1053);
    Tile_AddToTable("&SurgeryMenu;", 1054);
    Tile_AddToTable("&HackingMenu;", 1055);
    Tile_AddToTable("&ComputersMenu;", 1057);
    Tile_AddToTable("&VATSMenu;", 1056);
    Tile_AddToTable("&SPECIALBookMenu;", 1060);
    Tile_AddToTable("&CompanionWheelMenu;", 1075);
    Tile_AddToTable("&LoveTesterMenu;", 1074);
    Tile_AddToTable("&TraitSelectMenu;", 1076);
    Tile_AddToTable("&SlotMachineMenu;", 1080);
    Tile_AddToTable("&BlackJackMenu;", 1081);
    Tile_AddToTable("&RouletteMenu;", 1082);
    Tile_AddToTable("&RecipeMenu;", 1077);
    Tile_AddToTable("&CaravanMenu;", 1083);
    Tile_AddToTable("&TraitMenu;", 1084);
    Tile_AddToTable("abs", 2010);
    Tile_AddToTable("add", 2001);
    Tile_AddToTable("and", 2018);
    Tile_AddToTable("ceil", 2009);
    Tile_AddToTable("copy", 2000);
    Tile_AddToTable("div", 2004);
    Tile_AddToTable("eq", 2014);
    Tile_AddToTable("floor", 2008);
    Tile_AddToTable("gt", 2012);
    Tile_AddToTable("gte", 2013);
    Tile_AddToTable("lt", 2016);
    Tile_AddToTable("lte", 2017);
    Tile_AddToTable("max", 2006);
    Tile_AddToTable("min", 2005);
    Tile_AddToTable("mod", 2007);
    Tile_AddToTable("mul", 2003);
    Tile_AddToTable("mult", 2003);
    Tile_AddToTable("neq", 2015);
    Tile_AddToTable("not", 2020);
    Tile_AddToTable("onlyif", 2021);
    Tile_AddToTable("onlyifnot", 2022);
    Tile_AddToTable("or", 2019);
    Tile_AddToTable("ref", 2023);
    Tile_AddToTable("round", 2011);
    Tile_AddToTable("sub", 2002);
    Tile_AddToTable("name", 3002);
    Tile_AddToTable("src", 3003);
    Tile_AddToTable("trait", 3004);
    Tile_AddToTable("value", 3001);
    Tile_AddToTable("alpha", 4009);
    Tile_AddToTable("animation", 4050);
    Tile_AddToTable("blue", 4020);
    Tile_AddToTable("brightness", 4085);
    Tile_AddToTable("child_count", 4022);
    Tile_AddToTable("childcount", 4022);
    Tile_AddToTable("class", 4004);
    Tile_AddToTable("clicked", 4039);
    Tile_AddToTable("clicksound", 4043);
    Tile_AddToTable("mouseoversound", 4072);
    Tile_AddToTable("disablefade", 4011);
    Tile_AddToTable("cropoffsetx", 4032);
    Tile_AddToTable("cropoffsety", 4031);
    Tile_AddToTable("cropx", 4032);
    Tile_AddToTable("cropy", 4031);
    Tile_AddToTable("clips", 4014);
    Tile_AddToTable("clipwindow", 4006);
    Tile_AddToTable("depth", 4013);
    Tile_AddToTable("draggable", 4073);
    Tile_AddToTable("dragdeltax", 4078);
    Tile_AddToTable("dragdeltay", 4079);
    Tile_AddToTable("dragstartx", 4074);
    Tile_AddToTable("dragstarty", 4075);
    Tile_AddToTable("dragoffsetx", 4076);
    Tile_AddToTable("dragoffsety", 4077);
    Tile_AddToTable("dragx", 4080);
    Tile_AddToTable("dragy", 4081);
    Tile_AddToTable("explorefade", 4034);
    Tile_AddToTable("fileheight", 4046);
    Tile_AddToTable("filename", 4044);
    Tile_AddToTable("filewidth", 4045);
    Tile_AddToTable("font", 4025);
    Tile_AddToTable("green", 4019);
    Tile_AddToTable("height", 4016);
    Tile_AddToTable("id", 4010);
    Tile_AddToTable("ishtml", 4030);
    Tile_AddToTable("justify", 4023);
    Tile_AddToTable("linecount", 4052);
    Tile_AddToTable("linegap", 4087);
    Tile_AddToTable("listindex", 4012);
    Tile_AddToTable("locus", 4008);
    Tile_AddToTable("menufade", 4033);
    Tile_AddToTable("mouseover", 4035);
    Tile_AddToTable("pagecount", 4053);
    Tile_AddToTable("pagenum", 4029);
    Tile_AddToTable("red", 4018);
    Tile_AddToTable("repeatvertical", 4047);
    Tile_AddToTable("repeathorizontal", 4048);
    Tile_AddToTable("rotateangle", 4090);
    Tile_AddToTable("rotateaxisx", 4091);
    Tile_AddToTable("rotateaxisy", 4092);
    Tile_AddToTable("shiftclicked", 4037);
    Tile_AddToTable("stackingtype", 4007);
    Tile_AddToTable("string", 4036);
    Tile_AddToTable("systemcolor", 4084);
    Tile_AddToTable("target", 4015);
    Tile_AddToTable("texatlas", 4089);
    Tile_AddToTable("tile", 4021);
    Tile_AddToTable("user0", 4100);
    Tile_AddToTable("user1", 4101);
    Tile_AddToTable("user2", 4102);
    Tile_AddToTable("user3", 4103);
    Tile_AddToTable("user4", 4104);
    Tile_AddToTable("user5", 4105);
    Tile_AddToTable("user6", 4106);
    Tile_AddToTable("user7", 4107);
    Tile_AddToTable("user8", 4108);
    Tile_AddToTable("user9", 4109);
    Tile_AddToTable("user10", 4110);
    Tile_AddToTable("user11", 4111);
    Tile_AddToTable("user12", 4112);
    Tile_AddToTable("user13", 4113);
    Tile_AddToTable("user14", 4114);
    Tile_AddToTable("user15", 4115);
    Tile_AddToTable("user16", 4116);
    Tile_AddToTable("visible", 4003);
    Tile_AddToTable("wheelable", 4082);
    Tile_AddToTable("wheelmoved", 4083);
    Tile_AddToTable("width", 4017);
    Tile_AddToTable("wraplimit", 4027);
    Tile_AddToTable("wraplines", 4028);
    Tile_AddToTable("wrapwidth", 4026);
    Tile_AddToTable("xbuttona", 4061);
    Tile_AddToTable("xbuttonb", 4062);
    Tile_AddToTable("xbuttonx", 4063);
    Tile_AddToTable("xbuttony", 4064);
    Tile_AddToTable("xbuttonlt", 4065);
    Tile_AddToTable("xbuttonrt", 4066);
    Tile_AddToTable("xbuttonlb", 4067);
    Tile_AddToTable("xbuttonrb", 4068);
    Tile_AddToTable("xbuttonstart", 4071);
    Tile_AddToTable("xdefault", 4054);
    Tile_AddToTable("xup", 4055);
    Tile_AddToTable("xdown", 4056);
    Tile_AddToTable("xleft", 4057);
    Tile_AddToTable("xright", 4058);
    Tile_AddToTable("x", 4001);
    Tile_AddToTable("y", 4002);
    Tile_AddToTable("zoom", 4024);
    Tile_AddToTable("resolutionconverter", 4088);
    Tile_AddToTable("child", 5005);
    Tile_AddToTable("me", 5002);
    Tile_AddToTable("io", 5008);
    Tile_AddToTable("parent", 5001);
    Tile_AddToTable("screen", 5006);
    Tile_AddToTable("sibling", 5004);
    Tile_AddToTable("grandparent", 5009);
    Tile_AddToTable("globals", 5007);
}

// @fnv 0x00a037e0
// src: XBOX_PDB 0x00a037e0
Tile* Tile::FinalPostParse(int trait, float value, const char*)
{
    switch (trait) {
    case 0xfad: {
        float thickness = value;
        for (Tile* p = this; p->pParent && p->pParent->pParent; p = p->pParent) {
            if (p->GetFloat(0xfa8) != 0.0f)
                thickness += p->GetFloat(0xfad);
        }
        Menu* menu = GetMenu();
        if (menu && GetMenuTile() != this && thickness > menu->iMenuThickness)
            menu->iMenuThickness = static_cast<int>(thickness);
        [[fallthrough]];
    }
    case 0xfa1: case 0xfa2:
        if (GetFloat(0xfa6) != 0.0f)
            Tile_SetChangeFlag(0x80);
        Tile_SetChangeFlag(1);
        return this;
    case 0xfba: case 0xfbb: case 0xfbc: case 0xff7:
    case 0xfbd: case 0xfbe: case 0xfb9: case 0xfb7:
        if (GetType() != eText)
            return nullptr;
        Tile_SetChangeFlag(2);
        return this;
    case 0xfb1: case 0xfb0: case 0xfc0: case 0xfbf:
        if (GetType() != eImage)
            return nullptr;
        if (GetFloat(0xfa6) != 0.0f)
            Tile_SetChangeFlag(0x80);
        Tile_SetChangeFlag(0x10);
        return this;
    case 0xfa6:
        if (GetType() != eImage && GetType() != eRect)
            return nullptr;
        Tile_SetChangeFlag(0x80);
        return this;
    case 0xfae:
        if (GetType() != eImage && GetType() != eText)
            return nullptr;
        Tile_SetChangeFlag(0x100);
        for (auto* child = xChildren.m_pkHead; child; ) {
            Tile* tile = child->tile;
            child = child->next;
            tile->Set(0xfae, GetFloat(0xfae), true);
        }
        return this;
    case 0xfa3:
        Tile_SetChangeFlag(4);
        return this;
    case 0xfa9: case 0xfb2: case 0xfb3: case 0xfb4: case 0xff4: case 0xff5:
        if (GetType() == eImage || GetType() == eText)
            Tile_SetChangeFlag(8);
        return this;
    case 0xfcc:
        if (GetType() == eImage && GetString(0xfcc))
            Tile_SetChangeFlag(0x20);
        else if (GetType() == e3D && GetString(0xfcc))
            Tile_SetChangeFlag(0x40);
        else
            return nullptr;
        return this;
    case 0xfa8:
        Tile_SetChangeFlag(0x200);
        return this;
    case 0xfaa:
        if (Menu* menu = GetMenu())
            menu->AssignTileByID(static_cast<int>(value), this);
        return this;
    case 0xffa: case 0xffb: case 0xffc:
        Tile_SetChangeFlag(1);
        return this;
    default:
        return nullptr;
    }
}
// @fnv 0x00a0a300
void Tile::Value::SetString(const char* text, bool clearActions)
{
    const bool changed = pString && text ? strcmp(pString, text) != 0 : pString != text;
    // The source may belong to this same trait. Copy before releasing it.
    char* copy = nullptr;
    if (text) {
        const size_t bytes = strlen(text) + 1;
        copy = static_cast<char*>(g_memoryManager.Allocate(bytes));
        strcpy_s(copy, bytes, text);
    }
    if (pString)
        g_memoryManager.Deallocate(pString);
    pString = copy;
    fValue = 0.0f;
    if (clearActions)
        ClearActions();
    Evaluate(changed);
}
extern "C" int __cdecl tolower(int c);

struct FUN_00a0d1b0_cls {
    int unk00;
    unsigned int m_04;

    unsigned int HashKey(const char* key);
};

// Computes a rolling hash of the lowercased characters of key and returns it modulo m_04.
// @fnv 0x00a0d1b0
// pdb: Tile::MenuStringMap::KeyToHashIndex | Tile.obj | debug, vtable slot, medium
// pdb params: apKey
// pdb locals: iretVal
unsigned int FUN_00a0d1b0_cls::HashKey(const char* key) {
    unsigned int hash = 0;
    while (*key) {
        char c;
        hash = (hash << 5) + hash + (c = tolower(*key++));
    }
    return hash % m_04;
}

#include "fnv_asm_helpers.h"   // project x87 helpers (fnv_SinCos, fnv_FloatToInt), kept last so earlier code is unchanged

int __cdecl GetTrait(const char*, int);
extern int DAT_011d8e64;
extern int DAT_011d8e68;
struct ListOwner { int Mode(); };
struct FUN_00726920_StandIn { char pad0[0xc]; Tile* pTile; int GetUnfilteredItemCount(); };
// @fnv 0x00726920
// src: GUESS 0x00726920 (confidence: medium)
// pdb: ListBox<StartMenu::Option *>::SetSelection | StartMenu.obj | retail, object-file run extension, low
// pdb note: debug build links it to ListBox<StartMenu::Option *>::GetAt
// pdb params: apSelectItem, aeMode
// pdb locals: bselected
int FUN_00726920_StandIn::GetUnfilteredItemCount()
{
    static int numFiltered = GetTrait("_num_filtered", -1);
    return ((ListOwner*)this)->Mode() - (unsigned int)pTile->GetFloat(numFiltered);
}

class StrMapW {
public:
    void* vtbl;
    unsigned int m_uiHashSize;
    unsigned int HashStringToBucket(const char* pKey);
};
// Computes a hash of the pKey string and returns it modulo m_uiHashSize.
// @fnv 0x00a0d440
// src: GUESS 0x00a0d440 (confidence: medium)
unsigned int StrMapW::HashStringToBucket(const char* pKey)
{
    unsigned int uiHash = 0;
    while (*pKey)
    {
        char c = *pKey;
        uiHash = uiHash + (c + (uiHash << 5));
        pKey++;
    }
    return uiHash % m_uiHashSize;
}

int __cdecl Tile_AddUserTrait(const char*, int);
int __fastcall GetRaceCount(char*);
extern const char DAT_0106f8d0[];

struct FilteredList {
    int unk00;
    int unk04;
    int unk08;
    Tile* tile;
    unsigned int GetUnfilteredRaceCount();
};

// Returns the total race count minus the value stored in the tile's float field at the index resolved from the static string constant.
// @fnv 0x00726870
// src: GUESS 0x00726870 (confidence: medium)
unsigned int FilteredList::GetUnfilteredRaceCount()
{
    static int s_iNumFiltered = Tile_AddUserTrait(DAT_0106f8d0, -1);
    return GetRaceCount((char*)this) - (unsigned int)tile->GetFloat(s_iNumFiltered);
}

int __cdecl Tile_AddUserTrait(const char* name, int index);
namespace filt72c {
struct F2Tile {
    float FUN_00a011b0(int trait);
};
struct F2Menu {
    int unk00;
    int unk04;
    int unk08;
    F2Tile* pList;
    int GetRaceCount();
    int GetUnfilteredRaceCount();
};
}
using namespace filt72c;

// Returns the number of races that are not filtered out by the _num_filtered trait.
// @fnv 0x0072cd80
// src: GUESS 0x0072cd80 (confidence: medium)
int F2Menu::GetUnfilteredRaceCount()
{
    static int s_iNumFiltered = Tile_AddUserTrait("_num_filtered", -1);
    return GetRaceCount() - (unsigned int)pList->FUN_00a011b0(s_iNumFiltered);
}

extern const char DAT_0106f8d0[];
int __cdecl Tile_AddUserTrait(const char*, int);
struct TraitSource {
    float FUN_00a011b0(int);
};
struct ItemCounter {
    int unk00;
    int unk04;
    int unk08;
    TraitSource* tile;
    int GetRaceCount();
    unsigned int ListBox_TESChallenge_NumUnfiltered();
};
// Returns the race count minus the trait value from the tile's TraitSource for the static trait id.
// @fnv 0x007a8030
// src: XBOX_PDB 0x007a8030
// pdb: ListBox<TESChallenge *>::NumUnfiltered | MapMenu.obj | debug, call graph (shared callers), high
unsigned int ItemCounter::ListBox_TESChallenge_NumUnfiltered() {
    static int trait = Tile_AddUserTrait(DAT_0106f8d0, -1);
    return GetRaceCount() - (unsigned int)tile->FUN_00a011b0(trait);
}

int __cdecl Tile_AddUserTrait(const char* name, int index);
namespace filt7a8 {
struct F7Tile {
    float FUN_00a011b0(int trait);
};
struct F7Menu {
    int unk00;
    int unk04;
    int unk08;
    F7Tile* pList;
    int GetRaceCount();
    int GetUnfilteredRaceCount_007a86e0();
};
}
using namespace filt7a8;

// Returns the total race count minus the number of races filtered out by the _num_filtered trait.
// @fnv 0x007a86e0
// src: GUESS 0x007a86e0 (confidence: medium)
// pdb: BSSimpleList<ListBoxItem<TESChallenge *> *>::ItemsInList | MapMenu.obj | debug, object-file run extension, low
// pdb locals: uiItems, plist
int F7Menu::GetUnfilteredRaceCount_007a86e0()
{
    static int s_iNumFiltered = Tile_AddUserTrait("_num_filtered", -1);
    return GetRaceCount() - (unsigned int)pList->FUN_00a011b0(s_iNumFiltered);
}

extern double g_dZero;
Tile* FUN_00706cd0();

struct S00a014b0_Tile : Tile {
    float SumLinkedTileTraitFAD();
};

// Adds this tile's 0xfad value, then linked tiles' values when 0xfa8 is nonzero or the next pointer matches FUN_00706cd0().
// @fnv 0x00a014b0
// src: GUESS 0x00a014b0 (confidence: medium)
// pdb: Tile::GetRealDepth | Tile.obj | debug, object-file run extension, low
// pdb locals: fdepth, ptile
float S00a014b0_Tile::SumLinkedTileTraitFAD()
{
    Tile* pChild;
    float fTotal = GetFloat(0xfad);
    pChild = *(Tile**)((char*)this + 0x28);
    while (pChild) {
        Tile* pNext2;
        if (pChild->GetFloat(0xfa8) != g_dZero || (pNext2 = *(Tile**)((char*)pChild + 0x28), pNext2 == FUN_00706cd0()))
            fTotal += pChild->GetFloat(0xfad);
        pChild = *(Tile**)((char*)pChild + 0x28);
    }
    return fTotal;
}

namespace sa040a0 {

struct Child {
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    Child* m_pkNext;
    int unk01c;
    int unk020;
    int unk024;
    int unk028;
    int unk02c;
    unsigned int m_uiValue1;
};

struct Owner {
    int unk000;
    int unk004;
    int unk008;
    int unk00c;
    int unk010;
    int unk014;
    int unk018;
    int unk01c;
    int unk020;
    int unk024;
    int unk028;
    Child* m_pkFirst;

    bool IsAllChildrenFlag0();
};

// Walks the m_pkFirst linked list of Child nodes and returns true if no node has bit 0 of m_uiValue1 set.
// @fnv 0x00a040a0
// pdb: Tile::IsVisible | Tile.obj | debug, call graph, medium
// pdb locals: pmodel, bculled
bool Owner::IsAllChildrenFlag0()
{
    Child* pkChild = m_pkFirst;
    bool bFound = false;
    while (!bFound && pkChild)
    {
        bFound |= (unsigned char)((pkChild->m_uiValue1 & 1) ? 1 : 0);
        pkChild = pkChild->m_pkNext;
    }
    return bFound == 0;
}

}

extern int renderUpdateCount;
extern int DAT_011f3320;

// @fnv 0x00a04510
// src: COMMUNITY 0x00a04510
// pdb: Tile::PromoteHibernators | Tile.obj | retail, upstream name already matches, high
// pdb locals: xelem, ihow_many, ptile
void Tile_PromoteHibernators()
{
    int iCount;
    {
    void* xelem;
    {
    Tile* ptile;
    {
    int iTemp;
    {
    int aiPad[16];
    {
    int iPad2;
    {
    unsigned int uiFlags1;
    {
    unsigned int uiFlags2;
    iTemp = DAT_011f3320;
    iCount = renderUpdateCount + iTemp;
    if (iCount > 10)
        return;
    iCount = 11 - iCount;
    xelem = *(void**)&DAT_011f3324;
    while (xelem && iCount)
    {
        ptile = *(Tile**)((char*)xelem + 8);
        if (ptile)
        {
            if (0)
            {
                *(unsigned int*)((char*)ptile + 0x30) |= 0x800;
                uiFlags1 = *(unsigned int*)((char*)ptile + 0x30);
            }
            else
            {
                *(unsigned int*)((char*)ptile + 0x30) &= ~0x800;
                uiFlags1 = *(unsigned int*)((char*)ptile + 0x30);
            }
            if (1)
            {
                *(unsigned int*)((char*)ptile + 0x30) |= 0x1000;
                uiFlags2 = *(unsigned int*)((char*)ptile + 0x30);
            }
            else
            {
                *(unsigned int*)((char*)ptile + 0x30) &= ~0x1000;
                uiFlags2 = *(unsigned int*)((char*)ptile + 0x30);
            }
            Tile_AddDirtyTile(ptile);
        }
        DAT_011f3324.RemovePos(xelem);
        iCount = iCount - 1;
    }

    }

    }

    }

    }

    }

    }

    }
}
