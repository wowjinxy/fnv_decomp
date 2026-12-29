"""Win32 00A61CD0, with actual cache maps, purge iterator and limit setters."""
from test_x86_actor_stop import method, source
from test_x86_atomic_exchange import lock_support
from test_x86_pair_map import check
from x86_atomic_exchange import OWNER, EXTRA
from x86_texture_purge import BEGIN, END, FRAME, LIMIT, MAPS, TILE, WORLD

STAGING = 'src/staging/blk_00a60000_o2.cpp'


def run():
    palette, entries, limit, frame = map(source, (MAPS, STAGING, LIMIT, FRAME))
    for unit in (frame, source(TILE), source(WORLD)):
        assert unit.count('::BSTexturePalette_PurgeUnusedTextures();') == 1
    save = source(BEGIN)
    start = save.index('    *(int*)(aFreeData + 8) = BSTexturePalette_GetMaxTexturesToPurge();')
    restore = source(END)
    line = '    BSTexturePalette_SetMaxTexturesToPurge(*(int*)(aFreeData + 8));'
    assert restore.count(line) == 1
    definitions = '\n'.join(method(entries, sig) for sig in (
        'void BSFileEntryMap::SetAt(', 'void BSFileEntryMap::BSEntryMap_RemoveAll(',
        'BSTexMapItem* BSFileEntryMap::BSEntryMap_Remove(', 'void TextureCacheMap::BSTexMap_RemoveAll(',
        'void TextureCacheMap::BSTexMap_Remove(', 'bool __cdecl BSTexturePalette_GetFirstPos('))
    check('texture_purge', '\n'.join([
        lock_support(source(OWNER), source(EXTRA)),
        source(MAPS.replace('.cpp', '_maps.h')), SETUP,
        next(l for l in entries.splitlines() if l.startswith('TextureCacheMap::TextureCacheMap()')),
        next(l for l in limit.splitlines() if l.startswith('int DAT_011a95fc = ')),
        method(limit, 'void BSTexturePalette_SetMaxTexturesToPurge('),
        method(limit, 'int __cdecl BSTexturePalette_GetMaxTexturesToPurge('),
        method(frame, 'unsigned char BSTexturePalette_IsPartiallyPurged()'),
        method(palette, 'BSTexMapItem::BSTexMapItem('), method(palette, 'BSTexMapItem::~BSTexMapItem()'),
        palette[palette.index('struct TexMapIter\n'):palette.index('bool TextureCacheMap::First(')],
        definitions, palette[palette.index('bool TextureCacheMap::First('):],
        'void saveLimit(unsigned char* aFreeData) {', save[start:save.index('    Interface_ForceTextureRelease();', start)],
        '}', 'void restoreLimit(unsigned char* aFreeData) {', line, '}', TEST]))


SETUP = r'''
#include "fnv_win32_texture_purge.h"
RecursiveSpinLock g_spinLock;
unsigned char DAT_011f4461;
TextureCacheMap* BSTexturePalette_pTexMapA;
BSFileEntryMap* DAT_011f4468;
struct Path { const char* m_kHandle; };
class NiTexture {
public:
    unsigned m_uiRefCount = 0;
    unsigned releases = 0;
    Path GetPath() { return {"sample"}; }
    void DeleteThis() { assert(!m_uiRefCount); ++releases; }
};
class BSFileEntry {};
unsigned GetPathHash(const char*, bool) { return 0; }
unsigned BSTexturePalette_GetContainerNumber(const char*) { return 17; }
'''

TEST = r'''
int main() {
    assert(BSTexturePalette_GetMaxTexturesToPurge() == 25);
    DAT_011f4461 = 0x81;
    BSTexturePalette_PurgeUnusedTextures();
    assert(BSTexturePalette_IsPartiallyPurged() == 0x81);
    NiTexture a, b, c, live;
    BSFileEntry file;
    TextureCacheMap maps[7];
    BSFileEntryMap entries;
    DAT_011f4468 = &entries;
    BSTexturePalette_pTexMapA = maps;
    BSTexturePalette_PurgeUnusedTextures();
    assert(!BSTexturePalette_IsPartiallyPurged());
    auto add = [&](int priority, NiTexture& t) {
        auto& m = maps[priority];
        auto* item = new BSTexMapItem(&t, m.pElement[17]);
        item->sPriority = priority;
        m.pElement[17] = item;
        ++m.iCount;
        return item;
    };
    add(0,c);
    add(6,b);
    entries.SetAt(&file, add(6,a));
    ++live.m_uiRefCount;
    add(6,live);
    alignas(int) unsigned char data[16]{};
    data[7] = 53;
    data[12] = 83;
    BSTexturePalette_SetMaxTexturesToPurge(-1);
    saveLimit(data);
    assert(BSTexturePalette_GetMaxTexturesToPurge() == 0x7fffffff);
    restoreLimit(data);
    assert(BSTexturePalette_GetMaxTexturesToPurge() == -1 && data[7] == 53 && data[12] == 83);
    DAT_011f4461 = 1;
    BSTexturePalette_PurgeUnusedTextures();
    assert(!BSTexturePalette_IsPartiallyPurged() && !a.releases && !b.releases);
    BSTexturePalette_SetMaxTexturesToPurge(1);
    BSTexturePalette_PurgeUnusedTextures();
    assert(a.releases == 1 && !b.releases && !c.releases && maps[6].iCount == 2);
    assert(!entries.BSEntryMap_Remove(&file) && live.m_uiRefCount == 2);
    saveLimit(data);
    BSTexturePalette_PurgeUnusedTextures();
    restoreLimit(data);
    assert(b.releases == 1 && c.releases == 1 && live.m_uiRefCount == 2);
    assert(!live.releases && maps[6].iCount == 1 && !maps[0].iCount);
    --live.m_uiRefCount;
    BSTexturePalette_SetMaxTexturesToPurge(0);
    BSTexturePalette_PurgeUnusedTextures(); // PC do/while still visits the first item.
    assert(live.releases == 1 && !maps[6].iCount);
    assert(!g_spinLock.m_uiOwningThreadID && !g_spinLock.m_uiRecursionCount);
}
'''


if __name__ == '__main__':
    run()
