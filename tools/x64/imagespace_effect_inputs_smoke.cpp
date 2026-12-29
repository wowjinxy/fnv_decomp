// The real pass graph and image-space arrays. Only the surrounding virtual
// methods, parameter identities and GPU-free texture lifetime are test fixtures.
#if !defined(_M_IX86) || defined(NDEBUG)
#error Win32 with active checks required
#endif
#define NOMINMAX
#define FNV64_NIPOINTER_INLINE_BODIES
#include <intrin.h>
#include <cassert>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "fnv_native_nirefobject.inl"
#include "imagespaceeffect.cpp"

ImageSpaceTexture::~ImageSpaceTexture()
{
    assert(!bIsTextureBorrowed && !pTexture.m_pObject);
}
ImageSpaceEffect::~ImageSpaceEffect() = default;
void ImageSpaceEffect::Setup(ImageSpaceManager*, ImageSpaceEffectParam*) { std::abort(); }
void ImageSpaceEffect::Shutdown() { std::abort(); }
bool ImageSpaceEffect::IsActive() { std::abort(); }
void ImageSpaceEffect::BorrowTextures(ImageSpaceEffectParam*) { std::abort(); }
void ImageSpaceEffect::ReturnTextures() { std::abort(); }
bool ImageSpaceEffect::UpdateParams(ImageSpaceEffectParam*) { std::abort(); }
void ImageSpaceEffect::Render(NiObject*, GraphicsRenderer*, ImageSpaceEffectParam*, bool) { std::abort(); }

#include "motion_blur_smoke.inl"
#include "menu_background_smoke.inl"

// Opaque argument identities passed to the recording callbacks; never dereferenced.
static unsigned ids[6];
static auto* geometry = reinterpret_cast<NiObject*>(&ids[0]);
static auto* renderer = reinterpret_cast<GraphicsRenderer*>(&ids[1]);
static auto* parentParams = reinterpret_cast<ImageSpaceEffectParam*>(&ids[2]);
static ImageSpaceEffectParam* ChildParams(unsigned index)
{
    return reinterpret_cast<ImageSpaceEffectParam*>(&ids[3 + index]);
}

struct Graph : ImageSpaceEffect
{
    unsigned step = 0;
    bool finalPass = false;

    void BorrowTextures(ImageSpaceEffectParam* params) override
    {
        assert(step == 0 && params == parentParams);
        ++step;
    }
    bool UpdateParams(ImageSpaceEffectParam* params) override
    {
        assert(params == parentParams && step % 2 == 1);
        const unsigned index = step / 2;
        assert(index < pEffectList.GetSize());
        auto& slots = pEffectList.GetAt(index)->pTextures;
        auto* output = pTextures.GetAt(pEffectOutput.GetAt(index));
        assert(slots.GetAt(0) == output && (!output || output->iFilterMode == 0));
        for (unsigned i = 1; i < slots.GetAllocatedSize(); ++i)
        {
            const auto& input = pEffectInputs.GetAt(index)[i - 1];
            if (input.iTexIndex < 0)
                continue;
            auto* texture = pTextures.GetAt(input.iTexIndex);
            assert(slots.GetAt(i) == texture);
            if (texture && texture != output)
                assert(texture->iFilterMode == input.iFilterMode);
        }
        ++step;
        return false; // PC calls Render even when this return value is false.
    }
    void ReturnTextures() override
    {
        assert(step == 1 + 2 * pEffectList.GetSize());
        ++step;
    }
};

struct Pass : ImageSpaceEffect
{
    Graph& graph;
    const unsigned index;
    Pass(Graph& owner, unsigned id) : graph(owner), index(id)
    {
        pTextures.SetSize(id + 3);
    }
    void Render(NiObject* object, GraphicsRenderer* device, ImageSpaceEffectParam* params, bool last) override
    {
        assert(graph.step == 2 + 2 * index && last == graph.finalPass);
        assert(object == geometry && device == renderer && params == ChildParams(index));
        ++graph.step;
    }
};

static void CheckBind()
{
    Graph graph{};
    auto& slots = graph.pTextures;
    slots.SetSize(4);
    ImageSpaceTexture a, b;
    a.bForceAniso = true;
    a.iClampMode = NiTexturingProperty::WRAP_S_CLAMP_T;
    graph.SetTexture(2, &a, 3);
    assert(slots.GetSize() == 3 && slots.GetEffectiveSize() == 1 && slots.GetAt(2) == &a);
    assert(a.iFilterMode == 3 && a.bForceAniso && a.iClampMode == NiTexturingProperty::WRAP_S_CLAMP_T);
    graph.SetTexture(2, &b, 2);
    assert(slots.GetEffectiveSize() == 1 && b.iFilterMode == 2 && a.iFilterMode == 3);
    graph.SetTexture(2, nullptr, 5);
    graph.SetTexture(2, nullptr, 5);
    assert(!slots.GetAt(2) && slots.GetSize() == 3 && !slots.GetEffectiveSize());
    graph.ProcessItems(geometry, renderer, parentParams, false);
    assert(graph.step == 2); // Empty graph still brackets the loop.
}

