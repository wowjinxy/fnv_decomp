#include "../../../../include/InterfaceManager.h"

// hudmainmenu_ctx_variant.cpp: context variant of src/fallout/interface/menus/hudmainmenu.cpp: its stripped skeleton, as these functions were checked
// against, for verified matches whose own declarations clash with the unit's current types.
#include "../../../../include/Actor.h"
#include "../../../../include/ShadowSceneNode.h"
#include "../../../../include/NiNode.h"
#include "../../../../include/NiBound.h"
#include "../../../../include/NiSourceTexture.h"
#include "../../../../include/BSSoundHandle.h"
#include "../../../../include/NiFixedString.h"
#include "../../../../include/NiUpdateData.h"
#include "../../../../include/TESForm.h"
#include "../../../../include/TESObjectREFR.h"
#include "../../../../include/NiMatrix3.h"
#include "../../../../include/Menu.h"
#include "../../../../include/FontManager.h"
#include "../../../../include/NiControllerManager.h"
#include "../../../../include/NiPoint3.h"
#include "../../../../include/Tile.h"
#include "../../../../include/TileMenu.h"
#include "../../../../include/HUDMainMenu.h"
static const int kGetClassValue = 1004;
// m_pTiles is addressed by 1-based tile ID; slot 0 is the menu root.
enum
{
    kTileIDMax = 86
};

// HUDMainMenu.h lacks these HUD creation methods; inherit its checked layout without adding fields.
class HudCreationMethods : public HUDMainMenu
{
  public:
    bool FUN_00770070();
    NiNode* HUDMainMenu_Create3DCamera();
};
class CompassStub
{
  public:
    void TileShaderProperty_SetAlphaTexture(NiSourceTexture* texture);
    void FUN_007700d0(bool enable);
};

