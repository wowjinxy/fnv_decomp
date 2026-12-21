#include "../../../../include/FnvFloatConstants.h"
// Distinct original implementations share reconstructed identifiers.
// Keep each matched body under its own address-qualified name.
#define GetReputationName GetReputationName_fnv_00616710

#include "../../../../include/SettingT.h"
#include "../../../../include/BSSimpleArray.h"
// fallout/interface/menus/mapmenu.cpp: MapMenu, Interface, InsertBox, TileImage and more (116 functions)

#include <stddef.h>
#include "../../../../include/BSSoundHandle.h"
#include "../../../../include/BSStringT.h"
#include "../../../../include/InterfaceManager.h"
#include "../../../../include/TileShaderProperty.h"
void* __cdecl operator new(size_t);
void __cdecl operator delete(void*);
class NiNode;
class TileMenu;
class TESObjectREFR;
class TESForm;
class RegionObjectEntry;
class TESTopic;
class DialogueResponse;
class BSRenderedMenu;
class TESBoundObject;
#include "../../../../include/BSSimpleList.h"

#include "../../../../include/BGSNote.h"
#include "../../../../include/Character.h"
#include "../../../../include/DialogueItem.h"
#include "../../../../include/FOPipboyManager.h"
#include "../../../../include/FORenderedMenu.h"
#include "../../../../include/FalloutRadio.h"
#include "../../../../include/OSGlobals.h"
#include "../../../../include/SettingT_GameSettingCollection_.h"
#include "../../../../include/PlayerCharacter.h"
#include "../../../../include/TESQuest.h"
#include "../../../../include/TESObjectCELL.h"
#include "../../../../include/TESTopicInfo.h"
#include "../../../../include/TESWorldSpace.h"
#include "../../../../include/TileImage.h"
#include "../../../../include/BGSQuestObjective.h"
#include "../../../../include/BSAudio.h"
#include "../../../../include/FontManager.h"
#include "../../../../include/Menu.h"
#include "../../../../include/MobileObject.h"
#include "../../../../include/NiPoint2.h"
#include "../../../../include/NiPoint3.h"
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
#include "../../../../include/TESChallenge.h"
#include "../../../../include/TESDescription.h"
#include "../../../../include/TESFullName.h"
#include "../../../../include/TESReputation.h"
#include "../../../../include/Tile.h"
#include "../../../../include/VATSMenu.h"
#include "../../../../include/MapMenu.h"
// HighlightList_mapmenu: local type (was include/HighlightList.h, which had no evidence of one real class); its methods are 0x007244e0 ListBox<enum ActorValue::Index>::UpdateHighlightBoxPos, 0x00725080 ListBox<enum MiscStatManager::MiscStatID>::UpdateHighlightBoxPos, 0x0075abd0 ListBox<TERMINAL_MENU_ITEM *>::UpdateHighlightBoxPos, 0x007a5e70 ListBox<ItemChange *>::ScrollToHighlight
class Tile;

class HighlightList_mapmenu
{
public:
    int unk00;
    int unk04;
    int unk08;
    Tile* container;
    Tile* selected;

    void ListBox_enum_ActorValue_Index_UpdateHighlightBoxPos();
    void ListBox_enum_MiscStatManager_MiscStatID_UpdateHighlightBoxPos();
    void ListBox_ItemChange_ScrollToHighlight();
    void UpdateHighlightTraits_007a73e0();
    __declspec(dllexport) void UpdateHighlight();
    void UpdateState_0072c2b0();
};
// HighlightTile_mapmenu: local type (was include/HighlightTile.h, which had no evidence of one real class); its methods are 0x00700320 Tile::Set, 0x0071aa60 Tile::SetSpeechChallengeFailure, 0x0071aa80 Tile::ShouldPaintRed, 0x00a00f30 Tile::GetValue
// HighlightValue_mapmenu: local type (was include/HighlightValue.h, which had no evidence of one real class); its methods are 0x00a09130 Tile::Value::AddRefValueAction, 0x00a09410 Tile::Value::SetFloat
#include "../../../../include/Tile.h"

class HighlightValue_mapmenu
{
public:
    void Tile_Value_AddRefValueAction(int aiActionType, Tile* apSourceTile, int aeSourceTrait);
    void Tile_Value_AddRefValueAction(int trait, void* source, int sourceTrait);
    void Tile_Value_SetFloat(int value);
};

class HighlightTile_mapmenu
{
public:
    HighlightTile_mapmenu* Tile_GetChildByName(const char* name);
    void SetSpeechChallengeFailure_0071aa60(bool value);
    void Tile_SetChangeFlag(int flags);
    bool GetSpeechChallengeFailure();
    float FUN_00a011b0(int trait);
    void Tile_Set(int trait, float value, bool propagate);
    void SetTraitAndReset(int trait, float value);
    HighlightValue_mapmenu* Tile_GetValue(int property);
    bool FUN_0071aa80();
    HighlightTile_mapmenu* GetValue(int trait);
    void Link(int trait, HighlightTile_mapmenu* tile, int sourceTrait);
    void Update(int trait);
    HighlightTile_mapmenu* Child(const char* name);
    void SetQuestCompleted(bool value);
    void Refresh(int flags);
    void SetInt(int trait, int value);
};
#include "../../../../include/PathingPath.h"

void __fastcall DeactivateMapDialogAudio(BSAudio*);

class MapPoint3
{
  public:
    float x, y, z;
    MapPoint3();
    MapPoint3(float, float, float);
    MapPoint3 operator*(float) const;
    static const MapPoint3 ZERO;
};

class INISettingCollection;
union MapINISettingValue
{
    bool b;
    float f;
    const char* s;
};
using ::SettingT;
class TimeGlobal
{
  public:
    unsigned int GetTimeStamp();
};
class InputManager
{
  public:
    int Controls_GetMouseButton(int, int);
    int Controls_GetUserAction(int, int);
};
class MapInterface
{
  public:
    enum enumMenus
    {
        Map = 0x3ff
    };
    static bool GetSelectedTargetIndex(enumMenus);
    static FOPipboyManager* GetPipboyManagerInstance();
    FOPipboyManager* GetPipboyManager();
    static void PlayUISound(int);
    static void __cdecl Interface_InitializeTabline(Tile*, int, const char*, ...);
    static bool __cdecl ShowButtonDialog(const char*, const char*, const char*, void (*)(), int, int, float, float,
                                         ...);
    static bool ShowMessage(const char*, int, const char*, const char*, float, bool);
};
int GetTileValueID(const char*, int);
int Warning(const char*, ...);
class NiTexture;
class NiProperty;
unsigned int NiShadeProperty_GetType();
#include "../../../../include/NiNode.h"

// The approved NiNode header does not declare the original child-count accessor.
unsigned int __fastcall GetMapNodeChildCount(NiNode*);
// pdb: class MapMarkerData, size 0x14 (here 0x1), 5 members
class MapMarkerData
{
  public:
    const char* GetMapLabel();
    bool IsTravelLocation();
};
#include "../../../../include/ENUM_FORM_ID.h"

class RegionObjectEntry
{
  public:
    PathingPath* GetTeleportPath();
    TESObjectREFR* GetReference(bool);
};
// pdb: class DialogueResponse, size 0x2c (here 0x1), 9 members
class DialogueResponse
{
  public:
    BSStringT<char>* GetVoiceFilePath();
    BSStringT<char>& GetDialogueText();
};
// pdb: class Conversation, size 0xc, 2 members
class Conversation
{
  public:
    char lDialogueItems[12]; // src: XBOX_RETAIL_PDB +0x0 (old: data)
    ~Conversation();
    Conversation(Character*, PlayerCharacter*, TESTopic*);
    bool FirstItem();
    DialogueItem* GetCurrentItem();
    void* Destroy(bool);
};

template <> void ListBox<TESQuest*>::ClearSelection(bool);

extern const double DAT_01074f68, DAT_010301a8;
void MapMenu_RenderLocalMapGrid(bool);
// pdb: class Calendar, size 0x1c (here 0x1), 7 members
class Calendar
{
  public:
    float GetGameTime();
    BSStringT<char> GetCurrentMonthName();
};
struct SystemLocaleState
{
    char fields[12];
    const char* String();
};
extern SystemLocaleState gSystemLocaleState;
extern Calendar g_calendar;
int BSstrcmp(const char*, const char*);
extern SettingT_GameSettingCollection_ DAT_011d1da8, DAT_011d3f64, DAT_011d45f4, DAT_011d3414, DAT_011d2f10,
    DAT_011d3180, DAT_011d4cfc, DAT_011d27a8, DAT_011d3798, DAT_011d3210, DAT_011d21e4;
extern int DAT_011da354, DAT_011da358, DAT_011da350, DAT_011da34c, DAT_011da35c;
extern MapMenu* DAT_011da368;
extern PlayerCharacter* g_thePlayer;
extern TimeGlobal g_timeGlobal;
extern OSGlobals* g_osGlobals;
extern bool DAT_011da36c, DAT_011da36d, DAT_011da36f, DAT_011da408;
extern signed char DAT_011da36e;
extern unsigned int DAT_011da40c;
extern int DAT_011da344, DAT_011da348, DAT_011da360;
extern SettingT<INISettingCollection> DAT_011da3b8;
extern SettingT_GameSettingCollection_ DAT_011d47bc, DAT_011d4438, DAT_011d4960, DAT_011d33a8, DAT_011d4f54,
    DAT_011d3a2c, DAT_011d34f8, DAT_011d3684, DAT_011d4a38, DAT_011d48e8, DAT_011db458, DAT_011db37c;
extern SettingT_GameSettingCollection_* DAT_011a03e4[3];
extern SettingT_GameSettingCollection_ DAT_011d38ac, DAT_011d204c, DAT_011d5020, DAT_011d28a4, DAT_011d4aec;
int MapMenu_GetClassStatic();
InterfaceManager* InterfaceManager_GetSingleton();
bool InterfaceManager_Has360Controller();
bool FalloutRadio_IsPipboyRadioEnabled();
bool Interface_Has360Controller();
void MapMenu_SetPlayerMarkerCallback();
void OnPCFastTravel();
void SetMapMenuTraitUnselected(Tile*, TESObjectREFR*);
bool MapMenu_ShouldHideNote(BGSNote*);
bool MapMenu_ChallengeFilterFunc(TESChallenge*);
extern "C" int sprintf_s(char*, size_t, const char*, ...);
extern "C" int _stricmp(const char*, const char*);

#include "../../../../include/NiPoint3.h"
#include "../../../../include/SL.h"

// @fnv 0x007a1930
template <> void ListBox<TESQuest*>::ClearSelection(bool notify)
{
    SetSelectedTile(0, notify);
}

// @fnv 0x00a20610
// src: XBOX_DEBUG_PDB 0x00a20610
// pdb: TileImage::SetSourceTexture | TileImage.obj | debug, call graph, high
// pdb params: apTexture
void TileImage::SetSourceTexture(NiAVObject* apTexture)
{
    int unused1, unused2;
    Set(0xfcc, "", true);
    reinterpret_cast<NiPointer<NiAVObject>&>(spTexture) = apTexture;
    SetImageFlags(0x30);
}

// @fnv 0x0079f640
// pdb: MapMenu::SetPlayerMarker | MapMenu.obj | debug, object-file run extension, low
void MapMenu::SetMapPositionToPlayer()
{
    if (DAT_011da368 && g_thePlayer->QPlayerMapMarker())
    {
        TESObjectREFR* ref = g_thePlayer->QPlayerMapMarker();
        DAT_011da368->PlayerMarkerPos = *static_cast<const TESObjectREFR*>(ref)->GetPos();
        DAT_011da368->PlayerMarkerSpace = g_thePlayer->QPlayerMapMarker()->GetParentWorldSpace();
        if (!DAT_011da368->PlayerMarkerSpace)
            DAT_011da368->PlayerMarkerSpace = g_thePlayer->QPlayerMapMarker()->GetParentCell();
    }
}

// @fnv 0x00798bf0
// src: XBOX_RETAIL_PDB 0x00798bf0
// pdb: MapMenu::ClearAudioLogSubtites | MapMenu.obj | retail, object-file run extension, high
void MapMenu::ClearAudioLogSubtites()
{
    if (DAT_011da368)
    {
        if (DAT_011da368->m_pkActiveSoundList && reinterpret_cast<BSSoundHandle&>(DAT_011da368->m_pkActiveSoundList->GetItem()).IsPlaying())
            reinterpret_cast<BSSoundHandle&>(DAT_011da368->m_pkActiveSoundList->GetItem()).Stop();
        DAT_011da368->m_kSoundList.RemoveAll();
        DAT_011da368->SubtitlesToShow.Clear(true);
        DAT_011da368->m_pkActiveSoundList = 0;
        DAT_011da368->fSoundDurationMillis = 0.0f;
        DAT_011da368->iSoundPlayStartTime = 0;
        DAT_011da368->bSoundsLoading = false;
    }
}

// @fnv 0x007a1670
// pdb: ListBox<TESQuest *>::ListBox<TESQuest *> | MapMenu.obj | retail, object-file run extension, low
// pdb note: debug build links it to MapMenu::ClearWorldMapTexture
void MapMenu::OpenMap()
{
    if (MapInterface::GetSelectedTargetIndex(MapInterface::Map) && DAT_011da368->iCurrentPage == 33)
        return;
    if (DAT_011da368)
    {
        NiAVObject* node =
            DAT_011da368->m_pTiles[4]->GetModel_0056c7f0() ? DAT_011da368->m_pTiles[4]->GetModel_0056c7f0()->NiNode_GetAtChecked(0) : 0;
        TileShaderProperty* property =
            node ? reinterpret_cast<TileShaderProperty*>(node->GetProperty(NiShadeProperty_GetType())) : 0;
        if (property && property->BGSCameraShot_GetLocationNode())
        {
            property->SetTextureImage(0);
            DAT_011da368->m_pTiles[4]->Set(0xfcc, "", true);
            DAT_011da36c = true;
        }
    }
}

// @fnv 0x007a1490
// pdb: MapMenu::ClearMapMemory | MapMenu.obj | retail, call graph (shared callers), high
// pdb locals: pavObj, ptsp, pnode, a, pobj
void MapMenu::UpdateMapPosition()
{
    if (DAT_011da368)
    {
        NiNode* localNode = DAT_011da368->m_pTiles[2]->GetModel_0056c7f0();
        if (!localNode)
            return;
        for (unsigned int i = 0; i < GetMapNodeChildCount(localNode); ++i)
        {
            NiAVObject* child = localNode->GetAt(i);
            if (child)
                localNode->RemoveObject(child);
        }
        DAT_011da368->m_pTiles[2]->ResetImage();
        DAT_011da368->m_pTiles[2]->Set(0xfa3, 0);
        DAT_011da368->m_pTiles[3]->Set(0xfa3, 0);
        DAT_011da368->m_pTiles[3]->UpdateTrait(0xff5);
        DAT_011da368->LocalMapMarkerList.RemoveAll();
        DAT_011da368->m_pTiles[4]->ResetImage();
        DAT_011da368->m_pTiles[5]->UpdateTrait(0xff5);
        DAT_011da368->WorldMapMarkerList.RemoveAll();
        DAT_011da368->debugWaypoints.Clear(true);
        DAT_011da368->uiNextLocalMapGrid = 0;
        DAT_011da368->pMapTile = 0;
        NiAVObject* node = DAT_011da368->m_pTiles[16]->GetModel_0056c7f0()
                               ? DAT_011da368->m_pTiles[16]->GetModel_0056c7f0()->NiNode_GetAtChecked(0)
                               : 0;
        TileShaderProperty* property =
            node ? reinterpret_cast<TileShaderProperty*>(node->GetProperty(NiShadeProperty_GetType())) : 0;
        if (property && property->BGSCameraShot_GetLocationNode())
        {
            property->SetTextureImage(0);
            DAT_011da368->m_pTiles[16]->Set(0xfcc, "", true);
        }
        DAT_011da368->ResetWaveform();
    }
}

// Initializes the MapMenu by caching tile IDs for its UI elements and resetting its member fields to default values.
// @fnv 0x00796740
// pdb: MapMenu::MapMenu | MapMenu.obj | retail, upstream name already matches, high
MapMenu::MapMenu()
{
    DAT_011da354 = Tile::GetTraitID("_Title");
    DAT_011da358 = Tile::GetTraitID("_Value");
    DAT_011da360 = Tile::GetTraitID("_CurrentTab");
    DAT_011da348 = Tile::GetTraitID("_selected");
    DAT_011da344 = Tile::GetTraitID("_TextAlpha");
    DAT_011da350 = Tile::GetTraitID("_x");
    DAT_011da34c = Tile::GetTraitID("_y");
    DAT_011da35c = Tile::GetTraitID("_Magnification");
    fWaveformAnimationStartTime = 0.0f;
    bShowingAllNotes = true;
    m_pkActiveSoundList = 0;
    bSoundsLoading = false;
    pFastTravelMarker = 0;
    iCurrentPage = 36;
    reinterpret_cast<MapPoint3&>(PlayerMarkerPos) = MapPoint3::ZERO;
    PlayerMarkerSpace = 0;
    pMapSpace = 0;
    pMapTile = 0;
    pDisplayedQuest = 0;
    m_pSelectedNote = 0;
    pAdjustNorthRotationCell = 0;
    pHighlightedMapMarker = 0;
    uiNoteEnterStartTime = 0;
    fOldPipboyRadioVolume = BSAudio::QInstance()->GetMusicVolume();
    pDisplayedQuestTarget = 0;
    uiNextLocalMapGrid = 0;
    pMapPlayerRef = 0;
    bFogOfWarEnabled = true;
    pRootMapSpace = 0;
    bRootSpaceChanged = false;
}

// @fnv 0x00796a40
int MapMenu::GetClass()
{
    return 0x3FF;
}

// Sets or clears bit 0x8000 in the flags field at offset 0x30 of this Tile based on abOn.
// @fnv 0x00796f40
void Tile::SetFlag8000(bool abOn)
{
    abOn ? *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x30) |= 0x8000
         : *reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(this) + 0x30) &= ~0x8000;
}

// @fnv 0x00798400
// src: XBOX_PDB 0x00798400
TESObjectREFR* PlayerCharacter::QPlayerMapMarker()
{
    return *(TESObjectREFR**)((char*)this + 0x6f4);
}

// Clears the float at offset 0x88 and sets the tile at offset 0x68 to value 0xfa3 with 0.
// @fnv 0x0079c090
// src: XBOX_PDB 0x0079c090
// pdb: MapMenu::ResetWaveform | MapMenu.obj | debug, upstream name already matches, high
void MapMenu::ResetWaveform()
{
    *reinterpret_cast<float*>(reinterpret_cast<char*>(this) + 0x88) = 0.0f;
    (*reinterpret_cast<Tile**>(reinterpret_cast<char*>(this) + 0x68))->Set(0xfa3, 0);
}

// If DAT_011da368 is set, calls Set on the Tile at offset 0x30 with DAT_011da35c and afMagnification.
// @fnv 0x007a1820
// src: COMMUNITY 0x007a1820
// pdb: MapMenu::SetLocalMapMagnification | MapMenu.obj | debug, upstream name already matches, high
// pdb params: afMagnification
void __cdecl MapMenu_SetLocalMapMagnification(float afMagnification)
{
    if (DAT_011da368)
    {
        (*(Tile**)((char*)DAT_011da368 + 0x30))->Set(DAT_011da35c, afMagnification, true);
    }
}

// If DAT_011da368 is set, calls Set on the Tile at offset 0x38 with DAT_011da35c and afMagnification.
// @fnv 0x007a1850
// src: COMMUNITY 0x007a1850
// pdb: MapMenu::SetWorldMapMagnification | MapMenu.obj | debug, upstream name already matches, high
// pdb params: afMagnification
void __cdecl MapMenu_SetWorldMapMagnification(float afMagnification)
{
    if (DAT_011da368)
    {
        (*(Tile**)((char*)DAT_011da368 + 0x38))->Set(DAT_011da35c, afMagnification, true);
    }
}

extern int DAT_01075530;

struct Dummy_007a1a70
{
    void* vtable;
    void UpdateState_007a63f0(int, int);
};

// Sets the object's vtable to DAT_01075530 and calls FUN_007a63f0 with 0, 0, returning the object.
// @fnv 0x007a1a70
// src: EXE 0x007a1a70
// pdb: BSSimpleArray<BSStringT<char>,1024>::BSSimpleArray<BSStringT<char>,1024> | MapMenu.obj | debug, object-file run extension, low
Dummy_007a1a70* __fastcall BSSimpleArray_BSStringT_char_1024_BSSimpleArray(Dummy_007a1a70* pThis)
{
    pThis->vtable = &DAT_01075530;
    pThis->UpdateState_007a63f0(0, 0);
    return pThis;
}

// @fnv 0x009c8640
// src: XBOX_PDB 0x009c8640
// pdb: BGSCameraShot::GetLocationNode | DebugTextVATS.obj | debug, upstream name already matches, high
NiTexture* TileShaderProperty::BGSCameraShot_GetLocationNode()
{
    return spTileTexture;
}

void __fastcall MapMenu_UpdateWaveform(MapMenu*);
void __fastcall MapMenu_UpdatePlayingSounds(MapMenu*);
struct A7d
{
    float GetTotalFloat();
};
struct C7d
{
    float GetAccumulatedFloat();
};
struct NoteReadState
{
    void SetRead(bool);
};
extern double _gModifierZero;

// Updates the map menu: toggles the playing item, handles map input modes, moves the highlight, marks notes read, and refreshes the menu.
// @fnv 0x0079a130
// pdb: MapMenu::DoIdle | MapMenu.obj | retail, vtable slot, high
// pdb locals: i, fhighlightX, fhighlightY, pcurrNote, pcurrTile
void MapMenu::UpdateDialog()
{
    unsigned int i;
    Tile* pcurrTile;
    float fhighlightX;
    float fhighlightY;
    BGSNote* pcurrNote;

    if (MapInterface::GetSelectedTargetIndex((MapInterface::enumMenus)0x3f5) && m_pkActiveSoundList &&
        reinterpret_cast<BSSoundHandle&>(m_pkActiveSoundList->GetItem()).IsPlaying())
    {
        reinterpret_cast<BSSoundHandle&>(m_pkActiveSoundList->GetItem()).Pause();
        DAT_011da36f = true;
        DAT_011da40c = g_timeGlobal.GetTimeStamp();
    }
    else if (!MapInterface::GetSelectedTargetIndex((MapInterface::enumMenus)0x3f5) &&
             !MapInterface::GetSelectedTargetIndex((MapInterface::enumMenus)0x3e9) && m_pkActiveSoundList &&
             DAT_011da36f)
    {
        reinterpret_cast<BSSoundHandle&>(m_pkActiveSoundList->GetItem()).Play(false);
        DAT_011da36f = false;
        iSoundPlayStartTime += g_timeGlobal.GetTimeStamp() - DAT_011da40c;
    }

    if (!MapInterface::GetPipboyManagerInstance()->IsUnk28Set())
        return;

    if (MapInterface::GetSelectedTargetIndex(MapInterface::Map))
    {
        switch (DAT_011da368->iCurrentPage)
        {
        case 0x20:
            if (DAT_011da3b8.Bool()[0] && MapInterface::GetPipboyManagerInstance()->GetByteAtOffsetB9())
            {
                DAT_011da368->uiNextLocalMapGrid = 0;
                for (i = 0; i < 25; i++)
                    MapMenu_RenderLocalMapGrid(false);
            }
        case 0x21:
            if (!InterfaceManager_Has360Controller())
            {
                fhighlightX = InterfaceManager_GetSingleton()->InterfaceManager_GetPipboyMouseX() - ((A7d*)m_pTiles[6]->GetParent())->GetTotalFloat();
                fhighlightY =
                    InterfaceManager_GetSingleton()->GetScaledValue() - ((C7d*)m_pTiles[6]->GetParent())->GetAccumulatedFloat();
                if (fhighlightX < _gModifierZero || fhighlightY < _gModifierZero || fhighlightX > DAT_01074f68 ||
                    fhighlightY > 500.0)
                {
                    InterfaceManager_GetSingleton()->GetParent()->Set(0xfa9, 255.0f, true);
                }
                else
                {
                    InterfaceManager_GetSingleton()->GetParent()->Set(0xfa9, 0.0f, true);
                    if (g_osGlobals->Main_GetControls()->Controls_GetMouseButton(1, 1) &&
                        !g_osGlobals->Main_GetControls()->Controls_GetUserAction(0xe, 1))
                        HandleSelection(0xc, 0);
                }
                fhighlightX -= m_pTiles[6]->GetFloat(0xfb1) / 2.0;
                fhighlightY -= m_pTiles[6]->GetFloat(0xfb0) / 2.0;
                m_pTiles[6]->Set(0xfa1, fhighlightX, true);
                m_pTiles[6]->Set(0xfa2, fhighlightY, true);
                UpdateMapHighlight();
            }
            break;
        case 0x23:
            if (uiNoteEnterStartTime)
            {
                if (g_timeGlobal.GetTimeStamp() - uiNoteEnterStartTime >= DAT_011d47bc.Float()->f * 1000.0)
                {
                    pcurrNote = m_pSelectedNote;
                    pcurrTile = 0;
                    if (InterfaceManager_Has360Controller() || !m_pSelectedNote)
                        pcurrNote = lbNotesList.GetSelectedData();
                    pcurrTile = lbNotesList.GetTileForData(pcurrNote);
                    if (pcurrNote && pcurrTile)
                    {
                        pcurrTile->Set(DAT_011da344, 128.0f, true);
                        ((NoteReadState*)pcurrNote)->SetRead(true);
                        uiNoteEnterStartTime = 0;
                    }
                }
            }
            break;
        case 0x24:
            if (FalloutRadio_IsPipboyRadioEnabled())
                MapMenu_UpdateWaveform(this);
            else
                ResetWaveform();
            break;
        }
        DAT_011da408 = false;
    }
    else if (!DAT_011da408 && !InterfaceManager_Has360Controller() && iCurrentPage <= 0x21)
    {
        InterfaceManager_GetSingleton()->GetParent()->Set(0xfa9, 255.0f, true);
        DAT_011da408 = true;
    }

    if (bSoundsLoading || m_pkActiveSoundList)
        MapMenu_UpdatePlayingSounds(this);
}

struct FUN_007240c0
{
    FUN_007240c0();
    virtual void vfn();
};
void __cdecl AddToHeadList(void*);
struct FUN_007a1c90 : public FUN_007240c0, public SL
{
    int f0c, f10, f14, f18;
    short f1c;
    float f20, f24, f28;
    short f2c;
    FUN_007a1c90();
    virtual void vfn();
};
// Zeroes the list box fields, clears the selected tile, and calls AddToHeadList on this.
// @fnv 0x007a1c90
FUN_007a1c90::FUN_007a1c90()
{
    f14 = 0;
    f10 = 0;
    f0c = 0;
    f18 = 0;
    f2c = 0;
    f1c = 0;
    f28 = 0.0f;
    f24 = 0.0f;
    f20 = 0.0f;
    reinterpret_cast<ListBox<TESQuest*>*>(this)->SetSelectedTile(0, true);
    AddToHeadList(this);
}

extern bool DAT_011da36d;
extern int DAT_011da344;
extern int DAT_011da348;
extern int DAT_011da360;
extern SettingT_GameSettingCollection_* DAT_011a03e4[];
extern SettingT_GameSettingCollection_ g_011d33a8;
extern SettingT_GameSettingCollection_ g_011d34f8;
extern SettingT_GameSettingCollection_ g_011d3684;
extern SettingT_GameSettingCollection_ g_011d3a2c;
extern SettingT_GameSettingCollection_ g_011d4438;
extern SettingT_GameSettingCollection_ g_011d48e8;
extern SettingT_GameSettingCollection_ g_011d4960;
extern SettingT_GameSettingCollection_ g_011d4a38;
extern SettingT_GameSettingCollection_ g_011d4f54;
extern SettingT_GameSettingCollection_ g_011db37c;
extern SettingT_GameSettingCollection_ g_011db458;
extern PlayerCharacter* g_thePlayer;
int sprintf_s(char*, unsigned int, const char*, ...);
int _stricmp(const char*, const char*);
void FalloutRadio_TunePipboyToStation(TESObjectREFR*, bool);
bool MapMenu_ShouldHideNote(BGSNote*);
bool MapMenu_ChallengeFilterFunc(TESChallenge*);
void SetMapMenuTraitUnselected(Tile*, TESObjectREFR*);
void MapMenu_SetPlayerMarkerCallback();
void OnPCFastTravel();

struct FUN_0053d280_shell
{
    MapPoint3 ProcessAndReturnValue_0053d280(float) const;
};
struct FUN_0083b9a0_shell
{
    void Conversation_FirstItem();
};
struct FUN_007a19a0_shell
{
    void BSSimpleList_BSSoundHandle_AddTail(const BSSoundHandle&);
};
struct FUN_007a1ac0_shell
{
    void BSSimpleArray_BSStringT_char_1024_Add(BSStringT<char>&);
};
struct FUN_007a2e30_shell
{
    void ApplyNoteFilter(bool (*)(BGSNote*));
};
struct FUN_007a5730_shell
{
    void ListBox_TESChallenge_Filter(bool (*)(TESChallenge*));
};


