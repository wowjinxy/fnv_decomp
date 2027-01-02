// Exercise the compiled object libraries with the same stream and heap as the menu check.
#include "NiLODData.h"
#include "NiRangeLODData.h"
#include "fnv_native_nistream.h"
#include "NiRTTI.h"
#include "NiObjectGroup.h"
#include "NiFixedString.h"
#include "NiTPrimitiveArray.h"
#include "NiViewerStrings.h"
#include "NiBound.h"
#include "NiPlane.h"
#include "NiPoint3Sqrt.h"
#include <cmath>
#include "NiAlphaProperty.h"
#include "nirefobject_queue.h"
#include <climits>
#include <stdexcept>
#include <thread>
#include <type_traits>
#include "ni_controller_smoke.inl"
#include "ni_culling_smoke.inl"
#include "ni_ordered_stream_smoke.inl"
#include "ni_fade_viewer_smoke.inl"
#include "ni_matrix_smoke.inl"
#include "fnv_win32_sequence_helper.inl"
#include "fnv_win32_text_key_io.inl"
#include "fnv_win32_text_keys.inl"
#include "fnv_win32_text_key_copy.inl"

void NiGlobalStringTable_FreeUnusedStrings();
char* __fastcall NiPlane_GetViewerString(const NiPlane*, void*, const char*);

#include "NiExtraData.h"
#include "archive_clone_map_test.h"
#include "fnv_win32_alpha.inl"
#include "fnv_win32_scene_defaults.h"
namespace fnv_scene { DefaultProperty alpha; }
#define FNV_TEST_NET_PROCESS_CLONE
#include "menu_alpha_bodies.inl"
#include "NiFogProperty.h"
#include "fnv_color_values.inl"
#include "menu_fog_bodies.inl"
#include "menu_stencil_bodies.inl"
#include "ni_av_palette_smoke.inl"
#include "BSFogProperty.h"
#include "fnv_win32_bs_fog.inl"
#include "ni_light_smoke.inl"
#include "ni_value_smoke.inl"
#include "ni_clear_z_smoke.inl"
#include "ni_process_smoke.inl"
#include "ni_face_node_smoke.inl"
#include "ni_scene_clone_smoke.inl"
#include "ni_shader_texture_set_smoke.inl"

namespace {
static_assert(sizeof(NiRefObject) == 8 && offsetof(NiRefObject, m_uiRefCount) == 4);
static_assert(offsetof(ScrapHeapTaskQueue, lock) == 4);
static_assert(sizeof(NiObject) == 8 && sizeof(NiLODData) == 8);
static_assert(std::is_abstract_v<NiLODData>);
static_assert(offsetof(NiStream, m_kGroups) == 0xc8 && offsetof(NiStream, m_pkIstr) == 0x24c);

struct ConstructionFailure final : NiMemObject
{
    explicit ConstructionFailure(void*& block) { block = this; throw 1; }
};

void checkMemory()
{
    auto* early = _NiMalloc_00aa1070(0);
    assert(early && FnvMemory::Size(early) >= 1);
    assert(FnvMemory::Initialize());
    _NiFree_00aa10f0(early);
    assert(!FnvMemory::Size(early));
    _NiFree_00aa10f0(nullptr);
    assert(!_NiMalloc_00aa1070(UINT_MAX));

    // Cover the failure path of new-expressions in the font and shader callers.
    void* failed = nullptr;
    try {
        new ConstructionFailure(failed);
        std::abort();
    } catch (int) {
        assert(failed && !FnvMemory::Size(failed));
    }
    auto* array = NiMemObject::operator new[](49);
    assert(FnvMemory::Size(array) >= 49);
    NiMemObject::operator delete[](array, 49);
    assert(!FnvMemory::Size(array));
}

void checkViewerText(const void* text, const char* expected)
{
    assert(text && FnvMemory::Size(text) > std::strlen(expected));
    assert(!std::strcmp(static_cast<const char*>(text), expected));
    _NiFree_00aa10f0(const_cast<void*>(text));
    assert(!FnvMemory::Size(text));
}

void checkPointMath()
{
    assert(NiPoint3::ZERO.x == 0 && NiPoint3::ZERO.y == 0 && NiPoint3::ZERO.z == 0);
    NiPlane plane;
    assert(plane.m_kNormal == 0 && plane.y == 0 && plane.z == 0 && plane.m_fConstant == 0);
    NiPoint3 point;
    point.x = plane.m_kNormal = -1.5f;
    point.y = plane.y = 2.f;
    point.z = plane.z = 3.f;
    plane.m_fConstant = 7.25f;
    checkViewerText(point.GetViewerString_00a59af0("xyz"), "xyz = (-1.5,2,3)");
    checkViewerText(NiPlane_GetViewerString(&plane, nullptr, "plane"), "(-1.5,2,3), 7.25");
    assert(!NiPoint3_ms_pSqrtTable);
    for (int cycle = 0; cycle < 3; ++cycle) {
        NiPoint3::InitializePoint3();
        auto* table = NiPoint3_ms_pSqrtTable;
        assert(table && FnvMemory::Size(table) >= 0x400);
        NiPoint3::InitializePoint3();
        assert(NiPoint3_ms_pSqrtTable == table);
        for (unsigned i = 0; i < 256; ++i) {
            const double interval = 1.0 + (i % 128) / 128.0;
            const float root = static_cast<float>(std::sqrt(i < 128 ? interval : 2 * interval));
            unsigned bits;
            std::memcpy(&bits, &root, sizeof(bits));
            assert(table[i] == (bits & 0x7fffff));
        }
        assert(NiPoint3Sqrt::Length(0, 0, 0) == 0);
        assert(NiPoint3Sqrt::InverseLength(0, 0, 0) == 0);
        assert(NiPoint3Sqrt::Length(3, -4, 0) == 5);
        assert(NiPoint3Sqrt::Length(0.25f, 0, 0.25f) == std::sqrt(0.125f));
        assert(NiPoint3Sqrt::InverseLength(0, 0.25f, 0) == 4);
        NiPoint3::ShutdownPoint3();
        assert(!NiPoint3_ms_pSqrtTable && !FnvMemory::Size(table));
    }
}

void checkSceneHandles()
{
    // These distinct strings collide in the game's 513-bucket table.
    const auto live = NiRefObject::ms_lObjectCount;
    char* first;
    char* second;
    {
        NiPointer<NiNode> node(new NiNode(0));
        NiObjectNET* object = node.m_pObject;
        NiAVObject* scene = node.m_pObject;
        assert(object->m_uiRefCount == 1);
        object->IncRefCount();
        scene->IncRefCount();
        node->IncRefCount();
        assert(object->m_uiRefCount == 4);
        node->DecRefCount();
        scene->DecRefCount();
        object->DecRefCount();
        assert(object->m_uiRefCount == 1);

        node->SetName(NiFixedString("Key-6"));
        first = NiGlobalStringTable::GetRealBufferStart(object->m_kName.m_kHandle);
        scene->SetName(NiFixedString("Key-6"));
        object->SetName(object->m_kName);
        NiGlobalStringTable_FreeUnusedStrings();
        assert(FnvMemory::Size(first) && !std::strcmp(object->m_kName.m_kHandle, "Key-6"));
        object->SetName(NiFixedString("Key-40"));
        second = NiGlobalStringTable::GetRealBufferStart(object->m_kName.m_kHandle);
        assert(first != second);
        NiGlobalStringTable_FreeUnusedStrings();
        assert(!FnvMemory::Size(first) && FnvMemory::Size(second));
        assert(!std::strcmp(object->m_kName.m_kHandle, "Key-40"));
    }
    NiGlobalStringTable_FreeUnusedStrings();
    assert(!FnvMemory::Size(second) && NiRefObject::ms_lObjectCount == live);
}

void checkViewerStrings()
{
    NiBound sphere;
    sphere.m_kCenter.x = -3.5f;
    sphere.m_kCenter.y = 0.0f;
    sphere.m_kCenter.z = 12.25f;
    sphere.m_fRadius = 31.5f;
    checkViewerText(sphere.GetViewerString_00a7fb20("bound%"),
                    "bound% = (-3.5, 0, 12.25) , 31.5");
    assert(!sphere.GetViewerString_00a7fb20(nullptr));
    checkViewerText(NiGetViewerString("flag", true), "flag = true");
    checkViewerText(NiGetViewerString("flag", false), "flag = false");
    checkViewerText(FormatStringAssignment("letter", 'Z'), "letter = Z");
    checkViewerText(NiGetViewerString_00a7d410("byte", UCHAR_MAX), "byte = 255");
    checkViewerText(NiGetViewerString_00a7d450("short", SHRT_MIN), "short = -32768");
    checkViewerText(NiGetViewerString_00a7d490("word", USHRT_MAX), "word = 65535");
    checkViewerText(NiGetViewerString_00a7d4d0("signed", INT_MIN), "signed = -2147483648");
    checkViewerText(NiGetViewerString_00a7d510("count", UINT_MAX), "count = 4294967295");
    checkViewerText(NiGetViewerString_00a7d550("scale", 1.25f), "scale = 1.25");
    checkViewerText(NiGetViewerString_00a7d5e0("name", nullptr), "name = NULL");
    checkViewerText(NiGetViewerString_00a7d5e0("name", ""), "name = ");
    const std::string value(1024, '%');
    checkViewerText(NiGetViewerString_00a7d5e0("%s", value.c_str()), ("%s = " + value).c_str());

    NiObject object;
    NiViewerStringsArray lines(0, 2);
    object.GetViewerStrings(&lines);
    assert(lines.m_usSize == 3 && lines.m_usESize == 3 && lines.m_usMaxSize == 4);
    char address[64];
    sprintf_s(address, "this = %p", static_cast<void*>(&object));
    checkViewerText(lines.m_pBase[0], "--- NiObject ---");
    checkViewerText(lines.m_pBase[1], address);
    checkViewerText(lines.m_pBase[2], "m_uiRefCount = 0");

    NiViewerStringsArray full(USHRT_MAX, 1);
    full.m_usSize = full.m_usMaxSize;
    auto* dropped = NiViewerStrings_NiGetViewerString_Title("full");
    assert(dropped && FnvMemory::Size(dropped));
    AppendViewerString(full, dropped);
    assert(full.m_usSize == USHRT_MAX && !full.m_usESize && !FnvMemory::Size(dropped));
}

}

