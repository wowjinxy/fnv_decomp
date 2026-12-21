"""Give Main and its task producers a single native-width queue implementation."""

import re


def replace_region(source, start, stop, replacement=''):
    first = source.index(start)
    last = source.index(stop, first)
    return source[:first] + replacement + source[last:]


def port_producers(source):
    # The matching unit contains local copies of the queue ABI, and a separate
    # class per producer. None of their x86 stack buffers can hold a Win64 task.
    source = replace_region(source, '#ifndef FNV_BSPACKEDTASK_H', 'extern "C" int strcpy_s(',
                            '#include "fnv_native_task_interface.h"\n')
    source = source.replace('extern bool DAT_011a31f4;', '')
    source = replace_region(source, '// @fnv 0x0087a850', '// If FUN_004b7210()')
    source = replace_region(source, 'class BooleanFloatQuery\n{', 'class DismemberLimbTaskData\n{',
                            '#include "fnv_native_task_hit.h"\n')
    for start, end in (
        ('struct FUN_0087b190_shell', 'struct FUN_0087cee0_shell'),
        ('extern int __cdecl InitScriptRunLock(', 'float __cdecl GamePlayFormulas_GetDifficultyMultiplier('),
        ('struct FUN_0087aa40_Holder', 'struct S5460'),
        ('struct G00559a40\n{', 'struct Unk_0097fa10'),
        ('struct FUN_0087a890_shell', 'namespace fnv_0087aad0 {'),
        ('struct FunTask090\n{', '// @fnv 0x0087ce50'),
    ):
        source = replace_region(source, start, end)
    source = source.replace('->NiRefObject_DecRefCount()', '->NiRefObject::DecRefCount()')
    source = source.replace('struct Unk_0097fa10', '#include "fnv_native_task_producers.inl"\n\nstruct Unk_0097fa10', 1)
    source = source.replace('    void FUN_0087d160(const FakeTask& task);\n', '')
    source = source.replace('        FakeTask task;\n        task.i0 = 0x12;', '')
    source = re.sub(r'(?m)^ +task\.p1 = apTarget;\n( +)FUN_0087d160\(task\);',
                    r'\1ProcessPackedTask(FnvTasks::Make(0x12, apTarget));', source)
    # Variadic script operands are IDs and numbers, not native pointers.
    source = source.replace('char task[32];', 'BSPackedTask task{};\n    auto& slots = task.m_akPackedTaskVariantData;')
    for kind, member in (('int', 'iData'), ('float', 'fData')):
        source = re.sub(r'\(\(' + kind + r'\*\)task\)\[([^]]+)\]', r'slots[\1].' + member, source)
    source = source.replace('queue->ProcessPackedTask(*(const BSPackedTask*)&task);', 'queue->ProcessPackedTask(task);')
    source = source.replace('into a 32-byte task buffer', 'into eight native task lanes')
    # The two boolean operands follow the limb index, not the location or limb.
    source = source.replace('bool bFlagA = arTask.m_akPackedTaskVariantData[3].bData;',
                            'bool bFlagA = arTask.m_akPackedTaskVariantData[4].bData;')
    source = source.replace('bool bDismember = arTask.m_akPackedTaskVariantData[4].bData;',
                            'bool bDismember = arTask.m_akPackedTaskVariantData[5].bData;')
    return source


