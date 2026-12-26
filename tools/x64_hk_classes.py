"""Win32: restore the two root Havok reflection records and their typed users."""
import re

from x64_hk_resources import OBJECT
from x64_hk_text import REFLECTION
from x64_hk_plain import plain_records, port_getters
from x64_hk_debugger import CONTEXT, DEBUGGER, WORLD, debugger_calls, physics_name, world_listeners, context_listeners

INIT = 'src/generated/global_object_initializers_o2.cpp'
DECL = 'include/original_global_object_initializers_o2.h'
STATS = 'src/havok/common/base/debugutil/statisticscollector/util/hkstatisticscollectorutil.cpp'
COPIER = 'src/havok/common/serialize/data/util/hkdataobjectutil.cpp'
VERSION = 'src/havok/common/serialize/version/hkversionutil.cpp'
REFERENCE = 'src/staging/blk_00c80000_o2.cpp'
ADDRESS = 'src/staging/blk_00ce0000_o2.cpp'

# D472A0 call sites FBE7E0..FC1430. Only records with null members,
# enums, defaults and attributes, and a verified parent or no parent.
# Layout: class name, object bytes, interfaces, version, inherits hkReferencedObject.
SIMPLE = {
    0x01268798: ('hkpSimpleConstraintContactMgr', 128, 0, 0, True),
    0x012687cc: ('hkpSimulationIsland', 108, 0, 0, True),
    0x01268ad8: ('hkArrayStreamWriter', 20, 0, 0, False),
    0x0126955c: ('hkpDefaultToiResourceMgr', 16, 0, 0, True),
    0x0126964c: ('hkLocalFrame', 8, 0, 0, True),
    0x012699dc: ('hkpShapeContainer', 4, 1, 0, False),
    0x0126a2e8: ('hkWorldMemoryAvailableWatchDog', 8, 0, 1, True),
    0x0126a538: ('hkaAnimatedReferenceFrame', 8, 0, 0, True),
    0x0126a598: ('hkpVehicleVelocityDamper', 8, 0, 0, True),
    0x0126a5c8: ('hkpVehicleTransmission', 8, 0, 0, True),
    0x0126a658: ('hkpVehicleSteering', 8, 0, 0, True),
    0x0126a688: ('hkpVehicleEngine', 8, 0, 0, True),
    0x0126a6b8: ('hkpVehicleDriverInputStatus', 8, 0, 0, True),
    0x0126a6e8: ('hkpVehicleDriverInput', 8, 0, 0, True),
    0x0126a748: ('hkpVehicleBrake', 8, 0, 0, True),
    0x0126a778: ('hkpVehicleAerodynamics', 8, 0, 0, True),
    0x0126a7d8: ('hkpParametricCurve', 8, 0, 0, True),
    0x0126a898: ('hkpBreakableBody', 8, 0, 0, True),
    0x0126a8f8: ('hkpShapeCollectionFilter', 4, 1, 0, False),
    0x0126a928: ('hkpRayShapeCollectionFilter', 4, 1, 0, False),
    0x0126a958: ('hkpRayCollidableFilter', 4, 1, 0, False),
    0x0126a9b8: ('hkpCollidableCollidableFilter', 4, 1, 0, False),
    0x0126aa90: ('hkMeshMaterial', 8, 0, 0, True),
    0x0126ad00: ('hkaKeyFrameHierarchyUtility', 1, 0, 0, False),
}


def simple_classes(source, path):
    for address, (name, size, interfaces, version, inherited) in SIMPLE.items():
        stem = f'g_{address:08x}'
        parent = stem + '_arg1' if inherited else '(const char*)0'
        if path == DECL:
            if 'extern GlobalObjectO2_00d472a0 ' + stem + ';' in source:
                symbol = stem
            else:
                symbol = name + 'Class'
            decl = 'extern GlobalObjectO2_00d472a0 ' + symbol + ';'
            if source.count(decl) != 1:
                raise ValueError('Missing Havok descriptor declaration: ' + name)
            source = source.replace(decl, f'extern hkClass {symbol};')
            continue
        args = (f'{stem}_arg0, {parent}, {size}, 0, {interfaces}, (const char*)0, 0, '
                f'(const char*)0, 0, (const char*)0, (const char*)0, 0, {version}')
        match = re.search(r'GlobalObjectO2_00d472a0 (\w+)\((' + stem + r'_arg0,[^;]+)\);', source)
        if (not match or match[1] not in (stem, name + 'Class') or
                ' '.join(match[2].split()) != args):
            raise ValueError('Review reflection arguments: ' + name)
        ref = '&g_01268748' if inherited else 'nullptr'
        text = (f'static char {stem}_name[] = "{name}";\n'
                f'hkClass {match[1]} = makeSimpleDescriptor({stem}_name, {ref}, {size}, {interfaces}, {version});')
        source = source[:match.start()] + text + source[match.end():]
    return source