// @fnv 0x00796fd0
// pdb: MapMenu::DoClick | MapMenu.obj | retail, unique string literal, high
// pdb params: aiID, apTarget
// pdb locals: hsndHandle, pnote, bisSoundNote, bnoteMatch, poldSelectedTile, bsoundStopped, pVoiceNoteNPC, pVoiceNoteConvo, pcurrTile, bunselected, ptargetRef, centerPoint, imarkerCt, pcurrMarker, strtemp
void MapMenu::HandleSelection(int aiID, Tile* apTarget)
{
    if (apTarget == 0 && aiID >= 0 && aiID < 22)
        apTarget = m_pTiles[aiID];

    switch (aiID)
    {
    case 23:
        if (lbQuestsList.GetSelectedData() && !lbQuestsList.GetSelectedData()->GetCompleted())
        {
            g_thePlayer->SetActiveQuest(lbQuestsList.GetSelectedData());
            MapInterface::PlayUISound(3);
            UpdateSelectedQuestMarkers();
        }
        break;
    case 24:
        if (!DAT_011da36d)
        {
            BSSoundHandle hsndHandle;
            BGSNote* pnote = lbNotesList.GetSelectedData(apTarget);
            bool bisSoundNote = pnote->GetNoteType() == 0 || pnote->GetNoteType() == 3;
            if (pnote && (!InterfaceManager_Has360Controller() || bisSoundNote))
            {
                bool bnoteMatch = pnote == m_pSelectedNote;
                Tile* poldSelectedTile;
                bool bsoundStopped = false;
                poldSelectedTile = lbNotesList.GetTileForData(m_pSelectedNote);
                if (poldSelectedTile)
                    poldSelectedTile->Set(DAT_011da348, 0);
                if (!bnoteMatch || (bisSoundNote && !m_pkActiveSoundList))
                {
                    SelectNote(pnote);
                    apTarget->Set(DAT_011da348, 1);
                    m_pSelectedNote = pnote;
                    m_pTiles[13]->Set(0x1004, 1);
                }
                else
                {
                    m_pSelectedNote = 0;
                    m_pTiles[13]->Set(0x1004, 0);
                }
                if (m_pkActiveSoundList)
                {
                    RefreshMapData();
                    bsoundStopped = true;
                }
                if (bisSoundNote && !pnote->GetUnk7d())
                {
                    apTarget->Set(DAT_011da344, 128.0f, true);
                    pnote->SetSoundNotePlayed(true);
                }
                if (bisSoundNote && (!bnoteMatch || !bsoundStopped))
                {
                    if (pnote->GetNoteType() == 0 && pnote->GetNoteSound())
                    {
                        ((FUN_007a19a0_shell*)&m_kSoundList)
                            ->BSSimpleList_BSSoundHandle_AddTail(reinterpret_cast<const BSSoundHandle&>(BSAudio::QInstance()->GetSoundHandleByFormID(
                                reinterpret_cast<TESForm*>(pnote->GetNoteSound())->GetFormID(), 0x101)));
                        bSoundsLoading = true;
                    }
                    else if (pnote->GetNoteType() == 3 && pnote->GetNoteTopic() && pnote->GetNoteSpeaker())
                    {
                        Character* pVoiceNoteNPC = new Character(false);
                        pVoiceNoteNPC->NotifySaveLoadGameOfFormChange();
                        Conversation* pVoiceNoteConvo = 0;
                        pVoiceNoteNPC->ClearReferenceState(reinterpret_cast<TESBoundObject*>(pnote->GetNoteSpeaker()));
                        pVoiceNoteConvo = new Conversation(pVoiceNoteNPC, g_thePlayer, pnote->GetNoteTopic());
                        ((FUN_0083b9a0_shell*)pVoiceNoteConvo)->Conversation_FirstItem();
                        if (pVoiceNoteConvo->GetCurrentItem() &&
                            pVoiceNoteConvo->GetCurrentItem()->SelectDefaultResponseList())
                        {
                            do
                            {
                                ((FUN_007a1ac0_shell*)&SubtitlesToShow)
                                    ->BSSimpleArray_BSStringT_char_1024_Add(
                                        pVoiceNoteConvo->GetCurrentItem()->GetActiveResponse()->GetDialogueText());
                                pVoiceNoteConvo->GetCurrentItem()->GetInfo()->RunResultScript(0, pVoiceNoteNPC);
                                hsndHandle = reinterpret_cast<const BSSoundHandle&>(BSAudio::QInstance()->GetSoundHandleByFilePath(
                                    *pVoiceNoteConvo->GetCurrentItem()->GetActiveResponse()->GetVoiceFilePath(), 0x105,
                                    0));
                                hsndHandle.SetVolume(0.9f);
                                ((FUN_007a19a0_shell*)&m_kSoundList)->BSSimpleList_BSSoundHandle_AddTail(hsndHandle);
                                pVoiceNoteConvo->GetCurrentItem()->GetInfo()->RunResultScript(1, pVoiceNoteNPC);
                                bSoundsLoading = true;
                            } while (pVoiceNoteConvo->GetCurrentItem()->NextResponse());
                        }
                        delete pVoiceNoteConvo;
                        delete pVoiceNoteNPC;
                    }
                    if (bSoundsLoading)
                    {
                        BSAudio::QInstance()->GetSoundHandleByEditorID("UIPipBoyHolotapeStart", 0x121).Play(false);
                        BSAudio::EnableAudio();
                        BSAudio::QInstance()->EnterDialogue();
                    }
                }
            }
        }
        break;
    case 25: {
        Tile* pcurrTile = lbRadioStationsList.GetHighlightedItem();
        if (pcurrTile->GetFloat(DAT_011da344) == 255.0)
        {
            bool bunselected = !pcurrTile->ContainsTrait(DAT_011da348);
            ResetWaveform();
            lbRadioStationsList.Traverse(SetMapMenuTraitUnselected, 0, 0x7fffffff);
            if (FalloutRadio_IsPipboyRadioEnabled())
                FalloutRadio::SetRadioEnabled(false);
            if (bunselected)
            {
                FalloutRadio::SetRadioEnabled(true);
                FalloutRadio_TunePipboyToStation(lbRadioStationsList.GetSelectedData(), false);
                pcurrTile->Set(DAT_011da348, 1);
            }
            UpdateSelectedQuestMarkers();
        }
    }
    break;
        break;
    case 18:
        if (iCurrentPage == 0x23)
            SetMapDisplayMode(true);
        break;
    case 12:
        switch (iCurrentPage)
        {
        case 0x23:
            if (!DAT_011da36d)
            {
                bShowingAllNotes = !bShowingAllNotes;
                ((FUN_007a2e30_shell*)&lbNotesList)->ApplyNoteFilter(MapMenu_ShouldHideNote);
                m_pTiles[13]->Set(0xfa3, 0);
                m_pTiles[12]->Set(Tile::GetTraitID("_ShowingAllNotes"), bShowingAllNotes);
            }
            else
            {
                if (++DAT_011da36e > 2)
                    DAT_011da36e = 0;
                ((FUN_007a5730_shell*)&lbChallengeList)->ListBox_TESChallenge_Filter(MapMenu_ChallengeFilterFunc);
                m_pTiles[21]->Set(0xfc4, DAT_011a03e4[DAT_011da36e]->String(), true);
                m_pTiles[20]->Set(0xfa3, 0);
                m_pTiles[13]->Set(0xfa3, 0);
            }
            break;
        case 0x20:
        case 0x21:
            if (pMapTile)
            {
                if (InterfaceManager_Has360Controller())
                {
                    reinterpret_cast<MapPoint3&>(PlayerMarkerPos) =
                        MapPoint3(pMapTile->GetParent()->GetFloat(0xfb1) / 2.0 - pMapTile->GetFloat(0xfa1),
                                 pMapTile->GetParent()->GetFloat(0xfb0) / 2.0 - pMapTile->GetFloat(0xfa2), 0.0f);
                }
                else
                {
                    reinterpret_cast<MapPoint3&>(PlayerMarkerPos) =
                        MapPoint3(InterfaceManager_GetSingleton()->InterfaceManager_GetPipboyMouseX(), InterfaceManager_GetSingleton()->GetScaledValue(), 0.0f);
                    reinterpret_cast<MapPoint3&>(PlayerMarkerPos).x -= pMapTile->GetScreenX();
                    reinterpret_cast<MapPoint3&>(PlayerMarkerPos).y -= pMapTile->GetScreenY();
                }
                if (iCurrentPage == 0x20)
                {
                    PlayerMarkerSpace = pMapSpace;
                    reinterpret_cast<MapPoint3&>(PlayerMarkerPos) = MapToWorldCoord(
                        ((const FUN_0053d280_shell*)&reinterpret_cast<MapPoint3&>(PlayerMarkerPos))->ProcessAndReturnValue_0053d280(pMapTile->GetFloat(0xfb1)),
                        PlayerMarkerSpace->GetFormType() == ENUM_FORM_ID_WRLD_ID ? (TESWorldSpace*)PlayerMarkerSpace : 0);
                    reinterpret_cast<MapPoint3&>(PlayerMarkerPos) = reinterpret_cast<MapPoint3&>(PlayerMarkerPos);
                }
                else
                {
                    reinterpret_cast<MapPoint3&>(PlayerMarkerPos) = MapToWorldCoord(
                        ((const FUN_0053d280_shell*)&reinterpret_cast<MapPoint3&>(PlayerMarkerPos))->ProcessAndReturnValue_0053d280(pMapTile->GetFloat(0xfb1)),
                        0);
                    PlayerMarkerSpace = CalculatePlayerMarkerSpace(reinterpret_cast<MapPoint3&>(PlayerMarkerPos));
                    if (PlayerMarkerSpace)
                        ((TESWorldSpace*)PlayerMarkerSpace)->AdjustMapMarkerCoord(reinterpret_cast<NiPoint3&>(reinterpret_cast<MapPoint3&>(PlayerMarkerPos)), true);
                }
                if (pAdjustNorthRotationCell)
                    pAdjustNorthRotationCell->AdjustCoordForNorthRotation(reinterpret_cast<NiPoint3&>(reinterpret_cast<MapPoint3&>(PlayerMarkerPos)), reinterpret_cast<NiPoint3&>(reinterpret_cast<MapPoint3&>(PlayerMarkerPos)), false);
                m_pTiles[6]->Set(0xfa3, 0);
                BSAudio::QInstance()->GetSoundHandleByEditorID("UIPopUpMapMarkerAdded ", 0x121).Play(false);
                if (g_thePlayer->QPlayerMapMarker())
                    MapInterface::ShowButtonDialog(g_011d4438.String(), 0, 0, MapMenu_SetPlayerMarkerCallback, 0, 0x17, 0.0f, 0.0f,
                                                g_011d4960.String(), g_011d33a8.String(), g_011d4f54.String(), 0);
                else
                    MapInterface::ShowButtonDialog(g_011d3a2c.String(), 0, 0, MapMenu_SetPlayerMarkerCallback, 3, 0x17, 0.0f, 0.0f,
                                                g_011d34f8.String(), g_011d3684.String(), 0);
            }
            break;
        case 0x22:
            if (pDisplayedQuestTarget)
            {
                HandleSelection(0x21, 0);
                TESObjectREFR* ptargetRef = GetTeleportDestination(pDisplayedQuestTarget->GetReference(true),
                                                                   pDisplayedQuestTarget->GetTeleportPath());
                if (ptargetRef && pMapTile)
                {
                    MapPoint3 centerPoint = WorldToMapPosition(reinterpret_cast<const MapPoint3&>(*static_cast<const TESObjectREFR*>(ptargetRef)->GetPos()), ptargetRef->GetParentWorldSpace());
                    pMapTile->Set(0xfa1,
                                    pMapTile->GetParent()->GetFloat(0xfb1) / 2.0 -
                                        pMapTile->GetFloat(0xfb1) * centerPoint.x,
                                    false);
                    pMapTile->Set(0xfa2,
                                    pMapTile->GetParent()->GetFloat(0xfb0) / 2.0 -
                                        pMapTile->GetFloat(0xfb0) * centerPoint.y,
                                    false);
                }
            }
            break;
        }
        break;
    case 26:
        if (iCurrentPage == 0x21 &&
            (InterfaceManager_Has360Controller() || (pMapTile && WorldMapDragStart.x == pMapTile->GetFloat(0xfa1) &&
                                WorldMapDragStart.y == pMapTile->GetFloat(0xfa2))) &&
            m_pTiles[11]->ContainsTrait(0xfaf) && g_thePlayer->IsFastTravelAllowed())
        {
            int imarkerCt = 0;
            BSSimpleList<TESObjectREFR*>* pcurrMarker;
            for (pcurrMarker = &WorldMapMarkerList; pcurrMarker && pcurrMarker->GetItem() &&
                                                  imarkerCt <= apTarget->GetFloat(GetTileValueID("_MarkerIndex", -1));
                 pcurrMarker = pcurrMarker->GetNext())
            {
                pFastTravelMarker = pcurrMarker->GetItem();
                imarkerCt++;
            }
            if (pFastTravelMarker->GetMapMarkerData()->IsTravelLocation())
            {
                char strtemp[256];
                HandleMouseoverTileAlt(aiID, apTarget);
                sprintf_s(strtemp, 256, "%s %s?", g_011d4a38.String(),
                          pFastTravelMarker->GetMapMarkerData()->GetMapLabel());
                m_pTiles[6]->Set(0xfa3, 0);
                MapInterface::ShowButtonDialog(strtemp, 0, 0, OnPCFastTravel, 0, 0x17, 0.0f, 0.0f, g_011d34f8.String(),
                                            g_011d3684.String(), 0);
            }
            else
            {
                pFastTravelMarker = 0;
            }
        }
        else if (iCurrentPage == 0x21 && !m_pTiles[11]->ContainsTrait(0xfaf) &&
                 _stricmp(apTarget->GetString(GetTileValueID("_LocationName", -1)), "Companion"))
        {
            MapInterface::ShowMessage(g_011d48e8.String(), 2, 0, 0, 2.0f, false);
        }
        break;
    case 2:
    case 4:
        if (pHighlightedMapMarker)
            HandleSelection(0x1a, pHighlightedMapMarker);
        break;
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
        m_pTiles[17]->Set(DAT_011da360, aiID - 0x20);
        iCurrentPage = aiID;
        ((MapInterface*)InterfaceManager_GetSingleton())
            ->GetPipboyManager()
            ->TriggerBurst(g_011db458.Float()->f, g_011db37c.Float()->f, 0.5f);
        if (!Interface_Has360Controller() && aiID != 0x20 && aiID != 0x21)
            InterfaceManager_GetSingleton()->GetParent()->Set(0xfa9, 255.0f, true);
        m_pTiles[13]->Set(0xfa3, 0);
        m_pTiles[12]->Set(0xfaf, 1);
        UpdateMenu();
        if (((MapInterface*)InterfaceManager_GetSingleton())->GetPipboyManager()->IsUnk28Set())
            MapMenu_SetKnobPosition(true);
        break;
    }
}

extern bool DAT_011dd434;

// @fnv 0x00798440
// src: XBOX_PDB 0x00798440
bool FalloutRadio_IsPipboyRadioEnabled()
{
    return DAT_011dd434;
}

extern MapMenu* DAT_011da368;

// If the global MapMenu exists and its field at offset 0x90 equals a1, resets that field to 0.
// @fnv 0x0079b430
// src: COMMUNITY 0x0079b430
void __cdecl MapMenu_ResetCurrentNoteIfEqualTo(int aiValue)
{
    if (DAT_011da368 && *(int*)((char*)DAT_011da368 + 0x90) == aiValue)
    {
        *(int*)((char*)DAT_011da368 + 0x90) = 0;
    }
}

extern int DAT_011da348;

// @fnv 0x0079be80
// src: COMMUNITY 0x0079be80
void SetMapMenuTraitUnselected(Tile* pThis)
{
    pThis->Set(DAT_011da348, 0);
}

extern "C" unsigned int DAT_011dd42c;

// @fnv 0x0079c070
// src: COMMUNITY 0x0079c070
unsigned int __cdecl GetPipboyRadio()
{
    return DAT_011dd42c;
}

extern BSSimpleList<unsigned int> DAT_011dd59c;

// @fnv 0x0079c080
// src: COMMUNITY 0x0079c080
BSSimpleList<unsigned int>* __cdecl FalloutRadio_GetDiscoveredStationsList()
{
    return &DAT_011dd59c;
}

extern int DAT_011da35c;
extern MapMenu* DAT_011da368;

// Returns the float setting at DAT_011da35c from DAT_011da368's tile, or 1.0f when DAT_011da368 is null.
// @fnv 0x007a17a0
// pdb: MapMenu::GetLocalMapMagnification | MapMenu.obj | debug, object-file gap fill, medium
float __cdecl GetMapMenuFloatSetting()
{
    float result;
    if (DAT_011da368)
        result = ((Tile*)*(void**)((void**)DAT_011da368 + 0x30 / 4))->GetFloat(DAT_011da35c);
    else
        result = 1.0f;
    return result;
}

// @fnv 0x00798420
bool BGSNote::GetUnk7d()
{
    return bHasBeenRead;
}

extern float DAT_01074f70;
extern float DAT_01074f74;


// When a 360 controller is present, sets tiles 0xFA1 and 0xFA2 on m_tile to the two global float values.
// @fnv 0x0079a610
// pdb: MapMenu::DoControllerSwitch | MapMenu.obj | retail, vtable slot, high
// pdb params: abHas360Controller
void MapMenu::HandleControllerConnectOrDisconnect(bool abHas360Controller)
{
    if (abHas360Controller)
    {
        m_pTiles[6]->Set(0xFA1, DAT_01074f74, true);
        m_pTiles[6]->Set(0xFA2, DAT_01074f70, true);
    }
}

// @fnv 0x0079bc30
void* __fastcall GetPlayerMapObjectives(PlayerCharacter* player)
{
    return &player->m_kObjectiveList;
}

// @fnv 0x0079f620
void* __fastcall GetPlayerMapMarkerPath(PlayerCharacter* player)
{
    return reinterpret_cast<char*>(player) + 0x6F8;
}

void _Deallocate(void*);

// Returns false if any of the 0x16 ints in _arr is zero, otherwise returns true.
// @fnv 0x00796f90
bool MapMenu::HasNoZeroEntries()
{
    int i;
    for (i = 0; i < 0x16; ++i)
    {
        if (m_pTiles[i] == 0)
            return false;
    }
    return true;
}

extern double const DAT_0106e7f8;
int __cdecl Renderer_GetScreenHeight();
struct S
{
    float GetScaledValue();
};
// Returns the float at offset 0x4B0 multiplied by DAT_0106e7f8 and divided by the result of FUN_004dc200().
// @fnv 0x007983c0
// pdb: InterfaceManager::GetPipboyMouseY | MapMenu.obj | debug, object-file run extension, low
float S::GetScaledValue()
{
    return (float)(*(float*)((char*)this + 0x4B0) * DAT_0106e7f8 / Renderer_GetScreenHeight());
}

// For ID 4, reads floats 4001 and 4002 from the Tile at offset 0x38 and stores them at offsets 0x120 and 0x124.
// @fnv 0x00798480
// pdb: MapMenu::DoDownClick | MapMenu.obj | retail, vtable slot, high
// pdb params: aiID, apTarget
void MapMenu::HandleMouseoverTileAlt(unsigned int aiID, Tile* apTarget)
{
    if (aiID == 4)
    {
        *(float*)((char*)this + 0x120) = (*(Tile**)((char*)this + 0x38))->GetFloat(4001);
        *(float*)((char*)this + 0x124) = (*(Tile**)((char*)this + 0x38))->GetFloat(4002);
    }
}

struct MagicTarget;

// Returns true when the objective belongs to a quest other than the selected quest.
// @fnv 0x0079bc50
// src: COMMUNITY 0x0079bc50
bool MapMenu_IsQuestMapMenuSelectedQuest(BGSQuestObjective* pMagicCaster)
{
    return pMagicCaster && *(TESQuest**)((char*)DAT_011da368 + 0xCC) != pMagicCaster->TESMain_GetThread();
}

struct RefH
{
    bool GetDisabled();
};
void* __fastcall _FNV_GetObjectReference(RefH*);
bool __cdecl BGSTalkingActivator_IsNonPipboyRadioStation(void*, int);
// Returns true if p is null, disabled, or its object reference passes IsRadioStationTalkingActivator with 0.
// @fnv 0x0079be30
// src: COMMUNITY 0x0079be30
// pdb: MapMenu::RadioFilterFunc | MapMenu.obj | retail, upstream name already matches, high
// pdb params: pcurrStation
bool MapMenu_RadioFilterFunc(RefH* pcurrStation)
{
    return pcurrStation == 0 || pcurrStation->GetDisabled() || BGSTalkingActivator_IsNonPipboyRadioStation(_FNV_GetObjectReference(pcurrStation), 0);
}

// If DAT_011da368 is set, calls SetValue on the PipboyManager with the value at DAT_011da368+0x80 minus 0x20 and a.
// @fnv 0x0079c340
// src: XBOX_PDB 0x0079c340
// pdb: MapMenu::SetKnobPosition | MapMenu.obj | debug, upstream name already matches, high
// pdb params: abPlaySounds
void MapMenu_SetKnobPosition(bool abPlaySounds)
{
    if (DAT_011da368)
        ((MapInterface*)InterfaceManager_GetSingleton())->GetPipboyManager()
            ->SetTabKnobPosition(*(int*)((char*)DAT_011da368 + 0x80) - 0x20, abPlaySounds);
}

extern SettingT_GameSettingCollection_ g_011c63cc;
extern MapMenu* _DAT_011da368;
// @fnv 0x007a1750
// src: XBOX_PDB 0x007a1750
// pdb: MapMenu::ShouldRenderLocalMap | MapMenu.obj | debug, upstream name already matches, high
bool MapMenu_ShouldRenderLocalMap()
{
    return _DAT_011da368 != 0 && _DAT_011da368->uiNextLocalMapGrid < *reinterpret_cast<int*>(g_011c63cc.Int()) * *reinterpret_cast<int*>(g_011c63cc.Int());
}

namespace fnv_007a17e0 {
extern MapMenu* _DAT_011da368;
// Returns the tile's float value for DAT_011da35c when _DAT_011da368 is set, otherwise returns 1.0f.
// @fnv 0x007a17e0
// pdb: MapMenu::GetWorldMapMagnification | MapMenu.obj | debug, object-file gap fill, medium
float GetTileFloatOrDefault()
{
    float fValue;
    if (_DAT_011da368)
        fValue = _DAT_011da368->m_pTiles[4]->GetFloat(DAT_011da35c);
    else
        fValue = 1.0f;
    return fValue;
}
}  // namespace fnv_007a17e0

struct FUN_007a5a30_Host
{
    char _pad[12];
    Tile* tileAtC;
    void ListBox_BGSNote_SetVisible(bool);
};
// Calls Set on tileAtC with value 0xFA3 and the given bool.
// @fnv 0x007a5a30
// src: XBOX_PDB 0x007a5a30
void FUN_007a5a30_Host::ListBox_BGSNote_SetVisible(bool a1)
{
    tileAtC->Set(0xFA3, a1);
}

struct S007a6280
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual unsigned int v5(int);
    int ListBox_BGSQuestObjective_NumUnfiltered(int);
    unsigned int ListBox_BGSQuestObjective_GetLastItem();
};
// Returns v5 called with the result of FUN_007a7830(0) minus one.
// @fnv 0x007a6280
// src: XBOX_PDB 0x007a6280
// pdb: ListBox<BGSQuestObjective *>::GetLastItem | MapMenu.obj | debug, call graph, medium
unsigned int S007a6280::ListBox_BGSQuestObjective_GetLastItem()
{
    return v5(ListBox_BGSQuestObjective_NumUnfiltered(0) - 1);
}

// @fnv 0x007312e0
// pdb: ListBox<BGSNote *>::SaveListState | MapMenu.obj | retail, call graph, low
// pdb note: debug build links it to ListBox<ItemChange *>::SaveListState
void __fastcall CacheListBoxScrollPosition(void* listBox)
{
    *(float*)((char*)listBox + 0x24) = *(Tile**)((char*)listBox + 0x10)
                                        ? ((Tile**)((char*)listBox + 0x10))[0]->GetFloat(0xfac)
                                        : -1.0f;
    *(float*)((char*)listBox + 0x28) =
        *(Tile**)((char*)listBox + 0x14)
            ? ((Tile**)((char*)listBox + 0x14))[0]->GetFloat(Tile::GetTraitID("_current_value"))
            : -1.0f;
}

// @fnv 0x0079b800
bool __fastcall HasChallengeDisplayFlag(const TESChallenge* challenge)
{
    return *(const unsigned short*)((const char*)challenge + 0x5c) & 4;
}

extern int DAT_01075530;

struct FUN_007a1aa0_shell : public MapArray<BSStringT<char>, 1024>
{
    void BSSimpleArray_BSStringT_char_1024_dtor();
};

// @fnv 0x007a1aa0
// src: XBOX_RETAIL_PDB 0x007a1aa0
// pdb: BSSimpleArray<BSStringT<char>,1024>::~BSSimpleArray<BSStringT<char>,1024> | MapMenu.obj | retail, call graph (shared callers), high
void FUN_007a1aa0_shell::BSSimpleArray_BSStringT_char_1024_dtor()
{
    *reinterpret_cast<int**>(this) = &DAT_01075530;
    Clear(true);
}

extern int DAT_011da4a8;

extern int DAT_011da4ac;


// @fnv 0x007a7830
// pdb: ListBox<BGSQuestObjective *>::NumUnfiltered | MapMenu.obj | retail, object-file run extension, high

// src: XBOX_PDB 0x007a7830
int VATSMenu::ListBox_BGSQuestObjective_NumUnfiltered()

{

    static int numFiltered = GetTileValueID("_num_filtered", -1);

    return GetSelectedTargetIndex() - (unsigned int)reinterpret_cast<Tile*>(xTemplates.m_pkNext)->GetFloat(numFiltered);

}

namespace fnv_006f49c0 {

struct DoorRef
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
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual const NiPoint3* GetPos();
};
struct DoorEntry
{
    DoorRef* door;
    NiPoint3 pos;
};
struct ArrHelper
{
    bool NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty() const;
};
// Exe 0x006f49c0: local storage view; GetFlags binds the folded DWORD-at-+8 accessor 0x0044ddc0.
struct MapmenuOffset08View
{
    unsigned int GetFlags();
};
struct S006949d0
{
    DoorEntry* GetAt(int);
    DoorEntry* GetFirst();
    DoorEntry* BSSimpleArray_TeleportLink_1024_GetLast();
};

}  // namespace fnv_006f49c0

// @fnv 0x006f49c0
// pdb: TeleportPath::ComputeLength | TeleportPath.obj | retail, call graph (shared callers), high
// pdb locals: ftotalLength, i
float PathingPath::CalculatePathDistance()
{
    using namespace fnv_006f49c0;
    float ftotalLength = 0.0f;
    unsigned int i;
    if (((ArrHelper*)(&Spaces))->NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty())
        return -1.0f;
    if (((ArrHelper*)(&Doors))->NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty())
        return (static_cast<const NiPoint3&>(End) - static_cast<const NiPoint3&>(Start)).Length();
    ftotalLength += (*((S006949d0*)(&Doors))->GetFirst()->door->GetPos() - static_cast<const NiPoint3&>(Start)).Length();
    for (i = 1; i < ((MapmenuOffset08View*)(&Doors))->GetFlags(); i++)
        ftotalLength +=
            (*((S006949d0*)(&Doors))->GetAt(i)->door->GetPos() - ((S006949d0*)(&Doors))->GetAt(i - 1)->pos).Length();
    ftotalLength += (static_cast<const NiPoint3&>(End) - ((S006949d0*)(&Doors))->BSSimpleArray_TeleportLink_1024_GetLast()->pos).Length();
    return ftotalLength;
}

namespace fnv_00798a00 {
struct PlayerTargetLocation
{
    char data[0x34];
};
struct FUN_00456540_shell : public PlayerTargetLocation
{
    FUN_00456540_shell();
};
extern MapMenu* _DAT_011da368;
extern PlayerCharacter* _g_thePlayer;
// The approved PlayerCharacter header lacks this target-location setter.
// Add only that declaration on a derived view, without duplicating its layout.
struct MapPlayerTargetExtension : PlayerCharacter
{
    void SetMapTargetLocation(PlayerTargetLocation*);
};
// @fnv 0x00798a00
// src: XBOX_PDB 0x00798a00
// pdb: MapMenu::StartFastTravel | MapMenu.obj | retail, upstream name already matches, high
// pdb locals: ploc
void MapMenu_StartFastTravel()
{
    if (_DAT_011da368 && reinterpret_cast<PlayerTargetLocation*>(_DAT_011da368->pFastTravelMarker))
    {
        FUN_00456540_shell* loc = new FUN_00456540_shell;
        *(PlayerTargetLocation**)(loc->data + 0x30) = reinterpret_cast<PlayerTargetLocation*>(_DAT_011da368->pFastTravelMarker);
        static_cast<MapPlayerTargetExtension*>(_g_thePlayer)->SetMapTargetLocation(loc);
        _DAT_011da368->pFastTravelMarker = 0;
    }
}
}  // namespace fnv_00798a00

// @fnv 0x00798ad0
// pdb: MapMenu::StopNoteSound | MapMenu.obj | retail, string-set bridge, high
void MapMenu::RefreshMapData()
{
    if (m_pkActiveSoundList && reinterpret_cast<BSSoundHandle&>(m_pkActiveSoundList->GetItem()).IsPlaying())
        reinterpret_cast<BSSoundHandle&>(m_pkActiveSoundList->GetItem()).Stop();
    m_kSoundList.RemoveAll();
    SubtitlesToShow.Clear(true);
    m_pkActiveSoundList = 0;
    fSoundDurationMillis = 0.0f;
    iSoundPlayStartTime = 0;
    bSoundsLoading = false;
    BSAudio::QInstance()->GetSoundHandleByEditorID("UIPipBoyHolotapeStop", 0x121).Play(false);
    DeactivateMapDialogAudio(BSAudio::QInstance());
    BSAudio::DeactivateAudio();
}

namespace fnv_0079b8e0 {
namespace S {
struct RegionObjectEntry
{
    int* GetReference();
};

}

struct FUN_006317a0_struct
{
    int AddEight(int);
};
extern float DAT_01074ffc;
extern void* _g_thePlayer;
bool _FUN_004b71d0();
InterfaceManager* InterfaceManager_GetSingleton();
int __fastcall PlayerCharacter_GetActiveQuest(char*);
bool __cdecl MapMenu_IsQuestMapMenuSelectedQuest(BGSQuestObjective*);
bool __cdecl MapMenu_Quest_CompareForSorting(void*);
struct ListBoxS
{
    virtual void A0();
    virtual void A1();
    virtual void A2();
    virtual void A3();
    virtual void V4();
    virtual void A5();
    virtual void A6();
    virtual void V7();
    virtual void V8(bool(__cdecl*)(void*));
    Tile* MapMenuObjectivesList_Append(BGSQuestObjective*, const char*, int, int);
    Tile* ListBox_TESQuest_AddItem(TESQuest*, const char*, int, int);
    void ListBox_TESQuest_SetEnabled(bool);
    void ApplyObjectiveFilter(bool(__cdecl*)(BGSQuestObjective*));
};

// @fnv 0x0079b8e0
// pdb: MapMenu::UpdateQuests | MapMenu.obj | retail, string-set bridge, high
// pdb locals: pobjectiveList, pcurrQuest, pnewTile, pactiveQuestTile
}  // namespace fnv_0079b8e0

void MapMenu::UpdateQuestObjectiveList()
{
    ((fnv_0079b8e0::ListBoxS*)((char*)this + 0x130))->V7();
    ((fnv_0079b8e0::ListBoxS*)((char*)this + 0x1c0))->V7();
    BSSimpleList<BGSQuestObjective*>* pobjectiveList;
    for (pobjectiveList = (BSSimpleList<BGSQuestObjective*>*)GetPlayerMapObjectives(reinterpret_cast<PlayerCharacter*>(fnv_0079b8e0::_g_thePlayer));
         pobjectiveList && !pobjectiveList->IsEmpty(); pobjectiveList = pobjectiveList->GetNext())
    {
        TESQuest* pQuest =
            (TESQuest*)((BGSQuestObjective*)*((fnv_0079b8e0::S::RegionObjectEntry*)pobjectiveList)->GetReference())->TESMain_GetThread();
        if (((BGSQuestObjective*)*((fnv_0079b8e0::S::RegionObjectEntry*)pobjectiveList)->GetReference())->GetDisplayed())
        {
            Tile* pTile =
                ((fnv_0079b8e0::ListBoxS*)((char*)this + 0x1c0))
                    ->MapMenuObjectivesList_Append(
                        (BGSQuestObjective*)*((fnv_0079b8e0::S::RegionObjectEntry*)pobjectiveList)->GetReference(),
                        ((BGSQuestObjective*)*((fnv_0079b8e0::S::RegionObjectEntry*)pobjectiveList)->GetReference())->GetDisplayText(),
                        0, 0);
            (*(Tile**)((fnv_0079b8e0::FUN_006317a0_struct*)((char*)pTile + 4))
                  ->AddEight((int)((BSSimpleList<BGSQuestObjective*>*)((char*)pTile + 4))->GetNext()))
                ->Set(0xfba, fnv_0079b8e0::DAT_01074ffc, true);
            pTile->Set(Tile::GetTraitID("_ShowEmptyMarker"), 1);
            pTile->Set(Tile::GetTraitID("_enabled"), 0);
            if (((BGSQuestObjective*)*((fnv_0079b8e0::S::RegionObjectEntry*)pobjectiveList)->GetReference())->GetCompleted())
            {
                pTile->Set(DAT_011da344, 128.0f, true);
                pTile->Set(DAT_011da348, 1);
            }
            else if (pQuest->GetCompleted())
            {
                pTile->Set(DAT_011da344, 128.0f, true);
            }
            else
            {
                pTile->Set(DAT_011da344, 255.0f, true);
            }
            if (!((ListBox<BGSNote*>*)((char*)this + 0x130))->GetTileForData((BGSNote*&)pQuest))
            {
                Tile* pTile = ((fnv_0079b8e0::ListBoxS*)((char*)this + 0x130))
                                  ->ListBox_TESQuest_AddItem(
                                      pQuest, (const char*)((TESFullName*)((char*)pQuest + 0x30))->GetFullName(), 0, 0);
                pTile->Set(0xfaa, 0x17);
                pTile->Set(DAT_011da344, pQuest->GetCompleted() ? 128.0f : 255.0f, true);
                if (pQuest == (TESQuest*)fnv_0079b8e0::PlayerCharacter_GetActiveQuest((char*)fnv_0079b8e0::_g_thePlayer))
                    pTile->Set(DAT_011da348, 1);
            }
        }
    }
    ((fnv_0079b8e0::ListBoxS*)((char*)this + 0x1c0))->V8(fnv_0079b8e0::MapMenu_Quest_CompareForSorting);
    ((fnv_0079b8e0::ListBoxS*)((char*)this + 0x130))->V8(fnv_0079b8e0::MapMenu_Quest_CompareForSorting);
    ((fnv_0079b8e0::ListBoxS*)((char*)this + 0x130))->ListBox_TESQuest_SetEnabled(true);
    if (fnv_0079b8e0::PlayerCharacter_GetActiveQuest((char*)fnv_0079b8e0::_g_thePlayer))
    {
        Tile* pactiveQuestTile;
        {
            BGSNote* pactive = (BGSNote*)fnv_0079b8e0::PlayerCharacter_GetActiveQuest((char*)fnv_0079b8e0::_g_thePlayer);
            pactiveQuestTile = ((ListBox<BGSNote*>*)((char*)this + 0x130))->GetTileForData(pactive);
        }
        HandleMouseover(0x17, pactiveQuestTile);
        if (fnv_0079b8e0::_FUN_004b71d0())
        {
            fnv_0079b8e0::InterfaceManager_GetSingleton()->InterfaceManager_SetCurrentFocusTarget(reinterpret_cast<Tile*>(pactiveQuestTile), 0xfc3, 1);
            ((fnv_0079b8e0::ListBoxS*)((char*)this + 0x130))->V4();
        }
    }
    else
    {
        ((fnv_0079b8e0::ListBoxS*)((char*)this + 0x1c0))->ApplyObjectiveFilter(fnv_0079b8e0::MapMenu_IsQuestMapMenuSelectedQuest);
    }
}


struct FUN_004a0c90_shell
{
    unsigned int field0;
    unsigned int field1;
    unsigned int field2;
    unsigned int field3;
    unsigned int field4;
    unsigned int field5;
    unsigned int field6;
    unsigned int field7;
    unsigned int field8;
    void FUN_004a0c90(float);
};

extern FUN_004a0c90_shell DAT_011a9448;
extern double _DAT_01012060;

NiPoint3 __cdecl NiPoint3_TransformByMatrix3(NiPoint3 const&, float const*);
// The approved cell header lacks the original north-rotation accessor.
float __fastcall GetMapCellNorthRotation(TESObjectCELL*);

// @fnv 0x00555b10
// src: XBOX_PDB 0x00555b10
// pdb: TESObjectCELL::AdjustCoordForNorthRotation | TESObjectCELL.obj | retail, upstream name already matches, high
// pdb params: aStartCoord, aOutCoord, abClockwise
// pdb locals: frot, rotmat
void TESObjectCELL::AdjustCoordForNorthRotation(NiPoint3& aStartCoord, NiPoint3& aOutCoord, bool abClockwise)
{
    FUN_004a0c90_shell shell;
    float f = GetMapCellNorthRotation(this) * (abClockwise ? -1.0f : 1.0f);

    if (f != 0.0)
    {
        shell = DAT_011a9448;
        shell.FUN_004a0c90(f);
        aOutCoord = NiPoint3_TransformByMatrix3(aStartCoord, reinterpret_cast<float const*>(&shell));
    }
    else
    {
        aOutCoord = aStartCoord;
    }
}

extern SettingT_GameSettingCollection_ g_011cba0c;
extern SettingT_GameSettingCollection_ g_011cba88;
extern SettingT_GameSettingCollection_ g_011cbb04;
extern SettingT_GameSettingCollection_ g_011cbb2c;
extern SettingT_GameSettingCollection_ g_011cbb58;
extern SettingT_GameSettingCollection_ g_011cbbb0;
extern SettingT_GameSettingCollection_ g_011cbbd8;
extern SettingT_GameSettingCollection_ g_011cbbf0;
extern SettingT_GameSettingCollection_ g_011cbc08;
extern SettingT_GameSettingCollection_ g_011cbc40;
extern SettingT_GameSettingCollection_ g_011cbc60;
extern SettingT_GameSettingCollection_ g_011cbce4;
extern SettingT_GameSettingCollection_ g_011cbcfc;
extern SettingT_GameSettingCollection_ g_011cbd28;
extern SettingT_GameSettingCollection_ g_011cbd74;
extern SettingT_GameSettingCollection_ g_011cbd84;

// Looks up the positive and negative reputation indices and returns the title string from the 4x4 table of game settings.
// @fnv 0x00616710
// pdb: TESReputation::GetReputationTitle | TESReputation.obj | debug, call graph, high
// pdb locals: cPosIndex, cNegIndex, pRepTitles
const char* TESReputation::GetReputationName()
{
    char cPosIndex;
    char cNegIndex;
    SettingT_GameSettingCollection_* pRepTitles[4][4] = {{&g_011cbce4, &g_011cbd28, &g_011cbbb0, &g_011cbc08},
                                                         {&g_011cbd74, &g_011cbbf0, &g_011cbc60, &g_011cbb2c},
                                                         {&g_011cbc40, &g_011cba88, &g_011cbb58, &g_011cbbd8},
                                                         {&g_011cbcfc, &g_011cbd84, &g_011cbb04, &g_011cba0c}};

    cPosIndex = 0;
    cNegIndex = 0;
    cPosIndex = this->GetReputationRank(1);
    cNegIndex = this->GetReputationRank(0);
    return pRepTitles[cNegIndex][cPosIndex]->String();
}

struct S006949d0
{
    void* GetAt(int);
    char pad[8];
    int count;  // +0x8
    void BSSimpleArray_TeleportLink_1024_GetLast();
};

// @fnv 0x006cedb0
// src: XBOX_PDB 0x006cedb0
// pdb: BSSimpleArray<TeleportLink,1024>::GetLast | PathBuilder.obj | debug, call graph (shared callers), medium
void S006949d0::BSSimpleArray_TeleportLink_1024_GetLast()
{
    GetAt(count - 1);
}

