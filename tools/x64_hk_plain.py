"""Generate complete Win32 hkClass objects for verified plain member tables."""
import re
import struct

from x64_hk_plain_records import DEFAULTS, ENUMS, MEMBER_ENUMS, RECORDS

# Each mapped body is mov eax, <descriptor>; ret in the PC build.
GETTERS = {
    0x00d6aee0: "Object_GetGlobalObjectAddress_00d6aee0",
    0x00dfe180: "Object_GetGlobalObjectAddress_00dfe180",
    0x00dfe1a0: "Object_ComputeValue_00dfe1a0",
    0x00dfe1c0: "Object_GetGlobalObjectAddress_00dfe1c0",
    0x00dfe1e0: "Object_GetGlobalObjectAddress_00dfe1e0",
    0x00de81d0: "Runtime_GetUnk01269d78Address",
    0x00de8210: "Runtime_GetDAT01269dd8Address",
    0x00de8230: "Runtime_GetUnk01269e08Address",
    0x00de8250: "Runtime_GetGlobalAddress",
    0x00de8270: "Runtime_GetDAT01269e68Address",
    0x00de8290: "Runtime_GetUnk01269e98Address",
    0x00de82b0: "Runtime_GetUnk01269ec8Address",
    0x00de82d0: "Runtime_GetField01269ef8Address",
    0x00de82f0: "Runtime_GetDAT01269f28Address",
    0x00de8310: "Runtime_GetUnkGlobal01269f58Address",
    0x00de8330: "Runtime_GetDAT01269f88Address",
    0x00de83b0: "Runtime_GetDAT0126a048Address",
    0x00de8410: "Runtime_GetDAT0126a0d8Address",
    0x00de8450: "Runtime_GetDAT0126a138Address",
    0x00de8470: "Runtime_GetDAT0126a168Address",
    0x00de8490: "Runtime_GetDAT0126a198Address",
    0x00de84b0: "Runtime_GetDAT0126a1c8Address",
    0x00de84d0: "Runtime_GetDAT0126a1f8Address",
    0x00de84f0: "Runtime_GetDAT0126a228Address",
    0x00de8510: "Runtime_GetDAT0126a258Address",
    0x00de8530: "Runtime_GetField0126a288Address",
    0x00dfc6f0: "Runtime_GetDAT0126b858Address",
    0x00dfc8c0: "Object_GetGlobalObjectAddress_00dfc8c0",
    0x00dfca50: "Runtime_GetDAT0126bb28Address",
    0x00dfcbb0: "Runtime_GetDAT0126bc90Address",
    0x00dfd650: "Runtime_GetTarget00dfd650Address",
    0x00da0670: "Runtime_GetUnk0126961cAddress",
    0x00dfc7e0: "Object_GetGlobalObjectAddress_00dfc7e0",
    0x00e02110: "Runtime_GetUnk0126e7f8Address",
    0x00da0a40: "Object_GetGlobalObjectAddress_00da0a40",
    0x00dfe2c0: "Object_ComputeValue_00dfe2c0",
    0x00da0660: "Object_GetGlobalObjectAddress_00da0660",
    0x00dccb50: "Runtime_GetDAT01269c14Address",
    0x00de8150: "Runtime_EvaluateValue_00de8150",
    0x00dfb860: "Object_GetGlobalObjectAddress_00dfb860",
    0x00dfd590: "Runtime_GetDAT0126c368Address",
    0x00dfdf30: "Runtime_GetDAT0126c860Address",
    0x00dfe160: "Object_GetGlobalObjectAddress_00dfe160",
    0x00e01ce0: "Object_GetGlobalObjectAddress_00e01ce0",
    0x00e01e10: "Runtime_GetDAT0126e720Address",
    0x00da0970: "Runtime_GetDAT0126979cAddress",
    0x00da09e0: "Object_GetGlobalObjectAddress_00da09e0",
    0x00da0a00: "Object_GetGlobalObjectAddress_00da0a00",
    0x00da0a20: "Object_GetGlobalObjectAddress_00da0a20",
    0x00da0a60: "Object_GetGlobalObjectAddress_00da0a60",
    0x00da0aa0: "Object_ComputeValue_00da0aa0",
    0x00df64c0: "Object_GetGlobalObjectAddress_00df64c0",
    0x00dfb970: "Runtime_GetDAT0126aee0Address",
    0x00dfe120: "Object_GetGlobalObjectAddress_00dfe120",
    0x00e01650: "Runtime_GetDAT0126e450Address",
    0x00e02130: "Runtime_GetUnk0126e840Address",
    0x00e02270: "Runtime_GetGlobalAddress_00e02270",
    0x00e02350: "Runtime_GetDAT0126e8d0Address",
    0x00e02390: "Runtime_GetDAT0126e918Address",
    0x00dfd7b0: "Runtime_GetDAT0126c440Address",
    0x00dfdd20: "Object_GetGlobalObjectAddress_00dfdd20",
    0x00dfdd80: "Object_ComputeValue_00dfdd80",
    0x00e024f0: "Runtime_GetDAT0126e9f0Address",
    0x00dfdb30: "Runtime_GetDAT0126c5f0Address",
    0x00e018d0: "Runtime_GetDAT0126e570Address",
    0x00e01a20: "Object_GetGlobalObjectAddress_00e01a20",
    0x00e02530: "Runtime_GetGlobalAddress",
    0x00e02620: "Object_GetGlobalObjectAddress_00e02620",
    0x00e026d0: "Runtime_GetDAT0126eb10Address",
    0x00dfc370: "Runtime_GetUnk0126b4e0Address",
    0x00dfdf10: "Runtime_GetUnk0126c830Address",
    0x00d1f140: "Object_GetGlobalObjectAddress_00d1f140",
    0x00d4b1c0: "Object_GetGlobalObjectAddress_00d4b1c0",
    0x00d4b220: "Object_ComputeValue_00d4b220",
    0x00d47f60: "Object_GetGlobalObjectAddress_00d47f60",
    0x00d47f90: "Runtime_GetDAT01268b54Address",
    0x00da0750: "Runtime_GetDAT012696c4Address",
    0x00da0b00: "Object_GetGlobalObjectAddress_00da0b00",
    0x00dfb990: "Runtime_GetDAT0126af10Address",
    0x00dfb9b0: "Runtime_GetDAT0126af40Address",
    0x00dfbc60: "Object_GetGlobalObjectAddress_00dfbc60",
    0x00dfbdc0: "Object_GetGlobalObjectAddress_00dfbdc0",
    0x00dfbeb0: "Runtime_GetDAT0126b228Address",
    0x00dfbef0: "Runtime_GetDAT0126b288Address",
    0x00dfbf40: "Object_GetGlobalObjectAddress_00dfbf40",
    0x00dfc050: "Runtime_GetTargetFUN00dfc050Address",
    0x00dfc240: "Object_GetGlobalObjectAddress_00dfc240",
    0x00dfc260: "Object_GetGlobalObjectAddress_00dfc260",
    0x00dfd0e0: "Object_GetGlobalObjectAddress_00dfd0e0",
    0x00dfd1b0: "Runtime_GetDAT0126c0e0Address",
    0x00dfdaa0: "Object_GetGlobalObjectAddress_00dfdaa0",
    0x00dfdb10: "Runtime_GetTarget00dfdb10Address",
    0x00dfdeb0: "Runtime_GetDAT0126c7d0Address",
    0x00dfdf60: "Object_GetGlobalObjectAddress_00dfdf60",
    0x00dfe0a0: "Object_GetGlobalObjectAddress_00dfe0a0",
    0x00dfe100: "Object_GetGlobalObjectAddress_00dfe100",
    0x00dfe480: "Object_GetGlobalObjectAddress_00dfe480",
    0x00dfe5a0: "Object_GetGlobalObjectAddress_00dfe5a0",
    0x00dfefe0: "Object_GetGlobalObjectAddress_00dfefe0",
    0x00e00730: "Runtime_EvaluateValue_00e00730",
    0x00e00800: "Object_GetGlobalObjectAddress_00e00800",
    0x00e01390: "Runtime_EvaluateValue_00e01390",
    0x00d4b160: "Object_GetGlobalObjectAddress_00d4b160",
    0x00dccb00: "Object_GetGlobalObjectAddress_00dccb00",
    0x00dccb30: "Runtime_GetDAT01269be4Address",
    0x00dfd2d0: "Runtime_GetField0126c230Address",
    0x00dfddc0: "Object_GetGlobalObjectAddress_00dfddc0",
    0x00dfdde0: "Object_GetGlobalObjectAddress_00dfdde0",
    0x00d1f110: "Runtime_GetDAT01268838Address",
    0x00d1f130: "Runtime_GetUnk01268868Address",
    0x00d4be80: "Object_GetGlobalObjectAddress_00d4be80",
    0x00d6ade0: "Object_GetGlobalObjectAddress_00d6ade0",
    0x00da0610: "Runtime_GetUnk0126958cAddress",
    0x00da0730: "Runtime_GetDAT0126967cAddress",
    0x00de8750: "Runtime_GetDAT0126a378Address",
    0x00de8770: "Runtime_GetUnk126a3a8Address",
    0x00df64b0: "Runtime_GetDAT0126a478Address",
    0x00dfb260: "Object_GetGlobalObjectAddress_00dfb260",
    0x00dfb3c0: "Object_GetGlobalObjectAddress_00dfb3c0",
    0x00dfb510: "Runtime_GetDAT0126ad30Address",
    0x00dfb540: "Object_ComputeValue_00dfb540",
    0x00dfb880: "Object_GetGlobalObjectAddress_00dfb880",
    0x00dfb920: "Object_GetGlobalObjectAddress_00dfb920",
    0x00dfb940: "Object_GetGlobalObjectAddress_00dfb940",
    0x00dfba40: "Object_GetGlobalObjectAddress_00dfba40",
    0x00dfbb20: "Object_GetGlobalObjectAddress_00dfbb20",
    0x00dfbc10: "Runtime_GetGlobal0126B078Address",
    0x00dfbc50: "Runtime_GetDAT0126b0a8Address",
    0x00dfbe90: "Runtime_GetDAT0126b1f8Address",
    0x00dfbed0: "Runtime_GetDAT0126b258Address",
    0x00dfbf20: "Object_GetGlobalObjectAddress_00dfbf20",
    0x00dfc030: "Runtime_GetDAT0126b330Address",
    0x00dfc100: "Object_GetGlobalObjectAddress_00dfc100",
    0x00dfc220: "Object_GetGlobalObjectAddress_00dfc220",
    0x00dfc590: "Runtime_GetDAT0126b6a8Address",
    0x00dfc5d0: "Runtime_GetDAT0126b708Address",
    0x00dfc5f0: "Runtime_GetDAT0126b738Address",
    0x00dfc660: "Object_GetGlobalObjectAddress_00dfc660",
    0x00dfc760: "Object_GetGlobalObjectAddress_00dfc760",
    0x00dfcd70: "Runtime_GetDAT0126be70Address",
    0x00dfcdd0: "Runtime_GetDAT0126bed0Address",
    0x00dfcec0: "Object_GetGlobalObjectAddress_00dfcec0",
    0x00dfcef0: "Runtime_GetDAT0126bff0Address",
    0x00dfd0c0: "Object_GetGlobalObjectAddress_00dfd0c0",
    0x00dfd230: "Runtime_GetDAT0126c158Address",
    0x00dfd2a0: "Object_GetGlobalObjectAddress_00dfd2a0",
    0x00dfd2c0: "Object_GetGlobalObjectAddress_00dfd2c0",
    0x00dfd540: "Object_GetGlobalObjectAddress_00dfd540",
    0x00dfd560: "Object_GetGlobalObjectAddress_00dfd560",
    0x00dfd5f0: "Runtime_EvaluateValue_00dfd5f0",
    0x00dfd790: "Runtime_GetDAT0126c410Address",
    0x00dfda40: "Object_GetGlobalObjectAddress_00dfda40",
    0x00dfdaf0: "Runtime_GetDAT0126c578Address",
    0x00dfde00: "Object_GetGlobalObjectAddress_00dfde00",
    0x00dfde70: "Runtime_GetDAT0126c770Address",
    0x00dfde90: "Runtime_GetDAT0126c7a0Address",
    0x00dfdee0: "Object_GetGlobalObjectAddress_00dfdee0",
    0x00dfdf40: "Object_GetGlobalObjectAddress_00dfdf40",
    0x00dfe090: "Runtime_GetDAT0126c908Address",
    0x00dfe0e0: "Object_GetGlobalObjectAddress_00dfe0e0",
    0x00dfe140: "Object_GetGlobalObjectAddress_00dfe140",
    0x00dfe1f0: "Runtime_GetDAT0126cb18Address",
    0x00dfe460: "Object_GetGlobalObjectAddress_00dfe460",
    0x00dfe4f0: "Runtime_GetUnk0126ccb0Address",
    0x00dfe680: "Object_GetGlobalObjectAddress_00dfe680",
    0x00dfec40: "Object_GetGlobalObjectAddress_00dfec40",
    0x00dfec60: "Object_GetGlobalObjectAddress_00dfec60",
    0x00dfecc0: "Object_GetGlobalObjectAddress_00dfecc0",
    0x00dfed00: "Object_GetGlobalObjectAddress_00dfed00",
    0x00dfedf0: "Runtime_EvaluateValue_00dfedf0",
    0x00dfee90: "Runtime_GetDAT0126d0a0Address",
    0x00dfeed0: "Runtime_EvaluateValue_00dfeed0",
    0x00dfef10: "Runtime_GetDAT0126d130Address",
    0x00dff0c0: "Object_GetGlobalObjectAddress_00dff0c0",
    0x00dffc70: "Runtime_GetDAT0126d718Address",
    0x00dfffd0: "Runtime_GetTarget00dfffd0Address",
    0x00e00170: "Runtime_GetDAT0126da30Address",
    0x00e00940: "Object_GetGlobalObjectAddress_00e00940",
    0x00e00af0: "Runtime_GetDAT0126def8Address",
    0x00e00da0: "Object_GetGlobalObjectAddress_00e00da0",
    0x00e01520: "Object_GetGlobalObjectAddress_00e01520",
    0x00e01560: "Object_GetGlobalObjectAddress_00e01560",
    0x00e015a0: "Object_GetGlobalObjectAddress_00e015a0",
    0x00e01690: "Runtime_GetDAT0126e498Address",
    0x00e016d0: "Runtime_EvaluateValue_00e016d0",
    0x00e017e0: "Object_GetGlobalObjectAddress_00e017e0",
    0x00e02470: "Runtime_GetDAT0126e960Address",
    0x00e024b0: "Runtime_GetTarget00e024b0Address",
    0x00e02750: "Runtime_GetField0126eb58Address",
}

