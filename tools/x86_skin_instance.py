"""PC skin instance: one loader, one RTTI and the full renderer cache."""
from x86_doors import block, edit
from x86_scene_defaults import SDM
from x86_skin_bones import DECAL, DISMEMBER, HEADER, SKIN

CACHE = ''.join(f'    int unk{offset:02X};\n' for offset in range(0x18, 0x34, 4))


def skin_instance(text, path):
    if path == SDM:
        text = edit(text, 'void __cdecl NiSkinInstance_CreateObject();',
                    'NiObject* __cdecl NiSkinInstance_CreateObject();')
        return edit(text, 'FUN_00a64900("NiSkinInstance", NiSkinInstance_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiSkinInstance", NiSkinInstance_CreateObject);')
    if path == HEADER:
        text = edit(text, 'size 0x34 (here 0x18)', 'size 0x34')
        text = edit(text, '    void __thiscall FUN_00a85580();\n', '')
        text = edit(text, '    NiSkinInstance* CreateClone_00a86830(CloningProcess& kCloning);',
                    '    void CopySkinGraph(NiSkinInstance*, CloningProcess&);')
        return edit(text, '    NiAVObject** m_ppBones;\n', '    NiAVObject** m_ppBones;\n' + CACHE)
    if path == 'include/BSDismemberSkinInstance.h':
        return edit(text, CACHE, '') + '''
#include <cstddef>
static_assert(sizeof(BSDismemberSkinInstance) == 0x40);
static_assert(offsetof(BSDismemberSkinInstance, uiPartitionDataArraySize) == 0x34);
static_assert(offsetof(BSDismemberSkinInstance, pPartitionDataArray) == 0x38);
static_assert(offsetof(BSDismemberSkinInstance, bVisiblePartitions) == 0x3c);
'''
    if path == DECAL:
        # 688590 returns the base descriptor. The derived slot points at 6885D0.
        text = edit(text, '#define GetRTTI GetRTTI_fnv_00688590\n', '')
        # The macro also hid the decal's own 6838A0 override (011D6B04).
        text = edit(text, 'BSTempEffectGeometryDecal::GetRTTI_006838a0()',
                    'BSTempEffectGeometryDecal::GetRTTI()')
        text = block(text, 'GlobalObjectO2_00a7b610 g_011f5b2c;', 'void* __cdecl __Dummy_00b6fef0', '')
        text = edit(text, 'this->FUN_00a85580();', 'this->NiSkinInstance::~NiSkinInstance();')
        return edit(text, 'NiSkinInstance::FUN_00a85580();', 'this->NiSkinInstance::~NiSkinInstance();')
    if path == DISMEMBER:
        return edit(text, 'struct CloningProcess\n{', 'class CloningProcess\n{\npublic:')
    if path == 'src/staging/blk_00a80000_o2.cpp':
        text = block(text, 'struct CloneObject {', 'void* __cdecl Object_DispatchCommandFour(', '')
        return block(text, 'extern int DAT_01069b14;', '// FUN_00a87790:', '')
    if path == SKIN:
        text = edit(text, '#include "niskininstance_decls.h"', '''#include "NiStream.h"
#include "fnv_native_allocator.h"
#include "fnv_native_stream_bytes.h"''')
        text = edit(text, 'kStream.ReadUnsignedInteger();', 'kStream.ReadLinkArray();')
        text = edit(text, '(NiAVObject**)_NiMalloc(count', '(NiAVObject**)_NiMalloc_00aa1070(count')
        text = block(text, '// @fnv 0x00a864d0', '__forceinline void VisitLinkedObject', '')
        text = block(text, 'void* NiMalloc(unsigned int uiSize);', '// @fnv 0x00a867a0', '')
        text = edit(text, 'SerializeValue(kStream, uiBones);', 'FnvStartup::WriteStreamValue(kStream, uiBones);')
        text = block(text, '#include <string.h>', '#include <cstddef>', '#include "fnv_win32_skin_instance.inl"\n')
        return '#define FNV64_NIPOINTER_INLINE_BODIES\n' + text
    return text