extern signed char DAT_011da36e;
namespace fnv_0079b460 {
struct FUN_007a59a0_Host
{
    void ListBox_TESChallenge_SetEnabled(bool);
};

struct FUN_007a30e0_Host
{
    void ListBox_BGSNote_SetEnabled(bool);
};

struct FUN_007a5a30_Host
{
    void ListBox_BGSNote_SetVisible(bool);
};


extern SettingT_GameSettingCollection_ g_011d2a78;
extern SettingT_GameSettingCollection_ g_011d2d18;
extern MapMenu* _DAT_011da368;
using ::DAT_011da36e;

// @fnv 0x0079b460
// pdb: MapMenu::ToggleNotesChallengeMode | MapMenu.obj | retail, string-set bridge, high
// pdb params: bChange
// pdb locals: pchallengeText
}  // namespace fnv_0079b460

// src: XBOX_PDB 0x0079b460
void MapMenu::ToggleNotesChallengeMode(bool bChange)
{
    Tile* pchallengeText;

    if (bChange)
        DAT_011da36d = !DAT_011da36d;

    reinterpret_cast<fnv_0079b460::FUN_007a59a0_Host*>(reinterpret_cast<char*>(this) + 0x1f0)->ListBox_TESChallenge_SetEnabled(DAT_011da36d);
    reinterpret_cast<fnv_0079b460::FUN_007a5a30_Host*>(reinterpret_cast<char*>(this) + 0x1f0)->ListBox_BGSNote_SetVisible(DAT_011da36d);

    reinterpret_cast<fnv_0079b460::FUN_007a30e0_Host*>(reinterpret_cast<char*>(this) + 0x160)->ListBox_BGSNote_SetEnabled(!DAT_011da36d);
    reinterpret_cast<fnv_0079b460::FUN_007a5a30_Host*>(reinterpret_cast<char*>(this) + 0x160)->ListBox_BGSNote_SetVisible(!DAT_011da36d);

    (*reinterpret_cast<Tile**>(reinterpret_cast<char*>(this) + 0x5c))->Set(0xfa3, 1);

    if (bChange)
    {
        pchallengeText =
            (*reinterpret_cast<Tile**>(reinterpret_cast<char*>(this) + 0x5c))->GetNamedChild("MM_DataText");
        pchallengeText->Set(0xfc4, "", true);
    }

    if (DAT_011da36d)
    {
        (*reinterpret_cast<Tile**>(reinterpret_cast<char*>(fnv_0079b460::_DAT_011da368) + 0x70))
            ->Set(0xfc4, fnv_0079b460::g_011d2d18.String(), true);
        (*reinterpret_cast<Tile**>(reinterpret_cast<char*>(fnv_0079b460::_DAT_011da368) + 0x7c))->Set(0xfa3, 1);
        (*reinterpret_cast<Tile**>(reinterpret_cast<char*>(this) + 0x7c))
            ->Set(0xfc4, DAT_011a03e4[fnv_0079b460::DAT_011da36e]->String(), true);
    }
    else
    {
        (*reinterpret_cast<Tile**>(reinterpret_cast<char*>(fnv_0079b460::_DAT_011da368) + 0x70))
            ->Set(0xfc4, fnv_0079b460::g_011d2a78.String(), true);
        (*reinterpret_cast<Tile**>(reinterpret_cast<char*>(fnv_0079b460::_DAT_011da368) + 0x58))->Set(0xfaf, 1);
        (*reinterpret_cast<Tile**>(reinterpret_cast<char*>(fnv_0079b460::_DAT_011da368) + 0x7c))->Set(0xfa3, 0);
    }

    if (bChange)
        UpdateSelectedQuestMarkers();
}


int __fastcall GetChallengeFilterValue(TESChallenge*);

extern signed char DAT_011da36e;
namespace fnv_0079b720 {

extern int _DAT_011da368;
using ::DAT_011da36e;

// @fnv 0x0079b720
// src: XBOX_PDB 0x0079b720
// pdb: MapMenu::UpdateRadioList | MapMenu.obj | retail, object-file run extension, low
// pdb note: debug build links it to MapMenu::ChallengeFilterFunc
// pdb locals: inRangeStationList, pcurrStation, pstationTile
bool __cdecl MapMenu_ChallengeFilterFunc(TESChallenge* challenge)
{
    bool result = true;
    {
        int challengeType;

        if (_DAT_011da368 != 0)
        {
            if (challenge->GetUnlocked() != 0)
                result = true;
        }

        challengeType = challenge->GetChallengeType();

        if ((int)challenge->GetProgressValue() <= 0)
        {
            if (!HasChallengeDisplayFlag(challenge))
            {
                if (GetChallengeFilterValue(challenge) == 0)
                    return true;
            }
        }

        if (DAT_011da36e == 0)
        {
            if (challengeType == 2 || challengeType == 0 || challengeType == 1)
                return false;
        }

        if (DAT_011da36e == 1)
        {
            if (challengeType == 3 || challengeType == 8)
                return false;
        }

        if (DAT_011da36e == 2)
        {
            if (challengeType == 11 || challengeType == 10 || challengeType == 9 || challengeType == 6 ||
                challengeType == 5 || challengeType == 4 || challengeType == 12 || challengeType == 13)
                return false;
        }

        return result;
    }
}
}  // namespace fnv_0079b720

struct FUN_0079bd70_data
{
    Tile* pTile;
    MobileObject* pMobileObject;
};

int __cdecl BSstrcmp(char const*, char const*);

// @fnv 0x0079bd70
// pdb: MapMenu::RadioSortFunc | MapMenu.obj | retail, object-file run extension, low
// pdb params: apItem1, apItem2
// pdb locals: iresult
int __cdecl CompareMobileObjects(FUN_0079bd70_data* pFirst, FUN_0079bd70_data* pSecond)
{
    int result = 0;

    if (pFirst->pTile->GetFloat(DAT_011da344) == 255.0 && pFirst->pTile->GetFloat(DAT_011da344) != 255.0)
    {
        result = -1;
    }
    else if (pFirst->pTile->GetFloat(DAT_011da344) != 255.0 && pFirst->pTile->GetFloat(DAT_011da344) == 255.0)
    {
        result = 1;
    }
    else
    {
        result = BSstrcmp(pFirst->pMobileObject->GetFullName(), pSecond->pMobileObject->GetFullName());
    }

    return result;
}

extern double DAT_01075008;
extern double DAT_01075010;


// @fnv 0x0079c380
// pdb: MapMenu::WorldToMapCoord | MapMenu.obj | retail, call graph, high
// pdb params: aWorldCoord, apWorldspace
// pdb locals: MapCoord
MapPoint3 MapMenu::WorldToMapPosition(MapPoint3 aWorldCoord, TESWorldSpace* apWorldspace)
{
    MapPoint3 markerPosition;

    if (apWorldspace != 0 && *reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(this) + 0x80) == 0x21)
    {
        apWorldspace->AdjustMapMarkerCoord(reinterpret_cast<NiPoint3&>(aWorldCoord), false);
    }

    markerPosition.x = (aWorldCoord.x - *reinterpret_cast<float*>(reinterpret_cast<unsigned char*>(this) + 0xe8)) /
                       (*reinterpret_cast<float*>(reinterpret_cast<unsigned char*>(this) + 0xf0) -
                        *reinterpret_cast<float*>(reinterpret_cast<unsigned char*>(this) + 0xe8));

    markerPosition.y = (aWorldCoord.y - *reinterpret_cast<float*>(reinterpret_cast<unsigned char*>(this) + 0xec)) /
                       (*reinterpret_cast<float*>(reinterpret_cast<unsigned char*>(this) + 0xf4) -
                        *reinterpret_cast<float*>(reinterpret_cast<unsigned char*>(this) + 0xec));

    markerPosition.z = 0.0f;

    if (*reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(this) + 0x80) == 0x21)
    {
        markerPosition.x = markerPosition.x * DAT_01075010 + DAT_01075008;
        markerPosition.y = markerPosition.y * DAT_01075010 + DAT_01075008;
    }

    return markerPosition;
}

struct FUN_007a86b0_Item
{
    char data[8];
};

struct FUN_007a63b0_holder
{
    void BSSimpleArray_BSStringT_char_1024_DestructItems(FUN_007a86b0_Item*, unsigned int);
};

struct FUN_006f3170_Class
{
    bool BSSimpleArray_HasSufficientCapacity(void);
};

struct FUN_00869600_Class
{
    unsigned int BSSimpleArray_GetOptimalCapacity(void);
};

struct FUN_006c8a30_Class
{
    void FUN_006a8500(void);
};

struct FUN_00692480
{
    virtual void FUN_00692480_dummy(void);
    virtual FUN_007a86b0_Item* FUN_00692480_alloc(unsigned int);

    void Method(char*, char*, unsigned int);
};

typedef BSSimpleArray<FUN_007a86b0_Item, 1024> FUN_007a1b10_shell;


// @fnv 0x007a1b10
template <> void BSSimpleArray<FUN_007a86b0_Item, 1024>::RemoveAt(unsigned int aiIndex, bool abShrink)
{
    unsigned int inewSize;
    FUN_007a86b0_Item* pnewBuffer;

    if (abShrink && reinterpret_cast<FUN_006f3170_Class*>(this)->BSSimpleArray_HasSufficientCapacity())
    {
        inewSize = reinterpret_cast<FUN_00869600_Class*>(this)->BSSimpleArray_GetOptimalCapacity();
        pnewBuffer = this->_Allocate(inewSize);

        reinterpret_cast<FUN_00692480*>(this)->Method(reinterpret_cast<char*>(pnewBuffer),
                                                      reinterpret_cast<char*>(this->pBuffer), aiIndex);

        reinterpret_cast<FUN_007a63b0_holder*>(this)->BSSimpleArray_BSStringT_char_1024_DestructItems(this->pBuffer + aiIndex, 1);

        reinterpret_cast<FUN_00692480*>(this)->Method(reinterpret_cast<char*>(pnewBuffer + aiIndex),
                                                      reinterpret_cast<char*>(this->pBuffer + aiIndex + 1),
                                                      this->iSize - 1);

        reinterpret_cast<FUN_006c8a30_Class*>(this)->FUN_006a8500();
        this->pBuffer = pnewBuffer;
        this->SimpleArrayStorage = inewSize;
    }
    else
    {
        reinterpret_cast<FUN_007a63b0_holder*>(this)->BSSimpleArray_BSStringT_char_1024_DestructItems(this->pBuffer + aiIndex, 1);

        reinterpret_cast<FUN_00692480*>(this)->Method(reinterpret_cast<char*>(this->pBuffer + aiIndex),
                                                      reinterpret_cast<char*>(this->pBuffer + aiIndex + 1),
                                                      this->iSize - aiIndex - 1);
    }

    this->iSize = this->iSize - 1;
}

struct FUN_007a4c50_shell
{
    void* fields[3];
    Tile* m_pListTile;
    void SetEnabledTrait(bool);
};

// Sets the _enabled trait on the Tile to abVal using the cached trait index.
// @fnv 0x007a4c50
// pdb: ListBox<BGSQuestObjective *>::SetEnabled | MapMenu.obj | retail, call graph, high
// pdb params: abVal
void FUN_007a4c50_shell::SetEnabledTrait(bool abVal)
{
    static int enabledTrait = GetTileValueID("_enabled", -1);
    m_pListTile->Set(enabledTrait, abVal);
}

// @fnv 0x007a6a50
// pdb: ListBox<BGSNote *>::NumUnfiltered | MapMenu.obj | retail, call graph (shared callers), high
unsigned int VATSMenu::GetUnfilteredCount()
{
    static int numFiltered = GetTileValueID("_num_filtered", -1);
    return GetSelectedTargetIndex() - (unsigned int)reinterpret_cast<Tile*>(xTemplates.m_pkNext)->GetFloat(numFiltered);
}



struct FNVEmitter;
struct FNVLinkedNode
{
    FNVEmitter** FUN_006815c0();
    FNVLinkedNode* FUN_00726070();
};
struct FNVLinkedList
{
    FNVLinkedNode* TESDataHandler_GetWorldSpaceList();
};
extern FNVLinkedList* DAT_011c3f2c;
struct FNVElement
{
    int data0;
    int data4;
    FNVElement();
};
struct FNVEmitter
{
    FNVEmitter* FUN_00586390(int aeFlags);
    void GetCurrentCellMarkerDataRefs(FNVElement* element);
    FNVElement* TESWorldSpace_BuildMapMarkerList(bool abLocalOnly);
};

// Returns an existing element from the type-2 emitter when not creating new, otherwise allocates one, registers it, and propagates it to linked emitters.
// @fnv 0x005882a0
// src: XBOX_RETAIL_PDB 0x005882a0
// pdb: TESWorldSpace::BuildMapMarkerList | TESWorldSpace.obj | retail, call graph (shared callers), high
// pdb params: abLocalOnly
// pdb locals: pretlist, plist, pworld
FNVElement* FNVEmitter::TESWorldSpace_BuildMapMarkerList(bool abLocalOnly)
{
    FNVElement* result = 0;
    if (FUN_00586390(2) && !abLocalOnly)
    {
        result = FUN_00586390(2)->TESWorldSpace_BuildMapMarkerList(false);
    }
    else
    {
        result = new FNVElement;
        GetCurrentCellMarkerDataRefs(result);
        if (!abLocalOnly)
        {
            FNVLinkedNode* node = DAT_011c3f2c->TESDataHandler_GetWorldSpaceList();
            while (node)
            {
                FNVEmitter* emitter = *node->FUN_006815c0();
                if (emitter && emitter->FUN_00586390(2) == this)
                {
                    emitter->GetCurrentCellMarkerDataRefs(result);
                }
                node = node->FUN_00726070();
            }
        }
    }
    return result;
}

struct HandlerRegistration
{
    unsigned int id;
    unsigned int status;
    void* handler;
    HandlerRegistration* next;
    ~HandlerRegistration();
};
struct HandlerArgument
{
    unsigned int type;
    unsigned int data;
    unsigned int flags;
    HandlerArgument(int value);
    ~HandlerArgument();
};
struct QueueOwner
{
    unsigned int state;
    unsigned int capacity;
    unsigned int flags;
    HandlerRegistration* first;
    void __thiscall FUN_00418900(const HandlerArgument& argument);
    void __thiscall ClearQueue();
};
// Deletes every node in the linked list, nulling each node's next pointer, then calls FUN_00418900 with a HandlerArgument(0).
// @fnv 0x0076b7a0
// pdb: HackingMenu::GridRow::GetMaxTally | HackingMenu.obj | retail, object-file run extension, low
// pdb note: debug build links it to BSSimpleList<BSSoundHandle>::AddHead
// pdb locals: ucMaxTally, TALLY_SIZE, ucTally, col, i
void QueueOwner::ClearQueue()
{
    while (first != 0)
    {
        HandlerRegistration* next = first->next;
        first->next = 0;
        delete first;
        first = next;
    }
    FUN_00418900(HandlerArgument(0));
}

// @fnv 0x00796a80
// pdb: MapMenu::~MapMenu | MapMenu.obj | retail, upstream name already matches, high
MapMenu::~MapMenu()
{
    DAT_011da368 = 0;
}

class B799100SpellList
{
  public:
    bool FUN_00680c30(void* apActionRef);
};

class B799100ActiveEffect
{
  public:
    void* GetSpell(int abAllowPickUpActor, int iUnk2);
    B799100SpellList* GetSpellList();
};

class B799100EffectNode
{
  public:
    B799100ActiveEffect** GetItem();
    B799100EffectNode* GetNext();
};

class B799100MagicTarget
{
  public:
    bool FUN_005a5dc0();
    B799100EffectNode* GetActiveEffectList();
};

class B799100State
{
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
    int unkAC;
    int unkB0;
    int unkB4;
    int unkB8;
    int unkBC;
    int unkC0;
    int unkC4;
    int unkC8;
    int unkCC;
    B799100ActiveEffect* m_pkFoundEffect;
};

extern B799100State* g_pkB799100State;

// @fnv 0x00799100
// src: XBOX_PDB 0x00799100
// pdb: MapMenu::FindQuestObjectiveTargetFunc | MapMenu.obj | retail, upstream name already matches, high
// pdb params: apTile, apObjective
// pdb locals: ptargetObj, ptarget
void __cdecl MapMenu_FindQuestObjectiveTargetFunc(void* apTile, B799100MagicTarget* apObjective)
{
    if (!g_pkB799100State->m_pkFoundEffect && apObjective && !apObjective->FUN_005a5dc0())
    {
        for (B799100EffectNode* pkIter = apObjective->GetActiveEffectList();
             !g_pkB799100State->m_pkFoundEffect && pkIter && *pkIter->GetItem(); pkIter = pkIter->GetNext())
        {
            B799100ActiveEffect* pkEffect = *pkIter->GetItem();
            if (pkEffect->GetSpellList()->FUN_00680c30(pkEffect->GetSpell(0, 0)))
                g_pkB799100State->m_pkFoundEffect = pkEffect;
        }
    }
}

class B79B820SoundFile
{
  public:
    const char* GetSoundFile() const;
};

struct B79B820Form
{
    int unk00;
    int unk04;
    int unk08;
    int unk0C;
    int unk10;
    int unk14;
    B79B820SoundFile m_kSoundFile;
};

struct B79B820Item
{
    Tile* m_pkTile;
    B79B820Form* m_pkForm;
};

extern int g_iB79B820ValueTrait;

int __cdecl BSstrcmp(const char* pcA, const char* pcB);

// Compares two items by a tile float value (128/255 ordering) or, otherwise, by their sound file names via FUN_00408b20.
// @fnv 0x0079b820
// pdb: MapMenu::ChallengeSortFunc | MapMenu.obj | debug, object-file run extension, low
// pdb params: apItem1, apItem2
// pdb locals: falpha2, falpha1, iresult
int __cdecl CompareItems(B79B820Item* pkA, B79B820Item* pkB)
{
    int iResult = 0;
    float fA5 = pkA->m_pkTile->GetFloat(g_iB79B820ValueTrait);
    float fB5 = pkB->m_pkTile->GetFloat(g_iB79B820ValueTrait);
    if (fA5 == 128.0 && fB5 == 255.0)
        iResult = 1;
    else if (fA5 == 255.0 && fB5 == 128.0)
        iResult = -1;
    else
        iResult = BSstrcmp(pkA->m_pkForm->m_kSoundFile.GetSoundFile(), pkB->m_pkForm->m_kSoundFile.GetSoundFile());
    return iResult;
}

extern double DAT_0102e430;
extern double DAT_0101e568;

// Compares two objects by a value at DAT_011da344, falling back to the value at 0xfac, returning -1, 0 or 1.
// @fnv 0x0079bc90
// src: COMMUNITY 0x0079bc90
// pdb: MapMenu::QuestSortFunc | MapMenu.obj | retail, object-file run extension, low
// pdb note: debug build links it to MapMenu::QuestObjectiveSortFunc
// pdb params: apItem1, apItem2
// pdb locals: falpha2, falpha1, iresult, findex1, findex2
int __cdecl MapMenu_Quest_CompareForSorting(Tile** apFirst, Tile** apSecond)
{
    int result2 = 0;
    float f3 = (*apFirst)->FUN_00a011b0(DAT_011da344);
    float f2 = (*apSecond)->FUN_00a011b0(DAT_011da344);
    if (f3 == DAT_0102e430 && f2 == DAT_0101e568)
    {
        result2 = 1;
    }
    else if (f3 == DAT_0101e568 && f2 == DAT_0102e430)
    {
        result2 = -1;
    }
    else
    {
        float g1 = (*apFirst)->FUN_00a011b0(0xfac);
        float g3 = (*apSecond)->FUN_00a011b0(0xfac);
        if (g1 < g3)
        {
            result2 = -1;
        }
        else if (g1 > g3)
        {
            result2 = 1;
        }
    }
    return result2;
}

extern const double DAT_01075020;
extern const double DAT_01075018;


// @fnv 0x0079c450
// src: XBOX_RETAIL_PDB 0x0079c450
// pdb: MapMenu::MapToWorldCoord | MapMenu.obj | retail, object-file run extension, high
// pdb params: aMapCoord, apWorldspace
// pdb locals: ScaledMapCoord, WorldCoord
MapPoint3 MapMenu::MapToWorldCoord(MapPoint3 aMapCoord, TESWorldSpace* apWorldspace)
{
    MapPoint3 pos = aMapCoord;
    MapPoint3 result;

    if (*(int*)((char*)this + 0x80) == 0x21)
    {
        pos.x = (float)(pos.x * DAT_01075020 - DAT_01075018);
        pos.y = (float)(pos.y * DAT_01075020 - DAT_01075018);
    }

    result.x = (MapSECorner.x - MapNWCorner.x) * pos.x + MapNWCorner.x;
    result.y = (MapSECorner.y - MapNWCorner.y) * pos.y + MapNWCorner.y;
    result.z = 0.0f;

    if (apWorldspace != 0 && *(int*)((char*)this + 0x80) == 0x21)
    {
        apWorldspace->AdjustMapMarkerCoord(reinterpret_cast<NiPoint3&>(result), true);
    }

    return result;
}

struct FUN_007a1ac0_Entry
{
    unsigned int unk00;
    unsigned int unk04;
    void CallAndReturnSelf(BSStringT<char>& arString);
};

struct FUN_007a1ac0_cls
{
    unsigned int unk00;
    FUN_007a1ac0_Entry* m_04;
    unsigned int BSSimpleArray_NiPoint2_1024_AddUninitialized();
    void ConstructElements(FUN_007a1ac0_Entry* p, int flag);
    unsigned int BSSimpleArray_BSStringT_char_1024_Add(BSStringT<char>& s);
};

// Gets an index, marks the entry at m_04[idx] with flag 1, stores s into that entry, and returns the index.
// @fnv 0x007a1ac0
// src: COMMUNITY 0x007a1ac0
// pdb: BSSimpleArray<BSStringT<char>,1024>::Add | MapMenu.obj | debug, object-file run extension, low
// pdb params: aValue
// pdb locals: iindex
unsigned int FUN_007a1ac0_cls::BSSimpleArray_BSStringT_char_1024_Add(BSStringT<char>& aString)
{
    unsigned int uiIndex = BSSimpleArray_NiPoint2_1024_AddUninitialized();
    ConstructElements(&m_04[uiIndex], 1);
    m_04[uiIndex].CallAndReturnSelf(aString);
    return uiIndex;
}

struct SpawnedSub
{
    ~SpawnedSub();
};

void __cdecl SpawnedFree(void* apLB);

struct FUN_007a1d60_cls
{
    virtual ~FUN_007a1d60_cls();
    void Cleanup();
    SpawnedSub m_04;
};

// Runs Cleanup, then frees the object with SpawnedFree.
// @fnv 0x007a1d60
// pdb: ListBox<TESQuest *>::~ListBox<TESQuest *> | MapMenu.obj | debug, call graph (shared callers), medium
FUN_007a1d60_cls::~FUN_007a1d60_cls()
{
    Cleanup();
    SpawnedFree(this);
}

struct LBValue
{
    void RemoveFromReactions();
    void Tile_Value_AddRefValueAction(int, Tile*, int);
    void AppendFloatAction(int, float);
    void Tile_Value_SetFloat(int);
};

struct LBTile
{
    Menu* GetMenu();
    LBValue* FindTraitValue(int);
    float FUN_00a011b0(int);
};

struct LBMenu
{
    Tile* FUN_00a1ddb0(LBTile*, const char*, int);
};

int __cdecl Tile_AddUserTrait(const char*, int);
extern const char _kListBoxNumFiltered[];
extern double _gModifierZero;

struct LBItem
{
    Tile* tile;
    int object;
    char isFilteredOut;
    LBItem(Tile* t, int* o);
};

struct LBList
{
    LBItem* item;
    LBList* next;
    void BSSimpleList_ActiveEffect_Insert(LBItem*, int (*)(LBItem*, LBItem*));
    void AddTail(LBItem* const&);
};

struct LBox
{
    virtual void vfn_00();
    LBList list;
    LBTile* parentTile;
    Tile* selected;
    Tile* scrollBar;
    const char* templateName;
    unsigned short itemCount;
    bool ListBox_unsigned_int_GetFlag(unsigned int);
    int* ListBox_TESChallenge_Synchronize();
    void AccumulateTileHeight(Tile*);
    void ListBox_TESChallenge_SetTotalListHeight();
    int GetRaceCount();
    Tile* AddItem(int item, const char* text, int (*sortFunc)(LBItem*, LBItem*), const char* altTemplate);
};

// @fnv 0x007a5230
// pdb: ListBox<TESChallenge *>::AddItem | MapMenu.obj | debug, object-file run extension, low
// pdb params: aAssociatedData, apcItemString, apCompareFn, apcTemplateName
// pdb locals: pnew, pheight
Tile* LBox::AddItem(int item, const char* text, int (*sortFunc)(LBItem*, LBItem*), const char* altTemplate)
{
    if (parentTile && (templateName || altTemplate))
    {
        Tile* newTile =
            ((LBMenu*)parentTile->GetMenu())->FUN_00a1ddb0(parentTile, altTemplate ? altTemplate : templateName, 0);
        if (!newTile->GetValue(0xfaa))
            newTile->Set(0xfaa, -1);
        if (text)
            newTile->Set(0xfc4, text, true);
        if (sortFunc)
        {
            list.BSSimpleList_ActiveEffect_Insert(new LBItem(newTile, &item), sortFunc);
            if (ListBox_unsigned_int_GetFlag(0))
                ListBox_TESChallenge_Synchronize();
        }
        else
        {
            list.AddTail(new LBItem(newTile, &item));
            if (ListBox_unsigned_int_GetFlag(0))
            {
                AccumulateTileHeight(newTile);
                ListBox_TESChallenge_SetTotalListHeight();
            }
            newTile->Set(0xfac, itemCount++);
        }
        if (GetRaceCount() == 1)
        {
            if (parentTile->FUN_00a011b0(Tile_AddUserTrait(_kListBoxNumFiltered, -1)) > _gModifierZero)
            {
                LBValue* value = parentTile->FindTraitValue(0xfb0);
                value->RemoveFromReactions();
                value->Tile_Value_AddRefValueAction(0x7d0, newTile, 0xfb0);
                value->AppendFloatAction(0x7d3, parentTile->FUN_00a011b0(Tile_AddUserTrait(_kListBoxNumFiltered, -1)));
                value->Tile_Value_SetFloat(0);
            }
        }
        return newTile;
    }
    else
    {
        return 0;
    }
}

int __cdecl Tile_AddUserTrait(const char* pcName, int iDefault);



HighlightTile_mapmenu* __cdecl Tile_GetTileByName(Tile* apTarget, const char* apName);

// This alternate highlight routine is absent from the shared method declarations.
class MapHighlightList : public HighlightList_mapmenu
{
public:
    void UpdateHighlightBox();
};

// Updates the container highlight traits and toggles its box edges for the selected tile.
// @fnv 0x007a6c80
// pdb: ListBox<BGSNote *>::UpdateHighlightBoxPos | MapMenu.obj | retail, call graph, high
// pdb locals: phighlightY, pselectedHeight, hlBox, tmp
void MapHighlightList::UpdateHighlightBox()
{
    static int iHighlightY = Tile_AddUserTrait("_highlight_y", -1);
    static int iSelectedHeight = Tile_AddUserTrait("_selected_height", -1);

    if (container)
    {
        if (selected)
        {
            HighlightValue_mapmenu* pHighlightY = (HighlightValue_mapmenu*)container->GetValue(iHighlightY);
            HighlightValue_mapmenu* pSelectedHeight = (HighlightValue_mapmenu*)container->GetValue(iSelectedHeight);
            pHighlightY->Tile_Value_AddRefValueAction(2000, selected, 0xfa2);
            pHighlightY->Tile_Value_SetFloat(0);
            pSelectedHeight->Tile_Value_AddRefValueAction(2000, selected, 0xfb0);
            pSelectedHeight->Tile_Value_SetFloat(0);
            if (((HighlightTile_mapmenu*)selected)->GetSpeechChallengeFailure())
            {
                HighlightTile_mapmenu* pBox = Tile_GetTileByName(container, "lb_highlight_box");
                if (pBox)
                {
                    HighlightTile_mapmenu* pSide = pBox->Tile_GetChildByName("top");
                    if (pSide)
                    {
                        pSide->SetSpeechChallengeFailure_0071aa60(true);
                        pSide->Tile_SetChangeFlag(8);
                        pSide = pBox->Tile_GetChildByName("bottom");
                        pSide->SetSpeechChallengeFailure_0071aa60(true);
                        pSide->Tile_SetChangeFlag(8);
                        pSide = pBox->Tile_GetChildByName("left");
                        pSide->SetSpeechChallengeFailure_0071aa60(true);
                        pSide->Tile_SetChangeFlag(8);
                        pSide = pBox->Tile_GetChildByName("right");
                        pSide->SetSpeechChallengeFailure_0071aa60(true);
                        pSide->Tile_SetChangeFlag(8);
                    }
                    pBox->SetSpeechChallengeFailure_0071aa60(true);
                    pBox->Tile_SetChangeFlag(8);
                }
            }
            else
            {
                HighlightTile_mapmenu* pBox = Tile_GetTileByName(container, "lb_highlight_box");
                if (pBox)
                {
                    HighlightTile_mapmenu* pSide = pBox->Tile_GetChildByName("top");
                    if (pSide)
                    {
                        pSide->SetSpeechChallengeFailure_0071aa60(false);
                        pSide->Tile_SetChangeFlag(8);
                        pSide = pBox->Tile_GetChildByName("bottom");
                        pSide->SetSpeechChallengeFailure_0071aa60(false);
                        pSide->Tile_SetChangeFlag(8);
                        pSide = pBox->Tile_GetChildByName("left");
                        pSide->SetSpeechChallengeFailure_0071aa60(false);
                        pSide->Tile_SetChangeFlag(8);
                        pSide = pBox->Tile_GetChildByName("right");
                        pSide->SetSpeechChallengeFailure_0071aa60(false);
                        pSide->Tile_SetChangeFlag(8);
                    }
                    pBox->SetSpeechChallengeFailure_0071aa60(false);
                    pBox->Tile_SetChangeFlag(8);
                }
            }
        }
        else
        {
            container->Set(iHighlightY, -1);
            container->Set(iSelectedHeight, 0);
        }
    }
}

float FUN_004e4430(float);
int BSMAX_00647b70(int, int);

struct ScrollListHost
{
    int unk00;
    int unk04;
    int unk08;
    Tile* pListTile;
    int unk10;
    Tile* pCountTile;
    int unk18;
    int unk1c;
    float fTotalHeight;
    unsigned int GetItemCount();
    void ListBox_BGSNote_SetTotalListHeight();
};

// Computes a scroll count from the list tile's float value and total height, sets _scroll_delta on the list tile and _number_of_items on the count tile.
// @fnv 0x007a7080
// src: XBOX_PDB 0x007a7080
// pdb: ListBox<BGSNote *>::SetTotalListHeight | MapMenu.obj | retail, call graph, high
// pdb locals: inumPages, flistHeight
void ScrollListHost::ListBox_BGSNote_SetTotalListHeight()
{
    if (pListTile)
    {
        float m_fGlyphExtent = pListTile->GetFloat(0xfb0);
        int iCount = 1;
        if (fTotalHeight > 0.0 && m_fGlyphExtent > 0.0)
        {
            if (fTotalHeight > m_fGlyphExtent)
            {
                iCount =
                    BSMAX_00647b70((int)FUN_004e4430(GetItemCount() * (fTotalHeight - m_fGlyphExtent) / fTotalHeight) + 1, 2);
            }
            if (iCount > 1)
            {
                pListTile->Set(Tile::GetTraitID("_scroll_delta"), (fTotalHeight - m_fGlyphExtent) / (iCount - 1), true);
            }
        }
        if (pCountTile)
        {
            pCountTile->Set(Tile::GetTraitID("_number_of_items"), iCount);
        }
    }
}

struct EntryTarget
{
    void Notify(int id, unsigned int value);
};

struct EntryItem
{
    EntryTarget* target;
    unsigned int unk04;
    unsigned char flag;
};

struct EntryNode
{
    EntryItem* item;
    EntryNode* next;

    EntryItem*& GetItem();
    EntryNode* GetNext();
};

struct FUN_007a78e0_cls
{
    int unk00;
    EntryNode m_kNode;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned short m_1c;
    float m_20;

    void Notify2(EntryTarget* apNewTile);
    void Finish1();
    void Finish2();
    void ListBox_BGSQuestObjective_Synchronize();
};

// Resets m_1c and m_20, then for each entry with flag 0 notifies its target with 0xfac and an incrementing count, calls Notify2, then Finish1 and Finish2.
// @fnv 0x007a78e0
// src: XBOX_RETAIL_PDB 0x007a78e0
// pdb: ListBox<BGSQuestObjective *>::Synchronize | MapMenu.obj | retail, call graph, high
// pdb locals: pnode
void FUN_007a78e0_cls::ListBox_BGSQuestObjective_Synchronize()
{
    m_1c = 0;
    m_20 = 0.0f;
    for (EntryNode* pNode = this ? &m_kNode : 0; pNode != 0 && pNode->GetItem() != 0; pNode = pNode->GetNext())
    {
        if (pNode->GetItem()->flag == 0)
        {
            pNode->GetItem()->target->Notify(0xfac, m_1c++);
            Notify2(pNode->GetItem()->target);
        }
    }
    Finish1();
    Finish2();
}

extern double _DAT_01012060;
float __cdecl FUN_004e4430(float);
int __cdecl BSMAX_00647b70(int, int);

struct ListScrollHost
{
    int unk00;
    int unk04;
    int unk08;
    Tile* scrollBar;
    int unk10;
    Tile* itemCountTile;
    int unk18;
    int unk1c;
    float visibleHeight;
    unsigned int GetItemCount();
    void ListBox_TESChallenge_SetTotalListHeight();
};

// @fnv 0x007a8580
// src: XBOX_PDB 0x007a8580
// pdb: ListBox<TESChallenge *>::SetTotalListHeight | MapMenu.obj | retail, call graph, high
// pdb locals: inumPages, flistHeight
void ListScrollHost::ListBox_TESChallenge_SetTotalListHeight()
{
    if (scrollBar)
    {
        float fValue = scrollBar->GetFloat(0xfb0);
        int iVisibleItemCount = 1;
        if (visibleHeight > _DAT_01012060 && fValue > _DAT_01012060)
        {
            if (visibleHeight > fValue)
            {
                iVisibleItemCount =
                    BSMAX_00647b70((int)FUN_004e4430(GetItemCount() * (visibleHeight - fValue) / visibleHeight) + 1, 2);
            }
            if (iVisibleItemCount > 1)
            {
                scrollBar->Set(Tile::GetTraitID("_scroll_delta"), (visibleHeight - fValue) / (iVisibleItemCount - 1),
                               true);
            }
        }
        if (itemCountTile)
        {
            itemCountTile->Set(Tile::GetTraitID("_number_of_items"), iVisibleItemCount);
        }
    }
}

