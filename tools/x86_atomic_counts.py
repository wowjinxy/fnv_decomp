"""Win32 PC 0040B460 and 004019A0: not script-specific locks."""
import re

from x86_doors import edit

LOADER = 'src/fallout_shared/modelloader.cpp'
SCRIPT = 'src/fallout_shared/tesscriptrunmanager.cpp'
# Per-unit declaration, increment and decrement counts. Check only the
# reviewed call sites; do not rename similarly named object methods.
SITES = {
    'src/fallout/ai/actorpackage.cpp': (2, 1, 1),
    'src/fallout_shared/animation.cpp': (2, 0, 2),
    'src/fallout_shared/bgsdestructibleobjectform.cpp': (2, 1, 1),
    LOADER: (18, 12, 9),
    'src/fallout_shared/tesscriptfunctions.cpp': (2, 1, 1),
    SCRIPT: (2, 1, 1),
    'src/staging/blk_00400000_od.cpp': (2, 1, 1),
    'src/staging/blk_00420000_od.cpp': (2, 1, 1),
    'src/staging/blk_00460000_od.cpp': (1, 1, 0),
    'src/staging/blk_00c40000_od_ob1_variant.cpp': (1, 0, 1),
    'src/unmapped/threadsafestructures.cpp': (2, 1, 1),
}


def atomic_counts(text, path):
    if path not in SITES:
        return text
    if path == LOADER:
        text = edit(text, '__if_not_exists(FinishScriptRunLock)\n{\n    void FinishScriptRunLock(void*);\n}\n', '')
    text, decls = re.subn(r'^(?:extern )?(?:unsigned int|unsigned short|int|void) (?:__cdecl )?'
                          r'(?:Init|Finish)ScriptRunLock\(void\*(?: lock)?\);\n', '', text, flags=re.M)
    text, inc = re.subn(r'(?<![\w.:>])(?:fnv_00442350::)?InitScriptRunLock\(', '::FnvAtomic::Increment(', text)
    text, dec = re.subn(r'(?<![\w.:>])(?:fnv_00442350::)?FinishScriptRunLock\(', '::FnvAtomic::Decrement(', text)
    if (decls, inc, dec) != SITES[path]:
        raise ValueError(f'Unexpected atomic sites in {path}: {(decls, inc, dec)}')

    if path == LOADER:
        # 004490C5 / 004490F0 share one task lifetime count. 0043DC10
        # and the queued files code use the same serial (not 0043DC30).
        text = edit(text, 'extern int DAT_011c3b38;\n', '', 2)
        text = edit(text, 'extern int DAT_01202d9c;\n', '')
        text = edit(text, 'extern int DAT_01202da0;\n', '')
        text = edit(text, 'return ::FnvAtomic::Increment(&DAT_01202d9c);',
                    'return static_cast<unsigned short>(::FnvAtomic::Increment(&DAT_01202d9c));')
        text = ('static long DAT_011c3b38;\nlong DAT_01202d9c;\nstatic long DAT_01202da0;\n' + text)
    elif path == SCRIPT:
        text = edit(text, 'extern "C" char g_scriptRunLock;', 'static long g_scriptRunLock; // 011CAEDC')
    return '#include "fnv_win32_atomic_counts.h"\n' + text
