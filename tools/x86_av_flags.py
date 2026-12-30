"""Direct calls to the Win32 NiAVObject flag writer at 0043B370."""
from x86_doors import edit

OWNER = 'src/fallout/misc/taskqueueinterface.cpp'
WATER = 'src/fallout_shared/bgsautowater.cpp'
REFR = 'src/fallout_shared/tesobjectrefr.cpp'
PLAYER = 'src/staging/blk_00920000_od.cpp'

# Indexed by caller, not just by the reconstructed TaskQueueInterface spelling.
CALLS = {
    OWNER: [('00450f90', 'abCritical, 1')],
    'src/fallout_shared/animation.cpp': [('004902f0', 'bUpdate, 2')],
    WATER: [('0049ee80', 'enabled, 0x8000')],
    'src/fallout_shared/sky/moon.cpp': [('00635fe0', 'bDisplay, 0x20')],
    'src/fallout_shared/tesobjectcell.cpp': [('00546780', 'abVal, 0x800'),
                                            ('005526d0', 'enabled, 0x400000')],
    REFR: [('00576640', 'bUpdate, 4'), ('00576660', 'bRigid, 0x10')],
    'src/gamebryo2.2/corelibs/nimain/niscreenelements.cpp': [('005467c0', 'abTF, 0x2000')],
    'src/staging/blk_00420000_od.cpp': [('0043b350', 'bOverride, 0x80')],
    'src/staging/blk_00460000_od.cpp': [('00476b00', 'enabled, 0x4000')],
    'src/staging/blk_004e0000_od.cpp': [('004f2620', 'abRelevant, 0x10000000')],
    'src/staging/blk_00540000_od.cpp': [('005468b0', 'enabled, 0x200000')],
    'src/staging/blk_00860000_od.cpp': [('0087e100', 'abShadow == 0, 0x800000')],
    'src/staging/blk_008c0000_od.cpp': [('008d6f10', 'enabled, 0x100000')],
    PLAYER: [('00938160', 'enabled, 0x8000000')],
}


def av_flags(text, path):
    if path == 'src/bsmenu/tile3d.cpp':
        # 00450F90. This unit already owns the exact SetBit(bool, unsigned)
        # implementation. Emit the base method even with no local AV call.
        return edit(text, 'inline void NiAVObject::SetAppCulled(bool val)',
                    'void NiAVObject::SetAppCulled(bool val)')
    if path not in CALLS:
        return text
    if path == OWNER:
        text = edit(text, '''struct FUN_0043b370_cls
{
    char pad[0x30];
    unsigned int flags;
    void NiAVObject_SetBit(bool set, unsigned int m);
};''', '')
    if path in (WATER, PLAYER, REFR):
        text = edit(text, 'void TaskQueueInterface::SetTaskFlagDWord(bool, unsigned int)\n{}', '')
    for address, args in CALLS[path]:
        prefix = 'reinterpret_cast<TaskQueueInterface*>(this)->' if address == '00546780' else ''
        old = f'    {prefix}SetTaskFlagDWord({args});'
        start = text.index('// @fnv 0x' + address)
        end = text.index('\n}', start)
        if old not in text[start:end]:
            raise ValueError('Review NiAVObject flag call at ' + address)
        text = edit(text, old, f'    reinterpret_cast<::FUN_0043b370_cls*>(this)->NiAVObject_SetBit({args});')
    if path == 'src/fallout_shared/tesobjectcell.cpp':
        # The receiver at 546780 is an AV object, including non-node leaves.
        # 5467E0 runs even when disabling; 63F790 writes NiBound +0C.
        from x86_curve_owners import definition
        start = text.index('struct FUN_00546780_shell : public NiAVObject')
        body = definition(text, 'void FUN_00546780_shell::NiAVObject_SetAlwaysDraw(')
        block = text[start:text.index(body) + len(body)]
        import hashlib
        if hashlib.sha256(' '.join(block.split()).encode()).hexdigest() != (
                '8033ce6c223f026ff0532f2906a259f370fa53074408f94080942ff299ac3f08'):
            raise ValueError('Review 546780 bound writer')
        text = edit(text, block, '''// @fnv 0x00546780
void NiAVObject::NiAVObject_SetAlwaysDraw(bool abVal)
{
    reinterpret_cast<::FUN_0043b370_cls*>(this)->NiAVObject_SetBit(abVal, 0x800);
    EnsureWorldBound();
    if (abVal)
        reinterpret_cast<NiBound*>(m_kWorldBound)->SetRadius(1.0f);
}''')
    return '#include "fnv_win32_av_flags.h"\n' + text
