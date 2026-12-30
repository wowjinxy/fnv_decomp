"""PC application-pixel textures: A5FF10 and FaceGen's two startup uses."""
from x86_doors import block, edit

FACE = 'src/fallout_shared/facegen/bsfacegenmanager.cpp'
START = 'src/staging/blk_004c0000_od.cpp'


def face_texture(s, path):
    if path == 'include/NiSourceTexture.h':
        sig = '    static NiSourceTexture* Create(NiPixelData*, const NiFixedString&, const TextureFormatPreferences&);'
        return edit(s, sig, sig.replace('const NiFixedString&', 'const char*') + '\n' + sig)
    if path == START:
        # PC .data contains 01 at 011A9594 before the first setter call.
        return edit(s, 'bool DAT_011a9594 = false;', 'bool DAT_011a9594 = true;')
    if path == FACE:
        s = block(s, 'struct TextureFormatPreferences\n', 'bool __cdecl fanReadCtlFile(', '')
        s = block(s, 'NiTexture* __cdecl NiSourceTexture_Create(', 'int Warning(', '')
        s = edit(s, 'extern TextureFormatPreferences DAT_011a9598;', '')
        s = edit(s, '// Constructs the manager: loads the CTL file,',
                 'extern NiTexture::TextureFormatPreferences DAT_011a9598;\n\n// Constructs the manager: loads the CTL file,')
        for part in ('Base', 'Detail'):
            args = f'p{part.lower()}pixeldata, NiFixedString("Default{part}ModFaceGenTexture"), DAT_011a9598'
            s = edit(s, f'NiSourceTexture_Create({args})',
                     f'NiSourceTexture::Create(p{part.lower()}pixeldata, '
                     f'static_cast<const char*>(NiFixedString("Default{part}ModFaceGenTexture")), ::DAT_011a9598)')
    return s
