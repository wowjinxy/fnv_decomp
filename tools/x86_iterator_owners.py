"""Share Win32 iterator helpers without removing the CTX constructor."""
import hashlib

from x86_curve_owners import definition


OWNER = 'src/staging/blk_00640000_od.cpp'
CTX = OWNER[:-4] + '_ctx_variant.cpp'
FUNCTIONS = (
    'Range_ProcessWithMoveCategory_0064e3f0',
    'Array_AllocateElements16Checked',
    'Range_ForwardWithCategoryAndFlags_0064e630',
    'Object_DispatchIteratorRange_0064e6c0',
    'Object_DispatchIteratorRange_0064e920',
    'Array_AllocateElements60Checked',
    'Object_DispatchIteratorRange_0065fde0',
    'Object_DispatchIteratorRange_0064e380',
)
METHODS = (
    'FUN_0065c8f0::FUN_0065c8f0(',
    'FUN_0065d3a0::FUN_0065d3a0(',
    'void CF_0081c630::Init(',
    'void GlobalObject_00869f00::Clear(',
)


def copies(text):
    # These C-linkage routines also have forward declarations and C++
    # overloads. Match only the audited definitions with bodies.
    lines = [line for line in text.splitlines() if line.startswith('extern "C" ')
             and not line.endswith(';')]
    for name in FUNCTIONS:
        sig, = [line for line in lines if ' ' + name + '(' in line]
        yield definition(text, sig + '\n{')
    for sig in METHODS:
        yield definition(text, sig)


PINS = {
    OWNER: '193ac0a455eb621032384481e3d67c72cb46d713d938744a9a55953f580490bb',
    CTX: '76b1b5b7eb1135e57c041cd352e56a7203775197eff4e7fe1a2eb1b331d28c34',
}


def iterator_owners(text, path):
    if path not in PINS:
        return text
    bodies = list(copies(text))
    if hashlib.sha256('\n'.join(bodies).encode()).hexdigest() != PINS[path]:
        raise ValueError(f'Recheck iterator ownership: {path}')
    if path == CTX:
        for body in bodies:
            declaration = body.split('\n', 1)[0] + ';' if body.startswith('extern "C" ') else ''
            text = text.replace(body, declaration + '\n' * body.count('\n'), 1)
    return text