// The parent viewers are linked from the Gamebryo archives; the shader
// viewers and pass names below come from the rebuilt shader sources.
#include "BSShaderPPLightingProperty.h"
// No texture assets are loaded by this test. Keep these unrelated lifetime
// dependencies out of the viewer probe and fail if handed a live texture.
template<> inline NiPointer<BSTextureSet>::NiPointer() : m_pObject(nullptr) {}
template<> inline NiPointer<BSTextureSet>::~NiPointer() { assert(!m_pObject); }
template<> inline NiPointer<BSShaderPPLightingProperty__TangentSpaceData>::NiPointer() : m_pObject(nullptr) {}
template<> inline NiPointer<BSShaderPPLightingProperty__TangentSpaceData>::~NiPointer() { assert(!m_pObject); }
template<> inline NiPointer<BSShaderPPLightingProperty::TextureEffectData>::NiPointer() : m_pObject(nullptr) {}
template<> inline NiPointer<BSShaderPPLightingProperty::TextureEffectData>::~NiPointer() { assert(!m_pObject); }
static const char* BSUtilities_GetTextureName(void* t) { assert(!t); return nullptr; }
BSShaderLightingProperty::BSShaderLightingProperty() : lLightList{}, uiReferenceID(123) {}
NiObject* BSShaderLightingProperty::MakeClone(CloningProcess&) { std::abort(); }
unsigned short BSShaderLightingProperty::GetNumberOfActiveLights() { return 0; }
BSShaderPPLightingProperty::BSShaderPPLightingProperty() : spTextures{}, pbGlossMap(nullptr), TextureClampMode(0) {}
NiObject* BSShaderPPLightingProperty::MakeClone(CloningProcess&) { std::abort(); }
void BSShaderPPLightingProperty::LoadBinary(NiStream&) { std::abort(); }
void BSShaderPPLightingProperty::LinkObject(NiStream&) { std::abort(); }
bool BSShaderPPLightingProperty::RegisterStreamables(NiStream&) { std::abort(); }
void BSShaderPPLightingProperty::SaveBinary(NiStream&) { std::abort(); }
bool BSShaderPPLightingProperty::IsEqual(NiObject*) const { std::abort(); }
void BSShaderPPLightingProperty::PostLinkObject(NiStream&) { std::abort(); }
#include "shader_viewer_bodies.inl"

#include "menu_shade_bodies.inl"
#include "menu_culling_property_bodies.inl"
#include "fnv_win32_sort_adjust.inl"
#include "ni_sort_smoke.inl"
#include "ni_screen_smoke.inl"
BSShaderProperty::BSShaderProperty() = default;
BSShaderProperty::ShaderPassList::PassArray::~PassArray() = default;
BSShaderProperty::ShaderPassEntry::ShaderPassEntry(NiGeometry*, unsigned short type, bool first,
                                                  unsigned char, ShadowSceneLight*, ...)
    : m_usShaderPassType(type), m_bIsBest(first) {}

