"""Win32 MiddleHighProcess: only byte- and reference-identical definitions."""
import hashlib

from x86_curve_owners import definition


OWNER = 'src/fallout/ai/middlehighprocess.cpp'
VARIANT = OWNER[:-4] + '_gs_nogs_rtm_variant.cpp'
COMMON = (
    'TESObjectREFR* ActorPackage_GetTarget_Helper::GetTarget(',
    'bool Lock::BSCriticalSection_TryLock(',
    'void ItemLoadState913e80::LoadInventoryEntryState(',
    'void PaddedFloatRecord::MiddleHighProcess_QueuedEquipItem_Save(',
)


def process_owners(text, path):
    if path not in (OWNER, VARIANT):
        return text
    bodies = [definition(text, sig) for sig in COMMON]
    if hashlib.sha256('\n'.join(bodies).encode()).hexdigest() != (
            '8cebdea329eff42ae1f3c735a535538c8eb5e15a8902201c93373bcc1d93067b'):
        raise ValueError(f'Recheck MiddleHighProcess ownership: {path}')
    # Keep 91B700 and the four methods with distinct call targets separate.
    if path == VARIANT:
        for body in bodies:
            text = text.replace(body, '\n' * body.count('\n'), 1)
    return text
