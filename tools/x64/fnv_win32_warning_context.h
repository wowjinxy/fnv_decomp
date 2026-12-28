#pragma once

// PC 00C3BD30 and 00C3C0C0 reset exactly 24 entries, not just named contexts.
namespace FnvWarnings {
extern unsigned char disabled[24];
void SetDisabled(unsigned context, unsigned char value);
unsigned char IsDisabled(unsigned context);
}

void MessageHandler_SetYesToAll(unsigned char value);
