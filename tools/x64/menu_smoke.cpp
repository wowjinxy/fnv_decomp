// Exercise the compiled Win32 menu maps and XML compressor, BSCore strings
// and BSMain settings without creating a display or using the installed game.
#ifdef NDEBUG
#error This test requires assertions
#endif
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <mutex>
#include <new>
#include <string>
#include <vector>
#define FNV64_NIPOINTER_INLINE_BODIES
#ifdef FNV_TEST_COMPILED_NIOBJECT
#define FNV64_NITARRAY_INLINE_BODIES
#include "fnv_native_tes_array.inl"
#endif
#include "NiStream.h"
#include "NiNode.h"
#include "NiProperty.h"
#include "NiTListItem.h"
#include "NiUpdateData.h"
#include "NiStringExtraData.h"
#include "TileText.h"
#include "fnv_native_tile_action.h"
#include "fnv_native_tile_lookup.h"
#include "fnv_native_allocator.h"
#include "fnv_asm_helpers.h"
#include "MemoryManagerGlobals.h"
#include "menu_storage.h"
#include "Interface.h"
#include "InterfaceManager.h"
#include "RendererAspect.h"
#include "fnv_screen_size.h"
#include "fnv_native_controls.h"
#include <fnv_setting_globals.h>
#include "INIPrefSettingCollection.h"
#include "SettingT.h"
#include "fnv_native_binary_stream.inl"
#ifdef FNV_TEST_COMPILED_NIOBJECT
#include "niobject_smoke.inl"
#else
#include "fnv_native_nirefobject.inl"
#endif
#include "archive_nif_test_stream.inl"

NiFile* NiFile::GetFile(const char*, OpenMode, unsigned) { std::abort(); }
NiFixedString* DAT_011f34cc = nullptr;
void Interface_TileIsBeingDeleted(Tile*) {}
void Warning_005b5e40(const char*, ...) { std::abort(); }
void NiObjectGarbage_Add(NiRefObject*) { std::abort(); }
void TileText::Init(Tile*, const char*, Tile*) { std::abort(); }
NiNode* TileText::CalculateNode() { std::abort(); }
int TileText::GetType() { return eText; }
const char* TileText::GetTypeStr() { std::abort(); }
Tile* TileText::SetTraitValue(int, float, const char*) { std::abort(); }
void Tile::Init(Tile*, const char*, Tile*) { std::abort(); }
NiNode* Tile::CalculateNode() { std::abort(); }
int Tile::GetType() { std::abort(); }
const char* Tile::GetTypeStr() { std::abort(); }
bool Tile::Unk_05(float, float) { std::abort(); }
Tile* Tile::SetTraitValue(int, float, const char*) { std::abort(); }
void Tile::ClearTextures() { std::abort(); }
TileShaderProperty* Tile::GetShaderProperty() { std::abort(); }
void Tile::SetAlphaAndOverlayColor(NiNode*, float, NiColorAlpha*) { std::abort(); }

