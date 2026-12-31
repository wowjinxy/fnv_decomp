"""Win32 bhkWorld traversal and the 18 native callbacks at 011AFE88."""
import re

from x86_doors import block, edit

WORLD = 'src/staging/blk_00c60000_o2.cpp'
SETTER = 'src/staging/blk_00440000_od.cpp'
GLOBAL = 'src/fallout_shared/globalfunc.cpp'
DECL = 'src/fallout_shared/globalfunc_decls.h'
REMOVE = 'src/fallout_shared/globalfunc_o2_variant.cpp'
ACTOR = 'src/fallout/ai/actor_o2_variant.cpp'
MISSILE = 'src/fallout/ai/combat/missileprojectile_o2_variant.cpp'
CREATURE = 'src/fallout/ai/creature_o2_variant.cpp'
PROCESS = 'src/fallout/ai/middlehighprocess_o2_variant.cpp'
HEADER = '#include "fnv_win32_world_walk.h"\n'

# Addresses of the actual callback reads; the KillHavok slot lacked a DAT label.
READS = {ACTOR: (17,), MISSILE: (14,), CREATURE: (5,), PROCESS: (13,), REMOVE: (1,),
         WORLD: (0, 2, 3, 4, 6, 7, 8, 9, 10, 12, 15, 16)}


def use_table(text, path):
    for index in READS[path]:
        name = f'DAT_{0x011afe88 + 4 * index:08x}' if index != 4 else 'g_pfnC6A2E0Callback'
        pattern = rf'^extern [^\n;]*\b{name}\b[^\n;]*;\n'
        text, found = re.subn(pattern, '', text, flags=re.M)
        if found != (2 if index in (0, 8) else 1):
            raise ValueError(f'Unexpected bhkWorld declaration count for {name} in {path}')
        if index == 0:
            text = edit(text, 'DAT_011afe88[arData->m_iType]', 'FnvWorldWalk::handlers[arData->m_iType]')
        # Leave address annotations intact.
        text = re.sub(rf'^(?!\s*//)([^\n]*?)\b{name}\b', rf'\g<1>FnvWorldWalk::handlers[{index}]',
                      text, flags=re.M)
    return text


def walk_calls(text, path):
    # Replace the incompatible local prototypes, not similarly named functions.
    text, n = re.subn(r'^(?:extern "C" )?void (?:__cdecl )?(?:bhkWorld_DoObjectRec|SpawnHelperB3610)'
                      r'\([^;{}]*\);\n', '', text, flags=re.M)
    expected = 8 if path == WORLD else 1
    if n != expected:
        raise ValueError(f'{path}: expected {expected} collision declarations; found {n}')
    if path in (WORLD, CREATURE, MISSILE):
        text = edit(text, 'typedef void (*CollisionObjectCountCallback)(NiCollisionObject*, CollisionObjectCountContext*);\n', '')
    if path in (CREATURE, MISSILE, REMOVE, WORLD):
        text = shared_context(text)
    return text


def shared_context(text):
    start = text.index('struct CollisionObjectCountContext\n')
    return edit(text, text[start:text.index('};\n', start) + 3], HEADER)


def packet_call(text, obj, packet, callback, name='bhkWorld_DoObjectRec'):
    return edit(text, f'{name}({obj}, {packet}, {callback});',
                f'bhkWorld_DoObjectRec(reinterpret_cast<NiAVObject*>({obj}), '
                f'reinterpret_cast<CollisionObjectCountContext*>({packet}), {callback});')


def world_readers(text):
    text = block(text, 'struct S_00c68900_Node;\n', 'class Fnv68990Flagged\n',
                 '#include "fnv_win32_world_walk.inl"\n\n')
    text = block(text, 'struct C6A2E0Context\n', 'struct C6A2E0Properties\n', '')
    text = edit(text, 'C6A2E0Context ', 'CollisionObjectCountContext ', 3)
    text = edit(text, 'C6A2E0Callback callback = ', 'auto callback = ')
    text = edit(text, 'struct Handler;\n', '')
    text = edit(text, 'Handler* pkHandler = ', 'auto pkHandler = ')
    text = edit(text, 'void* g = FnvWorldWalk::', 'auto g = FnvWorldWalk::', 2)
    text = edit(text, 'int cb = (int)FnvWorldWalk::', 'auto cb = FnvWorldWalk::')
    for index in (12, 8):
        target = f'FnvWorldWalk::handlers[{index}]'
        text = edit(text, f'reinterpret_cast<CollisionObjectCountCallback>({target})', target)
    for obj, packet, target in (
            ('apObject', '&ctx[0]', 'g'), ('apObject', '&packet', 'FnvWorldWalk::handlers[3]'),
            ('apObject', '&kPacket', 'FnvWorldWalk::handlers[15]'), ('apObject', '&info', 'g'),
            ('apRoot', '&ctx', 'cb'), ('apObject', 'arData', 'pkHandler')):
        text = packet_call(text, obj, packet, target)
    text = packet_call(text, 'apRoot', '(FlagRequestB3610*)&frame',
                       'FnvWorldWalk::handlers[6]', 'SpawnHelperB3610')
    text = edit(text, 'reinterpret_cast<CollisionObjectCountContext*>((FlagRequestB3610*)&frame)',
                'reinterpret_cast<CollisionObjectCountContext*>(&frame)')
    for obj, args in [('apObject', '&kContext, FnvWorldWalk::handlers[4]'), ('object', '&context, callback')]:
        text = edit(text, f'bhkWorld_DoObjectRec({obj}, {args});',
                    f'bhkWorld_DoObjectRec(reinterpret_cast<NiAVObject*>({obj}), {args});')
    text = edit(text, 'void __cdecl bhkWorld_DoObjects(struct C69960Arg* apObject, void* arData);\n', '')
    text = edit(text, 'bhkWorld_DoObjects(apRoot, &ctx);',
                'sc68e90::bhkWorld_DoObjects(apRoot, reinterpret_cast<sc68e90::Event*>(&ctx));')
    return text + '\n#include "fnv_win32_world_handlers.inl"\n'


def world_walk(text, path):
    if path == SETTER:
        return block(text, 'extern int DAT_011afe88;', '// 00450B40, shared',
                     '''#include "fnv_win32_world_walk.h"

// @fnv 0x00450470
void FnvWorldWalk::SetHandler(unsigned index, CollisionObjectCountCallback callback)
{
    handlers[index] = callback;
}

''')
    if path in (GLOBAL, DECL):
        return shared_context(text)
    if path not in READS:
        return text
    text = walk_calls(use_table(text, path), path)
    if path == WORLD:
        return world_readers(text)
    if path == ACTOR:
        return HEADER + packet_call(text, 'apObject', '&ev', 'FnvWorldWalk::handlers[17]')
    if path == PROCESS:
        return HEADER + packet_call(text, 'apObject', '&kPacket', 'FnvWorldWalk::handlers[13]')
    if path == CREATURE:
        return edit(text, 'kContext.iValue = aeType;', 'kContext.iCount = aeType;')
    return text
