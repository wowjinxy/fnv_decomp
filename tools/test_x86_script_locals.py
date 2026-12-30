"""Exercise the PC local-list copy and cleanup through clone, reset and revert."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_script_locals import LISTS, SCRIPT


def run():
    s = source(SCRIPT)
    lists = source(LISTS)
    code = [r'''
#include <cassert>
#include <cstring>
#include <new>
#include "BSSimpleList.h"
#include "ScriptLocals.h"
#include "ScriptLocalVariable.h"
struct ScriptVariableInfo { ScriptLocalVariable data; };
ScriptLocalVariable::ScriptLocalVariable() {}
struct Script {
    char prefix[0x4C];
    BSSimpleList<ScriptVariableInfo*> listVariables;
    BSSimpleList<ScriptVariableInfo*>* GetVariableList();
    BSSimpleList<ScriptLocalVariable*>* GetScriptEntryList();
    ScriptLocals* GetOrCreateScriptLocals();
};
using MEM_CONTEXT = int;
struct AutoMemContext {
    AutoMemContext(int id, bool, const char*, int) { assert(id == 0x15); }
};
using AutoMemHelper = AutoMemContext;
int cleared;
void ScriptLocals::ClearActionFlags() { ++cleared; }
void __fastcall ScriptLocals_ClearActionList(void*) {}
void Deallocate(void*) { assert(false); }
namespace fnv_005aa090 { void _Deallocate(void*) { assert(false); } }
''', lists[lists.index('template <class T> BSSimpleList<T>::BSSimpleList()'):lists.index('#include <windows.h>')],
            method(source('src/fallout_shared/tesscriptfunctions.cpp'),
                   'BSSimpleList<ScriptVariableInfo*>* Script::GetVariableList()')]
    for sig in ('ScriptLocalVariable::ScriptLocalVariable(ScriptVariableInfo*',
                'ScriptLocals::ScriptLocals()', 'void __fastcall ScriptLocals_ClearVariableList(void* object)',
                'ScriptLocals::~ScriptLocals()', 'BSSimpleList<ScriptLocalVariable*>* Script::GetScriptEntryList()',
                'ScriptLocals* Script::GetOrCreateScriptLocals()', 'void ScriptLocals::ResetFormData(',
                'void ScriptLocals::Revert()'):
        code.append(method(s, sig))
    code.append(r'''
int main() {
    Script script{};
    auto* empty = script.GetOrCreateScriptLocals();
    assert(empty->m_pMasterScript == &script && empty->m_pLocalList->IsEmpty());
    delete empty;

    ScriptVariableInfo a{}, b{};
    a.data.uiID = 81;
    a.data.fValue = -12.5;
    b.data.uiID = 7;
    b.data.fValue = 8.125;
    auto bytes = [](ScriptLocalVariable& x) { return reinterpret_cast<unsigned char*>(&x); };
    bytes(a.data)[16] = 0xA5;
    alignas(ScriptLocalVariable) unsigned char storage[24];
    memset(storage, 0xCD, sizeof storage);
    auto* local = new(storage) ScriptLocalVariable(&a);
    assert(local->uiID == 81 && local->fValue == -12.5 && storage[16] == 0xA5);
    for (int i = 0; i < 24; ++i)
        if ((i >= 4 && i < 8) || i > 16) assert(storage[i] == 0xCD);

    auto* pa = &a;
    auto* pb = &b;
    script.listVariables.AddTail(pa);
    script.listVariables.AddTail(pb);
    auto* first = script.GetOrCreateScriptLocals();
    auto* second = script.GetOrCreateScriptLocals();
    auto verify = [&](ScriptLocals* x) {
        auto* head = x->m_pLocalList;
        auto* tail = head->GetNext();
        assert(head->GetItem() != &a.data && head->GetItem()->uiID == 81);
        assert(head->GetItem()->fValue == -12.5 && bytes(*head->GetItem())[16] == 0xA5);
        assert(tail && !tail->GetNext() && tail->GetItem() != &b.data);
        assert(tail->GetItem()->uiID == 7 && tail->GetItem()->fValue == 8.125);
    };
    verify(first);
    first->m_pLocalList->GetItem()->fValue = 11;
    verify(second);
    first->ResetFormData(nullptr);
    verify(first);
    first->m_pLocalList->GetNext()->GetItem()->uiID = 0;
    first->Revert();
    verify(first);
    assert(cleared == 2);
    ScriptLocals_ClearVariableList(first);
    assert(!first->m_pLocalList);
    delete first;
    verify(second);
    delete second;
    script.listVariables.m_item = nullptr;
    auto* stopped = script.GetScriptEntryList();
    assert(stopped->IsEmpty());
    delete stopped;
}
''')
    check('script_locals', '\n'.join(code), headers=('include/ScriptLocals.h', 'include/ScriptLocalVariable.h'))


if __name__ == '__main__':
    run()