# These records still have address-based variable names in the shared map.
_UNNAMED = {
    0x0126a2b8, 0x0126a318, 0x0126a348,
    0x01268808, 0x0126902c,
    0x0126ca58, 0x0126ca88, 0x0126cab8, 0x0126cae8,
    0x0126a168, 0x0126bc90,
    0x0126961c, 0x012698bc, 0x012695ec, 0x01269ce8,
    0x0126979c, 0x0126982c, 0x0126985c, 0x0126988c, 0x0126994c, 0x0126a4a8,
    0x126e9f0,
    0x126ea80,
    0x126b528, 0x126c2a8,
    0x12695bc, 0x126a628, 0x126ee50,
    0x1268910, 0x1268d94, 0x12697cc, 0x12697fc, 0x126991c, 0x126997c, 0x12699ac,
    0x1269a54, 0x1269b84, 0x1269be4, 0x126c2d8, 0x126de68, 0x126e5b8, 0x126ee20,
}
SYMBOLS = {a: f'g_{a:08x}' if a in _UNNAMED else row[0] + 'Class' for a, row in RECORDS.items()}
_EXTERNAL = re.compile(
    r'(?m)^extern (?:"C" )?(?:const hkClass|int|char|unsigned char|void\*|CpuOpaque|GlobalObject(?:O2_00d472a0)?) ('
    + '|'.join(SYMBOLS.values()) + r');')
