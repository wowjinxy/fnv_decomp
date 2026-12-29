// Exercise the real warning bodies. Intercept only the debugger output sink.
#include <windows.h>
#include <cassert>
#include <cstring>

static char output[1024];
static unsigned calls;

static void CaptureWarning(const char* text)
{
    ++calls;
    assert(strlen(text) < sizeof(output));
    strcpy_s(output, text);
    SetLastError(ERROR_INVALID_DATA);
}

#define OutputDebugStringA CaptureWarning
#include "fnv_warning.inl"
#undef OutputDebugStringA
#include "fnv_save_messages.inl"

static void Check(const char* expected)
{
    assert(GetLastError() == ERROR_BUSY);
#if FNV_TRACE_WARNINGS
    assert(calls == 1 && strcmp(output, expected) == 0);
#else
    assert(calls == 0);
#endif
    calls = 0;
    SetLastError(ERROR_BUSY);
}

int main()
{
    SetLastError(ERROR_BUSY);
    assert(Warning(SaveMessages::OversizedBlock, "test.cpp", 301) == 0);
    Check("[FNV warning] SAVELOAD: Save Game Block in file %s on line %i is greater than maximum short size\n");
    assert(Warning(6, "failure") == 0);
    Check("[FNV warning DIALOGUE:6] failure\n");
    assert(Warning(6, "hello %s", "actor") == 0);
    Check("[FNV warning DIALOGUE:6] hello %s\n");
    assert(Warning("100% %n %s") == 0);
    Check("[FNV warning] 100% %n %s\n");
    FNV_Warning("legacy %d", 5);
    Check("[FNV warning] legacy %d\n");
    assert(Warning(3, "AI: actor '%s' (%08X)", "actor", 7) == 0);
    Check("[FNV warning AI:3] AI: actor '%s' (%08X)\n");
    char fileMessage[] = "File 100% %n.esm is a higher version than this EXE can load.";
    FNV_Warning(fileMessage);
    Check("[FNV warning] File 100% %n.esm is a higher version than this EXE can load.\n");
    assert(Warning("MODELS: Unable to load CTL file") == 0);
    Check("[FNV warning] MODELS: Unable to load CTL file\n");
    assert(Warning(7, "quest") == 0);
    Check("[FNV warning QUESTS:7] quest\n");
    assert(Warning(11, "texture") == 0);
    Check("[FNV warning TEXTURES:11] texture\n");
    assert(Warning(18, "menu") == 0);
    Check("[FNV warning MENUS:18] menu\n");
    assert(Warning(22, "water") == 0);
    Check("[FNV warning WATER:22] water\n");
    assert(Warning(23, "end") == 0);
    Check("[FNV warning UNKNOWN:23] end\n");
    assert(Warning(-1, nullptr) == 0);
    Check("[FNV warning UNKNOWN:-1] (null)\n");
    char longText[2048];
    memset(longText, 'x', sizeof(longText));
    longText[sizeof(longText) - 1] = 0;
    assert(Warning(longText) == 0);
#if FNV_TRACE_WARNINGS
    assert(calls == 1 && strlen(output) == strlen("[FNV warning] \n") + 960);
    assert(output[strlen(output) - 1] == '\n');
#else
    assert(calls == 0);
    // The silent path cannot even look at the message.
    assert(Warning(reinterpret_cast<const char*>(1)) == 0);
#endif
    return 0;
}
