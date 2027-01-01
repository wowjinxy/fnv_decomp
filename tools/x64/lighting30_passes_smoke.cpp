// Run 00c072c0 and its stage path against recording pass and shader resources.
#if !defined(_M_IX86) || defined(NDEBUG)
#error Win32 with active checks required
#endif
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define FNV64_NIPOINTER_INLINE_BODIES
#include "fnv_x64.h"
#include <windows.h>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "fnv_native_allocator.h"
#include "BSShaderStagePool.h"
#include "lighting30shader_arrays.h"
#include "lighting30shader_masks.h"
#include "lighting30stage.h"

using Lighting30::PassCount;
static_assert(PassCount == 112);
StagePool* DAT_0126f6cc;
StageStatePool* DAT_0126f9a0;
char* DAT_0109b220;
bool DAT_0126f0d1, DAT_0126f0d2;
unsigned DAT_0126f0e4, DAT_011f91b0;
unsigned DAT_011bf560 = 8;
float DAT_01200458 = -0.0625f;
void FnvReleaseShaderConstantHandle(const char*) { std::abort(); }

namespace BSStageState {
Filter filters[8];
Address addresses[4];
unsigned maxBlendStages = 8;
void SetGroupStage(unsigned, unsigned, unsigned) { std::abort(); }
void SetGroupSampler(unsigned, unsigned, unsigned) { std::abort(); }
}

static unsigned visits, order[PassCount], destroyed, stateCalls, blends, finishCalls, stageWrites;
static bool recording;
static void RecordBinding(bool vertex);

struct Shader
{
    unsigned refs = 0, id = 0;
    void DecRefCount() { assert(refs); --refs; }
};
class NiD3DVertexShader : public Shader
{
public:
    void IncRefCount() { ++refs; if (recording) RecordBinding(true); }
};
class NiD3DPixelShader : public Shader
{
public:
    void IncRefCount() { ++refs; if (recording) RecordBinding(false); }
};

struct VertexDecl : Shader
{
    static void (*onBind)();
    unsigned bindings = 0;
    void IncRefCount()
    {
        ++refs;
        ++bindings;
        if (onBind)
            onBind();
    }
};
void (*VertexDecl::onBind)() = nullptr;

class NiD3DPass : public StageSet
{
public:
    explicit NiD3DPass(unsigned n) : StageSet{}, id(n) { StageSet::m_kStages.m_usMaxSize = 7; }
    unsigned id, m_uiRefCount = 0;
    unsigned char cEnabledStages = 0xff;
    // StageArray::Set below supplies a fixed recording array instead of the dynamic game array.
    struct { NiPointer<StageReturn> m_pBase[7]; } m_kStages;
    NiPointer<NiD3DVertexShader> m_spVertexShader;
    NiPointer<NiD3DPixelShader> m_spPixelShader;
    void IncRefCount();
    void DecRefCount();
    void DestroyPass() { ++destroyed; delete this; }
    void SetRenderState(unsigned key, unsigned value, bool save);
    void SetAlphaBlendMode(unsigned src, unsigned dst, bool alpha);
};
struct Lighting30Shader
{
    NiPointer<VertexDecl> m_spShaderDecl;
    NiPointer<VertexDecl> m_pVertexDeclaration1, m_pVertexDeclaration2;
    NiPointer<VertexDecl> m_pVertexDeclaration3, m_pVertexDeclaration4;
    NiPointer<VertexDecl> m_pVertexDeclaration5, m_pVertexDeclaration6;
    NiPointer<VertexDecl> m_pVertexDeclaration7, m_pVertexDeclaration8;
    NiD3DPass* SelectPass(unsigned pass);
    void PresetStages();
    void BuildPerPassConstantMaps();
};

#include "lighting30_passes.inl"

void StageArray::NiD3DPass_SetAtGrow(unsigned) throw() { std::abort(); }

void StageArray::Set(unsigned index, const StagePtr& item) throw()
{
    for (const auto& pass : Lighting30::passes)
        if (this == &pass->StageSet::m_kStages)
        {
            assert(index < 7 && item.m_p && !pass->m_kStages.m_pBase[index].m_pObject);
            ++stageWrites;
            pass->m_kStages.m_pBase[index] = item.m_p;
            return;
        }
    std::abort();
}

