"""Win32 process startup: the Actor views of three folded form/reference reads."""
from x86_doors import block, edit


def actor_fields(text, path):
    if path == 'src/fallout/ai/actor.cpp':
        # Retain the existing Actor declarations used by other translation units.
        # Neither of these folded functions operates on a file or save buffer.
        return text + '''
static_assert(offsetof(Actor, m_Extra) == 0x44, "actor extra data");
static_assert(offsetof(Actor, data) + offsetof(PlacedObjectInfo, m_pPlacedObject) == 0x20, "placed form");
static_assert(offsetof(Actor, iFormFlags) == 0x08, "actor form flags");

// @fnv 0x005d43c0
void* Actor::BSFile_GetDevice()
{
    return &m_Extra;
}

// @fnv 0x007af430
BaseForm* Actor::BGSSaveFormBuffer_GetForm()
{
    return reinterpret_cast<BaseForm*>(data.m_pPlacedObject);
}

// @fnv 0x00440d80
bool Actor::FUN_00440d80()
{
    return TESForm::IsDeleted();
}
'''
    if path == 'src/fallout/ai/processlists.cpp':
        text = edit(text, 'void __cdecl Script_InitActionList(::Actor*, void*);',
                    'void __cdecl Script_InitActionList(::TESObjectREFR*, ::ExtraDataList*);')
        return edit(text, 'Script_InitActionList(actor, actor->BSFile_GetDevice());',
                    'Script_InitActionList(actor, &actor->m_Extra);')
    if path == 'src/fallout_shared/extradatalist.cpp':
        text = block(text, 'struct FUN_00418830_shell : public ExtraDataList\n',
                     '// Returns the ScriptLocals pointer stored',
                     'static_assert(offsetof(ExtraScript, m_pLocals) == 0x10, "script locals");\n\n')
        return block(text, 'ScriptLocals* FUN_00418830_shell::ExtraDataList_GetScriptLocals()', '\n}',
                     '''ScriptLocals* ExtraDataList::ExtraDataList_GetScriptLocals()
{
    auto* script = static_cast<ExtraScript*>(GetExtraData(0x0D));
    return script ? script->m_pLocals : nullptr;''')
    return text
