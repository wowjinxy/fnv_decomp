"""Win32 00406D30 forwards (destination, capacity, source) to CRT 00EC65A6."""
import re

from x86_doors import edit


# Only callers verified in both the Win32 objects and PC instruction ranges.
# Each record is (local name, declaration count, call count).
COPIES = {
    'src/fallout/interface/menus/startmenu.cpp': (('FUN_00406d30', 1, 1),),
    'src/bsmenu/tile.cpp': (('strcpy_s', 1, 7),),
    'src/fallout/ai/actor.cpp': (('fnv_strcpy_s', 1, 1), ('strcpy_s', 1, 1),),
    'src/fallout/ai/combat/combatprocedureattackmelee.cpp': (('FUN_00406d30', 1, 1),),
    'src/fallout/ai/mobileobject.cpp': (('CopyVoicePath', 1, 1), ('FUN_00406d30', 1, 1),),
    'src/fallout/ai/playercharacter.cpp': (('xStrcpy', 1, 3),),
    'src/fallout/audio/falloutradio.cpp': (('FUN_00406d30', 2, 4),),
    'src/fallout/interface/interface.cpp': (('CopyInterfaceString', 1, 5), ('FUN_00406d30', 2, 15),),
    'src/fallout/interface/interfacemanager.cpp': (('FUN_00406d30', 1, 1),),
    'src/fallout/interface/listbox.cpp': (('strcpy_s', 1, 1),),
    'src/fallout/interface/menus/bartermenu.cpp': (('FUN_00406d30', 1, 1),),
    'src/fallout/interface/menus/blackjackmenu.cpp': (('strcpy_s', 2, 5),),
    'src/fallout/interface/menus/caravanmenu.cpp': (('CopyCaravanString', 3, 14),),
    'src/fallout/interface/menus/containermenu.cpp': (('FUN_00406d30', 1, 6),),
    'src/fallout/interface/menus/creditsmenu.cpp': (('FUN_00406d30', 1, 1),),
    'src/fallout/interface/menus/hudmainmenu.cpp': (('FUN_00406d30', 2, 4), ('xStrcpy', 1, 1), ('xstrcpy_s', 1, 7),),
    'src/fallout/interface/menus/hudmainmenu_ctx_variant.cpp': (('FUN_00406d30', 1, 1),),
    'src/fallout/interface/menus/inventorymenu.cpp': (('FUN_00406d30', 1, 1),),
    # The variant's Menu::UpdateItemDisplay is the same 00780FF0 body (call at 00781473).
    'src/fallout/interface/menus/inventorymenu_rtti_variant.cpp': (('FUN_00406d30', 2, 2),),
    'src/fallout/interface/menus/levelupmenu.cpp': (('strcpy_s', 1, 2),),
    'src/fallout/interface/menus/mapmenu.cpp': (('CopyMapWaveText', 1, 3),),
    'src/fallout/interface/menus/messagemenu.cpp': (('FUN_00406d30', 2, 8),),
    'src/fallout/interface/menus/repairmenu.cpp': (('CopyPreview', 1, 1),),
    'src/fallout/interface/menus/repairservicesmenu.cpp': (('RepairCopyString', 1, 2),),
    'src/fallout/interface/menus/roulettemenu.cpp': (('FUN_00406d30', 2, 5), ('strcpy_s', 1, 2),),
    'src/fallout/interface/menus/sleepwaitmenu.cpp': (('FUN_00406d30', 1, 2),),
    'src/fallout/interface/menus/traitmenu.cpp': (('GameStrcpyS', 1, 2),),
    'src/fallout/interface/menus/vatsmenu.cpp': (('FUN_00406d30', 1, 8),),
    'src/fallout/misc/saveload/bgssaveloadheader.cpp': (('FUN_00406d30', 1, 1),),
    'src/fallout/misc/saveload/bgssaveloadmanager.cpp': (('StrCpyS851', 1, 2), ('strcpy_s', 1, 1),),
    'src/fallout/misc/saveload/bgssaveloadstructs.cpp': (('GameStrcpy', 1, 1), ('xStrcpy', 1, 8),),
    'src/fallout_shared/animation.cpp': (('strcpy_s', 1, 1),),
    'src/fallout_shared/bgsequiptype_decl_variant.cpp': (('FUN_00406d30', 1, 2),),
    'src/fallout_shared/bgsragdoll.cpp': (('Copy', 1, 1),),
    'src/fallout_shared/bgssceneinfo.cpp': (('FUN_00406d30', 1, 1),),
    'src/fallout_shared/bgstextureset.cpp': (('FUN_00406d30', 1, 1),),
    'src/fallout_shared/extradataobjects.cpp': (('CopyBoundedString', 1, 1),),
    'src/fallout_shared/facegen/bsfacegenmanager.cpp': (('CopyStringChecked', 1, 7),),
    'src/fallout_shared/facegen/bsfacegenmodel.cpp': (('strcpy_s', 1, 1),),
    'src/fallout_shared/magic/effectitemlist.cpp': (('CopyText', 1, 1),),
    'src/fallout_shared/magic/magicitem.cpp': (('FUN_00406d30', 1, 1),),
    'src/fallout_shared/modelloader.cpp': (('FUN_00406d30', 4, 4), ('ModelLoaderStrcpyS', 2, 13),),
    'src/fallout_shared/speedtree/bstreemodel.cpp': (('CopyTreeString', 3, 5),),
    'src/fallout_shared/tesammoeffect.cpp': (('strcpy_s', 1, 9),),
    'src/fallout_shared/tesanimgroup.cpp': (('strcpy_s', 1, 2),),
    'src/fallout_shared/tesdatahandler.cpp': (('strcpy_s', 2, 2),),
    'src/fallout_shared/tesmodellist.cpp': (('FUN_00406d30', 1, 1),),
    'src/fallout_shared/tesobjectrefr.cpp': (('FUN_00406d30', 4, 16),),
    'src/fallout_shared/tesrace.cpp': (('strcpy_s', 1, 1),),
    'src/fallout_shared/tessaveloadgame.cpp': (('FUN_00406d30', 5, 8), ('strcpy_s', 2, 13),),
    'src/fallout_shared/tesscriptcompiler.cpp': (('FUN_00406d30', 1, 1), ('strcpy_s', 2, 2),),
    'src/fallout_shared/tesscriptcompiler_ctx_variant.cpp': (('FUN_00406d30', 1, 1),),
    'src/fallout_shared/tesscriptfunctions.cpp': (('FUN_00406d30', 2, 5), ('strcpy_s', 1, 2),),
    'src/havok/unplaced/havokstream.cpp': (('FUN_00406d30', 1, 3),),
    'src/staging/blk_00440000_od.cpp': (('FUN_00406d30', 1, 1),),
    'src/staging/blk_00460000_od.cpp': (('xStrcpy', 1, 1),),
    'src/staging/blk_004c0000_od.cpp': (('FUN_00406d30', 1, 1),),
    'src/staging/blk_00760000_od.cpp': (('strcpy_s', 1, 3),),
    'src/staging/blk_00840000_od.cpp': (('strcpy_s', 1, 1),),
    'src/staging/blk_00860000_od.cpp': (('FUN_00406d30', 1, 1),),
}


