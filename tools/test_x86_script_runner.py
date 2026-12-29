"""Run the Win32 action-list dispatcher, stubbing only external script services."""
from test_x86_actor_stop import source, method
from test_x86_pair_map import check
from x86_script_runner import SHARED


def run():
    manager = source(SHARED + 'tesscriptrunmanager.cpp')
    expression = source(SHARED + 'expression.cpp')
    routines = '\n'.join((
        manager[manager.index('extern "C" const char g_nestedScriptRunFormat'):manager.index('static_assert(sizeof(ScriptRunManager)')],
        method(manager, 'ScriptRunManager::ScriptRunManager()'),
        method(manager, 'ScriptRunManager::~ScriptRunManager()'),
        method(manager, 'ScriptRunner::ScriptRunner()'),
        method(manager, 'static bool __fastcall IsScriptRunnerActive('),
        method(manager, 'bool ScriptRunManager::ScriptRunManager_InitActionList('),
        method(manager, 'bool ScriptRunner::RunScript('),
        method(source(SHARED + 'tesscript.cpp'), 'ScriptHeaderData* Script::GetHeader()'),
        method(expression, 'CExpression::CExpression()'),
        next(line for line in expression.splitlines() if line.startswith('CExpression::~CExpression()')),
    ))
    check('script_runner', r'''
#include <cassert>
#include <cstring>
#include <new>
#include "ScriptRunner.h"
#include "ScriptExecutor.h"
#include "ScriptHeaderData.h"

class TESObjectREFR {
public:
    TESObject* GetObjectReference() { return nullptr; }
};
class ScriptLocals {};
class Script {
public:
    ScriptHeaderData m_header{};
    bool initialized = true;
    ScriptHeaderData* GetHeader();
    bool GetInitialized() { return initialized; }
    const char* GetName() { return "test"; }
};
static int warnings, releases, evaluations;
static ScriptRunner* shared;
static bool nested, invalid;
static TESObjectREFR owner;
static ScriptLocals vars;
static int Warning(const char* format, const char*, const char*) {
    assert(strstr(format, "Nested call"));
    return ++warnings;
}
void _Deallocate(void* p) {
    assert(p == shared);
    ++releases;
    ::operator delete(p);
}
bool ScriptRunner::GetNextLine(Script* script, SCRIPT_OUTPUT&, unsigned& cursor, int& size,
                               TESObjectREFR**, bool skip) {
    assert(!skip && script == m_scriptRunning && !cursor && m_currentVars == &vars);
    assert((this != shared) == nested);
    size = 4;
    return !invalid;
}
bool ScriptRunner::EvaluateLine(Script*, SCRIPT_OUTPUT, TESObjectREFR* object, int& size,
                                unsigned offset, unsigned&, unsigned line, bool endian, bool init) {
    assert(object == &owner && size == 4 && !offset && line == 1 && !endian && init);
    ++evaluations;
    return true;
}
''' + routines + r'''
int main() {
    alignas(CExpression) unsigned char memory[sizeof(CExpression)];
    memset(memory, 0x56, sizeof(memory));
    auto* expr = new(memory) CExpression;
    assert(!expr->m_eExpressionError && expr->m_kOperatorStack.top == -1 && expr->m_kOperandStack.top == -1);
    assert(memory[4] == 0x56 && memory[0x404] == 0x56 && memory[0x508] == 0x56);
    unsigned char before[sizeof(memory)];
    memcpy(before, memory, sizeof(memory));
    expr->~CExpression();
    assert(!memcmp(before, memory, sizeof(memory)));
    Script first, second;
    assert(first.GetHeader() == &first.m_header);
    {
        ScriptRunManager manager;
        assert(!manager.m_pScriptRunner && !manager.pCurrentRunner);
        assert(manager.ScriptRunManager_InitActionList(&first, &owner, &vars));
        shared = manager.m_pScriptRunner;
        assert(shared && !IsScriptRunnerActive(shared) && !evaluations);
        first.m_header.dataSize = 4;
        assert(manager.ScriptRunManager_InitActionList(&first, &owner, &vars));
        assert(manager.m_pScriptRunner == shared && evaluations == 1);
        shared->m_scriptRunning = &first;
        nested = true;
        second.m_header.dataSize = 4;
        assert(manager.ScriptRunManager_InitActionList(&second, &owner, &vars));
        assert(shared->m_scriptRunning == &first && evaluations == 2 && !warnings);
        assert(!shared->RunScript(&second, &owner, &vars) && warnings == 1);
        shared->m_scriptRunning = nullptr;
        nested = false;
        invalid = true;
        assert(shared->RunScript(&second, &owner, &vars));
        assert(!second.m_header.dataSize && !shared->m_scriptRunning && evaluations == 2);
        assert(!shared->RunScript(nullptr, &owner, &vars));
        first.initialized = false;
        assert(!shared->RunScript(&first, &owner, &vars));
    }
    assert(releases == 1);
}
''')


if __name__ == '__main__':
    run()
