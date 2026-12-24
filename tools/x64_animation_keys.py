"""Map the PC animation registry's 6x6 tables onto native-width function slots."""

from functools import lru_cache
import json
from pathlib import Path
import re

from x64_startup_objects import drop_functions

ROOT = Path(__file__).resolve().parents[1]
CORE = 'src/gamebryo2.2/corelibs/'
ANIM = CORE + 'nianimation/'
STAGING = 'src/staging/blk_00a20000_o2.cpp'
OWNER = 'src/generated/crt_callback_status_o2_variant.cpp'
FLOAT = ANIM + 'nifloatkey.cpp'
STEP = ANIM + 'nicontrollermanager.cpp'
SIGNATURE = re.compile(r'^\?(\w+)(?:@(\w+))?@@YAHXZ$')
OPERATIONS = ('Fill', 'Insert', 'Delete', 'Allocate', 'Copy', 'Save',
              'Equal', 'Derivative2', 'Derivative1', 'Interpolate', 'Curvature', 'Create')
SIZE = 0x11f3758
BASE = 0x11f3780
END = BASE + 36 * 4 * len(OPERATIONS)


# The upstream matching TU now defines these 13 registration guards, five
# key-size bytes and three Fill slots from its old extern declarations.
# The native Registry in fnv_native_scene_stream.cpp (animation_tracks.inl)
# already owns their storage and the rewritten initialization accesses it.
# Keep the definitions in the matching source; consume only this exact,
# zero-initialized owner trailer when emitting the native version.
OWNER_STORAGE_TRAILER = """
// ---- data these initializers set at startup: zero until they run, as in the original's .bss ----
unsigned char DAT_011f3655;  // 0x011f3655
char DAT_011f3656;  // 0x011f3656
char DAT_011f3668;  // 0x011f3668
bool FUN_00a28cb0_bRegistered;  // 0x011f3669
char DAT_011f367c;  // 0x011f367c
char DAT_011f367e;  // 0x011f367e
unsigned char DAT_011f3693;  // 0x011f3693
bool g_A2AD80Initialized;  // 0x011f3694
unsigned char DAT_011f3696;  // 0x011f3696
unsigned char DAT_011f3697;  // 0x011f3697
unsigned char DAT_011f3698;  // 0x011f3698
char DAT_011f369a;  // 0x011f369a
unsigned char DAT_011f369c;  // 0x011f369c
unsigned char DAT_011f3759;  // 0x011f3759
unsigned char DAT_011f375a;  // 0x011f375a
unsigned char DAT_011f375b;  // 0x011f375b
unsigned char DAT_011f375d;  // 0x011f375d
unsigned char DAT_011f375f;  // 0x011f375f
void* DAT_011f3788;  // 0x011f3788
void* DAT_011f378c;  // 0x011f378c
S_00a2d360_Fn DAT_011f3794;  // 0x011f3794
"""


def owner_storage_slots():
    return re.findall(r'(\w+);  // (0x[0-9a-f]+)', OWNER_STORAGE_TRAILER)


def reconcile_owner_storage(source, aliases):
    marker = OWNER_STORAGE_TRAILER.splitlines()[1]
    if source.count(marker) != 1 or not source.endswith(OWNER_STORAGE_TRAILER):
        raise ValueError('Unexpected animation registry storage definitions')
    for name, address in owner_storage_slots():
        va = int(address, 16)
        if va >= SIZE and aliases.get(name) != va:
            raise ValueError('Animation registry storage relocation changed: ' + name)
    return source[:-len(OWNER_STORAGE_TRAILER)]


@lru_cache(maxsize=1)
def bindings():
    """Translate the aliases using this checkout's relocation manifest, not a game binary."""
    units = json.loads((ROOT / 'build/units.json').read_bytes())['units']
    groups = {}
    procedures = {}
    aliases = {}
    for unit in units:
        path = unit['source']
        if path == OWNER:
            for name, address in owner_storage_slots():
                found = {va for symbol, va in unit['symbols'].items()
                         if symbol.startswith('?' + name + '@@')}
                if found != {address}:
                    raise ValueError('Animation registry owner relocation changed: ' + name)
        if path in (OWNER, FLOAT, STEP):
            for fn in unit['functions']:
                if match := SIGNATURE.match(fn['symbol']):
                    procedures[int(fn['address'], 16)] = (match[1], match[2])
        if path == 'src/generated/crt_callback_status.cpp':
            for key, value in unit['symbols'].items():
                if key.startswith('?InitializeRuntimeCallbackGroup'):
                    groups[key[1:].split('@')[0]] = int(value, 16)
        if not (path.startswith(CORE) or path in (OWNER, STAGING)):
            continue
        for symbol, address in unit['symbols'].items():
            va = int(address, 16)
            if not (SIZE <= va < SIZE + 36 or BASE <= va < END):
                continue
            key = symbol[1:].split('@')[0]
            if aliases.setdefault(key, va) != va:
                raise ValueError('Conflicting key table: ' + key)
    if len(groups) != 21 or not set(groups.values()) <= procedures.keys():
        raise ValueError('PC animation registration providers changed')
    return {name: procedures[va] for name, va in groups.items()}, aliases


