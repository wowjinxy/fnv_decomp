#ifndef FNV_TEST_ERROR_SHADER
static NiD3DPass* output;
static const BeamStage* lastStage;
static unsigned observations;

static void ObserveErrorPass(const NiD3DPass& pass)
{
    ++observations;
    assert(&pass == output && DAT_0126f74c == output);
    assert(!pass.m_uiRefCount && pass.m_bRendererOwned && pass.m_pkRenderStateGroup->pooled);
    assert(pass.m_uiCurrentStage == 1 && pass.m_uiStageCount == 1 && !pass.m_uiTexturesPerPass);
    assert(pass.m_kStages.m_usSize == 1 && pass.m_kStages.m_usESize == 1);
    const auto* stage = pass.m_kStages.m_pBase[0].m_pObject;
    assert(stage && stage->m_bPooled && stage->m_uiRefCount == 1);
    assert(!stage->m_uiStage && !stage->m_pkTexture && !stage->m_byte5e);
    lastStage = stage;
    const auto& state = *stage->m_pTextureState;
    assert(state.pooled && !state.saved.count && !state.savedSamplers.count && !state.flaggedCount);
    assert(state.current.count == 5 && state.currentSamplers.count == 5);
    assert(BSStageState::stageIndex[11] == 0xffff);
    const int values[] = {2, 3, -1, 2, 3, -1, -1, 0};
    for (unsigned i = 0; i < 8; ++i)
    {
        assert(state.current.enabled[i] == (values[i] >= 0) && !state.saved.enabled[i]);
        if (values[i] >= 0)
            assert(state.current.values[i] == static_cast<unsigned>(values[i]));
    }
    const unsigned samplers[] = {3, 3, 2, 2, 0};
    for (unsigned i = 0; i < 5; ++i)
    {
        assert(state.currentSamplers.enabled[i] && !state.savedSamplers.enabled[i] && !state.flagged[i]);
        assert(state.currentSamplers.values[i] == samplers[i]);
    }
}

#endif

void StartPools()
{
    assert(FnvMemory::Initialize());
    NiD3DRenderStateGroup_InitializePools();
    NiD3DTextureStageGroup_InitializePools();
    NiD3DShader_InitializePools();
    NiD3DPass_SetMaxTextureBlendStages(2);
    NiD3DPass_SetMaxSimultaneousTextures(2);
    NiD3DPass_SetMaxSamplers(16);
    BSStageState::InitializeTables();
}

void StopPools()
{
    NiD3DShader_ShutdownPools();
    assert(!DAT_0126f72c && !DAT_0126f6cc && DAT_0126f9a0->available == 8);
    NiD3DRenderStateGroup_ShutdownPools();
    NiD3DTextureStageGroup_ShutdownPools();
    assert(!DAT_0126f718 && !DAT_0126f71c && !DAT_0126f9a0);
}

#ifndef FNV_TEST_ERROR_SHADER
int main()
{
    StartPools();
    for (unsigned round = 1; round <= 12; ++round)
    {
        output = DAT_0126f74c = nullptr;
        assert(InitErrorShaderPass(output));
        assert(observations == round && output && output == DAT_0126f74c);
        assert(!output->m_uiRefCount && !output->m_pkRenderStateGroup);
        assert(!output->m_kStages.m_usSize && !output->m_kStages.m_usESize);
        assert(!lastStage->m_uiRefCount && !lastStage->m_pTextureState->current.count);
        assert(!lastStage->m_pTextureState->currentSamplers.count);
        assert(DAT_0126f72c->available == 8 && DAT_0126f718->available == 8);
        assert(DAT_0126f6cc->available == 8 && DAT_0126f9a0->available == 0);
    }
    output = DAT_0126f74c = nullptr;
    StopPools();
}
#endif
