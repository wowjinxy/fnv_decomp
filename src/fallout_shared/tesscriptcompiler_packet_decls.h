// Script and console command tables include one end marker each.
#ifndef TESSCRIPTCOMPILER_PACKET_DECLS_H
#define TESSCRIPTCOMPILER_PACKET_DECLS_H
extern bool DAT_011c40c8;
template <class T> unsigned int BSStringLength(const T*);
#include "../../include/TESForm.h"
#include "../../include/ScriptFunctionInfo.h"
extern ScriptFunctionInfo DAT_0118e8e0[206];
extern ScriptFunctionInfo g_scriptCommands[641];
ScriptFunctionInfo* GetFunctionByOpcode(SCRIPT_OUTPUT output);
#endif