def slot(address):
    op, offset = divmod(address - BASE, 36 * 4)
    if not 0 <= op < len(OPERATIONS) or offset % 4:
        raise ValueError(f'Invalid key table address {address:x}')
    return OPERATIONS[op], offset // 4


def store_slot(address, expression, index=''):
    if SIZE <= address < SIZE + 36:
        if address == SIZE + 16:
            expression = 'sizeof(FnvKeys::EulerKey)'
        return f'FnvKeys::registry.sizes[{address - SIZE}] = {expression};'
    op, offset = slot(address)
    value = re.sub(r'^(?:\((?:void\*|int)\))?&?', '', expression)
    value = 'nullptr' if value == '0' else f'reinterpret_cast<FnvKeys::Callback>(&{value})'
    i = index or str(offset)
    return f'FnvKeys::registry.functions[FnvKeys::{op}][{i}] = {value};'


def port_registration(source, path, aliases):
    # Different translation units declare the same row as 32-bit integers,
    # function pointers or void*. Keep the function declarations themselves.
    names = '|'.join(re.escape(n) for n in aliases if path != FLOAT or n != 'DAT_011f3c90')
    source = re.sub(r'(?m)^extern [^;{}\n]*\b(?:' + names + r')\b[^;{}\n]*;\n', '', source)
    source = source.replace('*(RuntimeCallbackFn volatile*)&DAT_011f3e0c', 'DAT_011f3e0c')
    def redirect(match):
        address = aliases[match[1]]
        if match[2]:
            address += int(match[2]) * (1 if address < BASE else 4)
        return '    ' + store_slot(address, match[3])
    source = re.sub(r'(?m)^    (' + names + r')(?:\[(\d+)\])? = ([^;\n]+);', redirect, source)
    if path == OWNER:
        # These slots take the same two retail targets, 00e7cd40 (int)
        # and 00a29680 (void), despite the multiple local prototype guesses.
        source = re.sub(r'(?m)^extern void (?:Ret0|Object_DoNothing)\(\w+\*\);\n', '', source)
        source = source.replace('void __cdecl Ret0();', 'int __cdecl Ret0();')
        source = source.replace('void __cdecl NiLinPosKey_Interpolate_RegisterKeyTableHandlers(int, int);',
            'namespace fnv_00a2aa50 { void NiLinPosKey_Interpolate_RegisterKeyTableHandlers(int, int); }')
        source = source.replace('    NiLinPosKey_Interpolate_RegisterKeyTableHandlers(1, 1);',
                                '    fnv_00a2aa50::NiLinPosKey_Interpolate_RegisterKeyTableHandlers(1, 1);')
        source = source.replace('extern "C" void __cdecl Object_SetKeyFunctionTables(int, int);', '')
        source = 'void Object_SetKeyFunctionTables(int, int);\n' + source
        for fn, index in (
            ('Object_ProcessAndReturnValue_00a2a720', 1), ('Object_ComputeValue_00a273a0', 2),
            ('Object_ComputeValue_00a2cb80', 3), ('Object_ComputeValue_00a2d360', 5),
            ('NiEulerRotKey_SaveToStream_FillMemory_00a2a110', 16),
        ):
            source = drop_functions(source, r'(?m)^int (?:__cdecl )?' + fn + r'\(\)\s*\{')
            source += f'\nint {fn}() {{ return FnvKeys::RegisterTrack({index}); }}\n'
    if path == STEP:
        fn = 'NiStepPosKey_InterpolateD1_RegisterSevenKeyHandlers'
        source = source.replace(f'void __cdecl {fn}(int, int);', f'namespace fnv_00a2d5b0 {{ void {fn}(int, int); }}')
        source = source.replace(f'    {fn}(1, 5);', f'    fnv_00a2d5b0::{fn}(1, 5);')
    # Each guard belongs to a single (content, interpolation) pair.
    guards = re.compile(r'(?m)^extern (?:bool|char|unsigned char) '
                        r'(DAT_011f36[0-9a-f]{2}|g_bA26E20Registered|g_A2AD80Initialized|FUN_00a28cb0_bRegistered);$')
    for guard in guards.findall(source):
        if path == OWNER and guard in ('DAT_011f3692', 'DAT_011f3655', 'DAT_011f3697',
                                        'DAT_011f369a', 'DAT_011f3690'):
            # Handled by the native RegisterTrack guard.
            source = re.sub(r'(?m)^extern [^\n]+ ' + guard + r';\n', '', source)
            continue
        where = source.index('if (' + guard)
        size = re.search(r'FnvKeys::registry.sizes\[(\d+)\]', source[where:])
        if not size:
            raise ValueError('No key size for ' + guard)
        source = re.sub(r'(?m)^extern [^\n]+ ' + guard + r';\n', '', source)
        source = source.replace('*(volatile char*)&' + guard + ' = 1;', guard + ' = true;')
        source = source.replace('memset(&' + guard + ', 1, 1);', guard + ' = true;')
        source = source.replace(guard, 'FnvKeys::registry.registered[' + size[1] + ']')
    return source