// The calls at 00c072c0 set one vertex shader then one pixel shader, with exactly
// one extra reference from the temporary pass handle. Repeated setup should
// retain the same shader handles and not add references.
static void RecordBinding(bool vertex)
{
    static bool expectVertex = true;
    assert(vertex == expectVertex && visits < PassCount);
    expectVertex = !expectVertex;
    unsigned found = PassCount;
    for (unsigned i = 0; i < PassCount; ++i)
    {
        auto* p = Lighting30::passes[i].m_pObject;
        if (p->m_uiRefCount == 1)
            continue;
        assert(p->m_uiRefCount == 2 && found == PassCount);
        found = i;
    }
    assert(found < PassCount);
    if (vertex)
        order[visits] = found;
    else
    {
        assert(order[visits] == found);
        ++visits;
    }
}

// PC 00c072c0..00c0abd0, FNV-1a over little-endian 32-bit values. Golden
// fingerprints come from the PC table references and call arguments, not
// from the C++ implementation or its generated output. In PC setup order:
// pass/VS/PS from 01200ec0/01200dd8/01200c48, pass/mask at call 00c06e10,
// vertex/pixel flags from 01200a28/01200868. Commands are pass, type
// (0 at 00e7f430, 1 at 00b80040), and three arguments, with bias -1/16.
struct Digest
{
    unsigned long long hash = 0xcbf29ce484222325ull;
    void add(unsigned value)
    {
        for (unsigned i = 0; i < 4; ++i, value >>= 8)
            hash = (hash ^ (value & 255u)) * 0x100000001b3ull;
    }
};
static Digest commands;
void NiD3DPass::SetRenderState(unsigned key, unsigned value, bool save)
{
    assert(m_uiRefCount == 2 && save && !finishCalls);
    ++stateCalls;
    commands.add(id); commands.add(0); commands.add(key); commands.add(value); commands.add(save);
}
void NiD3DPass::SetAlphaBlendMode(unsigned src, unsigned dst, bool alpha)
{
    assert(m_uiRefCount == 2 && !alpha && !finishCalls);
    ++blends;
    commands.add(id); commands.add(1); commands.add(src); commands.add(dst); commands.add(alpha);
}
void Lighting30Shader::BuildPerPassConstantMaps()
{
    assert(finishCalls == 0 && visits == PassCount);
    ++finishCalls;
    assert(stateCalls == 96 && blends == 14);
    assert(commands.hash == 0xbdd3ad4c2737a8a2ull);
    Digest pairs, masks, constants;
    unsigned used = 0;
    bool seen[PassCount]{};
    for (unsigned i : order)
    {
        assert(i < PassCount && !seen[i]);
        seen[i] = true;
        auto* p = Lighting30::passes[i].m_pObject;
        assert(p->m_uiRefCount == (i == 101 ? 2u : 1u));
        assert(p->m_spVertexShader->id < 57 && p->m_spPixelShader->id < 50);
        pairs.add(i); pairs.add(p->m_spVertexShader->id); pairs.add(p->m_spPixelShader->id);
        masks.add(i); masks.add(p->cEnabledStages);
        constants.add(DAT_01200a28[i]); constants.add(DAT_01200868[i]);
        // 0xff means the PC does not call SetStageMask at all. Zero is a
        // real setup request: allocate all seven stages, all disabled.
        unsigned count = p->cEnabledStages == 0xff ? 0u : 7u;
        assert(p->m_uiStageCount == count && p->m_uiCurrentStage == count);
        used += count;
        for (unsigned j = 0; j < count; ++j)
        {
            auto* stage = p->m_kStages.m_pBase[j].m_pObject;
            assert(stage && stage->m_uiStage == j && stage->m_uiRefCount == 1);
            assert(stage->m_bEnableState == bool(p->cEnabledStages & (1u << j)));
            const bool shadow = j == 2 && i >= 76 && i <= 79;
            const bool clamp = shadow || (j == 1 && i >= 69 && i <= 75);
            const bool point = shadow && (DAT_011f91b0 == 1 || DAT_011f91b0 == 2);
            const auto& samplers = stage->m_pTextureState->currentSamplers;
            assert(samplers.count == 5 && stage->unk00 == (point ? 0u : 6u));
            assert(samplers.values[0] == (clamp ? 3u : 1u) && samplers.values[1] == samplers.values[0]);
            assert(samplers.values[2] == (point ? 1u : 3u) && samplers.values[3] == samplers.values[2]);
            assert(samplers.values[4] == (point ? 0u : 2u));
        }
    }
    assert(used == 97 * 7);
    assert(pairs.hash == 0xbdebdb46594f8b02ull);
    assert(masks.hash == 0x76817bfff9f9bb00ull);
    assert(constants.hash == 0x165ede9f3a85b203ull);
}