template<size_t Count>
static void CheckBlock(const ImageSpaceEffect::EffectInput* block, const int (&words)[Count])
{
    assert(FnvMemory::Size(block) == sizeof(words));
    assert(!std::memcmp(block, words, sizeof(words)));
}

static void CheckGraph()
{
    Graph graph{};
    ImageSpaceTexture textures[5], sentinel;
    Pass first(graph, 0), second(graph, 1), third(graph, 2);
    graph.pTextures.SetSize(6);
    for (unsigned i = 0; i < 5; ++i)
        graph.SetTexture(i, &textures[i], 1);
    graph.SetTexture(5, nullptr, 5);
    graph.SetTextureArraySize(3);
    assert(graph.pTextures.GetAllocatedSize() == 6 && graph.pTextures.GetEffectiveSize() == 5);
    assert(graph.pEffectList.GetAllocatedSize() == 3 && graph.pEffectParamList.GetAllocatedSize() == 3);
    assert(graph.pEffectInputs.GetAllocatedSize() == 3 && graph.pEffectOutput.GetAllocatedSize() == 3);
    graph.SetEffectAt(0, &first, ChildParams(0), 0);
    graph.SetEffectAt(1, &second, ChildParams(1), 4);
    graph.SetEffectAt(2, &third, ChildParams(2), 3);
    assert(graph.pEffectList.GetSize() == 3 && graph.pEffectList.GetEffectiveSize() == 3);
    assert(graph.pEffectParamList.GetEffectiveSize() == 3 && graph.pEffectOutput.GetEffectiveSize() == 2);

    graph.SetArrayEntry(0, 1, 2, 3, 6);
    graph.SetThreeInputs(1, 2, -1, 5, 6, 4, 3);
    graph.SetEntryRanges(2, 0, 1, 2, 3, 2, 4, 6, 1);
    assert(graph.pEffectInputs.GetSize() == 3 && graph.pEffectInputs.GetEffectiveSize() == 3);
    CheckBlock(graph.pEffectInputs.GetAt(0), {1, 3, 2, 6});
    CheckBlock(graph.pEffectInputs.GetAt(1), {2, 6, -1, 4, 5, 3});
    CheckBlock(graph.pEffectInputs.GetAt(2), {0, 2, 1, 4, 2, 6, 3, 1});

    second.SetTexture(2, &sentinel, 7);
    second.SetTexture(3, &sentinel, 7);
    for (unsigned run = 0; run < 2; ++run)
    {
        graph.step = 0;
        graph.finalPass = run != 0;
        graph.ProcessItems(geometry, renderer, parentParams, graph.finalPass);
        assert(graph.step == 8);
        assert(first.pTextures.GetSize() == 3 && first.pTextures.GetEffectiveSize() == 3);
        assert(second.pTextures.GetSize() == 4 && second.pTextures.GetEffectiveSize() == 3);
        assert(second.pTextures.GetAt(2) == &sentinel && sentinel.iFilterMode == 7); // Negative: skip.
        assert(!second.pTextures.GetAt(3)); // Nonnegative index, null texture: clear.
        assert(third.pTextures.GetSize() == 5 && third.pTextures.GetEffectiveSize() == 5);
        for (unsigned i = 0; i < 4; ++i)
            assert(third.pTextures.GetAt(i + 1) == &textures[i]);
        assert(textures[0].iFilterMode == 2 && textures[1].iFilterMode == 4 && textures[2].iFilterMode == 6);
        assert(textures[3].iFilterMode == 0); // Output wins even when aliased to input 4.
    }
    graph.SetTexture(3, nullptr, 0);
    graph.SetEffectParams(2);
    assert(!third.pTextures.GetAt(0) && !third.pTextures.GetAt(4) && third.pTextures.GetEffectiveSize() == 3);

    // Release just the raw pair blocks owned by this graph. The array and
    // texture lifetimes remain independent of the production renderer.
    for (unsigned i = 0; i < graph.pEffectInputs.GetSize(); ++i)
    {
        auto* block = graph.pEffectInputs.GetAt(i);
        g_memoryManager.Deallocate(block);
        assert(!FnvMemory::Size(block));
        graph.pEffectInputs.SetAt(i, nullptr);
    }
    assert(!graph.pEffectInputs.GetEffectiveSize());
}

int main()
{
    assert(FnvMemory::Initialize());
    CheckBind();
    CheckGraph();
    CheckMotionBlur();
    CheckMenuBackground();
    std::puts("Win32: menu target release, effect slot, conditional blend and active flag passed");
    std::puts("Win32: motion blur effect selection, dirty flag and neighboring fields passed");
    std::puts("Win32: typed texture bindings, 2/3/4 input blocks, child filters, counts and pass order passed");
}
