"""Bind the Win32 task map's retains and final releases, not every ObjA alias."""
from x86_doors import block, edit

TASKS = 'src/staging/blk_00c40000_od.cpp'
VARIANT = 'src/staging/blk_00c40000_od_ob1_variant.cpp'


def task_references(text, path):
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
        # C46A40 is NOT a task. Its scene reference uses +4 and virtual slot 1.
        text = edit(text, 'struct NodeRef\n{\n    virtual void v0();',
                    'struct NodeRef\n{\n    long refs;\n    virtual void v0();')
        text = edit(text, 'FUN_00fdf1c0((char*)this + 4);', '_InterlockedIncrement(&refs);')
        text = edit(text, 'FUN_00fdf1c4((char*)this + 4)', '_InterlockedDecrement(&refs)')
        text = edit(text, '// Exe 0x00c46a40:', 'static_assert(offsetof(NodeRef, refs) == 4);\n// Exe 0x00c46a40:')
        text = edit(text, '// @fnv 0x00c46a40\n',
                    'static_assert(offsetof(FUN_00c46a40, node) == 0xac);\n// @fnv 0x00c46a40\n')
    return '#include "fnv_win32_task_reference.h"\n' + text
