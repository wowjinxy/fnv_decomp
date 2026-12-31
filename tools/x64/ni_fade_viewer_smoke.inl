// Exercise the PC 0x00b4ed70 virtual slot through a real scene node. The
// production body is shared with the shader unit by archive_nif_test_stream.
#include "BSFadeNode.h"
#include "BSXFlags.h"
#include "NiViewerStrings.h"
#include <cfloat>
#include <initializer_list>

namespace {
void checkFadeViewer()
{
    static_assert(offsetof(BSFadeNode, fNearDistSqr) == 0xac &&
                  offsetof(BSFadeNode, fFarDistSqr) == 0xb0 &&
                  offsetof(BSFadeNode, fLastFade) == 0xb4 &&
                  offsetof(BSFadeNode, fCurrentFade) == 0xb8 &&
                  offsetof(BSFadeNode, fTimeSinceUpdate) == 0xc0 &&
                  offsetof(BSFadeNode, eMultType) == 0xc4 &&
                  offsetof(BSFadeNode, iFrameCounter) == 0xc8);
    const auto live = NiRefObject::ms_lObjectCount;
    {
        BSFadeNode fade;
        // The Win32 constructor does not write this field. Set the viewer input explicitly.
        fade.iFrameCounter = 0;
        NiObject& object = fade;
        auto check = [&](std::initializer_list<const char*> expected, BSXFlags* bsx) {
            NiViewerStringsArray base(0, 2), lines(0, 2), extra(0, 2);
            fade.NiNode::GetViewerStrings(&base);
            if (bsx)
                bsx->GetViewerStrings(&extra);
            object.GetViewerStrings(&lines);
            assert(base.m_usSize >= 2 && extra.m_usSize == (bsx ? 3 : 0));
            assert(!std::strcmp(base.m_pBase[base.m_usSize - 2], "--- NiNode ---"));
            assert(lines.m_usSize == base.m_usSize + expected.size() + extra.m_usSize);
            assert(lines.m_usESize == lines.m_usSize);
            unsigned pos = 0;
            for (unsigned i = 0; i < base.m_usSize; ++i)
                assert(!std::strcmp(lines.m_pBase[pos++], base.m_pBase[i]));
            for (const char* value : expected)
                assert(!std::strcmp(lines.m_pBase[pos++], value));
            for (unsigned i = 0; i < extra.m_usSize; ++i)
                assert(!std::strcmp(lines.m_pBase[pos++], extra.m_pBase[i]));
            for (const auto* output : {&base, &lines, &extra})
                for (unsigned i = 0; i < output->m_usSize; ++i) {
                    auto* text = const_cast<char*>(output->m_pBase[i]);
                    assert(FnvMemory::Size(text) > std::strlen(text));
                    _NiFree_00aa10f0(text);
                    assert(!FnvMemory::Size(text));
                }
        };

        // The separate FadeNode Anim key must not trigger extra-data output.
        auto* animation = new NiExtraData(NiFixedString("FadeNode Anim"));
        assert(fade.AddExtraData(animation));
        assert(fade.fNearDistSqr == FLT_MAX && fade.fFarDistSqr == FLT_MAX);
        check({"--- BSFadeNode ---", "fNearDistSqr = DISABLED", "fFarDistSqr = DISABLED",
               "eMultType = 0", "fLastFade = 0", "fCurrentFade = 0", "fTimeSinceUpdate = 0",
               "iFrameCounter = 0", "bFadedIn = false", "bIgnoreFade = false",
               "bLODFadingOut = false", "bHasMovingSound = false", "bHighDetail = false"}, nullptr);

        auto* bsx = new BSXFlags;
        assert(fade.AddExtraData(bsx));
        fade.fNearDistSqr = 1.5f;
        fade.fFarDistSqr = 124.25f;
        fade.fLastFade = 0.75f;
        fade.fCurrentFade = 0.125f;
        fade.fTimeSinceUpdate = 2.5f;
        fade.eMultType = 3;
        fade.iFrameCounter = -7;
        fade.m_uFlags |= (1u << 14) | (1u << 16) | (1u << 24);
        check({"--- BSFadeNode ---", "fNearDistSqr = 1.50", "fFarDistSqr = 124.25",
               "eMultType = 3", "fLastFade = 0.75", "fCurrentFade = 0.125", "fTimeSinceUpdate = 2.5",
               "iFrameCounter = -7", "bFadedIn = true", "bIgnoreFade = false",
               "bLODFadingOut = true", "bHasMovingSound = false", "bHighDetail = true"}, bsx);
        fade.fFarDistSqr = FLT_MAX;
        fade.m_uFlags = (1u << 15) | (1u << 17);
        check({"--- BSFadeNode ---", "fNearDistSqr = 1.50", "fFarDistSqr = DISABLED",
               "eMultType = 3", "fLastFade = 0.75", "fCurrentFade = 0.125", "fTimeSinceUpdate = 2.5",
               "iFrameCounter = -7", "bFadedIn = false", "bIgnoreFade = true",
               "bLODFadingOut = false", "bHasMovingSound = true", "bHighDetail = false"}, bsx);
        assert(bsx->m_uiRefCount == 1 && animation->m_uiRefCount == 1);
    }
    assert(NiRefObject::ms_lObjectCount == live);
}
}
