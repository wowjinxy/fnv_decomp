"""Win32 shared FalloutRadio station playback state, relative to station + 4."""
from x86_doors import block, edit
from x86_radio_stations import RADIO

# Each getter/setter has its own PC entry; no synthetic flag operation is
# exposed to callers. Keep descriptive names only for verified meanings.
READ = (
    ('00832420', 'IsFlag100Set', 0x100),
    ('00833040', 'IsFlag20Set', 0x20),
    ('00833bc0', 'IsOutOfRange', 4),
    ('00833be0', 'FalloutRadio_StationState_IsTransmitting', 0x10),
    ('00833c00', 'IsFlag80Set', 0x80),
    ('00835650', 'ShouldBePlaying', 1),
    ('00835670', 'IsPlayingSong', 8),
)
WRITE = (
    ('00832440', 'SetShouldBePlaying', 1),
    ('00832490', 'SetFlag100', 0x100),
    ('008330b0', 'SetTransmitting', 0x10),
    ('00833100', 'FalloutRadio_StationState_SetContBroadcast', 0x20),
    ('00833c40', 'SetPlayingSong', 8),
    ('00833c90', 'SetFlag40', 0x40),
    ('00835690', 'SetFlag80', 0x80),
)
OWNER = 'FalloutRadio::RadioConversation'
PLAYBACK = '''static_assert(offsetof(FalloutRadio::RadioConversation, lastSignalPower) == 0x10);
static_assert(offsetof(FalloutRadio::RadioStationState, receivers) == 0x1c);

// @fnv 0x00824060
unsigned char FalloutRadio::RadioConversation::GetSignalPower()
{
    return signalPower;
}

// @fnv 0x00632d20
void FalloutRadio::RadioConversation::SetLastSignalPower(unsigned char power)
{
    lastSignalPower = power;
}

// @fnv 0x00833c20
unsigned char FalloutRadio::RadioConversation::GetLastSignalPower()
{
    return lastSignalPower;
}

'''

