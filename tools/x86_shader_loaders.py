"""Win32 NiStream shader keys shared with the original type initializers."""
from x86_doors import edit

MANAGER = 'src/bsshader/bsshadermanager.cpp'

# 00B4F1A0: named registrations in PC order, excluding the two existing
# literals (NoFaderShaderProperty and BSFadeNode). Each key was verified
# against the string pointer in the corresponding NiRTTI initializer.
SHADER_KEYS = (
    ('01200464', 'BSShaderProperty'),
    ('011fa560', 'BSShaderLightingProperty'),
    ('011fa010', 'BSShaderPPLightingProperty'),
    ('012007b0', 'Lighting30ShaderProperty'),
    ('01201fb8', 'HairShaderProperty'),
    ('011fa018', 'WaterShaderProperty'),
    ('011fa05c', 'BSShaderNoLightingProperty'),
    ('01201fb0', 'VolumetricFogShaderProperty'),
    ('012005b8', 'SkyShaderProperty'),
    ('011f9f00', 'TallGrassShaderProperty'),
    ('01204378', 'BSTextureData'),
    ('0120044c', 'BSShaderTextureSet'),
    ('01201fa8', 'BSRefractionStrengthController'),
    ('01201f9c', 'BSRefractionFirePeriodController'),
    ('012007d8', 'TileShaderProperty'),
    ('01201f90', 'BSMaterialEmittanceMultController'),
    ('01201f84', 'BSOrderedNode'),
    ('012007c8', 'BSDistantTreeShaderProperty'),
)


def shader_loaders(text, path):
    if path != MANAGER:
        return text
    for key, name in SHADER_KEYS:
        # Four descriptors already have native owners. The other fourteen
        # still use these external arrays; keep a single address for each.
        symbol = f'g_{key}_arg0'
        if text.count(f'NiStream::RegisterObjectLoader({symbol}, ') != 1:
            raise ValueError('Missing or repeated shader key ' + symbol)
        text = edit(text, f'extern const char {symbol}[];',
                    f'extern const char {symbol}[] = "{name}";')
    return text
