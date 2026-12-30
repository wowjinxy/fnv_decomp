"""Bind the Win32 TES texture loader to the palette and archive providers."""
from x86_doors import block, edit
from x86_world_noise import TES

ARCHIVE = 'src/bssystem/archive.cpp'
SHADER = 'src/bsshader/bsshadermanager.cpp'
PALETTE = 'src/gamebryo2.2/corelibs/nimain/bstexturepalette_decls.h'
API = '#include "fnv_win32_texture_image.h"\n'
PREFS = '''// 011A9598: three 32-bit preferences. The existing Create overload takes a mutable reference.
using ImagePrefs = NiTexture::TextureFormatPreferences;
static_assert(sizeof(ImagePrefs) == 12 && ImagePrefs::PIX_DEFAULT == 6 &&
              ImagePrefs::ALPHA_DEFAULT == 3 && ImagePrefs::MIP_DEFAULT == 2);
NiTexture::TextureFormatPreferences DAT_011a9598 = {
    ImagePrefs::PIX_DEFAULT, ImagePrefs::ALPHA_DEFAULT, ImagePrefs::MIP_DEFAULT};
'''
SIGNATURE = 'template <>\nvoid TES::CreateTextureImage<NiPointer<NiSourceTexture>>('


def texture_image(s, path):
    if path == ARCHIVE:
        # AF4170 strips these exact case-insensitive prefixes (010A4334, 010A433C).
        s = edit(s, 'extern "C" const char kDataPrefix[];', r'extern "C" const char kDataPrefix[] = "data\\";')
        return edit(s, 'extern "C" const char kTexturePrefix[];', r'extern "C" const char kTexturePrefix[] = "textures\\";')
    if path == SHADER:
        s = block(s, 'class TextureFileEntrySetter\n', 'extern "C" bool fnv_NiStreamGetTexture(', API)
        return edit(s, 'extern NiTexture::TextureFormatPreferences DAT_011a9598;', PREFS)
    if path == PALETTE:
        return block(s, 'class TextureFileEntrySetter\n', 'bool __cdecl CleanPath(', API)
    if path == 'include/TES.h':
        return s + '\n' + SIGNATURE + 'const char*, NiPointer<NiSourceTexture>&, bool, bool);\n'
    if path != TES:
        return s
    s = block(s, '// TES.h lacks the typed texture overload;', 'struct WaterTextureLoader\n', '')
    s = edit(s, '((TESTextureImageAccess*)g_TES)->CreateTextureImage(', '::g_TES->CreateTextureImage(')
    s = block(s, 'struct NiTextureFormatPrefs\n', '// @fnv 0x004568c0', API + '''
#include "NiSourceTexture.h"
#include "../bssystem/filefinder_filefinder_decls.h"
#include "FnvWarning.h"
extern NiTexture::TextureFormatPreferences DAT_011a9598;

''')
    s = edit(s, 'void TESTextureImageAccess::CreateTextureImage(', SIGNATURE)
    s = edit(s, '    StreamGetTexture(apfilename, &aspSourceTexture);', '''    // A61920 increments on a hit. Transfer that reference without retaining again.
    NiTexture* cached = nullptr;
    FindTextureByPath(apfilename, &cached);
    aspSourceTexture.m_pObject = static_cast<NiSourceTexture*>(cached);''')
    s = edit(s, '!FindFileLocation(apfilename, 0, uiFlags, uiMask)', '!FileFinder::Exist(apfilename, nullptr, uiFlags, uiMask)')
    s = edit(s, 'SourceTextureStub::Create(FixedStr(apfilename), g_kTexturePrefs, true, false)',
             'NiSourceTexture::Create(NiFixedString(apfilename), DAT_011a9598, true, false)')
    s = edit(s, 'TextureLoaded(aspSourceTexture, 0);', 'TextureFileEntrySetter::SetTexture(aspSourceTexture, nullptr);')
    return edit(s, 'ModelWarning("MODELS: TES::CreateTextureImage', '::Warning("MODELS: TES::CreateTextureImage')