void __cdecl FUN_007a1490();

template <> void ListBox<BGSQuestObjective*>::ClearSelection(bool);
template <> void ListBox<BGSNote*>::ClearSelection(bool);

// Loads map_menu.xml, stores the resulting MapMenu in DAT_011da368, initializes its marker lists and tiles, and returns the menu tile or 0 on failure.
// @fnv 0x00796b90
// src: XBOX_PDB 0x00796b90
// pdb: MapMenu::Create | MapMenu.obj | retail, upstream name already matches, high
// pdb locals: pin, ptile, pold_menu_tile, pavObj, ptsp
Tile* __cdecl MapMenu_Create()
{
    InterfaceManager* interfaceManager = InterfaceManager_GetSingleton();
    Menu* oldMenu = Tile::FindMenuById(0x3ff);
    if (oldMenu)
    {
        delete oldMenu;
    }
    Tile* menuTile = interfaceManager->CombatController_GetCombatState()->ReadFile("Data\\Menus\\Main\\map_menu.xml");
    DAT_011da368 = (MapMenu*)menuTile->GetMenu();
    Menu::RemoveFromXMLArchive("Data\\Menus\\Main\\map_menu.xml", DAT_011da368);
    if (DAT_011da368 && DAT_011da368->GetClass() == 0x3ff)
    {
        DAT_011da368->Menu_SetRenderedMenu();
        DAT_011da368->Menu::SetTileMenu((TileMenu*)menuTile, false);
        DAT_011da368 = DAT_011da368;
        if (!DAT_011da368->HasNoZeroEntries())
        {
            Warning("MENUS: Map Menu Creation Failed... Are your menu and art resources up to date?");
            return 0;
        }
        if (menuTile->GetFloat(0xfa7) == 6006.0 || menuTile->GetFloat(0xfa7) == 102.0)
            menuTile->Set(0xfad, Tile::GetInterfaceScale(), true);
        InterfaceManager_GetSingleton()->kTutorialManager.ShowMessage(0x1a, MapMenu_GetClassStatic(), 0x200);
        MapInterface::Interface_InitializeTabline(DAT_011da368->m_pTiles[17], 0x20, DAT_011d38ac.String(), DAT_011d204c.String(),
                                        DAT_011d5020.String(), DAT_011d28a4.String(), DAT_011d4aec.String(), 0);
        DAT_011da368->lbQuestsList.Initialize(DAT_011da368->m_pTiles[7], "MM_ListMarkerTemplate");
        DAT_011da368->lbQuestsList.ClearSelection(false);
        DAT_011da368->lbQuestObjectivesList.Initialize(DAT_011da368->m_pTiles[15], "MM_ListMarkerTemplate");
        DAT_011da368->lbQuestObjectivesList.ClearSelection(false);
        DAT_011da368->lbNotesList.Initialize(DAT_011da368->m_pTiles[8], "MM_ListMarkerTemplate");
        DAT_011da368->lbNotesList.ClearSelection(false);
        DAT_011da368->lbChallengeList.Initialize(DAT_011da368->m_pTiles[19], "MM_ListMarkerTemplate");
        DAT_011da368->lbRadioStationsList.Initialize(DAT_011da368->m_pTiles[10], "MM_ListMarkerTemplate");
        NiAVObject* object = DAT_011da368->m_pTiles[16]->GetModel_0056c7f0()
                                 ? DAT_011da368->m_pTiles[16]->GetModel_0056c7f0()->NiNode_GetAtChecked(0)
                                 : 0;
        TileShaderProperty* property = object ? (TileShaderProperty*)object->GetProperty(NiShadeProperty_GetType()) : 0;
        if (property)
            property->FUN_007700d0(true);
        DAT_011da368->m_pTiles[6]->Set(Tile_AddUserTrait("_Title", -1), "", true);
        DAT_011da368->m_pTiles[5]->SetFlag8000(true);
        DAT_011da368->m_pTiles[3]->SetFlag8000(true);
        FUN_007a1490();
        DAT_011da368->Menu::SetMenuVisibility(true);
        return menuTile;
    }
    else if (DAT_011da368 && DAT_011da368->FUN_00726070())
    {
        delete DAT_011da368;
    }
    return 0;
}

char __cdecl ConsumeByteAtE4();
void __cdecl MapMenu_StartFastTravel();
struct MenuInterfaceCalls
{
    void HandleCallbackOrStore(void(__cdecl*)());
    float InterfaceManager_GetPipboyMouseX(bool);
    float GetScaledValue(bool);
};

// @fnv 0x00798710
// src: COMMUNITY 0x00798710
// pdb: MapMenu::FastTravelCallback | MapMenu.obj | debug, object-file gap fill, medium
void __cdecl OnPCFastTravel()
{
    if (!ConsumeByteAtE4())
    {
        ((MenuInterfaceCalls*)InterfaceManager_GetSingleton())->HandleCallbackOrStore(MapMenu_StartFastTravel);
    }
    else
    {
        DAT_011da368->pFastTravelMarker = 0;
    }
    if (!InterfaceManager_Has360Controller())
    {
        ((Tile*)DAT_011da368->m_pTiles[6])
            ->Tile_Set(4001, ((MenuInterfaceCalls*)InterfaceManager_GetSingleton())->InterfaceManager_GetPipboyMouseX(true) -
                                     ((A7d*)DAT_011da368->m_pTiles[6]->GetParent())->GetTotalFloat() -
                                     ((Tile*)DAT_011da368->m_pTiles[6])->FUN_00a011b0(4017) / 2.0);
        ((Tile*)DAT_011da368->m_pTiles[6])
            ->Tile_Set(4002, ((MenuInterfaceCalls*)InterfaceManager_GetSingleton())->GetScaledValue(true) -
                                     ((C7d*)DAT_011da368->m_pTiles[6]->GetParent())->GetAccumulatedFloat() -
                                     ((Tile*)DAT_011da368->m_pTiles[6])->FUN_00a011b0(4016) / 2.0);
    }
    DAT_011da368->m_pTiles[6]->Set(4003, 1);
}

char ConsumeByteAtE4();

struct MapMenuMarkerCalls : public MapMenu
{
    void MapMenu_DeletePlayerMarker();
    void MapMenu_CreatePlayerMarker();
};

struct PlayerMarkerCalls : public PlayerCharacter
{
    void PlaceMarker(MapPoint3 aLocation, TESForm* apSpace);
    void PlayerCharacter_RemovePlayerMapMarker();
};

// Reads a mode, updates the player/map marker accordingly, resets the marker position, and repositions the marker element unless a condition holds.
// @fnv 0x00798840
// src: COMMUNITY 0x00798840
// pdb: MapMenu::SetPlayerMarkerCallback | MapMenu.obj | retail, upstream name already matches, high
// pdb locals: cresult
void MapMenu_SetPlayerMarkerCallback()
{
    char cMode = ConsumeByteAtE4();
    switch (cMode)
    {
    case 0:
    case 3:
        ((PlayerMarkerCalls*)g_thePlayer)
            ->PlaceMarker(reinterpret_cast<MapPoint3&>(DAT_011da368->PlayerMarkerPos), DAT_011da368->PlayerMarkerSpace);
        if (cMode == 0)
            ((MapMenuMarkerCalls*)DAT_011da368)->MapMenu_DeletePlayerMarker();
        ((MapMenuMarkerCalls*)DAT_011da368)->MapMenu_CreatePlayerMarker();
        break;
    case 1:
        ((PlayerMarkerCalls*)g_thePlayer)->PlayerCharacter_RemovePlayerMapMarker();
        ((MapMenuMarkerCalls*)DAT_011da368)->MapMenu_DeletePlayerMarker();
        break;
    }
    reinterpret_cast<MapPoint3&>(DAT_011da368->PlayerMarkerPos) = MapPoint3::ZERO;
    DAT_011da368->PlayerMarkerSpace = 0;
    if (!InterfaceManager_Has360Controller())
    {
        DAT_011da368->m_pTiles[6]->Set(0xfa1,
                                       (float)(InterfaceManager_GetSingleton()->InterfaceManager_GetPipboyMouseX() -
                                               DAT_011da368->m_pTiles[6]->GetParent()->GetScreenX() -
                                               DAT_011da368->m_pTiles[6]->GetFloat(0xfb1) / 2.0),
                                       true);
        DAT_011da368->m_pTiles[6]->Set(0xfa2,
                                       (float)(InterfaceManager_GetSingleton()->GetScaledValue() -
                                               DAT_011da368->m_pTiles[6]->GetParent()->GetScreenY() -
                                               DAT_011da368->m_pTiles[6]->GetFloat(0xfb0) / 2.0),
                                       true);
    }
    DAT_011da368->m_pTiles[6]->Set(0xfa3, 1);
}

int __cdecl MinInt(int, int);
float __cdecl BSMAX_00404010(float, float);
int __cdecl Tile_TextToTrait(const char*);

class MapChallengeText : public TESChallenge
{
public:
    using TESDescription::GetDescription;
};

struct MapMenu_Shell : public MapMenu
{
    void MapMenu_LoadChallenge(TESChallenge* apChallenge);
};

// Fills the MM_DataText tile with the challenge's name, progress/threshold and description, then sizes the MM_TextScrollbar from the text height.
// @fnv 0x007991b0
// src: XBOX_RETAIL_PDB 0x007991b0
// pdb: MapMenu::LoadChallenge | MapMenu.obj | retail, string-set bridge, high
// pdb params: apChallenge
// pdb locals: fheightDifference, pchallengeText, pscrollbar, fscrollDelta, sChallengeText, ftextHeight
void MapMenu_Shell::MapMenu_LoadChallenge(TESChallenge* apChallenge)
{
    float height8;
    char buffer_[512];
    float kScrollDelta;
    Tile* scrollbarTile7;
    Tile* dataTextTile_2;
    float fUnk218;

    dataTextTile_2 = m_pTiles[13]->GetNamedChild("MM_DataText");
    scrollbarTile7 = m_pTiles[13]->GetNamedChild("MM_TextScrollbar");
    kScrollDelta = scrollbarTile7->GetFloat(Tile_TextToTrait("_ScrollDelta"));
    fUnk218 = 0.0f;
    m_pTiles[13]->Set(Tile_TextToTrait("_ItemType"), 1);

    sprintf_s(buffer_, 0x200, "%s\n%d\\%d\n\n%s", apChallenge->GetFullName(),
              MinInt(apChallenge->GetProgressValue(), apChallenge->GetThreshold()), apChallenge->GetThreshold(),
              static_cast<MapChallengeText*>(apChallenge)->GetDescription(0, (CHUNK_ID)0x43534544));

    dataTextTile_2->Set(0xfc4, buffer_, true);

    height8 = FontManager::Instance()->GetStringDimensions(buffer_, 1, 400.0f, 0).y;
    fUnk218 = height8 - dataTextTile_2->GetParent()->GetFloat(0xfb0);
    fUnk218 = BSMAX_00404010(0.0f, fUnk218);

    scrollbarTile7->Set(Tile_TextToTrait("_number_of_items"), FUN_004e4430(fUnk218 / kScrollDelta) + 1.0, true);
    scrollbarTile7->Set(Tile_TextToTrait("_current_value"), 0.0f, false);
    ((Tile*)scrollbarTile7)->SetTraitFloat(Tile_TextToTrait("_SetInCode"), 1.0f);
}

struct WidgetTile
{
    int GetAxisState();
    void Tile_Set(int before, float value, int flag);
    void SetTraitFloat(int before, float value);
    void SetTraitFloat(int before);
    double FUN_00a011b0(int before);
    bool IsTraitNonZero(int before);
};
struct WidgetSource
{
    WidgetTile* Tile_GetChildByName(const char* name);
};
struct WorldInput
{
    WidgetTile* Main_GetControls();
    WidgetTile* Main_GetControls(int type, int id);
};
struct UIManager
{
    bool IsUnk28Set();
};
struct Clock
{
    int FUN_00825c00();
};
struct Metrics
{
    float* Setting_Float_00403e20();
};
struct ElementList
{
    int Modelloader_GetReferencedThis();
    int* NiTPointerListBase_NiTPointerAllocator_unsigned_int_Tile_GetNext(int* cursor);
};
struct CollectionHolder
{
    int unk0;
    ElementList list;
};
// The shared MapMenu does not yet declare the zoom helper.
struct ZoomMenu : MapMenu
{
    void Finish();
    void MapMenu_ZoomMap(bool, float);
};


bool __cdecl Interface_IsTopMenuID(int code);
UIManager* __cdecl Interface_GetPipboy();
bool __cdecl Interface_Has360Controller();
double __cdecl NiAbs_00408820(float value);
int __cdecl Tile_TextToTrait(const void* key);
int __cdecl Tile_TextToTrait(const void* key, float value);
int __cdecl FUN_00ec62c0();
void __cdecl InterfaceManager_PlayMenuSound(int);
void __cdecl Interface_SetInventoryMenuVisible(int, int, int);
void __cdecl ShowStatsMenu(int, int);

extern WorldInput* DAT_011dea0c;
extern const double DAT_010718f0;
extern const double DAT_010745f8;
extern const double DAT_01074f38;
extern const double DAT_01074f30;
extern const double DAT_0102fc70;
extern const double DAT_01029790;
extern const double DAT_01012060;
extern const float DAT_01012054;
extern const float DAT_01018204;
extern Clock DAT_011f6394;
extern Metrics DAT_011d8b88;
extern int DAT_011da404;
extern int DAT_011da348;
extern const char DAT_01074ec8[];
extern const char DAT_010702d8[];
extern const char DAT_01070250[];

// Handles a UI input command: updates property widgets from world input, adjusts the current tile, and dispatches mode changes and history actions.
// @fnv 0x00799790
// pdb: MapMenu::DoGamepad | MapMenu.obj | retail, vtable slot, high
// pdb params: aiButton, afValue
// pdb locals: bresult, iyAxis, pcontrols, cimaxAxisValue, ixAxis, fyscale, pscrollbar, iscrollDelta, icurrScrollbarValue, iUT_CurrentValue, xelem, pcurrTile
bool MapMenu::HandleControllerInput(int aiButton, Tile* afValue)
{
    if (!Interface_IsTopMenuID(0x3ff) || !Interface_GetPipboy()->IsUnk28Set())
        return false;
    bool changed = false;
    if (Interface_IsTopMenuID(0x3ff))
    {

        if (Interface_Has360Controller())
        {
            WidgetTile* selectedProperty = DAT_011dea0c->Main_GetControls();
            int valueY = 0x7fff;
            int valueX = 0;
            int selected = 0;
            if (iCurrentPage == 0x20 || iCurrentPage == 0x21)
            {
                float value = 0.0f;
                selected = DAT_011dea0c->Main_GetControls(0, 8)->GetAxisState();
                if (NiAbs_00408820((float)selected) <= DAT_010718f0)
                    selected = 0;
                if (selected != 0)
                {
                    value = (float)NiAbs_00408820((float)((double)selected / DAT_01029790));
                    static_cast<ZoomMenu*>(this)->MapMenu_ZoomMap(selected > 0, (float)(1.0 + (double)value * DAT_01074f38));
                    changed = true;
                }
            }
            valueX = DAT_011dea0c->Main_GetControls(0, 9)->GetAxisState();
            selected = DAT_011dea0c->Main_GetControls(0, 10)->GetAxisState();
            if (NiAbs_00408820((float)valueX) <= DAT_010745f8)
                valueX = 0;
            if (NiAbs_00408820((float)selected) <= DAT_010745f8)
                selected = 0;
            switch (iCurrentPage)
            {
            case 0x20:
            case 0x21:
                if (reinterpret_cast<WidgetTile*>(pMapTile))
                {
                    if (valueX || selected)
                    {
                        reinterpret_cast<WidgetTile*>(pMapTile)->Tile_Set(0xfea, 1.0f, 1);
                        reinterpret_cast<WidgetTile*>(pMapTile)->Tile_Set(0xfeb, 1.0f, 1);
                        reinterpret_cast<WidgetTile*>(pMapTile)->SetTraitFloat(0xfee, (float)((double)valueX * DAT_01074f30 / DAT_01029790));
                        reinterpret_cast<WidgetTile*>(pMapTile)->SetTraitFloat(0xfef, (float)((double)selected * DAT_0102fc70 / DAT_01029790));
                        changed = true;
                    }
                    else
                    {
                        reinterpret_cast<WidgetTile*>(pMapTile)->Tile_Set(0xfea, DAT_01012054, 1);
                        reinterpret_cast<WidgetTile*>(pMapTile)->Tile_Set(0xfeb, DAT_01012054, 1);
                    }
                    UpdateMapHighlight();
                }
                break;
            case 0x22:
            case 0x23: {
                WidgetTile* item =
                    iCurrentPage == 0x22 ? (WidgetTile*)reinterpret_cast<Clock&>(lbQuestObjectivesList).FUN_00825c00() : reinterpret_cast<WidgetSource*>(m_pTiles[13])->Tile_GetChildByName(DAT_01074ec8);
                if (item && item->FUN_00a011b0(0xfa3) != DAT_01012060)
                {
                    int direction = 0;
                    if (selected)
                        direction = (selected < 0) ? 1 : -1;
                    if (direction)
                    {
                        if (!DAT_011da404 || (double)(unsigned)(DAT_011f6394.FUN_00825c00() - DAT_011da404) >
                                                 (double)*DAT_011d8b88.Setting_Float_00403e20())
                        {
                            int before = Tile_TextToTrait(DAT_010702d8);
                            int property = (int)item->FUN_00a011b0(before);
                            item->Tile_Set(before, (float)(property + direction), 0);
                            if ((double)property != item->FUN_00a011b0(before))
                            {
                                item->SetTraitFloat(Tile_TextToTrait(DAT_01070250), 1.0f);
                            }
                            DAT_011da404 = DAT_011f6394.FUN_00825c00();
                            changed = true;
                        }
                    }
                }
                break;
            }
            }
        }
        switch (aiButton)
        {
        case 0xd:
            InterfaceManager_PlayMenuSound(0x24);
            Interface_SetInventoryMenuVisible(1, 0, 1);
            changed = true;
            break;
        case 0xe:
            InterfaceManager_PlayMenuSound(0x24);
            ShowStatsMenu(1, 0);
            changed = true;
            break;
        case 9:
            if (iCurrentPage == 0x21)
            {
                int cursor = reinterpret_cast<CollectionHolder*>(m_pTiles[4])->list.Modelloader_GetReferencedThis();
                while (cursor != 0)
                {
                    int value = *reinterpret_cast<CollectionHolder*>(m_pTiles[4])->list.NiTPointerListBase_NiTPointerAllocator_unsigned_int_Tile_GetNext(&cursor);
                    if (((WidgetTile*)value)->IsTraitNonZero(DAT_011da348))
                    {
                        HandleSelection(0x1a, reinterpret_cast<Tile*>(value));
                        changed = true;
                        cursor = 0;
                    }
                }
            }
            break;
        case 0xf:
        case 0x10:
            if (iCurrentPage == 0x20 || iCurrentPage == 0x21)
            {
                static_cast<ZoomMenu*>(this)->MapMenu_ZoomMap(aiButton == 0x10, DAT_01018204);
                changed = true;
            }
            break;
        case 3:
        case 4: {
            iCurrentPage += (aiButton == 4) ? -1 : 1;
            iCurrentPage = iCurrentPage > 0x24 ? 0x20 : iCurrentPage;
            iCurrentPage = iCurrentPage < 0x20 ? 0x24 : iCurrentPage;
            HandleSelection(iCurrentPage, 0);
            changed = true;
            break;
        }
        }
    }
    return changed;
}

struct DateCalendar
{
    float GetGameTime();
    BSStringT<char> Calendar_GetDateString();
};
extern DateCalendar calendarState;
struct RenderState
{
    bool IsReady();
};
RenderState* GetRenderState();
extern SettingT_GameSettingCollection_ localeSetting;
extern SettingT_GameSettingCollection_ g_011d4aec;
int TraitID(const char*);
// @fnv 0x0079aba0
// src: XBOX_RETAIL_PDB 0x0079aba0
// pdb: MapMenu::UpdateMenu | MapMenu.obj | retail, unique string literal, high
// pdb locals: iMinute, fHour, strtemp
void MapMenu::UpdateMenu()
{
    if (DAT_011da368 && GetRenderState()->IsReady())
    {
        BSStringT<char> text;
        float hour = calendarState.GetGameTime();
        int minutes = (hour - (int)hour) * 60.0;
        text.PrintfString("%s, %d:%02d", (const char*)calendarState.Calendar_GetDateString(), (int)hour, minutes);
        DAT_011da368->m_pTiles[1]->Set(0xfc4, (const char*)text, true);
        g_thePlayer->SetDateTimeText(text);
        DAT_011da368->m_pTiles[0]->Set(0xfc4, (const char*)text, true);
        if (BSstrcmp(localeSetting.String(), "ENGLISH"))
        {
            DAT_011da368->m_pTiles[11]->Set(TraitID("_Title_1"), DAT_011d1da8.String(), true);
            DAT_011da368->m_pTiles[11]->Set(TraitID("_Title_2"), DAT_011d3f64.String(), true);
            DAT_011da368->m_pTiles[11]->Set(TraitID("_Title_3"), DAT_011d45f4.String(), true);
            DAT_011da368->m_pTiles[11]->Set(TraitID("_Title_4"), DAT_011d3414.String(), true);
            DAT_011da368->m_pTiles[11]->Set(TraitID("_Title_5"), DAT_011d2f10.String(), true);
            DAT_011da368->m_pTiles[11]->GetValue(DAT_011da354)->SetBooleanValue(true);
            DAT_011da368->m_pTiles[12]->Set(TraitID("_Title_1"), DAT_011d3180.String(), true);
            DAT_011da368->m_pTiles[12]->Set(TraitID("_Title_2"), DAT_011d4cfc.String(), true);
            DAT_011da368->m_pTiles[12]->Set(TraitID("_Title_3"), DAT_011d27a8.String(), true);
            DAT_011da368->m_pTiles[12]->Set(TraitID("_Title_4"), DAT_011d3798.String(), true);
            DAT_011da368->m_pTiles[12]->Set(TraitID("_Title_5"), DAT_011d3210.String(), true);
            DAT_011da368->m_pTiles[12]->GetValue(DAT_011da354)->SetBooleanValue(true);
            DAT_011da368->m_pTiles[17]->GetChildById(0x24)->Set(0xfc4, g_011d4aec.String(), true);
            DAT_011da368->FUN_00726070()->GetNamedChild("MM_Headline_Title")->Set(0xfc4, DAT_011d21e4.String(), true);
        }
        DAT_011da368->UpdateSelectedQuestMarkers();
    }
}

class NoteTile
{
  public:
    void FUN_00700320(int m_uiSoundID, int iValue);
    void Tile_Set(int m_uiSoundID, float fValue, bool bPropagate);
};
class NotesListBox
{
  public:
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void FreeAllTiles();  // +0x1c
    NoteTile* ListBox_BGSNote_AddItem(BGSNote* aAssociatedData, const char* apcItemString, int apCompareFn, int apcTemplateName);
    void ListBox_BGSNote_SetEnabled(bool bUnk);
    void ApplyNoteFilter(bool (*apFilterFn)(BGSNote*));
};
class NoteSource
{
  public:
    int PlayerCharacter_GetNumberofNotes();
    BGSNote* GetItemAt(int iIndex);
    void* PlayerCharacter_GetActiveQuest();
};
extern NoteSource* DAT_011dea3c;
int __cdecl Tile_TextToTrait(const char* pcTrait);


// @fnv 0x0079b240
// src: XBOX_DEBUG_PDB 0x0079b240
// pdb: MapMenu::UpdateNotes | MapMenu.obj | debug, call graph, high
// pdb locals: inextY, inoteCt, pcurrNote, pnewTile
void MapMenu::UpdateNotes()
{
    if (DAT_011da368)
    {
        int iUnusedCount = 0;
        reinterpret_cast<NotesListBox&>(lbNotesList).FreeAllTiles();
        for (int i = 0; i < DAT_011dea3c->PlayerCharacter_GetNumberofNotes(); i++)
        {
            BGSNote* pkNote = DAT_011dea3c->GetItemAt(i);
            NoteTile* pkTile2 = reinterpret_cast<NotesListBox&>(lbNotesList).ListBox_BGSNote_AddItem(pkNote, pkNote->TESFullName::GetFullName(), 0, 0);
            pkTile2->FUN_00700320(0xfaa, 0x18);
            pkTile2->Tile_Set(DAT_011da344, pkNote->GetUnk7d() ? 128.0f : 255.0f, true);
        }
        reinterpret_cast<NotesListBox&>(lbNotesList).ListBox_BGSNote_SetEnabled(true);
        reinterpret_cast<NotesListBox&>(lbNotesList).ApplyNoteFilter(MapMenu_ShouldHideNote);
        reinterpret_cast<NoteTile*>(m_pTiles[12])->FUN_00700320(Tile_TextToTrait("_ShowingAllNotes"), bShowingAllNotes);
        reinterpret_cast<NoteTile*>(m_pTiles[12])->FUN_00700320(0xfaf, DAT_011dea3c->PlayerCharacter_GetActiveQuest() != 0);
    }
}

class Quest79B;

class QuestNode79B
{
  public:
    Quest79B** GetItem();
    QuestNode79B* GetNext();
};

class Target79B
{
  public:
    QuestNode79B* GetQuestList();
};

class Player79B
{
  public:
    Quest79B* GetActiveQuest();
};

extern Player79B* g_pkPlayer79B;


extern MapMenu* g_pkMenu79B;

// Returns false if the menu is hidden or if the target's quest list contains the player's active quest; otherwise returns true.
// @fnv 0x0079b390
// src: COMMUNITY 0x0079b390
// pdb: MapMenu::NotesFilterFunc | MapMenu.obj | debug, object-file run extension, low
// pdb params: pcurrNote
// pdb locals: bresult, pcurrQuest
bool __cdecl MapMenu_ShouldHideNote(Target79B* pkTarget)
{
    bool bResult = true;
    if (g_pkMenu79B && !g_pkMenu79B->bShowingAllNotes)
    {
        for (QuestNode79B* pkNode = pkTarget->GetQuestList(); pkNode && *pkNode->GetItem(); pkNode = pkNode->GetNext())
        {
            if (*pkNode->GetItem() == g_pkPlayer79B->GetActiveQuest())
                bResult = false;
        }
    }
    else if (g_pkMenu79B && g_pkMenu79B->bShowingAllNotes)
    {
        bResult = false;
    }
    return bResult;
}

struct Challenge600
{
    int unk00, unk04, unk08, unk0c, unk10, unk14;
    TESFullName name;
    int FUN_005f5930();
    int TESChallenge_GetUnlocked();
    int TESChallenge_GetCompleted();
};
struct Node600
{
    Challenge600*& FUN_006815c0();
    Node600* FUN_00726070();
};
struct Handler600
{
    Node600* FUN_00461150();
};
extern Handler600* g_dataHandler;

bool __cdecl MapMenu_ChallengeFilterFunc(TESChallenge*);
int __cdecl CompareItems(Challenge600*, Challenge600*);
struct List600
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Clear();
    virtual void Sort(int(__cdecl*)(Challenge600*, Challenge600*));
    Tile* AddItem(Challenge600*, const char*, int, int);
    void ListBox_TESChallenge_Filter(bool(__cdecl*)(TESChallenge*));
};
// @fnv 0x0079b600
// src: XBOX_RETAIL_PDB 0x0079b600
// pdb: MapMenu::UpdateChallenges | MapMenu.obj | retail, call graph, high
// pdb locals: pChallenges, pItem, pnewTile
void MapMenu::UpdateChallenges()
{
    reinterpret_cast<List600&>(lbChallengeList).Clear();
    Node600* node = g_dataHandler->FUN_00461150();
    Challenge600* item = 0;
    while (node)
    {
        item = node->FUN_006815c0();
        if (item && (!item->FUN_005f5930() || item->TESChallenge_GetUnlocked()))
        {
            Tile* tile = reinterpret_cast<List600&>(lbChallengeList).AddItem(item, item->name.GetFullName(), 0, 0);
            tile->FUN_00700320(0xfaa, 0x18);
            tile->Tile_Set(DAT_011da344, item->TESChallenge_GetCompleted() ? 128.0f : 255.0f, true);
        }
        node = node->FUN_00726070();
    }
    reinterpret_cast<List600&>(lbChallengeList).ListBox_TESChallenge_Filter(MapMenu_ChallengeFilterFunc);
    reinterpret_cast<List600&>(lbChallengeList).Sort(CompareItems);
}

namespace fnv_0079bea0 {
extern "C" int DAT_011dea3c;
extern "C" int DAT_011da348;
extern "C" int DAT_011da344;
extern "C" float DAT_0101e704;
extern "C" float DAT_01023cd8;

extern "C" void __cdecl FUN_004ff1a0(int, void*, int);
extern unsigned int __cdecl GetPipboyRadio();
extern BSSimpleList<unsigned int>* __cdecl FalloutRadio_GetDiscoveredStationsList();
extern bool MapMenu_RadioFilterFunc(RefH*);
extern int __cdecl CompareMobileObjects(FUN_0079bd70_data*, FUN_0079bd70_data*);

struct RadioEntry
{
    unsigned int TESObjectREFR_GetFullName();
};
struct RadioTile : Tile
{
    void FUN_00707e10(unsigned int);
};
struct UIRecord : BSStringT<char>
{
    bool BSSimpleList_TESLevSpell_IsInList(unsigned int*);
    void FUN_00470470();
};
struct RadioList
{
    void** vtable;
    void* ListBox_TESObjectREFR_AddItem(RadioEntry*, unsigned int, int, int);
    void ListBox_TESObjectREFR_Filter(bool (*)(RefH*));
};
typedef void(__thiscall* RadioMethod)(RadioList*);
typedef void(__thiscall* RadioCallback)(RadioList*, void*);
// @fnv 0x0079bea0
}  // namespace fnv_0079bea0

void MapMenu::RefreshRadioList()
{
    fnv_0079bea0::UIRecord record;
    fnv_0079bea0::FUN_004ff1a0(fnv_0079bea0::DAT_011dea3c, &record, 0);
    ((fnv_0079bea0::RadioMethod)((fnv_0079bea0::RadioList*)&lbRadioStationsList)->vtable[7])((fnv_0079bea0::RadioList*)&lbRadioStationsList);
    for (BSSimpleList<unsigned int>* node = fnv_0079bea0::FalloutRadio_GetDiscoveredStationsList(); node && node->GetItem(); node = node->GetNext())
    {
        fnv_0079bea0::RadioTile* tile =
            (fnv_0079bea0::RadioTile*)((fnv_0079bea0::RadioList*)&lbRadioStationsList)
                ->ListBox_TESObjectREFR_AddItem((fnv_0079bea0::RadioEntry*)node->GetItem(), ((fnv_0079bea0::RadioEntry*)node->GetItem())->TESObjectREFR_GetFullName(), 0, 0);
        tile->Set(0xfaa, 0x19);
        tile->FUN_00707e10(((fnv_0079bea0::RadioEntry*)node->GetItem())->TESObjectREFR_GetFullName());
        tile->Set(fnv_0079bea0::DAT_011da348, fnv_0079bea0::GetPipboyRadio() && node->GetItem() == *(unsigned int*)fnv_0079bea0::GetPipboyRadio());
        tile->Set(fnv_0079bea0::DAT_011da344, record.BSSimpleList_TESLevSpell_IsInList(&node->GetItem()) ? fnv_0079bea0::DAT_01023cd8 : fnv_0079bea0::DAT_0101e704, true);
    }
    ((fnv_0079bea0::RadioList*)&lbRadioStationsList)->ListBox_TESObjectREFR_Filter(&fnv_0079bea0::MapMenu_RadioFilterFunc);
    ((fnv_0079bea0::RadioCallback)((fnv_0079bea0::RadioList*)&lbRadioStationsList)->vtable[8])((fnv_0079bea0::RadioList*)&lbRadioStationsList,
                                                                   (void*)&fnv_0079bea0::CompareMobileObjects);
    record.FUN_00470470();
}


struct AnimationRef
{
    void* ptr;
    AnimationRef(void*);
    ~AnimationRef();
};
struct WaveProperty
{
    void SetFloats(float, float);
};
extern MapMenu* DAT_011da368;
extern float DAT_011da414;
extern unsigned int DAT_011da418;
extern SettingT_GameSettingCollection_ g_011d505c;
unsigned int gm_GetTickCount();
unsigned int DialogueRandom();
int formatText(char*, unsigned int, const char*, ...);
int CopyMapWaveText(char*, unsigned int, const char*);
// Drives a wave property's animation over 750ms, stepping DAT_011da414 every 10ms and picking a random direction label when done.
// @fnv 0x0079c0c0
// src: XBOX_RETAIL_PDB 0x0079c0c0
// pdb: MapMenu::UpdateWaveform | MapMenu.obj | retail, string-set bridge, high
// pdb locals: cianimUpdateDelta, pavObj, cianimLength, ptsp, strtemp, spNewTexture, irand
void __fastcall MapMenu_UpdateWaveform(MapMenu* menu)
{
    const int duration9 = 750;
    const int interval5 = 10;
    char buffer_[64];
    NiAVObject* object =
        DAT_011da368->m_pTiles[16]->GetModel_0056c7f0() ? DAT_011da368->m_pTiles[16]->GetModel_0056c7f0()->NiNode_GetAtChecked(0) : 0;
    WaveProperty* property = object ? (WaveProperty*)object->GetProperty(NiShadeProperty_GetType()) : 0;
    if (!property)
        return;
    if (menu->fWaveformAnimationStartTime == 0.0)
    {
        AnimationRef reference2(0);
        formatText(buffer_, 64, g_011d505c.String(), menu->m_pTiles[16]->GetString(0xfd2));
        DAT_011da368->m_pTiles[16]->Set(0xfcc, buffer_, true);
        menu->fWaveformAnimationStartTime = (float)gm_GetTickCount();
        menu->m_pTiles[16]->Set(0xfa3, 1);
    }
    if (gm_GetTickCount() - DAT_011da418 >= interval5)
    {
        property->SetFloats(DAT_011da414, 0.0f);
        DAT_011da414 = DAT_011da414 + 0.1f;
        if (DAT_011da414 > 1.0)
            DAT_011da414 = DAT_011da414 - 1.0;
        DAT_011da418 = gm_GetTickCount();
    }
    if ((float)gm_GetTickCount() - menu->fWaveformAnimationStartTime >= duration9)
    {
        unsigned int directionTmp = DialogueRandom() % 3;
        if (directionTmp == 0)
            CopyMapWaveText(buffer_, 64, "Forward");
        else if (directionTmp == 1)
            CopyMapWaveText(buffer_, 64, "Backward");
        else
            CopyMapWaveText(buffer_, 64, "Left");
        menu->m_pTiles[16]->Set(0xfd2, buffer_, true);
        menu->fWaveformAnimationStartTime = 0.0f;
    }
}