// Independent PC expectations: 00c0abd0 jump tables 00c0b7a8/00c0b7c0
// and index bytes 00c0b970. Each row gives consecutive codes and pass
// slots; the digits are declaration fields (+7c, +84, +8c, +94).
static void CheckSelection()
{
    using Lighting30::passes;
    struct Run { unsigned code, pass; const char* declarations; };
    static constexpr Run expected[] = {
        {10, 1, "153715"}, {376, 0, "1"},
        {383, 7, "153111515353337"}, {398, 22, "153111515373337"},
        {413, 37, "153111515373337"}, {428, 52, "153111515373337"},
        {443, 67, "1311335711355"}, {456, 80, "13571"},
        {461, 84, "35"}, {463, 85, "5115"},  // 460/461 share 84, 462/463 share 85.
        {467, 89, "13571357"}, {475, 97, "1515115"},
        {730, 104, "15"}, {736, 106, "15"}, {742, 108, "37"}, {748, 110, "37"},
    };
    VertexDecl decl[8];
    {
        Lighting30Shader shader;
        NiPointer<VertexDecl>* members[] = {
            &shader.m_pVertexDeclaration1, &shader.m_pVertexDeclaration2,
            &shader.m_pVertexDeclaration3, &shader.m_pVertexDeclaration4,
            &shader.m_pVertexDeclaration5, &shader.m_pVertexDeclaration6,
            &shader.m_pVertexDeclaration7, &shader.m_pVertexDeclaration8,
        };
        for (unsigned i = 0; i < 8; ++i)
            *members[i] = &decl[i];

        bool supported[750]{}, covered[PassCount]{};
        unsigned codes = 0;
        for (const auto& range : expected)
        {
            for (unsigned j = 0; range.declarations[j]; ++j)
            {
                const unsigned code = range.code + j, slot = range.pass + j;
                assert(!supported[code]);
                supported[code] = covered[slot] = true;
                ++codes;
                auto& selected = decl[range.declarations[j] - '1'];
                shader.m_spShaderDecl = &decl[7];
                const unsigned previous = selected.bindings;
                auto& handle = passes[slot];
                NiD3DPass* pass = handle.m_pObject;
                assert(shader.SelectPass(code) == pass);
                assert(shader.m_spShaderDecl.m_pObject == &selected);
                assert(shader.SelectPass(code) == pass && pass->m_uiRefCount == 1);
                assert(selected.refs == 2 && selected.bindings == previous + 1 && decl[7].refs == 1);

                // Observe whether the pass was read before or after the
                // declaration assignment at 00a5f860. Keep a reference while
                // the recorder removes the slot so the result remains valid.
                const bool late = code == 456 || code == 457 || code == 460 || code == 461 ||
                                  code == 464 || code == 465 || code == 471 || code == 472 ||
                                  code == 477 || code == 479;
                shader.m_spShaderDecl = nullptr;
                NiPointer<NiD3DPass> retained = handle;
                static NiPointer<NiD3DPass>* bindingSlot;
                bindingSlot = &handle;
                VertexDecl::onBind = [] { *bindingSlot = nullptr; };
                auto* result = shader.SelectPass(code);
                VertexDecl::onBind = nullptr;
                assert(!handle.m_pObject && result == (late ? nullptr : pass));
                handle = retained;
            }
        }
        assert(codes == 114);
        for (bool visited : covered)
            assert(visited);

        shader.m_spShaderDecl = &decl[7];
        for (unsigned i = 0; i < 750; ++i)
            if (!supported[i])
                assert(!shader.SelectPass(i) && shader.m_spShaderDecl.m_pObject == &decl[7]);
        assert(!shader.SelectPass(750) && !shader.SelectPass(0x80000000u) && !shader.SelectPass(~0u));
        assert(shader.m_spShaderDecl.m_pObject == &decl[7]);
        // A supported code can have a valid pass but no declaration handle.
        shader.m_pVertexDeclaration1 = nullptr;
        assert(shader.SelectPass(376) == passes[0].m_pObject && !shader.m_spShaderDecl.m_pObject);
    }
    for (auto& d : decl)
        assert(!d.refs);
}