def port_setters(source, aliases):
    source = source.replace('void __cdecl NiBoolKey_Equal();', '')
    # The three reconstructed helpers compute a byte offset using x86
    # pointer size. Use the very same expression as a native array index.
    source = re.sub(r'(?m)^(    (?:unsigned )?int (?:idx|iVar1) = \([^;]+? \* 6\)) \* 4;'
                    r'(?=\s+\*\(void\*\*\)\()', r'\1;', source)
    source = re.sub(r'\*\(void\*\*\)\(\((?:char\*|int)\)&(DAT_011f3\w+) \+ (\w+)\) = (.*?);',
                    lambda m: store_slot(aliases[m[1]], m[3], m[2]), source)
    source = re.sub(r'(?:KeyTables::(DAT_011f3\w+)|(g_akA291F0\w+))\[(\w+)\]\[(\w+)\] = (.*?);',
                    lambda m: store_slot(aliases[m[1] or m[2]], m[5], m[3] + ' * 6 + ' + m[4]), source)
    source = re.sub(r'(?m)^extern (?:(?:unsigned )?int DAT_011f3[789a-d]\w;|KeyFn DAT_011f3\w+\[\]\[6\];'
                    r'|A291F0Func g_akA291F0\w+\[6\]\[6\];)\n', '', source)
    return source


def port_readers(source, aliases, deduplicate):
    # Preserve the consumer's exact function type at each call site. A view
    # starts at the corresponding row, not at a byte offset in a 32-bit array.
    seen = set()
    def view(match):
        name = match['name']
        if name not in aliases:
            return match[0]
        if deduplicate and name in seen:
            return ''
        seen.add(name)
        address = aliases[name]
        if address < BASE:
            return f'static auto* const {name} = FnvKeys::registry.sizes + {address - SIZE};'
        op, start = slot(address)
        fn = (match['prefix'].rstrip() + match['suffix']).strip()
        return f'static constexpr FnvKeys::View<{fn}> {name}{{FnvKeys::{op}, {start}}};'
    return re.sub(r'(?m)^[ \t]*extern (?:"C" )?(?P<prefix>[^;\n]+?)(?P<name>\b\w+)'
                  r'\[(?:NiAnimationKey::NUMKEYTYPES)?\](?P<suffix>[^;\n]*);', view, source)