APPENDS = {
    # Init (007CBAF0) and FileEnumerator (00851330) are mapped in the alternate unit.
    'src/fallout/interface/menus/startmenu.cpp': (('FUN_00406d50', 2, 5),),
    'src/fallout/ai/playercharacter.cpp': (('TravelAppend', 1, 1),),
    'src/fallout/audio/falloutradio.cpp': (('FUN_00406d50', 1, 2),),
    'src/fallout/interface/interface.cpp': (('strcat_s', 1, 1),),
    'src/fallout/interface/interfacemanager.cpp': (('FUN_00406d50', 1, 4),),
    'src/fallout/interface/listbox.cpp': (('strcat_s', 1, 1),),
    'src/fallout/interface/menuconsole.cpp': (('strcat_s', 0, 2),),
    'src/fallout/interface/menus/chargenmenu.cpp': (('FNV_strcat_s', 1, 1),),
    'src/fallout/interface/menus/containermenu.cpp': (('FUN_00406d50', 1, 1),),
    'src/fallout/interface/menus/creditsmenu.cpp': (('FUN_00406d50', 1, 6),),
    'src/fallout/interface/menus/dialogmenu.cpp': (('ConcatDialogText', 0, 1),),
    'src/fallout/interface/menus/hudmainmenu.cpp': (('xStrcat', 1, 1), ('xstrcat_s', 1, 3),),
    'src/fallout/interface/menus/inventorymenu.cpp': (('FUN_00406d50', 1, 1),),
    'src/fallout/interface/menus/inventorymenu_rtti_variant.cpp': (('FUN_00406d50', 2, 2),),
    'src/fallout/interface/menus/lockpickmenu.cpp': (('FUN_00406d50', 1, 1),),
    'src/fallout/interface/menus/repairmenu.cpp': (('AppendPreview', 1, 1),),
    'src/fallout/interface/menus/repairservicesmenu.cpp': (('RepairAppendString', 1, 1),),
    'src/fallout/interface/menus/vatsmenu.cpp': (('FUN_00406d50', 1, 14),),
    'src/fallout/misc/saveload/bgssaveloadheader.cpp': (('FUN_00406d50', 1, 3),),
    'src/fallout/misc/saveload/bgssaveloadmanager.cpp': (('strcat_s', 1, 6),),
    'src/fallout/misc/saveload/bgssaveloadstructs.cpp': (('GameStrcat', 1, 1), ('xStrcat', 1, 2),),
    'src/fallout_shared/bgsequiptype_decl_variant.cpp': (('FUN_00406d50', 1, 3),),
    'src/fallout_shared/bgsperk.cpp': (('AppendPerkDescription', 1, 9),),
    'src/fallout_shared/bgssceneinfo.cpp': (('FUN_00406d50', 1, 1),),
    'src/fallout_shared/facegen/bsfacegenmanager.cpp': (('AppendStringChecked', 1, 4),),
    'src/fallout_shared/facegen/bsfacegenmodel.cpp': (('strcat_s', 1, 1),),
    'src/fallout_shared/magic/effectitemlist.cpp': (('strcat_s', 1, 5),),
    'src/fallout_shared/magic/magicitem.cpp': (('AppendModelPath', 1, 12),),
    'src/fallout_shared/modelloader.cpp': (('FUN_00406d50', 2, 2), ('ModelLoaderStrcatS', 3, 5),),
    'src/fallout_shared/pathfinding/pathinglocation.cpp': (('FUN_00406d50', 1, 3),),
    'src/fallout_shared/speedtree/bstreemodel.cpp': (('AppendTreeString', 3, 5),),
    'src/fallout_shared/tesammo.cpp': (('FUN_00406d50', 1, 3),),
    'src/fallout_shared/tesobjectrefr.cpp': (('FUN_00406d50', 1, 3),),
    'src/fallout_shared/tesrace.cpp': (('strcat_s', 0, 6),),
    'src/fallout_shared/tessaveloadgame.cpp': (('FUN_00406d50', 2, 276), ('strcat_s', 1, 5),),
    'src/fallout_shared/tesscriptfunctions.cpp': (('strcat_s', 3, 5),),
    'src/havok/unplaced/havokstream.cpp': (('FUN_00406d50', 1, 5), ('strcat_s', 1, 3),),
    'src/staging/blk_00440000_od.cpp': (('FUN_00406d50', 1, 1),),
    'src/staging/blk_004c0000_od.cpp': (('FUN_00406d50', 1, 2),),
    'src/staging/blk_004c0000_od_ctx_variant.cpp': (('FUN_00406d50', 2, 2),),
    'src/staging/blk_00600000_od.cpp': (('FUN_00406d50', 1, 9),),
    'src/unmapped/debugtextactor.cpp': (('FUN_00406d50', 1, 1),),
    'src/unmapped/debugtextmanager.cpp': (('FUN_00406d50', 1, 2),),
    'src/unmapped/debugtextmedia.cpp': (('FUN_00406d50', 1, 3),),
}