_GETTER = re.compile(r'(?m)^(extern "C" )?(?:void\*|int\*?|CpuOpaque\*|(?:unsigned )?char\*|GlobalObject(?:O2_00d472a0)?\*) ((?:__cdecl )?(?:'
                     + '|'.join(name for name in GETTERS.values() if name != 'Runtime_GetGlobalAddress')
                     + r')\((?:void)?\))')


def port_getters(source, path):
    if path.endswith(('/hkpaabbphantom.cpp', '/hkpcachingshapephantom.cpp', '/hkpsimpleshapephantom.cpp')):
        source = source.replace('extern const hkClassD1F6 DAT_0126902c;', 'extern hkClass g_0126902c;')
        source = source.replace('extern const hkClass DAT_0126902c;', 'extern hkClass g_0126902c;')
        source = source.replace('DAT_0126902c', 'g_0126902c')
        if path.endswith('/hkpcachingshapephantom.cpp'):
            a = source.index('void WritePhantomLists();')
            source = source[:a] + source[source.index('// @fnv 0x00d4d090', a):]
            source = source.replace('WritePhantomLists(this, collector,', 'hkpPhantom::calcContentStatistics(collector,')
        if path.endswith('/hkpsimpleshapephantom.cpp'):
            a = source.index('    // 0x00d07cf0 is the phantom listener')
            source = source[:a] + source[source.index('    void CollectStatistics(', a):]
            source = source.replace('WritePhantomLists(collector,', 'hkpPhantom::calcContentStatistics(collector,')
    if path.endswith('/hkpphantom.cpp'):
        source = '#include "fnv_win32_hk_world_stats.h"\n' + source
        source = source.replace('class PhArchive;\nstruct PhTag;\n', '')
        source = source.replace('    void WriteToStream(PhArchive*, PhTag*);\n', '')
        source = source.replace('    void WritePhantomLists(PhArchive*, int);\n', '')
        a = source.index('class PhArchive {')
        b = source.index('\n}', source.index('    int overlapCapacity =', a))
        source = source[:a] + '''extern hkClass g_01268808;
static_assert(offsetof(hkpPhantom, m_overlapListeners) == 0x8c);
static_assert(offsetof(hkpPhantom, m_phantomListeners) == 0x98);
static_assert(sizeof(hkpPhantom) == 0xa4);

// @fnv 0x00d07cf0
void hkpPhantom::calcContentStatistics(hkStatisticsCollector* collector, const hkClass*) const
{
    hkpWorldObject::calcContentStatistics(collector, &g_01268808);
    FnvHkStats::reportWorldArray(collector, "OvrlapLisPtr", m_overlapListeners);
    FnvHkStats::reportWorldArray(collector, "PhantmLisPtr", m_phantomListeners);''' + source[b:]
    if path.endswith(('/hkinspectprocess.cpp', '/hkinspectprocess_ehsc_noehsc_variant.cpp',
                      '/hkobjectcopier_gs_ehsc_nogs_noehsc_variant.cpp')):
        source = source.replace('DAT_0126cae8', 'g_0126cae8')
        return 'class hkClass;\n' + _EXTERNAL.sub(r'extern hkClass \1;', source)
    if path.endswith('/hkclassupdate.cpp'):
        start = source.index('struct TraverseNode\n')
        end = source.index('int __cdecl hkString_strCmp', start)
        source = source[:start] + '''struct TraverseNode;
extern hkClass g_0126ca58;
static const char DAT_010d27bc[] = "hkpConstraintInstance";
static void updateConstraintSubtype(hkClass* type)
{
    auto& member = const_cast<hkClassMember&>(type->GetDeclaredMember(2));
    const auto offset = g_0126ca58.getMember(4).m_offset;
    reinterpret_cast<unsigned char*>(&member)[offset] = hkClassMember::TYPE_STRUCT;
}
''' + source[end:]
        source = source.replace('node->FUN_00d46d40(), DAT_010d27bc',
                                'reinterpret_cast<hkClass*>(node)->getName(), DAT_010d27bc')
        start = source.index('            char* member = node->FUN_00d46f80(2);')
        end = source.index('        }', start)
        source = source[:start] + '            updateConstraintSubtype(reinterpret_cast<hkClass*>(node));\n' + source[end:]
        return '#include "hkClass.h"\n#include "hkClassMember.h"\n' + source
    if '/storageextendedmesh/hkpstorageextendedmeshshape' in path:
        source = source.replace('extern GlobalObjectO2_00d472a0 hkpNamedMeshMaterialClass, '
                                'hkpStorageExtendedMeshShapeMaterialClass;',
                                'extern hkClass hkpNamedMeshMaterialClass, hkpStorageExtendedMeshShapeMaterialClass;')
        return 'class hkClass;\n' + _EXTERNAL.sub(r'extern hkClass \1;', source)
    if not (path.startswith('src/staging/blk_00') or
            path.endswith(('/hkpmultisphereshape.cpp', '/hkpplaneshape.cpp',
                           '/hkphavoksnapshot_ehsc_noehsc_variant.cpp', '/hkstatisticsprocess.cpp'))):
        return source
    if path.startswith('src/staging/blk_00dc0000_o2'):
        source = source.replace('DAT_01269be4', 'g_01269be4')
    if path.startswith('src/staging/blk_00da0000_o2'):
        source = source.replace('g_unk0126961c', 'g_0126961c').replace('g_target_00da0a40', 'g_012698bc')
    if path.startswith('src/staging/blk_00de0000_o2'):
        source = re.sub(r'\bDAT_(0126ca(?:58|88|b8|e8))\b', r'g_\1', source)
        # DE8250 is not the namespaced E02530 getter of the same spelling.
        source = source.replace('GlobalObject* __cdecl Runtime_GetGlobalAddress()',
                                'hkClass* __cdecl Runtime_GetGlobalAddress()')
        source = source.replace('FUN_00de87c0_class hkpCenterOfMassChangerModifierConstraintAtomClass;',
                                'hkClass hkpCenterOfMassChangerModifierConstraintAtomClass;')
        source = source.replace('FUN_00de87c0_class* __cdecl Runtime_GetDAT0126a1f8Address(',
                                'hkClass* __cdecl Runtime_GetDAT0126a1f8Address(')
        source = source.replace('DAT_0126a168', 'g_0126a168').replace('DAT_0126bc90', 'g_0126bc90')
    if path.startswith(('src/staging/blk_00da0000_o2', 'src/staging/blk_00de0000_o2',
                        'src/staging/blk_00e00000_o2')):
        source = re.sub(r'\bDAT_(0126(?:95ec|979c|982c|985c|988c|994c|9ce8|a4a8|e9f0))\b', r'g_\1', source)
        source = source.replace('extern Data_0126e8d0 hkxLightClass;', 'extern hkClass hkxLightClass;')
        source = source.replace('Data_0126e8d0* __cdecl Runtime_GetDAT0126e8d0Address(',
                                'hkClass* __cdecl Runtime_GetDAT0126e8d0Address(')
    if path == 'src/staging/blk_00e00000_o2.cpp':
        source = source.replace('extern GlobalObject hkxAnimatedVectorClass;', '')
        source = source.replace('namespace fnv_00e02530 {',
                                'extern hkClass hkxAnimatedVectorClass;\nnamespace fnv_00e02530 {')
        source = source.replace('GlobalObject* __cdecl Runtime_GetGlobalAddress()',
                                'hkClass* __cdecl Runtime_GetGlobalAddress()')
    if path == 'src/staging/blk_00de0000_o2.cpp':
        # DFC240 is namespaced to isolate a local stand-in type. Its data is not.
        source = source.replace('extern GlobalObject hkpTyremarksWheelClass;', '')
        source = source.replace('namespace fnv_00dfc240 {',
                                'extern hkClass hkpTyremarksWheelClass;\nnamespace fnv_00dfc240 {')
    source, count = _EXTERNAL.subn(r'extern hkClass \1;', source)
    source, calls = _GETTER.subn(r'\1hkClass* \2', source)
    if count or calls:
        for addr, row in RECORDS.items():
            getter = row[6]
            if getter and GETTERS[getter] in source:
                value = '&' + SYMBOLS[addr]
                source = source.replace('return reinterpret_cast<int>(' + value + ');',
                                        'return ' + value + ';')
        source = 'class hkClass;\n' + source
    return source


