"""Bind the Win32 task map's retains and final releases, not every ObjA alias."""
from x86_doors import block, edit

TASKS = 'src/staging/blk_00c40000_od.cpp'
VARIANT = 'src/staging/blk_00c40000_od_ob1_variant.cpp'
ASSIGN = 'src/fallout/ai/middlehighprocess.cpp'
DEQUEUE = 'src/fallout_shared/tessaveloadgame.cpp'
CHILDREN = 'src/staging/blk_00c20000_od_ob1_variant.cpp'
LOOKUP = 'src/staging/blk_00c20000_od.cpp'
LOADER = 'src/fallout_shared/modelloader.cpp'
LOADER_VARIANT = 'src/fallout_shared/modelloader_ob1_variant.cpp'
NOTIFY = 'src/bsmain/queuedfiles.cpp'


def parent_notification(text):
    # 00C3C930: the first five virtual slots and the 0x18-byte prefix
    # belong to BSTask. The parent callback is slot nine, not a destructor.
    text = block(text, 'struct ObjectC3\n{', '    virtual void v5();',
                 'struct ObjectC3 : FnvTaskReference::Task\n{\n')
    text = block(text, '    int unk4;\n    long refs;\n    int state;', '    PointerC3 parent;',
                 '    int context;\n')
    text = edit(text, 'return state >= 4;', 'return eState >= BS_TASK_STATE_FINISHED;')
    text = edit(text, '    void BSTask_int64_DecRefCount();\n', '')
    text = edit(text, 'FnvWin32InterlockedIncrement(&refs);', 'FnvTaskReference::Retain(this);')
    text = edit(text, 'value->BSTask_int64_DecRefCount();', 'FnvTaskReference::Release(value);')
    text = edit(text, '        BSTask_int64_DecRefCount();', '        FnvTaskReference::Release(this);')
    return edit(text, 'inline PointerC3& PointerC3::operator=', '''static_assert(sizeof(ObjectC3) == 0x28);
static_assert(offsetof(ObjectC3, parent) == 0x1c);
static_assert(offsetof(ObjectC3, children) == 0x20);
static_assert(offsetof(ObjectC3, parents) == 0x24);
static_assert(offsetof(ArrayC3, finished) == 0x10);
inline PointerC3& PointerC3::operator=''')


def loader_references(text, path):
    if path == LOOKUP:
        # C3FE80 and C3F090 use the same release before replacing a slot.
        text = edit(text, 'void __fastcall BSTask_int64_DecRefCount(void*);\n', '', 2)
        for ptr in ('*ppOut', 'Dir3->ptr'):
            text = edit(text, f'BSTask_int64_DecRefCount({ptr});', f'FnvTaskReference::Release({ptr});')
        return text
    if path == LOADER_VARIANT:
        # C3FB50 and C3FCE0 release the two temporary holders at C3FC20/C3FDD2.
        text = edit(text, '    void BSTask_int64_DecRefCount();\n', '', 2)
        for ptr in ('value', 'item.object'):
            text = edit(text, f'{ptr}->BSTask_int64_DecRefCount();', f'FnvTaskReference::Release({ptr});')
        return text
    # Preserve both existing fastcall entry points, including the nullable
    # holder at 0044CBF0. The inner release accepts a non-null task only.
    text = edit(text, 'void __fastcall BSTask_int64_DecRefCount(void* pThis);\n', '')
    text = edit(text, 'BSTask_int64_DecRefCount(*apObject);', 'FnvTaskReference::Release(*apObject);')
    text = block(text, 'namespace fnv_0044dd60 {', '// @fnv 0x0044dd60',
                 'namespace fnv_0044dd60 {\nstruct VirtualDeletable;\n\n')
    text = block(text, '    int count = FinishScriptRunLock((char*)apObject + 8);',
                 '}  // namespace fnv_0044dd60', '    FnvTaskReference::Release(apObject);\n}\n')
    # Only the queued-helmet assignment (0092C820), not the other NP views.
    text = edit(text, 'struct QH_0092c820\n{\n    void BSTask_int64_DecRefCount();\n'
                '    void Model_IncManualRefCount();\n};\n\n// @fnv 0x0092c820', '// @fnv 0x0092c820')
    for old, new in (('BSTask_int64_DecRefCount', 'Release'), ('Model_IncManualRefCount', 'Retain')):
        text = edit(text, f'reinterpret_cast<QH_0092c820*>(p)->{old}();', f'FnvTaskReference::{new}(p);')
        # 0044AC40 keeps the queued task alive across removal and virtual cancellation.
        text = edit(text, f'apTask->{old}();', f'FnvTaskReference::{new}(apTask);')
    return edit(text, '    void Model_IncManualRefCount();\n    void BSTask_int64_DecRefCount();\n};\n\n'
                'struct TaskProcessor', '};\n\nstruct TaskProcessor')