struct ZoomPoint
{
    float x, y;
    ZoomPoint(float, float);
    ZoomPoint& Scale(float);
};
struct ZoomUpdate
{
    float time;
    bool a, b;
    int flags;
    ZoomUpdate(float, bool, bool);
};
struct ZoomData
{
    void Mark(int);
};
struct ZoomObject
{
    void Position(float, float, float);
    void Update(ZoomUpdate&);
    ZoomData* Data();
};
struct ZoomNode
{
    ZoomObject* Child(unsigned int);
};

struct ZoomSetting
{
    float* Float();
};
struct ZoomInt
{
    int* Int();
};
struct ZoomTES
{
    void* Interior();
};
struct ZoomPip
{
    void Animate(int, float, float, bool);
};
struct ZoomInterface
{
    ZoomPip* Pip();
};
ZoomInterface* GetInterface();
extern ZoomTES* zoomTES;
extern ZoomInt zoomGrid;
extern ZoomSetting zoomSound, zoomSpeed;
extern int DAT_011da35c;
bool MapMenu_ShouldRenderLocalMap();
float BSMIN(float, float);
float BSMAX_00404010(float, float);
extern ZoomSetting originalRuntimeFloatSetting1242;
extern ZoomSetting originalRuntimeFloatSetting1243;
extern ZoomSetting originalRuntimeFloatSetting1244;
extern ZoomSetting originalRuntimeFloatSetting1245;
extern ZoomSetting originalRuntimeFloatSetting1246;
extern ZoomSetting originalRuntimeFloatSetting1247;
extern ZoomSetting originalRuntimeFloatSetting1248;
extern ZoomSetting originalRuntimeFloatSetting1249;
extern ZoomSetting originalRuntimeFloatSetting1250;
extern ZoomSetting originalRuntimeFloatSetting1251;
extern ZoomSetting originalRuntimeFloatSetting1252;
extern ZoomSetting originalRuntimeFloatSetting1253;
extern ZoomSetting originalRuntimeFloatSetting1254;
extern ZoomSetting originalRuntimeFloatSetting1255;
extern ZoomSetting originalRuntimeFloatSetting1256;
extern ZoomSetting originalRuntimeFloatSetting1257;
// Zooms the map tile by a factor, updates its scale and position, rescales grid children on page 32, plays the zoom sound and finishes the menu.
// @fnv 0x0079c5a0
// src: XBOX_PDB 0x0079c5a0
// pdb: MapMenu::ZoomMap | MapMenu.obj | retail, upstream name already matches, high
// pdb params: abZoomIn, afZoomDelta
// pdb locals: MapCenter, bmagnificationChange, fnewMagnification, fmagnificationRatio, pmapModel, uimapside, isubmapCt, ptri, fnewTrisize, upd, fnewTilesize, fzoomRateRatio
void ZoomMenu::MapMenu_ZoomMap(bool abZoomIn, float afZoomDelta)
{
    if (!pMapTile || (iCurrentPage == 32 && MapMenu_ShouldRenderLocalMap()))
        return;
    bool _changed = true;
    float scale2 = (abZoomIn ? afZoomDelta : 1.0 / afZoomDelta) * pMapTile->GetFloat(DAT_011da35c);
    ZoomPoint centerVal(pMapTile->GetParent()->GetFloat(0xfb1) / 2.0 - pMapTile->GetFloat(0xfa1),
                        pMapTile->GetParent()->GetFloat(0xfb0) / 2.0 - pMapTile->GetFloat(0xfa2));
    if (iCurrentPage == 32)
    {
        float fraction7 = 0.0f;
        scale2 = BSMAX_00404010(BSMIN(scale2, *originalRuntimeFloatSetting1251.Float()),
                              *originalRuntimeFloatSetting1250.Float());
        fraction7 = (scale2 - *originalRuntimeFloatSetting1250.Float()) /
                    (*originalRuntimeFloatSetting1251.Float() - *originalRuntimeFloatSetting1250.Float());
        pMapTile->Set(4100,
                  (double)*originalRuntimeFloatSetting1252.Float() +
                      ((double)*originalRuntimeFloatSetting1253.Float() - *originalRuntimeFloatSetting1252.Float()) *
                          fraction7,
                  true);
        pMapTile->Set(4101,
                  (double)*originalRuntimeFloatSetting1254.Float() +
                      ((double)*originalRuntimeFloatSetting1255.Float() - *originalRuntimeFloatSetting1254.Float()) *
                          fraction7,
                  true);
        pMapTile->Set(4102,
                  (double)*originalRuntimeFloatSetting1256.Float() +
                      ((double)*originalRuntimeFloatSetting1257.Float() - *originalRuntimeFloatSetting1256.Float()) *
                          fraction7,
                  true);
    }
    else
    {
        float unusedDimension = 0.0f;
        scale2 = BSMAX_00404010(BSMIN(scale2, *originalRuntimeFloatSetting1243.Float()),
                              *originalRuntimeFloatSetting1242.Float());
        unusedDimension = (scale2 - *originalRuntimeFloatSetting1242.Float()) /
                          (*originalRuntimeFloatSetting1243.Float() - *originalRuntimeFloatSetting1242.Float());
        pMapTile->Set(4100,
                  (double)*originalRuntimeFloatSetting1244.Float() +
                      ((double)*originalRuntimeFloatSetting1245.Float() - *originalRuntimeFloatSetting1244.Float()) *
                          unusedDimension,
                  true);
        pMapTile->Set(4101,
                  (double)*originalRuntimeFloatSetting1246.Float() +
                      ((double)*originalRuntimeFloatSetting1247.Float() - *originalRuntimeFloatSetting1246.Float()) *
                          unusedDimension,
                  true);
        pMapTile->Set(4102,
                  (double)*originalRuntimeFloatSetting1248.Float() +
                      ((double)*originalRuntimeFloatSetting1249.Float() - *originalRuntimeFloatSetting1248.Float()) *
                          unusedDimension,
                  true);
    }
    _changed = scale2 != pMapTile->GetFloat(DAT_011da35c);
    centerVal.Scale(pMapTile->GetFloat(0xfcd) * scale2 / pMapTile->GetFloat(0xfb1));
    pMapTile->Set(DAT_011da35c, scale2, true);
    if (iCurrentPage == 32)
    {
        ZoomNode* nodeB = reinterpret_cast<ZoomNode*>(pMapTile->GetModel_0056c7f0());
        unsigned int gridA = *zoomGrid.Int();
        for (unsigned int index_ = 0; nodeB && index_ < gridA * gridA; index_++)
        {
            ZoomObject* child4 = nodeB->Child(index_);
            if (child4)
            {
                float dimensionB = (zoomTES->Interior() ? 2048 : 1024) * scale2;
                float otherFraction6 = dimensionB / 16.0;
                reinterpret_cast<::NiAVObject*>(child4)->NiAVObject_SetScale(scale2);
                child4->Position((index_ % gridA) * dimensionB + dimensionB / 2.0, 0.0f,
                                 (index_ / gridA) * dimensionB + dimensionB / 2.0 - gridA * dimensionB);
                ZoomUpdate updateB(0.0f, false, false);
                child4->Update(updateB);
                child4->Data()->Mark(0x4000);
            }
        }
    }
    pMapTile->Set(0xfa1, pMapTile->GetParent()->GetFloat(0xfb1) / 2.0 - centerVal.x - pMapTile->GetFloat(0xfee), false);
    pMapTile->Set(0xfa2, pMapTile->GetParent()->GetFloat(0xfb0) / 2.0 - centerVal.y - pMapTile->GetFloat(0xfef), false);
    if (_changed)
    {
        float amount5 = (afZoomDelta - 1.0) / 0.14300000667572021;
        GetInterface()->Pip()->Animate(0, abZoomIn ? -*zoomSound.Float() * amount5 : *zoomSound.Float() * amount5,
                                       *zoomSpeed.Float() * 2, true);
    }
    Finish();
}

struct PlayerMapView : PlayerCharacter
{
    TESWorldSpace* TESObjectREFR_GetWorldSpace();
    bool TESObjectREFR_GetInterior();
};
struct DoorBaseView
{
    int GetFormType();
    bool IsFlag4Set();
};
struct DoorInfoView
{
    void SetString(BSStringT<char>&);
};
struct MarkerRefView : TESObjectREFR
{
    DoorBaseView* BGSSaveFormBuffer_GetForm();
    bool FUN_00477ba0();
    bool TESObjectREFR_GetIsHiddenDoor();
    DoorInfoView* FUN_00568e50();
};
int __cdecl TruncateFloatToInt(float);
int __cdecl TESObjectCELL_GetSeenValue(MapPoint3&);
int __cdecl Tile_AddUserTrait(const char*, int);
struct MarkerChildren
{
    bool NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty();
};
struct MarkerTileView
{
    int unk00;
    MarkerChildren children;
};
struct MapView : MapMenu
{
    void MapMenu_ZoomMap(bool, float);
    MapPoint3 GetMarkerPosition(MapPoint3, TESWorldSpace*);
    Tile* FUN_00a1ddb0(Tile*, const char*, bool);
    void FUN_0079dbb0();
};
// Computes the local map's world bounds from the player position or parent cell, updates the map view, and places door markers on the map tile.
// @fnv 0x0079d410
// pdb: MapMenu::UpdateLocalMap | MapMenu.obj | retail, string-set bridge, high
// pdb locals: playerLoc, pworld, pplayerCell, icellx, icelly, SECellCoord, playerIntLoc, NWCellCoord, pcurrMarkerObj, pcurrMarker, markerPos, falpha, markerTilePos, pcurrDoor, pmarkerTile, pteleportData, strDoorDestinationName
void MapMenu::UpdateLocalMap()
{
    TESWorldSpace* b = ((PlayerMapView*)g_thePlayer)->TESObjectREFR_GetWorldSpace();
    TESObjectCELL* a = g_thePlayer->GetParentCell();
    MapPoint3 c = reinterpret_cast<const MapPoint3&>(*static_cast<const TESObjectREFR*>(g_thePlayer)->GetPos());
    pAdjustNorthRotationCell = ((PlayerMapView*)g_thePlayer)->TESObjectREFR_GetInterior() ? a : 0;
    if (pAdjustNorthRotationCell)
    {
        MapPoint3 b = c;
        pAdjustNorthRotationCell->AdjustCoordForNorthRotation(reinterpret_cast<NiPoint3&>(c), reinterpret_cast<NiPoint3&>(b), true);
        int e = ((TruncateFloatToInt(b.x) - 2048) >> 12) - (*reinterpret_cast<int*>(g_011c63cc.Int()) >> 1);
        int d = ((TruncateFloatToInt(b.y) - 2048) >> 12) - (*reinterpret_cast<int*>(g_011c63cc.Int()) >> 1);
        MapPoint3 a((float)((e << 12) + 2048), (float)(((d + *reinterpret_cast<int*>(g_011c63cc.Int()) - 1) << 12) + 2048), 0.0f);
        MapPoint3 c((float)(((e + *reinterpret_cast<int*>(g_011c63cc.Int()) - 1) << 12) + 2048), (float)((d << 12) + 2048), 0.0f);
        MapNWCorner = NiPoint2(a.x, a.y + 4096.0);
        MapSECorner = NiPoint2(c.x + 4096.0, c.y);
    }
    else
    {
        int e = ((TruncateFloatToInt(c.x)) >> 12) - (*reinterpret_cast<int*>(g_011c63cc.Int()) >> 1);
        int d = ((TruncateFloatToInt(c.y)) >> 12) - (*reinterpret_cast<int*>(g_011c63cc.Int()) >> 1);
        MapPoint3 a((float)(e << 12), (float)((d + *reinterpret_cast<int*>(g_011c63cc.Int()) - 1) << 12), 0.0f);
        MapPoint3 b((float)((e + *reinterpret_cast<int*>(g_011c63cc.Int()) - 1) << 12), (float)(d << 12), 0.0f);
        MapNWCorner = NiPoint2(a.x, a.y + 4096.0);
        MapSECorner = NiPoint2(b.x + 4096.0, b.y);
    }
    static_cast<MapView*>(this)->MapMenu_ZoomMap(true, 1.0f);
    if (b)
        pMapSpace = b;
    else
        pMapSpace = a;
    if (pMapSpace)
    {
        if (((MarkerTileView*)m_pTiles[2])->children.NiTListBase_DFALL_NiTListItem_BSAnimGroupSequence_const_BSAnimGroupSequence_const_IsEmpty())
        {
            for (BSSimpleList<TESObjectREFR*>* node = &LocalMapMarkerList; node && node->GetItem();
                 node = node->GetNext())
            {
                MarkerRefView* e = (MarkerRefView*)node->GetItem();
                DoorBaseView* a = e->BGSSaveFormBuffer_GetForm()->GetFormType() == 28 ? e->BGSSaveFormBuffer_GetForm() : 0;
                MapPoint3 d = reinterpret_cast<const MapPoint3&>(*static_cast<const TESObjectREFR*>(e)->GetPos());
                if (e->FUN_00477ba0() || e->TESObjectREFR_GetIsHiddenDoor() || (!a || a->IsFlag4Set()))
                    continue;
                if (pAdjustNorthRotationCell)
                    pAdjustNorthRotationCell->AdjustCoordForNorthRotation(reinterpret_cast<NiPoint3&>(d), reinterpret_cast<NiPoint3&>(d), true);
                float c = 255.0f;
                MapPoint3 b = static_cast<MapView*>(this)->GetMarkerPosition(d, 0);
                if (bFogOfWarEnabled)
                    c = (float)(TESObjectCELL_GetSeenValue(d) / 4.0 * c);
                if (c > 0.0 && b.x >= 0.0 && b.x <= 1.0 && b.y >= 0.0 && b.y <= 1.0)
                {
                    Tile* g = ((MapView*)DAT_011da368)->FUN_00a1ddb0(m_pTiles[2], "MapMarkerTemplate", false);
                    DoorInfoView* f = e->FUN_00568e50();
                    g->Set(4010, 26);
                    g->Set(DAT_011da350, b.x, true);
                    g->Set(DAT_011da34c, b.y, true);
                    g->Set(4009, c, true);
                    g->Set(4044, "Interface\\Icons\\Local Map\\icon_local_door.dds", true);
                    if (f)
                    {
                        BSStringT<char> locationName;
                        f->SetString(locationName);
                        g->Set(Tile_AddUserTrait("_LocationName", -1), (const char*)locationName, true);
                    }
                }
            }
        }
        UpdatePlayerMapMarker();
    }
    m_pTiles[2]->Set(4003, 1);
    m_pTiles[3]->Set(4003, 1);
}

namespace MapMarkerUpdate {
struct Reference;
struct TargetPtr
{
    Reference* Modelloader_GetReferencedThis();
};
struct SearchHit
{
    TargetPtr* FUN_00568e50();
};
struct HitList
{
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
    unsigned int FUN_0044ddc0();
    SearchHit** BSSimpleArray_TeleportLink_1024_GetLast();
};
struct SearchResults
{
    int unk00, unk04, unk08, unk0c;
    HitList hits;
    SearchResults();
    ~SearchResults();
};
struct Origin
{
    float x, y, z;
    Origin(Reference*);
};
struct Query
{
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
    Query();
    Query(Reference*);
    ~Query();
};
bool Pathing_BuildTeleportDoorPath(const Query&, const Query&, SearchResults*, int, float, const Origin*, int);
struct World
{
    void AdjustCoordForNorthRotation(NiPoint3&, const NiPoint3&, int);
    float TESObjectCELL_GetNorthRotation();
};
struct Reference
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
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual const NiPoint3& Position();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual float Heading(int);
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
    int unk02c;
    int unk030;
    int unk034;
    int unk038;
    int unk03c;
    int unk040;
    int unk044;
    int unk048;
    int unk04c;
    int unk050;
    int unk054;
    int unk058;
    int unk05c;
    int unk060;
    int unk064;
    int unk068;
    int unk06c;
    int unk070;
    int unk074;
    int unk078;
    int unk07c;
    int unk080;
    int unk084;
    int unk088;
    int unk08c;
    int unk090;
    int unk094;
    int unk098;
    int unk09c;
    int unk0a0;
    int unk0a4;
    int unk0a8;
    int unk0ac;
    int unk0b0;
    int unk0b4;
    int unk0b8;
    int unk0bc;
    int unk0c0;
    int unk0c4;
    int unk0c8;
    int unk0cc;
    int unk0d0;
    int unk0d4;
    int unk0d8;
    int unk0dc;
    int unk0e0;
    int unk0e4;
    int unk0e8;
    int unk0ec;
    int unk0f0;
    int unk0f4;
    int unk0f8;
    int unk0fc;
    int unk100;
    int unk104;
    int unk108;
    int unk10c;
    int unk110;
    int unk114;
    int unk118;
    int unk11c;
    int unk120;
    int unk124;
    int unk128;
    int unk12c;
    int unk130;
    int unk134;
    int unk138;
    int unk13c;
    int unk140;
    int unk144;
    int unk148;
    int unk14c;
    int unk150;
    int unk154;
    int unk158;
    int unk15c;
    int unk160;
    int unk164;
    int unk168;
    int unk16c;
    int unk170;
    int unk174;
    int unk178;
    int unk17c;
    int unk180;
    int unk184;
    int unk188;
    int unk18c;
    int unk190;
    int unk194;
    int unk198;
    int unk19c;
    int unk1a0;
    int unk1a4;
    int unk1a8;
    int unk1ac;
    int unk1b0;
    int unk1b4;
    int unk1b8;
    int unk1bc;
    int unk1c0;
    int unk1c4;
    int unk1c8;
    int unk1cc;
    int unk1d0;
    int unk1d4;
    int unk1d8;
    int unk1dc;
    int unk1e0;
    int unk1e4;
    int unk1e8;
    int unk1ec;
    int unk1f0;
    int unk1f4;
    int unk1f8;
    int unk1fc;
    int unk200;
    int unk204;
    int unk208;
    int unk20c;
    int unk210;
    int unk214;
    int unk218;
    int unk21c;
    int unk220;
    int unk224;
    int unk228;
    int unk22c;
    int unk230;
    int unk234;
    int unk238;
    int unk23c;
    int unk240;
    int unk244;
    int unk248;
    int unk24c;
    int unk250;
    int unk254;
    int unk258;
    int unk25c;
    int unk260;
    int unk264;
    int unk268;
    int unk26c;
    int unk270;
    int unk274;
    int unk278;
    int unk27c;
    int unk280;
    int unk284;
    int unk288;
    int unk28c;
    int unk290;
    int unk294;
    int unk298;
    int unk29c;
    int unk2a0;
    int unk2a4;
    int unk2a8;
    int unk2ac;
    int unk2b0;
    int unk2b4;
    int unk2b8;
    int unk2bc;
    int unk2c0;
    int unk2c4;
    int unk2c8;
    int unk2cc;
    int unk2d0;
    int unk2d4;
    int unk2d8;
    int unk2dc;
    int unk2e0;
    int unk2e4;
    int unk2e8;
    int unk2ec;
    int unk2f0;
    int unk2f4;
    int unk2f8;
    int unk2fc;
    int unk300;
    int unk304;
    int unk308;
    int unk30c;
    int unk310;
    int unk314;
    int unk318;
    int unk31c;
    int unk320;
    int unk324;
    int unk328;
    int unk32c;
    int unk330;
    int unk334;
    int unk338;
    int unk33c;
    int unk340;
    int unk344;
    int unk348;
    int unk34c;
    int unk350;
    int unk354;
    int unk358;
    int unk35c;
    int unk360;
    int unk364;
    int unk368;
    int unk36c;
    int unk370;
    int unk374;
    int unk378;
    int unk37c;
    int unk380;
    int unk384;
    int unk388;
    int unk38c;
    int unk390;
    int unk394;
    int unk398;
    int unk39c;
    int unk3a0;
    int unk3a4;
    int unk3a8;
    int unk3ac;
    int unk3b0;
    int unk3b4;
    int unk3b8;
    int unk3bc;
    int unk3c0;
    int unk3c4;
    int unk3c8;
    int unk3cc;
    int unk3d0;
    int unk3d4;
    int unk3d8;
    int unk3dc;
    int unk3e0;
    int unk3e4;
    int unk3e8;
    int unk3ec;
    int unk3f0;
    int unk3f4;
    int unk3f8;
    int unk3fc;
    int unk400;
    int unk404;
    int unk408;
    int unk40c;
    int unk410;
    int unk414;
    int unk418;
    int unk41c;
    int unk420;
    int unk424;
    int unk428;
    int unk42c;
    int unk430;
    int unk434;
    int unk438;
    int unk43c;
    int unk440;
    int unk444;
    int unk448;
    int unk44c;
    int unk450;
    int unk454;
    int unk458;
    int unk45c;
    int unk460;
    int unk464;
    int unk468;
    int unk46c;
    int unk470;
    int unk474;
    int unk478;
    int unk47c;
    int unk480;
    int unk484;
    int unk488;
    int unk48c;
    int unk490;
    int unk494;
    int unk498;
    int unk49c;
    int unk4a0;
    int unk4a4;
    int unk4a8;
    int unk4ac;
    int unk4b0;
    int unk4b4;
    int unk4b8;
    int unk4bc;
    int unk4c0;
    int unk4c4;
    int unk4c8;
    int unk4cc;
    int unk4d0;
    int unk4d4;
    int unk4d8;
    int unk4dc;
    int unk4e0;
    int unk4e4;
    int unk4e8;
    int unk4ec;
    int unk4f0;
    int unk4f4;
    int unk4f8;
    int unk4fc;
    int unk500;
    int unk504;
    int unk508;
    int unk50c;
    int unk510;
    int unk514;
    int unk518;
    int unk51c;
    int unk520;
    int unk524;
    int unk528;
    int unk52c;
    int unk530;
    int unk534;
    int unk538;
    int unk53c;
    int unk540;
    int unk544;
    int unk548;
    int unk54c;
    int unk550;
    int unk554;
    int unk558;
    int unk55c;
    int unk560;
    int unk564;
    int unk568;
    int unk56c;
    int unk570;
    int unk574;
    int unk578;
    int unk57c;
    int unk580;
    int unk584;
    int unk588;
    int unk58c;
    int unk590;
    int unk594;
    int unk598;
    int unk59c;
    int unk5a0;
    int unk5a4;
    int unk5a8;
    int unk5ac;
    int unk5b0;
    int unk5b4;
    int unk5b8;
    int unk5bc;
    int unk5c0;
    int unk5c4;
    int unk5c8;
    int unk5cc;
    int unk5d0;
    int unk5d4;
    int unk5d8;
    int unk5dc;
    int unk5e0;
    int unk5e4;
    int unk5e8;
    int unk5ec;
    int unk5f0;
    int unk5f4;
    int unk5f8;
    int unk5fc;
    int unk600;
    Reference* marker;
    bool TESObjectREFR_GetInterior();
    void* TESObjectREFR_GetWorldSpace();
    World* FUN_008d6f30();
    Reference* QPlayerMapMarker();
};
extern Reference* DAT_011dea3c;

extern int DAT_011da350, DAT_011da34c;
extern const float DAT_01023cd8, DAT_0101e704;
extern const double DAT_010290d0, DAT_01011590;

}

// @fnv 0x0079dbb0
// pdb: MapMenu::AddMapIcons | MapMenu.obj | retail, call graph, high
// pdb locals: playerMapPos, parrowTile, playerLockData, pathToTarget, frotationAngle, playerWorldPos
void MapMenu::UpdatePlayerMapMarker()
{
    using namespace MapMarkerUpdate;
    Tile* tile = iCurrentPage == 33 ? m_pTiles[5] : m_pTiles[3];
    {
        NiPoint3 point(DAT_01016248, DAT_01016248, 0.0f);
        if (iCurrentPage == 33 && MapMarkerUpdate::DAT_011dea3c->TESObjectREFR_GetInterior())
        {
            (*reinterpret_cast<Reference**>(&pMapPlayerRef)) = MapMarkerUpdate::DAT_011dea3c->marker;
            if (!(*reinterpret_cast<Reference**>(&pMapPlayerRef)))
            {
                SearchResults results;
                Origin origin(MapMarkerUpdate::DAT_011dea3c);
                if (Pathing_BuildTeleportDoorPath(Query(MapMarkerUpdate::DAT_011dea3c), Query(), &results, 3, 0.0f, &origin, 2))
                {
                    if (results.hits.FUN_0044ddc0() > 0)
                        (*reinterpret_cast<Reference**>(&pMapPlayerRef)) = (*results.hits.BSSimpleArray_TeleportLink_1024_GetLast())->FUN_00568e50()->Modelloader_GetReferencedThis();
                    if (!(*reinterpret_cast<Reference**>(&pMapPlayerRef)))
                        (*reinterpret_cast<Reference**>(&pMapPlayerRef)) = MapMarkerUpdate::DAT_011dea3c;
                }
            }
        }
        else
            (*reinterpret_cast<Reference**>(&pMapPlayerRef)) = MapMarkerUpdate::DAT_011dea3c;
        if ((*reinterpret_cast<Reference**>(&pMapPlayerRef)))
        {
            NiPoint3 position = (*reinterpret_cast<Reference**>(&pMapPlayerRef))->Position();
            if ((*reinterpret_cast<World**>(&pAdjustNorthRotationCell)))
                (*reinterpret_cast<World**>(&pAdjustNorthRotationCell))->AdjustCoordForNorthRotation(position, position, 1);
            point = Menu::GetMarkerPosition(position, (*reinterpret_cast<Reference**>(&pMapPlayerRef))->TESObjectREFR_GetWorldSpace());
            tile->FUN_00700320(4003, 1);
            tile->Tile_Set(MapMarkerUpdate::DAT_011da350, point.x, 1);
            tile->Tile_Set(MapMarkerUpdate::DAT_011da34c, point.y, 1);
            float angle = -MapMarkerUpdate::DAT_011dea3c->Heading(0) - DAT_010290d0;
            angle -= MapMarkerUpdate::DAT_011dea3c->TESObjectREFR_GetInterior() ? MapMarkerUpdate::DAT_011dea3c->FUN_008d6f30()->TESObjectCELL_GetNorthRotation() : 0.0f;
            tile->Tile_Set(4090, angle, 1);
        }
        else
            tile->FUN_00700320(4003, 0);
        if (!tile->Tile_HasFadeControl(4085))
            tile->StartFade(4085, DAT_0101e704, DAT_01023cd8, 1.0f, 1);
        pMapTile->Tile_Set(
            4001, pMapTile->FUN_0045cd60()->FUN_00a011b0(4017) / DAT_01011590 - pMapTile->FUN_00a011b0(4017) * point.x, 0);
        pMapTile->Tile_Set(
            4002, pMapTile->FUN_0045cd60()->FUN_00a011b0(4016) / DAT_01011590 - pMapTile->FUN_00a011b0(4016) * point.y, 0);
        MapMenu_AddQuestMarkers();
        UpdateMapMarkers();
        if (MapMarkerUpdate::DAT_011dea3c->QPlayerMapMarker())
        {
            MapMenu_DeletePlayerMarker();
            MapMenu_CreatePlayerMarker();
        }
    }
}

namespace fnv_0079e0a0 {
struct MarkerTile;
struct MarkerChildren
{
    MarkerTile* FUN_0057c730(MarkerTile*&);
};
struct MarkerTile
{
    virtual ~MarkerTile();
    MarkerChildren children;
    MarkerTile* Tile_GetChildByID(int);
    void Tile_Release();
};
struct QuestTargetOps
{
    TESObjectREFR* FUN_006101b0(bool);
    PathingPath* TESDataHandler_GetWorldSpaceList();
    TESObjectREFR* TESQuestTarget_QTrackingRef();
};
struct QuestNode
{
    QuestTargetOps** FUN_006815c0();
    QuestNode* FUN_00726070();
};
struct PlayerQuestOps
{
    QuestNode* PlayerCharacter_GetCurrentTargetList();
};
struct RefMapOps
{
    bool TESObjectREFR_GetInterior();
    TESWorldSpace* TESObjectREFR_GetWorldSpace();
};
struct SettingQuestOps
{
    MapINISettingValue* FUN_00408d60();
};
extern SettingQuestOps g_011e07f0;
extern const char markerWorld[], markerLocal[], markerTexture[];
struct MarkerValue
{
    void RemoveFromReactions();
    void Tile_Value_AddRefValueAction(int, Tile*, int);
    void Tile_Value_SetFloat(int);
};
struct MarkerTileOps
{
    void FUN_00700320(int, int);
    MarkerValue* Tile_GetValue(int);
};
struct MarkerMap : MapMenu
{
    TESObjectREFR* SelectTarget(TESObjectREFR*, PathingPath*);
    void MapMenu_CreateWaypointPath(TESObjectREFR*, TESObjectREFR*, PathingPath*, int);
    MapPoint3 GetMarkerPosition(MapPoint3, TESWorldSpace*);
    Tile* FUN_00a1ddb0(Tile*, const char*, int);
    void MapMenu_AddQuestMarkers();
};
// @fnv 0x0079e0a0
// src: XBOX_PDB 0x0079e0a0
// pdb: MapMenu::AddQuestMarkers | MapMenu.obj | retail, string-set bridge, high
// pdb locals: premove, pcurrQuestTarget, ptargetMapRef, ptargetRef, markerPos, markerTilePos, pbrightness, psubMarkerTile
void MarkerMap::MapMenu_AddQuestMarkers()
{
    MarkerTile* tile = ((MarkerTile*)pMapTile)->Tile_GetChildByID(27);
    while (tile)
    {
        ((MarkerTile*)pMapTile)->children.FUN_0057c730(tile);
        tile->Tile_Release();
        delete tile;
        tile = ((MarkerTile*)pMapTile)->Tile_GetChildByID(27);
    }
    tile = ((MarkerTile*)pMapTile)->Tile_GetChildByID(29);
    while (tile)
    {
        ((MarkerTile*)pMapTile)->children.FUN_0057c730(tile);
        tile->Tile_Release();
        delete tile;
        tile = ((MarkerTile*)pMapTile)->Tile_GetChildByID(29);
    }
    for (QuestNode* node = ((PlayerQuestOps*)g_thePlayer)->PlayerCharacter_GetCurrentTargetList();
         g_011e07f0.FUN_00408d60()->b && node && *node->FUN_006815c0(); node = node->FUN_00726070())
    {
        TESObjectREFR* reference = (*node->FUN_006815c0())->FUN_006101b0(true);
        TESObjectREFR* target = iCurrentPage == 33
                                    ? SelectTarget(reference, (*node->FUN_006815c0())->TESDataHandler_GetWorldSpaceList())
                                    : (*node->FUN_006815c0())->TESQuestTarget_QTrackingRef();
        if (target)
        {
            if (iCurrentPage == 33)
                MapMenu_CreateWaypointPath(pMapPlayerRef, target, (*node->FUN_006815c0())->TESDataHandler_GetWorldSpaceList(), 29);
        }
        else if (reference && ((iCurrentPage == 33 && !((RefMapOps*)reference)->TESObjectREFR_GetInterior()) ||
                               (iCurrentPage == 32 && reference->GetParentCell() == g_thePlayer->GetParentCell())))
        {
            target = (*node->FUN_006815c0())->FUN_006101b0(true);
        }
        if (target)
        {
            MapPoint3 position = reinterpret_cast<const MapPoint3&>(*static_cast<const TESObjectREFR*>(target)->GetPos());
            MapPoint3 mapPosition;
            if (pAdjustNorthRotationCell)
                pAdjustNorthRotationCell->AdjustCoordForNorthRotation(reinterpret_cast<NiPoint3&>(position), reinterpret_cast<NiPoint3&>(position), true);
            mapPosition = GetMarkerPosition(position, ((RefMapOps*)target)->TESObjectREFR_GetWorldSpace());
            {
                Tile* value = 0;
                if (iCurrentPage == 33)
                    value = ((MarkerMap*)DAT_011da368)->FUN_00a1ddb0(pMapTile, markerWorld, 0);
                else
                    value = ((MarkerMap*)DAT_011da368)->FUN_00a1ddb0(pMapTile, markerLocal, 0);
                value->Set(DAT_011da350, mapPosition.x, true);
                value->Set(DAT_011da34c, mapPosition.y, true);
                value->Set(0xfcc, markerTexture, true);
                ((MarkerTileOps*)value)->FUN_00700320(0xfaa, 27);
                MarkerValue* marker = ((MarkerTileOps*)value)->Tile_GetValue(0xff5);
                marker->RemoveFromReactions();
                marker->Tile_Value_AddRefValueAction(2000, iCurrentPage == 33 ? m_pTiles[5] : m_pTiles[3], 0xff5);
                marker->Tile_Value_SetFloat(0);
            }
        }
    }
}
}  // namespace fnv_0079e0a0

#include <stdio.h>