def enum_tables():
    # A field can use an enum from a later class. Emit the shared tables
    # before all descriptors without adding any dynamic constructors.
    lines = []
    for addr, enums in ENUMS.items():
        stem = f'g_{addr:08x}'
        for i, (label, items) in enumerate(enums):
            lines.append(f'static char {stem}_enumName{i}[] = "{label}";')
            lines.append(f'static hkClassEnumItem {stem}_items{i}[] = {{')
            lines.extend(f'    {{{value}, "{item}"}},' for value, item in items)
            lines.append('};')
        lines.append(f'static hkClassEnum {stem}_enums[] = {{')
        for i, (_, items) in enumerate(enums):
            lines.append(f'    {{{stem}_enumName{i}, {{{stem}_items{i}, {len(items)}}}, nullptr, 0}},')
        lines.append('};')
    return '\n'.join(lines) + '\n'


def default_words(addr):
    """Build the signed member-offset prefix followed by the packed Win32 values."""
    members = RECORDS[addr][-1]
    offsets = [-1] * len(members)
    values = bytearray()
    pending = DEFAULTS[addr].copy()
    for i, (name, kind, *_) in enumerate(members):
        if name not in pending:
            continue
        offset, value = pending.pop(name)
        padding = offset - len(values) - 4 * len(members)
        if padding < 0 or padding > 15:
            raise ValueError(f'Invalid default placement: {name}')
        offsets[i] = offset
        values.extend(bytes(padding))
        fmt = {1: '?', 7: 'i', 8: 'I', 11: 'f', 12: '4f'}[kind]
        values.extend(struct.pack('<' + fmt, *(value if kind == 12 else (value,))))
    if pending:
        raise ValueError(f'Unknown defaults: {list(pending)}')
    values.extend(bytes(-len(values) % 4))
    return offsets + [word for word, in struct.iter_unpack('<i', values)]


