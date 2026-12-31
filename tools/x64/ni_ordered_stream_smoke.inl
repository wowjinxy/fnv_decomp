// Leave the renderer and skin traversal out of the isolated node check.
#include "BSOrderedNode.h"
#include "fnv_native_stream_bytes.h"
#include "ordered_parent.inl"
#include "fnv_win32_ordered_node.inl"
#include "ordered_stream_bodies.inl"

void BSNiNode::ReparentSkinInstances(NiNode*, NiNode*) { std::abort(); }
void BSOrderedNode::OnVisible(NiCullingProcess&) { std::abort(); }

namespace {
struct OrderedStreamIO final : NiBinaryStream
{
    unsigned char bytes[160]{}; // also fits the variable-size light link fixture
    unsigned limit = sizeof(bytes);
    bool arrays = false;
    bool dismemberRows = false;

    OrderedStreamIO()
    {
        m_pfnRead = [](NiBinaryStream* s, void* dst, unsigned n, unsigned* widths, unsigned count) {
            auto& io = *static_cast<OrderedStreamIO*>(s);
            const unsigned pos = io.GetPosition();
            if (io.dismemberRows && count == 3) {
                assert(pos <= io.limit && widths[0] == 1 && widths[1] == 1 && widths[2] == 2 && !(n % 4));
                io.dismemberRows = false;
            } else {
                assert(pos <= io.limit && count == 1 && widths[0] && !(n % widths[0]));
                if (!io.arrays)
                    assert(widths[0] == n);
            }
            if (n > io.limit - pos)
                n = io.limit - pos;
            std::memcpy(dst, io.bytes + pos, n);
            return n;
        };
        m_pfnWrite = [](NiBinaryStream* s, const void* src, unsigned n, unsigned* widths, unsigned count) {
            auto& io = *static_cast<OrderedStreamIO*>(s);
            const unsigned pos = io.GetPosition();
            assert(pos <= io.limit && count == 1 && widths[0] && !(n % widths[0]));
            if (!io.arrays)
                assert(widths[0] == n);
            if (n > io.limit - pos)
                n = io.limit - pos;
            std::memcpy(io.bytes + pos, src, n);
            return n;
        };
    }