struct QuestMarkerNode
{
    TESObjectREFR*& GetItem();
    QuestMarkerNode* GetNext();
};
struct MarkerPlayer
{
    QuestMarkerNode* PlayerCharacter_GetTeammates();
    void PlayerCharacter_BuildPathToTarget(TESObjectREFR*, PathingPath*, int);
};
struct MarkerReference : TESObjectREFR
{
    const char* GetFullName();
    TESWorldSpace* TESObjectREFR_GetWorldSpace();
};
struct MarkerTile : Tile
{
    float FUN_00a011b0(int);
    MarkerTile* Tile_GetChildByName(const char*);
    void Tile_SetChangeFlag(int);
};
struct MarkerMenu : MapMenu
{
    TESObjectREFR* SelectTarget(TESObjectREFR*, PathingPath*);
    MapPoint3 GetMarkerPosition(MapPoint3, TESWorldSpace*);
    void UpdateQuestMarkers();
};
int BSstricmp(const char*, const char*);
// Iterates quest marker nodes, creates a map tile per reference, positions and configures it, and links a name tile when the marker name differs.
// @fnv 0x0079e470
void MarkerMenu::UpdateQuestMarkers()
{
    QuestMarkerNode* p = ((MarkerPlayer*)g_thePlayer)->PlayerCharacter_GetTeammates();
    MarkerTile* a;
    while (p)
    {
        MarkerReference* aMap = (MarkerReference*)p->GetItem();
        PathingPath aArea;
        if (iCurrentPage == 33)
            ((MarkerPlayer*)g_thePlayer)->PlayerCharacter_BuildPathToTarget(aMap, &aArea, 1);
        MarkerReference* aFirst = iCurrentPage == 33 ? (MarkerReference*)SelectTarget(aMap, &aArea) : aMap;
        a = aFirst ? ((MarkerTile*)pMapTile)->Tile_GetChildByName(aFirst->GetFullName()) : 0;
        if (a && a->GetString(0xfc4) && !BSstricmp(aMap->GetFullName(), a->GetString(0xfc4)))
        {
            char markerName[64];
            sprintf(markerName, "%s Marker", aFirst ? aFirst->GetFullName() : 0);
            MarkerTile* aB = aFirst ? ((MarkerTile*)pMapTile)->Tile_GetChildByName(markerName) : 0;
            MapPoint3 _point2 = reinterpret_cast<const MapPoint3&>(*static_cast<const TESObjectREFR*>(aFirst)->GetPos());
            MapPoint3 _pos2 = _point2;
            if (iCurrentPage == 33)
                _pos2.y -= 1024.0;
            else
                _pos2.y -= 128.0;
            MapPoint3 aCollision;
            MapPoint3 aOffset;
            if (pAdjustNorthRotationCell)
                pAdjustNorthRotationCell->AdjustCoordForNorthRotation(reinterpret_cast<NiPoint3&>(_point2), reinterpret_cast<NiPoint3&>(_point2), true);
            aCollision = GetMarkerPosition(_point2, aFirst->TESObjectREFR_GetWorldSpace());
            aOffset = GetMarkerPosition(_pos2, aFirst->TESObjectREFR_GetWorldSpace());
            float _target = ((MarkerTile*)pMapTile)->FUN_00a011b0(0xfb1);
            float _scale = ((MarkerTile*)pMapTile)->FUN_00a011b0(0xfb0);
            _target *= aOffset.x;
            _scale *= aOffset.y;
            float fX7 = _target;
            float fY3 = _scale;
            a->Set(DAT_011da350, aOffset.x, true);
            a->Set(DAT_011da34c, aOffset.y, true);
            a->Set(0xfa1, fX7, true);
            a->Set(0xfa2, fY3, true);
            a->Set(0xfc4, aMap->GetFullName(), true);
            a->Set(0xfba, 200.0f, true);
            a->Set(0xfaa, 38);
            a->Set(0xfad, 2.0f, true);
            a->Set(0xfa3, 1);
            a->Set(0xfae, 1);
            a->Set(0xfb7, 2);
            a->Set(0xfb9, 2);
            a->Set(0xfb0, 60.0f, true);
            if (aB)
            {
                LBValue* aCreated = (LBValue*)a->GetValue(0xfa1);
                LBValue* aCacheObject = (LBValue*)a->GetValue(0xfa2);
                aCreated->RemoveFromReactions();
                aCreated->Tile_Value_AddRefValueAction(0x7d0, aB, 0xfa1);
                aCreated->Tile_Value_SetFloat(0);
                aCacheObject->RemoveFromReactions();
                aCacheObject->Tile_Value_AddRefValueAction(0x7d0, aB, 0xfa2);
                aCacheObject->AppendFloatAction(0x7d1, 60.0f);
                aCacheObject->Tile_Value_SetFloat(0);
            }
            a->Tile_SetChangeFlag(0x3ff);
        }
        p = p->GetNext();
    }
}

namespace fnv_0079ea30 {
extern const double DAT_01016968;
extern "C" int sprintf(char*, const char*, ...);
Tile* __cdecl Tile_CreateByID(int);
TESWorldSpace* __fastcall TESObjectREFR_GetWorldSpace(TESObjectREFR*);


class TESObjectREFRExt : public TESObjectREFR
{
  public:
    bool TESObjectREFR_GetInterior();
    const char* GetFullName();
    float TESObjectREFR_GetDistanceFromReference(TESObjectREFR*, int, int);
};

struct PlayerCharacterExt : public PlayerCharacter
{
    BSSimpleList<TESObjectREFR*>* GetMapMarkers();
    void PlayerCharacter_BuildPathToTarget(TESObjectREFR*, PathingPath*, int);
};

// The shared child-list header lacks the removal method bound to 0x0057c730.
struct TileChildrenList
{
    void FUN_0057c730(Tile**);
};

struct MapMenuExt : public MapMenu
{
    Tile* FUN_00a1ddb0(Tile*, const char*, int);
    void UpdateMapMarkers();
};

// Clears the map marker tiles, then iterates the player's map markers and creates quest marker tiles for each visible destination.
// @fnv 0x0079ea30
void MapMenuExt::UpdateMapMarkers()
{
    BSSimpleList<TESObjectREFR*>* headX;
    Tile* element = pMapTile->GetChildById(0x25);
    while (element)
    {
        reinterpret_cast<TileChildrenList&>(pMapTile->xChildren).FUN_0057c730(&element);
        element->Release();
        delete element;
        element = pMapTile->GetChildById(0x25);
    }

    element = pMapTile->GetChildById(0x26);
    while (element)
    {
        reinterpret_cast<TileChildrenList&>(pMapTile->xChildren).FUN_0057c730(&element);
        element->Release();
        delete element;
        element = pMapTile->GetChildById(0x26);
    }

    headX = ((PlayerCharacterExt*)g_thePlayer)->GetMapMarkers();
    while (headX)
    {
        TESObjectREFR* kPRef = headX->GetItem();
        PathingPath pathX;

        if (iCurrentPage == 0x21)
        {
            ((PlayerCharacterExt*)g_thePlayer)->PlayerCharacter_BuildPathToTarget(kPRef, &pathX, 1);
        }

        TESObjectREFR* dest = (iCurrentPage == 0x21) ? GetTeleportDestination(kPRef, (PathingPath*)&pathX) : kPRef;

        if ((dest == 0 || ((TESObjectREFRExt*)dest)->HasHealth(false)) ||
            (iCurrentPage == 0x20 && kPRef->GetParentCell() != g_thePlayer->GetParentCell() &&
             TESObjectREFR_GetWorldSpace(kPRef) != TESObjectREFR_GetWorldSpace(g_thePlayer)))
        {
            headX = headX->GetNext();
            continue;
        }

        float deltaA = ((TESObjectREFRExt*)kPRef)->TESObjectREFR_GetDistanceFromReference(g_thePlayer, 0, 0);
        if (deltaA < DAT_01016968 && iCurrentPage == 0x21)
        {
            headX = headX->GetNext();
            continue;
        }

        if (kPRef != 0)
        {
            if ((iCurrentPage == 0x21 && !((TESObjectREFRExt*)kPRef)->TESObjectREFR_GetInterior()) ||
                (iCurrentPage == 0x20 && kPRef->GetParentCell() == g_thePlayer->GetParentCell()))
            {
                dest = kPRef;
            }
        }

        if (dest != 0)
        {
            MapPoint3 kPos12 = reinterpret_cast<const MapPoint3&>(*static_cast<const TESObjectREFR*>(dest)->GetPos());
            MapPoint3 pos2B = kPos12;
            if (iCurrentPage == 0x21)
            {
                pos2B.y -= 1024.0;
            }
            else
            {
                pos2B.y -= 128.0;
            }

            MapPoint3 pt1A;
            MapPoint3 kPt22;

            if (pAdjustNorthRotationCell)
            {
                pAdjustNorthRotationCell->AdjustCoordForNorthRotation(reinterpret_cast<NiPoint3&>(kPos12), reinterpret_cast<NiPoint3&>(kPos12), true);
            }

            pt1A = WorldToMapPosition(kPos12, dest->GetParentWorldSpace());
            kPt22 = WorldToMapPosition(pos2B, dest->GetParentWorldSpace());

            Tile* pStyleVal = (iCurrentPage == 0x21) ? m_pTiles[5] : m_pTiles[3];
            Tile* ui_ = 0;
            Tile* newTile = 0;

            if (iCurrentPage == 0x21)
            {
                ui_ = ((MapMenuExt*)DAT_011da368)->FUN_00a1ddb0(pMapTile, "WorldMapQuestMarkerTemplate", 0);
            }
            else
            {
                ui_ = ((MapMenuExt*)DAT_011da368)->FUN_00a1ddb0(pMapTile, "LocalMapQuestMarkerTemplate", 0);
            }

            ui_->Set(DAT_011da350, pt1A.x, true);
            ui_->Set(DAT_011da34c, pt1A.y, true);

            char buf[64];
            sprintf(buf, "%s Marker", ((TESObjectREFRExt*)dest)->GetFullName());
            ui_->SetName(buf);

            ui_->Set(0xfcc, "glow_hud_compass_landmark.dds", true);
            ui_->Set(0xfaa, 0x1a);
            ui_->Set(0xfad, 5.0f, true);

            ui_->Set(Tile_AddUserTrait("_LocationName", -1), "Companion", true);

            LBValue* val_ec = (LBValue*)ui_->GetValue(0xff5);
            val_ec->RemoveFromReactions();
            val_ec->Tile_Value_AddRefValueAction(0x7d0, pStyleVal, 0xff5);
            val_ec->Tile_Value_SetFloat(0);

            float fadeXX = pMapTile->GetFloat(0xfb1);
            float kScaleY = pMapTile->GetFloat(0xfb0);
            fadeXX *= kPt22.x;
            kScaleY *= kPt22.y;

            newTile = Tile_CreateByID(0x387);
            newTile->Init(pMapTile, ((TESObjectREFRExt*)kPRef)->GetFullName(), 0);
            newTile->Set(DAT_011da350, kPt22.x, true);
            newTile->Set(DAT_011da34c, kPt22.y, true);
            newTile->SetName(((TESObjectREFRExt*)dest)->GetFullName());

            newTile->Set(0xfa1, fadeXX, true);
            newTile->Set(0xfa2, kScaleY, true);
            newTile->Set(0xfc4, ((TESObjectREFRExt*)kPRef)->GetFullName(), true);
            newTile->Set(0xfba, 200.0f, true);
            newTile->Set(0xfaa, 0x26);
            newTile->Set(0xfad, 2.0f, true);
            newTile->Set(0xfa3, 1);
            newTile->Set(0xfb7, 2);
            newTile->Set(0xfb9, 2);
            newTile->Set(0xfb0, 60.0f, true);
            newTile->Tile_SetChangeFlag(2);

            LBValue* xVal = (LBValue*)newTile->GetValue(0xfa1);
            LBValue* valY = (LBValue*)newTile->GetValue(0xfa2);
            xVal->RemoveFromReactions();
            xVal->Tile_Value_AddRefValueAction(0x7d0, ui_, 0xfa1);
            xVal->Tile_Value_SetFloat(0);

            valY->RemoveFromReactions();
            valY->Tile_Value_AddRefValueAction(0x7d0, ui_, 0xfa2);
            valY->AppendFloatAction(0x7d1, 60.0f);
            valY->Tile_Value_SetFloat(0);

            val_ec = (LBValue*)newTile->GetValue(0xff5);
            val_ec->RemoveFromReactions();
            val_ec->Tile_Value_AddRefValueAction(0x7d0, pStyleVal, 0xff5);
            val_ec->Tile_Value_SetFloat(0);
        }

        headX = headX->GetNext();
    }
}
}  // namespace fnv_0079ea30

struct QuestMapPlayer : PlayerCharacter
{
    TESObjectREFR* PlayerCharacter_QPlayerMarkerTrackingRef();
    void* FUN_008d6f30();
    TESWorldSpace* TESObjectREFR_GetWorldSpace();
};
struct QuestMapReference : TESObjectREFR
{
    bool TESObjectREFR_GetInterior();
    void* FUN_008d6f30();
    TESWorldSpace* TESObjectREFR_GetWorldSpace();
};
struct QuestMapMenu : MapMenu
{
    void MapMenu_CreateWaypointPath(TESObjectREFR*, TESObjectREFR*, void*, int);
    TESObjectREFR* SelectTarget(TESObjectREFR*, PathingPath*);
    MapPoint3 GetMarkerPosition(MapPoint3, TESWorldSpace*);
    void MapMenu_CreatePlayerMarker();
};
// @fnv 0x0079f360
// src: XBOX_RETAIL_PDB 0x0079f360
// pdb: MapMenu::CreatePlayerMarker | MapMenu.obj | retail, string-set bridge, high
// pdb locals: ptarget, markerWorldPos, markerTilePos, pbrightness, psubMarkerTile, parrowTile
void QuestMapMenu::MapMenu_CreatePlayerMarker()
{
    TESObjectREFR* reference = iCurrentPage == 33
                                   ? SelectTarget(g_thePlayer->QPlayerMapMarker(),
                                                  (PathingPath*)GetPlayerMapMarkerPath(g_thePlayer))
                                   : ((QuestMapPlayer*)g_thePlayer)->PlayerCharacter_QPlayerMarkerTrackingRef();
    if (reference)
    {
        if (iCurrentPage == 33)
            MapMenu_CreateWaypointPath(pMapPlayerRef, reference, GetPlayerMapMarkerPath(g_thePlayer), 30);
    }
    else if (g_thePlayer->QPlayerMapMarker())
    {
        if ((iCurrentPage == 33 && !((QuestMapReference*)g_thePlayer->QPlayerMapMarker())->TESObjectREFR_GetInterior()) ||
            (iCurrentPage == 32 && ((QuestMapReference*)g_thePlayer->QPlayerMapMarker())->FUN_008d6f30() ==
                                            ((QuestMapPlayer*)g_thePlayer)->FUN_008d6f30()))
            reference = g_thePlayer->QPlayerMapMarker();
    }
    if (reference)
    {
        MapPoint3 position;
        MapPoint3 mapPosition;
        position = reinterpret_cast<const MapPoint3&>(*static_cast<const TESObjectREFR*>(reference)->GetPos());
        if (pAdjustNorthRotationCell)
            pAdjustNorthRotationCell->AdjustCoordForNorthRotation(reinterpret_cast<NiPoint3&>(position), reinterpret_cast<NiPoint3&>(position), true);
        mapPosition = GetMarkerPosition(position, ((QuestMapReference*)reference)->TESObjectREFR_GetWorldSpace());
        {
            Tile* parent = iCurrentPage == 33 ? m_pTiles[5] : m_pTiles[3];
            {
                Tile* marker = 0;
                if (iCurrentPage == 33)
                    marker =
                        ((LBMenu*)DAT_011da368)->FUN_00a1ddb0((LBTile*)pMapTile, "WorldMapQuestMarkerTemplate", 0);
                else
                    marker =
                        ((LBMenu*)DAT_011da368)->FUN_00a1ddb0((LBTile*)pMapTile, "LocalMapQuestMarkerTemplate", 0);
                marker->Set(DAT_011da350, mapPosition.x, true);
                marker->Set(DAT_011da34c, mapPosition.y, true);
                marker->Set(0xfcc, "glow_hud_compass_pc_marker.dds", true);
                marker->Set(0xfaa, 28);
                marker->Set(0xfad, 5.0f, true);
                {
                    LBValue* value = (LBValue*)marker->GetValue(0xff5);
                    value->RemoveFromReactions();
                    value->Tile_Value_AddRefValueAction(2000, parent, 0xff5);
                    value->Tile_Value_SetFloat(0);
                }
            }
        }
    }
}

// Pick the target for a reference: the last enabled entry's target, the default target, or the reference itself.

class F7E0Ref
{
  public:
    bool IsPersistent();
};

struct F7E0Flag
{
    bool m_bEnableState;
};

class F7E0FlagList
{
  public:
    unsigned int GetSize();
    F7E0Flag* GetAt(int iIndex);
};

class F7E0TargetList
{
  public:
    unsigned int GetSize();
    F7E0Ref*& GetAt(int iIndex) const;
};


class F7E0Picker
{
  public:
    int unk000;
    int unk004;
    int unk008;
    int unk00C;
    int unk010;
    int unk014;
    int unk018;
    int unk01C;
    int unk020;
    int unk024;
    int unk028;
    int unk02C;
    int unk030;
    int unk034;
    int unk038;
    int unk03C;
    int unk040;
    int unk044;
    int unk048;
    int unk04C;
    int unk050;
    int unk054;
    int unk058;
    int unk05C;
    int unk060;
    int unk064;
    int unk068;
    int unk06C;
    int unk070;
    int unk074;
    int unk078;
    int unk07C;
    int unk080;
    int unk084;
    int unk088;
    int unk08C;
    int unk090;
    int unk094;
    int unk098;
    int unk09C;
    int unk0A0;
    int unk0A4;
    int unk0A8;
    int unk0AC;
    int unk0B0;
    int unk0B4;
    int unk0B8;
    int unk0BC;
    int unk0C0;
    int unk0C4;
    int unk0C8;
    int unk0CC;
    int unk0D0;
    int unk0D4;
    int unk0D8;
    int unk0DC;
    int unk0E0;
    int unk0E4;
    int unk0E8;
    int unk0EC;
    int unk0F0;
    int unk0F4;
    int unk0F8;
    int unk0FC;
    int unk100;
    int unk104;
    int unk108;
    int unk10C;
    int unk110;
    F7E0Ref* m_pkDefault;

    F7E0Ref* SelectTarget(F7E0Ref* apRef, PathingPath* apPathToRef);
};

// Returns the last flagged target from pkData's target list when pkRef is persistent, else m_pkDefault or pkRef; returns 0 for empty data.
// @fnv 0x0079f7e0
// pdb: MapMenu::GetWorldMapTrackingRef | MapMenu.obj | retail, call graph (shared callers), high
// pdb params: apRef, apPathToRef
// pdb locals: ptrackingRef, bfound, ispaceCt
F7E0Ref* F7E0Picker::SelectTarget(F7E0Ref* apRef, PathingPath* apPathToRef)
{
    F7E0Ref* pkResult = 0;
    if (!apPathToRef || (!reinterpret_cast<F7E0FlagList*>(&apPathToRef->Spaces)->GetSize() && !(*reinterpret_cast<F7E0TargetList*>(&apPathToRef->Doors)).GetSize()))
    {
        pkResult = 0;
    }
    else if (apRef && apRef->IsPersistent())
    {
        bool bFound = false;
        for (int i = reinterpret_cast<F7E0FlagList*>(&apPathToRef->Spaces)->GetSize() - 1; !bFound && i >= 0; i--)
        {
            if (reinterpret_cast<F7E0FlagList*>(&apPathToRef->Spaces)->GetAt(i)->m_bEnableState && (unsigned int)i < (*reinterpret_cast<F7E0TargetList*>(&apPathToRef->Doors)).GetSize())
            {
                pkResult = (*reinterpret_cast<F7E0TargetList*>(&apPathToRef->Doors)).GetAt(i);
                bFound = true;
            }
        }
        if (!bFound)
            pkResult = m_pkDefault;
    }
    else
    {
        pkResult = apRef;
    }
    return pkResult;
}

namespace fnv_0079f8d0 {
struct RefHandle053
{
    TESObjectREFR* Modelloader_GetReferencedThis();
};
struct Ref053 : TESObjectREFR
{
    RefHandle053* FUN_00568e50();
    bool TESObjectREFR_GetInterior();
};
struct PathArray053
{
    TESObjectREFR** data;
    unsigned int size, capacity, grow;
    unsigned int FUN_0044ddc0();
    TESObjectREFR*& GetElementAddress16(unsigned int);
};
double __cdecl ForwardFloatAndInt(float, int);
float __cdecl NiSqrt_004579e0(float);
float __cdecl NiATan2(float, float);
struct Map053 : MapMenu
{
    void MapMenu_CreateWaypointPath(TESObjectREFR*, TESObjectREFR*, PathingPath*, int);
};
// @fnv 0x0079f8d0
// src: XBOX_PDB 0x0079f8d0
// pdb: MapMenu::CreateWaypointPath | MapMenu.obj | retail, string-set bridge, high
// pdb params: apStartRef, apTargetRef, apPathToTarget, aiID
// pdb locals: startLoc, istartDoorIndex, ptargetTile, targetLoc, pstartTile, fmapWidth, iendDoorIndex, fmapHeight, waypointList, idoorCt, pdoorRef, pwaypointTile, markerTilePos, pwaypointObj, waypoint1, plineTile, waypoint2
void Map053::MapMenu_CreateWaypointPath(TESObjectREFR* apStartRef, TESObjectREFR* apTargetRef, PathingPath* apPathToTarget, int aiID)
{
    if (!apStartRef || !apTargetRef || !apPathToTarget)
        return;
    BSSimpleList<Tile*> first;
    MapPoint3 endPos = WorldToMapPosition(reinterpret_cast<const MapPoint3&>(*static_cast<const TESObjectREFR*>(apStartRef)->GetPos()), apStartRef->GetParentWorldSpace());
    Tile* width;
    MapPoint3 height = WorldToMapPosition(reinterpret_cast<const MapPoint3&>(*static_cast<const TESObjectREFR*>(apTargetRef)->GetPos()), apTargetRef->GetParentWorldSpace());
    Tile* startPos = 0;
    width = 0;
    startPos = DAT_011da368->CreateTileFromTemplate(pMapTile, "WaypointTemplate", 0);
    startPos->Set(DAT_011da350, endPos.x, true);
    startPos->Set(DAT_011da34c, endPos.y, true);
    startPos->Set(0xfaa, aiID);
    startPos->Set(0xfa9, 0.0f, true);
    if (((TESForm*)_FNV_GetObjectReference((RefH*)apStartRef))->GetFormType() == 0x1c &&
        ((Ref053*)((Ref053*)apStartRef)->FUN_00568e50()->Modelloader_GetReferencedThis())->TESObjectREFR_GetInterior())
        startPos->Set(0x1004, 1);
    first.AddTail(startPos);
    int waypoints = 0;
    float last;
    int begin = (*reinterpret_cast<PathArray053*>(&apPathToTarget->Doors)).FUN_0044ddc0() - 1;
    for (unsigned int i = 0; i < (*reinterpret_cast<PathArray053*>(&apPathToTarget->Doors)).FUN_0044ddc0(); i++)
    {
        if ((*reinterpret_cast<PathArray053*>(&apPathToTarget->Doors)).GetElementAddress16(i) == apStartRef ||
            ((Ref053*)(*reinterpret_cast<PathArray053*>(&apPathToTarget->Doors)).GetElementAddress16(i))->FUN_00568e50()->Modelloader_GetReferencedThis() == apStartRef)
            waypoints = i + 1;
        if ((*reinterpret_cast<PathArray053*>(&apPathToTarget->Doors)).GetElementAddress16(i) == apTargetRef ||
            ((Ref053*)(*reinterpret_cast<PathArray053*>(&apPathToTarget->Doors)).GetElementAddress16(i))->FUN_00568e50()->Modelloader_GetReferencedThis() == apTargetRef)
            begin = i - 1;
    }
    for (int j = waypoints; j <= begin; j++)
    {
        TESObjectREFR* ref = !((Ref053*)(*reinterpret_cast<PathArray053*>(&apPathToTarget->Doors)).GetElementAddress16(j))->TESObjectREFR_GetInterior() ? (*reinterpret_cast<PathArray053*>(&apPathToTarget->Doors)).GetElementAddress16(j) : 0;
        if (!ref)
            ref = ((Ref053*)(*reinterpret_cast<PathArray053*>(&apPathToTarget->Doors)).GetElementAddress16(j))->FUN_00568e50()->Modelloader_GetReferencedThis();
        if (ref && !((Ref053*)ref)->TESObjectREFR_GetInterior())
        {
            Tile* middle = DAT_011da368->CreateTileFromTemplate(pMapTile, "WaypointTemplate", 0);
            MapPoint3 middlePos = WorldToMapPosition(reinterpret_cast<const MapPoint3&>(*static_cast<const TESObjectREFR*>(ref)->GetPos()), ref->GetParentWorldSpace());
            middle->Set(DAT_011da350, middlePos.x, true);
            middle->Set(DAT_011da34c, middlePos.y, true);
            middle->Set(0xfaa, aiID);
            if (((Ref053*)((Ref053*)(*reinterpret_cast<PathArray053*>(&apPathToTarget->Doors)).GetElementAddress16(j))->FUN_00568e50()->Modelloader_GetReferencedThis())->TESObjectREFR_GetInterior())
                middle->Set(0x1004, 1);
            first.AddTail(middle);
        }
    }
    width = DAT_011da368->CreateTileFromTemplate(pMapTile, "WaypointTemplate", 0);
    width->Set(DAT_011da350, height.x, true);
    width->Set(DAT_011da34c, height.y, true);
    width->Set(0xfaa, aiID);
    width->Set(0xfa9, 0.0f, true);
    first.AddTail(width);
    last = pMapTile ? pMapTile->GetFloat(0xfcd) : 0.0f;
    float finish = pMapTile ? pMapTile->GetFloat(0xfce) : 0.0f;
    for (BSSimpleList<Tile*>* node = &first; node && node->GetItem() && node->GetNext(); node = node->GetNext())
    {
        Tile* line = DAT_011da368->CreateTileFromTemplate(node->GetItem(), "PathLineTemplate", 0);
        NiPoint2 b(node->GetItem()->GetFloat(DAT_011da350), node->GetItem()->GetFloat(DAT_011da34c));
        NiPoint2 a(node->GetNext()->GetItem()->GetFloat(DAT_011da350),
                          node->GetNext()->GetItem()->GetFloat(DAT_011da34c));
        line->Set(0xfaa, aiID);
        line->Set(0x1004,
                  NiSqrt_004579e0(ForwardFloatAndInt((a.x - b.x) * last, 2) + ForwardFloatAndInt((a.y - b.y) * finish, 2)),
                  true);
        line->Set(0xffa, -NiATan2(a.y - b.y, a.x - b.x), true);
        if (line->GetParent()->IsTraitNonZero(0x1004))
            line->Set(0xfcc, "Interface\\Worldmap\\waypoint_path_interior.dds", true);
    }
}
}  // namespace fnv_0079f8d0

struct InsertTile;
struct InsertAction
{
    void RemoveFromReactions();
    void Tile_Value_AddRefValueAction(int, InsertTile*, int);
    void AppendFloatAction(int, float);
    void Tile_Value_SetFloat(int);
};
struct CloneTile
{
    InsertTile* FUN_00a1ddb0();
};
struct InsertTile
{
    CloneTile* Tile_GetMenu(InsertTile*, const char*, int);
    void* Tile_GetValue(int);
    void FUN_00700320(int, int);
    void Tile_Set_00a01350(int, const char*, bool);
    float FUN_00a011b0(int);
    InsertAction* FindTraitValue(int);
};
struct FUN_007a62e0
{
    InsertTile* tile;
    void* data;
    unsigned int flags;
    FUN_007a62e0(InsertTile*, void* const&);
};
typedef int(__cdecl* InsertCompare)(FUN_007a62e0*, FUN_007a62e0*);
struct InsertList
{
    unsigned int first, last;
    void BSSimpleList_ActiveEffect_Insert(FUN_007a62e0*, InsertCompare);
    void FUN_00905820(FUN_007a62e0* const&);
};
void* __cdecl operator new(unsigned int);
void __cdecl operator delete(void*);
extern const char DAT_0106f860[];
extern int __cdecl Tile_AddUserTrait(const char*, int);
struct ListInserter
{
    unsigned int unk00;
    InsertList items;
    InsertTile* root;
    unsigned int unk10, unk14;
    const char* templateName;
    unsigned short nextID, unk1e;
    bool ListBox_unsigned_int_GetFlag(unsigned int);
    void ListBox_TESQuest_Synchronize();
    void AccumulateTileHeight(InsertTile*);
    void UpdateScrollTraits_007a6920();
    int GetRaceCount();
    InsertTile* ListBox_TESQuest_AddItem(void*, const char*, InsertCompare, const char*);
};
// @fnv 0x007a1dd0
// src: XBOX_DEBUG_PDB 0x007a1dd0
// pdb: ListBox<TESQuest *>::AddItem | MapMenu.obj | debug, call graph, high
// pdb params: aAssociatedData, apcItemString, apCompareFn, apcTemplateName
// pdb locals: pnew, pheight
InsertTile* ListInserter::ListBox_TESQuest_AddItem(void* aAssociatedData, const char* apcItemString, InsertCompare apCompareFn,
                                                 const char* apcTemplateName)
{
    if (root && (templateName || apcTemplateName))
    {
        InsertTile* pTile = root->Tile_GetMenu(root, apcTemplateName ? apcTemplateName : templateName, 0)->FUN_00a1ddb0();
        InsertAction* action;
        if (!pTile->Tile_GetValue(0xfaa))
            pTile->FUN_00700320(0xfaa, -1);
        if (apcItemString)
            pTile->Tile_Set_00a01350(0xfc4, apcItemString, true);
        if (apCompareFn)
        {
            items.BSSimpleList_ActiveEffect_Insert(new FUN_007a62e0(pTile, aAssociatedData), apCompareFn);
            if (ListBox_unsigned_int_GetFlag(0))
                ListBox_TESQuest_Synchronize();
        }
        else
        {
            items.FUN_00905820(new FUN_007a62e0(pTile, aAssociatedData));
            if (ListBox_unsigned_int_GetFlag(0))
            {
                AccumulateTileHeight(pTile);
                UpdateScrollTraits_007a6920();
            }
            pTile->FUN_00700320(0xfac, nextID++);
        }
        if (GetRaceCount() == 1 && root->FUN_00a011b0(Tile_AddUserTrait(DAT_0106f860, -1)) > 0.0)
        {
            action = root->FindTraitValue(0xfb0);
            action->RemoveFromReactions();
            action->Tile_Value_AddRefValueAction(2000, pTile, 0xfb0);
            action->AppendFloatAction(2003, root->FUN_00a011b0(Tile_AddUserTrait(DAT_0106f860, -1)));
            action->Tile_Value_SetFloat(0);
        }
        return pTile;
    }
    else
        return 0;
}

struct MyTile;
struct MyValue
{
    void RemoveFromReactions();
    void Tile_Value_AddRefValueAction(int, MyTile*, int);
    void AppendFloatAction(int, float);
    void Tile_Value_SetFloat(int);
};
struct MyTile
{
    int Tile_GetValue(int);
    void FUN_00700320(int, int);
    void Tile_Set_00a01350(int, const char*, int);
};
struct MyMaker
{
    MyTile* FUN_00a1ddb0();
};
struct MyParent
{
    MyMaker* Tile_GetMenu(MyParent*, const char*, int);
    MyValue* FindTraitValue(int);
    float FUN_00a011b0(int);
};
struct MyItem
{
    MyTile* tile;
    int object;
    char isFilteredOut;
    MyItem(MyTile* t, int* o);
};
struct MyList
{
    MyItem* item;
    MyList* next;
    void BSSimpleList_ActiveEffect_Insert(MyItem*, int (*)(MyItem*, MyItem*));
    void AddTail(MyItem* const&);
};
int __cdecl Tile_AddUserTrait(const char*, int);
extern const char _kListBoxNumFiltered[];
extern double _DAT_01012060;

struct MyBox
{
    virtual void vfn_00();
    MyList list;
    MyParent* parentTile;
    MyTile* selected;
    MyTile* scrollBar;
    const char* templateName;
    unsigned short itemCount;
    bool ListBox_unsigned_int_GetFlag(unsigned int);
    void AccumulateTileHeight(MyTile*);
    void ListBox_BGSNote_Synchronize();
    void ListBox_BGSNote_SetTotalListHeight();
    int GetRaceCount();
    MyTile* ListBox_BGSNote_AddItem(int aAssociatedData, const char* apcItemString, int (*apCompareFn)(MyItem*, MyItem*), const char* apcTemplateName);
};

// @fnv 0x007a2930
// src: XBOX_DEBUG_PDB 0x007a2930
// pdb: ListBox<BGSNote *>::AddItem | MapMenu.obj | debug, call graph, high
// pdb params: aAssociatedData, apcItemString, apCompareFn, apcTemplateName
// pdb locals: pnew, pheight
MyTile* MyBox::ListBox_BGSNote_AddItem(int aAssociatedData, const char* apcItemString, int (*apCompareFn)(MyItem*, MyItem*), const char* apcTemplateName)
{
    if (parentTile && (templateName || apcTemplateName))
    {
        MyTile* tile_2 =
            parentTile->Tile_GetMenu(parentTile, apcTemplateName ? apcTemplateName : templateName, 0)->FUN_00a1ddb0();
        if (!tile_2->Tile_GetValue(4010))
            tile_2->FUN_00700320(4010, -1);
        if (apcItemString)
            tile_2->Tile_Set_00a01350(4036, apcItemString, 1);
        if (apCompareFn)
        {
            list.BSSimpleList_ActiveEffect_Insert(new MyItem(tile_2, &aAssociatedData), apCompareFn);
            if (ListBox_unsigned_int_GetFlag(0))
                ListBox_BGSNote_Synchronize();
        }
        else
        {
            list.AddTail(new MyItem(tile_2, &aAssociatedData));
            if (ListBox_unsigned_int_GetFlag(0))
            {
                AccumulateTileHeight(tile_2);
                ListBox_BGSNote_SetTotalListHeight();
            }
            tile_2->FUN_00700320(4012, itemCount++);
        }
        if (GetRaceCount() == 1 && parentTile->FUN_00a011b0(Tile_AddUserTrait(_kListBoxNumFiltered, -1)) > _DAT_01012060)
        {
            MyValue* value = parentTile->FindTraitValue(4016);
            value->RemoveFromReactions();
            value->Tile_Value_AddRefValueAction(2000, tile_2, 4016);
            value->AppendFloatAction(2003, parentTile->FUN_00a011b0(Tile_AddUserTrait(_kListBoxNumFiltered, -1)));
            value->Tile_Value_SetFloat(0);
        }
        return tile_2;
    }
    else
    {
        return 0;
    }
}

struct NoteFilterTile : Tile
{
    float FUN_00a011b0(int);
    void FUN_00715c60(int, int);
};
struct NoteFilterItem
{
    NoteFilterTile* tile;
    BGSNote* note;
    bool filtered;
};
struct NoteFilterList
{
    NoteFilterItem* item;
    NoteFilterList* next;
    NoteFilterItem*& FUN_006815c0();
    NoteFilterList* FUN_00726070();
};
struct NoteFilterBox : NoteFilterList
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual NoteFilterTile* GetTile(int, bool);
    NoteFilterTile* parent;
    NoteFilterTile* selected;
    Tile* scrollbar;
    const char* templateName;
    unsigned short count;
    float height;
    void AccumulateTileHeight(NoteFilterTile*);
    void ListBox_BGSNote_SetTotalListHeight();
    NoteFilterTile* ListBox_BGSNote_GetLastItem();
    void UpdateHighlightBox();
    void ApplyNoteFilter(bool (*apFilterFn)(BGSNote*));
};
// @fnv 0x007a2e30
// pdb: ListBox<BGSNote *>::Filter | MapMenu.obj | retail, call graph, high
// pdb params: apFilterFn
// pdb locals: isaveHLIndex, uifilterCount, pnode
void NoteFilterBox::ApplyNoteFilter(bool (*apFilterFn)(BGSNote*))
{
    int filteredCount = 0;
    int selectedIndex = -1;
    static int numFiltered = Tile_AddUserTrait("_num_filtered", -1);
    count = 0;
    height = 0.0f;
    for (NoteFilterList* node = this; node && node->FUN_006815c0(); node = node->FUN_00726070())
    {
        node->FUN_006815c0()->filtered = apFilterFn && apFilterFn(node->FUN_006815c0()->note);
        if (node->FUN_006815c0()->filtered)
        {
            if (node->FUN_006815c0()->tile == selected)
            {
                selectedIndex = (int)node->FUN_006815c0()->tile->FUN_00a011b0(0xfac);
                selected = 0;
            }
            node->FUN_006815c0()->tile->Set(0xfac, -1);
            ++filteredCount;
        }
        else
        {
            if (selectedIndex >= 0 && count == selectedIndex)
                selected = node->FUN_006815c0()->tile;
            node->FUN_006815c0()->tile->Set(0xfac, count++);
            AccumulateTileHeight(node->FUN_006815c0()->tile);
        }
    }
    parent->FUN_00715c60(numFiltered, filteredCount);
    ListBox_BGSNote_SetTotalListHeight();
    if (!selected && selectedIndex >= 0)
        selected = GetTile(selectedIndex, false);
    if (!selected && selectedIndex >= 0)
        selected = ListBox_BGSNote_GetLastItem();
    UpdateHighlightBox();
}

