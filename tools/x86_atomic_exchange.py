"""Win32 0043B460: a cdecl compare/exchange returning the old 32-bit word."""
from x86_doors import edit

OWNER = 'src/staging/blk_00420000_od.cpp'
EXTRA = 'src/fallout_shared/extradatalist.cpp'
MODEL = 'src/fallout_shared/modelloader.cpp'
TASK_LOCK = 'src/staging/blk_00c20000_od_ob1_variant.cpp'
POOL_LOCK = 'src/staging/blk_00c40000_od_ob1_variant.cpp'
TRY = 'src/unmapped/rtlfile_od_oy_noo2_variant.cpp'
THREAD = 'src/fallout/misc/garbagecollector.cpp'
RESUME = 'src/staging/blk_00440000_od.cpp'

SIGNATURE = 'int __cdecl BSAtomicCompareExchange(long volatile* address, long compare, long value)'
WORD = 'int __cdecl BSAtomicCompareExchange(long volatile*, long, long);'
# Limit the generated declaration to verified callers. Other units may contain
# lookalike declarations for dead copies, with no emitted call to 0043B460.
DECLS = {
    EXTRA: [(WORD, 1)],
    MODEL: [(WORD, 2)],
    'src/staging/blk_006e0000_od.cpp': [
        ('int __cdecl BSAtomicCompareExchange(long volatile* a1, long a2, long a3);', 2)],
    'src/staging/blk_008c0000_od.cpp': [(WORD, 2)],
    'src/staging/blk_00900000_od.cpp': [(WORD, 1)],
    TASK_LOCK: [('int __cdecl BSAtomicCompareExchange(unsigned int* p, unsigned int a, unsigned int b);', 1)],
    POOL_LOCK: [
        ('long BSAtomicCompareExchange(volatile long*, long comparand, long exchange);', 1),
        ('long BSAtomicCompareExchange(volatile long* target, long comparand, long exchange);', 1)],
    TRY: [('int BSAtomicCompareExchange(const long* lock, long zero, long owner);', 1)],
}


def atomic_exchange(text, path):
    if path == THREAD:
        # 40FC90 returns the unsigned ID from the FDF1D0 import, no arguments.
        return '#include "original_threads.h"\n' + edit(text, '''void GarbageCollector::QueryCurrentThread(bool)
{
    GetCurrentThreadId();
}''', '''unsigned int __cdecl gm_GetCurrentThreadId()
{
    return GetCurrentThreadId();
}''')
    if path == RESUME:
        return edit(text, 'namespace fnv_00446fc0 {\nunsigned int __cdecl gm_GetCurrentThreadId();',
                    'namespace fnv_00446fc0 {')
    if path == OWNER:
        # 43B46F imports InterlockedCompareExchange(address, value, compare).
        # Its EAX is consumed by both 40FC3F and 4491DA, not a void result.
        return edit(text, '''void __cdecl BSAtomicCompareExchange(void* apDestination, void* pSrc, unsigned int n)
{
    DAT_00fdf1bc(static_cast<long volatile*>(apDestination), n, reinterpret_cast<long>(pSrc));
}''', SIGNATURE + '''
{
    return DAT_00fdf1bc(address, value, compare);
}''')
    if path not in DECLS:
        return text
    for decl, count in DECLS[path]:
        text = edit(text, decl + '\n', '', count)
    if path == EXTRA:
        # 40FC6D calls the zero-argument 40FBE0 notification after acquiring.
        text = edit(text, '''struct DebugInterface
{
    static void __cdecl PrintDebugMessage(BGSLoadGameBuffer*);
};
''', '')
        text = edit(text, '((void(__cdecl*)())DebugInterface::PrintDebugMessage)();', '::ProgramFlow();')
    elif path == MODEL:
        # 4491E3 is the same no-argument notification after checking EAX.
        text = edit(text, '\n    ModelloaderInterfaceView::PrintDebugMessage();\n    return res;',
                    '\n    ::ProgramFlow();\n    return res;')
    elif path == TASK_LOCK:
        text = edit(text, 'BSAtomicCompareExchange(&owningThread, 0, threadID)',
                    'BSAtomicCompareExchange(reinterpret_cast<volatile long*>(&owningThread), 0, threadID)')
    elif path == TRY:
        text = edit(text, 'BSAtomicCompareExchange((const long*)this, 0, (long)tid)',
                    'BSAtomicCompareExchange(reinterpret_cast<volatile long*>(&m_pOwnerObject), 0, (long)tid)')
    return SIGNATURE + ';\n' + text
