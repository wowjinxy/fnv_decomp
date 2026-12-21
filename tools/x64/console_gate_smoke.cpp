// Only singleton access and the final display call are recorded here.
#include <cassert>
#include <cstdarg>
#include <cstddef>
#include <initializer_list>
#include <type_traits>
#include <vector>
#include "ConsoleManager.h"
#include "InterfaceManager.h"

static_assert(offsetof(InterfaceManager, bStateFlag0) == 0);
static_assert(sizeof(ConsoleManager) == 0x914 && offsetof(ConsoleManager, cVisible) == 0x38);
static_assert(std::is_signed_v<decltype(ConsoleManager::cVisible)>);

namespace {
enum Step { LookupUI, ProbeConsole, RequireConsole, Print };
std::vector<Step> steps;
alignas(InterfaceManager) unsigned char uiImage[sizeof(InterfaceManager)]{};
alignas(ConsoleManager) unsigned char consoleImage[sizeof(ConsoleManager)]{};
auto* const ui = reinterpret_cast<InterfaceManager*>(uiImage);
auto* const console = reinterpret_cast<ConsoleManager*>(consoleImage);
bool haveUI, haveConsole;
const char format[] = "%.3f %d %s";
const char label[] = "console probe";
}

InterfaceManager* __cdecl InterfaceManager_GetSingleton()
{
    steps.push_back(LookupUI);
    return haveUI ? ui : nullptr;
}

ConsoleManager* ConsoleManager::Instance(bool create)
{
    steps.push_back(create ? RequireConsole : ProbeConsole);
    if (create)
        haveConsole = true;
    return haveConsole ? console : nullptr;
}

void ConsoleManager::VPrintLine(const char* text, va_list args)
{
    steps.push_back(Print);
    assert(this == console && text == format);
    assert(va_arg(args, double) == -91.375);
    assert(va_arg(args, int) == -1234567);
    assert(va_arg(args, const char*) == label);
}

#include "console_gate.inl"

static void Check(int visibility, unsigned char verbose, std::initializer_list<Step> expected)
{
    console->cVisible = static_cast<signed char>(visibility);
    console->m_bVisible = console->bIsActive = visibility <= 0; // Decoys, not the visibility byte.
    assert(console->IsConsoleActive() == (visibility > 0));
    CombatController_SetShowVerboseMessages(verbose);
    assert(DAT_011f158c == verbose);
    steps.clear();
    Interface_PrintLine(format, -91.375, -1234567, label);
    assert(steps == std::vector<Step>(expected));
    assert(CombatController_GetShowVerboseMessages() == verbose);
    assert(console->cVisible == visibility);
    assert(console->m_bVisible == (visibility <= 0) && console->bIsActive == (visibility <= 0));
}

int main()
{
    assert(CombatController_GetShowVerboseMessages() == 0);
    haveConsole = true;
    Check(1, 1, {LookupUI});
    haveUI = true;
    ui->bStateFlag1 = true;
    Check(1, 1, {LookupUI, LookupUI});

    ui->bStateFlag0 = true;
    ui->bStateFlag1 = false;
    haveConsole = false;
    Check(1, 0, {LookupUI, LookupUI, ProbeConsole});
    assert(!haveConsole);
    Check(0, 0x80, {LookupUI, LookupUI, ProbeConsole, RequireConsole, Print});
    assert(haveConsole);

    for (const int value : {-128, -1, 0})
    {
        Check(value, 0, {LookupUI, LookupUI, ProbeConsole, RequireConsole});
        Check(value, 0xff, {LookupUI, LookupUI, ProbeConsole, RequireConsole, RequireConsole, Print});
    }
    for (const int value : {1, 127})
        Check(value, 0, {LookupUI, LookupUI, ProbeConsole, RequireConsole, RequireConsole, Print});
}