int __cdecl Tile_AddUserTrait(const char* pcName, int iDefault);

class MenuItem7A3
{
  public:
    void ListBox_BGSNote_SetEnabled(bool bEnabled);

    int unk00;
    int unk04;
    int unk08;
    Tile* m_pkTile;
};

// Sets the _enabled trait on the menu item's tile to the given boolean value.
// @fnv 0x007a30e0
// src: XBOX_PDB 0x007a30e0
// pdb: ListBox<BGSNote *>::SetEnabled | MapMenu.obj | retail, call graph (shared callers), medium
// pdb params: abVal
void MenuItem7A3::ListBox_BGSNote_SetEnabled(bool bEnabled)
{
    static int s_iEnabledTrait = Tile_AddUserTrait("_enabled", -1);
    m_pkTile->SetInt(s_iEnabledTrait, bEnabled);
}

int Tile_TextToTrait(const char* apName);
float BSMIN(float a, float b);

Tile* __fastcall GetRootMenuTile(Tile*);

InterfaceManager* GetInterfaceManager_7a3580();
bool IsMenuMode_7a3580();

struct ListBoxStandIn_7a3580
{
    virtual void SetSelected(Tile* apTile);
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual Tile* GetTileAt(unsigned int auiIndex);

    int unk04;
    int unk08;
    Tile* pListTile;
    int unk10;
    Tile* m_pHighlightedTile;
    int unk18;
    int unk1c;
    int unk20;
    float fScrollPos;
    float fScrollValue;

    unsigned int GetCount(int aiArg);
    void UpdateScrollSelection(bool abPlayFocusSound);
};

// @fnv 0x007a3580
// pdb: ListBox<BGSNote *>::RestoreListState | MapMenu.obj | retail, call graph, high
// pdb params: abPlayFocusSound
// pdb locals: pnewHighlight
void ListBoxStandIn_7a3580::UpdateScrollSelection(bool abPlayFocusSound)
{
    Tile* pTile = 0;
    if (pListTile && m_pHighlightedTile)
    {
        m_pHighlightedTile->Set(Tile_TextToTrait("_current_value"), fScrollValue, false);
        m_pHighlightedTile->SetTraitFloat(Tile_TextToTrait("_SetInCode"), 1.0f);
        pTile = GetTileAt((unsigned int)BSMIN(fScrollPos, GetCount(0) - 1.0));
        GetInterfaceManager_7a3580()->InterfaceManager_SetCurrentFocusTarget(pTile, 0xfc3, abPlayFocusSound);
        SetSelected(pTile);
        if (!IsMenuMode_7a3580())
        {
            if (pTile)
            {
                GetRootMenuTile(pListTile)->GetMenu()->HandleMouseoverTileAlt((int)pTile->GetFloat(0xfaa), pTile);
            }
            SetSelected(0);
        }
    }
}

struct InsertBox
{
    virtual void vfn_00();
    LBList list;
    LBTile* parentTile;
    Tile* selected;
    Tile* scrollBar;
    const char* templateName;
    unsigned short itemCount;
    bool ListBox_unsigned_int_GetFlag(unsigned int);
    void AccumulateTileHeight(Tile*);
    int GetRaceCount();
    void ProcessEntries_007a7260();
    void ListBox_TESObjectREFR_SetTotalListHeight();
    Tile* ListBox_TESObjectREFR_AddItem(int item, const char* text, int (*sortFunc)(LBItem*, LBItem*), const char* altTemplate);
};
// Creates a tile for an item via the parent menu, sets its text and value, adds it to the list (sorted or appended), and updates the filtered-count value.
// @fnv 0x007a3820
// src: COMMUNITY 0x007a3820
// pdb: ListBox<TESObjectREFR *>::AddItem | MapMenu.obj | debug, object-file run extension, low
// pdb params: aAssociatedData, apcItemString, apCompareFn, apcTemplateName
// pdb locals: pnew, pheight
Tile* InsertBox::ListBox_TESObjectREFR_AddItem(int item, const char* text, int (*sortFunc)(LBItem*, LBItem*), const char* altTemplate)
{
    if (parentTile && (templateName || altTemplate))
    {
        Tile* tile =
            ((LBMenu*)parentTile->GetMenu())->FUN_00a1ddb0(parentTile, altTemplate ? altTemplate : templateName, 0);
        if (!tile->GetValue(0xfaa))
            tile->Set(0xfaa, -1);
        if (text)
            tile->Set(0xfc4, text, true);
        if (sortFunc)
        {
            list.BSSimpleList_ActiveEffect_Insert(new LBItem(tile, &item), sortFunc);
            if (ListBox_unsigned_int_GetFlag(0))
                ProcessEntries_007a7260();
        }
        else
        {
            list.AddTail(new LBItem(tile, &item));
            if (ListBox_unsigned_int_GetFlag(0))
            {
                AccumulateTileHeight(tile);
                ListBox_TESObjectREFR_SetTotalListHeight();
            }
            tile->Set(0xfac, itemCount++);
        }
        if (GetRaceCount() == 1 && parentTile->FUN_00a011b0(Tile_AddUserTrait(_kListBoxNumFiltered, -1)) > _DAT_01012060)
        {
            LBValue* value = parentTile->FindTraitValue(0xfb0);
            value->RemoveFromReactions();
            value->Tile_Value_AddRefValueAction(0x7d0, tile, 0xfb0);
            value->AppendFloatAction(0x7d3, parentTile->FUN_00a011b0(Tile_AddUserTrait(_kListBoxNumFiltered, -1)));
            value->Tile_Value_SetFloat(0);
        }
        return tile;
    }
    else
    {
        return 0;
    }
}

namespace fnv_007a44e0 {
struct InsertBox : LBox
{
    void ListBox_BGSQuestObjective_Synchronize();
    void ListBox_BGSQuestObjective_SetTotalListHeight();
    Tile* MapMenuObjectivesList_Append(int object, const char* text, int (*sort)(LBItem*, LBItem*), const char* alt);
};
// @fnv 0x007a44e0
// src: COMMUNITY 0x007a44e0
// pdb: ListBox<BGSQuestObjective *>::AddItem | MapMenu.obj | debug, object-file run extension, low
// pdb params: aAssociatedData, apcItemString, apCompareFn, apcTemplateName
// pdb locals: pnew, pheight
Tile* InsertBox::MapMenuObjectivesList_Append(int object, const char* text, int (*sort)(LBItem*, LBItem*), const char* alt)
{
    if (parentTile && (templateName || alt))
    {
        Tile* tile_2 = ((LBMenu*)parentTile->GetMenu())->FUN_00a1ddb0(parentTile, alt ? alt : templateName, 0);
        LBValue* value;
        if (!tile_2->GetValue(0xfaa))
            tile_2->Set(0xfaa, -1);
        if (text)
            tile_2->Set(0xfc4, text, true);
        if (sort)
        {
            list.BSSimpleList_ActiveEffect_Insert(new LBItem(tile_2, &object), sort);
            if (ListBox_unsigned_int_GetFlag(0))
                ListBox_BGSQuestObjective_Synchronize();
        }
        else
        {
            {
                list.AddTail(new LBItem(tile_2, &object));
                if (ListBox_unsigned_int_GetFlag(0))
                {
                    AccumulateTileHeight(tile_2);
                    ListBox_BGSQuestObjective_SetTotalListHeight();
                }
                tile_2->Set(0xfac, itemCount++);
            }
        }
        if (GetRaceCount() == 1 && parentTile->FUN_00a011b0(Tile_AddUserTrait(_kListBoxNumFiltered, -1)) > 0.0)
        {
            value = parentTile->FindTraitValue(0xfb0);
            value->RemoveFromReactions();
            value->Tile_Value_AddRefValueAction(0x7d0, tile_2, 0xfb0);
            value->AppendFloatAction(0x7d3, parentTile->FUN_00a011b0(Tile_AddUserTrait(_kListBoxNumFiltered, -1)));
            value->Tile_Value_SetFloat(0);
        }
        return tile_2;
    }
    else
        return 0;
}
}  // namespace fnv_007a44e0

struct FilterItem
{
    LBTile* tile;
    BGSQuestObjective* object;
    bool filtered;
};
struct FilterNode
{
    FilterItem* item;
    FilterNode* next;
    FilterItem*& FUN_006815c0();
    FilterNode* FUN_00726070();
};
struct FilterVirtual
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual LBTile* v5(int, bool);
};
struct FilterTile
{
    void FUN_00715c60(int, int);
};
struct FilterHost : FilterVirtual, FilterNode
{
    FilterTile* parent;
    LBTile* selected;
    LBTile* scroll;
    const char* templateName;
    unsigned short count;
    float height;
    void AccumulateTileHeight(LBTile*);
    void ListBox_BGSQuestObjective_SetTotalListHeight();
    LBTile* ListBox_BGSQuestObjective_GetLastItem();
    void UpdateSelectionState();
    void ApplyObjectiveFilter(bool (*apFilterFn)(BGSQuestObjective*));
};
struct FilterItemTile
{
    void FUN_00700320(int, int);
};
// Marks each item filtered by predicate, hides filtered tiles, renumbers visible ones, updates the filtered count and reselects a tile.
// @fnv 0x007a49e0
// pdb: ListBox<BGSQuestObjective *>::Filter | MapMenu.obj | retail, call graph, high
// pdb params: apFilterFn
// pdb locals: isaveHLIndex, uifilterCount, pnode
void FilterHost::ApplyObjectiveFilter(bool (*apFilterFn)(BGSQuestObjective*))
{
    int filteredCount = 0;
    int selectedIndex = -1;
    static int numFilteredTrait = Tile_AddUserTrait("_num_filtered", -1);
    count = 0;
    height = 0.0f;
    for (FilterNode* node = this; node && node->FUN_006815c0(); node = node->FUN_00726070())
    {
        node->FUN_006815c0()->filtered = apFilterFn && apFilterFn(node->FUN_006815c0()->object);
        if (node->FUN_006815c0()->filtered)
        {
            if (node->FUN_006815c0()->tile == selected)
            {
                selectedIndex = (int)node->FUN_006815c0()->tile->FUN_00a011b0(0xfac);
                selected = 0;
            }
            ((FilterItemTile*)node->FUN_006815c0()->tile)->FUN_00700320(0xfac, -1);
            filteredCount++;
        }
        else
        {
            if (selectedIndex >= 0 && count == selectedIndex)
                selected = node->FUN_006815c0()->tile;
            ((FilterItemTile*)node->FUN_006815c0()->tile)->FUN_00700320(0xfac, count++);
            AccumulateTileHeight(node->FUN_006815c0()->tile);
        }
    }
    parent->FUN_00715c60(numFilteredTrait, filteredCount);
    ListBox_BGSQuestObjective_SetTotalListHeight();
    if (!selected && selectedIndex >= 0)
        selected = v5(selectedIndex, false);
    if (!selected && selectedIndex >= 0)
        selected = ListBox_BGSQuestObjective_GetLastItem();
    UpdateSelectionState();
}

struct FUN_007a5730_node
{
    FNVEmitter** Slot();
    FUN_007a5730_node* Next();
};

struct FUN_007a5730_item
{
    Tile* tile;
    int object;
    unsigned char filtered;
};

struct FUN_007a5730_self
{
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual Tile* vfn_14(int, bool);
    void* headItem;
    void* headNext;
    Tile* parentTile;
    Tile* selected;
    int selIdx;
    int unk18;
    unsigned short count;
    float scroll;
    Tile* Pick();
    void Refresh();
    void Finish();
    void Relink(Tile*);
};

int __cdecl Stamp();
int __cdecl LookupSetting(const char*, int);

// Applies filter to each item, marks filtered items, updates selection and counts, then refreshes and finishes the list.
// @fnv 0x007a5730
// src: XBOX_PDB 0x007a5730
// pdb: ListBox<TESChallenge *>::Filter | MapMenu.obj | retail, call graph (shared callers), high
// pdb params: apFilterFn
// pdb locals: isaveHLIndex, uifilterCount, pnode
void FUN_007a5730_shell::ListBox_TESChallenge_Filter(bool (*apFilterFn)(TESChallenge*))
{
    int filteredCount = 0;
    int selIdx = -1;
    static int numFiltered = LookupSetting("_num_filtered", -1);
    ((FUN_007a5730_self*)this)->count = 0;
    ((FUN_007a5730_self*)this)->scroll = 0.0f;
    FUN_007a5730_node* node = this ? (FUN_007a5730_node*)((char*)this + 4) : 0;
    for (; node && *node->Slot(); node = node->Next())
    {
        ((FUN_007a5730_item*)*node->Slot())->filtered =
            (apFilterFn && apFilterFn((TESChallenge*)((FUN_007a5730_item*)*node->Slot())->object)) ? 1 : 0;
        if (((FUN_007a5730_item*)*node->Slot())->filtered)
        {
            if (((FUN_007a5730_item*)*node->Slot())->tile == ((FUN_007a5730_self*)this)->selected)
            {
                selIdx = (int)((FUN_007a5730_item*)*node->Slot())->tile->GetFloat(0xfac);
                ((FUN_007a5730_self*)this)->selected = 0;
            }
            ((FUN_007a5730_item*)*node->Slot())->tile->FUN_00700320(0xfac, -1);
            filteredCount++;
        }
        else
        {
            if (selIdx >= 0 && ((FUN_007a5730_self*)this)->count == selIdx)
                ((FUN_007a5730_self*)this)->selected = ((FUN_007a5730_item*)*node->Slot())->tile;
            ((FUN_007a5730_item*)*node->Slot())->tile->FUN_00700320(0xfac, ((FUN_007a5730_self*)this)->count++);
            ((FUN_007a5730_self*)this)->Relink(((FUN_007a5730_item*)*node->Slot())->tile);
        }
    }
    ((FUN_007a5730_self*)this)->parentTile->Set(numFiltered, (unsigned int)filteredCount);
    ((FUN_007a5730_self*)this)->Refresh();
    if (((FUN_007a5730_self*)this)->selected == 0 && selIdx >= 0)
        ((FUN_007a5730_self*)this)->selected = ((FUN_007a5730_self*)this)->vfn_14(selIdx, false);
    if (((FUN_007a5730_self*)this)->selected == 0 && selIdx >= 0)
        ((FUN_007a5730_self*)this)->selected = ((FUN_007a5730_self*)this)->Pick();
    ((FUN_007a5730_self*)this)->Finish();
}

struct FUN_007a6b00_item
{
    Tile* displayTile;
    unsigned int metadata04;
    unsigned char inactive;
};
struct FUN_007a6b00_listNode : SL
{
    FUN_007a6b00_item** FUN_006815c0();
    FUN_007a6b00_listNode* FUN_00726070();
};
struct FUN_007a6b00_shell : FUN_007a1c90
{
    void ListBox_BGSNote_Synchronize();
    void AccumulateTileHeight(Tile*);
    void ListBox_BGSNote_SetTotalListHeight();
    void UpdateHighlightBox();
};
// Resets f1c and f20, assigns sequential indices to active display tiles via Set(0xfac, ...), then calls FUN_007a7080 and UpdateHighlightBox.
// @fnv 0x007a6b00
// src: XBOX_RETAIL_PDB 0x007a6b00
// pdb: ListBox<BGSNote *>::Synchronize | MapMenu.obj | retail, call graph, high
// pdb locals: pnode
void FUN_007a6b00_shell::ListBox_BGSNote_Synchronize()
{
    f1c = 0;
    f20 = 0.0f;
    for (FUN_007a6b00_listNode* node = reinterpret_cast<FUN_007a6b00_listNode*>(static_cast<SL*>(this));
         node != 0 && *node->FUN_006815c0() != 0; node = node->FUN_00726070())
    {
        if ((*node->FUN_006815c0())->inactive == 0)
        {
            (*node->FUN_006815c0())->displayTile->Set(0xfac, static_cast<unsigned short>(f1c++));
            AccumulateTileHeight((*node->FUN_006815c0())->displayTile);
        }
    }
    ListBox_BGSNote_SetTotalListHeight();
    UpdateHighlightBox();
}

float FUN_004e4430(float fValue);
int BSMAX_00647b70(int iA, int iB);
struct FUN_007a7700_Menu
{
    char pad00[0xc];
    Tile* m_pHighlightedTile;
    char pad10[4];
    Tile* pItemCount;
    char pad18[8];
    float fScrollRange;
    unsigned int GetUnfilteredRaceCount();
    void ListBox_TESObjectREFR_SetTotalListHeight();
};
// Computes the scroll page count from fScrollRange and the tile's page size, then stores _scroll_delta and _number_of_items on the tiles.
// @fnv 0x007a7700
// src: XBOX_RETAIL_PDB 0x007a7700
// pdb: ListBox<TESObjectREFR *>::SetTotalListHeight | MapMenu.obj | retail, call graph, high
// pdb locals: inumPages, flistHeight
void FUN_007a7700_Menu::ListBox_TESObjectREFR_SetTotalListHeight()
{
    if (m_pHighlightedTile)
    {
        float fPageSize = m_pHighlightedTile->FUN_00a011b0(0xfb0);
        int iCount = 1;
        if (fScrollRange > 0.0 && fPageSize > 0.0)
        {
            if (fScrollRange > fPageSize)
                iCount =
                    BSMAX_00647b70((int)FUN_004e4430(GetUnfilteredRaceCount() * (fScrollRange - fPageSize) / fScrollRange) + 1, 2);
            if (iCount > 1)
                m_pHighlightedTile->Set(Tile::GetTraitID("_scroll_delta"), (fScrollRange - fPageSize) / (iCount - 1),
                                        true);
        }
        if (pItemCount)
            pItemCount->Set(Tile::GetTraitID("_number_of_items"), iCount);
    }
}

struct SelectTile;
struct SelectAction
{
    void Tile_Value_AddRefValueAction(int, SelectTile*, int);
    void Tile_Value_SetFloat(int);
};
struct SelectTile
{
    SelectAction* Tile_GetValue(int);
    bool FUN_0071aa80();
    void SetSpeechChallengeFailure_0071aa60(bool);
    void Tile_SetChangeFlag(int);
    SelectTile* Tile_GetChildByName(const char*);
    void FUN_00700320(int, int);
};
extern const char DAT_0106f8c0[], DAT_0106f8ac[], DAT_0106f898[], DAT_0106f894[], DAT_0106f88c[], DAT_0106f884[],
    DAT_0106f87c[];
extern int __cdecl Tile_AddUserTrait(const char*, int);
extern SelectTile* __cdecl Tile_GetTileByName(SelectTile*, const char*);
struct SelectionList
{
    unsigned int unk00, unk04, unk08;
    SelectTile* root;
    SelectTile* selected;
    void UpdateSelectionState();
};
// Updates the root tile's actions and child tiles based on whether a selected tile exists and whether it is enabled.
// @fnv 0x007a7a60
// pdb: ListBox<BGSQuestObjective *>::UpdateHighlightBoxPos | MapMenu.obj | retail, call graph, high
// pdb locals: phighlightY, pselectedHeight, hlBox, tmp
void SelectionList::UpdateSelectionState()
{
    static int DAT_011da4bc = Tile_AddUserTrait(DAT_0106f8c0, -1);
    static int DAT_011da4b8 = Tile_AddUserTrait(DAT_0106f8ac, -1);
    if (root)
    {
        if (selected)
        {
            SelectAction* first = root->Tile_GetValue(DAT_011da4bc);
            SelectAction* second6 = root->Tile_GetValue(DAT_011da4b8);
            first->Tile_Value_AddRefValueAction(2000, selected, 0xfa2);
            first->Tile_Value_SetFloat(0);
            second6->Tile_Value_AddRefValueAction(2000, selected, 0xfb0);
            second6->Tile_Value_SetFloat(0);
            if (selected->FUN_0071aa80())
            {
                SelectTile* container = Tile_GetTileByName(root, DAT_0106f898);
                if (container)
                {
                    SelectTile* part = container->Tile_GetChildByName(DAT_0106f894);
                    if (part)
                    {
                        part->SetSpeechChallengeFailure_0071aa60(true);
                        part->Tile_SetChangeFlag(8);
                        part = container->Tile_GetChildByName(DAT_0106f88c);
                        part->SetSpeechChallengeFailure_0071aa60(true);
                        part->Tile_SetChangeFlag(8);
                        part = container->Tile_GetChildByName(DAT_0106f884);
                        part->SetSpeechChallengeFailure_0071aa60(true);
                        part->Tile_SetChangeFlag(8);
                        part = container->Tile_GetChildByName(DAT_0106f87c);
                        part->SetSpeechChallengeFailure_0071aa60(true);
                        part->Tile_SetChangeFlag(8);
                    }
                    container->SetSpeechChallengeFailure_0071aa60(true);
                    container->Tile_SetChangeFlag(8);
                }
            }
            else
            {
                SelectTile* containerOff4 = Tile_GetTileByName(root, DAT_0106f898);
                if (containerOff4)
                {
                    SelectTile* partOff3 = containerOff4->Tile_GetChildByName(DAT_0106f894);
                    if (partOff3)
                    {
                        partOff3->SetSpeechChallengeFailure_0071aa60(false);
                        partOff3->Tile_SetChangeFlag(8);
                        partOff3 = containerOff4->Tile_GetChildByName(DAT_0106f88c);
                        partOff3->SetSpeechChallengeFailure_0071aa60(false);
                        partOff3->Tile_SetChangeFlag(8);
                        partOff3 = containerOff4->Tile_GetChildByName(DAT_0106f884);
                        partOff3->SetSpeechChallengeFailure_0071aa60(false);
                        partOff3->Tile_SetChangeFlag(8);
                        partOff3 = containerOff4->Tile_GetChildByName(DAT_0106f87c);
                        partOff3->SetSpeechChallengeFailure_0071aa60(false);
                        partOff3->Tile_SetChangeFlag(8);
                    }
                    containerOff4->SetSpeechChallengeFailure_0071aa60(false);
                    containerOff4->Tile_SetChangeFlag(8);
                }
            }
        }
        else
        {
            root->FUN_00700320(DAT_011da4bc, -1);
            root->FUN_00700320(DAT_011da4b8, 0);
        }
    }
}

extern double _gModifierZero;
float __cdecl FUN_004e4430(float);
int __cdecl BSMAX_00647b70(int, int);

struct ScrollList
{
    int unk00;
    int unk04;
    int unk08;
    Tile* m_pHighlightedTile;
    int unk10;
    Tile* pItemCount;
    int unk18;
    int unk1c;
    float fTotalHeight;
    unsigned int GetVisibleCount();
    void ListBox_BGSQuestObjective_SetTotalListHeight();
};

// Computes a scroll delta from the tile's float value and total height, stores it on the tile, and sets the item count on pItemCount.
// @fnv 0x007a7d80
// src: XBOX_PDB 0x007a7d80
// pdb: ListBox<BGSQuestObjective *>::SetTotalListHeight | MapMenu.obj | retail, call graph, medium
// pdb locals: inumPages, flistHeight
void ScrollList::ListBox_BGSQuestObjective_SetTotalListHeight()
{
    if (m_pHighlightedTile)
    {
        float m_fGlyphExtent = m_pHighlightedTile->GetFloat(0xfb0);
        int iCount = 1;
        if (fTotalHeight > _gModifierZero && m_fGlyphExtent > _gModifierZero)
        {
            if (fTotalHeight > m_fGlyphExtent)
            {
                iCount =
                    BSMAX_00647b70((int)FUN_004e4430(GetVisibleCount() * (fTotalHeight - m_fGlyphExtent) / fTotalHeight) + 1, 2);
            }
            if (iCount > 1)
            {
                m_pHighlightedTile->Set(Tile::GetTraitID("_scroll_delta"), (fTotalHeight - m_fGlyphExtent) / (iCount - 1),
                                        true);
            }
        }
        if (pItemCount)
        {
            pItemCount->Set(Tile::GetTraitID("_number_of_items"), iCount);
        }
    }
}

struct FUN_006f48b0
{
    int d[14];
    FUN_006f48b0();
    ~FUN_006f48b0();
    float GetPathLength();
};
typedef FUN_006f48b0 D6200Obj;
bool __cdecl BuildPathWithDoors(void* a, void* b, D6200Obj* o, int c, int d);
// Builds a D6200Obj via BuildPathWithDoors; on success writes o.GetPathLength() to out and returns true, otherwise writes 0.0f and returns false.
// @fnv 0x006d6200
// src: XBOX_RETAIL_PDB 0x006d6200
// pdb: Pathing::ComputeLowPathDistance | Pathfind.obj | retail, call graph, high
// pdb params: aStartLocation, aGoalLocation, apReturnDistance
// pdb locals: tp
bool __cdecl Pathing_ComputeLowPathDistance(void* aStartLocation, void* aGoalLocation, float* apReturnDistance)
{
    D6200Obj o;
    if (BuildPathWithDoors(aStartLocation, aGoalLocation, &o, 0, 1))
    {
        *apReturnDistance = o.GetPathLength();
        return true;
    }
    else
    {
        *apReturnDistance = 0.0f;
        return false;
    }
}

namespace n79 {
struct Item
{
    virtual ~Item();
    void Tile_Release();
};
struct ItemList
{
    void FUN_0057c730(Item** pp);
};
struct Mgr
{
    int m_iWordAt00;
    ItemList m_kNode;
    Item* Tile_GetChildByID(int aiID);
};
}
// @fnv 0x0079f6f0
// src: XBOX_PDB 0x0079f6f0
// pdb: MapMenu::DeletePlayerMarker | MapMenu.obj | retail, upstream name already matches, high
// pdb locals: premove
void Menu::MapMenu_DeletePlayerMarker()
{
    n79::Item* p = reinterpret_cast<n79::Mgr*>(static_cast<MapMenu*>(this)->pMapTile)->Tile_GetChildByID(0x1c);
    if (p)
    {
        reinterpret_cast<n79::Mgr*>(static_cast<MapMenu*>(this)->pMapTile)->m_kNode.FUN_0057c730(&p);
        p->Tile_Release();
        delete p;
    }
    p = reinterpret_cast<n79::Mgr*>(static_cast<MapMenu*>(this)->pMapTile)->Tile_GetChildByID(0x1e);
    while (p)
    {
        reinterpret_cast<n79::Mgr*>(static_cast<MapMenu*>(this)->pMapTile)->m_kNode.FUN_0057c730(&p);
        p->Tile_Release();
        delete p;
        p = reinterpret_cast<n79::Mgr*>(static_cast<MapMenu*>(this)->pMapTile)->Tile_GetChildByID(0x1e);
    }
}

struct ListBoxEnable
{
    virtual void vfn_00();
    int unk04;
    int unk08;
    Tile* pParentTile;
    void ListBox_TESQuest_SetEnabled(bool abVal);
};

// Stores bEnabled into pParentTile under the _enabled trait key.
// @fnv 0x007a2350
// src: XBOX_PDB 0x007a2350
// pdb: ListBox<TESQuest *>::SetEnabled | MapMenu.obj | retail, call graph, high
// pdb params: abVal
void ListBoxEnable::ListBox_TESQuest_SetEnabled(bool abVal)
{
    static int kListBoxEnabled = GetTileValueID("_enabled", -1);
    pParentTile->Set(kListBoxEnabled, abVal);
}

struct Tile;

struct FUN_007a3d20_item
{
    Tile* tile;
    int object;
    unsigned char isFilteredOut;
};

struct FUN_007a3d20_node
{
    FUN_007a3d20_item** FUN_006815c0();
    FUN_007a3d20_node* FUN_00726070();
    FUN_007a3d20_item* item;
    FUN_007a3d20_node* next;
};

int __cdecl FUN_00ec62c0();
int __cdecl Tile_AddUserTrait(const char*, int);

struct FUN_007a3d20_cls
{
    virtual void vfn00();
    virtual void vfn04();
    virtual void vfn08();
    virtual void vfn0c();
    virtual void vfn10();
    virtual Tile* vfn14(int, int);

    FUN_007a3d20_node list;
    Tile* parentTile;
    Tile* selected;
    Tile* scrollBar;
    const char* templateName;
    unsigned short itemCount;
    float unk20;

    void ListBox_TESObjectREFR_Filter(bool (*pfnFilter)(int));
    void ListBox_TESObjectREFR_SetTotalListHeight();
    Tile* ForwardCall_007a6250();
    void UpdateHighlightTraits_007a73e0();
    void AccumulateTileHeight(Tile*);
};

// @fnv 0x007a3d20
// src: COMMUNITY 0x007a3d20
// pdb: ListBox<TESObjectREFR *>::Filter | MapMenu.obj | retail, object-file run extension, low
// pdb params: apFilterFn
// pdb locals: isaveHLIndex, uifilterCount, pnode
void FUN_007a3d20_cls::ListBox_TESObjectREFR_Filter(bool (*pfnFilter)(int))
{
    int count = 0;
    int selIdx = -1;
    static int numFiltered = Tile_AddUserTrait("_num_filtered", -1);

    this->itemCount = 0;
    this->unk20 = 0.0f;

    for (FUN_007a3d20_node* node = this ? &this->list : 0; node != 0 && *node->FUN_006815c0() != 0;
         node = node->FUN_00726070())
    {
        (*node->FUN_006815c0())->isFilteredOut = (pfnFilter != 0 && pfnFilter((*node->FUN_006815c0())->object)) ? 1 : 0;

        if ((*node->FUN_006815c0())->isFilteredOut)
        {
            if ((*node->FUN_006815c0())->tile == this->selected)
            {
                selIdx = (int)(*node->FUN_006815c0())->tile->GetFloat(0xfac);
                this->selected = 0;
            }
            (*node->FUN_006815c0())->tile->FUN_00700320(0xfac, -1);
            count++;
        }
        else
        {
            if (selIdx >= 0 && this->itemCount == selIdx)
                this->selected = (*node->FUN_006815c0())->tile;
            (*node->FUN_006815c0())->tile->FUN_00700320(0xfac, this->itemCount++);
            this->AccumulateTileHeight((*node->FUN_006815c0())->tile);
        }
    }

    this->parentTile->Set(numFiltered, (unsigned int)count);
    this->ListBox_TESObjectREFR_SetTotalListHeight();
    if (this->selected == 0 && selIdx >= 0)
        this->selected = this->vfn14(selIdx, 0);
    if (this->selected == 0 && selIdx >= 0)
        this->selected = this->ForwardCall_007a6250();
    this->UpdateHighlightTraits_007a73e0();
}

int Tile_AddUserTrait(const char* pszName, int iIndex);

class TileOwnerW
{
  public:
    void ListBox_TESChallenge_SetEnabled(bool bValue);

    char m_pad00[0xc];
    Tile* m_pkTile;
};

// Caches the trait index for "_enabled" and sets that trait on m_pkTile to bValue.
// @fnv 0x007a59a0
// src: XBOX_PDB 0x007a59a0
// pdb: ListBox<TESChallenge *>::SetEnabled | MapMenu.obj | retail, call graph, medium
// pdb params: abVal
void TileOwnerW::ListBox_TESChallenge_SetEnabled(bool abEnabled)
{
    static int s_iTrait = Tile_AddUserTrait("_enabled", -1);
    m_pkTile->Set(s_iTrait, abEnabled);
}

struct AQ
{
    void ListBox_BGSNote_SetEnabled(int);
};
struct BQ
{
    void ListBox_TESQuest_SetEnabled(int);
};
struct CQ
{
    void SetEnabledTrait(int);
    int FUN_00825c00();
};
struct RQ
{
    int FUN_0045cd60();
};
bool InterfaceManager_Has360Controller();
struct OwnQ
{
    virtual void v0(), v1(), v2(), v3(), v4();
    virtual void Notify(int a, int b);
    int unk04, unk08, unk0c, unk10, unk14, unk18, unk1c, unk20, unk24, unk28, unk2c, unk30, unk34, unk38, unk3c, unk40,
        unk44, unk48, unk4c, unk50, unk54, unk58, unk5c, unk60, unk64, unk68, unk6c, unk70, unk74, unk78, unk7c, unk80,
        unk84, unk88, unk8c, unk90, unk94, unk98, unk9c, unka0, unka4, unka8, unkac, unkb0, unkb4, unkb8, unkbc, unkc0,
        unkc4, unkc8, unkcc, unkd0, unkd4, unkd8, unkdc, unke0, unke4, unke8, unkec, unkf0, unkf4, unkf8, unkfc, unk100,
        unk104, unk108, unk10c, unk110, unk114, unk118, unk11c, unk120, unk124, unk128, unk12c;
    BQ kB130;
    int unk134, unk138, unk13c, unk140, unk144, unk148, unk14c, unk150, unk154, unk158, unk15c;
    AQ kA160;
    int unk164, unk168, unk16c, unk170, unk174, unk178, unk17c, unk180, unk184, unk188, unk18c, unk190, unk194, unk198,
        unk19c, unk1a0, unk1a4, unk1a8, unk1ac, unk1b0, unk1b4, unk1b8, unk1bc;
    CQ kC1c0;
    void HandleEvent(int aiID, RQ* apTarget);
};
// Dispatches iEvent to call member methods, update fields, or notify when pRef and kC1c0 return equal values.
// @fnv 0x00799690
// pdb: MapMenu::DoLeave | MapMenu.obj | retail, vtable slot, high
// pdb params: aiID, apTarget
void OwnQ::HandleEvent(int aiID, RQ* apTarget)
{
    switch (aiID)
    {
    case 14:
        kA160.ListBox_BGSNote_SetEnabled(1);
        break;
    case 15:
        kB130.ListBox_TESQuest_SetEnabled(1);
        kC1c0.SetEnabledTrait(0);
        break;
        break;
    case 24:
        if (InterfaceManager_Has360Controller() || !unk90)
            unk94 = 0;
        break;
    case -1:
        if (apTarget && apTarget->FUN_0045cd60() == kC1c0.FUN_00825c00())
            Notify(0xf, 0);
        break;
    }
}

