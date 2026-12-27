"""Use the same Win32 actor value storage for CRT lifetime, registration and reads."""
from x86_doors import AI, SHARED, block, edit


QUERIES = '#include "fnv_actor_queries.h"\n'
MAPPING = '#include "fnv_modifier_mapping.h"\n'
MENUS = 'src/fallout/interface/menus/'

# Exact receiver, index, mask and multiplicity from the 00406D70 call sites.
# Other methods named GetFlag in these units include unrelated process flags.
READS = {
    AI + 'actor.cpp': (
        ('P09AV::GetFlag', 'aiWhich', '0x100', 3),
        ('P09AV::GetFlag', 'av', '0x100', 1),
        ('AVFlagsStand::GetFlag', 'av', '0x100', 1),
        ('ActorValue_IsFlagSet', 'aiAV', '0x100', 1),
        ('ActorValue_IsFlagSet', 'index', '0x100', 1),
    ),
    AI + 'highprocess.cpp': (
        ('P09AV::GetFlag', '(int)which', '0x100', 1),
        ('P09AV::GetFlag', 'aiWhich', '0x100', 1),
        ('FUN_00406d70_cdecl', 'a2', '0x100', 1),
    ),
    AI + 'middlelowprocess.cpp': (
        ('ActorValue::GetFlag', 'aiWhich', '0x100', 1),
        ('P09AV::GetFlag', 'aiArg', '0x100', 1),
        ('P09AV::GetFlag', '(int)index', '0x100', 1),
        ('P09AV::GetFlag', 'aiWhich', '0x100', 1),
        ('P09AV::GetFlag', 'aiWhich', '0x200', 1),
        ('ActorValue_IsFlagSet', 'aiIndex', '0x100', 1),
    ),
    AI + 'playercharacter.cpp': (
        ('ActorValue_IsFlagSet', 'av', '0x100', 1),
        ('ActorValue_IsFlagSet', 'av', '0x200', 1),
        ('ActorValue_IsFlagSet', 'actorValue', '0x100', 2),
    ),
    MENUS + 'chargenmenu.cpp': (('fnv_00753b10::ActorValue_IsFlagSet', 'skill', '8192', 1),),
    MENUS + 'levelupmenu.cpp': (
        ('ActorValue::GetFlag', 'aeActorValue', '0x200', 1),
        ('ActorValue_IsFlagSet', 'iSkillId', '0x2000', 1),
    ),
    MENUS + 'statsmenu.cpp': (('P09AV::GetFlag', 'eindex', '0x2000', 2),),
    SHARED + 'tescreature.cpp': (('fnv_005fa200::P09AV::GetFlag', 'index', '0x400', 1),),
    SHARED + 'magic/effectitemlist.cpp': (('ActorValue_IsFlagSet', 'iValueVal', '0x200', 1),),
    SHARED + 'tesscriptfunctions.cpp': (
        ('ActorValue_IsFlagSet', 'id4', '0x80', 1),
        ('ActorValue_IsFlagSet', 'uiA', '0x4000', 1),
        ('ActorValue_IsFlagSet', 'actorValue', '0x4000', 1),
        ('ActorValue::GetFlag', 'm_eAssociatedActorValue', '0x4000', 1),
        ('ActorValue::GetFlag', 'm_eAssociatedActorValue', '0x200', 1),
        ('::ActorValue::GetFlag', 'actorValue', '0x4000', 1),
    ),
}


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
    if path in READS:
        text = QUERIES + text
        for name, index, mask, count in READS[path]:
            text = edit(text, f'{name}({index}, {mask})',
                        f'::ActorValue::GetFlag(static_cast<::ActorValue::Index>({index}), {mask})', count)
    if path == 'include/ActorValueInfo.h':
        return edit(text, '#if defined(FNV_ACTORVALUE_DECLS_H)',
                    '#if defined(FNV_ACTORVALUE_DECLS_H) || defined(FNV_ACTOR_VALUE_CLASS)')
    if path == 'src/bscore/bssimplelist.cpp':
        return QUERIES + edit(text, 'ActorValueInfo* __cdecl GetActorValueInfo(Index);', '')
    if path == 'src/staging/blk_00920000_od.cpp':
        return '#define FNV_ACTOR_VALUE_CLASS\n' + modifier_mapping(text)
    if path in (AI + 'actor.cpp', AI + 'modifierlist.cpp'):
        text = '#define FNV_ACTOR_VALUE_CLASS\n' + text
    if path == AI + 'actor.cpp':
        text = edit(text, '::ActorValueInfo* GetActorValueInfo(int);', '')
        text = edit(text, 'pinfo = ActorValue::GetActorValueInfo(aiWhich);',
                    'pinfo = ::ActorValue::GetActorValueInfo(static_cast<::ActorValue::Index>(aiWhich));')
        return edit(text, 'if (ActorValue::GetFlag(aiWhich, 0x100))',
                    'if (::ActorValue::GetFlag(static_cast<::ActorValue::Index>(aiWhich), 0x100))')
    if path == AI + 'modifierlist.cpp':
        text = QUERIES + MAPPING + edit(text, 'extern "C" int gModifierListIndex[];', '', 2)
        text = edit(text, 'extern int DAT_011e0750;', '', 4)
        text = edit(text, 'ActorValueInfo* GetActorValueInfo(Index aeActorValueIndex);', '')
        return text.replace('DAT_011e0750', 'gFastModifierCount')
    if path == AI + 'playercharacter.cpp':
        text = edit(text, 'if (MAVGetFlag(aeAV, 0x100))',
                    'if (::ActorValue::GetFlag(static_cast<::ActorValue::Index>(aeAV), 0x100))')
        return edit(text, 'bool __cdecl ActorValue_IsFlagSet(int actorValue, unsigned int mask);', '')
    if path == SHARED + 'tesscriptfunctions.cpp':
        return edit(text, 'extern bool __cdecl ActorValue_IsFlagSet(int, unsigned int);', '')
    if path in ('include/original_global_object_initializers.h', SHARED + 'actorvalue_decls.h'):
        end = 'class GlobalObject_00680890' if path.startswith('include/') else 'extern GlobalObject_0066ef90'
        return block(text, 'class GlobalObject_0066ef90\n', end, '#include "fnv_actor_value_table.h"\n')
    if path == SHARED + 'magic/effectitemlist.cpp':
        return block(text, 'extern unsigned int* g_011d61c8[];', 'void _FNV_Warning(const char*);', '')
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

// Registers all built-in actor values''')
    return text
