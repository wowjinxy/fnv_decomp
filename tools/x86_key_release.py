"""Bind the Win32 animation key deleters to the shared one-argument method."""
from x86_doors import edit

HEADER = '#include "fnv_win32_key_release.h"\n'
OWNER = 'src/staging/blk_00a20000_o2.cpp'
MANAGER = 'src/gamebryo2.2/corelibs/nianimation/nicontrollermanager.cpp'
CRT = 'src/generated/crt_callback_status_o2_variant.cpp'
# 011F38A0 + slot * 4 receives 00A2A600. Native float and Euler
# registrations own their own storage and are intentionally separate.
SLOTS = {MANAGER: (11,), CRT: (8, 7, 9, 14, 13, 15, 35, 23, 17, 19)}


def key_release(text, path):
    if path == OWNER:
        return HEADER + edit(text, 'void NiStepPosKey_DeleteArray(void* pkKeyArray)',
                             'void __cdecl NiStepPosKey_DeleteArray(void* pkKeyArray)')
    if path not in SLOTS:
        return text
    if path == CRT:
        text = edit(text, 'extern "C" void __cdecl NiStepPosKey_DeleteArray();', '')
        text = edit(text, 'extern void NiStepPosKey_DeleteArray();', '')
        text = edit(text, 'void NiStepPosKey_DeleteArray();', '', 2)
    text = edit(text, 'void __cdecl NiStepPosKey_DeleteArray();', '', 9 if path == CRT else 1)
    target = 'reinterpret_cast<FnvKeys::Callback>(&NiStepPosKey_DeleteArray)'
    for slot in SLOTS[path]:
        text = edit(text, f'FnvKeys::registry.functions[FnvKeys::Delete][{slot}] = {target};',
                    f'FnvKeys::registry.functions[FnvKeys::Delete][{slot}] = '
                    'reinterpret_cast<FnvKeys::Callback>(&::NiStepPosKey_DeleteArray);')
    return HEADER + text
