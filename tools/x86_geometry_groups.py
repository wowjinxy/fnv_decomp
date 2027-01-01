"""Win32 geometry-group vertex buffer pools and unrelated B57EA0 map callers."""
from x86_doors import block, edit
from x86_shader_factory import DX, SHUTDOWN

SETS = DX + 'nivbset.cpp'
STATIC = DX + 'nistaticgeometrygroup.cpp'
GRASS = 'src/bsshader/tallgrassshaderproperty.cpp'
CONSOLE = DX + 'niconsolerenderer'
DELETE = SHUTDOWN.replace('.cpp', '_rtm_variant.cpp')


def geometry_groups(text, path):
    if path == SETS:
        # B57EA0 is shared with the grass unit through fnv_win32_word_map.h.
        if 'HashTableBase::InsertOrUpdate' not in text or not text.rstrip().endswith(
                'blocks.CleanupBlockArray::~CleanupBlockArray();\n}'):
            raise ValueError('Recheck NiVBSet ownership')
        return '#include "fnv_win32_vb_set.inl"\n'
    if path == DX + 'nid3dshaderdeclaration.cpp':
        # E942D0 lives with the other block methods now.
        return text[:text.index('// @fnv 0x00e942d0')].replace('#include "../../../../include/NiVBBlock.h"', '')
    if path == DELETE:
        return text[:text.index('// @fnv 0x00e94290')]
    if path == SHUTDOWN:
        # Retire the duplicate register views and raw table installers.
        text = edit(text, 'template class NiTPointerMap<unsigned int, NiVBSet*>;', '')
        for begin, end in (
            ('// Sets p[5] to 8 or 0x18', 'struct FUN_00e95b80_Class'),
            ('extern int DAT_010f0f7c;', 'struct FUN_00e81d00_Class'),
            ('struct FUN_00e941d0_Node {', 'struct FUN_00e89350_Class'),
            ('struct FUN_00e942d0_Class {', 'extern int DAT_010f0f94;'),
            ('extern unsigned int DAT_011c1118;', 'struct FUN_00e98b10_Class'),
            ('struct FUN_00e94150_Node {', 'namespace fnv_00e94810 {'),
            ('struct BlockLink {', 'namespace fnv_00e88b00 {'),
        ):
            text = block(text, begin, end, '')
        return text
    if path in (GRASS, CONSOLE + '.cpp', CONSOLE + '_rtm_variant.cpp',
                CONSOLE + '_decl_variant.cpp', CONSOLE + '_noehsc_variant.cpp'):
        return word_maps(text, path)
    return text


def word_maps(text, path):
    # PC B62CCB, B6302B, E6DCB0, E6DD2B, E6DD79, E738B6, E73946, E739DF.
    # The enclosing records are partial views, not owners of the maps.
    text = edit(text, '#include "../../' + ('' if path == GRASS else '../../') + 'include/NiVBSet.h"',
                '#include "fnv_win32_word_map.h"')
    if path == GRASS:
        text = edit(text, 'NiVBSet kVBSet;', 'unsigned map[4];')
        text = edit(text, 'pGroup->kVBSet.Create(', 'reinterpret_cast<FnvWordMap*>(pGroup->map)->InsertOrUpdate(')
        return edit(text, '((NiVBSet*)TallGrassShaderProperty::GetCacheDataMap())->Create(',
                    '((FnvWordMap*)TallGrassShaderProperty::GetCacheDataMap())->InsertOrUpdate(')
    text = edit(text, 'NiVBSet vb;', 'unsigned vb[4];', 2 if path == CONSOLE + '.cpp' else 1)
    if path == CONSOLE + '.cpp':
        text = edit(text, 'vb.Create(', 'reinterpret_cast<FnvWordMap*>(vb)->InsertOrUpdate(', 2)
        return edit(text, '((NiVBSet*)((char*)this + 0x8dc))->Create(',
                    '((FnvWordMap*)((char*)this + 0x8dc))->InsertOrUpdate(')
    if '_rtm_' in path:
        for name in ('map1', 'map2', 'map3'):
            text = edit(text, f'((NiVBSet*)&{name})->Create(', f'((FnvWordMap*)&{name})->InsertOrUpdate(')
    return text