    // Build the expected PC record independently of the serializer.
    unsigned record(unsigned version, bool flag)
    {
        unsigned pos = 0;
        auto put = [&](auto value) {
            assert(pos + sizeof(value) < sizeof(bytes));
            std::memcpy(bytes + pos, &value, sizeof(value));
            pos += sizeof(value);
        };
        put(0xffffffffu); put(0u); put(0xffffffffu); // Empty name, extras, controller.
        if (version < 28)
            put(static_cast<unsigned short>(0xe));
        else
            put(0x8000eu);
        for (float f : {1.f, 2.f, 3.f, 1.f, 0.f, 0.f, 0.f, 1.f, 0.f, 0.f, 0.f, 1.f, 2.f})
            put(f); // Translation, rotation matrix and scale.
        put(0u); put(0xffffffffu); put(0u); put(0u); // Properties, collision, children, effects.
        put(-2.5f); put(3.f); put(4.75f); put(11.25f); // Center XYZ, radius.
        if (version > 23)
            put(static_cast<unsigned char>(flag));
        bytes[pos] = 0x7d; // First byte of the next record must not be consumed.
        return pos;
    }
};

void checkViewerText(const void* text, const char* expected);
void checkOrderedViewer();

void checkOrderedStream()
{
    const auto live = NiRefObject::ms_lObjectCount;
    for (unsigned version : {23u, 24u, 28u, 34u}) {
        for (bool flag : {false, true}) {
            OrderedStreamIO input;
            const unsigned size = input.record(version, flag);
            assert(size == (version == 23 ? 98u : version < 28 ? 99u : 101u));
            const bool expectedFlag = version <= 23 || flag;
            BSOrderedNode node;
            node.staticBound = !expectedFlag;
            NiObject& object = node;
            NiStream load;
            load.m_uiNifFileVersion = 0x14020007;
            load.m_BSStreamHeader.uiVersion = version;
            load.m_pkIstr = &input;
            object.LoadBinary(load);
            load.m_pkIstr = nullptr;
            assert(input.GetPosition() == size && node.staticBound == expectedFlag);
            assert(node.bound.m_kCenter == -2.5f && node.bound.y == 3.f &&
                   node.bound.z == 4.75f && node.bound.m_fRadius == 11.25f);
            object.LinkObject(load);
            assert(load.m_uiLinkBlockIndex == 4 && load.m_uiLinkIndex == 2);

            OrderedStreamIO output, expected;
            const unsigned savedSize = expected.record(34, expectedFlag);
            NiStream save;
            save.m_BSStreamHeader.uiVersion = version; // Writer has no legacy flag gate.
            save.m_pkOstr = &output;
            object.SaveBinary(save);
            save.m_pkOstr = nullptr;
            assert(output.GetPosition() == savedSize && savedSize == 101);
            assert(!std::memcmp(output.bytes, expected.bytes, savedSize));
        }
    }
    // A partial radius and a missing flag must both fail, counting only bytes transferred.
    for (unsigned limit : {98u, 100u}) {
        OrderedStreamIO input;
        input.record(34, false);
        input.limit = limit;
        BSOrderedNode node;
        NiStream load;
        load.m_uiNifFileVersion = 0x14020007;
        load.m_BSStreamHeader.uiVersion = 34;
        load.m_pkIstr = &input;
        try {
            node.LoadBinary(load);
            std::abort();
        } catch (const std::runtime_error&) {
            assert(input.GetPosition() == limit);
        }
        load.m_pkIstr = nullptr;
    }
    checkOrderedViewer();
    assert(NiRefObject::ms_lObjectCount == live);
}

void checkOrderedViewer()
{
    BSOrderedNode node;
    node.bound.m_kCenter = 2;
    node.bound.y = 3;
    node.bound.z = 4;
    node.bound.m_fRadius = 5;
    node.m_kLocal.m_Translate.x = -5;
    node.m_kWorld.m_Translate.x = 10;
    node.m_kWorld.m_Translate.y = 20;
    node.m_kWorld.m_Translate.z = 30;
    node.m_kWorld.m_fScale = 2;
    auto& rotation = node.m_kWorld.m_Rotate.m_pEntry;
    rotation[0][0] = rotation[1][1] = 0;
    rotation[0][1] = -1;
    rotation[1][0] = 1;

    auto check = [&](unsigned flags, const char* expectedWorld, bool visual) {
        for (bool fixed : {false, true}) {
            node.staticBound = fixed;
            node.m_uFlags = flags;
            const auto* originalBound = node.m_kWorldBound;
            NiViewerStringsArray lines(0, 2);
            NiObject& base = node;
            base.GetViewerStrings(&lines);
            assert(node.m_kWorldBound == originalBound && node.m_uFlags == flags);
            const unsigned expectedCount = 23u + !!(flags & 0x800) + !!(flags & 0x400) + !!(flags & 0x2000);
            assert(lines.m_usSize == expectedCount && lines.m_usESize == expectedCount);
            unsigned index = 0;
            auto line = [&](const char* expected) {
                assert(index < lines.m_usSize);
                checkViewerText(lines.m_pBase[index++], expected);
            };
            char address[64];
            sprintf_s(address, "this = %p", static_cast<void*>(&base));
            line("--- NiObject ---");
            line(address);
            line("m_uiRefCount = 0");
            line("--- NiObjectNET ---");
            line("m_kName = NULL");
            line("--- NiAVObject ---");
            line(flags & 1 ? "m_bAppCulled = true" : "m_bAppCulled = false");
            if (flags & 0x800)
                line("AlwaysDraw = true");
            line("m_localTranslate = (-5,0,0)");
            line("m_localRotate = ((1,0,0),(0,1,0),(0,0,1))");
            line("m_fLocalScale = 1");
            line("m_worldTranslate = (10,20,30)");
            line("m_worldRotate = ((0,-1,0),(1,0,0),(0,0,1))");
            line("m_worldScale = 2");
            line(expectedWorld);
            line(flags & 2 ? "SelUpdate = true" : "SelUpdate = false");
            line(flags & 4 ? "SelUpdateTransforms = true" : "SelUpdateTransforms = false");
            line(flags & 16 ? "SelUpdateRigid = true" : "SelUpdateRigid = false");
            line(flags & 8 ? "SelUpdatePropControllers = true" : "SelUpdatePropControllers = false");
            if (flags & 0x400)
                line("No Decals = true");
            if (flags & 0x2000)
                line("Fixed Bound = true");
            line("--- NiNode ---");
            line(visual ? "m_bVisual = true" : "m_bVisual = false");
            line("--- BSOrderedNode ---");
            line(fixed ? "bHasStaticBound = true" : "bHasStaticBound = false");
            line("Alpha Sort Bound = (4, 24, 38) , 10");
            assert(index == expectedCount);
        }
    };

    // Viewing must not attach a missing bound. A zero radius also means
    // nonvisual, even though the separate alpha-sort sphere has a radius.
    assert(!node.m_kWorldBound);
    check(0x0e, "WorldBound = (0, 0, 0) , 0", false);
    void* storage = FnvMemory::Allocate(sizeof(NiBound));
    assert(storage);
    auto* world = ::new (storage) NiBound;
    world->m_kCenter.x = 6;
    world->m_kCenter.y = -7;
    world->m_kCenter.z = 8;
    world->m_fRadius = 0;
    node.SetObjectBound(world);
    check(0x80000 | 0x800 | 0x13, "WorldBound = (6, -7, 8) , 0", false);
    world->m_fRadius = 9;
    check(0x80000 | 0x400 | 0x04, "WorldBound = (6, -7, 8) , 9", true);
    world->m_fRadius = -2;
    check(0x80000 | 0x2000 | 0x08, "WorldBound = (6, -7, 8) , -2", true);
    node.SetObjectBound(nullptr);
    assert(!node.m_kWorldBound && !FnvMemory::Size(world));
}
}
