"""Validate the Win32 interface state checks at the verified PC call sites."""
import re

from x86_doors import edit

# Each PC routine gets the UI via 004B7210, then reads AL via 009373F0.
# 00703180 retains a local manager across the null check.
CHECKS = frozenset("""
007023c0 00702400 00702450 00702640 007027e0 00702810
00702840 00702870 007028b0 00703180 00703d50 00703da0
00704140 00704490 007046c0 007048c0 00704be0 00704f50
00705070 007050d0 007053f0 007058e0 00705990 007059d0
00705a00 00705a90 00705b30 00703e80 007053b0 00705b70
00704af0 00705420 00702960 00703000 007030c0 00703390
007043d0 00704420 00704690 00704f80 00704fc0 00705800
00705830 00705a60 00705ad0 00705d90 00706230 00706270
00703150 00703e10 00705cb0 00703080 007037e0 00703810
00705d10 00705d50 007024e0 00704170 00702c80 007056f0
""".split())


def interface_checks(text, path):
    if path != 'src/fallout/interface/interface.cpp':
        return text
    # Use the shared singleton instead of the scoped declarations for
    # these seven functions. Other _FUN_004b7210 receiver types are separate.
    for addr, calls in [('00703e80', 2), ('007053b0', 2), ('00705b70', 6), ('00703810', 3),
                        ('007024e0', 3), ('00702c80', 12), ('007056f0', 2)]:
        start = text.index(f'namespace fnv_{addr} {{')
        part = text[start:text.index(f'}}  // namespace fnv_{addr}', start)]
        if addr in ('007024e0', '00702c80', '007056f0'):
            decl = {'007024e0': 'void* __cdecl ', '00702c80': 'void* ', '007056f0': 'Modifier* __cdecl '}[addr]
            new = edit(part, decl + '_FUN_004b7210();\n', '')
            new = edit(new, '_FUN_004b7210()', '::InterfaceManager_GetSingleton()', calls)
            new = new.replace('reinterpret_cast<InterfaceManager*>(::InterfaceManager_GetSingleton())',
                              '::InterfaceManager_GetSingleton()')
        else:
            new = edit(part, 'InterfaceManager* InterfaceManager_GetSingleton();\n', '')
        text = edit(text, part, new)

    # Work on explicitly mapped functions, not on the name GetKey alone.
    sites = re.split(r'(?=// @fnv 0x[0-9a-f]{8}\b)', text)
    found = set()
    for i, body in enumerate(sites):
        addr = body[10:18]
        if addr not in CHECKS:
            continue
        receiver = 'pim' if addr == '00703180' else 'InterfaceManager_GetSingleton()'
        if addr in ('007024e0', '00702c80', '007056f0'):
            receiver = '::' + receiver
        matches = [f'reinterpret_cast<Modifier*>({receiver})->GetKey()', f'((Modifier*){receiver})->GetKey()']
        if addr == '007056f0':
            matches = [f'{receiver}->GetKey()']
        old, = [expr for expr in matches if expr in body]
        sites[i] = edit(body, old, receiver + '->bStateFlag0')
        found.add(addr)
    if found != CHECKS:
        raise ValueError(f'Interface state sites missing: {sorted(CHECKS - found)}')
    text = ''.join(sites)
    text = edit(text, 'return *reinterpret_cast<bool*>(this);', 'return bStateFlag0;')
    return text + '\nstatic_assert(offsetof(InterfaceManager, bStateFlag0) == 0);\n'
