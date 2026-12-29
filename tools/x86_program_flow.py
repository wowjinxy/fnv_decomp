"""PC 0040FBE0: retail diagnostics and unrelated folded empty routines."""
import re

from x86_doors import edit


# Counts include already-bound startup and model-loader notifications.
CALLS = {
    'src/bsmenu/debugtext_ob1_variant.cpp': 1,
    'src/bsmenu/font.cpp': 1,
    'src/bsmenu/menu.cpp': 1,
    'src/fallout/ai/actor.cpp': 4,
    'src/fallout/ai/alarmpackage.cpp': 2,
    'src/fallout/ai/backuppackage.cpp': 2,
    'src/fallout/ai/baseprocess.cpp': 2,
    'src/fallout/ai/combat/projectile.cpp': 5,
    'src/fallout/ai/dialoguepackage.cpp': 2,
    'src/fallout/ai/highprocess.cpp': 4,
    'src/fallout/ai/lowprocess.cpp': 4,
    'src/fallout/ai/middlehighprocess.cpp': 4,
    'src/fallout/ai/playercharacter.cpp': 8,
    'src/fallout/ai/playercharacter_rtti2_variant.cpp': 4,
    'src/fallout/dialogue/conversation.cpp': 2,
    'src/fallout/dialogue/menutopic.cpp': 2,
    'src/fallout/interface/interface.cpp': 1,
    'src/fallout/interface/fovatseffectmanager_od_variant.cpp': 1,
    'src/fallout/interface/menus/hackingmenu.cpp': 1,
    'src/fallout/interface/menus/hudmainmenu.cpp': 1,
    'src/fallout/interface/menus/hudmainmenu_ctx_variant.cpp': 1,
    'src/fallout/interface/menus/messagemenu.cpp': 1,
    'src/fallout/interface/menus/repairservicesmenu.cpp': 1,
    'src/fallout/interface/menus/vatsmenu.cpp': 2,
    'src/fallout/magic/bounditemeffect.cpp': 4,
    'src/fallout/magic/magicballprojectile.cpp': 4,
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
    'src/fallout_shared/tesspelllist.cpp': 4,
    'src/staging/blk_004a0000_od.cpp': 2,
    'src/staging/blk_00540000_od.cpp': 2,
    'src/staging/blk_00ec0000_od.cpp': 1,
}

DECLARATION = re.compile(
    r'(?m)^(?:extern (?:"C" )?)?(?:void|int) (?:__cdecl )?ProgramFlow\([^()\n]*\);\n'
)


OTHER_NAMES = {
    'src/fallout/ai/alarmpackage.cpp': ('DebugPrint', 2),  # 009EBCA0
    'src/fallout/ai/playercharacter_rtti2_variant.cpp': ('SaveLog', 4),  # 00955620
    'src/fallout/interface/fovatseffectmanager_od_variant.cpp': ('VDebugPrint', 1),  # 0080049F
    'src/fallout/magic/magicballprojectile.cpp': ('SaveLog', 2),  # 008CE3B0
    'src/fallout_shared/tesspelllist.cpp': ('SaveSizeDebugPrint', 2),  # 0048D8F0
    'src/staging/blk_004a0000_od.cpp': ('B4A30Log', 2),  # 004B4A66, 004B4A99
}

FORMATS = {
    '01012cb0': 'SizeWithForm', '01012c78': 'Size',
    '010153a0': 'WriteWithForm', '0101536c': 'Write',
}


def oversized_block(text, path):
    # Each call pushes a source line, a file and then the same warning
    # string. Leave the other 005B5E40 call shapes in these units alone.
    if path == 'src/fallout/magic/magicballprojectile.cpp':
        text = edit(text, 'UNK_01015318, UNK_01085d58;', 'UNK_01085d58;')
    else:
        text, decls = re.subn(r'(?m)^[ \t]*extern (?:"C" )?(?:const )?char (?:DAT|UNK|str)_01015318(?:\[\])?;\n',
                              '', text)
        if decls != 1:
            raise ValueError(f'Unexpected save block format declaration in {path}')
    text, calls = re.subn(r'\b(?:Warning_005b5e40|FNV_Warning|Warn3|Warning)\('
                          r'(?:reinterpret_cast<const char\*>\(PlayerSaveStrings::|&)?(?:DAT|UNK|str)_01015318\)?,',
                          '::Warning(::SaveMessages::OversizedBlock,', text)
    if calls != (2 if path.endswith('/playercharacter_rtti2_variant.cpp') else 1) or '01015318' in text:
        raise ValueError(f'Unexpected save block warning in {path}')
    if path == 'src/fallout_shared/animation.cpp':
        text = edit(text, 'OversizedBlock, (unsigned int)&UNK_0101d930,', 'OversizedBlock, &UNK_0101d930,')
    if path == 'src/fallout/ai/highprocess.cpp':
        # 008D9942, 008F7AC1 and 008F7D62 also call 005B5E40 with text.
        text = edit(text, 'void __cdecl FNV_Warning(const char*);\n', '')
        text = edit(text, 'void Warning(const char* message);\n', '')
    return '#include "FnvWarning.h"\n' + text