namespace {
void checkShaderFades()
{
    static_assert(offsetof(BSShaderLightingProperty, uiReferenceID) == 0x70);
    static_assert(offsetof(BSShaderPPLightingProperty, spTextures) == 0xac);
    static_assert(offsetof(BSShaderPPLightingProperty, TextureClampMode) == 0xd8);
    static_assert(offsetof(BSShaderPPLightingProperty, fRefractionPower) == 0xe0);
    BSShaderPPLightingProperty pp;
    pp.ulFlags[0] = 0x81;
    pp.ulFlags[1] = 0;
    pp.fCameraDistance = 12.0f;
    assert(pp.GetSpecularLODFade() == 1 && pp.GetEnvMapLODFade() == 1);
    DAT_011f9454 = 10; DAT_011f9458 = 14;
    DAT_011f945c = 9; DAT_011f9460 = 13;
    DAT_011f9464 = 11; DAT_011f9468 = 15;
    assert(pp.GetSpecularLODFade() == 0.5f && pp.GetEnvMapLODFade() == 0.25f);
    pp.ulFlags[0] |= 0x20000;
    assert(pp.GetEnvMapLODFade() == 0.75f);
    pp.ulFlags[1] = 0x800000;
    assert(pp.GetSpecularLODFade() == 1 && pp.GetEnvMapLODFade() == 1);
    pp.ulFlags[1] = 0;
    pp.fCameraDistance = 10;
    assert(pp.GetSpecularLODFade() == 1 && pp.GetEnvMapLODFade() == 1);
    pp.fCameraDistance = 15;
    assert(pp.GetSpecularLODFade() == 0 && pp.GetEnvMapLODFade() == 0);
    assert(!pp.GetClampNI());
    pp.TextureClampMode = 3;
    assert(pp.GetClampNI() == 3);

    struct FixedFade final : BSShaderPPLightingProperty {
        float GetSpecularLODFade() override { return 1.0f; }
        float GetEnvMapLODFade() override { return 1.0f; }
    } fixed;
    fixed.ulFlags[0] = 0x81;
    fixed.ulFlags[1] = 0;
    fixed.fCameraDistance = 15;
    fixed.fAlpha = fixed.fFadeAlpha = fixed.fEnvmapScale = 1;
    fixed.fDepthBias = 0;
    fixed.iShader = fixed.iLastRenderPassState = 0;
    fixed.pRenderPassList = nullptr;
    NiViewerStringsArray lines(0, 2);
    static_cast<NiObject*>(&fixed)->GetViewerStrings(&lines);
    assert(lines.m_usSize >= 6);
    const auto n = lines.m_usSize;
    assert(!std::strcmp(lines.m_pBase[n - 6], "--- BSShaderPPLightingProperty ---"));
    assert(!std::strcmp(lines.m_pBase[n - 3], "clamp = true"));
    assert(!std::strcmp(lines.m_pBase[n - 2], "specular lod = 1"));
    assert(!std::strcmp(lines.m_pBase[n - 1], "envmap lod = 1"));
    for (unsigned i = 0; i < n; ++i) _NiFree_00aa10f0(const_cast<char*>(lines.m_pBase[i]));
    std::puts("Win32 shader fades: range, priority, bypass, clamp and virtual overrides passed");
}

void checkShaderViewer()
{
    static_assert(sizeof(BSShaderProperty) == 0x60 && offsetof(BSShaderProperty, ulFlags) == 0x20);
    static_assert(offsetof(BSShaderProperty, pRenderPassList) == 0x3c && offsetof(BSShaderProperty, iShader) == 0x58);
    BSShaderProperty shader;
    NiObject* object = &shader;
    const NiRTTI* type = object->GetRTTI();
    assert(type == &BSShaderProperty::ms_RTTI && type->m_pkBaseRTTI == &NiShadeProperty::ms_RTTI);
    assert(type->m_pkBaseRTTI->m_pkBaseRTTI == &NiProperty::ms_RTTI);
    shader.ulFlags[0] = 0;
    shader.ulFlags[1] = 0;
    shader.fAlpha = shader.fFadeAlpha = 1.0f;
    shader.fDepthBias = 0.0f;
    shader.iShader = -1;
    shader.iLastRenderPassState = 5;
    shader.pRenderPassList = nullptr;
    static_assert(offsetof(NiObjectNET, m_kName) == 8 && offsetof(NiShadeProperty, m_uFlags) == 0x18);
    auto check = [object](const char* name, const char* smooth, std::initializer_list<const char*> expected) {
        NiViewerStringsArray lines(0, 2);
        object->GetViewerStrings(&lines);
        assert(lines.m_usSize == expected.size() + 8 && lines.m_usESize == lines.m_usSize);
        char address[64];
        sprintf_s(address, "this = %p", static_cast<void*>(object));
        checkViewerText(lines.m_pBase[0], "--- NiObject ---");
        checkViewerText(lines.m_pBase[1], address);
        checkViewerText(lines.m_pBase[2], "m_uiRefCount = 0");
        checkViewerText(lines.m_pBase[3], "--- NiObjectNET ---");
        checkViewerText(lines.m_pBase[4], name);
        checkViewerText(lines.m_pBase[5], "--- NiProperty ---");
        checkViewerText(lines.m_pBase[6], "--- NiShadeProperty ---");
        checkViewerText(lines.m_pBase[7], smooth);
        unsigned i = 8;
        for (const char* text : expected) checkViewerText(lines.m_pBase[i++], text);
    };
    shader.m_uFlags = 0xfffe;
    check("m_kName = NULL", "m_bSmooth = false", {"--- BSShaderProperty ---", "Shader Index = -1",
           "iLastRenderPassState = 5", "--- pRenderPassList not found ---"});

    shader.ulFlags[0] = (1u << 31) | 0x80;
    shader.ulFlags[1] = 1u | (1u << 23) | (1u << 24);
    shader.fAlpha = 0.5f;
    shader.fFadeAlpha = 0.25f;
    shader.fDepthBias = 1.25f;
    shader.fEnvmapScale = 1.5f;
    using Entry = BSShaderProperty::ShaderPassEntry;
    Entry tile(nullptr, 757, true, 0, nullptr), last(nullptr, 758, false, 0, nullptr),
          past(nullptr, 759, false, 0, nullptr);
    Entry* entries[] = {&tile, nullptr, &last, &past};
    BSShaderProperty::ShaderPassList passes{};
    passes.m_kRenderPasses.m_pBase = entries;
    passes.m_uiCount = 4;
    shader.pRenderPassList = &passes;
    shader.m_uFlags |= 1;
    shader.m_kName.m_kHandle = NiGlobalStringTable::AddString("viewer%test");
    check("m_kName = viewer%test", "m_bSmooth = true", {"--- BSShaderProperty ---", "environment mapping = true",
           "zbuffer test = true", "zbuffer write = true", "stinger prop = true", "fAlpha = 0.5",
           "fFadeAlpha = 0.25", "fDepthBias = 1.25", "Envmap Scale = 1.5", "Shader Index = -1",
           "iLastRenderPassState = 5", "number of passes = 4", " Fpass = BSSM_TILE", "  pass = ???"});
    std::puts("Win32 shader viewer: parent, flags, fields, pass bounds and ownership passed");
}
}

