// PC 0x00a62af0 and 0x00a62b60 own three Windows critical sections.
// 0x004a0370 and 0x004a03c0 take and release the first one. The extra
// LockCount/notification path in those functions compiles away on PC:
// the count always returns zero (0x00acbb70), and 0x00483710 is empty.
#include "NiRTTI.h"

const NiRTTI NiRenderer::ms_RTTI("NiRenderer", &NiObject::ms_RTTI);
const NiRTTI* NiRenderer::GetRTTI() const { return &ms_RTTI; } // PC 0x00a62b50

static_assert(sizeof(CRITICAL_SECTION) <= sizeof(NiRenderer::m_kRendererLock), "renderer lock storage");
static_assert(alignof(CRITICAL_SECTION) <= alignof(NiRenderer), "renderer lock alignment");

NiRenderer::NiRenderer()
    : m_spAccum(nullptr), m_pkCurrProp(nullptr), m_pkCurrEffects(nullptr), m_spErrorShader(nullptr),
      m_eFrameState(0), m_uiFrameID(0), m_bRenderTargetGroupActive(false), m_bBatchRendering(false)
{
    ::InitializeCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_kRendererLock));
    ::InitializeCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_kPrecacheCriticalSection));
    ::InitializeCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_kSourceDataCriticalSection));
#if defined(_M_IX86)
    // A62B42: the shader interfaces borrow this pointer during construction.
    // The game's counted renderer (011C73B4) is not published here.
    ms_pRenderer = this;
#endif
}

NiRenderer::~NiRenderer()
{
    if (ms_pRenderer == this)
        ms_pRenderer = nullptr;
    ::DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_kSourceDataCriticalSection));
    ::DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_kPrecacheCriticalSection));
    ::DeleteCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_kRendererLock));
    if (m_spErrorShader)
        m_spErrorShader->NiRefObject::DecRefCount();
    if (m_spAccum)
        m_spAccum->NiRefObject::DecRefCount();
}

void NiRenderer::NiXenonRenderer_LockRenderer()
{
    ::EnterCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_kRendererLock));
}

void NiRenderer::NiXenonRenderer_UnlockRenderer()
{
    ::LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_kRendererLock));
}

void NiRenderer::StartScene() { NiXenonRenderer_LockRenderer(); }
void NiRenderer::FinishScene() { NiXenonRenderer_UnlockRenderer(); }

// Both the base and the PC DX9 vftable bind slot 35 to 0x00a29680.
void NiRenderer::Unk_23() {}
