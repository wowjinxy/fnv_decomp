"""Win32 high-process follower update: package targets, not combat targets."""
from x86_doors import SHARED, block, edit
from x86_process_phases import ACTOR, FRAME, PROCESSES

EXTRA = SHARED + 'extradatalist.cpp'
PLAYER = 'extern PlayerCharacter* _g_thePlayer; // 011DEA3C\n'


def frame_followers(s, path):
    if path == 'include/Actor.h':
        return edit(s, '    TESObjectREFR* GetCombatOpponent();', '''    TESObjectREFR* GetCombatOpponent();
    TESObjectREFR* GetCurrentPackageTarget();
    void AddFollower(Actor*);''')
    if path == 'include/ExtraDataList.h':
        # Do not bind AddFollowerActor here: 0067EB6F calls RemoveFollower.
        return edit(s, '    void AddFollowerActor(Actor* actor);',
                    '    void AddFollowerActor(Actor* actor);\n    void AddFollower(Actor*);')
    if path == FRAME:
        s = edit(s, '    void FUN_0096e9b0();\n', '')
        return edit(s, 'reinterpret_cast<Service*>(&::g_processLists)->FUN_0096e9b0();',
                    '::g_processLists.UpdateFollowerTempList();', 2)
    if path == PROCESSES:
        start = s.index('void ProcessLists::UpdateFollowerTempList()')
        end = s.index('\n}', start) + 2
        body = edit(s[start:end], 'actor->GetCombatOpponent()', 'actor->GetCurrentPackageTarget()', 2)
        body = edit(body, 'target != pPlayer', 'target != ::_g_thePlayer')
        body = edit(body, 'actor->SetCombatOpponent(', 'actor->AddFollower(')
        s = s[:start] + body + s[end:]
        return edit(s, '// @fnv 0x0096e9b0',
                    PLAYER + 'static_assert(offsetof(ProcessLists, m_kObjectReferenceList) == 0x78);\n'
                    '// @fnv 0x0096e9b0')
    if path == ACTOR:
        s = block(s, 'struct FUN_00881650_shell : public Actor', '// @fnv 0x00881650', '''
static_assert(offsetof(MobileObject, pCurrentProcess) == 0x68);
static_assert(offsetof(BaseProcess, m_kProcessData) == 4);
static_assert(offsetof(ActorPackageContext, pTarget) == 8);

''')
        s = block(s, 'TESObjectREFR* FUN_00881650_shell::Actor_GetCurrentPackageTarget()', '\n}',
                  '''TESObjectREFR* Actor::GetCurrentPackageTarget()
{
    return pCurrentProcess ? pCurrentProcess->m_kProcessData.pTarget : nullptr;''')
        s = block(s, 'struct FUN_008bc790_shell : public Actor', '// @fnv 0x008bc790',
                  'static_assert(offsetof(TESObjectREFR, m_Extra) == 0x44);\n')
        s = edit(s, 'void FUN_008bc790_shell::Actor_AddFollower(', 'void Actor::AddFollower(')
        return edit(s, 'reinterpret_cast<ExtraDataList_helper*>(GetExtraData())->ExtraDataList_AddFollower(apFollower);',
                    'GetExtraData()->AddFollower(apFollower);')
    if path == EXTRA:
        return block(s, 'namespace fnv_00422480 {', '}  // namespace fnv_00422480',
                     INSERT).replace('}  // namespace fnv_00422480', '')
    return s


INSERT = PLAYER + '''#include "../../include/BSSimpleList.h"
static_assert(sizeof(ExtraFollower) == 0x10 && offsetof(ExtraFollower, list) == 0xC);
static_assert(sizeof(BSSimpleList<Actor*>) == 8);

// @fnv 0x00422480
void ExtraDataList::AddFollower(Actor* actor)
{
    if (actor == reinterpret_cast<Actor*>(::_g_thePlayer))
        return;
    auto* extra = static_cast<ExtraFollower*>(GetExtraData(0x1D));
    if (!extra)
    {
        extra = new ExtraFollower;
        AddExtra(extra);
    }

    // 005F65D0 compares even a null item and follows the chain to its end.
    auto* head = extra->list;
    for (auto* node = head; node; node = node->m_pkNext)
        if (node->m_item == actor)
            return;

    // 005AE3D0 rejects null, reuses the head and pushes its prior value
    // down one node. Keep the list typed; no string-list cast.
    if (!actor)
        return;
    if (head->m_item)
    {
        auto* prior = new BSSimpleList<Actor*>;
        prior->m_item = head->m_item;
        prior->m_pkNext = head->m_pkNext;
        head->m_pkNext = prior;
    }
    head->m_item = actor;
}
'''