def bounded_copy(s, path):
    if path == 'src/fallout_shared/tesrace_types.h':
        return edit(s, 'int __cdecl strcat_s(char*, size_t, const char*);\n', '')
    if path in APPENDS:
        s = _bind(s, path, APPENDS[path], 'strcat_s')  # 00406D50 -> 00EC6BD2
    if path not in COPIES:
        return s
    if path == 'src/fallout_shared/magic/magicitem.cpp':
        # TESFile brings in the SDK. Make its ULARGE_INTEGER union visible
        # before layout_support.h considers forward-declaring it as a class.
        s = '#define NOMINMAX\n#include <windows.h>\n' + s
        # This file has only a method view of Model. The model loader already
        # emits these three specializations with the real object count layout.
        s = edit(s, 'class KFModel;', '''template<> NiPointer<Model>::NiPointer(Model*);
template<> NiPointer<Model>::~NiPointer();
template<> NiPointer<Model>::operator Model*() const;
class KFModel;''')
    return _bind(s, path, COPIES[path], 'strcpy_s')


def _bind(s, path, records, crt):
    for name, declarations, calls in records:
        lo, hi = 0, len(s)
        qualifier = r'(?:\w+::)?'
        if name == 'strcpy_s':
            # Do not redirect the ordinary CRT calls in these files.
            if path == 'src/bsmenu/tile.cpp':
                qualifier = 'tile_crt::'
            elif path in ('src/fallout/ai/actor.cpp', 'src/fallout_shared/animation.cpp'):
                ns = 'fnv_00887d00' if path.endswith('/actor.cpp') else 'fnv_0048f220'
                lo = s.index('namespace ' + ns + ' {')
                hi = s.index('}  // namespace ' + ns, lo)
        elif name == 'Copy':
            qualifier = 'RagdollStrings::'  # PoseMatching_DATA::Copy is unrelated.
        elif name == 'FUN_00406d30':
            if path.endswith('/tesscriptfunctions.cpp'):
                hi = s.index('namespace fnv_005c5a70 {')  # Separate varargs prototype.
        body = s[lo:hi]
        decl = (r'(?m)^ *(?:namespace \w+ \{ )?(?:extern )?(?:void|int) (?:__cdecl )?'
                + name + r'\(char\*(?: \w+)?, (?:unsigned(?: int)?|size_t)(?: \w+)?, '
                r'(?:const char|char const)\*(?: \w+)?\);(?: \})?\n')
        body, removed = re.subn(decl, '', body)
        if removed != declarations:
            raise ValueError(f'{path}: {name}: {removed} declarations, expected {declarations}')
        body, count = re.subn(r'(?<![\w:.>])' + qualifier + name + r'\(', '::' + crt + '(', body)
        if count != calls:
            raise ValueError(f'{path}: {name}: {count} calls, expected {calls}')
        s = s[:lo] + body + s[hi:]
    # Same C linkage as TaskQueueInterface's CRT import. Pulling in string.h
    # here also changes unrelated local memset / strcat_s overloads.
    return f'extern "C" int __cdecl {crt}(char*, unsigned int, const char*);\n' + s