def queued_references(text, path):
    if path == ASSIGN:
        # 006F74F0 calls 0044DD60 and 0092C870. The neighboring clone
        # reserver uses the same increment but a *different* destructor.
        text = block(text, 'struct ObjA\n{', 'struct FUN_006f74f0_cls\n', 'struct ObjA;\n')
        text = edit(text, 'p->BSTask_int64_DecRefCount();', 'FnvTaskReference::Release(p);')
        prefix = 'FnvTaskReference::Release(p);\n        p = pObject;\n        if (p)\n            '
        return edit(text, prefix + 'p->Model_IncManualRefCount();', prefix + 'FnvTaskReference::Retain(p);')
    if path == DEQUEUE:
        # All three output-replacement paths in 00C3EA60.
        text = edit(text, '    void BSTask_int64_DecRefCount();\n', '')
        return edit(text, 'output->p->BSTask_int64_DecRefCount();',
                    'FnvTaskReference::Release(output->p);', 3)
    # C3F960, C3D5E0, C3D980, C3F360, C3FFB0 and C3F4C0 via C3FE80.
    text = edit(text, 'void __fastcall BSTask_int64_DecRefCount(void*);\n', '', 2)
    text = edit(text, 'struct ObjA\n{\n    void BSTask_int64_DecRefCount();\n};\n', '')
    text = edit(text, '    void BSTask_int64_DecRefCount();\n', '')
    text = edit(text, 'm_pObject->BSTask_int64_DecRefCount();', 'FnvTaskReference::Release(m_pObject);')
    text = edit(text, '((ObjA*)(*tmp))->BSTask_int64_DecRefCount();', 'FnvTaskReference::Release(*tmp);')
    for ptr, count in (('*pItem.ptr', 1), ('ptr', 3), ('*out', 1)):
        text = edit(text, f'BSTask_int64_DecRefCount({ptr});', f'FnvTaskReference::Release({ptr});', count)
    return text


def task_references(text, path):
    if path == NOTIFY:
        return '#include "fnv_win32_task_reference.h"\n' + parent_notification(text)
    if path in (LOADER, LOADER_VARIANT, LOOKUP):
        return '#include "fnv_win32_task_reference.h"\n' + loader_references(text, path)
    if path in (ASSIGN, DEQUEUE, CHILDREN):
        return '#include "fnv_win32_task_reference.h"\n' + queued_references(text, path)
    if path not in (TASKS, VARIANT):
        return text
    if path == TASKS:
        # C40910, C41050, and the four separate paths through C42560.
        text = edit(text, 'extern "C" void (__stdcall *FUN_00fdf1c0)(void*);', '')
        for name in ('m_p', 'm_pIntegerData'):
            text = edit(text, name + '->BSTask_int64_DecRefCount();',
                        f'FnvTaskReference::Release({name});')
        text = edit(text, 'FUN_00fdf1c0(reinterpret_cast<char*>(temp) + 8);',
                    'FnvTaskReference::Retain(temp);')
        text = edit(text, '((ObjA*)pOut->m_pObject)->BSTask_int64_DecRefCount();',
                    'FnvTaskReference::Release(pOut->m_pObject);', 4)
        for ptr in ('nX', 'itH', 'itZ', 'bit'):
            text = edit(text, f'FUN_00fdf1c0((void*)&{ptr}->m_iObjectReferenceCount);',
                        f'FnvTaskReference::Retain({ptr});')
    else:
        text = edit(text, 'extern "C" void(__stdcall* FUN_00fdf1c0)(void*);', '', 3)
        text = edit(text, 'extern "C" long(__stdcall* FUN_00fdf1c4)(void*);', '')
        # C41AC0: guard and node slot each own one task reference. Keep
        # C41Object's local pointer identity in the surrounding map's ABI.
        text = block(text, 'int __cdecl FUN_004019a0(void*);\nstruct C41RefObject',
                     'extern "C" U32(__stdcall* FUN_00fdf1bc)', 'struct C41Object;\n')
        text = edit(text, 'FUN_00fdf1c0(&object->m_08);', 'FnvTaskReference::Retain(object);', 2)
        text = edit(text, 'm_00->BSTask_int64_DecRefCount();', 'FnvTaskReference::Release(m_00);')
        text = edit(text, 'value->Release();', 'FnvTaskReference::Release(value);')
        # C41F40 and C41FE0: pool and scratch references.
        text = edit(text, 'm_pObject->BSTask_int64_DecRefCount();',
                    'FnvTaskReference::Release(m_pObject);', 2)
        # C41330 queue, C40680 via C41AC0/C41F40, C42B80 retired link.
        text = edit(text, 'm_p->BSTask_int64_DecRefCount();', 'FnvTaskReference::Release(m_p);', 2)
        text = edit(text, 'object->BSTask_int64_DecRefCount();', 'FnvTaskReference::Release(object);')
        text = edit(text, '(*object)->BSTask_int64_DecRefCount();', 'FnvTaskReference::Release(*object);')
        text = edit(text, '((C42Object*)m_00)->BSTask_int64_DecRefCount();',
                    'FnvTaskReference::Release(m_00);')
        text = edit(text, 'struct C42Object\n{\n    void BSTask_int64_DecRefCount();\n};\n', '')
        for counter in ('refCount', 'count'):
            field = f'    volatile long {counter};\n'
            text = edit(text, field + '    void BSTask_int64_DecRefCount();\n', field)
        # C46A40 is NOT a task. Its scene reference uses +4 and virtual slot 1.
        text = edit(text, 'struct NodeRef\n{\n    virtual void v0();',
                    'struct NodeRef\n{\n    long refs;\n    virtual void v0();')
        text = edit(text, 'FUN_00fdf1c0((char*)this + 4);', '_InterlockedIncrement(&refs);')
        text = edit(text, 'FUN_00fdf1c4((char*)this + 4)', '_InterlockedDecrement(&refs)')
        text = edit(text, '// Exe 0x00c46a40:', 'static_assert(offsetof(NodeRef, refs) == 4);\n// Exe 0x00c46a40:')
        text = edit(text, '// @fnv 0x00c46a40\n',
                    'static_assert(offsetof(FUN_00c46a40, node) == 0xac);\n// @fnv 0x00c46a40\n')
    return '#include "fnv_win32_task_reference.h"\n' + text
