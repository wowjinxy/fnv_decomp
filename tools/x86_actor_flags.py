"""Use the same Win32 actor value storage for CRT lifetime, registration and reads."""
from x86_doors import SHARED, block, edit


def port_actor_flags(text, path):
    if path in ('include/original_global_object_initializers.h', SHARED + 'actorvalue_decls.h'):
        end = 'class GlobalObject_00680890' if path.startswith('include/') else 'extern GlobalObject_0066ef90'
        return block(text, 'class GlobalObject_0066ef90\n', end, '#include "fnv_actor_value_table.h"\n')
    if path == SHARED + 'magic/effectitemlist.cpp':
        return block(text, 'extern unsigned int* g_011d61c8[];', 'void _FNV_Warning(const char*);',
                     'bool __cdecl ActorValue_IsFlagSet(int, int);\n\n')
    if path == SHARED + 'actorvalue.cpp':
        text = edit(text, 'void __fastcall ActorValue_ClearActorValueSlots_Thunk(int)',
                    'GlobalObject_0066ef90::~GlobalObject_0066ef90()')
        text = edit(text, 'extern ActorValueInfo* DAT_011d61c8[0x4d];', '')
        text = edit(text, 'DAT_011d61c8[i]', 'g_011d61c8.values[i]', 3)
        text = edit(text, '((void**)&g_011d61c8)[aiIndex]', 'g_011d61c8.values[aiIndex]')
        text = edit(text, 'bool __cdecl ActorValue_IsFlagSet(int, unsigned int);', '')
        text = edit(text, 'ActorValue_IsFlagSet(aiWhich, 0x20)',
                    'ActorValue::GetFlag(static_cast<ActorValue::Index>(aiWhich), 0x20)')
        return edit(text, '// Registers all built-in actor values', '''bool DAT_011d6154 = false;
static_assert(offsetof(ActorValueInfo, uFlags) == 0x44, "actor value flags");

// 00406D70 is an unchecked lookup; callers pass a registered index.
bool __cdecl ActorValue::GetFlag(Index index, unsigned int mask)
{
    return (g_011d61c8.values[index]->uFlags & mask) != 0;
}

bool __cdecl ActorValue_IsFlagSet(int index, int mask)
{
    return ActorValue::GetFlag(static_cast<ActorValue::Index>(index), static_cast<unsigned int>(mask));
}

// Registers all built-in actor values''')
    return text
