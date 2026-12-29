"""Win32 precipitation ownership and model submission, 00636BD0 / 00636ED0."""
from x86_doors import block, edit
from x86_world_sky import PRECIP, STAGING

NPC = 'src/fallout_shared/tesnpc.cpp'


def precip_update(text, path):
    if path == 'include/Precipitation.h':
        text = edit(text, 'struct PrecipQueuedObject;', 'class TESModel;')
        text = edit(text, 'PrecipQueuedObject* object', 'TESModel* object')
        return edit(text, '    const void* pQueuedModel;', '    TESModel* pQueuedModel;')
    if path == NPC:
        return edit(text, '''struct QueueHelper
{
    void QueueTaskByKey(int, GlobalObject_00528cb0*, int, int, int, bool, bool, bool);
    void ModelLoader_QueueModel_00444040(int, int, int, int, bool, bool, bool);
};''', '#include "fnv_win32_model_queue.h"')
    if path == STAGING:
        # Keep the existing, still unresolved resource lookup and release calls.
        # Move only the precipitation body; no other entry points in this block.
        start, end = text.index('struct RainData\n'), text.index('class FUN_00a5d3a0\n')
        if [s for s in text[start:end].splitlines() if s.startswith('// @fnv ')] != ['// @fnv 0x00636ed0']:
            raise ValueError('Unexpected precipitation range')
        text = block(text, 'struct RainData\n', 'class FUN_00a5d3a0\n', '')
        return edit(text, 'extern float DAT_011ae5d0;', 'static float DAT_011ae5d0 = 10.0f;')
    if path != PRECIP:
        return text
    text = '#define FNV_X86_POINTER_ASSIGN\n' + text
    text = block(text, 'struct PrecipQueuedObject\n', '// Release both handles and clear the cached object',
                 '#include "fnv_win32_precip_update.inl"\n\n')
    return text
