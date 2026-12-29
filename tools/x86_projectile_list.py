"""PC mobile-object list traversal and complementary projectile update phases."""
from x86_doors import block, edit

AI = 'src/fallout/ai/processlists.cpp'
STAGE = 'src/staging/blk_009a0000_od.cpp'
LISTS = 'src/bscore/bssimplelist.cpp'


def projectile_list(text, path):
    if path == LISTS:
        return text + '''
class MobileObject;
template<> void BSSimpleList<MobileObject*>::Remove(MobileObject* const& item)
{
    RemoveSourceItem(this, item);
}
template class BSSimpleList<MobileObject*>;
'''
    if path == 'include/Projectile.h':
        return edit(text, '    bool ProcessProjectile();', '''    bool ProcessProjectile();
    bool HasProjectileFlag(unsigned mask) const;
    void ProcessMovement(float delta);
    bool PostProcess(float delta);''')
    if path == 'src/fallout_shared/modelloader.cpp':
        # Move the sole 00444D00 implementation to the two projectile phases.
        return block(text, 'struct FUN_00444d00_Class\n', 'namespace fnv_00446f70 {', '')
    if path == STAGE:
        return block(text, 'class GameObject\n', 'void* __cdecl operator new(size_t uiSize, void* pvMem);',
                     '''static_assert(offsetof(Projectile, iFlags) == 0xC8);

// @fnv 0x00444d00
bool Projectile::HasProjectileFlag(unsigned mask) const
{
    return (iFlags & mask) != 0;
}

// @fnv 0x009bec10
void Projectile::ProcessMovement(float delta)
{
    if (!HasProjectileFlag(0x80))
        Update(delta);
}

// @fnv 0x009bec50
bool Projectile::PostProcess(float delta)
{
    if (HasProjectileFlag(0x80))
        Update(delta);
    // The game never propagates a removal request from the virtual call.
    return false;
}

''')
    if path != AI:
        return text
    text = block(text, 'struct TESFormList\n{\n    bool _ref_008256d0();\n    MobileObject**',
                 'struct FUN_00975f90_cls\n', '''static_assert(offsetof(ProcessLists, m_kMobileObjectList) == 0x70);

// @fnv 0x00975080
void __fastcall ProcessLists_PostProcessProjectiles(char* self)
{
    auto& list = reinterpret_cast<ProcessLists*>(self)->m_kMobileObjectList;
    if (list.IsEmpty())
        return;
    auto* previous = &list;
    auto* current = previous;
    while (current && !current->IsEmpty())
    {
        MobileObject* object = current->GetItem();
        auto* projectile = dynamic_cast<Projectile*>(object);
        if (projectile && projectile->PostProcess(0.0f))
        {
            list.Remove(object);
            // Removing the first item promotes its successor into the head.
            if (current != previous)
                current = previous->GetNext();
        }
        else
        {
            previous = current;
            current = current->GetNext();
        }
    }
}

''')
    text = block(text, 'struct FUN_009bec10_shell\n', 'struct Target96\n', '')
    return edit(text, '''            FUN_009bec10_shell* projectile = (FUN_009bec10_shell*)object;
            projectile->Projectile_ProcessMovement(0.0f);''',
                '            reinterpret_cast<::Projectile*>(object)->ProcessMovement(0.0f);')