def definition(addr):
    name, parent, size, interfaces, flags, version, _, members = RECORDS[addr]
    stem = f'g_{addr:08x}'
    ref = SYMBOLS.get(parent, f'g_{parent:08x}') if parent else None
    lines = [f'static char {stem}_name[] = "{name}";']
    extra = f', {stem}_enums, {len(ENUMS[addr])}' if addr in ENUMS else ''
    if addr in DEFAULTS:
        words = default_words(addr)
        lines.append(f'static int {stem}_defaults[] = {{')
        for i in range(0, len(words), 8):
            lines.append('    ' + ', '.join(map(str, words[i:i+8])) + ',')
        lines.append('};')
        extra = (extra or ', nullptr, 0') + f', {stem}_defaults'
    data = 'nullptr'
    if members:
        data = stem + '_members'
        for i, (label, *_) in enumerate(members):
            lines.append(f'static char {stem}_field{i}[] = "{label}";')
        lines.append(f'static hkClassMember {data}[] = {{')
        for i, (_, kind, sub, count, mode, offset, *target) in enumerate(members):
            nested = 'nullptr'
            if target:
                address, = target
                # hkReferencedObject, hkLocalFrame and hkWorldMemoryAvailableWatchDog.
                nested = '&' + (f'g_{address:08x}' if address in (0x1268748, 0x126964c, 0x126a2e8)
                                else SYMBOLS[address])
            enum = 'nullptr'
            if (addr, i) in MEMBER_ENUMS:
                owner, index = MEMBER_ENUMS[addr, i]
                if not 0 <= index < len(ENUMS[owner]):
                    raise ValueError('Review member enum: ' + label)
                enum = f'&g_{owner:08x}_enums[{index}]'
            lines.append(f'    {{{stem}_field{i}, {nested}, {enum}, {kind}, {sub}, '
                         f'{count}, {mode}, {offset}, nullptr}},')
        lines.append('};')
    ptr = '&' + ref if ref else 'nullptr'
    lines.append(f'hkClass {SYMBOLS[addr]} = makePlainDescriptor({stem}_name, {ptr}, {size}, '
                 f'{interfaces}, {data}, {len(members)}, {flags}, {version}{extra});')
    return '\n'.join(lines)