// Isolate renderer creation and the outer menu. Tile ownership, trait
// values, actions, settings and pooled token lists are the game code.
#include "BSSimpleList.h"
template<class T> BSSimpleList<T>::BSSimpleList() : m_item(nullptr), m_pkNext(nullptr) {}
template<class T> BSSimpleList<T>::~BSSimpleList() { delete m_pkNext; }
class Menu {
public:
    bool bDeleteTemplates = false;
    int iMenuThickness = 0;
    Tile* pLastTile = nullptr;
    Tile* pMenu = nullptr;
    Tile* assigned = nullptr;
    int id = 0;
    void AssignTileByID(int value, Tile* tile) { id = value; assigned = tile; }
    BSSimpleList<Tile__TileTemplate*> xTemplates;
    static const char* StripFileName(const char*);
    void Menu_AddTemplate(Tile__TileTemplate*);
    Tile* CreateTileFromTemplate(Tile*, const char*, Tile*);
};
static TileBuildStorage* DAT_011f32d0 = nullptr;
static Menu* activeMenu;
Menu* Tile::GetMenu() { return activeMenu; }
static unsigned warnings;
void _FNV_Warning(const char*, ...) { ++warnings; }
class TestTile final : public Tile {
public:
    int kind;
    explicit TestTile(int type) : kind(type) {}
    ~TestTile() override { Release(); }
    int GetType() override { return kind; }
    void Init(Tile* parent, const char* name, Tile* after) override {
        xName = name;
        SetParent(parent, after);
    }
    int assigned = 0;
    Tile* SetTraitValue(int, float, const char*) override { ++assigned; return nullptr; }
};
Tile* fnv_00a00c20::Tile_CreateByID(int type)
{
    if (type == Tile::eHotRect)
        type = Tile::eImage;
    return type == Tile::eRect || type == Tile::eImage ? new TestTile(type) : nullptr;
}
namespace tile_path_resolver {
struct UITile;
UITile* Interface_GetStringRoot() { std::abort(); }
}
Tile* FUN_00706cd0() { std::abort(); }
Tile* Tile_SearchForTileByName(Tile*, const char*);
int Tile_TextToTraitAndParam(const char*, char*);
MenuValueDescriptor* LoadCompressedXML(const char*, const char*) { std::abort(); }
struct AutoTileLock {
    AutoTileLock() { AutoTileLock_AutoTileLock(); }
    ~AutoTileLock() { _FUN_00a04500(); }
};
namespace fnv_00a0a410 { void Warning_005b5e40(const char*, ...) { std::abort(); } }
void NotifyHandlersByKey(Tile::Value*);
// The device state and controller hardware are test inputs.
bool DAT_011c70eb;
bool DAT_011c70ed, DAT_011c70ee;
float DAT_01189494 = 1280.f;
unsigned DAT_0118947c;
int DAT_01189480;
static bool padConnected;
bool FnvInput::ControllerAvailable() { return padConnected; }
#include "menu_bodies.inl"
namespace fnv_00a09410 {
__declspec(thread) int DAT_012722b4;
}

static void checkScreenMetrics()
{
    assert(g_011d8bd8.uValue.i == 15 && g_011d8bf0.uValue.i == 15);
    assert(g_011d8bfc.uValue.i == 15 && g_011d8bc0.uValue.i == 15);
    FILE* file = nullptr;
    assert(fopen_s(&file, "safe.ini", "w") == 0);
    assert(std::fputs("[Interface]\niSafeZoneX=-13\niSafeZoneY=17\niSafeZoneXWide=23\niSafeZoneYWide=29\n", file) >= 0);
    assert(!fclose(file));
    SettingT<INISettingCollection>::GetCollection()->j_ReadSettingsFromFile_SettingCollection_VSetting_QEAA_NPEBD_Z("safe.ini");
    for (unsigned mode = 0; mode < 8; ++mode) {
        DAT_011c70eb = (mode & 1) != 0;
        DAT_011c70ed = (mode & 2) != 0;
        DAT_011c70ee = (mode & 4) != 0;
        DAT_01189494 = 1440.f;
        assert(InterfaceManager::GetScreenSafeX() == ((mode & 6) == 6 ? 576.f : DAT_011c70eb ? 23.f : -13.f));
        assert(InterfaceManager::GetScreenSafeY() == (DAT_011c70eb ? 29.f : 17.f));
    }
    DAT_011c70ed = DAT_011c70ee = DAT_011c70eb = false;
    auto checkDimensions = [](unsigned width, int height, float menuWidth, float menuHeight) {
        DAT_0118947c = width;
        DAT_01189480 = height;
        assert(InterfaceManager::GetScreenWidth() == menuWidth && InterfaceManager::GetScreenHeight() == menuHeight);
        assert(Interface::GetScreenWidth() == menuWidth && Interface::GetScreenHeight() == menuHeight);
        assert(InterfaceManager::GetRealScreenWidth() == width && InterfaceManager::GetRealScreenHeight() == height);
        assert(Interface::GetRealScreenWidth() == width && Interface::GetRealScreenHeight() == height);
    };
    checkDimensions(640, 480, 1280.f, 960.f);
    checkDimensions(1920, 1080, static_cast<float>(1920. / 1080. * 960.), 960.f);
    checkDimensions(1080, 1920, 1280.f, static_cast<float>(1920. / 1080. * 1280.));
    checkDimensions(960, 960, 1280.f, 960.f);
}