def port_tasks(source, path):
    if path == 'src/bssystem/bspackedtaskqueue_h_unit.cpp':
        return '#include "fnv_native_tasks.inl"\n'
    if path == 'src/fallout/misc/taskqueueinterface.cpp':
        return port_producers(source)
    if path == 'src/staging/blk_008c0000_od.cpp':
        source = replace_region(source, 'struct BooleanFloatQuery\n{', 'struct S_008c1c60',
                                '#include "fnv_native_task_hit.h"\n')
        source = replace_region(source, 'struct FUN_0087adf0_shell\n{', 'struct FUN_008c1c30_Class')
        return source.replace('FUN_0087adf0_shell*', 'BooleanFloatQuery*').replace(
            'm_iWordAt00->InitScriptRunLockForSelf();', 'm_iWordAt00->IncRefCount();')
    interface = '#include "fnv_native_task_interface.h"\n'
    if path == 'src/fallout/ai/movement/actormover.cpp':
        source = replace_region(source, '// pdb: class TaskQueueInterface, size', 'struct SetLoc_S')
        source = source.replace('((FUN_0087b650_shell*)TaskQueueInterface::GetInstance())->QueueActorLocationTask',
                                'TaskQueueInterface::GetInstance()->QueueActorSetPosition')
        return interface + source.replace('((FUN_0087b190_shell*)TaskQueueInterface::GetInstance())->TaskQueueInterface_',
                                          'TaskQueueInterface::GetInstance()->')
    if path == 'src/fallout_shared/tes.cpp':
        source = replace_region(source, '// pdb: class TaskQueueInterface, size', 'struct Zt5Cell')
        return interface + source.replace('((FUN_0087aa90_shell*)pTaskQueue)->TaskQueueInterface_', 'pTaskQueue->')
    if path == 'src/fallout_shared/havok/teswaterlistener.cpp':
        source = replace_region(source, '// pdb: class TaskQueueInterface, size', '// The shared audio header')
        source = replace_region(source, 'struct WaterTaskQueue\n{', 'bool __cdecl AILinearTaskThreadManager_ShouldQueue3DTask();')
        source = replace_region(source, 'struct Holder0087b4f0\n{', 'bool AILinearTaskThreadManager_ShouldQueue3DTask();')
        source = source.replace('->QueueRipple(', '->QueueAddRipple(')
        source = source.replace('FUN_004537b0()', 'TaskQueueInterface::GetSingleton()')
        source = source.replace('->TaskQueueInterface_QueueWaterObjectForAdd(', '->QueueWaterObjectForAdd(')
        return interface + replace_region(source, '            ((Holder0087b4f0*)', '        }\n        else',
            '            TaskQueueInterface::GetSingleton()->QueueWaterObjectForRemove(apQR->unk08, apQR->unk00, 0.0f);\n')
    if path not in ('src/fallout/misc/main.cpp', 'src/staging/blk_00860000_od.cpp',
                    'src/fallout/ai/ailineartaskthreadmanager.cpp'):
        return source

    source = '#include "fnv_native_tasks.h"\n' + source
    if path == 'src/fallout/ai/ailineartaskthreadmanager.cpp':
        source = replace_region(source, 'struct FUN_0086c600_shell', 'namespace fnv_008c74b0 {')
        source = source.replace('        TaskQueueInterface* pqueueInterface = TaskQueueInterface::GetInstance();\n', '')
        source = source.replace('TaskQueueInterface_QQueueFurtherTasks(pqueueInterface)', 'FnvTasks::ShouldQueueMore()')
        source = source.replace('_ref_0084e3a0(TaskQueueInterface::GetInstance())', 'FnvTasks::ProcessingThread()')
        for address, action in (('b', 'BeginInput'), ('d', 'EndInput')):
            source = source.replace(f'reinterpret_cast<FUN_0087a6{address}0_shell*>(TaskQueueInterface::GetInstance())'
                                    f'->TaskQueueInterface_Thread{action}();', f'FnvTasks::{action}();')
        return source

    if path == 'src/fallout/misc/main.cpp':
        source = replace_region(source, 'extern bool DAT_011a31f4;', '// @fnv 0x0086beb0')
        source = source.replace('TaskQueueInterface_SetActive(0);', 'FnvTasks::SetActive(false);')
        source = source.replace('TaskQueueInterface::GetInstance()->TaskQueueInterface_ProcessQueue();',
                                'FnvTasks::ProcessPrimary();')
        source = source.replace('TaskQueueInterface::GetSingleton()->ProcessTaskQueue();',
                                'FnvTasks::ProcessSecondary();')
        for address, action in (('b', 'Begin'), ('d', 'End')):
            source = source.replace(f'((FUN_0087a6{address}0_shell*)TaskQueueInterface::GetInstance())'
                                    f'->TaskQueueInterface_Thread{action}Input();', f'FnvTasks::{action}Input();')
            source = source.replace(f'TaskQueueInterface_Thread{action}SecondaryInput(TaskQueueInterface::GetSingleton());',
                                    f'FnvTasks::{action}SecondaryInput();')
        return source

    # Replace only the matching queue implementations and their local shells.
    for start, end in (
        ('struct FUN_0086c600_shell', 'struct FUN_00876a00_Class'),
        ('namespace fnv_0087a6f0 {', 'extern int DAT_010840d0;'),
        ('struct FUN_0087a670_shell', 'struct GlobalObject_0087d420'),
        ('struct PackedTaskQueueProcessor\n{', 'struct BSScrapArray_NiPointer_NiAVObject_1024'),
        ('class B86C620Base', 'extern bool DAT_011a9604;'),
        ('struct B877BE0Item', 'struct FUN_00877db0_Embedded'),
        ('struct FUN_0087a730_target', 'struct EventSource'),
    ):
        source = replace_region(source, start, end)
    return source
