"""Win32 listener position is a NiPoint3 value, not a borrowed pointer."""
from x86_doors import block, edit


def audio_listener(s, path):
    if path == 'include/BSAudio.h':
        return edit(s, '    weapon_audio::NiPoint3 BSAudio_GetListenerPosition();',
                    '    NiPoint3 GetListenerPosition();')
    if path == 'src/bsaudio/bsaudio.cpp':
        s = block(s, '// BSAudio.h currently declares this operation with weapon_audio::NiPoint3,',
                  '// @fnv 0x00ad78e0', 'static_assert(sizeof(NiPoint3) == 12);\n')
        return edit(s, 'NiPoint3 FUN_00ad78e0_cls::BSAudio_GetListenerPosition()',
                    'NiPoint3 BSAudio::GetListenerPosition()')
    if path == 'src/fallout/audio/falloutradio.cpp':
        s = block(s, 'struct RadioUpdateVec3\n', 'class RadioUpdateSnd\n', '')
        s = block(s, 'class RadioUpdateAudio\n', 'class RadioUpdateProf\n', '')
        s = edit(s, 'virtual RadioUpdateVec3* v1f4();', 'virtual NiPoint3* v1f4();')
        s = edit(s, 'extern RadioUpdateVec3 DAT_011f426c;\n', '')
        s = edit(s, '''    RadioUpdateVec3 aLight;
    ((RadioUpdateAudio*)::BSAudio_QInstance())->BSAudio_GetListenerPosition(&aLight);''',
                 '    const NiPoint3 aLight = ::BSAudio_QInstance()->GetListenerPosition();')
        s = edit(s, 'RadioUpdateVec3 pos = DAT_011f426c;', 'NiPoint3 pos = NiPoint3::ZERO;')
        return edit(s, '(aLight - pos).FUN_00457990()', '(aLight - pos).Length()')
    if path != 'src/staging/blk_00820000_od.cpp':
        return s
    s = edit(s, '#include "../../include/BSAudio.h"',
             '#include "../../include/BSAudio.h"\nBSAudio* BSAudio_QInstance();')
    s = block(s, '            // The audio header still names the old point type;',
              '            ef60 = cpt.x', '''            const ::NiPoint3 origin(jvec.x, jvec.y, jvec.z);
            cpt = origin - ::BSAudio_QInstance()->GetListenerPosition();
''')
    for name in ('sndA', 'sndB'):
        s = edit(s, f'''(BSAudio::BSAudio_QInstance()->*reinterpret_cast<BSSoundHandle (BSAudio::*)(const char*, unsigned int, unsigned int)>(
                            static_cast<BSSoundHandle (BSAudio::*)(const char*, unsigned int, unsigned int)>(&BSAudio::BSAudio_GetSoundHandleByFilename)))(
                                {name}->TESSound_GetFilename(), (unsigned int)iflags, (unsigned int){name});''',
                 f'::BSAudio_QInstance()->GetSoundHandleByFilePath({name}->TESSound_GetFilename(), (unsigned)iflags, {name});')
    return s