def port_animation_sdm(source):
    # PC init matches shutdown in order, including aliases such as NiVisData.
    # Reuse the same 71 class strings and the same initialized flag both ways.
    slots = re.findall(r'^static const char (s_sz\d+)\[\] = "([^"]+)";', source, re.M)
    calls = re.findall(r'^        FUN_00a64900\((DAT_\w+), (\w+)\);', source, re.M)
    if len(slots) != 71 or len(calls) != len(slots):
        raise ValueError('Unexpected NiAnimationSDM class list')
    source = source.replace('extern bool DAT_011f369d;', '').replace(
        'extern bool g_bInitialized_011f369d;', 'static bool g_bInitialized_011f369d;')
    source = source.replace('DAT_011f369d', 'g_bInitialized_011f369d')
    for (slot_name, name), (address, factory) in zip(slots, calls):
        if factory == 'CreateNiFloatData':
            if name != 'NiFloatData':
                raise ValueError('Unexpected NiFloatData factory')
            call = f'NiStream::RegisterObjectLoader({slot_name}, NiFloatData::CreateObject);'
        else:
            call = f'FUN_00a64900({slot_name}, {factory});'
        source = source.replace(f'FUN_00a64900({address}, {factory});', call)
    return '#include "NiStream.h"\n#include "NiFloatData.h"\n' + source.replace('void CreateNiFloatData();', '')


def port_float_unit(source):
    # Native implementations in fnv_native_animation_tracks.inl replace the
    # vtable writes, packed stream views and raw allocation. Retain range,
    # SetAnim, viewer strings and GetSequenceData in the original unit.
    def omit(start, end):
        nonlocal source
        pos = source.index(start)
        source = source[:pos] + source[source.index(end, pos):]
    omit('// @fnv 0x00a3cdc0', 'void __cdecl NiAnimationKey_GuaranteeKeyAtStartAndEnd')
    omit('namespace fnv_00a3cd00 {', 'struct GlobalObjectO2_00a7b610')
    omit('struct WriteStream', 'extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement')
    return source[:source.index('typedef bool(__cdecl* FUN_00a3cd40_KeyCmp)')]


def port_keys(source, path):
    if path == 'include/NiFloatData.h':
        return source.replace(
            '    NiFloatData();', '''    NiFloatData();
    ~NiFloatData() override;
    static NiObject* CreateObject();
    const NiRTTI* GetRTTI() const override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;''')
    if path == ANIM + 'nianimationsdm.cpp':
        return port_animation_sdm(source)
    if path == ANIM + 'nifloatdata.cpp':
        source = port_float_unit(source)
    if path in (ANIM + 'nifloatdata_h_unit.cpp', ANIM + 'niflipcontroller.cpp',
                'src/staging/blk_00a40000_o2_noehsc_variant.cpp'):
        return drop_functions(source, r'(?m)^(?:__declspec\(nothrow\) )?(?:inline )?NiFloatData::NiFloatData\(\)[^{};]*\{')
    # The registry now owns the Euler/key array operations. These legacy
    # allocations used a 72-byte element and a four-byte array cookie.
    if path == 'src/staging/blk_00a20000_o2_ehsc_noehsc_variant.cpp':
        return drop_functions(source, r'(?m)^LoadKey48\* __cdecl NiEulerRotKey_CreateFromStream\([^{]+\{')
    if path == 'src/staging/blk_00a20000_o2_noehsc_variant.cpp':
        return drop_functions(source, r'(?m)^Elem48\* __cdecl NiEulerRotKey_CreateArray\([^{]+\{')
    if not (path.startswith((ANIM, CORE + 'niparticle/')) or path in (STAGING, OWNER)):
        return source
    if not any(s in source for s in ('011f3', 'g_apfn', 'DAT_41890871')):
        return source
    _, aliases = bindings()
    if path == OWNER:
        source = reconcile_owner_storage(source, aliases)
    if path in (OWNER, STEP, FLOAT):
        source = port_registration(source, path, aliases)
    if path == OWNER:
        for name, _ in owner_storage_slots():
            if re.search(r'\b' + re.escape(name) + r'\b', source):
                raise ValueError('Unmapped animation registry storage: ' + name)
    if path == STAGING:
        source = drop_functions(source, r'(?m)^(?:void|bool) (?:__cdecl )?(?:NiEulerRotKey_(?:SaveToStream|'
                                r'LoadBinary|Insert|Equal|Copy|FillDerivedVals)|Runtime_ProcessEntries_00a29b10|'
                                r'A29F00KeyData::NiEulerRotKey_RegisterSupportedFunctions)\([^;{}]+\)\s*\{')
        source = port_setters(source, aliases)
    result = port_readers(source, aliases, path.endswith(('/nipsysemitterctlrdata.cpp', '/nirotdata.cpp')))
    if result != source or path in (OWNER, STEP, FLOAT, STAGING):
        return '#include "fnv_animation_keys.h"\n' + result
    return result