static void checkSettings()
{
    assert(g_011debac.uValue.i == 10 && g_011deec0.uValue.i == 10);
    assert(g_011f33bc.uValue.u == 0xfffbe9ffu && g_011f33c8.uValue.i == 3);
    assert(!std::strcmp(g_011f3368.uValue.str, "Interface\\InterfaceShared.tai"));
    FILE* f = nullptr;
    assert(fopen_s(&f, "menu.ini", "w") == 0);
    assert(std::fputs("[Main]\nsDefaultTexAtlas=test.tai\n"
                      "[Menu]\niDebugTextFont=7\nrDebugTextColor=12,34,56\n"
                      "[Display]\niDebugTextTopBottomOffset=17\niDebugTextLeftRightOffset=19\n"
                      "[Fonts]\n", f) >= 0);
    Setting* fonts[] = {&g_011f3414, &g_011f3420, &g_011f342c, &g_011f3438,
                        &g_011f3444, &g_011f3450, &g_011f345c, &g_011f3468};
    for (int i = 1; i <= 8; ++i)
        assert(std::fprintf(f, "sFontFile_%d=test%d.fnt\n", i, i) > 0);
    assert(!std::fclose(f));
    auto* settings = SettingT<INISettingCollection>::GetCollection();
    settings->j_ReadSettingsFromFile_SettingCollection_VSetting_QEAA_NPEBD_Z("menu.ini");
    assert(g_011debac.uValue.i == 17 && g_011deec0.uValue.i == 19);
    assert(g_011f33bc.uValue.u == 0x0c2238ffu && g_011f33c8.uValue.i == 7);
    assert(!std::strcmp(g_011f3368.uValue.str, "test.tai"));
    for (int i = 0; i < 8; ++i)
        assert("test" + std::to_string(i + 1) + ".fnt" == fonts[i]->uValue.str);
}

static void checkTextTable()
{
    ClearMenuTraits();
    for (unsigned mode = 0; mode != 4; ++mode)
    {
        padConnected = (mode & 1) != 0;
        DAT_011c70eb = (mode & 2) != 0;
        Tile_LoadTextTable();
        auto& traits = MenuTraits();
        assert(traits.GetCount() == 224);
        int value;
        for (auto key : {"&xenon;", "&XBOX;"})
            assert(traits.GetAt(key, value) && value == static_cast<int>(padConnected));
        assert(traits.GetAt("&widescreen;", value) && value == static_cast<int>(DAT_011c70eb));
        assert(traits.GetAt("&generic;", value) && value == -1);
        assert(traits.GetAt("&false;", value) && value == 0);
        assert(traits.GetAt("&StatsMenu;", value) && value == 1003);
        assert(traits.GetAt("alpha", value) && value == 4009);
        assert(traits.GetAt("USER0", value) && value == 4100);
        assert(traits.GetAt("3d", value) && value == 904);
        assert(traits.GetAt("nif", value) && value == 904);
        assert(traits.GetAt("globals", value) && value == 5007);
    }
    ClearMenuTraits();
    padConnected = DAT_011c70eb = false;
}

