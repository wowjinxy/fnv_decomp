#include "fnv_win32_hk_symbols.h"
#include "hkMemoryRouter.h"
#include <cstring>

// This unit already includes Windows.h. Use the system directory only,
// never an arbitrary copy of the debug helper from the current directory.
namespace FnvHkTrace {
// @fnv 0x00da2840
void Symbols::open() {
    auto library = LoadLibraryExA("dbghelp.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    module = library;
    if (!library) {
        OutputDebugStringA("Havok StackTracer: hkStackTracer: Unable to load dbghelp.dll");
        return;
    }
    state = 1;
    initialize = reinterpret_cast<decltype(initialize)>(GetProcAddress(library, "SymInitialize"));
    refresh = reinterpret_cast<decltype(refresh)>(GetProcAddress(library, "SymRefreshModuleList"));
    if (!refresh)
        OutputDebugStringA("Havok StackTracer: Could not load symbol SymRefreshModuleList from dbghelp.dll, version too old, but will continue without it.");
    getOptions = reinterpret_cast<decltype(getOptions)>(GetProcAddress(library, "SymGetOptions"));
    setOptions = reinterpret_cast<decltype(setOptions)>(GetProcAddress(library, "SymSetOptions"));
    symbol = reinterpret_cast<decltype(symbol)>(GetProcAddress(library, "SymGetSymFromAddr"));
    walk = reinterpret_cast<decltype(walk)>(GetProcAddress(library, "StackWalk64"));
    functionTable = reinterpret_cast<decltype(functionTable)>(GetProcAddress(library, "SymFunctionTableAccess64"));
    moduleBase = reinterpret_cast<decltype(moduleBase)>(GetProcAddress(library, "SymGetModuleBase64"));
    line = reinterpret_cast<decltype(line)>(GetProcAddress(library, "SymGetLineFromAddr64"));
    cleanup = reinterpret_cast<decltype(cleanup)>(GetProcAddress(library, "SymCleanup"));
    setOptions(getOptions() | 0x80000010u);
    initialize(GetCurrentProcess(), nullptr, 1);
}

// @fnv 0x00da2b90
Tracer::Tracer(Symbols& storage) : functions(&storage) { functions->open(); }

// @fnv 0x00da2b30
void Tracer::refresh() {
    if (functions->refresh)
        functions->refresh(GetCurrentProcess());
}

// @fnv 0x00da2930
Tracer::~Tracer() {
    Symbols& s = *functions;
    if (s.module) {
        s.cleanup(GetCurrentProcess());
        auto library = static_cast<HMODULE>(s.module);
        s.initialize = nullptr;
        s.refresh = nullptr;
        s.getOptions = nullptr;
        s.setOptions = nullptr;
        s.symbol = nullptr;
        s.walk = s.functionTable = s.moduleBase = nullptr;
        s.line = nullptr;
        s.cleanup = nullptr;
        FreeLibrary(library);
        s.module = nullptr;
    }
}

// DA2D70: the compiler calls this only for a deleting destruction.
void Tracer::operator delete(void* p) noexcept {
    unsigned short bytes;
    std::memcpy(&bytes, static_cast<char*>(p) + 4, sizeof(bytes));
    hkMemoryRouter::getInstance().heap().blockFree(p, bytes);
}

// @fnv 0x00da2d20
int Tree::capture(Tracer* tracer) {
    unsigned buffer[64];
    int depth = tracer->capture(buffer, 64);
    return depth > 0 ? insert(buffer + 1, depth - 1) : 0;
}
}
