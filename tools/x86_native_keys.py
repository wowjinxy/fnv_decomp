"""Assign Win32 Gamebryo key and integer-extra-data operations to real providers."""
from x86_curve_owners import definition


KEYS = 'src/staging/blk_00a20000_o2'
KEY_VARIANTS = tuple(KEYS + suffix + '.cpp' for suffix in (
    '', '_decl_variant', '_ehsc_noehsc_variant', '_fpfast_variant', '_noehsc_variant',
))
COPY = 'src/staging/blk_00c60000_od'
COPY_VARIANTS = tuple(COPY + suffix + '.cpp' for suffix in (
    '', '_o2_gf_nood_variant', '_o2_nood_variant', '_o2_nood_variant_iso_variant',
    '_o2_nood_variant_rtm_variant', '_ob1_variant',
))
ARRAY_VARIANTS = tuple('src/staging/blk_004c0000_od_' + mode + '_variant.cpp'
                       for mode in ('ctx', 'decl', 'rtm'))


def native_keys(text, path):
    if path in ARRAY_VARIANTS:
        # The complete 004DCDF0 implementation stays in the main OD file.
        return text.replace(definition(text, '    unsigned int __thiscall FUN_004dcdf0_Class::GetElementOrZero('), '', 1)
    if path in COPY_VARIANTS:
        empty = definition(text, 'void __thiscall FUN_00a99870_Class::CopyMembers_00a99870(')
        if not empty.endswith('{}'):
            raise ValueError('Recheck extra data copy in ' + path)
        text = text.replace(empty, '', 1)
        text = text.replace(definition(text, 'struct FUN_00a99870_Class\n{') + ';', '', 1)
        if path == COPY + '.cpp':
            call = '((FUN_00a99870_Class*)this)->CopyMembers_00a99870(a, b);'
            if text.count(call) != 1:
                raise ValueError('Recheck BSWArray copy')
            text = '#include "NiIntegersExtraData.h"\n' + text.replace(call, '''reinterpret_cast<NiIntegersExtraData*>(this)->CopyMembers_00a99870(
        reinterpret_cast<NiIntegersExtraData*>(a), reinterpret_cast<void*>(b));''')
        return text
    if path not in KEY_VARIANTS:
        return text

    short = definition(text, '__declspec(noinline) void __cdecl NiTCBFloatKey_CalculateDVals(Key*')
    text = text.replace(short, '', 1)
    if path == KEYS + '_noehsc_variant.cpp':
        return text.replace(definition(text, 'struct ScalarKeyA2\n{') + ';',
                            '#include "fnv_win32_tcb_float.h"', 1)
    if path != KEYS + '.cpp':
        return text

    text = text.replace(definition(text, 'struct Key {') + ';', '#include "fnv_win32_tcb_float.h"', 1)
    text = text.replace(definition(text, 'struct FUN_00a2c6a0_Key {') + ';', '', 1)
    fill = definition(text, 'void __cdecl NiTCBFloatKey_FillDerivedVals(Key*')
    # The third argument passed by 00A2C890 is unused; PC steps by 0x1c.
    updated = fill.replace('unsigned int count)', 'unsigned int count, unsigned int)')
    updated = updated.replace('Key*', 'ScalarKeyA2*').replace('.v', '.value').replace('->v', '->value')
    updated = updated.replace('.t', '.time').replace('->t', '->time')
    text = text.replace(fill, updated, 1)
    calc = definition(text, 'void __cdecl NiTCBFloatKey_CalculateDVals(FUN_00a2c6a0_Key*')
    # These are the double precision literals in the PC read-only section.
    updated = calc.replace('FUN_00a2c6a0_Key*', 'ScalarKeyA2*')
    updated = updated.replace('DAT_01011588', '0.5').replace('DAT_01011590', '2.0')
    return text.replace(calc, updated, 1)