def radio_playback(s, path):
    if path == 'include/FalloutRadio.h':
        s = edit(s, 'unsigned char reserved10;', 'unsigned char lastSignalPower;')
        declarations = [
            'unsigned char GetSignalPower();',
            'void SetLastSignalPower(unsigned char);',
            'unsigned char GetLastSignalPower();',
        ]
        for kind, methods, args in (('bool', READ, ''), ('void', WRITE, 'bool')):
            for _, name, _ in methods:
                decl = f'{kind} {name}({args});'
                if decl not in s:
                    declarations.append(decl)
        return edit(s, 'void SetSignalPower(unsigned char power);',
                    'void SetSignalPower(unsigned char power);\n        ' + '\n        '.join(declarations))
    if path != RADIO:
        return s
    methods = PLAYBACK
    for va, name, mask in READ:
        methods += (f'// @fnv 0x{va}\nbool {OWNER}::{name}()\n'
                    f'{{\n    return (signalFlags & {mask:#x}) != 0;\n}}\n\n')
    for va, name, mask in WRITE:
        methods += (f'// @fnv 0x{va}\nvoid {OWNER}::{name}(bool enabled)\n'
                    f'{{\n    enabled ? signalFlags |= {mask:#x}u : signalFlags &= ~{mask:#x}u;\n}}\n\n')
    marker = 'static_assert(offsetof(FalloutRadio::RadioStationState, station)'
    s = edit(s, marker, methods + marker)

    # Keep local conversation and receiver views only at their unported calls.
    s = block(s, 'class RadioUpdateSub4\n', 'class RadioUpdateTimer\n', '''
struct RadioUpdateState
{
    RadioUpdateObj* form;
    FalloutRadio::RadioConversation sub;
    RadioUpdateRList list;
};
static_assert(offsetof(RadioUpdateState, sub) == 4);
static_assert(offsetof(RadioUpdateState, list) == 0x1c);
static_assert(sizeof(RadioUpdateState) == sizeof(FalloutRadio::RadioStationState));

''')
    old = '((RadioUpdateState*)pStation)'
    for indent in (24, 28):
        s = edit(s, old + '\n' + ' ' * indent + '->sub.ptr', old + '->sub.ptr')
    s = edit(s, old + '->sub.ptr = 0;', 'pStation->station.conversation = nullptr;')
    s = edit(s, old + '->sub.ptr', 'reinterpret_cast<RadioUpdateObj*>(pStation->station.conversation)', 23)
    s = edit(s, old + '->fc', 'pStation->station.nextUpdate', 10)
    s = edit(s, old + '->f10', 'pStation->station.state', 13)
    s = edit(s, old + '->sub.', 'pStation->station.', 13)
    s = edit(s, '->sub.IsFlag8Set()', '->sub.IsPlayingSong()')
    for name, target, count in (
            ('FUN_008330b0', 'SetTransmitting', 2),
            ('RadioEntry_Data_SetLastSignalStrength', 'SetLastSignalPower', 1),
            ('GetByteAtOffset17', 'GetSignalPower', 1),
            ('ActiveEffect_IsActive', 'GetLastSignalPower', 1),
            ('RadioEntry_Data_GetFlags1', 'ShouldBePlaying', 1),
            ('FalloutRadio_StationState_SetPlayingSong', 'SetPlayingSong', 3)):
        s = edit(s, 'pStation->station.' + name + '(', 'pStation->station.' + target + '(', count)
    s = edit(s, '((RadioUpdateAudio*)::BSAudio_QInstance())->FUN_0063d040()',
             '::BSAudio_QInstance()->GetSynchTime()', 6)
    # 008331C0 and 00834260 use the same 00453A70 audio singleton and
    # the same by-value AD7550/AD7480 handle factories. The pointer in
    # the third filename argument is either the selected form or null.
    s = block(s, 'struct Manager\n{\n    BSSoundHandle BSAudio_GetSoundHandleByEditorName(',
              'struct UI\n', '')
    s = edit(s, 'BSAudio_QInstance()->FUN_00ad7ae0()', '::BSAudio_QInstance()->GetMusicVolume()', 2)
    for receiver, name_count in (('BSAudio_QInstance()->', 3),
                                 ('((RadioUpdateAudio*)::BSAudio_QInstance())->', 1)):
        s = edit(s, receiver + 'BSAudio_GetSoundHandleByEditorName(',
                 '::BSAudio_QInstance()->GetSoundHandleByEditorID(', name_count)
        s = edit(s, receiver + 'BSAudio_GetSoundHandleByFilename(',
                 '::BSAudio_QInstance()->GetSoundHandleByFilePath(', 2)
    s = edit(s, '''    void BSAudio_GetListenerPosition(RadioUpdateVec3*);
    unsigned int FUN_0063d040();
    BSSoundHandle BSAudio_GetSoundHandleByEditorName(const char*, unsigned int);
    BSSoundHandle BSAudio_GetSoundHandleByFilename(const char*, unsigned int, RadioUpdateSnd*);''',
             '    void BSAudio_GetListenerPosition(RadioUpdateVec3*);')

    # Literal operands of 008331C0. The qword multiplier at 0101FFA0
    # is the double representation of single-precision 0.1, not 0.1.
    s = edit(s, '''extern const double DAT_01017a40, DAT_0101ffa0;
extern const float DAT_010162c0, DAT_01016264;
extern const char DAT_0107ce80[], DAT_0107ce44[], DAT_0107ce34[], DAT_0107ce2c[], DAT_0107ce20[], DAT_0101996c[];''',
             r'''static constexpr double DAT_01017a40 = 100.0, DAT_0101ffa0 = 0.1f;
static constexpr float DAT_010162c0 = 2.0f, DAT_01016264 = 0.75f;
static constexpr char DAT_0107ce80[] = "UIRadioSignalLost";
static constexpr char DAT_0107ce44[] = "Interface\\Icons\\Message Icons\\glow_message_radio_tower.dds";
static constexpr char DAT_0107ce34[] = "UIRadioStaticLP";
static constexpr char DAT_0107ce2c[] = ".wav";
static constexpr char DAT_0107ce20[] = "data\\sound\\";
static constexpr char DAT_0101996c[] = "%s%s";''')
    s = edit(s, 'static const char radioUpdateStaticSound[] = "UIRadioStaticLP";', '')
    s = edit(s, 'GetSoundHandleByEditorID(radioUpdateStaticSound,',
             'GetSoundHandleByEditorID(RadioUpdate::DAT_0107ce34,')

    s = block(s, 'struct RadioSub\n', 'extern RadioState* g_011dd42c;', '''
struct RadioState
{
    RefView* form;
    FalloutRadio::RadioConversation sub;
};
static_assert(offsetof(RadioState, sub) == 4);
''')
    s = edit(s, 'g_011dd42c->sub.unk08 = BSAudio_QInstance()->FUN_0063d040()',
             'g_011dd42c->sub.nextUpdate = ::BSAudio_QInstance()->GetSynchTime()')
    s = edit(s, 'g_011dd42c->sub.FalloutRadio_StationState_SetShouldBePlaying(true);',
             'g_011dd42c->sub.SetShouldBePlaying(true);')
    s = block(s, 'struct State\n', 'extern Station* DAT_011dd42c;', '''
struct Station
{
    Activator* form;
    FalloutRadio::RadioConversation state;
};
static_assert(offsetof(Station, state) == 4);
''')
    s = edit(s, 'DAT_011dd42c->state.node->', 'reinterpret_cast<Node*>(DAT_011dd42c->state.conversation)->')
    for name, target, count in (
            ('node', 'conversation', 1), ('elapsed', 'nextUpdate', 3), ('duration', 'state', 5),
            ('ActiveEffect_IsActive', 'GetLastSignalPower', 4),
            ('FUN_00833bc0', 'IsOutOfRange', 1),
            ('FalloutRadio_StationState_SetPlayingSong', 'SetPlayingSong', 5)):
        s = edit(s, 'DAT_011dd42c->state.' + name, 'DAT_011dd42c->state.' + target, count)
    return s
