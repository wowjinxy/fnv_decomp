"""Win32 script-runner lifetime and the header reads reached from 005AC190."""
from x86_doors import block, edit

SHARED = 'src/fallout_shared/'


def script_runner(text, path):
    if path == SHARED + 'tesscriptrunmanager.cpp':
        text = edit(text, 'extern "C" const char g_nestedScriptRunFormat[];', '''
// 0103D498: both runner paths use the same diagnostic.
extern "C" const char g_nestedScriptRunFormat[] =
    "SCRIPTS: Nested call to ScriptRunner::Run.  Script '%s' attempting to execute script '%s'.";

static_assert(sizeof(ScriptRunManager) == 8 && offsetof(ScriptRunManager, pCurrentRunner) == 4);
static_assert(sizeof(ScriptRunner) == 0xA4 && offsetof(ScriptRunner, m_scriptRunning) == 0x14);

// @fnv 0x0096a2d0
ScriptRunManager::ScriptRunManager() : m_pScriptRunner(nullptr), pCurrentRunner(nullptr)
{
}
''')
        return block(text, '// The shared runner header does not yet declare',
                     '// Creates a ScriptRunner if needed', '''// @fnv 0x005e2850
static bool __fastcall IsScriptRunnerActive(ScriptRunner* runner)
{
    return runner->m_scriptRunning != nullptr;
}

''')
    if path == SHARED + 'tesscript.cpp':
        return text + '''
static_assert(offsetof(Script, m_header) == 0x18 && sizeof(ScriptHeaderData) == 0x14);
static_assert(offsetof(ScriptHeaderData, dataSize) == 8 && offsetof(ScriptHeaderData, m_bEffect) == 0x11);

// @fnv 0x00500940
ScriptHeaderData* Script::GetHeader()
{
    return &m_header;
}
'''
    if path == SHARED + 'expression.cpp':
        return block(text, '    reinterpret_cast<ExpressionCharStackInit*>',
                     '// @fnv 0x00594b60', '''    // 00594B60 / 00594C60 initialize only the top, not the backing arrays.
    m_kOperatorStack.top = -1;
    m_kOperandStack.top = -1;
    m_eExpressionError = static_cast<EXPRESSION_ERROR>(0);
}

static_assert(offsetof(CExpression, m_kOperatorStack) == 0x404);
static_assert(offsetof(CExpression, m_kOperandStack) == 0x508);
static_assert(sizeof(CExpression) == 0x70C && sizeof(ExpressionValue) == 0x10);

// @fnv 0x00483710
// Only embedded values: the PC destructor returns without releasing anything.
CExpression::~CExpression() = default;

''')
    if path == SHARED + 'tesloadscreentype.cpp':
        text = edit(text, '((Script*)pcomp)->GetHeader(), 0x58', 'pcomp->data, sizeof(data)')
        return text + '\nstatic_assert(offsetof(TESLoadScreenType, data) == 0x18 && sizeof(TESLoadScreenType::data) == 0x58);\n'
    if path == SHARED + 'tesconditionfunctions.cpp':
        # The other users of 00500940 here have list forms, not scripts.
        text = edit(text, 'Script* plistform = (Script*)pform;', 'auto* plistform = (::BGSListForm*)pform;')
        text = edit(text, '*)plistform->GetHeader()', '*)&plistform->m_kFormList')
        text = edit(text, '((Script*)pformlist)->GetHeader()', '&((::BGSListForm*)pformlist)->m_kFormList', 2)
        text = edit(text, '((Script*)plistform)->GetHeader()', '&((::BGSListForm*)plistform)->m_kFormList')
        return '#include "BGSListForm.h"\nstatic_assert(offsetof(BGSListForm, m_kFormList) == 0x18);\n' + text
    if path == 'src/staging/blk_005e0000_od.cpp':
        text = edit(text, 'extern "C" char g_nestedScriptRunFormat[];', 'extern "C" const char g_nestedScriptRunFormat[];')
        text = edit(text, 'void Warning_005b5e40(const char* fmt, int a, int b);', '')
        text = edit(text, 'virtual int v130();', 'virtual const char* v130();')
        text = edit(text, 'Warning_005b5e40(g_nestedScriptRunFormat,', '::Warning(g_nestedScriptRunFormat,')
        text = block(text, 'struct Big79\n', 'struct Runner\n', '')
        return '#include "FnvWarning.h"\n#include "ExpressionEvaluator.h"\n' + edit(text, 'Big79 vb;', 'CExpression vb;')
    return text
