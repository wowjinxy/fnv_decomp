"""PC 0040FBE0: retail diagnostics and unrelated folded empty routines."""
import re

from x86_doors import edit


# Counts include already-bound startup and model-loader notifications.
CALLS = {
    'src/bsmenu/debugtext_ob1_variant.cpp': 1,
    'src/bsmenu/font.cpp': 1,
    'src/bsmenu/menu.cpp': 1,
    'src/fallout/ai/actor.cpp': 4,
    'src/fallout/ai/backuppackage.cpp': 2,
    'src/fallout/ai/baseprocess.cpp': 2,
    'src/fallout/ai/combat/projectile.cpp': 5,
    'src/fallout/ai/dialoguepackage.cpp': 2,
    'src/fallout/ai/highprocess.cpp': 4,
    'src/fallout/ai/lowprocess.cpp': 4,
    'src/fallout/ai/middlehighprocess.cpp': 4,
    'src/fallout/ai/playercharacter.cpp': 8,
    'src/fallout/dialogue/conversation.cpp': 2,
    'src/fallout/dialogue/menutopic.cpp': 2,
    'src/fallout/interface/interface.cpp': 1,
    'src/fallout/interface/menus/hackingmenu.cpp': 1,
    'src/fallout/interface/menus/hudmainmenu.cpp': 1,
    'src/fallout/interface/menus/hudmainmenu_ctx_variant.cpp': 1,
    'src/fallout/interface/menus/messagemenu.cpp': 1,
    'src/fallout/interface/menus/repairservicesmenu.cpp': 1,
    'src/fallout/interface/menus/vatsmenu.cpp': 2,
    'src/fallout/magic/bounditemeffect.cpp': 4,
    'src/fallout/magic/magicballprojectile.cpp': 2,
    'src/fallout/misc/main.cpp': 20,
    'src/fallout_shared/animation.cpp': 6,
    'src/fallout_shared/bgsdecalmanager.cpp': 1,
    'src/fallout_shared/extradatalist.cpp': 2,
    'src/fallout_shared/extradatalist_rtti2_variant.cpp': 2,
    'src/fallout_shared/inventorychanges.cpp': 4,
    'src/fallout_shared/magic/effectsettingcollection.cpp': 2,
    'src/fallout_shared/modelloader.cpp': 18,
    'src/fallout_shared/package.cpp': 2,
    'src/fallout_shared/pathfinding/pathfind.cpp': 4,
    'src/fallout_shared/tempeffects/bstempeffectgeometrydecal.cpp': 4,
    'src/fallout_shared/tempeffects/bstempeffectparticle.cpp': 4,
    'src/fallout_shared/tes.cpp': 6,
    'src/fallout_shared/tesactorbase.cpp': 2,
    'src/fallout_shared/tesactorbasedata.cpp': 2,
    'src/fallout_shared/tesobjectcell.cpp': 2,
    'src/fallout_shared/tesobjectrefr.cpp': 4,
    'src/fallout_shared/tesquest.cpp': 2,
    'src/fallout_shared/tesreactionform.cpp': 4,
    'src/fallout_shared/tessaveloadgame.cpp': 2,
    'src/fallout_shared/tesscript.cpp': 4,
    'src/fallout_shared/tesscriptfunctions.cpp': 4,
    'src/fallout_shared/tesspelllist.cpp': 2,
    'src/staging/blk_00540000_od.cpp': 2,
    'src/staging/blk_00ec0000_od.cpp': 1,
}

DECLARATION = re.compile(
    r'(?m)^(?:extern (?:"C" )?)?(?:void|int) (?:__cdecl )?ProgramFlow\([^()\n]*\);\n'
)


def port_program_flow(text, path):
    if path not in CALLS:
        return text
    if path == 'src/fallout_shared/pathfinding/pathfind.cpp':
        # 006D5490 passes floats on the stack, not promoted varargs.
        for kind, name, count in (('FUN_006abbb0', 'TracePath', 3), ('RouteEdge', 'TraceEdge', 1)):
            signature = re.search(r'void __cdecl ProgramFlow\(' + kind + r'\*[^;]*\);', text)[0]
            text = edit(text, signature, 'static ' + signature[:-1].replace('ProgramFlow', name) + ' {}')
            arg = 'path8' if count == 3 else 'nextEdge20'
            text = edit(text, f'ProgramFlow({arg},', f'{name}({arg},', count)
        return text
    if path == 'src/staging/blk_00540000_od.cpp':
        # 00540860: trivial element destruction and construction, not messages.
        text = edit(text, 'void __cdecl ProgramFlow(int a, int b, Tag540 c);',
                    'static void __cdecl DestroyByteRange(int, int, Tag540) {}\n'
                    'static void __cdecl ConstructByteRange(int, int, Tag540) {}')
        text = edit(text, 'ProgramFlow(m0 + b,', 'DestroyByteRange(m0 + b,')
        return edit(text, 'ProgramFlow(m0 + m4,', 'ConstructByteRange(m0 + m4,')
    text, decls = DECLARATION.subn('', text)
    if path == 'src/fallout/interface/interface.cpp':
        # Both signatures really do return without examining arguments.
        text = edit(text, 'void __cdecl ProgramFlow()\n{}',
                    'void __cdecl ProgramFlow() {}\nvoid __cdecl ProgramFlow(const char*, ...) {}')
    for prefix in ('KillSupport', 'fnv_0090fa70', 'fnv_00689cb0', 'fnv_0048c2e0'):
        text = text.replace(prefix + '::ProgramFlow(', '::ProgramFlow(')
    if path == 'src/fallout/magic/magicballprojectile.cpp':
        for label in ('UNK_010153a0', 'UNK_0101536c'):
            text = edit(text, f'ProgramFlow(&{label},', f'ProgramFlow(reinterpret_cast<const char*>(&{label}),')
    calls = len(re.findall(r'\bProgramFlow\(', text))
    if path == 'src/fallout/interface/interface.cpp':
        calls -= 2
    if not decls or calls != CALLS[path]:
        raise ValueError(f'{path}: unexpected ProgramFlow declarations/calls: {decls}/{calls}')
    return '#include "fnv_program_flow.h"\n' + text