static void checkMaps()
{
    BSStringMap<int> collision(1);
    char key[] = "First";
    collision.SetAt(key, 1);
    key[0] = 'X';
    collision.SetAt("second", 2);
    collision.SetAt("FIRST", 3);
    assert(collision.GetCount() == 2);
    auto* pos = collision.GetFirstPos();
    int value = 0;
    const char* name = nullptr;
    collision.GetNext(pos, name, value);
    assert(pos && value == 2 && !std::strcmp(name, "second"));
    collision.GetNext(pos, name, value);
    assert(!pos && value == 3 && !std::strcmp(name, "First"));
    assert(collision.RemoveAt("first") && !collision.RemoveAt("first"));
    assert(!collision.GetAt("missing", value) && value == 3);
    assert(collision.GetAt("second", value) && value == 2);
    auto& traits = MenuTraits();
    traits.SetAt("Font", 14);
    assert(traits.GetAt("fONT", value) && value == 14);
    assert(!std::strcmp(Tile_TraitToText(14), "Font") && !Tile_TraitToText(15));
}

static void checkSharedStorage()
{
    BSStringT<char> copy("menu");
    assert(copy.sLen == 4 && !std::strcmp(copy.pString, "menu"));
    assert(copy.Set("x", 48) && copy.sMaxLen == 48);
    assert(copy.Set("updated", 0) && copy.sMaxLen == 48);
    assert(!copy.Set(nullptr, 0) && !copy.pString);
    // The Audio constructor initializes two lists, each at a 12-byte stride.
    // Neither their pop nor their destructor owns the message.
    unsigned messages[2] = {17, 29};
    const void* lastNode;
    {
        BSPooledPointerList<void> channels[2];
        static_assert(sizeof(channels) == 24);
        channels[0].Push(messages);
        channels[0].Push(messages + 1);
        assert(channels[1].Empty());
        assert(channels[0].PopFront() == messages);
        lastNode = channels[0].m_pkHead;
        assert(!channels[0].m_pkHead->m_pkPrev && channels[0].m_pkTail == lastNode);
    }
    BSPooledPointerList<Tile__TileTemplateItem> tokens;
    tokens.Push(nullptr);
    assert(tokens.m_pkTail == lastNode);
    tokens.ClearNodes();
    assert(tokens.Empty() && !tokens.m_pkHead && !tokens.m_pkTail);
    assert(messages[0] == 17 && messages[1] == 29);
}

static void checkTokens()
{
    auto& traits = MenuTraits();
    traits.SetAt("template", 999);
    traits.SetAt("rect", 901);
    traits.SetAt("width", 4001);
    traits.SetAt("label", 4002);
    TileBuildStorage owner;
    auto pair = [&](int kind, const char* text, bool literal = false) {
        owner.Active()->AddPair(kind, text, 23, literal);
    };
    pair(0, "template");
    pair(3002, "example", true);
    auto* sub = owner.FindTemplateByName("example");
    assert(sub && owner.Active() == sub && owner.current->items.Empty());
    pair(0, "rect");
    pair(3002, "panel", true);
    pair(0, "WIDTH");
    pair(3001, "-12.5");
    pair(1, "width");
    pair(0, "label");
    pair(3001, "rect", true);
    pair(1, "label");
    pair(1, "rect");
    pair(1, "template");
    assert(owner.Active() == owner.current && sub->items.m_kItemCount.m_uiCount == 4);
    auto* start = sub->items.m_pkHead;
    assert(start->m_element->kind == 6 && !std::strcmp(start->m_element->text.pString, "panel"));
    auto* width = start->m_pkNext->m_element;
    assert(width->kind == 8 && width->integer == 4001 && width->value == -12.5f);
    auto* label = sub->items.m_pkTail->m_pkPrev->m_element;
    assert(label->kind == 8 && label->integer == 4002 && !std::strcmp(label->text.pString, "rect"));
    assert(sub->items.m_pkTail->m_element->kind == 7 && spareCount > 0);
    Menu menu;
    TestTile root(Tile::eRect);
    menu.Menu_AddTemplate(sub);
    auto* panel = menu.CreateTileFromTemplate(&root, "example", nullptr);
    assert(panel && panel->pParent == &root && !strcmp(panel->xName.String(), "panel"));
    assert(panel->GetFloat(4001) == -12.5f && !strcmp(panel->GetString(4002), "rect"));
    panel->Set(4002, panel->GetString(4002), true);
    assert(!strcmp(panel->GetString(4002), "rect"));
    panel->Set(4002, 71.0f, true);
    assert(!panel->GetString(4002) && panel->GetFloat(4002) == 71.0f);
    Tile_DeleteGlobalItems();
    assert(spareCount == 0 && !std::strcmp(label->text.pString, "rect"));
}

