"""Win32 TES::SetWorldSpace: water owns the noise texture, not Sky."""
from x86_doors import edit, block

HEADER = '#include "fnv_win32_world_noise.h"\n'
TES = 'src/fallout_shared/tes.cpp'
SETTER = 'src/staging/blk_00440000_od.cpp'

WATER = '''
// 0070EC90 is a +64 read on TES here. +68 is the independent sky.
static_assert(offsetof(TES, pWaterSystem) == 0x64);
static_assert(offsetof(TES, pSky) == 0x68);
static_assert(offsetof(TESWorldSpace, WaterNoiseTexture) == 0xe0);
static_assert(offsetof(TESWorldSpace, cFlags) == 0x4c);

TESWaterSystem* TES::GetWaterSystem()
{
    return pWaterSystem;
}

// 004E16D5 constructs this slot. 0052D3B0 forwards to 0066B0D0,
// which compares, releases, stores and retains, in that order.
struct WorldWaterTextures
{
    unsigned char prefix[0x1c];
    NiPointer<NiSourceTexture> noise;

    void SetNoiseTexture(NiSourceTexture* texture) { noise = texture; }
};
static_assert(offsetof(WorldWaterTextures, noise) == 0x1c);
static_assert(sizeof(WorldWaterTextures) == 0x20);
'''


def world_noise(s, path):
    if path == 'src/bsshader/bsshadermanager.cpp':
        return HEADER + s
    if path in (SETTER, 'src/staging/blk_00b60000_o2.cpp', 'src/bsshader/shadowlightshader.cpp'):
        return HEADER + edit(s, 'extern unsigned char DAT_011ad80c;\n', '')
    if path == 'src/staging/blk_00b40000_o2.cpp':
        return HEADER + edit(s, 'extern bool DAT_011ad80c;\n', '')
    if path != TES:
        return s
    s = edit(s, 'extern const char DAT_01017874[];',
             r'extern const char DAT_01017874[] = R"(D:\_Fallout3\Platforms\Common\Code\Fallout Shared\TES.cpp)";')
    s = edit(s, '    bool IsFlag4C20Set();\n', '')
    s = edit(s, '    const char* TESWorldSpace_GetWaterNoiseTextureName() const;\n', '')
    s = edit(s, 'apWorldSpace->TESWorldSpace_GetWaterNoiseTextureName()',
             'reinterpret_cast<const FUN_00454b50_shell*>(apWorldSpace)->TESWorldSpace_GetWaterNoiseTextureName()', 2)
    s = block(s, 'struct CanopySky : Sky\n', '    void CreateTextureImage(',
              WATER + '\nstruct WorldTextureUpdate : TES\n{\n')
    s = edit(s, 'extern WorldTextureUpdate* g_pWS458200TES;\n', '')
    s = edit(s, 'g_pWS458200TES->GetSky()->SetColorData(',
             'reinterpret_cast<WorldWaterTextures*>(::g_TES->GetWaterSystem())->SetNoiseTexture(', 2)
    s = edit(s, 'g_pWS458200TES->CreateTextureImage(', 'static_cast<WorldTextureUpdate*>(::g_TES)->CreateTextureImage(')
    return HEADER + edit(s, 'void __cdecl BSShaderManager_SetUseNoiseMap(bool);\n', '')
