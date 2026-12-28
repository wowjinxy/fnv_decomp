"""Win32 media lock lifecycle and callers of PC 008304A0."""
import re
from x86_doors import block, edit
from x86_media_state import DECLS, MEDIA, START, WORKER

ACCESS = '#include "fnv_win32_media_access.h"\n'
GLOBALS = 'src/generated/global_object_initializers.cpp'
GLOBAL_HEADER = 'include/original_global_object_initializers.h'

# (direct 008304A0, previously matched BeginMediaUpdate).
CLOSE = {
    'src/fallout/ai/playercharacter.cpp': (1, 0),
    'src/fallout/audio/falloutradio.cpp': (2, 2),
    'src/fallout/audio/falloutradio_decl_variant.cpp': (2, 0),
    START: (0, 1),
    'src/fallout/misc/main.cpp': (0, 1),
    'src/staging/blk_00860000_od.cpp': (1, 0),
}


def media_access(text, path):
    if path in (GLOBAL_HEADER, GLOBALS):
        # Replace just this 4-byte placeholder in situ. Retain the original
        # initializer's position and registration for destruction.
        text = edit(text, 'GlobalObject_0044fae0 g_011dd3d8;', 'FnvMedia::Access g_011dd3d8;')
        return ACCESS + text if path == GLOBAL_HEADER else text
    if path == DECLS:
        text = edit(text, 'unsigned long GetCurrentThreadId();\nvoid FalloutAudioMedia_MediaAccessLeave();\n', ACCESS)
        return edit(text, '    static void BeginMediaUpdate();\n', '')
    if path == MEDIA:
        text = block(text, 'extern ActorTaskManager g_011dd3d8;\n\n// @fnv 0x00830470',
                     '// @fnv 0x00830660', '#include "fnv_win32_media_access.inl"\n\n')
        text = block(text, 'namespace fnv_00830490 {', 'float __cdecl ComputeAttenuatedVolume(int, float);', '')
        # Fourteen original functions; both compiled variants of 00830680.
        text = edit(text, '    GetCurrentThreadId();', '    FalloutAudioMedia_MediaAccessEnter();', 15)
        return edit(text, 'void FalloutAudioMedia::BeginMediaUpdate()', 'void FnvMedia::Close()')
    if path == WORKER:
        text = edit(text, 'void __cdecl AudLock();\nvoid __cdecl AudUnlock();\n', '')
        text = edit(text, 'AudLock();', 'FalloutAudioMedia_MediaAccessEnter();', 4)
        return ACCESS + edit(text, 'AudUnlock();', 'FalloutAudioMedia_MediaAccessLeave();', 4)
    if path in CLOSE:
        count, named = CLOSE[path]
        text = re.sub(r'(?m)^ *(?:static )?void (?:__cdecl )?(?:FUN_008304a0|BeginMediaUpdate)\(\);\n', '', text)
        if count:
            text = edit(text, 'FUN_008304a0();', '::FnvMedia::Close();', count)
        if named:
            text = edit(text, 'FalloutAudioMedia::BeginMediaUpdate();', '::FnvMedia::Close();', named)
        return ACCESS + text
    return text
