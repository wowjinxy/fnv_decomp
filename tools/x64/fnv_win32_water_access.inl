#include "fnv_win32_water_shader.h"
#include "fnv_win32_water_effects.h"
#include "NiTexture.h"

// @fnv 0x004e69d0
WaterShader* WaterShader_GetInstance() { return DAT_011ff370; }

// @fnv 0x004e69e0
void WaterShader::SetWaterShaderReflectionTexture(NiTexture* texture) { m_spSecondTexture = texture; }

// @fnv 0x004e6a00
void WaterShader::SetWaterShaderNormalMapTexture(NiTexture* texture) { m_spFirstTexture = texture; }

// @fnv 0x004e6a20
void WaterShader::SetWaterShaderDetailTexture(NiTexture* texture) { WaterShaderTextures = texture; }

// @fnv 0x004e6a40
void WaterShader::SetWaterShaderNoiseMap(NiTexture* texture) { m_spFourthWaterTexture = texture; }

// @fnv 0x004e6a60
FUN_00ba02f0* ImageSpaceEffectWaterDisplacement_GetInstance() { return g_pBA02F0Instance; }

// @fnv 0x004e6a70
FUN_00ba15e0* ImageSpaceEffectWaterFFT_GetInstance() { return DAT_0120006c; }
