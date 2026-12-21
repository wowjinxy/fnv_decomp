// No console rendering or script VM. Only settings, font and command tables are fixtures.
#include <cassert>
#include <climits>
#include <cstring>
#include "fnv_native_allocator.h"
#include "ConsoleManager.h"
#include "ScriptCompiler.h"
#include "ScriptFunctionInfo.h"
#include "console_strings.inl"
#include "ConsoleLines.inl"

static_assert(sizeof(ScriptFunctionInfo) == 0x28 && offsetof(ScriptFunctionInfo, m_eOutputType) == 8);
ScriptFunctionInfo g_scriptCommands[641]{}, DAT_0118e8e0[206]{};

namespace {
struct TestSetting
{
    int i;
    TestSetting* Int() { return this; }
} DAT_011d8d38, g_011d8d44, g_011d8d08;

int fontReads;
struct FontManager
{
    static FontManager* Instance() { static FontManager fonts; return &fonts; }
    FontManager* GetFont(int index)
    {
        assert(index == DAT_011d8d38.i - 1);
        ++fontReads;
        return this;
    }
    float GetHeight() const { return 14.875f; }
};

const char* reports[2];
unsigned reportCount;
}

void __cdecl ProgramFlow(const char* format, ...)
{
    // Publication precedes Init, but the compiler is still being constructed.
    auto* console = ConsoleManager::Instance(false);
    assert(console && !console->m_pScriptCompiler && reportCount < 2);
    reports[reportCount++] = format;
}

#include "console_lifetime.inl"

ScriptCommandView DAT_0118cb50[16]{};

static void CheckCommands()
{
    // Both PC tables include one diagnostic marker after the last searchable command.
    char empty[] = "", script[] = "LastScript", console[] = "LastConsole", marker[] = "EndMarker";
    for (auto& entry : DAT_0118cb50)
        entry.longName = entry.shortName = empty;
    auto seed = [&](auto& table, unsigned first) {
        for (auto& entry : table)
        {
            entry.pFunctionName = entry.m_pShortName = empty;
            entry.m_eOutputType = static_cast<SCRIPT_OUTPUT>(first++);
        }
    };
    seed(g_scriptCommands, 0x1000);
    seed(DAT_0118e8e0, 0x100);
    g_scriptCommands[639].pFunctionName = script;
    DAT_0118e8e0[204].m_pShortName = console;
    g_scriptCommands[640].pFunctionName = DAT_0118e8e0[205].pFunctionName = marker;
    for (unsigned i = 0; i != 640; ++i)
        assert(GetFunctionByOpcode(static_cast<SCRIPT_OUTPUT>(0x1000 + i)) == &g_scriptCommands[i]);
    for (unsigned i = 0; i != 205; ++i)
        assert(GetFunctionByOpcode(static_cast<SCRIPT_OUTPUT>(0x100 + i)) == &DAT_0118e8e0[i]);
    assert(!GetFunctionByOpcode(static_cast<SCRIPT_OUTPUT>(0x1280)));
    assert(!GetFunctionByOpcode(static_cast<SCRIPT_OUTPUT>(0x1cd)));
    ScriptWordView word{};
    strcpy_s(word.text, "lastscript");
    assert(ScriptCompiler_GetFunction(&word) && word.variableType == 'X' && word.functionCode == 0x127f);
    strcpy_s(word.text, "LASTCONSOLE");
    assert(ScriptCompiler_GetFunction(&word) && word.functionCode == 0x1cc);
    strcpy_s(word.text, marker);
    assert(!ScriptCompiler_GetFunction(&word) && word.functionCode == 0x1cc);
}

static void CheckCycle(int bad)
{
    fontReads = reportCount = 0;
    DAT_011d8d38.i = 2 + bad;
    g_011d8d44.i = -30 - bad;
    g_011d8d08.i = 119 + bad;
    g_scriptCommands[640].m_eOutputType = static_cast<SCRIPT_OUTPUT>((bad & 1) ? 0x127f : 0x1280);
    DAT_0118e8e0[205].m_eOutputType = static_cast<SCRIPT_OUTPUT>((bad & 2) ? 0x1cc : 0x1cd);
    assert(!ConsoleManager::Instance(false) && !fontReads && !reportCount);
    auto* console = ConsoleManager::Instance(true);
    assert(console && FnvMemory::Size(console) >= sizeof(*console));
    auto* compiler = console->m_pScriptCompiler;
    assert(compiler && FnvMemory::Size(compiler) >= sizeof(*compiler));
    assert(ConsoleManager::Instance(false) == console && ConsoleManager::Instance(true) == console);
    assert(console->m_pScriptCompiler == compiler && fontReads == 1);
    assert(reportCount == ((bad & 1) + ((bad >> 1) & 1)));
    if (bad & 1)
        assert(!strcmp(reports[0], "The script function list doesn't have all the names filled in.\r\n"));
    if (bad & 2)
        assert(!strcmp(reports[bad & 1], "The script console-command list doesn't have all the names filled in.\r\n"));
    assert(!console->bIsActive && !console->cVisible && !console->m_bRecordingBatch);
    assert(!console->m_iBatchCommandCount && !console->m_iCommandHistoryPosition && !console->m_iOutputLineCount);
    assert(console->iConsoleLineSpacing == 17);
    assert(console->m_iConsoleX == -30 - bad && console->m_iConsoleY == 119 + bad);
    for (char ch : console->m_acOutputFilename)
        assert(ch == 0);

    auto& output = console->m_kOutputLines;
    auto& history = console->m_kCommandHistory;
    assert(!output.m_pkHead && !output.m_pkTail && !output.LineCount());
    assert(!history.m_pkHead && !history.m_pkTail && !history.LineCount());
    BSStringT<char> first("first"), last("last");
    output.AppendOutput(first);
    history.AssignString(first);
    output.AppendOutput(last);
    history.AssignString(last);
    assert(output.LineCount() == 2 && history.LineCount() == 2);
    assert(!strcmp(output.m_pkHead->m_element.String(), "first"));
    assert(!strcmp(history.m_pkHead->m_element.String(), "last"));
    const void* owned[] = {console, compiler, output.m_pkHead, output.m_pkTail, history.m_pkHead, history.m_pkTail,
                           output.m_pkHead->m_element.String(), output.m_pkTail->m_element.String(),
                           history.m_pkHead->m_element.String(), history.m_pkTail->m_element.String()};
    for (const auto& item : owned)
    {
        assert(FnvMemory::Size(item));
        for (auto p = owned; p != &item; ++p)
            assert(*p != item);
    }
    DestroyMenuConsoleSingleton();
    assert(!ConsoleManager::Instance(false));
    for (auto item : owned)
        assert(!FnvMemory::Size(item));
    assert(!strcmp(first.String(), "first") && !strcmp(last.String(), "last"));
    DestroyMenuConsoleSingleton();
}

int main()
{
    assert(FnvMemory::Initialize());
    CheckCommands();
    DestroyMenuConsoleSingleton();
    NiTList_BSStringT_char___ peer;
    peer.AssignString(BSStringT<char>("independent"));
    for (int bad = 0; bad < 4; ++bad)
    {
        CheckCycle(bad);
        assert(peer.LineCount() == 1 && !strcmp(peer.m_pkHead->m_element.String(), "independent"));
    }
}