static void checkTree()
{
    MenuTraits().SetAt("sibling", 0x138c);
    MenuTraits().SetAt("child", 0x138d);
    MenuTraits().SetAt("parent", 0x1389);
    TileBuildStorage storage;
    auto* source = storage.NewSubTemplate("Panel");
    Menu menu;
    activeMenu = &menu;
    menu.Menu_AddTemplate(source);
    auto token = [&](int kind, float value = 0, int id = 0, const char* text = "") {
        auto* item = new Tile__TileTemplateItem{};
        item->kind = kind;
        item->value = value;
        item->integer = id;
        item->text = text;
        item->line = 55;
        source->Append(item);
    };
    token(6, 901, 0, "root");
    token(6, 901, 0, "read");
    token(4, 4010);
    token(10, 4011, Tile::VA_COPY, "sibling(WRITE)");
    token(9, 2, 2001);
    token(5);
    token(7);
    token(6, 906, 0, "write");
    token(8, 7, 4011);
    token(7);
    token(7);
    TestTile parent(Tile::eRect);
    parent.Tile_SetChangeFlag(0x10000);
    assert(!parent.uiFlags);
    assert(!menu.CreateTileFromTemplate(&parent, "panel", nullptr));
    auto* first = menu.CreateTileFromTemplate(&parent, "Panel", &parent);
    assert(first && menu.pLastTile == &parent && !DAT_011f32d0);
    auto* read = first->GetChildByName("read");
    auto* write = first->GetChildByName("write");
    assert(read && write && read->pParent == first && write->pParent == first);
    assert(Tile_GetTileByName(first, "child(WRITE)") == nullptr);
    assert(Tile_GetTileByName(first, "child(write)") == write);
    assert(Tile_GetTileByName(write, "sibling") == read);
    assert(Tile_GetTileByName(read, "parent") == first);
    assert(Tile_GetTileByName(read, "WrItE") == write);
    assert(write->GetFloat(0xfb2) == 255.f && (write->uiFlags & 0x20));
    assert(!strcmp(write->GetString(0xfcc), "solid.dds"));
    assert(!strcmp(write->GetString(0xff9), "test.tai"));
    assert(read->GetFloat(4010) == 9.f);
    write->Set(4011, 13.f, true);
    assert(read->GetFloat(4010) == 15.f);
    read->Set(4010, 17.f, true);
    write->Set(4011, 34.f, true);
    assert(read->GetFloat(4010) == 17.f);
    write->Set(0xfaa, 42.f, true);
    assert(menu.id == 42 && menu.assigned == write);
    auto* second = menu.CreateTileFromTemplate(&parent, "Panel", first);
    assert(second && second != first && menu.pLastTile == first);
    assert(second->GetChildByName("read")->GetFloat(4010) == 9.f);
    assert(source->items.m_pkHead->m_element->line == 55);
    source = storage.NewSubTemplate("invalid");
    menu.Menu_AddTemplate(source);
    token(6, 9999);
    const auto before = warnings;
    assert(!menu.CreateTileFromTemplate(&parent, "invalid", nullptr));
    assert(warnings == before + 1 && !DAT_011f32d0);
    assert(menu.CreateTileFromTemplate(&parent, "Panel", nullptr));
    activeMenu = nullptr;
}

