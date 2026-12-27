#include "FnvWarning.h"

#if defined(FNV_TRACE_WARNINGS) && FNV_TRACE_WARNINGS
#include <cstdio>
#include <windows.h>

namespace
{
    // PC 011AC320 and Xbox 8324AD18 agree on the order. These are warning
    // contexts, not message IDs or the channel used by the output routine.
    const char* const warningContexts[] = {
        "DEFAULT", "COMBAT", "ANIMATION", "AI", "SCRIPTS", "SAVELOAD", "DIALOGUE", "QUESTS",
        "PACKAGES", "EDITOR", "MODELS", "TEXTURES", "PLUGINS", "MASTERFILE", "FORMS", "MAGIC",
        "SHADERS", "PATHFINDING", "MENUS", "AUDIO", "CELLS", "HAVOK", "WATER"
    };

    void TraceWarning(const char* message, const int* context)
    {
        DWORD error = GetLastError();
        // Some callers pass preformatted strings or unverified arguments.
        // Never interpret the supplied text as a format or walk its varargs.
        char line[1024];
        const char* text = message ? message : "(null)";
        if (context)
        {
            const unsigned index = static_cast<unsigned>(*context);
            const char* name = index < sizeof(warningContexts) / sizeof(warningContexts[0])
                                   ? warningContexts[index] : "UNKNOWN";
            std::snprintf(line, sizeof(line), "[FNV warning %s:%d] %.960s\n", name, *context, text);
        }
        else
        {
            std::snprintf(line, sizeof(line), "[FNV warning] %.960s\n", text);
        }
        OutputDebugStringA(line);
        SetLastError(error);
    }
}
#endif

int __cdecl Warning(const char* message, ...)
{
#if defined(FNV_TRACE_WARNINGS) && FNV_TRACE_WARNINGS
    TraceWarning(message, nullptr);
#endif
    return 0;
}

int __cdecl Warning(int context, const char* message, ...)
{
#if defined(FNV_TRACE_WARNINGS) && FNV_TRACE_WARNINGS
    TraceWarning(message, &context);
#endif
    return 0;
}

// Older translation units declare this same text-first call with a void result.
// Forward the template only; the diagnostic never consumes varargs.
void __cdecl FNV_Warning(const char* message, ...)
{
    Warning(message);
}
