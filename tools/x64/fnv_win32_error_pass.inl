#include "NiD3DPass.h"
#include "BSShaderStage.h"

extern NiD3DPass* DAT_0126f74c;

// E90850: both the shader's +3C slot and the current pass are raw aliases.
// Only the two local handles and the installed stage slot hold references.
static bool InitErrorShaderPass(NiD3DPass*& output)
{
    NiD3DPass* pass = nullptr;
    NiD3DPass::CreateD3DPass(pass);
    output = pass;

    StageReturn* stage = nullptr;
    AssignStageFromPool(stage);
    stage->m_uiStage = 0;
    stage->m_pkTexture = nullptr;
    stage->m_pTextureState->SetStageValue(1, 2, false);
    stage->m_pTextureState->SetStageValue(2, 3, false);
    stage->m_pTextureState->SetStageValue(4, 2, false);
    stage->m_pTextureState->SetStageValue(5, 3, false);
    // The PC still calls the setter for key 11, absent from its compact table.
    stage->m_pTextureState->SetStageValue(11, 0, false);
    stage->m_pTextureState->NiD3DTextureStageGroup_SetSamplerState(1, 3, 0, false);
    stage->m_pTextureState->NiD3DTextureStageGroup_SetSamplerState(2, 3, 0, false);
    stage->m_pTextureState->NiD3DTextureStageGroup_SetSamplerState(5, 2, 0, false);
    stage->m_pTextureState->NiD3DTextureStageGroup_SetSamplerState(6, 2, 0, false);
    stage->m_pTextureState->NiD3DTextureStageGroup_SetSamplerState(7, 0, 0, false);
    stage->m_byte5e = 0;
    stage->m_pTextureState->SetStageValue(24, 0, false);
    pass->SetStage(pass->m_uiCurrentStage, stage);
    DAT_0126f74c = pass;

    // E90938..E90960: return the stage first, then the pass. The PC ignores
    // the SetStage result and does not retain the published pointers.
    if (stage)
        stage->DecRefCount();
    if (pass && --pass->m_uiRefCount == 0)
        pass->DestroyPass();
    return true;
}
