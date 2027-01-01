"""Bind the Win32 E7351F geometry manager and its three group policies."""
from x86_doors import block, edit
from x86_geometry_groups import CONSOLE, DX, STATIC


def geometry_dispatch(text, path):
    if path in ('include/NiGeometryGroupManager.h', 'include/NiD3DGeometryGroupManager.h'):
        return '#pragma once\n#include "fnv_win32_geometry_manager.h"\n'
    if path in ('include/NiGeometryGroup.h', 'include/NiStaticGeometryGroup.h',
                'include/NiUnsharedGeometryGroup.h', 'include/NiDynamicGeometryGroup.h'):
        return '#pragma once\n#include "fnv_win32_geometry_groups.h"\n'
    if path == 'include/NiGeometryBufferData.h':
        return edit(text, '    void ReleaseBuffers();', '''    void ReleaseBuffers();
    void SetStreamCount(unsigned);
    static void* operator new(size_t);
    static void operator delete(void*) noexcept;''')
    if path == 'include/NiDX9Renderer.h':
        text = edit(text, 'class NiD3DGeometryGroupManager;', 'class NiGeometryGroup;\nclass NiD3DGeometryGroupManager;')
        return edit(text, '    unsigned char _undescribed_8B0[8];',
                    '    NiGeometryGroup* m_unsharedGroup = nullptr;\n    NiGeometryGroup* m_dynamicGroup = nullptr;')
    if path == CONSOLE + '.cpp':
        text = block(text, 'struct InitManager {', 'struct InitVertexManager {', '')
        text = edit(text, 'InitManager* __cdecl FUN_00e88eb0(InitDevice*,InitTextureManager*);', '')
        text = edit(text, ' InitManager* buffers;\n unsigned field8b0;\n unsigned field8b4;',
                    ' NiD3DGeometryGroupManager* buffers;\n NiGeometryGroup* field8b0;\n NiGeometryGroup* field8b4;')
        text = block(text, ' buffers=FUN_00e88eb0(device,textures);', ' InitShaderManager* shaderMem=', ''' buffers=NiD3DGeometryGroupManager::Create(reinterpret_cast<IDirect3DDevice9*>(device),
                                           reinterpret_cast<NiDX9VertexBufferManager*>(textures));
 buffers->SetFlag((GetFlags()&2)!=0);
 field8b0=buffers->CreateGroup(NiGeometryGroupManager::UNSHARED);
 field8b4=buffers->CreateGroup(NiGeometryGroupManager::DYNAMIC);
''')
        return '#include "fnv_win32_geometry_manager.h"\n' + text
    if path == 'src/gamebryo2.2/corelibs/nimain/console/nigeometrygroupmanager.cpp':
        return block(text, 'extern int DAT_0109df2c;', '// @fnv 0x00aa00c0', '''
NiGeometryGroupManager* NiGeometryGroupManager::current = nullptr; // 011F4AB4
NiGeometryGroupManager::NiGeometryGroupManager() { current = this; } // A7F810
NiGeometryGroupManager::~NiGeometryGroupManager() { current = nullptr; } // A7F820

''')
    if path == 'src/staging/blk_00a60000_o2.cpp':
        text = block(text, 'extern int DAT_0109df2c;', '// Clamps each of the first three floats', '')
        return block(text, 'struct FUN_00a7f810\n', '// @fnv 0x00a61670', '')
    if path == DX + 'nigeometrybufferdata.cpp':
        text = block(text, 'extern void* NiGeometryBufferData_vtable;', '// @fnv 0x00e8f010',
                     '#include "fnv_win32_geometry_buffer.inl"\n\n')
        return block(text, 'void* NiMallocE8E(', '// Returns whether a geometry buffer data kind', '')
    if path == DX + 'nigeometrygroup.cpp':
        text = text[text.index('// @fnv 0x00e986f0'):text.index('// @fnv 0x00e98730')]
        text = edit(text, 'DAT_00fdf0e4(', '_InterlockedExchange(')
        text = edit(text, 'vf07(pkBuffData, i);', 'ReleaseChip(pkBuffData, i);')
        return ('#include <intrin.h>\n#include <d3d9.h>\n#include "fnv_win32_geometry_groups.h"\n'
                + text + '#include "fnv_win32_geometry_attachments.inl"\n')
    if path == DX + 'nid3dgeometrygroupmanager.cpp':
        assert '0x00e88eb0' in text and '0x00e88dc0' in text
        return '#include "fnv_win32_geometry_manager.inl"\n'
    if path == STATIC:
        assert '0x00e94b00' in text and '0x00e94770' in text
        return '''#include "fnv_native_allocator.h"
#include "fnv_win32_geometry_groups.h"
typedef NiTMapBase<NiTPointerAllocator<unsigned int>, unsigned int, NiVBSet*> GeometryMapBase;
typedef NiTMapItem<unsigned int, NiVBSet*> GeometryMapItem;
#include "fnv_win32_static_sets.inl"
#include "fnv_win32_static_chips.inl"
'''
    if path == DX + 'niunsharedgeometrygroup.cpp':
        assert '0x00e94d30' in text and '0x00e94e30' in text
        return '#include "fnv_win32_unshared_group.inl"\n'
    if path == DX + 'nidynamicgeometrygroup.cpp':
        # Keep the explicit A93C50 instantiations including the switch-node provider.
        start = text.index('template <class T, class TAlloc>\ninline T NiTArray<T, TAlloc>::RemoveAt(')
        end = text.index('extern void* DAT_010f107c;', start)
        return '''#include "NiTMallocInterface.h"
#define FNV64_NITARRAY_INLINE_BODIES
#include "fnv_win32_geometry_groups.h"
#undef FNV64_NITARRAY_INLINE_BODIES
using DynamicSetArray = NiTArray<NiVBDynamicSet*, NiTMallocInterface<NiVBDynamicSet*>>;
''' + text[start:end] + '#include "fnv_win32_dynamic_group.inl"\n'
    return text
