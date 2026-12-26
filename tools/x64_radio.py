"""Share the native radio lists and conversation lifetime across their owners."""

from x64_startup_tasks import replace_region


def port_radio(source, path):
    if path == 'include/FalloutRadio.h':
        return source.replace('char padding[12];', 'BSSoundHandle secondarySound;').replace(
            'unsigned int unk04;', 'Conversation* nextConversation;').replace(
            'void* FalloutRadio_FORadioStation_ScalarDtor', '~RadioStationState();\n        void* FalloutRadio_FORadioStation_ScalarDtor')
    if path == 'src/generated/global_object_initializers2.cpp':
        # Preserve the original construction/atexit order in this unit.
        for addr, item in (('011dd554', 'FalloutRadio::RadioStationState*'),
                           ('011dd58c', 'FalloutRadio::RadioReceiver*'),
                           ('011dd59c', 'unsigned int')):
            old = f'GlobalObject2_0096a2d0 g_{addr};'
            if source.count(old) != 1:
                raise ValueError(f'Expected one radio initializer for {addr}')
            source = source.replace(old, f'BSSimpleList<{item}> DAT_{addr};')
        return '#include "fnv_native_radio_lists.h"\nunsigned char DAT_011dd436 = 0;\n' + source
    if path == 'src/bscore/bssimplelist_h_unit.cpp':
        source = replace_region(source, 'namespace fnv_0083b8d0 {', 'struct FUN_0083e110_node',
                                '#include "fnv_native_conversation_cleanup.inl"\n')
        source = replace_region(source, '// pdb: class Conversation, size 0xc', 'struct FUN_008363a0_item')
        source = replace_region(source, 'class B3B930Item\n', 'struct CleanupItem\n')
        source = replace_region(source, 'struct Conv_00832010\n', 'struct FUN_0095ec40_Effects',
                                '#include "fnv_native_radio_shutdown.inl"\n')
        # Emit the existing list bodies for callers in other units.
        for item in ('FalloutRadio::RadioStationState*', 'FalloutRadio::RadioReceiver*',
                     'unsigned int', 'DialogueItem*'):
            source += f'\ntemplate class BSSimpleList<{item}>;\n'
        return source
    if path in ('src/fallout/dialogue/conversation.cpp', 'src/fallout/audio/falloutradio.cpp',
                'src/fallout/audio/falloutradio_decl_variant.cpp', 'src/fallout/interface/menus/mapmenu.cpp'):
        start = source.index('\nclass Conversation\n{')
        end = source.index('\n};', start) + 3
        if path == 'src/fallout/dialogue/conversation.cpp':
            start = source.index('// No shared Conversation header')
        source = source[:start] + '\n#include "fnv_native_conversation.h"\n' + source[end:]
    if path == 'src/fallout/audio/falloutradio.cpp':
        source = replace_region(source, 'struct Holder00832160\n', 'struct FUN_00832490_shell\n')
        source = source.replace('void __cdecl FUN_008329a0(bool);', '').replace(
            'FUN_008329a0(0);', 'FalloutRadio::RefreshRadioReceivers(false);')
        source += '\n#include "fnv_native_radio_cleanup.inl"\n'
    return source