def plain_records(source, *, header):
    # Check the complete argument list before substituting a typed initializer.
    for addr, row in RECORDS.items():
        _, parent, size, interfaces, flags, version, _, members = row
        symbol = SYMBOLS[addr]
        if header:
            decl = 'extern GlobalObjectO2_00d472a0 ' + symbol + ';'
            if source.count(decl) != 1:
                raise ValueError('Review class declaration: ' + symbol)
            source = source.replace(decl, f'extern hkClass {symbol};')
            continue
        stem = f'g_{addr:08x}'
        null = '(const char*)0'
        args = [stem + '_arg0', stem + '_arg1' if parent else null, size, 0, interfaces,
                stem + '_arg5' if addr in ENUMS else null, len(ENUMS.get(addr, ())),
                stem + '_arg7' if members else null, len(members),
                stem + '_arg9' if addr in DEFAULTS else null, null, flags, version]
        start = source.index('GlobalObjectO2_00d472a0 ' + symbol + '(')
        end = source.index(');', start)
        text = source[source.index('(', start) + 1:end]
        if [token.strip() for token in text.split(',')] != list(map(str, args)):
            raise ValueError('Review reflection record: ' + symbol)
        source = source[:start] + definition(addr) + source[end + 2:]
    if not header:
        source = enum_tables() + source
    return source
