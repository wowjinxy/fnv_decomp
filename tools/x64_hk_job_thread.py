"""One Win32 worker-number slot for the pool, queue and integration job."""
from x64_hk_job_wait import CPU, QUEUE, FIND
from x64_hk_job_lock import INTEGRATE


def port_job_thread(s, path):
    if path not in (CPU, QUEUE, FIND, INTEGRATE):
        return s

    def change(old, new, count=1):
        nonlocal s
        if s.count(old) != count:
            raise ValueError(f'{path}: recheck worker TLS {old}')
        s = s.replace(old, new)

    def remove_type(first, following):
        a = s.index(first)
        b = s.index(following, a)
        if '// @fnv' in s[a:b]:
            raise ValueError(f'{path}: unexpected code in {first}')
        change(s[a:b], '')

    if path == CPU:
        remove_type('struct hkThreadLocalD2\n', 'struct hkSemaphoreD2\n')
        change('DAT_012687c8.setData(threadData.m_threadNumber);',
               'fnvSetJobThread(threadData.m_threadNumber);')
        s += '\n#include "fnv_win32_hk_job_thread.inl"\n'
    elif path == QUEUE:
        change('extern unsigned long g_dwTlsIndex;\n', '')
        change('TlsSetValue(g_dwTlsIndex, 0);', 'fnvSetJobThread(nullptr);')
    elif path == FIND:
        change('extern int DAT_012687c8;\n', '')
        change('__declspec(dllimport) void* __stdcall TlsGetValue(int index);\n', '')
        change('((signed char*)TlsGetValue(DAT_012687c8))[(int)this + 0xea]',
               'reinterpret_cast<const signed char*>(this)[0xea + reinterpret_cast<size_t>(fnvJobThread())]', 2)
        change('TlsGetValue(DAT_012687c8) == 0', 'fnvJobThread() == nullptr', 2)
        change('extern const char str_010ccd70[];', 'static const char str_010ccd70[] = "TtNoJobAvailable";')
    else:
        remove_type('template <class T> struct TlsSlot {', 'template <class T> struct PaddedPtr {')
        change('extern "C" int (__stdcall *DAT_00fdf04c)(unsigned long, void*);\n', '')
        change('extern TlsSlot<int> DAT_012687c8;\n', '')
        change('int prevThread = DAT_012687c8.get();', 'void* prevThread = fnvJobThread();')
        change('DAT_012687c8.set(1);', 'fnvSetJobThread(reinterpret_cast<void*>(1));')
        change('DAT_012687c8.set(prevThread);', 'fnvSetJobThread(prevThread);')
    if '012687c8' in s or 'DAT_00fdf04c' in s:
        raise ValueError(f'{path}: unmatched worker TLS reference')
    return '#include "fnv_win32_hk_job_thread.h"\n' + s
