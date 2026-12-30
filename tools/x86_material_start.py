"""Win32 NiMaterialProperty registration and payload, without replacing its pending virtual table."""
from x86_doors import edit


def material_start(s, path):
    if path == 'src/gamebryo2.2/corelibs/nimain/nimainsdm.cpp':
        s = edit(s, 'void __cdecl NiMaterialProperty_CreateObject();',
                 'NiObject* __cdecl NiMaterialProperty_CreateObject();')
        return edit(s, 'FUN_00a64900("NiMaterialProperty", NiMaterialProperty_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiMaterialProperty", NiMaterialProperty_CreateObject);')
    if path != 'src/bsshader/lighting30shaderproperty.cpp':
        return s

    # 00A89EF6 passes the factory at 00A756D0. The NiObject base starts at +0.
    s = edit(s, 'void* __cdecl NiMaterialProperty_CreateObject()',
             'NiObject* __cdecl NiMaterialProperty_CreateObject()')
    s = edit(s, 'return NiMaterialProperty_ctor(p);',
             'return static_cast<NiObject*>(NiMaterialProperty_ctor(p));')
    # 00A75667 pushes 011AA070 for InterlockedIncrement, not exchange-add.
    s = edit(s, 'extern long DAT_011aa070;\nextern float DAT_0101e570;',
             'static volatile long materialIndex = 1;')
    s = edit(s, 'p->m_38 = DAT_0101e570;', 'p->m_38 = 4.0f;')
    s = edit(s, 'FnvWin32InterlockedIncrement(&DAT_011aa070)', 'FnvWin32InterlockedIncrement(&materialIndex)')
    return edit(s, '// @fnv 0x00a75650', '''static_assert(sizeof(ObjectWithFloats) == 0x4C);
static_assert(offsetof(ObjectWithFloats, m_18) == 0x18 && offsetof(ObjectWithFloats, m_38) == 0x38);
static_assert(offsetof(ObjectWithFloats, m_44) == 0x44 && offsetof(ObjectWithFloats, m_48) == 0x48);

// @fnv 0x00a75650''')
