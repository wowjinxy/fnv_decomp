"""Bind both subtitle preferences and the actor's independent override bit."""
from x86_doors import block, edit
from x86_media_access import GLOBAL_HEADER
from x86_power import ACTOR

MENUS = 'src/fallout/interface/menus/'
START = MENUS + 'startmenu.cpp'
DIALOG = MENUS + 'dialogmenu.cpp'
HUD = MENUS + 'hudmainmenu_ctx_variant.cpp'
COMPANION = MENUS + 'companionwheelmenu.cpp'
CONTAINER = MENUS + 'containermenu.cpp'
CHARACTER = 'src/fallout/ai/character.cpp'
PACKAGE = 'src/fallout/ai/dialoguepackage.cpp'
MOBILE = 'src/fallout/ai/mobileobject.cpp'
REFERENCE = 'src/fallout_shared/tesobjectrefr.cpp'
HEADER = '#include "fnv_win32_subtitle_options.h"\n'
OLD = 'BSSoundHandle_BSSoundHandle_008c1bc0'
OVERRIDE = '::FnvSubtitle::ActorOverride'
GENERAL = {
    CHARACTER: 'Setting', PACKAGE: 'Setting', MOBILE: 'VoiceSetting',
    COMPANION: 'CInterface_757690', CONTAINER: 'BoolSetting539',
    REFERENCE: 'DlgBoolSetting',
}


def subtitle_options(s, path):
    if path == GLOBAL_HEADER:
        # x86_bool_settings removes the placeholder constructors. Retire
        # their declarations too, but leave the original key strings alone.
        for key in ('011d8928', '011d8934'):
            s = edit(s, f'extern GlobalObject_00709f00 g_{key};\n', '')
        return s
    if path == MENUS + 'dialogmenu_runtime.h':
        return edit(s, 'extern SettingT<INISettingCollection> DAT_011d8934;\n', '')
    if path == MENUS + 'companionwheelmenu_rtti_variant.cpp':
        return edit(s, 'extern CInterface_757690 DAT_011d8928;\n', '')
    if path == 'include/Actor.h':
        return edit(s, f'    bool {OLD}();\n', '')
    if path == ACTOR:
        # 008C1BC0 reads +140. Do not infer its meaning from the old
        # BSSoundHandle label, or rename other bits in the same word.
        s = block(s, 'bool __fastcall ' + OLD + '(int pObject)\n', 'namespace fnv_008c4090 {',
                  '''bool __fastcall FnvSubtitle::ActorOverride(const void* actor)
{
    static_assert(offsetof(Actor, iMajorCrimes) == 0x140);
    return (static_cast<const Actor*>(actor)->iMajorCrimes & 0x40000000u) != 0;
}

''')
        return HEADER + s
    if path == START:
        s = block(s, 'extern GlobalObject_00709f00 g_011d8934;\n', '// @fnv 0x007d1630', '')
        s = block(s, 'struct G1690\n', '// @fnv 0x007d1690', '')
        for old, key in (('reinterpret_cast<GlobalObject_00709f00_Compat*>(&g_011d8934)->', '011d8934'),
                         ('((G1690*)&g_011d8928)->', '011d8928')):
            s = edit(s, old + 'Setting_SetValueB(', f'*::g_{key}.Bool() = (')
            s = edit(s, old + 'GetBoolValue()', f'::g_{key}.GetBoolValue()')
        return HEADER + s
    if path == HUD:
        s = block(s, 'struct SubtitleSettingBool\n', 'extern TESObjectREFR* g_thePlayer;', '')
        s = edit(s, '*g_011d8928.Bool()', '*::g_011d8928.Bool()')
        return HEADER + edit(s, f'actor->{OLD}()', OVERRIDE + '(actor)')
    if path == DIALOG:
        s = edit(s, '*DAT_011d8934.Bool()', '*::g_011d8934.Bool()')
        return HEADER + edit(s, 'reinterpret_cast<ActorView*>(apSpeaker)->ShouldShowSubtitles()',
                             OVERRIDE + '(apSpeaker)')
    if path not in GENERAL:
        return s
    if path == PACKAGE:
        s = edit(s, 'extern Setting DAT_011e05ec, DAT_011d8928;', 'extern Setting DAT_011e05ec;')
    else:
        s = edit(s, f'extern {GENERAL[path]} DAT_011d8928;\n', '')
    count = 2 if path == REFERENCE else 1
    read = 'Bool' if path == CHARACTER else 'FUN_00408d60'
    s = edit(s, f'*DAT_011d8928.{read}()', '*::g_011d8928.Bool()', count)
    if path == CHARACTER:
        s = edit(s, '    bool Check();\n', '')
        s = edit(s, '|| Check())', '|| ' + OVERRIDE + '(this))')
    elif path == COMPANION:
        actor = 'reinterpret_cast<CompanionWheelMenu*>(this)->m_pRelatedCompanion'
        s = edit(s, f'{actor}->{OLD}()', f'{OVERRIDE}({actor})')
    else:
        s = edit(s, f'    bool {OLD}();\n', '')
        receiver, obj = {PACKAGE: ('actor18->', 'actor18'), CONTAINER: ('((ActorAccess539*)actor)->', 'actor')}.get(
            path, ('', 'this'))
        s = edit(s, f'{receiver}{OLD}()', f'{OVERRIDE}({obj})', count)
    return HEADER + s