static void checkIndexedTraits()
{
    const int base = Tile_AddUserTrait("_choice_", -1);
    const int second = Tile_AddUserTrait("_choice_2", -1);
    assert(base >= 10000 && second == base + 1);
    assert(Tile_AddUserTrait("_CHOICE_", -1) == base);
    assert(MenuTraitIndex(base) == -1 && MenuTraitIndex(second) == 2);
    assert(Tile_GetExtraDataFromTraitName("_choice_17") == 17);
    assert(Tile_GetExtraDataFromTraitName("none") == 0);
    assert(Tile_GetExtraDataFromTraitName("_name") == 0);
    assert(Tile_AddUserTrait("&_third", -1) > second);
    TestTile origin(Tile::eRect), result(Tile::eRect);
    assert(!origin.GetIndexedTraitValue(-1, 2));
    origin.Set(base, 17.0f, true);
    origin.Set(second, 43.0f, true);
    result.Set(4012, 2.0f, true);
    auto* value = result.GetValue(4012);
    value->Tile_Value_AddRefValueAction(Tile::VA_COPY, &origin, base);
    value->Evaluate(false);
    assert(value->fValue == 43.0f);
    result.Set(4012, 3.0f, false); // no _choice_3, fall back to the base
    assert(value->fValue == 17.0f);
    ClearMenuTraits();
    assert(MenuTraitIndex(base) == 0 && MenuTraitIndex(second) == 0 && !MenuTraits().GetCount());
}

static void checkNumericActions()
{
    TestTile tile(Tile::eRect);
    auto evaluate = [&](float input, int op, float operand) {
        tile.Set(4012, input, true);
        auto* value = tile.GetValue(4012);
        value->AppendFloatAction(op, operand);
        value->Evaluate(false);
        return value->fValue;
    };
    assert(evaluate(17, Tile::VA_MOD, 5) == 2);
    assert(evaluate(17, Tile::VA_MOD, 0.25f) == 17);
    assert(evaluate(17, Tile::VA_MOD, 0) == 17);
    assert(evaluate(-2147483648.0f, Tile::VA_MOD, -1) == 0);
    assert(evaluate(17, Tile::VA_ROUND, 0) == 17);
    assert(evaluate(17, Tile::VA_ROUND, 5) == 15);
}

static void checkXML()
{
    std::string longXML(100001, 'x');
    longXML += "</tag>";
    auto* large = CompressMenuXML(longXML.c_str(), longXML.size());
    assert(large->length == longXML.size() + 1 && longXML + "\n" == large->data);
    delete large;
    const char input[] = "<menu>\n<!--hidden-->\t<font />  </menu>";
    auto* cached = CompressMenuXML(input, sizeof(input) - 1);
    assert(!std::strcmp(cached->data, "<menu><font/></menu>"));
    assert(std::strlen(cached->data) == cached->length);
    MenuFiles().SetAt("file.xml", cached);
    assert(Menu_GetXML("menus\\file.xml", true) == cached);
    auto* editable = Menu_GetXML("file.xml", false);
    assert(editable != cached && editable->data != cached->data);
    editable->data[0] = 'X';
    delete editable;
    assert(cached->data[0] == '<');

    auto* build = new TileBuildStorage;
    assert(build->Active() == build->current);
    auto* first = build->NewSubTemplate("first");
    auto* second = build->NewSubTemplate("second");
    assert(build->FindTemplateByName("first") == first);
    assert(build->FindTemplateByName("second") == second);
    assert(!build->FindTemplateByName("absent"));
    auto* item = new Tile__TileTemplateItem{};
    item->text = "hello";
    first->Append(item);
    first->Append(new Tile__TileTemplateItem{});
    delete first->PopTail();
    assert(first->items.m_pkHead == first->items.m_pkTail && first->items.m_kItemCount.m_uiCount == 1);
    Menu_SetParsedXML("file.xml", build);
    assert(Menu_GetParsedXML("file.xml") == build);
    Menu ui;
    Menu_RemoveFromXMLArchive("menus\\file.xml", &ui);
    assert(ui.bDeleteTemplates && !Menu_GetParsedXML("file.xml"));
    assert(!ParsedMenus().GetCount() && !MenuFiles().GetCount());
    assert(!std::strcmp(first->items.m_pkHead->m_element->text.pString, "hello"));
    delete second;
    delete first;
    TileBuildStorage owned;
    owned.NewSubTemplate("owned");
    owned.SetTemplate(nullptr);
}

