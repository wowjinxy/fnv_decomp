"""Win32 NiTask vtables, particle task lifetimes and the 011AEB98 pool."""
from x86_doors import block, edit
from x86_pool_locks import PARTICLES

VARIANT = PARTICLES[:-4] + '_noehsc_variant.cpp'
DATA = PARTICLES.replace('nipsysupdatetask.cpp', 'nipsysdata_o2_variant.cpp')
BASE = 'src/fallout_shared/tempeffects/bstecreatetask.cpp'


def particle_tasks(text, path):
    if path == 'include/NiTask.h':
        text = edit(text, '    virtual ~NiTask();', '    static const NiRTTI ms_RTTI;\n    virtual ~NiTask();')
        text = edit(text, 'virtual void vf35();', 'virtual void vf35() = 0;')
        return edit(text, 'virtual void vf36();', 'virtual bool vf36();')
    if path == 'include/NiPSysUpdateTask.h':
        text = edit(text, '    NiPSysUpdateTask();', '    static const NiRTTI ms_RTTI;\n    NiPSysUpdateTask() noexcept;')
        text = edit(text, 'operator new[](size_t size, unsigned int count);',
                    'operator new[](size_t size, unsigned int count) noexcept;')
        text = block(text, '    void ReleaseSysAndDispatch();', '    static void* operator new[]', '')
        return edit(text, 'static void operator delete[](void* p);', 'static void operator delete[](void* p) noexcept;')
    if path == BASE:
        text = block(text, 'extern char const* const g_011d6a18_arg1;', '// Returns true if the status', '''#include "NiRTTI.h"
const NiRTTI NiTask::ms_RTTI("NiTask", &NiObject::ms_RTTI);
// @fnv 0x00682480
const NiRTTI* NiTask::GetRTTI() const { return &ms_RTTI; }
// @fnv 0x008d0360
bool NiTask::vf36() { return true; }
bool NiTask::vf37() { return Clear_006824e0(); }

''')
        text = block(text, 'class C0NiObject\n', '// @fnv 0x006824c0', '')
        return edit(text,
            'FUN_006824c0::~FUN_006824c0()\n{}', 'NiTask::~NiTask() = default;')
    if path == DATA:
        return block(text, '// FUN_00c25850 :', 'inline void StrArr::AppendInline', '')
    if path == VARIANT:
        text = block(text, 'extern "C" void* NiPSysUpdateTask_ms_RTTI;',
                     'extern "C" void* __cdecl FUN_00aa1420(unsigned int size);',
                     '#include "fnv_native_allocator.h"\n')
        text = edit(text, 'extern "C" void* __cdecl FUN_00aa1420(unsigned int size);',
                    'void* __cdecl FUN_00aa1420(unsigned int size);')
        text = edit(text, 'operator new[](size_t size, unsigned int count)\n',
                    'operator new[](size_t size, unsigned int count) noexcept\n')
        return edit(text, 'return DAT_011f6238.Alloc(4);', 'return FnvMemory::Allocate(4);')
    if path != PARTICLES:
        return text

    text = block(text, 'extern "C" void* NiPSysUpdateTask_ms_RTTI;', '// @fnv 0x00c258e0',
                 '#include "fnv_win32_particle_tasks.inl"\n\n')
    text = edit(text, 'void NiPSysUpdateTask::ReleaseSysAndDispatch()', 'void NiPSysUpdateTask::vf35()')
    text = block(text, 'extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);',
                 '// @fnv 0x00c25be0', '')
    text = edit(text, 'bool NiPSysUpdateTask::Clear_00c25be0()', 'bool NiPSysUpdateTask::vf37()')
    text = edit(text, 'DAT_00fdf1c4(&pObj->m_uiRefCount)',
                'FnvWin32InterlockedDecrement((volatile long*)&pObj->m_uiRefCount)')
    text = edit(text, '&DAT_01202600', '&particleLock.cs', 2)
    text = edit(text, 'reinterpret_cast<S_00e7ec00*>(&DAT_011aeb98)->FindOrAdd(&pSelf);',
                'particlePool.freeList.FindOrAdd(pSelf);')
    assert text.rstrip().endswith('return this;\n}')
    return text[:text.index('void __cdecl operator delete(void* pv, int iSize);')].rstrip() + '\n'
