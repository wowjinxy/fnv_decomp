"""Keep the mapped world entry points while compiling the six RTM routines."""
import hashlib

from x86_curve_owners import definition


OWNER = 'src/havok/physics/dynamics/world/hkpworld.cpp'
RTM = OWNER[:-4] + '_rtm_variant.cpp'
DEFAULTS = '__declspec(noinline) void __cdecl CallWithDefaults('
BATCH = 'void WorldHelper::hkpWorld_addPhantomBatch('
BATCH_PINS = {
    OWNER: '915dfc31b7d3fa8f5042e76b88d124ac664d8fafc6dd7db5c53601c32db57cb8',
    RTM: '7ce1521525c344b2ffc79bc5157b9ba21e942909bd3b195e211ddbf0f41457cf',
}


def world_owners(text, path):
    if path not in BATCH_PINS:
        return text
    # C954E0 dispatches through offsets 0x10 and 0x18, not 0x18 and 0x20.
    batch = definition(text, BATCH)
    if hashlib.sha256(batch.encode()).hexdigest() != BATCH_PINS[path]:
        raise ValueError(f'Recheck phantom batch: {path}')
    copies = [batch, definition(text, DEFAULTS)]
    for addr in ('00c98240', '00c98310', '00c98320', '00c98340'):
        name = 'Own_' + addr
        copies.extend((f'{name}::{name}() {{ }}', f'void {name}::key_fn() {{ }}',
                       f'{name}* make_{addr}() {{ static {name} o; return &o; }}'))
    for body in copies:
        if text.count(body) != 1:
            raise ValueError(f'Recheck world helper: {body[:60]}')
        if path == RTM:
            text = text.replace(body, '\n' * body.count('\n'), 1)
    return text