// Use the actual BSShader attachment methods and scene-list cleanup. A test
// property exercises both sides of the type check without needing a device.
NiProperty::NiProperty() = default;
NiProperty::~NiProperty() = default;
const NiRTTI* NiProperty::GetRTTI() const { return nullptr; }
enum NiProperty::Type NiProperty::GetType() const { return COUNT; }

#ifndef FNV_TEST_COMPILED_NIOBJECT
#include "ni_controller_smoke.inl"
#include "scene_equal_smoke.inl"
#endif
#include "menu_property_lookup.inl"
#include "fnv_scene_controllers.inl"

static void checkAddonPhase()
{
    struct Texture final : NiProperty {
        enum NiProperty::Type GetType() const override { return TEXTURING; }
    };
    ControllerTrace trace;
    NiPointer<NiNode> root(new NiNode(0)), child(new NiNode(0));
    root->AddObjectAt(3, child.m_pObject);
    NiPointer<NiProperty> older(new Texture), newer(new Texture);
    child->AttachProperty(static_cast<NiObject*>(older.m_pObject));
    child->AttachProperty(static_cast<NiObject*>(newer.m_pObject));
    auto add = [&](NiObjectNET& owner) {
        auto* head = new TracedTimeController(trace, 'H');
        head->IncRefCount(); // released by the owner
        owner.m_spControllers = head;
        head->m_spNext = new TracedTimeController(trace, 'T');
        head->m_fFrequency = 7.0f;
        head->m_fPhase = head->m_spNext->m_fPhase = 0.5f;
        return head;
    };
    auto* own = add(*root.m_pObject);
    auto* nested = add(*child.m_pObject);
    auto* skipped = add(*older.m_pObject);
    auto* selected = add(*newer.m_pObject);
    assert(child->GetProperty(5) == newer.m_pObject);
    for (float phase : { -1.25f, 9.75f }) {
        TESObjectREFR_RandomizeAddons(root.m_pObject, phase);
        for (auto* c : { own, nested, selected }) {
            assert(c->m_fPhase == phase && c->m_spNext->m_fPhase == phase);
            assert(c->m_fFrequency == 7.0f && c->GetRefCount() == 1);
            assert(c->m_spNext->GetRefCount() == 1);
        }
        assert(skipped->m_fPhase == 0.5f && skipped->m_spNext->m_fPhase == 0.5f);
    }
}

