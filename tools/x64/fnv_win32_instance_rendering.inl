// Same state as NiD3DPass_SetMaxTextureBlendStages (00E7F830).
unsigned int BSStageState::maxBlendStages = 2;

// @fnv 0x00bd9120
BSInstanceRendering::BSInstanceRendering()
    : stages(FnvInstance::AllocateArray<unsigned>(BSStageState::maxBlendStages))
{}

// @fnv 0x00bd9150
BSInstanceRendering::~BSInstanceRendering()
{
    g_memoryManager.Deallocate(stages);
}
