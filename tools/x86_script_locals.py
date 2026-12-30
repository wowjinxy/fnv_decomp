"""Win32 script local-list construction, distinct from copying script definitions."""
from x86_doors import block, edit
from x86_script_cache import SCRIPT

LISTS = 'src/bscore/bssimplelist.cpp'
LOCAL_TYPES = '''template class BSSimpleList<ScriptVariableInfo*>;
template class BSSimpleList<ScriptLocalVariable*>;
'''
COPY = '''static_assert(sizeof(ScriptLocalVariable) == 0x18);
static_assert(offsetof(ScriptVariableInfo, data) == 0);
static_assert(offsetof(ScriptLocalVariable, uiID) == 0);
static_assert(offsetof(ScriptLocalVariable, fValue) == 8);
static_assert(offsetof(ScriptLocalVariable, m_bIsString) == 0x10);
static_assert(sizeof(BSSimpleList<ScriptLocalVariable*>) == 8);
static_assert(offsetof(Script, listVariables) == 0x4c);
static_assert(offsetof(ScriptLocals, m_pMasterScript) == 0);
static_assert(offsetof(ScriptLocals, m_pLocalList) == 0xc);

// @fnv 0x005ac150
ScriptLocalVariable::ScriptLocalVariable(ScriptVariableInfo* variable)
{
    // The PC copies the raw tag byte, not a normalized bool or the padding.
    auto& src = variable->data;
    *reinterpret_cast<unsigned char*>(&m_bIsString) =
        *reinterpret_cast<const unsigned char*>(&src.m_bIsString);
    uiID = src.uiID;
    fValue = src.fValue;
}

'''
BUILD = '''    auto* locals = new BSSimpleList<ScriptLocalVariable*>;
    auto* entry = GetVariableList();
    while (entry && entry->GetItem())
    {
        ScriptVariableInfo* variable = entry->GetItem();
        entry = entry->GetNext();
        auto* local = new ScriptLocalVariable(variable);
        locals->AddTail(local);
    }
    return locals;
}

'''


def script_locals(s, path):
    if path == LISTS:
        return edit(s, 'template class BSSimpleList<MobileObject*>;',
                    LOCAL_TYPES + 'template class BSSimpleList<MobileObject*>;')
    if path != SCRIPT:
        return s

    s = block(s, 'namespace fnv_005ac020 {', '// @fnv 0x005ac020', COPY)
    s = edit(s, '    using namespace fnv_005ac020;\n', '')
    s = block(s, '    S006815c0* pList;\n    fnv_005ac020::SoundListView* pNewList;',
              'namespace fnv_005ab930 {', BUILD)
    s = edit(s, 'void* __fastcall CopyVariableList(Script*);\n', '', 3)
    s = edit(s, 'the result of CopyVariableList(this)', 'the new local list')
    s = edit(s, '*reinterpret_cast<void**>(reinterpret_cast<char*>(sl) + 0xc) = CopyVariableList(this);',
             'sl->m_pLocalList = GetScriptEntryList();')
    s = edit(s, '*reinterpret_cast<Script**>(sl) = this;', 'sl->m_pMasterScript = this;')
    for scope in ('fnv_005aa090::', ''):
        s = edit(s, '(BSSimpleList<ScriptLocalVariable*>*)' + scope + 'CopyVariableList(m_pMasterScript);',
                 'm_pMasterScript->GetScriptEntryList();')
    return s