static void checkPropertyLinks()
{
    struct Shade final : NiProperty {
        enum NiProperty::Type GetType() const override { return SHADE; }
    };
    NiPointer<NiProperty> first(new Shade), second(new Shade), invalid(new NiProperty);
    {
        NiPointer<NiNode> node(new NiNode(0));
        auto& list = node->m_kPropertyList;
        node->AttachProperty(static_cast<NiObject*>(invalid.m_pObject));
        node->NiAVObject_AttachProperty(static_cast<void*>(nullptr));
        assert(!list.m_pkHead && !list.m_pkTail && !list.m_kItemCount.m_uiCount);
        node->AttachProperty(static_cast<NiObject*>(first.m_pObject));
        node->NiAVObject_AttachProperty(second.m_pObject);
        assert(list.m_kItemCount.m_uiCount == 2);
        assert(list.m_pkHead->m_element.m_pObject == second.m_pObject);
        assert(list.m_pkTail->m_element.m_pObject == first.m_pObject);
        assert(list.m_pkHead->m_pkNext == list.m_pkTail && list.m_pkTail->m_pkPrev == list.m_pkHead);
        assert(!list.m_pkHead->m_pkPrev && !list.m_pkTail->m_pkNext);
        assert(node->NiAVObject::GetProperty(NiProperty::SHADE) == second.m_pObject);
        assert(!node->NiAVObject::GetProperty(NiProperty::MATERIAL));
        NiPointer<NiNode> root(new NiNode(0)), branch(new NiNode(0));
        assert(!FnvSceneSlots::Size(branch.m_pObject) && !FnvSceneSlots::Occupied(branch.m_pObject));
        root->AddObjectAt(2, branch.m_pObject);
        branch->AddObjectAt(4, node.m_pObject);
        assert(FnvSceneSlots::Size(branch.m_pObject) == 5);
        assert(FnvSceneSlots::Occupied(branch.m_pObject) == 1);
        assert(!FnvSceneSlots::At(branch.m_pObject, 0));
        assert(FnvSceneSlots::At(branch.m_pObject, 4) == node.m_pObject);
        const auto refs = node->NiRefObject::GetRefCount();
        assert(!TESObjectREFR_HasTimeControllers(nullptr));
        assert(!TESObjectREFR_HasTimeControllers(root.m_pObject));
        // A presence-only token. No actual controller is updated or owned.
        unsigned token = 0;
        auto* present = reinterpret_cast<NiTimeController*>(&token);
        root->m_spControllers = present;
        assert(TESObjectREFR_HasTimeControllers(root.m_pObject));
        root->m_spControllers = nullptr;
        node->m_spControllers = present;
        assert(TESObjectREFR_HasTimeControllers(root.m_pObject));
        node->m_spControllers = nullptr;
        node->m_uFlags &= ~0x40000u;
        first->m_spControllers = present;
        auto* head = list.m_pkHead;
        auto* saved = head->m_element.m_pObject;
        head->m_element.m_pObject = nullptr;
        assert(node->NiAVObject::GetProperty(NiProperty::SHADE) == first.m_pObject);
        assert(TESObjectREFR_HasTimeControllers(root.m_pObject));
        assert(list.m_pkHead == head && head->m_pkNext == list.m_pkTail);
        head->m_element.m_pObject = saved;
        first->m_spControllers = nullptr;
        assert(!TESObjectREFR_HasTimeControllers(root.m_pObject));
        assert(node->NiRefObject::GetRefCount() == refs);
        assert(first->GetRefCount() == 2 && second->GetRefCount() == 2);
    }
    assert(first->GetRefCount() == 1 && second->GetRefCount() == 1 && invalid->GetRefCount() == 1);
}

int main()
{
#ifdef FNV_TEST_COMPILED_NIOBJECT
    checkNiObject();
#endif
    checkScreenMetrics();
    checkSettings();
    for (int i = 0; i < 3; ++i) {
        checkSharedStorage();
        checkTextTable();
        checkMaps();
        checkTokens();
        checkTree();
        checkIndexedTraits();
        checkNumericActions();
        checkPropertyLinks();
        const auto live = NiRefObject::ms_lObjectCount;
        checkAddonPhase();
#ifndef FNV_TEST_COMPILED_NIOBJECT
        checkSceneEquality();
#endif
        assert(live == NiRefObject::ms_lObjectCount);
        assert(FnvTile::ReactionsBySource().empty() && !FnvTile::PendingCount());
        checkXML();
        NiGlobalStringTable_FreeUnusedStrings();
    }
    std::puts("Win32 Menu: screen metrics, safe zones, 224 traits, controller/aspect toggles, settings, strings, node pool, XML, templates, tree, shader properties and cleanup passed");
}
