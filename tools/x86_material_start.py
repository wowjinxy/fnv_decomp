"""Win32 NiMaterialProperty factory, registration, and native virtual methods."""
from x86_doors import block, edit


def material_start(s, path):
    if path == 'src/gamebryo2.2/corelibs/nimain/nimainsdm.cpp':
        s = edit(s, 'void __cdecl NiMaterialProperty_CreateObject();',
                 'NiObject* __cdecl NiMaterialProperty_CreateObject();')
        return edit(s, 'FUN_00a64900("NiMaterialProperty", NiMaterialProperty_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiMaterialProperty", NiMaterialProperty_CreateObject);')
    if path == 'src/bsshader/lighting30shaderproperty.cpp':
        # A756D0 returns the new property without taking a reference.
        assert s.count('// @fnv ') == 3 and '0x00a75650' in s
        return s[:s.index('#include "../../include/BSFadeNode.h"')] + '''#include "NiMaterialProperty.h"

// @fnv 0x00a756d0
NiObject* __cdecl NiMaterialProperty_CreateObject()
{
    void* memory = NiMemObject::operator new(sizeof(NiMaterialProperty));
    return memory ? new (memory) NiMaterialProperty : nullptr;
}
'''
    return s


def material_lifecycle(s, path):
    if path == 'src/fallout/misc/main.cpp':
        s = block(s, 'struct FUN_00a75650 : NiMemObject', 'using ::NiUpdateData;', '')
        s = edit(s, 'InputObject* p = (InputObject*)new FUN_00a75650();', 'auto* p = new ::NiMaterialProperty;')
        return edit(s, 'reinterpret_cast<::NiMaterialProperty*>(p)->SetEmittance(DAT_011a9b7c);',
                    'p->SetEmittance(DAT_011a9b7c);')
    if path == 'src/staging/blk_00a60000_o2.cpp':
        # A755F0 copies material members; it is not a culling-property call.
        return block(s, 'struct FUN_00a755f0_Class : NiCullingProperty', 'struct FUN_00a72590_Class', '')
    return s