def save_messages(text, path):
    if path == 'src/fallout_shared/tessaveloadgame.cpp':
        return '#include "fnv_save_messages.inl"\n' + text
    if path == 'src/fallout/magic/magicballprojectile.cpp':
        text = edit(text, 'UNK_0101536c, UNK_010153a0, UNK_01015318', 'UNK_01015318')
    if '01015318' in text:
        text = oversized_block(text, path)
    # Every selected occurrence pushes the array address just before
    # 0040FBE0. Some matching units declare a single character, others
    # an array. Do not rewrite any other arguments or drop their calls.
    symbol = r'(?:DAT|str|UNK)_(' + '|'.join(FORMATS) + ')'
    text = re.sub(r'(?m)^[ \t]*extern (?:"C" )?(?:const )?char ' + symbol + r'(?:\[\])?;\n', '', text)
    first = (r'ProgramFlow\((?:reinterpret_cast<const char\*>\(|\(const char\*\))?&?'
             r'(?:(?:PlayerSaveStrings|fnv_0048c2e0)::)?' + symbol + r'\)?(?=,| /\*)')
    text = re.sub(first, lambda m: 'ProgramFlow(::SaveMessages::' + FORMATS[m[1]], text)
    if re.search(symbol, text):
        raise ValueError(f'Unexpected save message use in {path}')
    return text


def startup_name(text, path):
    header = '#include "fnv_win32_startup_name.h"\n'
    if path == 'src/staging/blk_004a0000_od.cpp':
        text = edit(text, 'extern char g_acB4A30ComputerName[];', 'char FnvStartup::UserName[260]{};')
        text = edit(text, 'g_acB4A30ComputerName', 'FnvStartup::UserName', 2)
        text = edit(text, 'unsigned long ulSize = 260;\n    if (GetUserNameA(',
                    'unsigned long ulSize = sizeof(FnvStartup::UserName);\n    if (GetUserNameA(')
    elif path == 'src/fallout/ai/playercharacter.cpp':
        # 0094EE5D reads the first byte; 0094EE68 passes the very same buffer.
        text = edit(text, 'extern char xg_PlayerName[];\n', '')
        text = edit(text, 'xg_PlayerName', 'FnvStartup::UserName', 2)
    else:
        return text
    return header + text


def port_program_flow(text, path):
    if path not in CALLS:
        return text
    text = startup_name(text, path)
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
    if path in OTHER_NAMES:
        old, count = OTHER_NAMES[path]
        text = edit(text, old + '(', 'ProgramFlow(', count + 1)
    text, decls = DECLARATION.subn('', text)
    if path == 'src/fallout/interface/interface.cpp':
        # Both signatures really do return without examining arguments.
        text = edit(text, 'void __cdecl ProgramFlow()\n{}',
                    'void __cdecl ProgramFlow() {}\nvoid __cdecl ProgramFlow(const char*, ...) {}')
    for prefix in ('KillSupport', 'fnv_0090fa70', 'fnv_00689cb0', 'fnv_0048c2e0'):
        text = text.replace(prefix + '::ProgramFlow(', '::ProgramFlow(')
    text = save_messages(text, path)
    calls = len(re.findall(r'\bProgramFlow\(', text))
    if path == 'src/fallout/interface/interface.cpp':
        calls -= 2
    if not decls or calls != CALLS[path]:
        raise ValueError(f'{path}: unexpected ProgramFlow declarations/calls: {decls}/{calls}')
    return '#include "fnv_program_flow.h"\n' + text
