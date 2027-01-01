"""Use the Win32 renderer's +610 map in E72980, E72AA0, E74120 and teardown."""
from x86_doors import block, edit
from x86_geometry_groups import CONSOLE

CALLERS = {
    'distant terrain system/bgsdistantobjectblock.cpp': ('NiXenonRenderer_GetRenderer()', 2),
    'distant terrain system/bgsterrainchunk.cpp': ('NiXenonRenderer_GetRenderer()', 1),
    'facegen/bsfacegenmanager.cpp': ('NiXenonRenderer_GetRenderer()', 1),
    'speedtree/bstreemodel.cpp': ('GetRenderer()', 1),
    'tesland_od_variant.cpp': ('renderer', 1),
}


def precache(text, path):
    if path == 'include/NiDX9Renderer.h':
        text = edit(text, '#include "Ni2DBuffer.h"', '#include "Ni2DBuffer.h"\n#include "fnv_win32_precache.h"')
        return edit(text, '    unsigned char _undescribed_5F0[0x634 - 0x5F0];',
                    '    unsigned char _undescribed_5F0[0x20];\n'
                    '    FnvPrecache::Map m_prepack{37};\n    unsigned char _undescribed_620[0x14];')
    short = path.removeprefix('src/fallout_shared/')
    if short in CALLERS:
        receiver, count = CALLERS[short]
        method = 'PerformPrecache' if receiver == 'GetRenderer()' else 'NiDX9Renderer_PerformPrecache'
        return '#include "fnv_win32_precache_calls.h"\n' + edit(
            text, f'{receiver}->{method}();',
            f'FnvPrecache::Perform(reinterpret_cast<NiDX9Renderer*>({receiver}));', count)
    if path != CONSOLE + '.cpp':
        return text
    text = block(text, '// The pre-pack map still needs', 'template<class Alloc, class Key, class Value>', '')
    text = edit(text, ' PrePackMap map610;', ' FnvPrecache::Map map610;')
    text = edit(text, '        NiDX9Renderer_PerformPrecache();',
                '        FnvPrecache::Perform(reinterpret_cast<NiDX9Renderer*>(this));')
    text = block(text, '            S72_Node* pNode = ', '        }\n    }\n    return bOk;', '''            FnvPrecache::Enqueue(reinterpret_cast<NiDX9Renderer*>(this)->m_prepack, uiId,
                {reinterpret_cast<NiGeometryData*>(pkModel), nullptr, nullptr, pvGeomData, 0, 0,
                 reinterpret_cast<NiGeometryBufferData*>(pkPkt), i, nullptr});
''')
    text = block(text, '                            NewObj* pkObj = ', '                        }\n', '''                            FnvPrecache::Enqueue(reinterpret_cast<NiDX9Renderer*>(this)->m_prepack, uiKey,
                                {static_cast<NiGeometryData*>(pkModel), reinterpret_cast<NiSkinInstance*>(pkArg3),
                                 &pkEntries[n], pkGeom, reinterpret_cast<unsigned>(a5), reinterpret_cast<unsigned>(a6),
                                 reinterpret_cast<NiGeometryBufferData*>(pkPacket), i, nullptr});
''')
    return text + PREPARE


PREPARE = '''
namespace FnvPrecache {
void Prepare(NiDX9Renderer* renderer, Entry& item)
{
    static_assert(offsetof(GeometryPacketBuilder, vb) == 0x8bc);
    static_assert(offsetof(GeometryPacketBuilder, ib) == 0x8c0);
    static_assert(offsetof(PackingRenderer, indexManager) == 0x8c0);
    if (item.partition) {
        reinterpret_cast<PackingRenderer*>(renderer)->UpdatePackingPacket(
            reinterpret_cast<PackingPacket*>(item.packet), item.data, item.skin,
            static_cast<PackingData*>(item.partition), static_cast<PackingGeometry*>(item.declaration), true);
    } else {
        using Data = fnv_00e71fe0::FUN_00e71fe0_GeometryData;
        reinterpret_cast<GeometryPacketBuilder*>(renderer)->PrepareGeometryPacket(
            reinterpret_cast<Packet108*>(item.packet), reinterpret_cast<Data*>(item.data),
            reinterpret_cast<Geo108*>(item.skin), static_cast<Data*>(item.declaration), true);
    }
}
}
'''
