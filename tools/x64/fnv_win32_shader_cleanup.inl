#include "NiD3DShaderFactory.h"
#include "fnv_win32_registered_shaders.h"
#include "BSRenderStateGroup.h"

// E806C0, before destruction of the three smart pointer members. Both
// the implementation key and the best key can refer to a newer shader.
static void ReleaseShaderBindings(NiD3DShader& shader)
{
    const char* name = shader.m_kName.m_kHandle;
    if (name != NiGlobalStringTable::ms_pcEmptyString &&
        reinterpret_cast<const unsigned*>(name)[-1] != 0)
    {
        auto* factory = static_cast<NiD3DShaderFactory*>(NiD3DShaderFactory_GetD3DShaderFactory());
        if (factory->FindShader(name, shader.m_uiImplementation) == &shader)
            factory->RemoveShader(shader.m_kName.m_kHandle, shader.m_uiImplementation);
        if (shader.m_bIsBestImplementation &&
            factory->FindShader(shader.m_kName.m_kHandle, ~0u) == &shader)
            factory->RemoveShader(shader.m_kName.m_kHandle, ~0u);
    }
    if (shader.m_pkD3DRenderer)
        FnvRendererShaders::Detach(shader.m_pkD3DRenderer, &shader);
    shader.m_bInitialized = false;
    D3DRenderStateGroup::ReleaseRenderStateGroup(shader.m_pkRenderStateGroup);
    shader.m_uiCurrentPass = 0;
    DAT_0126f74c = nullptr;
}