namespace {
struct LifetimeProbe final : NiRefObject
{
    unsigned& releases;
    unsigned& destroyed;
    LifetimeProbe(unsigned& r, unsigned& d) : releases(r), destroyed(d) {}
    void DeleteThis() override { ++releases; NiRefObject::DeleteThis(); }
    ~LifetimeProbe() override { ++destroyed; }
};

void checkReferences()
{
    const auto live = NiRefObject::ms_lObjectCount;
    unsigned releases = 0, destroyed = 0;
    auto* object = new LifetimeProbe(releases, destroyed);
    assert(FnvMemory::Size(object) >= sizeof(*object));
    assert(!object->GetRefCount() && NiRefObject::ms_lObjectCount == live + 1);
    {
        NiPointer<NiRefObject> owner(object);
        {
            auto copy = owner;
            assert(copy->GetRefCount() == 2);
        }
        assert(owner->GetRefCount() == 1 && !releases && !destroyed);
        auto share = [object] {
            for (unsigned i = 0; i < 10000; ++i) {
                NiPointer<NiRefObject> temporary(object);
            }
        };
        std::thread worker(share);
        share();
        worker.join();
        assert(owner->GetRefCount() == 1 && !releases && !destroyed);
    }
    assert(releases == 1 && destroyed == 1 && !FnvMemory::Size(object));
    assert(NiRefObject::ms_lObjectCount == live);
}

struct QueueProbe final : ScrapHeapTaskQueue
{
    void vfn_00() override { std::abort(); }
    void vfn_04() override { std::abort(); }
    void vfn_08() override { std::abort(); }
    void vfn_0c() override { std::abort(); }
    void vfn_10() override { std::abort(); }
    unsigned calls = 0;
    struct Failure {};
    bool Enqueue(void* message) override
    {
        assert(lock == 1 && message == this);
        if (++calls == 3)
            throw Failure{};
        return calls != 2;
    }
};

void checkQueue()
{
    QueueProbe queue;
    assert(queue.QueueCall(&queue) && !queue.lock && queue.calls == 1);
    assert(!queue.QueueCall(&queue) && !queue.lock && queue.calls == 2);
    try {
        queue.QueueCall(&queue);
        std::abort();
    } catch (const QueueProbe::Failure&) {
        assert(!queue.lock && queue.calls == 3);
    }
    assert(queue.QueueCall(&queue) && !queue.lock && queue.calls == 4);
}

class LODProbe final : public NiLODData
{
public:
    unsigned assignments = 0;
    NiObjectGroup* group = nullptr;
    void SetGroup(NiObjectGroup* value) override { group = value; ++assignments; }
    int GetLODLevel(const NiCamera*, NiLODNode*) const override { std::abort(); }
    void UpdateWorldData(NiLODNode*) override { std::abort(); }
    NiLODData* Duplicate() override { std::abort(); }
    int GetLODIndex(int) const override { std::abort(); }
};

struct GroupInput final : NiBinaryStream
{
    unsigned value = 0;
    unsigned available = 4;
    GroupInput()
    {
        m_pfnRead = [](NiBinaryStream* stream, void* dst, unsigned bytes, unsigned* widths, unsigned count) {
            auto& input = *static_cast<GroupInput*>(stream);
            assert(bytes == 4 && count == 1 && widths[0] == 4);
            std::memcpy(dst, &input.value, input.available);
            return input.available;
        };
    }
};

void checkAlphaFlags()
{
    NiAlphaProperty alpha;
    alpha.m_ucAlphaTestRef = 0x69;
    for (unsigned word : {0u, 0xffffu, 0xa55au, 0x5aa5u}) {
        for (unsigned mode = 0; mode <= 0xffff; ++mode) {
            alpha.m_uFlags = static_cast<unsigned short>(word);
            alpha.NiAlphaProperty_SetSrcBlendMode(mode);
            assert(alpha.m_uFlags == static_cast<unsigned short>((word & ~0x1eu) | (mode << 1)));
            alpha.m_uFlags = static_cast<unsigned short>(word);
            alpha.NiAlphaProperty_SetDestBlendMode(mode);
            assert(alpha.m_uFlags == static_cast<unsigned short>((word & ~0x1e0u) | (mode << 5)));
            assert(alpha.m_ucAlphaTestRef == 0x69);
        }
        for (bool set : {false, true}) {
            for (unsigned bit = 0; bit < 16; ++bit) {
                const auto mask = static_cast<unsigned short>(1u << bit);
                const unsigned expected = set ? word | mask : word & ~mask;
                alpha.m_uFlags = static_cast<unsigned short>(word);
                alpha.NiAlphaProperty_SetBit(set, mask);
                assert(alpha.m_uFlags == expected);
                alpha.m_uFlags = static_cast<unsigned short>(word);
                switch (mask) {
                case 1: alpha.NiAlphaProperty_SetAlphaBlending(set); break;
                case 0x200: alpha.SetFlag512(set); break;
                case 0x2000: alpha.NiAlphaProperty_SetNoSorter(set); break;
                default: continue;
                }
                assert(alpha.m_uFlags == expected && alpha.m_ucAlphaTestRef == 0x69);
            }
        }
    }
}

void checkAlphaLifetime()
{
    const auto live = NiRefObject::ms_lObjectCount;
    {
        using namespace FaceAlphaProbe;
        assert(!BSFaceGenManager_GetHairTeethAlphaProperty());
        Manager owner;
        DAT_011d59e8 = &owner;
        assert(!BSFaceGenManager_GetHairTeethAlphaProperty());
        Initialize(owner.m_spAlpha);
        auto* hair = BSFaceGenManager_GetHairTeethAlphaProperty();
        assert(hair == owner.m_spAlpha.m_pObject && hair->m_uiRefCount == 1);
        assert(hair->m_uFlags == 0x12ec && hair->m_ucAlphaTestRef == 100);
        for (unsigned i = 0; i < 256; ++i) {
            hair->m_uFlags = 0xe3ff;
            hair->SetTestMode(i & 7);
            hair->NiAlphaProperty_SetTestRef(static_cast<unsigned char>(i));
            assert(hair->m_uFlags == (0xe3ff | ((i & 7) << 10)) && hair->m_ucAlphaTestRef == i);
        }
        DAT_011d59e8 = nullptr;
        assert(!BSFaceGenManager_GetHairTeethAlphaProperty() && hair->m_uiRefCount == 1);
    }
    assert(NiRefObject::ms_lObjectCount == live);
    NiAlphaProperty__SDMInit();
    auto* global = fnv_scene::alpha.value;
    assert(global && global->GetType() == NiProperty::ALPHA && global->m_uiRefCount == 1);
    {
        NiPointer<NiObject> instance(CreateNiAlphaProperty());
        auto* alpha = static_cast<NiAlphaProperty*>(instance.m_pObject);
        assert(alpha != global && alpha->IsEqual(global) && !alpha->IsEqual(nullptr));
        assert(alpha->GetRTTI()->m_pkBaseRTTI == &NiProperty::ms_RTTI);
        assert(alpha->m_uFlags == 0xec && !alpha->m_ucAlphaTestRef);
        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        assert(instance->MakeClone(context) == alpha && map.entries[0].m_val == alpha);
        assert(alpha->m_uiRefCount == 1);
        alpha->m_uFlags |= 0xc000;
        assert(alpha->IsEqual(global));
        alpha->m_ucAlphaTestRef = 0xe1;
        assert(!alpha->IsEqual(global));
        treeCloneActive = 1;
        NiPointer<NiObject> forced(instance->MakeClone(context));
        treeCloneActive = 0;
        auto* copy = static_cast<NiAlphaProperty*>(forced.m_pObject);
        assert(copy != alpha && map.entries[0].m_val == copy && map.allocated == 1);
        assert(copy->m_uFlags == 0xc0ec && copy->m_ucAlphaTestRef == 0xe1);
        for (unsigned bit = 0; bit < 16; ++bit) {
            copy->m_uFlags = alpha->m_uFlags ^ (1u << bit);
            assert(alpha->IsEqual(copy) == (bit >= 14));
        }
        NiViewerStringsArray lines(0, 2);
        instance->GetViewerStrings(&lines);
        const auto n = lines.m_usSize;
        assert(n >= 8 && !std::strcmp(lines.m_pBase[n-8], "--- NiAlphaProperty ---"));
        assert(!std::strcmp(lines.m_pBase[n-6], "m_eSrcBlend = ALPHA_SRCALPHA"));
        assert(!std::strcmp(lines.m_pBase[n-5], "m_eDestBlend = ALPHA_INVSRCALPHA"));
        for (unsigned i = 0; i < n; ++i) _NiFree_00aa10f0(const_cast<char*>(lines.m_pBase[i]));
        ControllerTrace trace;
        auto* controller = new TracedTimeController(trace, 'A');
        controller->IncRefCount();
        alpha->m_spControllers = controller;
        {
            NiPointer<NiObject> controlled(instance->MakeClone(context));
            auto* cloned = static_cast<NiAlphaProperty*>(controlled.m_pObject);
            assert(!treeCloneActive && cloned != alpha && cloned != copy);
            assert(map.entries[0].m_val == cloned && cloned->m_spControllers == controller);
            assert(controller->m_uiRefCount == 2 && cloned->m_uFlags == alpha->m_uFlags);
        }
        assert(controller->m_uiRefCount == 1);
        NiAlphaProperty__SDMShutdown();
        assert(!fnv_scene::alpha.value && alpha->m_uiRefCount == 1);
    }
    assert(NiRefObject::ms_lObjectCount == live);
}

void checkCullingLifetime()
{
    const auto live = NiRefObject::ms_lObjectCount;
    const char* name = "NiCullingProperty";
    assert(!FnvNif::FindFactory(name));
    assert(NiStream::RegisterObjectLoader(name, NiCullingProperty_CreateObject) == 0);
    auto factory = FnvNif::FindFactory(name);
    assert(factory == NiCullingProperty_CreateObject);
    CreateCullingProperty();
    {
        auto* global = static_cast<NiCullingProperty*>(fnv_scene::culling.value);
        assert(global && global->GetType() == NiProperty::CULLING && !(global->m_uFlags & 1));
        NiPointer<NiNode> node(new NiNode(0));
        node->AttachProperty(static_cast<NiObject*>(global));
        assert(node->GetProperty(1) == global && global->m_uiRefCount == 2);
        NiPointer<NiObject> instance(factory());
        auto* prop = static_cast<NiCullingProperty*>(instance.m_pObject);
        assert(prop != global && instance->IsEqual(global) && !instance->IsEqual(nullptr));
        assert(prop->GetRTTI() == &g_cullingPropertyRTTI);
        assert(prop->GetRTTI()->m_pkBaseRTTI == &NiProperty::ms_RTTI);
        for (unsigned bit = 0; bit < 16; ++bit) {
            prop->m_uFlags = static_cast<unsigned short>(1u << bit);
            assert(instance->IsEqual(global) == (bit != 0));
        }
        prop->m_uFlags = 0xe149;
        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        NiPointer<NiObject> result(instance->MakeClone(context));
        auto* copy = static_cast<NiCullingProperty*>(result.m_pObject);
        assert(copy != prop && map.assigned == 1 && map.entries[0].m_val == copy);
        assert(copy->m_uFlags == 0xe149 && result->IsEqual(prop));
        NiViewerStringsArray lines(0, 2);
        result->GetViewerStrings(&lines);
        const auto n = lines.m_usSize;
        assert(n >= 2 && !std::strcmp(lines.m_pBase[n-2], "--- NiCullingProperty ---"));
        assert(!std::strcmp(lines.m_pBase[n-1], "bCulled = true"));
        NiCullingProperty__SDMShutdown();
        NiCullingProperty__SDMShutdown();
        assert(!fnv_scene::culling.value && global->m_uiRefCount == 1);
    }
    NiStream::UnregisterObjectLoader(name);
    assert(!FnvNif::FindFactory(name) && NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 culling: slot 1, factory, default, flags, clone, viewer and release passed");
}

void checkShadeLifetime()
{
    const auto live = NiRefObject::ms_lObjectCount;
    const char* name = "NiShadeProperty";
    assert(!FnvNif::FindFactory(name));
    assert(NiStream::RegisterObjectLoader(name, NiShadeProperty::CreateObject) == 0);
    auto factory = FnvNif::FindFactory(name);
    assert(factory == NiShadeProperty::CreateObject);
    NiShadeProperty__SDMInit();
    {
        auto* global = fnv_scene::shade.value;
        assert(global && global->GetType() == NiProperty::SHADE && global->m_uiRefCount == 1);
        NiPointer<NiNode> node(new NiNode(0));
        node->AttachProperty(static_cast<NiObject*>(global));
        assert(node->GetProperty(3) == global && global->m_uiRefCount == 2);
        NiPointer<NiObject> instance(factory());
        auto* shade = static_cast<NiShadeProperty*>(instance.m_pObject);
        assert(shade->GetRTTI() == &NiShadeProperty::ms_RTTI);
        assert(shade->m_uFlags == 1 && shade->GetShaderType() == -1);
        assert(shade != global && shade->IsEqual(global) && !shade->IsEqual(nullptr));
        shade->iShaderPropertyType = 12;
        for (unsigned bit = 0; bit < 16; ++bit) {
            shade->m_uFlags = 1 ^ (1u << bit);
            assert(instance->IsEqual(global) == (bit != 0));
        }
        shade->m_uFlags = 0x5aa6;
        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        NiPointer<NiObject> result(instance->MakeClone(context));
        auto* copy = static_cast<NiShadeProperty*>(result.m_pObject);
        assert(copy != shade && map.assigned == 1 && map.entries[0].m_val == copy);
        assert(copy->m_uFlags == shade->m_uFlags && copy->GetShaderType() == -1);
        assert(copy->IsEqual(shade) && shade->GetShaderType() == 12);
        NiShadeProperty__SDMShutdown();
        NiShadeProperty__SDMShutdown();
        assert(!fnv_scene::shade.value && node->GetProperty(3) == global && global->m_uiRefCount == 1);
    }
    NiStream::UnregisterObjectLoader(name);
    assert(!FnvNif::FindFactory(name) && NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 shade: factory, lifetime, slot 3, shader subtype, equality and clone passed");
}

void checkStencilLifetime()
{
    const auto live = NiRefObject::ms_lObjectCount;
    constexpr auto name = "NiStencilProperty";
    assert(!FnvNif::FindFactory(name));
    assert(NiStream::RegisterObjectLoader(name, NiStencilProperty_CreateObject) == 0);
    auto factory = FnvNif::FindFactory(name);
    assert(factory == NiStencilProperty_CreateObject);
    NiStencilProperty__SDMInit();
    {
        auto* global = fnv_scene::stencil.value;
        assert(global && global->GetType() == NiProperty::STENCIL && global->m_uiRefCount == 1);
        NiPointer<NiNode> node(new NiNode(0));
        node->AttachProperty(static_cast<NiObject*>(global));
        assert(node->GetProperty(4) == global && global->m_uiRefCount == 2);
        NiPointer<NiObject> instance(factory());
        auto* st = static_cast<NiStencilProperty*>(instance.m_pObject);
        assert(st != global && st->IsEqual(global) && !st->IsEqual(nullptr));
        assert(st->mode == 0x4180 && !st->reference && st->mask == ~0u);
        assert(st->GetRTTI() == &NiStencilProperty::ms_kRTTI);
        assert(st->GetRTTI()->m_pkBaseRTTI == &NiProperty::ms_RTTI);
        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        treeCloneActive = 1;
        assert(instance->MakeClone(context) == st && map.entries[0].m_val == st);
        treeCloneActive = 0;
        for (unsigned bit = 0; bit < 16; ++bit) {
            st->mode = 0x4180 ^ (1u << bit);
            assert(!instance->IsEqual(global));
        }
        st->mode = 0x4180;
        st->reference = 0xaabbccddu;
        assert(!st->IsEqual(global));
        st->reference = 0;
        st->mask = 0x89abcdefu;
        assert(!st->IsEqual(global));
        st->mode = 0xffff;
        st->reference = 0x11223344;
        NiViewerStringsArray lines(0, 2);
        instance->GetViewerStrings(&lines);
        const auto n = lines.m_usSize;
        assert(n >= 9 && !std::strcmp(lines.m_pBase[n-9], "--- NiStencilProperty ---"));
        assert(!std::strcmp(lines.m_pBase[n-5], "Test Funtion = UNKNOWN!!!"));
        assert(!std::strcmp(lines.m_pBase[n-4], "Test Fail Action = UNKNOWN!!!"));
        assert(!std::strcmp(lines.m_pBase[n-3], "Depth Fail Action = UNKNOWN!!!"));
        assert(!std::strcmp(lines.m_pBase[n-2], "Test Pass Action = UNKNOWN!!!"));
        assert(!std::strcmp(lines.m_pBase[n-1], "Draw Mode = DRAW_BOTH"));
        for (unsigned i = 0; i < n; ++i) _NiFree_00aa10f0(const_cast<char*>(lines.m_pBase[i]));
        ControllerTrace trace;
        st->m_spControllers = new TracedTimeController(trace, 'S');
        st->m_spControllers->IncRefCount();
        NiPointer<NiObject> cloned(instance->MakeClone(context));
        auto* copy = static_cast<NiStencilProperty*>(cloned.m_pObject);
        assert(copy != st && copy->mode == 0xffff && copy->mask == 0x89abcdefu);
        assert(copy->reference == 0x11223344 && copy->m_spControllers == st->m_spControllers);
        assert(map.entries[0].m_val == copy && copy->m_spControllers->m_uiRefCount == 2);
        NiStencilProperty__SDMShutdown();
        assert(!fnv_scene::stencil.value && global->m_uiRefCount == 1);
    }
    NiStream::UnregisterObjectLoader(name);
    assert(!FnvNif::FindFactory(name) && NiRefObject::ms_lObjectCount == live);
}

void checkFogLifetime()
{
    const auto live = NiRefObject::ms_lObjectCount;
    NiFogProperty__SDMInit();
    {
        auto* global = fogDefault.value;
        assert(global->GetType() == 13 && global->m_uiRefCount == 1);
        NiPointer<NiNode> node(new NiNode(0));
        node->AttachProperty(static_cast<NiObject*>(global));
        assert(!node->m_kPropertyList.m_kItemCount.m_uiCount && global->m_uiRefCount == 1);
        NiPointer<NiObject> instance(CreateNiFogProperty());
        auto* fog = static_cast<NiFogProperty*>(instance.m_pObject);
        assert(fog != global && fog->IsEqual(global) && !fog->IsEqual(nullptr));
        assert(!fog->m_uFlags && fog->m_fDepth == 1 && !fog->m_kColor.r);
        assert(fog->GetRTTI()->m_pkBaseRTTI == &NiProperty::ms_RTTI);
        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        treeCloneActive = 1;
        assert(instance->MakeClone(context) == fog && map.entries[0].m_val == fog);
        treeCloneActive = 0;
        for (unsigned bit = 0; bit < 16; ++bit) {
            fog->m_uFlags = 1u << bit;
            assert(fog->IsEqual(global) == (bit >= 3));
        }
        fog->m_uFlags = 0xf005;
        fog->m_fDepth = 0.25f;
        fog->m_kColor = NiColor(1, 0.5f, 0.25f);
        NiViewerStringsArray lines(0, 2);
        instance->GetViewerStrings(&lines);
        const auto n = lines.m_usSize;
        assert(n >= 5 && !std::strcmp(lines.m_pBase[n-5], "--- NiFogProperty ---"));
        assert(!std::strcmp(lines.m_pBase[n-2], "Function = FOG_VERTEX_ALPHA"));
        for (unsigned i = 0; i < n; ++i) _NiFree_00aa10f0(const_cast<char*>(lines.m_pBase[i]));
        ControllerTrace trace;
        fog->m_spControllers = new TracedTimeController(trace, 'F');
        fog->m_spControllers->IncRefCount();
        NiPointer<NiObject> cloned(instance->MakeClone(context));
        auto* copy = static_cast<NiFogProperty*>(cloned.m_pObject);
        assert(copy != fog && copy->m_uFlags == 0xf005 && copy->m_fDepth == 0.25f);
        assert(copy->m_kColor.b == 0.25f && copy->m_spControllers == fog->m_spControllers);
        assert(map.entries[0].m_val == copy && copy->m_spControllers->m_uiRefCount == 2);
        NiFogProperty__SDMShutdown();
        assert(!fogDefault.value);
    }
    assert(NiRefObject::ms_lObjectCount == live);
}

void checkShaderFog()
{
    const auto live = NiRefObject::ms_lObjectCount;
    // No stores to water distance, falloff or height until the caller sets them.
    alignas(BSFogProperty) unsigned char storage[sizeof(BSFogProperty)];
    std::memset(storage, 0xa5, sizeof storage);
    auto* placed = ::new (storage) BSFogProperty();
    for (unsigned i = 0; i < 8; ++i)
        assert(storage[0x34+i] == 0xa5 && storage[0x4c+i] == 0xa5);
    placed->~BSFogProperty();
    {
        NiPointer<BSFogProperty> scene(new BSFogProperty());
        auto* fog = scene.m_pObject;
        const auto start = static_cast<float>((1.0 - double(0.83f)) * 163840.0);
        assert(fog->nearDepth == start && fog->fEndDistance == 163840.f);
        assert(!fog->kPlane.m_kNormal && !fog->kPlane.y && !fog->kPlane.z && !fog->kPlane.m_fConstant);
        assert(!fog->waterColor.r && !fog->waterColor.g && !fog->waterColor.b && fog->density == 1);
        assert(fog->GetRTTI()->m_pkBaseRTTI == &NiFogProperty::ms_RTTI && fog->GetType() == 13);
        fog->m_uFlags = 0xe006;
        fog->SetEnabled(true);
        assert(fog->m_uFlags == 0xe007);
        fog->SetEnabled(false);
        assert(fog->m_uFlags == 0xe006);
        fog->SetDepthParams(0);
        assert(fog->nearDepth == 163840.f && fog->m_fDepth == 1);
        fog->SetFog(12, 27);
        fog->SetWaterFog(41, 43);
        assert(fog->nearDepth == 12 && fog->fEndDistance == 27);
        assert(fog->fStartWaterDistance == 41 && fog->fEndWaterDistance == 43);
        fog->m_fDepth = 0.5f;
        fog->m_kColor = NiColor(1, 0, 0.5f);
        fog->waterColor = NiColor(0, 1, 0);
        fog->density = 4;
        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        NiPointer<NiObject> cloned(fog->MakeClone(context));
        auto* copy = static_cast<BSFogProperty*>(cloned.m_pObject);
        assert(copy != fog && map.entries[0].m_val == copy && copy->IsEqual(fog));
        assert(copy->m_uFlags == 0xe006 && copy->m_fDepth == 0.5f && copy->m_kColor.b == 0.5f);
        assert(copy->nearDepth == start && copy->fEndDistance == 163840.f);
        assert(copy->density == 1 && !copy->waterColor.g);
        NiViewerStringsArray lines;
        fog->GetViewerStrings(&lines);
        const auto n = lines.m_usSize;
        assert(n >= 8 && !std::strcmp(lines.m_pBase[n-3], "--- BSFogProperty ---"));
        assert(std::strstr(lines.m_pBase[n-2], "fog start distance = 12"));
        assert(std::strstr(lines.m_pBase[n-1], "fog end distance = 27"));
        for (unsigned i = 0; i < n; ++i) _NiFree_00aa10f0(const_cast<char*>(lines.m_pBase[i]));
        NiPointer<BSFogProperty> shadow(fog);
        scene = fog;
        assert(fog->m_uiRefCount == 2);
        scene = nullptr;
        assert(fog->m_uiRefCount == 1);
        shadow = nullptr;
    }
    assert(NiRefObject::ms_lObjectCount == live);
}

void checkPropertyStreams()
{
    static_assert(offsetof(NiStream, m_usNiPropertyFlags) == 0x288);
    static_assert(offsetof(NiStream, m_usNiTimeControllerFlags) == 0x286);
    static_assert(offsetof(NiAlphaProperty, m_uFlags) == 0x18);
    static_assert(offsetof(NiAlphaProperty, m_ucAlphaTestRef) == 0x1a);
    struct Input final : NiBinaryStream
    {
        // Group, empty name, zero extra data links, null controller, flags, test ref.
        unsigned char bytes[41] = {0,0,0,0, 0,0,0,0, 0,0,0,0,
            0xff,0xff,0xff,0xff, 0x5a,0xc3,0xe1};
        unsigned available = sizeof(bytes);
        Input()
        {
            m_pfnRead = [](NiBinaryStream* s, void* dst, unsigned n, unsigned* sizes, unsigned count) {
                auto& input = *static_cast<Input*>(s);
                const unsigned pos = input.GetPosition();
                assert(count == 1 && sizes[0] == n && pos <= input.available);
                if (n > input.available - pos)
                    return 0u;
                std::memcpy(dst, input.bytes + pos, n);
                return n;
            };
        }
    };
    struct Output final : NiBinaryStream
    {
        unsigned char bytes[30]{};
        Output()
        {
            m_pfnWrite = [](NiBinaryStream* s, const void* src, unsigned n, unsigned* sizes, unsigned count) {
                auto& output = *static_cast<Output*>(s);
                const unsigned pos = output.GetPosition();
                assert(count == 1 && sizes[0] == n && pos + n <= sizeof(output.bytes));
                std::memcpy(output.bytes + pos, src, n);
                return n;
            };
        }
    };
    for (unsigned version : {0x0a000101u, 0x0a000102u}) {
        const bool legacy = version < 0x0a000102;
        const unsigned end = legacy ? 20 : 18;
        for (unsigned available : {end - 1, end}) {
            Input input;
            input.bytes[end - 2] = 0x97;
            input.bytes[end - 1] = 0xb4;
            input.available = available;
            NiPointer<NiObject> object(NiCullingProperty_CreateObject());
            NiStream stream;
            stream.m_uiNifFileVersion = version;
            stream.m_usNiPropertyFlags = 0x1314;
            stream.m_pkIstr = &input;
            bool truncated = false;
            try { object->LoadBinary(stream); }
            catch (const std::runtime_error&) { truncated = true; }
            stream.m_pkIstr = nullptr;
            assert(truncated == (available != end));
            assert(input.GetPosition() == (truncated ? end - 2 : end));
            assert(stream.m_usNiPropertyFlags == (legacy ? 0xc35a : 0x1314));
            if (truncated)
                continue;
            object->LinkObject(stream);
            assert(static_cast<NiCullingProperty*>(object.m_pObject)->m_uFlags == 0xb497);
            Output output;
            NiStream save;
            assert(object->RegisterStreamables(save) && !object->RegisterStreamables(save));
            save.m_pkOstr = &output;
            object->SaveBinary(save);
            save.m_pkOstr = nullptr;
            const unsigned char expected[] = {0xff,0xff,0xff,0xff, 0,0,0,0, 0xff,0xff,0xff,0xff, 0x97,0xb4};
            assert(output.GetPosition() == sizeof(expected) && !std::memcmp(output.bytes, expected, sizeof(expected)));
        }
    }
    std::puts("Win32 culling: separate legacy flags, direct flags, truncation and exact stream passed");
    for (unsigned version : {0x14010001u, 0x14010002u}) {
        const unsigned char packed[] = {0xff,0xff,0xff,0xff, 0,0,0,0, 0xff,0xff,0xff,0xff,
            0x47,0x5a, 0x78,0x56,0x34,0x12, 0xef,0xcd,0xab,0x89};
        const bool legacy = version < 0x14010002;
        Input input;
        std::memcpy(input.bytes, packed, sizeof(packed));
        if (legacy) {
            input.bytes[12] = 1;
            const unsigned fields[] = {5, 0x12345678, 0x89abcdefu, 3, 4, 4, 2};
            std::memcpy(input.bytes + 13, fields, sizeof(fields));
        }
        NiPointer<NiObject> obj(NiStencilProperty_CreateObject());
        NiStream stream;
        stream.m_pkIstr = &input;
        stream.m_uiNifFileVersion = version;
        obj->LoadBinary(stream);
        stream.m_pkIstr = nullptr;
        assert(input.GetPosition() == (legacy ? 41 : sizeof(packed)));
        obj->LinkObject(stream);
        auto* st = static_cast<NiStencilProperty*>(obj.m_pObject);
        assert(st->mode == 0x5a47 && st->reference == 0x12345678 && st->mask == 0x89abcdefu);
        Output output;
        NiStream save;
        assert(obj->RegisterStreamables(save) && !obj->RegisterStreamables(save));
        save.m_pkOstr = &output;
        obj->SaveBinary(save);
        save.m_pkOstr = nullptr;
        assert(output.GetPosition() == sizeof(packed) && !std::memcmp(output.bytes, packed, sizeof(packed)));

        Input shortInput;
        std::memcpy(shortInput.bytes, input.bytes, sizeof(input.bytes));
        shortInput.available = input.GetPosition() - 1;
        NiStream partial;
        partial.m_uiNifFileVersion = version;
        partial.m_pkIstr = &shortInput;
        NiPointer<NiObject> shortObj(NiStencilProperty_CreateObject());
        bool truncated = false;
        try {
            shortObj->LoadBinary(partial);
        } catch (const std::runtime_error&) {
            truncated = true;
        }
        partial.m_pkIstr = nullptr;
        assert(truncated && shortInput.GetPosition() == input.GetPosition() - 4);
    }
    for (unsigned version : {0x05000015u, 0x05000016u, 0x0a000101u, 0x0a000102u}) {
        Input input;
        const float values[] = {0.75f, 0.125f, 0.25f, 0.375f};
        std::memcpy(input.bytes + 18, values, sizeof(values));
        NiPointer<NiObject> obj(CreateNiFogProperty());
        NiStream load;
        load.m_pkIstr = &input;
        load.m_uiNifFileVersion = version;
        obj->LoadBinary(load);
        load.m_pkIstr = nullptr;
        obj->LinkObject(load);
        auto* fog = static_cast<NiFogProperty*>(obj.m_pObject);
        const unsigned flags = version < 0x05000016 ? 7 : version < 0x0a000102 ? 2 : 0xc35a;
        assert(input.GetPosition() == 34 && fog->m_uFlags == flags);
        assert(fog->m_fDepth == values[0] && !std::memcmp(&fog->m_kColor, values + 1, 12));
        Output output;
        NiStream save;
        save.m_pkOstr = &output;
        obj->SaveBinary(save);
        save.m_pkOstr = nullptr;
        assert(output.GetPosition() == 30 && !std::memcmp(output.bytes + 14, values, sizeof(values)));
        assert(output.bytes[12] == (flags & 255) && output.bytes[13] == (flags >> 8));
    }
    for (unsigned version : {0x0a000101u, 0x0a000102u}) {
        for (unsigned low : {0x5au, 0x5bu}) {
            // The legacy slot carries several flags, but only bit zero is smooth shading.
            Input input;
            input.bytes[16] = static_cast<unsigned char>(low);
            input.available = 18;
            NiPointer<NiObject> shade(new NiShadeProperty);
            NiStream stream;
            stream.m_pkIstr = &input;
            stream.m_uiNifFileVersion = version;
            shade->LoadBinary(stream);
            stream.m_pkIstr = nullptr;
            assert(input.GetPosition() == 18);
            shade->LinkObject(stream);
            assert(stream.m_uiLinkBlockIndex == 1 && stream.m_uiLinkIndex == 1);
            const unsigned expected = version < 0x0a000102 ? low & 1 : 0xc300 | low;
            assert(static_cast<NiShadeProperty*>(shade.m_pObject)->m_uFlags == expected);
            Output output;
            NiStream save;
            assert(shade->RegisterStreamables(save));
            assert(save.GetLinkIDFromObject(shade.m_pObject) == 0 && !shade->RegisterStreamables(save));
            save.m_pkOstr = &output;
            shade->SaveBinary(save);
            save.m_pkOstr = nullptr;
            const unsigned char prefix[] = {0xff,0xff,0xff,0xff, 0,0,0,0, 0xff,0xff,0xff,0xff};
            assert(output.GetPosition() == 14 && !std::memcmp(output.bytes, prefix, sizeof(prefix)));
            assert(output.bytes[12] == (expected & 255) && output.bytes[13] == (expected >> 8));
        }
        for (unsigned available : {16u, 18u, 19u}) {
            Input input;
            input.available = available;
            NiStream stream;
            stream.m_pkIstr = &input;
            stream.m_uiNifFileVersion = version;
            stream.m_usNiTimeControllerFlags = 0x5678;
            stream.m_usNiPropertyFlags = 0x1357;
            NiAlphaProperty alpha;
            bool truncated = false;
            try {
                alpha.LoadBinary(stream);
            } catch (const std::runtime_error&) {
                truncated = true;
            }
            stream.m_pkIstr = nullptr;
            assert(input.GetPosition() == available && truncated == (available < 19));
            assert(stream.m_usNiTimeControllerFlags == 0x5678);
            const bool inherited = version == 0x0a000101u;
            assert(stream.m_usNiPropertyFlags == (inherited && available >= 18 ? 0xc35a : 0x1357));
            assert(alpha.m_uFlags == (available < 18 ? 0xec : inherited ? 0x035a : 0xc35a));
            assert(alpha.m_ucAlphaTestRef == (truncated ? 0 : 0xe1));
            if (!truncated) {
                alpha.LinkObject(stream);
                Output output;
                NiStream save;
                save.m_pkOstr = &output;
                static_cast<NiObject*>(&alpha)->SaveBinary(save);
                save.m_pkOstr = nullptr;
                assert(output.GetPosition() == 15 && output.bytes[12] == 0x5a);
                assert(output.bytes[13] == (inherited ? 3 : 0xc3) && output.bytes[14] == 0xe1);
            }
        }
    }
}

struct RangeIO final : NiBinaryStream
{
    // Three center values, count, then two pairs of near/far planes.
    unsigned words[8] = {0x3f800000, 0xc0000000, 0x40400000, 2, 0, 0x41200000, 0x41200000, 0x41a00000};
    unsigned saved[8]{};
    RangeIO()
    {
        m_pfnRead = [](NiBinaryStream* stream, void* dst, unsigned n, unsigned* sizes, unsigned count) {
            auto& io = *static_cast<RangeIO*>(stream);
            assert(n == 4 && count == 1 && sizes[0] == 4 && io.GetPosition() < sizeof(io.words));
            std::memcpy(dst, &io.words[io.GetPosition() / 4], n);
            return n;
        };
        m_pfnWrite = [](NiBinaryStream* stream, const void* src, unsigned n, unsigned* sizes, unsigned count) {
            auto& io = *static_cast<RangeIO*>(stream);
            assert(n == 4 && count == 1 && sizes[0] == 4 && io.GetPosition() < sizeof(io.saved));
            std::memcpy(&io.saved[io.GetPosition() / 4], src, n);
            return n;
        };
    }
};

void checkRange()
{
    const char* name = "NiRangeLODData";
    assert(!FnvNif::FindFactory(name));
    assert(NiStream::RegisterObjectLoader(name, CreateRangeLODData) == 0);
    const auto factory = FnvNif::FindFactory(name);
    assert(factory == CreateRangeLODData);
    NiPointer<NiObject> created(factory());
    NiStream::UnregisterObjectLoader(name);
    assert(!FnvNif::FindFactory(name));
    assert(created->GetRTTI() == &NiRangeLODData::ms_RTTI);
    assert(created->GetRTTI()->m_pkBaseRTTI == &NiLODData::ms_RTTI);
    auto& range = *static_cast<NiRangeLODData*>(created.m_pObject);
    assert(range.GetLODIndex(1) == -1);
    RangeIO io;
    NiStream stream;
    stream.m_pkIstr = &io;
    created->LoadBinary(stream);
    stream.m_pkIstr = nullptr;
    assert(io.GetPosition() == sizeof(io.words) && range.m_uiRangeCount == 2);
    assert(range.m_kCenter.x == 1 && range.m_kCenter.y == -2 && range.m_kCenter.z == 3);
    assert(range.GetLODIndex(-1) == 0 && range.GetLODIndex(1) == 1 && range.GetLODIndex(9) == 1);
    range.m_kWorldCenter.y = 14;
    range.m_pRanges[1].m_fWorldNear = 20;
    io.m_uiAbsoluteCurrentPos = 0;
    stream.m_pkOstr = &io;
    created->SaveBinary(stream);
    stream.m_pkOstr = nullptr;
    assert(io.GetPosition() == sizeof(io.saved) && !std::memcmp(io.words, io.saved, sizeof(io.words)));
    NiPointer<NiLODData> duplicate(range.Duplicate());
    auto& copy = *static_cast<NiRangeLODData*>(duplicate.m_pObject);
    assert(copy.m_pRanges != range.m_pRanges && range.IsEqual(&copy));
    assert(copy.m_kWorldCenter.y == 0 && copy.m_pRanges[1].m_fWorldNear == 20);
    NiRangeLODData clone;
    range.CopyTo(&clone, nullptr);
    assert(clone.m_kWorldCenter.y == 14 && clone.m_pRanges != range.m_pRanges);
    copy.m_pRanges[1].m_fFarPlane = 99;
    assert(!range.IsEqual(&copy) && range.m_pRanges[1].m_fFarPlane == 20);
    range.SetRangeCount(1);
    assert(range.m_pRanges[0].m_fFarPlane == 10);
    range.SetRangeCount(0);
    assert(!range.m_pRanges && !range.m_uiRangeCount);
}

#include "ni_text_keys_smoke.inl"

void checkSequenceStreamHelper()
{
    constexpr auto name = "NiSequenceStreamHelper";
    const auto live = NiRefObject::ms_lObjectCount;
    assert(!FnvNif::FindFactory(name));
    assert(NiStream::RegisterObjectLoader(name, NiSequenceStreamHelper_CreateObject) == 0);
    auto factory = FnvNif::FindFactory(name);
    assert(factory == NiSequenceStreamHelper_CreateObject);
    {
        NiPointer<NiObject> hold(factory());
        auto* p = static_cast<NiSequenceStreamHelper*>(hold.m_pObject);
        assert(p && p->m_uiRefCount == 1 && !p->m_kName.m_kHandle);
        assert(!p->m_spControllers && !p->m_ppkExtra && !p->m_usExtraDataSize && !p->m_usMaxSize);
        const NiRTTI* type = p->GetRTTI();
        assert(type == &NiSequenceStreamHelper::ms_RTTI && !std::strcmp(type->m_pcName, name));
        assert(type->m_pkBaseRTTI == p->NiObjectNET::GetRTTI());
        NiStream stream;
        assert(p->RegisterStreamables(stream) && !p->RegisterStreamables(stream));
        assert(stream.GetLinkIDFromObject(p) == 0);
    }
    NiStream::UnregisterObjectLoader(name);
    assert(!FnvNif::FindFactory(name) && NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 sequence helper: registry, parent, empty fields, stream and cleanup passed");
}

void checkNiObject()
{
    const auto live = NiRefObject::ms_lObjectCount;
    checkMemory();
    checkPointMath();
    checkMatrixMath();
    checkMatrixStreams();
    std::puts("Win32 math: shared point table, matrix products, rotations and binary streams passed");
    std::puts("Win32 NiMemObject: early allocation, raw storage, constructor failure and array deletion passed");
    checkSceneHandles();
    checkShaderTextureSet();
    checkSequenceStreamHelper();
    checkTextKeys();
    checkLights();
    std::puts("Win32 scene handles: name collision, self-assignment, sweep and final release passed");
    checkSceneControllers();
    checkSceneCulling();
    checkSortAdjustNode();
    checkAlphaFlags();
    checkAlphaLifetime();
    checkStencilLifetime();
    checkShadeLifetime();
    checkCullingLifetime();
    checkAVPalette();
    checkFogLifetime();
    checkShaderFog();
    std::puts("Win32 BSFogProperty: scene lifetime, storage, base-only copy and viewers passed");
    std::puts("Win32 NiFogProperty: type, SDM, clone selection, equality and cleanup passed");
    std::puts("Win32 NiAlphaProperty: SDM, factory, shared, tree and controller clones passed");
    std::puts("Win32 NiAlphaProperty: 16 flag bits, blending, testing, sorting and threshold isolation passed");
    checkPropertyStreams();
    std::puts("Win32 NiStencilProperty: SDM, slot 4, clones, viewer, legacy and packed stream bytes passed");
    checkOrderedStream();
    checkValueNode();
    checkClearZNode();
    checkProcessClone();
    checkFaceClone();
    checkSceneClones();
    const char* ordered = "BSOrderedNode";
    assert(!FnvNif::FindFactory(ordered));
    assert(!NiStream::RegisterObjectLoader(ordered, BSOrderedNode_CreateObject));
    auto createOrdered = FnvNif::FindFactory(ordered);
    assert(createOrdered == BSOrderedNode_CreateObject);
    for (bool useStatic : {false, true}) {
        NiPointer<NiObject> owner(createOrdered());
        auto* node = static_cast<BSOrderedNode*>(owner.m_pObject);
        assert(node->GetRTTI()->m_pkBaseRTTI == &cellBSNodeType);
        assert(!node->staticBound && FnvScene::EqualFour(node->bound, NiSphere{}));
        node->bound = {1, 2, 3, 4};
        node->staticBound = useStatic;
        CloneTestTable map;
        CloningProcess context{&map, nullptr, NiObjectNET::COPY_NONE, '#'};
        NiPointer<NiObject> clone(owner->MakeClone(context));
        auto* copy = static_cast<BSOrderedNode*>(clone.m_pObject);
        assert(copy != node && map.assigned == 1 && map.entries[0].m_val == copy);
        assert(copy->GetRTTI() == node->GetRTTI() && copy->staticBound == useStatic);
        assert(FnvScene::EqualFour(copy->bound, node->bound) && owner->IsEqual(copy));
        copy->bound.y = -7;
        assert(owner->IsEqual(copy) == !useStatic);
        copy->staticBound = !useStatic;
        assert(!owner->IsEqual(copy));
    }
    NiStream::UnregisterObjectLoader(ordered);
    assert(!FnvNif::FindFactory(ordered));
    std::puts("Win32 BSOrderedNode: factory, parent, dynamic/static clone and comparison passed");
    checkFadeViewer();
    std::puts("Win32 scene viewers: typed nodes, transformed bounds, fade flags and BSX dispatch passed");
    std::puts("Win32 BSOrderedNode: versioned load, exact save bytes and truncation passed");
    std::puts("Win32 NiShadeProperty: load, link, register and exact output bytes passed");
    std::puts("Win32 NiAlphaProperty: inherited flags, direct flags and truncated records passed");
    std::puts("Win32 scene: controller gates, update order, visibility dispatch and child traversal passed");
    checkViewerStrings();
    checkShaderViewer();
    checkShaderFades();
    std::puts("Win32 NiViewerStrings: 11 formatters, sphere, array growth and release passed");
    checkReferences();
    checkQueue();
    std::puts("Win32 NiRefObject: concurrent references, final deletion and queue cleanup passed");
    checkRange();
    checkScreenLOD();
    assert(NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 range LOD: factory, payload, copy, resize and cleanup passed");
    {
        NiObject base;
        assert(base.GetRTTI() == &NiObject::ms_RTTI && base.IsEqual(&base));
        assert(!base.IsEqual(nullptr));
        GroupInput input;
        NiStream stream;
        stream.m_pkIstr = &input;
        input.value = 1;
        stream.LoadObjectGroups(); // One group with one byte of storage.
        assert(input.GetPosition() == 8 && stream.m_kGroups.m_usSize == 2);
        auto* group = stream.GetObjectGroup(1);
        assert(group && group->m_uiSize == 1 && !stream.GetObjectGroup(0));
        try {
            stream.GetObjectGroup(stream.m_kGroups.m_usSize);
            std::abort();
        } catch (const std::runtime_error&) {
            assert(stream.GetObjectGroup(1) == group);
        }
        auto* probe = new LODProbe;
        NiObject* object = probe;
        assert(!std::strcmp(object->GetRTTI()->m_pcName, "NiLODData"));
        assert(object->GetRTTI()->m_pkBaseRTTI == base.GetRTTI());
        assert(!base.IsEqual(probe) && object->IsEqual(probe));
        assert(object->RegisterStreamables(stream) && !object->RegisterStreamables(stream));
        assert(object->GetRefCount() == 1);

        for (unsigned version : {0x05000005u, 0x0a010072u}) {
            stream.m_uiNifFileVersion = version;
            object->LoadBinary(stream);
            assert(!probe->assignments && input.GetPosition() == 8);
        }
        stream.m_uiNifFileVersion = 0x05000006;
        object->LoadBinary(stream);
        assert(probe->assignments == 1 && probe->group == group && input.GetPosition() == 12);
        stream.m_uiNifFileVersion = 0x0a010071;
        input.value = 2;
        object->LoadBinary(stream);
        assert(probe->assignments == 1 && probe->group == group && input.GetPosition() == 16);
        input.value = 0;
        input.available = 2;
        object->LoadBinary(stream);
        assert(probe->assignments == 1 && probe->group == group && input.GetPosition() == 18);
        input.available = 4;
        object->LoadBinary(stream);
        assert(probe->assignments == 2 && !probe->group && input.GetPosition() == 22);
        stream.m_pkIstr = nullptr;
    }
    assert(NiRefObject::ms_lObjectCount == live);
    std::puts("Win32 NiObject: RTTI, registration, version gates, group reads and final release passed");
}
}