class ATMStub
{
  public:
    void BSCriticalSection_Enter(int apName);
    void FUN_004538c0();
};
class SettingString
{
  public:
    const char* FUN_00403df0();
};
class SettingInt
{
  public:
    int* Setting_Int();
};
class SettingFloat
{
  public:
    float* Setting_Float_00403e20();
};
struct HUDEmptyStub
{
};
ShadowSceneNode* __cdecl FUN_00450b80(int index);
extern NiTexture::TextureFormatPreferences DAT_011a9598;
extern NiRTTI DAT_011f36ac;
extern NiPointer<NiNode> DAT_011d9770;
extern NiPointer<NiNode> DAT_011d975c;
extern HUDEmptyStub* DAT_011d96bc;
extern HUDMainMenu* HUDMainMenu_pme;
extern SettingString DAT_011d4da4;
extern SettingString DAT_011d21d8;
extern SettingString DAT_011d2454;
extern SettingString DAT_011d1f68;
extern SettingString DAT_011d4918;
extern SettingString DAT_011d3e8c;
extern SettingString DAT_011d300c;
extern SettingInt DAT_011d32d0;
extern SettingFloat DAT_011d9774;
extern float DAT_011d979c;
InterfaceManager* __cdecl InterfaceManager_GetSingleton();
unsigned int __cdecl HudMainMenu_GetMenuID();
TileMenu* __cdecl Tile_GetMenuByClass(unsigned int id);
float __cdecl FUN_00a01530();
ATMStub* __cdecl Tile_GetTileUpdateAllCriticalSectionLock();
int __cdecl Tile_AddUserTrait(const char* name, int defaultValue);
Tile* __cdecl Tile_GetTileByName(Tile* apTarget, const char* apName);
void __cdecl HUDMainMenu_SetBrightness(Tile* tile, int style);
int __cdecl Tile_TextToTrait(const char* name);
void __cdecl ProgramFlow(const char* message);
void __cdecl Interface_EmergencyCloseAllMenusAndBreakStuff();
void __cdecl Tile_UpdateAll(bool abDoNiUpdate);
void __cdecl HUDMainMenu_ResetHUDOpacity(float afHUDOpacity);
void __cdecl HUDMainMenu_UpdateVisibilityState(int aeMenuMode);
static const char kTemplateRightBracket[] = "template_right_bracket";
static const char kTemplateMeter3[] = "template_meter";
static const char kTemplateJustifyRightText6[] = "template_justify_right_text";
static const char kTemplateJustifyRightText5[] = "template_justify_right_text";
static const char kTemplateJustifyRightText4[] = "template_justify_right_text";
static const char kTemplateMeter2[] = "template_meter";
static const char kInterfaceVATSVatsBarDds[] = "Interface\\VATS\\vats_bar.dds";
static const char kTemplateMeterBackground[] = "template_meter_background";
static const char kCNDArrows[] = "CNDArrows";
static const char kHitPoints[] = "HitPoints";
static const char kTemplateLeftBracket[] = "template_left_bracket";
static const char kTemplateMeter[] = "template_meter";
static const char kTemplateJustifyRightText3[] = "template_justify_right_text";
static const char kTemplateCompassWindow[] = "template_compass_window";
static const char kTemplateCompassIconGroup[] = "template_compass_icon_group";
static const char kTemplateCompassIconMarker[] = "template_compass_icon_marker";
static const char kRadiationMeter[] = "RadiationMeter";
static const char kTestHeight2[] = "Test Height";
static const char kTemplateJustifyLeftText3[] = "template_justify_left_text";
static const char kTemplateReticleCenter[] = "template_reticle_center";
static const char kSneakMeter[] = "SneakMeter";
static const char kSneakNif[] = "sneak_nif";
static const char kMessages[] = "Messages";
static const char kTemplateMessageIcon[] = "template_message_icon";
static const char kTemplateJustifyLeftText2[] = "template_justify_left_text";
static const char kTemplateMessageBracket[] = "template_message_bracket";
static const char kJustifyCenterHotrect[] = "justify_center_hotrect";
static const char kPCShortcutLabel[] = "PCShortcutLabel";
static const char kXboxButton[] = "xbox_button";
static const char kTestHeight[] = "Test Height";
static const char kTemplateJustifyCenterText3[] = "template_justify_center_text";
static const char kTemplateJustifyCenterText2[] = "template_justify_center_text";
static const char kTemplateJustifyRightText2[] = "template_justify_right_text";
static const char kTemplateJustifyLeftText[] = "template_justify_left_text";
static const char kTemplateJustifyRightText[] = "template_justify_right_text";
static const char kTemplateJustifyCenterText[] = "template_justify_center_text";
static const char kHokeys[] = "Hokeys";
// @fnv 0x0076bfe0
// src: COMMUNITY 0x0076bfe0
// pdb: HUDMainMenu::Create | HUDMainMenu.obj | retail, upstream name already matches, high
// pdb locals: pin, pmenu, ftop_depth, ptile, pold_menu_tile, textDimensions, iinfoY, matZ, iUT_TotalWidth, il1X, pbreathMeterNode, iUT_OriginalX, zoom, isafeZoneX, iv1X, fradius, pnpcTempTile, pimage, iscreenHeight, iUT_ImageWidth, iv2X, matX, pcontroller, iscreenWidth ...
Tile* HUDMainMenu_Create()
{
    InterfaceManager* pInterfaceMgrY;
    Menu* pMenuXB;
    float fTileAlphaM;
    Tile* pMenuTileN;
    TileMenu* pOldMenuT;

    if (!InterfaceManager_GetSingleton())
        return 0;
    pOldMenuT = Tile_GetMenuByClass(HudMainMenu_GetMenuID());
    if (pOldMenuT)
        delete pOldMenuT;
    pInterfaceMgrY = InterfaceManager_GetSingleton();
    fTileAlphaM = FUN_00a01530();
    Tile_GetTileUpdateAllCriticalSectionLock()->BSCriticalSection_Enter(0);
    pMenuTileN = pInterfaceMgrY->CombatController_GetCombatState()->Tile_ReadFile("Data\\Menus\\Main\\hud_main_menu.xml");
    pMenuXB = (Menu*)pMenuTileN->Tile_GetMenu();
    if (pMenuXB && pMenuXB->GetClass() == HudMainMenu_GetMenuID())
    {
        pMenuXB->SetTileMenu(static_cast<TileMenu*>(pMenuTileN), false);
        int iInfoRowY;
        int iTotalWidthTraitA;
        int iInfoGapLeftAA;
        NiNode* pBreathNodeYA;
        int iOriginalXTrait14;
        float fLimbScaleAC;
        int iSafeZoneX3;
        int iInfoPadLeft_;
        float fShadowRadiusXB;
        Tile* pPlayerIcon;
        int iScreenHeightX;
        int iImageWidthTraitT;
        int iInfoPadMid34;
        NiTimeController* pController27;
        int iScreenWidthC;
        int iSafeZoneYY;
        int iQuestYAA;
        int iMessageOffsetX3;
        int iLimbOffsetXQ;
        int iLimbOffsetYB;
        int iInfoPadRightQ;
        HUDMainMenu_pme = (HUDMainMenu*)pMenuXB;
        iScreenWidthC = (int)InterfaceManager::GetScreenWidth();
        iScreenHeightX = (int)InterfaceManager::GetScreenHeight();
        iSafeZoneX3 = (int)InterfaceManager::GetScreenSafeX();
        iSafeZoneYY = (int)InterfaceManager::GetScreenSafeY();
        iOriginalXTrait14 = Tile_AddUserTrait("_OriginalX", -1);
        iTotalWidthTraitA = Tile_AddUserTrait("_TotalWidth", -1);
        iImageWidthTraitT = Tile_AddUserTrait("_ImageWidth", -1);
        HUDMainMenu_pme->pTiles[59] = Tile_GetTileByName(Tile_GetMenuByClass(1004), "ActionPoints");
        HUDMainMenu_pme->pTiles[59]->Tile_Set(
            4001, (float)(iScreenWidthC - iSafeZoneX3 * 2) - HUDMainMenu_pme->pTiles[59]->FUN_00a011b0(4017) + 30.0,
            1);
        HUDMainMenu_pme->pTiles[59]->Tile_Set(
            4002, (float)(iScreenHeightX - iSafeZoneYY * 2) - HUDMainMenu_pme->pTiles[59]->FUN_00a011b0(4016), 1);
        HUDMainMenu_pme->pTiles[59]->FUN_00700320(4008, 1);
        HUDMainMenu_pme->pTiles[43] = pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[59], kTemplateRightBracket, 0);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[43], 2);
        HUDMainMenu_pme->pTiles[43]->FUN_00700320(4001, -37);
        HUDMainMenu_pme->pTiles[7] = pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[59], kTemplateMeter3, 0);
        HUDMainMenu_pme->pTiles[7]->FUN_00700320(iOriginalXTrait14, 326);
        HUDMainMenu_pme->pTiles[7]->Tile_Set(4002, 41.0f, 1);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[7], 3);
        HUDMainMenu_pme->pTiles[8] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[59], kTemplateJustifyRightText6, 0);
        HUDMainMenu_pme->pTiles[8]->FUN_00700320(4001, 315);
        HUDMainMenu_pme->pTiles[8]->FUN_00700320(4002, 8);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[8], 0);
        HUDMainMenu_pme->pTiles[12] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[59], kTemplateJustifyRightText5, 0);
        HUDMainMenu_pme->pTiles[12]->FUN_00700320(4001, 315);
        HUDMainMenu_pme->pTiles[12]->FUN_00700320(4002, 80);
        HUDMainMenu_pme->pTiles[12]->FUN_00700320(4025, 7);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[12], 0);
        HUDMainMenu_pme->pTiles[9] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[59], kTemplateJustifyRightText4, 0);
        HUDMainMenu_pme->pTiles[9]->FUN_00700320(4001, 80);
        HUDMainMenu_pme->pTiles[9]->Tile_Set(4002, HUDMainMenu_pme->pTiles[12]->FUN_00a011b0(4002), 1);
        HUDMainMenu_pme->pTiles[9]->FUN_00700320(4025, 7);
        HUDMainMenu_pme->pTiles[9]->Tile_Set_00a01350(4036, DAT_011d4da4.FUN_00403df0(), 1);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[9], 0);
        HUDMainMenu_pme->pTiles[10] = pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[59], kTemplateMeter2, 0);
        HUDMainMenu_pme->pTiles[10]->FUN_00700320(iOriginalXTrait14, 90);
        HUDMainMenu_pme->pTiles[10]->Tile_Set(4002, HUDMainMenu_pme->pTiles[12]->FUN_00a011b0(4002) + 3.0, 1);
        HUDMainMenu_pme->pTiles[10]->Tile_Set_00a01350(4044, kInterfaceVATSVatsBarDds, 1);
        HUDMainMenu_pme->pTiles[10]->FUN_00700320(iTotalWidthTraitA, 60);
        HUDMainMenu_pme->pTiles[10]->FUN_00700320(iImageWidthTraitT, 1);
        HUDMainMenu_pme->pTiles[10]->FUN_00700320(4024, 200);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[10], 3);
        HUDMainMenu_pme->pTiles[11] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[59], kTemplateMeterBackground, 0);
        HUDMainMenu_pme->pTiles[11]->Tile_Set(4002, HUDMainMenu_pme->pTiles[12]->FUN_00a011b0(4002) + 3.0, 1);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[11], 4);
        HUDMainMenu_pme->pTiles[86] = Tile_GetTileByName(Tile_GetMenuByClass(1004), kCNDArrows);
        HUDMainMenu_pme->pTiles[86]->Tile_Set(4001,
                                                    HUDMainMenu_pme->pTiles[59]->FUN_00a011b0(4001) +
                                                        HUDMainMenu_pme->pTiles[9]->FUN_00a011b0(4001) +
                                                        HUDMainMenu_pme->pTiles[10]->FUN_00a011b0(4001) +
                                                        HUDMainMenu_pme->pTiles[11]->FUN_00a011b0(4017) * 0.75 + 8.0,
                                                    1);
        HUDMainMenu_pme->pTiles[86]->Tile_Set(
            4002, HUDMainMenu_pme->pTiles[59]->FUN_00a011b0(4002) + HUDMainMenu_pme->pTiles[10]->FUN_00a011b0(4002),
            1);
        HUDMainMenu_pme->pTiles[86]->Tile_Set(4016, HUDMainMenu_pme->pTiles[11]->FUN_00a011b0(4016), 1);
        HUDMainMenu_pme->pTiles[86]->FUN_00700320(4003, 0);
        HUDMainMenu_pme->pTiles[60] = Tile_GetTileByName(Tile_GetMenuByClass(1004), kHitPoints);
        HUDMainMenu_pme->pTiles[60]->FUN_00700320(4001, iSafeZoneX3 * 2 + 10);
        HUDMainMenu_pme->pTiles[60]->Tile_Set(
            4002, (float)(iScreenHeightX - iSafeZoneYY * 2) - HUDMainMenu_pme->pTiles[60]->FUN_00a011b0(4016), 1);
        HUDMainMenu_pme->pTiles[60]->FUN_00700320(4008, 1);
        HUDMainMenu_pme->pTiles[42] = pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[60], kTemplateLeftBracket, 0);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[42], 2);
        HUDMainMenu_pme->pTiles[1] = pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[60], kTemplateMeter, 0);
        HUDMainMenu_pme->pTiles[1]->FUN_00700320(iOriginalXTrait14, 20);
        HUDMainMenu_pme->pTiles[1]->Tile_Set(4002, 41.0f, 1);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[1], 3);
        HUDMainMenu_pme->pTiles[2] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[60], kTemplateJustifyRightText3, 0);
        HUDMainMenu_pme->pTiles[2]->FUN_00700320(4001, 53);
        HUDMainMenu_pme->pTiles[2]->FUN_00700320(4002, 8);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[2], 0);
        HUDMainMenu_pme->pTiles[6] = pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[60], kTemplateCompassWindow, 0);
        HUDMainMenu_pme->pTiles[3] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[6], kTemplateCompassIconGroup, 0);
        HUDMainMenu_pme->pTiles[3]->FUN_00700320(4002, 30);
        HUDMainMenu_pme->pTiles[3]->FUN_00700320(4013, 4);
        HUDMainMenu_pme->pTiles[4] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[6], "template_compass_icon_group", 0);
        HUDMainMenu_pme->pTiles[4]->FUN_00700320(4002, 30);
        HUDMainMenu_pme->pTiles[4]->FUN_00700320(4013, 3);
        HUDMainMenu_pme->pTiles[5] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[6], "template_compass_icon_group", 0);
        HUDMainMenu_pme->pTiles[5]->FUN_00700320(4002, 10);
        HUDMainMenu_pme->pTiles[5]->FUN_00700320(4013, 2);
        for (int l_e8 = 0; l_e8 < *DAT_011d32d0.Setting_Int(); l_e8++)
        {
            Tile* l_ec =
                ((Menu*)HUDMainMenu_pme)->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[5], "compass_npc_icon", 0);
        }
        for (int l_f0 = 0; l_f0 < 10; l_f0++)
        {
            Tile* l_f4 = ((Menu*)HUDMainMenu_pme)
                             ->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[4], "template_compass_icon_quest", 0);
        }
        pPlayerIcon =
            ((Menu*)HUDMainMenu_pme)->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[4], "template_compass_icon_player", 0);
        for (int l_f8 = 0; l_f8 < 10; l_f8++)
        {
            Tile* l_fc =
                ((Menu*)HUDMainMenu_pme)->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[3], kTemplateCompassIconMarker, 0);
        }
        HUDMainMenu_pme->pTiles[61] = Tile_GetTileByName(Tile_GetMenuByClass(1004), kRadiationMeter);
        HUDMainMenu_pme->pTiles[61]->Tile_Set(
            4001, (float)(iScreenWidthC - iSafeZoneX3 * 2) - HUDMainMenu_pme->pTiles[61]->FUN_00a011b0(4017) - 20.0,
            1);
        HUDMainMenu_pme->pTiles[61]->FUN_00700320(4002, iSafeZoneYY * 2);
        HUDMainMenu_pme->pTiles[17] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[61], "radiation_bracket");
        HUDMainMenu_pme->pTiles[18] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[61], "radiation_pointer");
        HUDMainMenu_pme->pTiles[20] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[61], "radiation_text");
        HUDMainMenu_pme->pTiles[19] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[61], "radiation_text_value");
        HUDMainMenu_pme->pTiles[19]->Tile_Set_00a01350(4036, "+0", 1);
        HUDMainMenu_pme->pTiles[20]->Tile_Set_00a01350(4036, DAT_011d21d8.FUN_00403df0(), 1);
        HUDMainMenu_pme->pTiles[62] = Tile_GetTileByName(Tile_GetMenuByClass(1004), "EnemyHealth");
        HUDMainMenu_pme->pTiles[62]->Tile_Set(
            4001, (float)(iScreenWidthC / 2) - HUDMainMenu_pme->pTiles[62]->FUN_00a011b0(4017) / 2.0, 1);
        HUDMainMenu_pme->pTiles[62]->Tile_Set(4002, HUDMainMenu_pme->pTiles[60]->FUN_00a011b0(4002) + 40.0, 1);
        HUDMainMenu_pme->pTiles[62]->FUN_00700320(4008, 1);
        HUDMainMenu_pme->pTiles[62]->FUN_00700320(4084, 2);
        HUDMainMenu_pme->pTiles[21] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[62], "template_enemy_health_bracket", 0);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[21], 1);
        HUDMainMenu_pme->pTiles[21]->FUN_00700320(4003, 1);
        HUDMainMenu_pme->pTiles[22] = pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[62], "template_meter", 0);
        HUDMainMenu_pme->pTiles[22]->FUN_00700320(iOriginalXTrait14, 171);
        HUDMainMenu_pme->pTiles[22]->FUN_00700320(iTotalWidthTraitA, 240);
        HUDMainMenu_pme->pTiles[22]->FUN_00700320(4002, 3);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[22], 3);
        HUDMainMenu_pme->pTiles[22]->FUN_00700320(4003, 1);
        HUDMainMenu_pme->pTiles[23] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[62], "template_justify_center_text", 0);
        HUDMainMenu_pme->pTiles[23]->FUN_00700320(4001, 170);
        HUDMainMenu_pme->pTiles[23]->FUN_00700320(4002, 35);
        HUDMainMenu_pme->pTiles[23]->FUN_00700320(4026, 350);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[23], 0);
        iQuestYAA = iSafeZoneYY * 2 + 170;
        HUDMainMenu_pme->pTiles[63] = Tile_GetTileByName(Tile_GetMenuByClass(1004), "QuestReminder");
        HUDMainMenu_pme->pTiles[63]->FUN_00700320(4001, iSafeZoneX3 * 2 + 15);
        HUDMainMenu_pme->pTiles[63]->FUN_00700320(4002, iQuestYAA);
        HUDMainMenu_pme->pTiles[13] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[63], "QuestStages");
        HUDMainMenu_pme->pTiles[14] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[63], "QuestAdded");
        for (int l_100 = 0; l_100 < 64; l_100++)
        {
            ((Menu*)HUDMainMenu_pme)->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[14], "template_justify_left_text", 0);
        }
        for (int l_104 = 0; l_104 < 32; l_104++)
        {
            ((Menu*)HUDMainMenu_pme)->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[13], "template_filled_checkbox", 0);
        }
        for (int l_108 = 0; l_108 < 32; l_108++)
        {
            ((Menu*)HUDMainMenu_pme)->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[13], "template_justify_left_text", 0);
        }
        HUDMainMenu_pme->pTiles[64] = Tile_GetTileByName(Tile_GetMenuByClass(1004), "Region_Location");
        HUDMainMenu_pme->pTiles[64]->FUN_00700320(4001, iSafeZoneX3 * 2 + 15);
        HUDMainMenu_pme->pTiles[64]->Tile_Set(4002, HUDMainMenu_pme->pTiles[60]->FUN_00a011b0(4002) - 75.0, 1);
        HUDMainMenu_pme->pTiles[15] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[64], "template_justify_left_text", 0);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[15], 0);
        HUDMainMenu_pme->pTiles[15]->FUN_00700320(4003, 1);
        NiPoint3 kTextSize1 =
            FontManager::Instance()->GetStringDimensions(kTestHeight2, (int)HUDMainMenu_pme->pTiles[15]->FUN_00a011b0(4025),
                                         HUDMainMenu_pme->pTiles[15]->FUN_00a011b0(4026), 0);
        HUDMainMenu_pme->pTiles[15]->Tile_Set(4002, kTextSize1.y, 1);
        HUDMainMenu_pme->pTiles[16] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[64], kTemplateJustifyLeftText3, 0);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[16], 0);
        HUDMainMenu_pme->pTiles[16]->FUN_00700320(4003, 1);
        HUDMainMenu_pme->pTiles[16]->Tile_Set(4002, kTextSize1.y, 1);
        HUDMainMenu_pme->pTiles[65] = Tile_GetTileByName(Tile_GetMenuByClass(1004), "ReticleCenter");
        HUDMainMenu_pme->pTiles[65]->Tile_Set(
            4001, (float)(iScreenWidthC / 2) - HUDMainMenu_pme->pTiles[65]->FUN_00a011b0(4017) / 2.0 - 3.0, 1);
        HUDMainMenu_pme->pTiles[65]->Tile_Set(
            4002, (float)(iScreenHeightX / 2) - HUDMainMenu_pme->pTiles[65]->FUN_00a011b0(4016) / 2.0 - 3.0, 1);
        HUDMainMenu_pme->pTiles[65]->FUN_00700320(4008, 1);
        HUDMainMenu_pme->pTiles[65]->FUN_00700320(4003, 1);
        HUDMainMenu_pme->pTiles[51] = pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[65], kTemplateReticleCenter, 0);
        HUDMainMenu_pme->pTiles[51]->FUN_00700320(4084, 1);
        HUDMainMenu_pme->pTiles[51]->FUN_00700320(4003, 1);
        HUDMainMenu_pme->pTiles[66] = Tile_GetTileByName(Tile_GetMenuByClass(1004), kSneakMeter);
        HUDMainMenu_pme->pTiles[66]->FUN_00700320(4001, iScreenWidthC / 2);
        HUDMainMenu_pme->pTiles[66]->FUN_00700320(4002, iSafeZoneYY * 2);
        HUDMainMenu_pme->pTiles[66]->FUN_00700320(4008, 1);
        HUDMainMenu_pme->pTiles[66]->FUN_00700320(4003, 0);
        HUDMainMenu_pme->pTiles[24] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[66], kSneakNif);
        HUDMainMenu_pme->pTiles[24]->FUN_00700320(4009, 0);
        HUDMainMenu_pme->pTiles[67] = Tile_GetTileByName(Tile_GetMenuByClass(1004), kMessages);
        iMessageOffsetX3 = -5;
        HUDMainMenu_pme->pTiles[67]->FUN_00700320(4001, iMessageOffsetX3 + iSafeZoneX3 * 2);
        HUDMainMenu_pme->pTiles[67]->FUN_00700320(4002, iSafeZoneYY * 2 + 25);
        HUDMainMenu_pme->pTiles[67]->FUN_00700320(4008, 1);
        HUDMainMenu_pme->pTiles[25] = pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[67], kTemplateMessageIcon, 0);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[25], 6);
        HUDMainMenu_pme->pTiles[26] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[67], kTemplateJustifyLeftText2, 0);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[26], 0);
        HUDMainMenu_pme->pTiles[26]->FUN_00700320(4001, 130);
        HUDMainMenu_pme->pTiles[26]->FUN_00700320(4002, 5);
        HUDMainMenu_pme->pTiles[26]->FUN_00700320(4026, 320);
        HUDMainMenu_pme->pTiles[26]->FUN_00700320(4013, 2);
        HUDMainMenu_pme->pTiles[26]->FUN_00700320(4009, 0);
        HUDMainMenu_pme->pTiles[26]->FUN_00700320(4003, 1);
        HUDMainMenu_pme->pTiles[27] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[67], kTemplateMessageBracket, 0);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[27], 1);
        HUDMainMenu_pme->pTiles[68] = Tile_GetTileByName(Tile_GetMenuByClass(1004), "Info");
        HUDMainMenu_pme->pTiles[68]->Tile_Set(
            4001, (float)(iScreenWidthC / 2) - HUDMainMenu_pme->pTiles[68]->FUN_00a011b0(4017) / 2.0, 1);
        HUDMainMenu_pme->pTiles[68]->Tile_Set(
            4002, (float)(iScreenHeightX - iSafeZoneYY * 2) - HUDMainMenu_pme->pTiles[68]->FUN_00a011b0(4016) - 30.0,
            1);
        HUDMainMenu_pme->pTiles[68]->FUN_00700320(4008, 1);
        HUDMainMenu_pme->pTiles[29] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[68], kJustifyCenterHotrect);
        HUDMainMenu_pme->pTiles[30] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[29], kPCShortcutLabel);
        HUDMainMenu_pme->pTiles[31] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[29], kXboxButton);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[29], 0);
        HUDMainMenu_pme->pTiles[29]->Tile_Set(Tile_TextToTrait("_x"),
                                                    HUDMainMenu_pme->pTiles[68]->FUN_00a011b0(4017) / 2.0, 1);
        HUDMainMenu_pme->pTiles[32] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[68], "template_justify_center_text", 0);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[32], 0);
        HUDMainMenu_pme->pTiles[32]->Tile_Set(4001, HUDMainMenu_pme->pTiles[68]->FUN_00a011b0(4017) / 2.0, 1);
        HUDMainMenu_pme->pTiles[32]->Tile_Set(4026, HUDMainMenu_pme->pTiles[68]->FUN_00a011b0(4017), 1);
        HUDMainMenu_pme->pTiles[32]->FUN_00700320(4002, 0);
        kTextSize1 = FontManager::Instance()->GetStringDimensions(kTestHeight, (int)HUDMainMenu_pme->pTiles[32]->FUN_00a011b0(4025),
                                                  HUDMainMenu_pme->pTiles[32]->FUN_00a011b0(4026), 0);
        HUDMainMenu_pme->pTiles[32]->Tile_Set(4108, kTextSize1.y, 1);
        HUDMainMenu_pme->pTiles[33] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[68], kTemplateJustifyCenterText3, 0);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[33], 0);
        HUDMainMenu_pme->pTiles[33]->Tile_Set(4001, HUDMainMenu_pme->pTiles[68]->FUN_00a011b0(4017) / 2.0, 1);
        HUDMainMenu_pme->pTiles[33]->Tile_Set(4026, HUDMainMenu_pme->pTiles[68]->FUN_00a011b0(4017), 1);
        HUDMainMenu_pme->pTiles[33]->FUN_00700320(4002, 65);
        HUDMainMenu_pme->pTiles[33]->FUN_00700320(4009, 0);
        HUDMainMenu_pme->pTiles[33]->Tile_Set_00a01350(4036, DAT_011d2454.FUN_00403df0(), 1);
        HUDMainMenu_pme->pTiles[33]->FUN_00700320(4003, 0);
        HUDMainMenu_pme->pTiles[34] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[68], kTemplateJustifyCenterText2, 0);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[34], 0);
        HUDMainMenu_pme->pTiles[34]->Tile_Set(4001, HUDMainMenu_pme->pTiles[68]->FUN_00a011b0(4017) / 2.0, 1);
        HUDMainMenu_pme->pTiles[34]->Tile_Set(4026, HUDMainMenu_pme->pTiles[68]->FUN_00a011b0(4017), 1);
        HUDMainMenu_pme->pTiles[34]->FUN_00700320(4002, 65);
        HUDMainMenu_pme->pTiles[34]->FUN_00700320(4009, 0);
        HUDMainMenu_pme->pTiles[34]->Tile_Set_00a01350(4036, DAT_011d1f68.FUN_00403df0(), 1);
        HUDMainMenu_pme->pTiles[34]->FUN_00700320(4003, 0);
        iInfoRowY = 60;
        iInfoGapLeftAA = 25;
        iInfoPadLeft_ = 10;
        iInfoPadRightQ = 30;
        iInfoPadMid34 = 5;
        HUDMainMenu_pme->pTiles[35] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[68], kTemplateJustifyRightText2, 0);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[35], 0);
        HUDMainMenu_pme->pTiles[35]->Tile_Set(
            4001, HUDMainMenu_pme->pTiles[68]->FUN_00a011b0(4017) / 2.0 - iInfoGapLeftAA, 1);
        HUDMainMenu_pme->pTiles[35]->FUN_00700320(4002, iInfoRowY);
        HUDMainMenu_pme->pTiles[35]->Tile_Set(4009, DAT_011d979c, 1);
        HUDMainMenu_pme->pTiles[36] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[68], kTemplateJustifyLeftText, 0);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[36], 0);
        HUDMainMenu_pme->pTiles[36]->FUN_00700320(4001, iInfoPadLeft_);
        HUDMainMenu_pme->pTiles[36]->FUN_00700320(4002, iInfoRowY);
        HUDMainMenu_pme->pTiles[37] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[68], kTemplateJustifyRightText, 0);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[37], 0);
        HUDMainMenu_pme->pTiles[37]->Tile_Set(
            4001, HUDMainMenu_pme->pTiles[68]->FUN_00a011b0(4017) - iInfoPadRightQ, 1);
        HUDMainMenu_pme->pTiles[37]->FUN_00700320(4002, iInfoRowY);
        HUDMainMenu_pme->pTiles[37]->Tile_Set(4009, DAT_011d979c, 1);
        HUDMainMenu_pme->pTiles[38] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[68], "template_justify_left_text", 0);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[38], 0);
        HUDMainMenu_pme->pTiles[38]->Tile_Set(
            4001, HUDMainMenu_pme->pTiles[68]->FUN_00a011b0(4017) / 2.0 + iInfoPadMid34, 1);
        HUDMainMenu_pme->pTiles[38]->FUN_00700320(4002, iInfoRowY);
        HUDMainMenu_pme->pTiles[39] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[68], "template_info_seperator", 0);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[39], 2);
        HUDMainMenu_pme->pTiles[69] = Tile_GetTileByName(Tile_GetMenuByClass(1004), "Subtitles");
        HUDMainMenu_pme->pTiles[69]->Tile_Set(
            4001, (float)(iScreenWidthC / 2) - HUDMainMenu_pme->pTiles[69]->FUN_00a011b0(4017) / 2.0, 1);
        HUDMainMenu_pme->pTiles[69]->Tile_Set(4002,
                                                    HUDMainMenu_pme->pTiles[68]->FUN_00a011b0(4002) -
                                                        HUDMainMenu_pme->pTiles[69]->FUN_00a011b0(4016) - 50.0,
                                                    1);
        HUDMainMenu_pme->pTiles[69]->FUN_00700320(4008, 1);
        HUDMainMenu_pme->pTiles[28] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[69], kTemplateJustifyCenterText, 0);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[28], 0);
        HUDMainMenu_pme->pTiles[28]->Tile_Set(4001, HUDMainMenu_pme->pTiles[69]->FUN_00a011b0(4017) / 2.0, 1);
        HUDMainMenu_pme->pTiles[28]->Tile_Set(4026, HUDMainMenu_pme->pTiles[69]->FUN_00a011b0(4017), 1);
        HUDMainMenu_pme->pTiles[70] = Tile_GetTileByName(Tile_GetMenuByClass(1004), kHokeys);
        HUDMainMenu_pme->pTiles[70]->Tile_Set(4001, HUDMainMenu_pme->pTiles[59]->FUN_00a011b0(4001) + 15.0, 1);
        HUDMainMenu_pme->pTiles[70]->Tile_Set(4002,
                                                    (float)(iScreenHeightX - iSafeZoneYY * 2) -
                                                        HUDMainMenu_pme->pTiles[60]->FUN_00a011b0(4016) -
                                                        HUDMainMenu_pme->pTiles[70]->FUN_00a011b0(4016) - 20.0,
                                                    1);
        HUDMainMenu_pme->pTiles[70]->FUN_00700320(4008, 1);
        HUDMainMenu_pme->pTiles[40] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[70], "template_hotkey_selector", 0);
        HUDMainMenu_pme->HKWheel.Initialize(HUDMainMenu_pme->pTiles[40]);
        HUDMainMenu_pme->pTiles[41] =
            pMenuXB->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[70], "template_justify_center_text", 0);
        HUDMainMenu_pme->pTiles[41]->Tile_Set(4001, HUDMainMenu_pme->pTiles[70]->FUN_00a011b0(4017) / 2.0, 1);
        HUDMainMenu_pme->pTiles[41]->FUN_00700320(4002, -50);
        HUDMainMenu_pme->pTiles[41]->FUN_00700320(4003, 0);
        HUDMainMenu_pme->pTiles[71] = Tile_GetTileByName(Tile_GetMenuByClass(1004), "XPMeter");
        HUDMainMenu_pme->pTiles[71]->FUN_00700320(4001, iScreenWidthC - iSafeZoneX3 * 2 - 390);
        HUDMainMenu_pme->pTiles[71]->FUN_00700320(4002, iScreenHeightX - iSafeZoneYY * 2 - 280);
        HUDMainMenu_pme->pTiles[71]->FUN_00700320(4103, iScreenHeightX - iSafeZoneYY * 2 - 280);
        HUDMainMenu_pme->pTiles[45] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[71], "XPAmount");
        HUDMainMenu_pme->pTiles[46] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[71], "XPLabel");
        HUDMainMenu_pme->pTiles[47] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[71], "XPPointer");
        HUDMainMenu_pme->pTiles[44] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[71], "XPBracket");
        HUDMainMenu_pme->pTiles[48] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[71], "XPLastLevel");
        HUDMainMenu_pme->pTiles[49] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[71], "XPNextLevel");
        HUDMainMenu_pme->pTiles[50] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[71], "XPLevelUp");
        HUDMainMenu_pme->pTiles[72] = Tile_GetTileByName(Tile_GetMenuByClass(1004), "BreathMeter");
        HUDMainMenu_pme->pTiles[72]->FUN_00700320(4001, iScreenWidthC / 2);
        HUDMainMenu_pme->pTiles[72]->Tile_Set(4002, HUDMainMenu_pme->pTiles[66]->FUN_00a011b0(4002) + 80.0, 1);
        HUDMainMenu_pme->pTiles[73] = Tile_GetTileByName(Tile_GetMenuByClass(1004), "Explosive_positioning_rect");
        HUDMainMenu_pme->pTiles[73]->FUN_00700320(4001, iScreenWidthC / 2);
        HUDMainMenu_pme->pTiles[73]->FUN_00700320(4002, iScreenHeightX / 2);
        for (int l_10c = 0; l_10c < 6; l_10c++)
        {
            Tile* l_110 = ((Menu*)HUDMainMenu_pme)
                              ->CreateTileFromTemplate(HUDMainMenu_pme->pTiles[73], "template_explosive_indicator", 0);
        }
        HUDMainMenu_pme->pTiles[74] = Tile_GetTileByName(Tile_GetMenuByClass(1004), "crippled_limb_indicator");
        iLimbOffsetXQ = 200;
        iLimbOffsetYB = 100;
        fLimbScaleAC = 75.0f;
        HUDMainMenu_pme->pTiles[74]->FUN_00700320(4001, iScreenWidthC - iSafeZoneX3 * 2 - iLimbOffsetXQ);
        HUDMainMenu_pme->pTiles[74]->FUN_00700320(4002, iLimbOffsetYB + iSafeZoneYY * 2);
        HUDMainMenu_pme->pTiles[53] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[74], "Head");
        HUDMainMenu_pme->pTiles[53]->Tile_Set(4024, fLimbScaleAC, 1);
        HUDMainMenu_pme->pTiles[53]->Tile_Set(4017, fLimbScaleAC * 85.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[53]->Tile_Set(4016, fLimbScaleAC * 92.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[53]->FUN_00700320(4001, 0);
        HUDMainMenu_pme->pTiles[53]->FUN_00700320(4002, 40);
        HUDMainMenu_pme->pTiles[52] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[74], "Face");
        HUDMainMenu_pme->pTiles[52]->Tile_Set(4024, fLimbScaleAC, 1);
        HUDMainMenu_pme->pTiles[52]->Tile_Set(4017, fLimbScaleAC * 48.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[52]->Tile_Set(4016, fLimbScaleAC * 64.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[52]->Tile_Set(4001,
                                                    HUDMainMenu_pme->pTiles[53]->FUN_00a011b0(4001) +
                                                        (HUDMainMenu_pme->pTiles[53]->FUN_00a011b0(4017) -
                                                         HUDMainMenu_pme->pTiles[52]->FUN_00a011b0(4017)) /
                                                            2.0,
                                                    1);
        HUDMainMenu_pme->pTiles[52]->Tile_Set(4002,
                                                    HUDMainMenu_pme->pTiles[53]->FUN_00a011b0(4002) +
                                                        (HUDMainMenu_pme->pTiles[53]->FUN_00a011b0(4016) -
                                                         HUDMainMenu_pme->pTiles[52]->FUN_00a011b0(4016)) /
                                                            2.0 +
                                                        fLimbScaleAC * 16.0 / 100.0,
                                                    1);
        HUDMainMenu_pme->pTiles[54] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[74], "Torso");
        HUDMainMenu_pme->pTiles[54]->Tile_Set(4024, fLimbScaleAC, 1);
        HUDMainMenu_pme->pTiles[54]->Tile_Set(4017, fLimbScaleAC * 102.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[54]->Tile_Set(4016, fLimbScaleAC * 128.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[54]->Tile_Set(
            4001, HUDMainMenu_pme->pTiles[53]->FUN_00a011b0(4001) + fLimbScaleAC * -14.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[54]->Tile_Set(
            4002, HUDMainMenu_pme->pTiles[53]->FUN_00a011b0(4002) + fLimbScaleAC * 86.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[55] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[74], "Left_Arm");
        HUDMainMenu_pme->pTiles[55]->Tile_Set(4024, fLimbScaleAC, 1);
        HUDMainMenu_pme->pTiles[55]->Tile_Set(4017, fLimbScaleAC * 100.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[55]->Tile_Set(4016, fLimbScaleAC * 52.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[55]->Tile_Set(
            4001, HUDMainMenu_pme->pTiles[54]->FUN_00a011b0(4001) + fLimbScaleAC * 90.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[55]->Tile_Set(4002, HUDMainMenu_pme->pTiles[54]->FUN_00a011b0(4002), 1);
        HUDMainMenu_pme->pTiles[56] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[74], "Right_Arm");
        HUDMainMenu_pme->pTiles[56]->Tile_Set(4024, fLimbScaleAC, 1);
        HUDMainMenu_pme->pTiles[56]->Tile_Set(4017, fLimbScaleAC * 96.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[56]->Tile_Set(4016, fLimbScaleAC * 54.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[56]->Tile_Set(
            4001, HUDMainMenu_pme->pTiles[54]->FUN_00a011b0(4001) + fLimbScaleAC * -88.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[56]->Tile_Set(
            4002, HUDMainMenu_pme->pTiles[54]->FUN_00a011b0(4002) + fLimbScaleAC * -5.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[57] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[74], "Left_Leg");
        HUDMainMenu_pme->pTiles[57]->Tile_Set(4024, fLimbScaleAC, 1);
        HUDMainMenu_pme->pTiles[57]->Tile_Set(4017, fLimbScaleAC * 72.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[57]->Tile_Set(4016, fLimbScaleAC * 112.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[57]->Tile_Set(
            4001, HUDMainMenu_pme->pTiles[54]->FUN_00a011b0(4001) + fLimbScaleAC * 47.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[57]->Tile_Set(
            4002, HUDMainMenu_pme->pTiles[54]->FUN_00a011b0(4002) + fLimbScaleAC * 86.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[58] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[74], "Right_Leg");
        HUDMainMenu_pme->pTiles[58]->Tile_Set(4024, fLimbScaleAC, 1);
        HUDMainMenu_pme->pTiles[58]->Tile_Set(4017, fLimbScaleAC * 84.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[58]->Tile_Set(4016, fLimbScaleAC * 112.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[58]->Tile_Set(
            4001, HUDMainMenu_pme->pTiles[54]->FUN_00a011b0(4001) + fLimbScaleAC * -37.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[58]->Tile_Set(
            4002, HUDMainMenu_pme->pTiles[54]->FUN_00a011b0(4002) + fLimbScaleAC * 83.0 / 100.0, 1);
        HUDMainMenu_pme->pTiles[75] = Tile_GetTileByName(Tile_GetMenuByClass(1004), "DDTIcon");
        HUDMainMenu_pme->pTiles[75]->Tile_Set(4001,
                                                    HUDMainMenu_pme->pTiles[60]->FUN_00a011b0(4001) +
                                                        HUDMainMenu_pme->pTiles[60]->FUN_00a011b0(4017) + 5.0,
                                                    1);
        HUDMainMenu_pme->pTiles[75]->Tile_Set(4002,
                                                    HUDMainMenu_pme->pTiles[59]->FUN_00a011b0(4002) +
                                                        HUDMainMenu_pme->pTiles[6]->FUN_00a011b0(4002) - 16.0,
                                                    1);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[75], 0);
        HUDMainMenu_pme->pTiles[75]->FUN_00700320(4003, 0);
        HUDMainMenu_pme->pTiles[76] = Tile_GetTileByName(Tile_GetMenuByClass(1004), "DDTIconEnemy");
        HUDMainMenu_pme->pTiles[76]->Tile_Set(4001,
                                                    HUDMainMenu_pme->pTiles[62]->FUN_00a011b0(4001) +
                                                        HUDMainMenu_pme->pTiles[22]->FUN_00a011b0(4001) - 32.0,
                                                    1);
        HUDMainMenu_pme->pTiles[76]->Tile_Set(
            4002, HUDMainMenu_pme->pTiles[62]->FUN_00a011b0(4002) + HUDMainMenu_pme->pTiles[22]->FUN_00a011b0(4002),
            1);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[76], 0);
        HUDMainMenu_pme->pTiles[76]->FUN_00700320(4003, 1);
        HUDMainMenu_pme->pTiles[76]->FUN_00700320(4084, 2);
        HUDMainMenu_pme->pTiles[82] = Tile_GetTileByName(Tile_GetMenuByClass(1004), "DDTIcon");
        HUDMainMenu_pme->pTiles[82]->Tile_Set(4001,
                                                    HUDMainMenu_pme->pTiles[60]->FUN_00a011b0(4001) +
                                                        HUDMainMenu_pme->pTiles[60]->FUN_00a011b0(4017) + 5.0,
                                                    1);
        HUDMainMenu_pme->pTiles[82]->Tile_Set(4002,
                                                    HUDMainMenu_pme->pTiles[59]->FUN_00a011b0(4002) +
                                                        HUDMainMenu_pme->pTiles[6]->FUN_00a011b0(4002) - 16.0,
                                                    1);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[82], 0);
        HUDMainMenu_pme->pTiles[82]->FUN_00700320(4003, 1);
        HUDMainMenu_pme->pTiles[83] = Tile_GetTileByName(Tile_GetMenuByClass(1004), "DDTIconEnemyAP");
        HUDMainMenu_pme->pTiles[83]->Tile_Set(4001,
                                                    HUDMainMenu_pme->pTiles[62]->FUN_00a011b0(4001) +
                                                        HUDMainMenu_pme->pTiles[22]->FUN_00a011b0(4001) - 32.0,
                                                    1);
        HUDMainMenu_pme->pTiles[83]->Tile_Set(
            4002, HUDMainMenu_pme->pTiles[62]->FUN_00a011b0(4002) + HUDMainMenu_pme->pTiles[22]->FUN_00a011b0(4002),
            1);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[83], 0);
        HUDMainMenu_pme->pTiles[83]->FUN_00700320(4003, 1);
        HUDMainMenu_pme->pTiles[83]->FUN_00700320(4084, 2);
        HUDMainMenu_pme->pTiles[77] = Tile_GetTileByName(Tile_GetMenuByClass(1004), "AmmoTypeLabel");
        HUDMainMenu_pme->pTiles[77]->Tile_Set(4001,
                                                    HUDMainMenu_pme->pTiles[59]->FUN_00a011b0(4001) +
                                                        HUDMainMenu_pme->pTiles[12]->FUN_00a011b0(4001) - 165.0,
                                                    1);
        HUDMainMenu_pme->pTiles[77]->Tile_Set(
            4002, HUDMainMenu_pme->pTiles[59]->FUN_00a011b0(4002) + HUDMainMenu_pme->pTiles[12]->FUN_00a011b0(4002),
            1);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[77], 0);
        HUDMainMenu_pme->pTiles[77]->FUN_00700320(4003, 1);
        HUDMainMenu_pme->pTiles[78] = Tile_GetTileByName(Tile_GetMenuByClass(1004), "HardcoreMode");
        HUDMainMenu_pme->pTiles[78]->Tile_Set(4001, HUDMainMenu_pme->pTiles[60]->FUN_00a011b0(4001) + 150.0, 1);
        HUDMainMenu_pme->pTiles[78]->Tile_Set(4002, HUDMainMenu_pme->pTiles[60]->FUN_00a011b0(4002), 1);
        HUDMainMenu_SetBrightness(HUDMainMenu_pme->pTiles[78], 0);
        HUDMainMenu_pme->pTiles[78]->FUN_00700320(4003, 1);
        HUDMainMenu_pme->pTiles[78]->FUN_00700320(4008, 1);
        HUDMainMenu_pme->pTiles[79] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[78], "Dehydration");
        HUDMainMenu_pme->pTiles[79]->FUN_00700320(4001, 0);
        HUDMainMenu_pme->pTiles[79]->FUN_00700320(4002, 0);
        HUDMainMenu_pme->pTiles[79]->Tile_Set(4024, fLimbScaleAC, 1);
        HUDMainMenu_pme->pTiles[79]->FUN_00700320(4009, 0);
        HUDMainMenu_pme->pTiles[81] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[78], "Hunger");
        HUDMainMenu_pme->pTiles[81]->Tile_Set(4001, HUDMainMenu_pme->pTiles[79]->FUN_00a011b0(4017) + 10.0, 1);
        HUDMainMenu_pme->pTiles[81]->FUN_00700320(4002, 0);
        HUDMainMenu_pme->pTiles[81]->Tile_Set(4024, fLimbScaleAC, 1);
        HUDMainMenu_pme->pTiles[81]->FUN_00700320(4009, 0);
        HUDMainMenu_pme->pTiles[80] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[78], "Sleep");
        HUDMainMenu_pme->pTiles[80]->Tile_Set(4001,
                                                    HUDMainMenu_pme->pTiles[81]->FUN_00a011b0(4017) + 10.0 +
                                                        HUDMainMenu_pme->pTiles[79]->FUN_00a011b0(4017) + 10.0,
                                                    1);
        HUDMainMenu_pme->pTiles[80]->FUN_00700320(4002, 0);
        HUDMainMenu_pme->pTiles[80]->Tile_Set(4024, fLimbScaleAC, 1);
        HUDMainMenu_pme->pTiles[80]->FUN_00700320(4009, 0);
        HUDMainMenu_pme->pTiles[84] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[78], "Rads");
        HUDMainMenu_pme->pTiles[84]->Tile_Set(4001,
                                                    HUDMainMenu_pme->pTiles[81]->FUN_00a011b0(4017) + 10.0 +
                                                        HUDMainMenu_pme->pTiles[79]->FUN_00a011b0(4017) + 10.0 +
                                                        HUDMainMenu_pme->pTiles[80]->FUN_00a011b0(4017) + 10.0,
                                                    1);
        HUDMainMenu_pme->pTiles[84]->FUN_00700320(4002, 0);
        HUDMainMenu_pme->pTiles[84]->Tile_Set(4024, fLimbScaleAC, 1);
        HUDMainMenu_pme->pTiles[84]->FUN_00700320(4009, 0);
        HUDMainMenu_pme->pTiles[85] = Tile_GetTileByName(HUDMainMenu_pme->pTiles[78], "LMBs");
        HUDMainMenu_pme->pTiles[85]->Tile_Set(4001,
                                                    HUDMainMenu_pme->pTiles[81]->FUN_00a011b0(4017) + 10.0 +
                                                        HUDMainMenu_pme->pTiles[79]->FUN_00a011b0(4017) + 10.0 +
                                                        HUDMainMenu_pme->pTiles[80]->FUN_00a011b0(4017) + 10.0 +
                                                        HUDMainMenu_pme->pTiles[84]->FUN_00a011b0(4017) + 10.0,
                                                    1);
        HUDMainMenu_pme->pTiles[85]->FUN_00700320(4002, 0);
        HUDMainMenu_pme->pTiles[85]->Tile_Set(4024, fLimbScaleAC, 1);
        HUDMainMenu_pme->pTiles[85]->FUN_00700320(4009, 0);
        if (!static_cast<HudCreationMethods*>(HUDMainMenu_pme)->FUN_00770070())
        {
            ProgramFlow(
                "Hud Menu Creation Failed... This likely means that the archives were not built and the xml doesn't match the code.");
            Interface_EmergencyCloseAllMenusAndBreakStuff();
        }
        if (pMenuTileN->FUN_00a011b0(4007) == 6006.0 || pMenuTileN->FUN_00a011b0(4007) == 102.0)
            pMenuTileN->Tile_Set(4013, fTileAlphaM, true);
        HUDMainMenu_pme->pTiles[12]->Tile_Set_00a01350(4036, DAT_011d4918.FUN_00403df0(), 1);
        HUDMainMenu_pme->pTiles[8]->Tile_Set_00a01350(4036, DAT_011d3e8c.FUN_00403df0(), 1);
        HUDMainMenu_pme->pTiles[2]->Tile_Set_00a01350(4036, DAT_011d300c.FUN_00403df0(), 1);
        HUDMainMenu_pme->iCompassImageWidth = 856;
        HUDMainMenu_pme->iCompassDisplayWidth =
            (int)(HUDMainMenu_pme->pTiles[6]->FUN_00a011b0(4017) / 2.0) - 35;
        HUDMainMenu_pme->iCompassHalfAngle = 70;
        pMenuTileN->FUN_00700320(4003, 1);
        ((Menu*)HUDMainMenu_pme)->FUN_00726070();
        Tile_UpdateAll(false);
        NiPointer<NiSourceTexture> spCompassAlphaB(0);
        spCompassAlphaB = NiSourceTexture::Create(NiFixedString("Textures\\Interface\\HUD\\hud_compass_alphamap.dds"),
                                       DAT_011a9598, true, false);
        ((CompassStub*)HUDMainMenu_pme->pTiles[6]->GetShaderProperty())->TileShaderProperty_SetAlphaTexture(spCompassAlphaB);
        ((CompassStub*)HUDMainMenu_pme->pTiles[6]->GetShaderProperty())->FUN_007700d0(true);
        DAT_011d9770 = new NiNode(0);
        NiMatrix3 kRotZXB;
        NiMatrix3 kRotXYB;
        kRotZXB.MakeXRotation(1.5707964f);
        kRotXYB.MakeZRotation(1.5707964f);
        DAT_011d9770->SetRotate_0043fa80(kRotZXB.operator*(kRotXYB));
        DAT_011d9770->NiAVObject_SetScale(0.1f);
        DAT_011d9770->NiAVObject_SetTranslate_004bc1f0(380.0f, 0.0f, 0.0f);
        NiUpdateData kUpdateSceneY(0.0f, false, false);
        DAT_011d9770->NiAVObject_Update(kUpdateSceneY);
        DAT_011d975c = static_cast<HudCreationMethods*>(HUDMainMenu_pme)->HUDMainMenu_Create3DCamera();
        DAT_011d96bc = new HUDEmptyStub;
        FUN_00450b80(1)->AttachChildInAvailableSlot(static_cast<NiAVObject*>(static_cast<NiNode*>(DAT_011d9770)), true);
        fShadowRadiusXB = DAT_011d9770->NiAVObject_GetWorldBound()->FUN_0084d030() * 3.0;
        FUN_00450b80(1)->FUN_00b5ca70(static_cast<NiNode*>(DAT_011d9770), fShadowRadiusXB);
        pBreathNodeYA = HUDMainMenu_pme->pTiles[72]->GetModel_0056c7f0();
        pController27 = static_cast<NiNode*>(pBreathNodeYA->FUN_0043b4a0(0))->NiObjectNET_GetController(&DAT_011f36ac);
        pBreathNodeYA->FUN_006404b0(-1.5707964f, 1.0f, 0.0f, 0.0f);
        NiUpdateData kUpdateBreath2(0.0f, true, false);
        pBreathNodeYA->FUN_0043b4a0(0)->NiAVObject_Update(kUpdateBreath2);
        if (pController27)
        {
            NiControllerManager* l_114 = (NiControllerManager*)pController27;
            HUDMainMenu_pme->pBreathMeterAnim =
                static_cast<NiControllerSequence*>(l_114->FindSequenceByName(NiFixedString("Forward")));
            l_114->DeactivateAllSequences(0.0f);
            if (HUDMainMenu_pme->pBreathMeterAnim)
                l_114->FUN_0047aab0(HUDMainMenu_pme->pBreathMeterAnim, 0, 1, 1.0f, 0.0f, 0);
        }
        pMenuXB->SetMenuVisibility(true);
        HUDMainMenu_ResetHUDOpacity(*DAT_011d9774.Setting_Float_00403e20());
        HUDMainMenu_UpdateVisibilityState(5);
        Tile_GetTileUpdateAllCriticalSectionLock()->FUN_004538c0();
        return pMenuTileN;
    }
    else
    {
        if (pMenuXB && pMenuXB->FUN_00726070())
            delete pMenuXB;
    }
    Tile_GetTileUpdateAllCriticalSectionLock()->FUN_004538c0();
    return 0;
}

struct SubtitlePoint
{
    float x, y, z;
    SubtitlePoint();
};
struct SubtitleRecord
{
    char text[260];
    unsigned int timestamp;
    float duration;
    SubtitlePoint position;
    int visibility;
    SubtitleRecord();
};
void* __cdecl operator new(unsigned int);
int __cdecl FUN_00406d30(char*, unsigned int, const char*);
extern "C" size_t __cdecl strlen(const char*);
template <class T> struct SubtitleArray
{
    void* table;
    T* buffer;
    unsigned int size, capacity;
    unsigned int Add(T& item);
};
struct SubtitleTimer
{
    unsigned int unk00, unk04, unk08, unk0c, unk10, timestamp, unk18, unk1c;
    unsigned int GetTimeStamp();
};
struct SubtitleSettingBool
{
    bool* Bool();
};
struct SubtitleSettingFloat
{
    float* Float();
};
extern SubtitleSettingBool g_011d8928;
extern SubtitleSettingFloat originalRuntimeFloatSetting1229;
extern TESObjectREFR* g_thePlayer;
// HUDMainMenu.h does not yet declare this subtitle method. Keep its declaration
// here while inheriting the shared HUD layout without adding any fields.
class SubtitleHUD : public HUDMainMenu
{
  public:
    bool HUDMainMenu_ShowSubtitle(const char*, BSSoundHandle, SubtitlePoint, TESObjectREFR*, bool);
};
// @fnv 0x00774fd0
// src: XBOX_PDB 0x00774fd0
// pdb: HUDMainMenu::ShowSubtitle | HUDMainMenu.obj | retail, upstream name already matches, high
// pdb params: apString, ahandle, aSpeakerLoc, apTarget, abForceShow
// pdb locals: bresult, newSubtitle
bool SubtitleHUD::HUDMainMenu_ShowSubtitle(const char* apString, BSSoundHandle ahandle, SubtitlePoint aSpeakerLoc, TESObjectREFR* apTarget,
                               bool abForceShow)
{
    bool added = false;
    Actor* actor = apTarget && apTarget->IsActor() ? dynamic_cast<Actor*>(apTarget) : 0;
    if (apString && (*g_011d8928.Bool() || (actor && actor->BSSoundHandle_BSSoundHandle_008c1bc0())))
    {
        SubtitleRecord* record = new SubtitleRecord;
        FUN_00406d30(record->text, 260, apString);
        record->position = aSpeakerLoc;
        record->duration = ahandle.GetDuration() / 1000.0;
        if (record->duration == 0.0)
            record->duration = strlen(apString) * (*originalRuntimeFloatSetting1229.Float());
        if (abForceShow)
            record->visibility = 0x7fffffff;
        else if (apTarget == g_thePlayer)
            record->visibility = 0;
        else if (apTarget)
            record->visibility = 2;
        else
            record->visibility = 1;
        record->timestamp = reinterpret_cast<SubtitleTimer*>(&HudTimer)->GetTimeStamp();
        reinterpret_cast<SubtitleArray<SubtitleRecord*>*>(&xSubtitles)->Add(record);
        added = true;
    }
    return added;
}
