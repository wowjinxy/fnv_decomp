#pragma once

#include "BSShader.h"
#include "NiPointer.h"
class NiTexture;

// B86BD0 constructs this shader, not the draw-world accumulator in Main.
#pragma pack(push, 4)
class WaterShader : public BSShader
{
public:
    NiPointer<NiD3DPass> spRenderPass[74];
    NiPointer<NiD3DVertexShader> m_spVertexShader1, m_spVertexShader2, m_spVertexShader3;
    NiPointer<NiD3DPixelShader> m_aspPixelShaders[38];
    NiPointer<NiTexture> m_spFirstTexture, m_spSecondTexture, m_spThirdTexture, m_spTexture4;
    NiPointer<NiTexture> WaterShaderTextures, m_spFourthWaterTexture;
    WaterShader();
    void InitializeShaderData();
    void CreateConstantMaps();
    void LoadStagesAndPasses();
    virtual ~WaterShader();
    void SetWaterShaderNormalMapTexture(NiTexture*);
    void SetWaterShaderReflectionTexture(NiTexture*);
    void SetWaterShaderDetailTexture(NiTexture*);
    void SetWaterShaderNoiseMap(NiTexture*);
};
#pragma pack(pop)

static_assert(sizeof(WaterShader) == 0x250);
static_assert(offsetof(WaterShader, m_spFirstTexture) == 0x238);
static_assert(offsetof(WaterShader, m_spSecondTexture) == 0x23c);
static_assert(offsetof(WaterShader, m_spThirdTexture) == 0x240);
static_assert(offsetof(WaterShader, m_spTexture4) == 0x244);
static_assert(offsetof(WaterShader, WaterShaderTextures) == 0x248);
static_assert(offsetof(WaterShader, m_spFourthWaterTexture) == 0x24c);
extern WaterShader* DAT_011ff370;
