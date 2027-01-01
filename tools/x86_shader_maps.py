"""Verified Win32 shader map specializations. No changes to unrelated maps."""
from x86_doors import block, edit


def shader_maps(text, path):
    if path == 'src/gamebryo2.2/corelibs/nimain/nitmapbase_h_unit.cpp':
        # Keep the map implementations included by this TU.
        prefix, marker, body = text.partition('// Stands in for the NiTPointerMap<NiObject *,bool>')
        if not marker or body.count('// @fnv ') != 1 or '// @fnv 0x00b63b10' not in body:
            raise ValueError('Review B63B10 owner')
        return prefix + '// B63B10 is now owned by BSShaderAccumulator.\n'
    if path == 'src/bsshader/tileshaderproperty.cpp':
        # 00BB7B60 copies the stream string, then passes its pointer to 00AA10F0.
        text = edit(text, 'void __cdecl _NiFree_00aa10f0(unsigned int v);',
                    '#include "fnv_native_allocator.h"')
        return edit(text, '_NiFree_00aa10f0(reinterpret_cast<unsigned int>(v));',
                    '_NiFree_00aa10f0(v);')
    if path == 'src/bsshader/bsshaderaccumulator.cpp':
        text = edit(text, 'void* __cdecl FUN_00ec61c0(void*, int, unsigned);', '#include <cstring>')
        text = edit(text, 'FUN_00ec61c0(m_ppkHashTable, 0, bytes);',
                    'std::memset(m_ppkHashTable, 0, bytes);')
        text = edit(text, 'extern void** vftable_BSShaderAccumulator;', '''#include "fnv_win32_room_map.inl"
static_assert(offsetof(BSShaderAccumulator, kRoomSharedMap) == 0x1b4);
static_assert(offsetof(BSShaderAccumulator, BSCPSharedCrit) == 0x200);''')
        text = edit(text, '''namespace fnv_00b656e0 {
void __cdecl NiFree(void*);
}''', '''#include "fnv_win32_shader_map.h"
template <>
void NiTMapBase<NiTPointerAllocator<unsigned int>, NiAVObject*, bool>::RemoveAll() {
    ClearShaderBuckets(*this);
}

// 00B63D60: the base clears again, then frees the table exactly once.''')
        return edit(text, 'fnv_00b656e0::NiFree(m_ppkHashTable);',
                    '_NiFree_00aa10f0(m_ppkHashTable);')
    if path != 'src/staging/blk_00b60000_o2.cpp':
        return text
    text = block(text, '// @fnv 0x00b63bd0', '// @fnv 0x00b63d60', '')
    text = block(text, '// @fnv 0x00b63df0', 'extern int DAT_011ff9f0;', '')
    text = edit(text, '    void BSShaderAccumulator_ClearSharedMap();\n', '')
    prefix, marker, body = text.partition('// Clears the room-sharing map while holding its critical section.')
    if not marker or body.count('// @fnv ') != 1 or '// @fnv 0x00b63b60' not in body:
        raise ValueError('Review B63B60 owner')
    text = prefix + '// B63B60 is now owned by BSShaderAccumulator.\n'
    text = edit(text, '''// @fnv 0x00b63d60
template <> RoomMapBase::~NiTMapBase()
{
    RemoveAll();
    NiFreeAlias(m_ppkHashTable);
}''', '// 00B63D60: BSShaderAccumulator owns the room base destructor.')
    text = edit(text, '''// @fnv 0x00b63d80
template <> NiTPointerMap<NiAVObject*, bool>::~NiTPointerMap()
{
    RemoveAll();
}''', '// 00B63D80: BSShaderAccumulator owns the room pointer-map destructor.')
    text = edit(text, 'void __cdecl NiFreeAlias(void*);', '''#include "fnv_win32_shader_map.h"
template <> void OwnerMapBase::RemoveAll() { ClearShaderBuckets(*this); }
template <> void CachedGeometryMapBase::RemoveAll() { ClearShaderBuckets(*this); }
template <> void ShaderBufferMapBase::RemoveAll() { ClearShaderBuckets(*this); }''')
    text = edit(text, 'NiFreeAlias(m_ppkHashTable);', '_NiFree_00aa10f0(m_ppkHashTable);', 3)
    return edit(text, 'struct B61250Node\n{', '''using GrassMapBase = NiTMapBase<DFALL<NiTMapItem<const char*, B61250Item*>>, const char*, B61250Item*>;
template <> void GrassMapBase::RemoveAll() { ClearShaderBuckets(*this); }

struct B61250Node
{''')
