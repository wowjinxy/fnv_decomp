"""Win32: restore the two root Havok reflection records and their typed users."""
from x64_hk_resources import OBJECT
from x64_hk_text import REFLECTION

INIT = 'src/generated/global_object_initializers_o2.cpp'
DECL = 'include/original_global_object_initializers_o2.h'
STATS = 'src/havok/common/base/debugutil/statisticscollector/util/hkstatisticscollectorutil.cpp'
COPIER = 'src/havok/common/serialize/data/util/hkdataobjectutil.cpp'
VERSION = 'src/havok/common/serialize/version/hkversionutil.cpp'
REFERENCE = 'src/staging/blk_00c80000_o2.cpp'
ADDRESS = 'src/staging/blk_00ce0000_o2.cpp'


def port_hk_classes(source, path):
    if path not in (INIT, DECL, STATS, COPIER, VERSION, REFERENCE, ADDRESS, OBJECT, REFLECTION):
        return source

    def change(old, new, n=1):
        nonlocal source
        if source.count(old) != n:
            raise ValueError(f'Review class references in {path}: {old}')
        source = source.replace(old, new)

    def replace(start, end, text=''):
        nonlocal source
        a = source.index(start)
        source = source[:a] + text + source[source.index(end, a):]

    shared = '#include "fnv_win32_hk_classes.h"\n'
    if path == DECL:
        for name in ('g_01268748', 'g_012691c8'):
            change('extern GlobalObjectO2_00d472a0 ' + name + ';\n', '')
        return shared + source
    if path == INIT:
        replace('GlobalObjectO2_00d472a0 g_01268748(', '// @fnv 0x00fbe7e0',
                'hkClass g_01268748 = makeReferenceDescriptor();\n')
        replace('GlobalObjectO2_00d472a0 g_012691c8(', '// @fnv 0x00fbf730',
                'hkClass g_012691c8 = makeBaseDescriptor();\n')
        return '#include "fnv_win32_hk_classes.inl"\n' + source
    if path == REFLECTION:
        replace('hkClass* __fastcall InitializeClass(', '// @fnv 0x00d46f00', '''hkClass* __fastcall InitializeClass(hkClass* cls, void*, char* name, hkClass* parent, int size,
                                    const void*, int interfaces, hkClassEnum* enums, int enumCount,
                                    hkClassMember* fields, int fieldCount, void* defaults,
                                    hkCustomAttributes* attrs, unsigned flags, int version)
{
    cls->m_name = name;
    cls->m_parent = parent;
    cls->m_objectSize = size;
    cls->m_numImplementedInterfaces = interfaces;
    cls->m_declaredEnums = {enums, enumCount};
    cls->m_declaredMembers = {fields, fieldCount};
    cls->m_defaults = defaults;
    cls->m_attributes = attrs;
    cls->m_flags = flags;
    cls->m_describedVersion = version;
    return cls;
}

''')
        replace('static __declspec(noinline) hkClass* FUN_00d46d50(', 'int __fastcall LookupDefaultAddress(', '''// @fnv 0x00d470f0
hkBool hkClass::GetLastNodeFlag() const
{
    const hkClass* root = this;
    while (const hkClass* parent = GetParent(root))
        root = parent;
    return root->m_numImplementedInterfaces != 0;
}

''')
        return shared + source
    if path == STATS:
        change('extern hkClass DAT_01268748;', '')
        change('&DAT_01268748', '&g_01268748')
    if path == COPIER:
        replace('struct ObjB\n', 'struct ObjA\n')
        replace('class GlobalObjectO2_00d472a0\n', 'extern "C" void* __cdecl _FUN_00cb1280(')
        change('ObjB*', 'hkClass*', 3)
        change('pClassInfo->FUN_00d47120()', 'GetDescribedVersion(pClassInfo)')

        a = source.index('int mem = pClassInfo->FUN_00d470d0();')
        b = source.index('Key64 temp;', a)
        portion = source[a:b]
        change(portion, portion.replace('pClassInfo->FUN_00d470d0()', 'GetObjectSize(pClassInfo)'))
        change('g_01268748.hkClass_isSuperClass(pClassInfo)', 'g_01268748.hkClass_isSuperClass(*pClassInfo)')
        source = '#include "hkClass.h"\n' + source
    if path == ADDRESS:
        change('extern int DAT_01268748;', '')
        change('int* __cdecl Runtime_GetDAT01268748Address()', 'hkClass* __cdecl Runtime_GetDAT01268748Address()')
        change('&DAT_01268748', '&g_01268748')
    if path == REFERENCE:
        # C90360 now lives on the real class in fnv_native_havok_ref.cpp.
        replace('extern "C" int DAT_01268748;',
                'extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(')
        return source
    if path == VERSION:
        change('extern hkClass g_01268748;', '')
        change('GetClassName(&g_01268748), GetClassName(dst->GetClass())',
               'g_01268748.getName(), dst->GetClass()->getName()', 2)
        change('GetMemberClass(dst)', 'dst->getClass()', 2)
    if path == OBJECT:
        replace('struct Resource_00e04f80\n', 'struct ListenerVTable_00e04f80;')
        replace('struct Registry_00e04f80\n', 'extern char DAT_010ea4dc;')
        change('Resource_00e04f80*', 'const hkClass*', 2)
        change('char status;\n        if (*DAT_01268748.hkClass_isSuperClass(&status, oldResource))',
               'if (g_01268748.hkClass_isSuperClass(*oldResource))')
        change('resource->FUN_00d46d40()', 'resource->getName()')
        change('resource->FUN_00d470d0()', 'GetObjectSize(resource)')
    return shared + source