static void Cycle(unsigned mode)
{
    using namespace Lighting30;
    DAT_011f91b0 = mode;
    NiD3DVertexShader vertex[57];
    NiD3DPixelShader pixel[50], other[50];
    for (unsigned i = 0; i < 57; ++i)
    {
        vertex[i].id = i;
        vertexShaders[i] = &vertex[i];
    }
    for (unsigned i = 0; i < 50; ++i)
    {
        pixel[i].id = i;
        other[i].id = 50 + i;
        pixelShaders[i] = &pixel[i];
        alternatePixelShaders[i] = &other[i];
    }
    for (unsigned i = 0; i < PassCount; ++i)
        passes[i] = new NiD3DPass(i);
    destroyed = visits = stageWrites = 0;
    CheckSelection();
    unsigned available = 0;
    for (unsigned run = 0; run < 2; ++run)
    {
        stateCalls = blends = finishCalls = 0;
        commands = {};
        std::memset(DAT_01200868, 0xff, sizeof(DAT_01200868));
        std::memset(DAT_01200a28, 0xff, sizeof(DAT_01200a28));
        recording = true;
        Lighting30Shader{}.PresetStages();
        recording = false;
        assert(finishCalls == 1 && destroyed == 0 && stageWrites == 97 * 7);
        if (!run)
            available = DAT_0126f6cc->available;
        assert(available == DAT_0126f6cc->available);
        unsigned v[57]{}, p[50]{};
        for (const auto& pass : passes)
        {
            assert(pass->m_uiRefCount == 1);
            ++v[pass->m_spVertexShader->id];
            ++p[pass->m_spPixelShader->id];
        }
        for (unsigned i = 0; i < 57; ++i)
            assert(vertex[i].refs == v[i] + 1);
        for (unsigned i = 0; i < 50; ++i)
            assert(pixel[i].refs == p[i] + 1 && other[i].refs == 1);
    }

    if (mode & 1)
        ResetPasses();
    ResetShaders();
    ResetPasses();
    assert(destroyed == PassCount && DAT_0126f6cc->available == available + 97 * 7);
    for (auto& s : vertex)
        assert(!s.refs);
    for (unsigned i = 0; i < 50; ++i)
        assert(!pixel[i].refs && !other[i].refs);
}

int main()
{
    assert(FnvMemory::Initialize());
    BSStageState::InitializeTables();
    BSStageState::InitializeSamplers(0x4000400, 0);
    NiD3DTextureStageGroup_InitializePools();
    CreateStagePool();
    for (unsigned mode = 0; mode < 4; ++mode)
        Cycle(mode);
    unsigned total = 0;
    for (auto* block = DAT_0126f6cc->blocks; block; block = block->next)
        total += block->count;
    assert(total == DAT_0126f6cc->available);
    DestroyStagePool();
    assert(!DAT_0126f6cc && DAT_0126f9a0->available == total);
    NiD3DTextureStageGroup_ShutdownPools();
    assert(!DAT_0126f9a0);
    std::puts("PASS Lighting30 Win32: 114 pass codes, 112 pairs and masks, 679 stages, 110 commands, "
              "4 filter modes, repeated setup and cleanup.");
}