namespace fnv_0079a660 {
struct AMPoint
{
    float x, y, z;
};

struct AMSoundNode
{
    BSSoundHandle* FUN_006815c0();  // GetItem
    AMSoundNode* GetHavokWorldObjectCountInSceneGraph_0084e3a0();    // GetNext
};

class AMPlayer
{
  public:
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
    virtual void v00a();
    virtual void v00b();
    virtual void v00c();
    virtual void v00d();
    virtual void v00e();
    virtual void v00f();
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
    virtual void v01a();
    virtual void v01b();
    virtual void v01c();
    virtual void v01d();
    virtual void v01e();
    virtual void v01f();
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
    virtual void v02a();
    virtual void v02b();
    virtual void v02c();
    virtual void v02d();
    virtual void v02e();
    virtual void v02f();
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
    virtual void v03a();
    virtual void v03b();
    virtual void v03c();
    virtual void v03d();
    virtual void v03e();
    virtual void v03f();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v04a();
    virtual void v04b();
    virtual void v04c();
    virtual void v04d();
    virtual void v04e();
    virtual void v04f();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v05a();
    virtual void v05b();
    virtual void v05c();
    virtual void v05d();
    virtual void v05e();
    virtual void v05f();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v06a();
    virtual void v06b();
    virtual void v06c();
    virtual void v06d();
    virtual void v06e();
    virtual void v06f();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v07a();
    virtual void v07b();
    virtual void v07c();
    virtual const AMPoint& GetPosition();  // +0x1f4
};
extern AMPlayer* DAT_011dea3c;

void Interface_ShowSubtitle(const char* apString, BSSoundHandle ahandle, AMPoint aSpeakerLoc, AMPlayer* apTarget, int abForceShow);
int Tile_TextToTrait(const char* pcTrait);
int BSsprintf(char* pcBuffer, unsigned int uiSize, const char* pcFormat, ...);
float BSMIN(float fA, float fB);

struct AMTimer
{
    unsigned int FUN_00825c00();
};
extern AMTimer DAT_011f6394;
extern unsigned int DAT_011da410;
struct AMStringSetting
{
    const char* FUN_00403df0();
};
extern AMStringSetting DAT_011d3960;

struct AMSubtitleText
{
    const char* Modelloader_GetReferencedThis();
};
struct AMSubtitles
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    AMSubtitleText* GetElement(int iIndex);
    void RemoveAt(int iA, int iB);
};


// Updates holotape playback state, displays remaining time on the info tile, and advances to the next subtitle when the current audio node finishes.
// @fnv 0x0079a660
// src: XBOX_RETAIL_PDB 0x0079a660
// pdb: MapMenu::UpdatePlayingSounds | MapMenu.obj | retail, string-set bridge, high
// pdb locals: strtemp, ballSoundsInvalid, inumSounds, ballSoundsLoaded, itotalDuration, psound, iremainingMillis, felapsedMillis
void __fastcall MapMenu_UpdatePlayingSounds(MapMenu* menu)
{
    char acText[64];
    if (menu->bSoundsLoading)
    {
        bool bAllReady = true;
        bool bNonePlayingOld = true;
        int iTotalLoc = 0;
        int iCount = 0;
        for (AMSoundNode* pkNode = &reinterpret_cast<AMSoundNode&>(menu->m_kSoundList); pkNode; pkNode = pkNode->GetHavokWorldObjectCountInSceneGraph_0084e3a0())
        {
            if (pkNode->FUN_006815c0()->IsValid())
            {
                bNonePlayingOld = false;
                if (!reinterpret_cast<AMSoundNode*&>(menu->m_pkActiveSoundList))
                    reinterpret_cast<AMSoundNode*&>(menu->m_pkActiveSoundList) = pkNode;
                if (!pkNode->FUN_006815c0()->GetDuration())
                    bAllReady = false;
                else
                {
                    iTotalLoc += pkNode->FUN_006815c0()->GetDuration();
                    iCount++;
                }
            }
        }
        if (bNonePlayingOld)
        {
            menu->RefreshMapData();
            BSAudio::QInstance()->SetRadioVolume(menu->fOldPipboyRadioVolume);
        }
        else if (bAllReady)
        {
            menu->bSoundsLoading = false;
            menu->fSoundDurationMillis = (iCount - 1) * 500 + iTotalLoc;
            reinterpret_cast<AMSoundNode*&>(menu->m_pkActiveSoundList)->FUN_006815c0()->Play(false);
            reinterpret_cast<unsigned int&>(menu->iSoundPlayStartTime) = DAT_011f6394.FUN_00825c00();
            Interface_ShowSubtitle(reinterpret_cast<AMSubtitles&>(menu->SubtitlesToShow).GetElement(0)->Modelloader_GetReferencedThis(), *reinterpret_cast<AMSoundNode*&>(menu->m_pkActiveSoundList)->FUN_006815c0(),
                         DAT_011dea3c->GetPosition(), DAT_011dea3c, 0);
            reinterpret_cast<AMSubtitles&>(menu->SubtitlesToShow).RemoveAt(0, 1);
        }
    }
    else if (menu->fSoundDurationMillis > 0.0)
    {
        float fTimeOffset = DAT_011f6394.FUN_00825c00() - reinterpret_cast<unsigned int&>(menu->iSoundPlayStartTime);
        int iRemaining = 0;
        fTimeOffset = BSMIN(fTimeOffset, menu->fSoundDurationMillis);
        iRemaining = (int)(menu->fSoundDurationMillis - fTimeOffset);
        BSsprintf(acText, 0x40, "%02d:%02d:%01d %s", iRemaining / 60000, iRemaining % 60000 / 1000,
                     iRemaining % 1000 / 100, DAT_011d3960.FUN_00403df0());
        menu->m_pTiles[13]->Tile_Set_00a01350(Tile_TextToTrait("_ItemStringInfo"), acText, 1);
        menu->m_pTiles[13]->Tile_Set(Tile_TextToTrait("_AudioFileCompletion"), fTimeOffset / menu->fSoundDurationMillis, 1);
    }
    if (reinterpret_cast<AMSoundNode*&>(menu->m_pkActiveSoundList) && !reinterpret_cast<AMSoundNode*&>(menu->m_pkActiveSoundList)->FUN_006815c0()->IsValid())
    {
        if (!DAT_011da410)
            DAT_011da410 = DAT_011f6394.FUN_00825c00();
        if (reinterpret_cast<AMSoundNode*&>(menu->m_pkActiveSoundList)->GetHavokWorldObjectCountInSceneGraph_0084e3a0() && DAT_011f6394.FUN_00825c00() - DAT_011da410 > 500)
        {
            reinterpret_cast<AMSoundNode*&>(menu->m_pkActiveSoundList) = reinterpret_cast<AMSoundNode*&>(menu->m_pkActiveSoundList)->GetHavokWorldObjectCountInSceneGraph_0084e3a0();
            reinterpret_cast<AMSoundNode*&>(menu->m_pkActiveSoundList)->FUN_006815c0()->Play(false);
            DAT_011da410 = 0;
            Interface_ShowSubtitle(reinterpret_cast<AMSubtitles&>(menu->SubtitlesToShow).GetElement(0)->Modelloader_GetReferencedThis(), *reinterpret_cast<AMSoundNode*&>(menu->m_pkActiveSoundList)->FUN_006815c0(),
                         DAT_011dea3c->GetPosition(), DAT_011dea3c, 1);
            reinterpret_cast<AMSubtitles&>(menu->SubtitlesToShow).RemoveAt(0, 1);
        }
        else if (!reinterpret_cast<AMSoundNode*&>(menu->m_pkActiveSoundList)->GetHavokWorldObjectCountInSceneGraph_0084e3a0())
        {
            BSsprintf(acText, 0x40, "00:00:0 %s", DAT_011d3960.FUN_00403df0());
            menu->m_pTiles[13]->Tile_Set_00a01350(Tile_TextToTrait("_ItemStringInfo"), acText, 1);
            menu->m_pTiles[13]->Tile_Set(Tile_TextToTrait("_AudioFileCompletion"), 1.0f, 1);
            menu->m_pTiles[13]->FUN_00700320(0x1004, 0);
            menu->RefreshMapData();
        }
    }
}
}  // namespace fnv_0079a660

extern const double DAT_01012060;
extern float DAT_01056528;

struct PipboyLookup_host
{
    int Query();
};



// If m_i80 is 0x20 or 0x21, pushes a flag based on PipboyLookup Query divided by 0x78 compared to DAT_01012060, with value DAT_01056528.
// @fnv 0x0079c530
// pdb: MapMenu::DoWheelMove | MapMenu.obj | retail, vtable slot, high
// pdb params: aiID, apTarget
void MapMenu::HandleMousewheel(unsigned int aiID, Tile* apTarget)
{
    if (iCurrentPage == 0x21 || iCurrentPage == 0x20)
    {
        static_cast<ZoomMenu*>(this)->MapMenu_ZoomMap(
            (double)(reinterpret_cast<PipboyLookup_host*>(InterfaceManager_GetSingleton())->Query() / 0x78) > DAT_01012060,
            DAT_01056528);
    }
}

namespace fnv_0079cdb0 {
struct MMMapData
{
    int iWidth;   // +0x00
    int iHeight;  // +0x04
    short sMinX;  // +0x08
    short sMinY;  // +0x0a
    short sMaxX;  // +0x0c
    short sMaxY;  // +0x0e
};

class MMTile
{
  public:
    void Tile_Set_00a01350(int m_iValueId, const char* apString, int iFlag);
    void FUN_00715c60(int aiTrait, int aiValue);
    void Tile_Set(int m_iValueId, float fValue, int iFlag);
    void FUN_00700320(int m_iValueId, int iValue);
    void FUN_00707e10(const char* pcName);
    MMTile* Tile_GetChildByID(int aiID);
};

struct MMRefNode;
class MMWorld : public TESWorldSpace
{
  public:
    MMMapData* GetWorldMapData();
    const char* GetWorldMapTextureName();
    MMRefNode* TESWorldSpace_BuildMapMarkerList(int abLocalOnly);
};

struct MMWorldNode
{
    MMWorld** FUN_006815c0();
};
struct MMWorldList
{
    MMWorldNode* TESDataHandler_GetWorldSpaceList();
};
extern MMWorldList* DAT_011c3f2c;

class MMRef;
struct MMRefNode
{
    MMRef** FUN_006815c0();
    MMRefNode* FUN_00726070();
    void FUN_00470470();
    ~MMRefNode();
};

struct MMParent
{
    MMParent* EffectSetting_GetLight();
};
struct MMLocationName
{
    const char* GetReputationTitle();
};
struct MMMarkerData
{
    bool FUN_00438ed0();
    const char* MapMarkerData_GetLocationName();
    MMLocationName* TESMain_GetThread();
    bool FUN_00438ef0();
    int MapMarkerData_GetMarkerType();
};

class MMRef
{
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
    virtual void v0e8();
    virtual void v0ec();
    virtual void v0f0();
    virtual void v0f4();
    virtual void v0f8();
    virtual void v0fc();
    virtual void v100();
    virtual void v104();
    virtual void v108();
    virtual void v10c();
    virtual void v110();
    virtual void v114();
    virtual void v118();
    virtual void v11c();
    virtual void v120();
    virtual void v124();
    virtual void v128();
    virtual void v12c();
    virtual void v130();
    virtual void v134();
    virtual void v138();
    virtual void v13c();
    virtual void v140();
    virtual void v144();
    virtual void v148();
    virtual void v14c();
    virtual void v150();
    virtual void v154();
    virtual void v158();
    virtual void v15c();
    virtual void v160();
    virtual void v164();
    virtual void v168();
    virtual void v16c();
    virtual void v170();
    virtual void v174();
    virtual void v178();
    virtual void v17c();
    virtual void v180();
    virtual void v184();
    virtual void v188();
    virtual void v18c();
    virtual void v190();
    virtual void v194();
    virtual void v198();
    virtual void v19c();
    virtual void v1a0();
    virtual void v1a4();
    virtual void v1a8();
    virtual void v1ac();
    virtual void v1b0();
    virtual void v1b4();
    virtual void v1b8();
    virtual void v1bc();
    virtual void v1c0();
    virtual void v1c4();
    virtual void v1c8();
    virtual void v1cc();
    virtual void v1d0();
    virtual void v1d4();
    virtual void v1d8();
    virtual void v1dc();
    virtual void v1e0();
    virtual void v1e4();
    virtual void v1e8();
    virtual void v1ec();
    virtual void v1f0();
    virtual const MapPoint3& GetPos();  // +0x1f4
    MMParent* TESObjectREFR_GetWorldSpace();
    MMMarkerData* TESObjectREFR_GetMapMarkerData();
    bool FUN_00440da0();
};

struct MMRefList
{
    void FUN_00905820(MMRef** ppkRef);
};

// Extra map helpers absent from the shared MapMenu declaration.
class MMMenu : public MapMenu
{
public:
    MMTile* FUN_00a1ddb0(MMTile*, const char*, int);
    void MapMenu_ZoomMap(int, float);
    MapPoint3 GetMarkerPosition(MapPoint3, MMParent*);
};

struct MMPoint2
{
    float x, y;
    MMPoint2(float fX, float fY);
};

TESForm* TESForm_GetFormByNumericID(unsigned int auiFormId);
int BSsprintf(char* pcBuffer, unsigned int uiSize, const char* pcFormat, ...);
int Tile_AddUserTrait(const char* pcTrait, int iIndex);
extern unsigned int DAT_011da370;
extern const char* DAT_011a0404[];

// Ensures root space and map data, updates tile dimensions, and populates marker list from root space references.
// @fnv 0x0079cdb0
}  // namespace fnv_0079cdb0

// src: XBOX_RETAIL_PDB 0x0079cdb0
// pdb: MapMenu::UpdateWorldMap | MapMenu.obj | retail, string-set bridge, high
// pdb locals: prootWorldData, inextMarkerIndex, pfullMarkerList, pcurrMarkerObj, pcurrMarker, pmarkerTile, markerPos, pmarkerRootWorldspace, sLocName, markerTilePos, pRep
void MapMenu::UpdateWorldMap()
{
    fnv_0079cdb0::MMMapData* pkData = reinterpret_cast<fnv_0079cdb0::MMWorld*&>(pRootMapSpace) ? reinterpret_cast<fnv_0079cdb0::MMWorld*&>(pRootMapSpace)->GetWorldMapData() : 0;
    if (!reinterpret_cast<fnv_0079cdb0::MMWorld*&>(pRootMapSpace) || !pkData || !pkData->iWidth || !pkData->iHeight)
    {
        reinterpret_cast<fnv_0079cdb0::MMWorld*&>(pRootMapSpace) = (fnv_0079cdb0::MMWorld*)dynamic_cast<TESWorldSpace*>(fnv_0079cdb0::TESForm_GetFormByNumericID(0x3c));
        pkData = reinterpret_cast<fnv_0079cdb0::MMWorld*&>(pRootMapSpace) ? reinterpret_cast<fnv_0079cdb0::MMWorld*&>(pRootMapSpace)->GetWorldMapData() : 0;
        bRootSpaceChanged = true;
    }
    if (!reinterpret_cast<fnv_0079cdb0::MMWorld*&>(pRootMapSpace) || !pkData || !pkData->iWidth || !pkData->iHeight)
    {
        reinterpret_cast<fnv_0079cdb0::MMWorld*&>(pRootMapSpace) = *fnv_0079cdb0::DAT_011c3f2c->TESDataHandler_GetWorldSpaceList()->FUN_006815c0();
        pkData = reinterpret_cast<fnv_0079cdb0::MMWorld*&>(pRootMapSpace) ? reinterpret_cast<fnv_0079cdb0::MMWorld*&>(pRootMapSpace)->GetWorldMapData() : 0;
        bRootSpaceChanged = true;
    }
    reinterpret_cast<fnv_0079cdb0::MMWorld*&>(pMapSpace) = reinterpret_cast<fnv_0079cdb0::MMWorld*&>(pRootMapSpace);
    pAdjustNorthRotationCell = 0;
    if (reinterpret_cast<fnv_0079cdb0::MMWorld*&>(pRootMapSpace) && pkData)
    {
        if (DAT_011da36c || bRootSpaceChanged)
        {
            reinterpret_cast<fnv_0079cdb0::MMTile*>(m_pTiles[4])->Tile_Set_00a01350(0xfcc, reinterpret_cast<fnv_0079cdb0::MMWorld*&>(pRootMapSpace)->GetWorldMapTextureName(), 1);
            reinterpret_cast<fnv_0079cdb0::MMTile*>(m_pTiles[4])->FUN_00715c60(0xfcd, pkData->iWidth);
            reinterpret_cast<fnv_0079cdb0::MMTile*>(m_pTiles[4])->FUN_00715c60(0xfce, pkData->iHeight);
            DAT_011da36c = false;
            bRootSpaceChanged = false;
        }
        static_cast<fnv_0079cdb0::MMMenu*>(this)->MapMenu_ZoomMap(1, 1.0f);
        *(fnv_0079cdb0::MMPoint2*)&MapNWCorner = fnv_0079cdb0::MMPoint2(pkData->sMinX << 12, (pkData->sMinY << 12) + 0x1000);
        *(fnv_0079cdb0::MMPoint2*)&MapSECorner = fnv_0079cdb0::MMPoint2((pkData->sMaxX << 12) + 0x1000, pkData->sMaxY << 12);
        if (!reinterpret_cast<fnv_0079cdb0::MMTile*>(m_pTiles[4])->Tile_GetChildByID(0x1a))
        {
            fnv_0079cdb0::MMRefNode* pkList = reinterpret_cast<fnv_0079cdb0::MMWorld*&>(pRootMapSpace)->TESWorldSpace_BuildMapMarkerList(0);
            fnv_0079cdb0::DAT_011da370 = 0;
            for (fnv_0079cdb0::MMRefNode* pkIter = pkList; pkIter && *pkIter->FUN_006815c0(); pkIter = pkIter->FUN_00726070())
            {
                fnv_0079cdb0::MMRef* pkRef = *pkIter->FUN_006815c0();
                MapPoint3 kPos = pkRef->GetPos();
                fnv_0079cdb0::MMParent* pkSpace = pkRef->TESObjectREFR_GetWorldSpace();
                while (pkSpace && pkSpace->EffectSetting_GetLight())
                    pkSpace = pkSpace->EffectSetting_GetLight();
                if (!pkRef->TESObjectREFR_GetMapMarkerData()->FUN_00438ed0() || pkRef->FUN_00440da0())
                    continue;
                if (pkSpace != (fnv_0079cdb0::MMParent*)reinterpret_cast<fnv_0079cdb0::MMWorld*&>(pRootMapSpace))
                    continue;
                fnv_0079cdb0::MMTile* pkMarkerEntry = ((fnv_0079cdb0::MMMenu*)DAT_011da368)->FUN_00a1ddb0(reinterpret_cast<fnv_0079cdb0::MMTile*>(m_pTiles[4]), "MapMarkerTemplate", 0);
                if (pkMarkerEntry)
                {
                    char acText[256];
                    MapPoint3 kMapPos = static_cast<fnv_0079cdb0::MMMenu*>(this)->GetMarkerPosition(kPos, pkRef->TESObjectREFR_GetWorldSpace());
                    fnv_0079cdb0::MMLocationName* pkName = pkRef->TESObjectREFR_GetMapMarkerData()->TESMain_GetThread();
                    if (pkName)
                    {
                        fnv_0079cdb0::BSsprintf(acText, 0x100, "%s\n(%s)", pkRef->TESObjectREFR_GetMapMarkerData()->MapMarkerData_GetLocationName(),
                                     pkName->GetReputationTitle());
                        pkMarkerEntry->Tile_Set_00a01350(fnv_0079cdb0::Tile_AddUserTrait("_LocationName", -1), acText, 1);
                    }
                    else
                        pkMarkerEntry->Tile_Set_00a01350(fnv_0079cdb0::Tile_AddUserTrait("_LocationName", -1),
                                                    pkRef->TESObjectREFR_GetMapMarkerData()->MapMarkerData_GetLocationName(), 1);
                    pkMarkerEntry->FUN_00707e10(pkRef->TESObjectREFR_GetMapMarkerData()->MapMarkerData_GetLocationName());
                    pkMarkerEntry->FUN_00700320(0xfaa, 0x1a);
                    pkMarkerEntry->Tile_Set(DAT_011da350, kMapPos.x, 1);
                    pkMarkerEntry->Tile_Set(DAT_011da34c, kMapPos.y, 1);
                    if (pkRef->TESObjectREFR_GetMapMarkerData()->FUN_00438ef0())
                        pkMarkerEntry->Tile_Set_00a01350(0xfcc, fnv_0079cdb0::DAT_011a0404[pkRef->TESObjectREFR_GetMapMarkerData()->MapMarkerData_GetMarkerType()], 1);
                    else
                    {
                        pkMarkerEntry->Tile_Set_00a01350(0xfcc, "Interface\\Icons\\World Map\\icon_map_undiscovered.dds", 1);
                        pkMarkerEntry->FUN_00700320(0x1004, 0);
                    }
                    pkMarkerEntry->FUN_00700320(fnv_0079cdb0::Tile_AddUserTrait("_MarkerIndex", -1), fnv_0079cdb0::DAT_011da370);
                    reinterpret_cast<fnv_0079cdb0::MMRefList&>(WorldMapMarkerList).FUN_00905820(&pkRef);
                    fnv_0079cdb0::DAT_011da370++;
                }
            }
            pkList->FUN_00470470();
            delete pkList;
        }
        UpdatePlayerMapMarker();
    }
}


namespace fnv_007993d0 {
struct NoteTextSource
{
    virtual void unused00();
    virtual void unused04();
    virtual void unused08();
    virtual void unused0c();
    virtual const char* GetText(BGSNote*, unsigned int);
};
struct NoteTexture
{
    const char* TESModel_GetModel();
};
struct NoteInput
{
    int GetNoteType();
    NoteTextSource* GetNoteText();
    NoteTexture* GetNoteImage();
};
struct NoteTile
{
    NoteTile* Tile_GetChildByName(const char*);
    float FUN_00a011b0(int);
    void FUN_00700320(int, int);
    void Tile_Set_00a01350(int, const char*, bool);
    void Tile_Set(int, float, bool);
    void SetTraitFloat(int, float);
    NoteTile* FUN_0045cd60();
};
struct NoteExtent
{
    float x, y, z;
};
struct NoteFont
{
    NoteExtent* FUN_00a1b020(NoteExtent*, const char*, int, float, int);
};
NoteFont* FUN_005bd5b0();
int Tile_TextToTrait(const char*);
float BSMAX_00404010(float, float);
float FUN_004e4430(float);
struct NoteSetting
{
    const char* FUN_00403df0();
};
extern NoteSetting g_011d3960;
// Populates the note menu's data tile with text, image, or time-string content based on the note type, and configures the scrollbar for text overflow.
// @fnv 0x007993d0
// pdb: MapMenu::LoadNote | MapMenu.obj | retail, string-set bridge, high
// pdb params: apNote
// pdb locals: fheightDifference, pscrollbar, fscrollDelta, pnoteText, ftextHeight, strtemp
}  // namespace fnv_007993d0

void MapMenu::SetNote(BGSNote* apNote)
{
    float textHeight2;
    fnv_007993d0::NoteTile* textTile2;
    float scrollDelta;
    fnv_007993d0::NoteTile* scrollbar2;
    float overflow3;
    fnv_007993d0::NoteExtent extent4;
    char timeText2[64];
    switch (reinterpret_cast<fnv_007993d0::NoteInput*>(apNote)->GetNoteType())
    {
    case 1:
        textTile2 = reinterpret_cast<fnv_007993d0::NoteTile*>(m_pTiles[13])->Tile_GetChildByName("MM_DataText");
        scrollbar2 = reinterpret_cast<fnv_007993d0::NoteTile*>(m_pTiles[13])->Tile_GetChildByName("MM_TextScrollbar");
        scrollDelta = scrollbar2->FUN_00a011b0(fnv_007993d0::Tile_TextToTrait("_ScrollDelta"));
        overflow3 = 0.0f;
        reinterpret_cast<fnv_007993d0::NoteTile*>(m_pTiles[13])->FUN_00700320(fnv_007993d0::Tile_TextToTrait("_ItemType"), 1);
        textTile2->Tile_Set_00a01350(0xfc4, reinterpret_cast<fnv_007993d0::NoteInput*>(apNote)->GetNoteText()->GetText((BGSNote*)apNote, 0x4d414e54), true);
        textHeight2 =
            fnv_007993d0::FUN_005bd5b0()
                ->FUN_00a1b020(&extent4, reinterpret_cast<fnv_007993d0::NoteInput*>(apNote)->GetNoteText()->GetText((BGSNote*)apNote, 0x4d414e54), 1, 400.0f, 0)
                ->y;
        overflow3 = textHeight2 - textTile2->FUN_0045cd60()->FUN_00a011b0(0xfb0);
        overflow3 = fnv_007993d0::BSMAX_00404010(0.0f, overflow3);
        scrollbar2->Tile_Set(fnv_007993d0::Tile_TextToTrait("_number_of_items"), fnv_007993d0::FUN_004e4430(overflow3 / scrollDelta) + 1.0, true);
        scrollbar2->Tile_Set(fnv_007993d0::Tile_TextToTrait("_current_value"), 0.0f, false);
        scrollbar2->SetTraitFloat(fnv_007993d0::Tile_TextToTrait("_SetInCode"), 1.0f);
        break;
    case 2:
        reinterpret_cast<fnv_007993d0::NoteTile*>(m_pTiles[13])->Tile_GetChildByName("MM_DataImage")->Tile_Set_00a01350(0xfcc, reinterpret_cast<fnv_007993d0::NoteInput*>(apNote)->GetNoteImage()->TESModel_GetModel(), true);
        reinterpret_cast<fnv_007993d0::NoteTile*>(m_pTiles[13])->FUN_00700320(fnv_007993d0::Tile_TextToTrait("_ItemType"), 2);
        break;
    case 0:
    case 3:
        reinterpret_cast<fnv_007993d0::NoteTile*>(m_pTiles[13])->FUN_00700320(fnv_007993d0::Tile_TextToTrait("_ItemType"), 3);
        if (!m_pkActiveSoundList)
        {
            sprintf_s(timeText2, 64, "--:--:- %s", fnv_007993d0::g_011d3960.FUN_00403df0());
            reinterpret_cast<fnv_007993d0::NoteTile*>(m_pTiles[13])->Tile_Set_00a01350(fnv_007993d0::Tile_TextToTrait("_ItemStringInfo"), timeText2, true);
            reinterpret_cast<fnv_007993d0::NoteTile*>(m_pTiles[13])->Tile_Set(fnv_007993d0::Tile_TextToTrait("_AudioFileCompletion"), 0.0f, true);
        }
        break;
    }
    reinterpret_cast<fnv_007993d0::NoteTile*>(m_pTiles[13])->FUN_00700320(0xfa3, 1);
}


int __cdecl Tile_AddUserTrait(const char*, int);

HighlightTile_mapmenu* __cdecl Tile_GetTileByName(Tile*, const char*);
// Sets two container traits and applies the selected tile speech challenge failure flag to the highlight box and edges.
// @fnv 0x007a8260
// pdb: ListBox<TESChallenge *>::UpdateHighlightBoxPos | MapMenu.obj | retail, call graph, high
// pdb locals: phighlightY, pselectedHeight, hlBox, tmp
void HighlightList_mapmenu::UpdateHighlight()
{
    static int highlightY = Tile_AddUserTrait("_highlight_y", -1);
    static int selectedHeight = Tile_AddUserTrait("_selected_height", -1);
    if (container)
    {
        if (selected)
        {
            HighlightValue_mapmenu* valueHeight = (HighlightValue_mapmenu*)container->GetValue(highlightY);
            HighlightValue_mapmenu* valueY = (HighlightValue_mapmenu*)container->GetValue(selectedHeight);
            valueHeight->Tile_Value_AddRefValueAction(2000, selected, 4002);
            valueHeight->Tile_Value_SetFloat(false);
            valueY->Tile_Value_AddRefValueAction(2000, selected, 4016);
            valueY->Tile_Value_SetFloat(false);
            if (((HighlightTile_mapmenu*)selected)->GetSpeechChallengeFailure())
            {
                HighlightTile_mapmenu* box = Tile_GetTileByName(container, "lb_highlight_box");
                if (box)
                {
                    HighlightTile_mapmenu* edge = box->Tile_GetChildByName("top");
                    if (edge)
                    {
                        edge->SetSpeechChallengeFailure_0071aa60(true);
                        edge->Tile_SetChangeFlag(8);
                        edge = box->Tile_GetChildByName("bottom");
                        edge->SetSpeechChallengeFailure_0071aa60(true);
                        edge->Tile_SetChangeFlag(8);
                        edge = box->Tile_GetChildByName("left");
                        edge->SetSpeechChallengeFailure_0071aa60(true);
                        edge->Tile_SetChangeFlag(8);
                        edge = box->Tile_GetChildByName("right");
                        edge->SetSpeechChallengeFailure_0071aa60(true);
                        edge->Tile_SetChangeFlag(8);
                    }
                    box->SetSpeechChallengeFailure_0071aa60(true);
                    box->Tile_SetChangeFlag(8);
                }
            }
            else
            {
                HighlightTile_mapmenu* box = Tile_GetTileByName(container, "lb_highlight_box");
                if (box)
                {
                    HighlightTile_mapmenu* edge = box->Tile_GetChildByName("top");
                    if (edge)
                    {
                        edge->SetSpeechChallengeFailure_0071aa60(false);
                        edge->Tile_SetChangeFlag(8);
                        edge = box->Tile_GetChildByName("bottom");
                        edge->SetSpeechChallengeFailure_0071aa60(false);
                        edge->Tile_SetChangeFlag(8);
                        edge = box->Tile_GetChildByName("left");
                        edge->SetSpeechChallengeFailure_0071aa60(false);
                        edge->Tile_SetChangeFlag(8);
                        edge = box->Tile_GetChildByName("right");
                        edge->SetSpeechChallengeFailure_0071aa60(false);
                        edge->Tile_SetChangeFlag(8);
                    }
                    box->SetSpeechChallengeFailure_0071aa60(false);
                    box->Tile_SetChangeFlag(8);
                }
            }
        }
        else
        {
            container->Set(highlightY, -1);
            container->Set(selectedHeight, 0);
        }
    }
}

namespace fnv_00798cb0 {
extern int DAT_011da400;
extern char str_010739a0[];
extern SettingT_GameSettingCollection_ DAT_011db2f0, DAT_011db358;
extern void MapMenu_IsQuestMapMenuSelectedQuest(Tile*, BGSQuestObjective*);
extern void MapMenu_FindQuestObjectiveTargetFunc(Tile*, BGSQuestObjective*);
extern int Tile_TextToTrait(const char*);
extern void Interface_PlayMenuSound(int);
struct SelectedIndex
{
    int GetProcessLevel();
};
struct QuestSelection
{
    void ListBox_TESQuest_SetEnabled(bool);
};
struct MapEnterNoteSelection : ListBox<BGSNote*>
{
    void ListBox_BGSNote_SetEnabled(bool);
};
struct MapEnterObjectiveSelection : ListBox<BGSQuestObjective*>
{
    void SetEnabledTrait(bool);
};
struct Burst
{
    void FOPipboyManager_MoveKnob(int, float, float, int);
};
struct Proxy
{
    Burst* FUN_00704370();
};
struct ClickVtable
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10(int, Tile*);
};
// Handles codes 23–25 for list selections and updates the selected index, with additional handling for codes 14, 15, and -1.
// @fnv 0x00798cb0
// pdb: MapMenu::DoEnter | MapMenu.obj | retail, string-set bridge, high
// pdb params: aiID, apTarget
// pdb locals: inewHighlightIndex, pcurrNote, pcurrChallenge
}  // namespace fnv_00798cb0

void MapMenu::HandleMouseover(unsigned int aiID, Tile* apTarget)
{
    int index = 0;
    BGSNote* challenge;
    TESChallenge* note;
    switch (static_cast<int>(aiID))
    {
    case 23:
        if (apTarget)
        {
            pDisplayedQuest = lbQuestsList.GetSelectedData(apTarget);
            lbQuestObjectivesList.Filter((bool (*)(BGSQuestObjective*))fnv_00798cb0::MapMenu_IsQuestMapMenuSelectedQuest);
            index = apTarget ? (int)apTarget->GetFloat(0xfac) : 0;
            m_pTiles[13]->Set(Tile::GetTraitID(fnv_00798cb0::str_010739a0), 4);
            m_pTiles[13]->Set(0xfa3, 1);
            pDisplayedQuestTarget = 0;
            lbQuestObjectivesList.Traverse(fnv_00798cb0::MapMenu_FindQuestObjectiveTargetFunc, 0, 0x7fffffff);
            m_pTiles[12]->Set(0xfaf, pDisplayedQuestTarget != 0);
            m_pTiles[11]->Set(0xfaf, pDisplayedQuest && !pDisplayedQuest->GetCompleted() ? 1 : 0);
        }
        break;
    case 24:
        if (!DAT_011da36d)
        {
            challenge = lbNotesList.GetSelectedData(apTarget);
            index = lbNotesList.GetHighlightedItem() ? (int)lbNotesList.GetHighlightedItem()->GetFloat(0xfac) : 0;
            if (InterfaceManager_Has360Controller() || (challenge && !m_pSelectedNote))
                SetNote(challenge);
            if (!challenge->GetNoteType() || challenge->GetNoteType() == 3)
            {
                m_pTiles[13]->Set(0x1004, challenge == m_pSelectedNote && m_pkActiveSoundList ? 1 : 0);
            }
            else if (!challenge->GetUnk7d())
            {
                uiNoteEnterStartTime = g_timeGlobal.GetTimeStamp();
            }
        }
        else
        {
            note = lbChallengeList.GetSelectedData(apTarget);
            if (InterfaceManager_Has360Controller() || note)
                static_cast<MapMenu_Shell*>(this)->MapMenu_LoadChallenge(note);
            m_pTiles[13]->Set(0xfa3, 1);
            fnv_00798cb0::Interface_PlayMenuSound(4);
        }
        break;
    case 25:
        index = lbRadioStationsList.GetHighlightedItem() ? (int)lbRadioStationsList.GetHighlightedItem()->GetFloat(0xfac) : 0;
        break;
    case 14:
        ((fnv_00798cb0::MapEnterNoteSelection*)&lbNotesList)->ListBox_BGSNote_SetEnabled(false);
        break;
    case 15:
        ((fnv_00798cb0::QuestSelection*)&lbQuestsList)->ListBox_TESQuest_SetEnabled(false);
        ((fnv_00798cb0::MapEnterObjectiveSelection*)&lbQuestObjectivesList)->SetEnabledTrait(true);
        break;
    case -1:
        if (apTarget && ((fnv_00798cb0::SelectedIndex*)apTarget)->GetProcessLevel() == ((TimeGlobal*)&lbQuestObjectivesList)->GetTimeStamp())
            ((fnv_00798cb0::ClickVtable*)this)->v10(15, 0);
        break;
    }
    if (fnv_00798cb0::DAT_011da400 != index && (aiID == 23 || aiID == 24 || aiID == 25))
    {
        ((fnv_00798cb0::Proxy*)InterfaceManager_GetSingleton())
            ->FUN_00704370()
            ->FOPipboyManager_MoveKnob(0, fnv_00798cb0::DAT_011da400 < index ? fnv_00798cb0::DAT_011db2f0.Float()->f : -fnv_00798cb0::DAT_011db2f0.Float()->f,
                           fnv_00798cb0::DAT_011db358.Float()->f, 1);
        fnv_00798cb0::DAT_011da400 = index;
    }
}

