#pragma once

namespace FnvDX9 {
// PC A29680 is a bare C3. These callers supply either a literal or a
// format and diagnostic text, and clean up the stack themselves. Keep
// argument evaluation (including HRESULT lookups) but never format it.
__declspec(noinline) inline void __cdecl Diagnostic(const char*, ...) {}
}
