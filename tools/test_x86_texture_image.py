"""Run TES image selection against Win32 palette, refcounts and path comparison."""
from test_x86_actor_stop import method, source
from test_x86_atomic_exchange import lock_support
from test_x86_pair_map import check
from test_x86_texture_purge import STAGING
from x86_atomic_exchange import OWNER, EXTRA
from x86_texture_image import ARCHIVE, PREFS, SHADER, SIGNATURE, TES
from x86_texture_purge import MAPS


def run():
    archive, tes, palette, entries = map(source, (ARCHIVE, TES, MAPS, STAGING))
    assert PREFS in source(SHADER)
    prefs = source('include/NiTexture.h')
    assert 'class TextureFileEntrySetter' not in source(MAPS.replace('.cpp', '_decls.h'))
    check('texture_image', '\n'.join((
        lock_support(source(OWNER), source(EXTRA)),
        source(MAPS.replace('.cpp', '_maps.h')),
        '#include <cstring>\n#include <cctype>\n#include <cstdarg>\n#include "fnv_win32_texture_image.h"',
        '#define FNV64_NIPOINTER_INLINE_BODIES\n#include "NiPointer.h"',
        'class NiTexture {\npublic:',
        prefs[prefs.index('    struct TextureFormatPreferences'):prefs.index('    class RendererData;')],
        SUPPORT, PREFS,
        archive[archive.index('extern "C" const char kDataPrefix'):archive.index('// @fnv 0x00af4170')],
        method(archive, 'unsigned int __cdecl GetPathHash('),
        next(l for l in entries.splitlines() if l.startswith('TextureCacheMap::TextureCacheMap()')),
        *(method(entries, sig) for sig in (
            'unsigned int BSTexturePalette_GetContainerNumber(', 'bool __cdecl BSTexturePalette_ArePathsEqual(',
            'unsigned int GetTextureSizeLevel(', 'bool TextureCacheMap::BSTexMap_GetAt(',
            'void BSFileEntryMap::SetAt(', 'void BSFileEntryMap::BSEntryMap_RemoveAll(',
            'void TextureCacheMap::BSTexMap_RemoveAll(')),
        *(method(palette, sig) for sig in (
            'BSTexMapItem::BSTexMapItem(', 'BSTexMapItem::~BSTexMapItem()',
            'BSTexMapItem* TextureCacheMap::FindOrInsertTexture(',
            'bool __cdecl FindTextureByPath(', 'void __cdecl TextureFileEntrySetter::SetTexture(')),
        method(tes, SIGNATURE), TEST,
    )), headers=('include/NiPointer.h',))


SUPPORT = r'''
    struct Path { const char* m_kHandle; } path{};
    unsigned m_uiRefCount = 0, deletes = 0;
    const Path& GetPath() const { return path; }
    void DeleteThis() { assert(m_uiRefCount == 0); ++deletes; }
    void IncRefCount() { ++m_uiRefCount; }
    void DecRefCount() { assert(m_uiRefCount); if (!--m_uiRefCount) DeleteThis(); }
    unsigned GetWidth() { return 256; }
    unsigned GetHeight() { return 1024; }
};
RecursiveSpinLock g_spinLock;
TextureCacheMap* BSTexturePalette_pTexMapA;
BSFileEntryMap* DAT_011f4468;
int finds, creates, warns, registers;
bool optionalExists, archiveOnly, fail;
const char* filename;
struct NiFixedString { const char* path; explicit NiFixedString(const char* p) : path(p) {} };
extern NiTexture::TextureFormatPreferences DAT_011a9598;
class NiSourceTexture : public NiTexture {
public:
    static NiSourceTexture* Create(const NiFixedString&, TextureFormatPreferences&, bool, bool);
} created, old;
NiSourceTexture* NiSourceTexture::Create(const NiFixedString& name, TextureFormatPreferences& p, bool direct, bool persistent) {
    assert(&p == &DAT_011a9598 && direct && !persistent && name.path == filename);
    assert(p.m_ePreferredPixelLayout == 6 && p.m_eAlphaFormat == 3 && p.m_eMipFlag == 2);
    ++creates;
    if (fail) return nullptr;
    created.path.m_kHandle = name.path;
    return &created;
}
class BSFileEntry {} file;
BSFileEntry* TextureFileEntrySetter::FindEntryForTexture(const NiTexture* texture) {
    assert(texture == &created && created.m_uiRefCount == 2);
    ++registers;
    return &file;
}
struct FileFinder {
    static int Exist(const char* name, char* path, unsigned flags, unsigned mask) {
        assert(name == filename && !path);
        assert(flags == (archiveOnly ? 6u : 0u) && mask == (archiveOnly ? 2u : 0xffffu));
        ++finds;
        return optionalExists ? 2 : 0;
    }
};
int Warning(const char* format, ...) {
    assert(!strcmp(format, "MODELS: TES::CreateTextureImage unable to create image for \"%s\".\r\n"));
    va_list ap;
    va_start(ap, format);
    assert(va_arg(ap, const char*) == filename);
    va_end(ap);
    ++warns;
    return 0;
}
struct TES {
    template <class P> void CreateTextureImage(const char*, P&, bool, bool);
};
'''

TEST = r'''
int main() {
    assert(GetPathHash("X:\\DaTa\\Textures\\water\\lake.dds", true) == 17);
    assert(GetPathHash("\\data\\textures\\x.dds", false) == 6);
    assert(GetPathHash("texture\\file.dds", true) == 0);
    TextureCacheMap maps[7];
    BSFileEntryMap files;
    BSTexturePalette_pTexMapA = maps;
    DAT_011f4468 = &files;
    TES tes;
    NiPointer<NiSourceTexture> out(&old);
    filename = "X:\\DaTa\\Textures\\water\\lake.dds";
    archiveOnly = true;
    tes.CreateTextureImage(filename, out, true, true);
    assert(finds == 1 && !out.m_pObject && !warns && !creates && old.deletes == 1);
    optionalExists = true;
    tes.CreateTextureImage(filename, out, true, true);
    assert(finds == 2 && creates == 1 && registers == 1 && out.m_pObject == &created);
    assert(created.m_uiRefCount == 2 && maps[4].iCount == 1);
    archiveOnly = false;
    filename = "WATER\\Lake.dds";
    for (int i = 0; i < 3; ++i) {
        tes.CreateTextureImage(filename, out, false, false);
        assert(out.m_pObject == &created && created.m_uiRefCount == 2);
        assert(finds == 2 && creates == 1 && registers == 1);
    }
    filename = "water\\other.dds";
    optionalExists = false;
    fail = true;
    tes.CreateTextureImage(filename, out, false, false);
    assert(!out.m_pObject && finds == 3 && creates == 2 && warns == 1);
    assert(created.m_uiRefCount == 1);
    optionalExists = true;
    tes.CreateTextureImage(filename, out, true, false);
    assert(!out.m_pObject && finds == 4 && creates == 3 && warns == 1 && registers == 1);
    files.BSEntryMap_RemoveAll();
    maps[4].BSTexMap_RemoveAll();
    assert(!created.m_uiRefCount && created.deletes == 1 && old.deletes == 1);
}
'''


if __name__ == '__main__':
    run()