def port_hk_classes(source, path):
    source = physics_name(source, path)
    source = port_getters(source, path)
    if path == 'src/staging/blk_00d40000_o2.cpp':
        a = source.index('struct D47180Cls\n')
        b = source.index('\n}', source.index('// @fnv 0x00d47180', a)) + 2
        return '#include "fnv_win32_hk_classes.h"\n' + source[:a] + '''// @fnv 0x00d47180
int __fastcall HasDefault(const hkClass* cls, void*, int index)
{
    char* value;
    const hkClassMember* member;
    return GetDefaultValue(cls, nullptr, index, &value, &member) == 0;
}''' + source[b:]
    if path == WORLD:
        return world_listeners(source)
    if path == DEBUGGER:
        return debugger_calls(source, path)
    if path == CONTEXT:
        source = context_listeners(debugger_calls(source, path))
        a = source.index('struct CD22Owner\n')
        b = source.index('struct CD22Object\n', a)
        source = source[:a] + '''#include <stddef.h>
extern hkClass hkpWorldCinfoClass;

''' + source[b:]
        source = source.replace('CD22Owner* m_0c;', 'hkVisualDebugger* m_0c;')
        source = source.replace('// @fnv 0x00cd22f0', '''static_assert(offsetof(CD22Object, m_0c) == 0x0c);
static_assert(offsetof(CD22Object, m_78) == 0x78);
static_assert(sizeof(CD22Array) == 12);
// @fnv 0x00cd22f0''')
        return source.replace('m_0c->AddElementAndNotify(e, hkpWorldCinfoClass, str_010cb20c, 0);',
                              'm_0c->addTrackedObject(e, &hkpWorldCinfoClass, "hkpWorldCinfo", 0);')
    if path in (INIT, DECL):
        source = plain_records(source, header=path == DECL)
        source = simple_classes(source, path)
    if path.endswith(('/hkpsimpleconstraintcontactmgr.cpp', '/hkpsimulationisland.cpp',
                      '/hkpdefaulttoiresourcemgr.cpp')) or path.startswith('src/staging/blk_00de0000_o2'):
        source, count = re.subn(
            r'extern (?:int|GlobalObjectO2_00d472a0) (hkpSimpleConstraintContactMgrClass|'
            r'hkpSimulationIslandClass|hkpDefaultToiResourceMgrClass|hkaKeyFrameHierarchyUtilityClass);',
            r'extern hkClass \1;', source)
        if count != 1:
            raise ValueError('Review reflection getter: ' + path)
        source = re.sub(r'(?:int|void|GlobalObjectO2_00d472a0)\*( (?:__cdecl )?(?:'
                        r'hkpSimpleConstraintContactMgr_getClassType|hkpSimulationIsland_GetField012687ccAddress|'
                        r'Object_GetGlobalObjectAddress_00d9fc60|Runtime_GetDAT0126ad00Address)\(\))',
                        r'hkClass*\1', source)
        return 'class hkClass;\n' + source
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
        replace('int __fastcall LookupDefaultAddress(', 'class FUN_00def160 :', '''// @fnv 0x00d471c0
int __fastcall WriteDefaultValue(const hkClass* cls, void*, int memberIndex, hkStreamWriter* target)
{
    char* value;
    const hkClassMember* member;
    int result = GetDefaultValue(cls, nullptr, memberIndex, &value, &member);
    if (result == 0)
        target->write(value, GetMemberSize(member));
    return result;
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
