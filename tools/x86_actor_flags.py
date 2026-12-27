"""Use the same Win32 actor value storage for CRT lifetime, registration and reads."""
from x86_doors import AI, SHARED, block, edit


QUERIES = '#include "fnv_actor_queries.h"\n'
MAPPING = '#include "fnv_modifier_mapping.h"\n'


def modifier_mapping(text):
    text = block(text, 'struct FUN_0066e920_Class\n', '// @fnv 0x00937fd0', '''// PC 011E0618, 011E074C and 011E0750, in the modifier-list unit.
int gModifierListIndex[77];
unsigned char gFastModifierMappingReady;
int gFastModifierCount;

''')
    text = edit(text, 'extern int DAT_011e0750;', '')
    text = edit(text, 'FUN_0066e920_Class* object = ActorValue_GetActorValueInfo(index);',
                'ActorValueInfo* object = ActorValue::GetActorValueInfo(static_cast<ActorValue::Index>(index));')
    text = edit(text, 'object->unk44 & 1', 'object->uFlags & 1')
    text = edit(text, 'DAT_011e0618', 'gModifierListIndex', 2)
    text = edit(text, 'DAT_011e074c', 'gFastModifierMappingReady', 2)
    return MAPPING + QUERIES + '#include "ActorValueInfo.h"\n' + text.replace('DAT_011e0750', 'gFastModifierCount')


def port_actor_flags(text, path):
    if path == 'include/ActorValueInfo.h':
        return edit(text, '#if defined(FNV_ACTORVALUE_DECLS_H)',
                    '#if defined(FNV_ACTORVALUE_DECLS_H) || defined(FNV_ACTOR_VALUE_CLASS)')
    if path == 'src/bscore/bssimplelist.cpp':
        return QUERIES + edit(text, 'ActorValueInfo* __cdecl GetActorValueInfo(Index);', '')
    if path == 'src/staging/blk_00920000_od.cpp':
        return '#define FNV_ACTOR_VALUE_CLASS\n' + modifier_mapping(text)
    if path in (AI + 'actor.cpp', AI + 'modifierlist.cpp'):
        text = '#define FNV_ACTOR_VALUE_CLASS\n' + QUERIES + text
    if path == AI + 'actor.cpp':
        text = edit(text, '::ActorValueInfo* GetActorValueInfo(int);', '')
        text = edit(text, 'pinfo = ActorValue::GetActorValueInfo(aiWhich);',
                    'pinfo = ::ActorValue::GetActorValueInfo(static_cast<::ActorValue::Index>(aiWhich));')
        return edit(text, 'if (ActorValue::GetFlag(aiWhich, 0x100))',
                    'if (::ActorValue::GetFlag(static_cast<::ActorValue::Index>(aiWhich), 0x100))')
    if path == AI + 'modifierlist.cpp':
        text = MAPPING + edit(text, 'extern "C" int gModifierListIndex[];', '', 2)
        text = edit(text, 'extern int DAT_011e0750;', '', 4)
        text = edit(text, 'ActorValueInfo* GetActorValueInfo(Index aeActorValueIndex);', '')
        return text.replace('DAT_011e0750', 'gFastModifierCount')
    if path == AI + 'playercharacter.cpp':
        text = edit(text, 'bool __cdecl ActorValue_IsFlagSet(int actorValue, unsigned int mask);', '')
        return QUERIES + edit(text, 'ActorValue_IsFlagSet(actorValue, 0x100)',
                              '::ActorValue::GetFlag(static_cast<::ActorValue::Index>(actorValue), 0x100)', 2)
    if path == SHARED + 'tesscriptfunctions.cpp':
        text = edit(text, 'extern bool __cdecl ActorValue_IsFlagSet(int, unsigned int);', '')
        return QUERIES + edit(text, 'ActorValue_IsFlagSet(id4, 0x80)',
                              '::ActorValue::GetFlag(static_cast<::ActorValue::Index>(id4), 0x80)')
    if path in ('include/original_global_object_initializers.h', SHARED + 'actorvalue_decls.h'):
        end = 'class GlobalObject_00680890' if path.startswith('include/') else 'extern GlobalObject_0066ef90'
        return block(text, 'class GlobalObject_0066ef90\n', end, '#include "fnv_actor_value_table.h"\n')
    if path == SHARED + 'magic/effectitemlist.cpp':
        return block(text, 'extern unsigned int* g_011d61c8[];', 'void _FNV_Warning(const char*);',
                     'bool __cdecl ActorValue_IsFlagSet(int, int);\n\n')
    if path == SHARED + 'actorvalue.cpp':
        text = QUERIES + edit(text, 'void* __cdecl ActorValue_GetActorValueInfo(int aiIndex)\n{\n    void* pinfo = 0;',
                              'ActorValueInfo* __cdecl ActorValue::GetActorValueInfo(Index aiIndex)\n{\n'
                              '    ActorValueInfo* pinfo = 0;')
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
static_assert(offsetof(ActorValueInfo, iEnumCount) == 0x98, "enumerated actor values");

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
