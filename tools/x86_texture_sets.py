"""Native Win32 texture sets. Never mix the form's TESTexture order with the NIF order."""
from x86_doors import block, edit

NI = 'src/gamebryo2.2/corelibs/nimain/'
SHADER = 'src/bsshader/bsshadertextureset.cpp'
BGS = 'src/fallout_shared/bgstextureset.cpp'
TILE = 'src/bsshader/tileshaderproperty.cpp'


def texture_sets(text, path):
    if path == TILE:
        # BB7DDF inline release via 011F6238/AA4060 is the same manager
        # as Set(nullptr, 0) at 403882. Keep the inline destructor available
        # in BSShader without creating another view of the manager.
        return block(text, 'class TexturePool_bb7d\n', '// Releases the tile texture',
                     'template <> inline BSStringT<char>::~BSStringT() { Set(nullptr, 0); }\n\n')
    return text
