"""Restore the PC combat singleton and its four distinct maps in native builds."""
import re


def _replace_body(source, signature, replacement=''):
    start = source.index(signature)
    end = source.index('\n}', start) + 2
    return source[:start] + replacement + source[end:]


# PC 00435DD0 returns the stored float, not a double or an actor-scale value.
# Only the five original direct call sites below were verified; their scoped
# declarations are deliberately retained so unrelated names cannot be rebound.
_COMBAT_TIMER_SITES = {
    'src/fallout/ai/combat/combatmanager.cpp': (
        ('fnv_00992d90', '00992d90', 'FUN_00992d90_shell::UpdateCombatMusic(',
         'float __cdecl CombatTimer_GetTimer();', '            ts1.FUN_00435de0(CombatTimer_GetTimer());'),
    ),
    'src/fallout/ai/combat/combatstate.cpp': (
        ('fnv_00997cf0', '00997cf0', 'CombatUpdate::CombatState_UpdateImmediateData(',
         'float CombatTimer_GetTimer();', '                timeA.FUN_00435de0(CombatTimer_GetTimer());'),
        ('fnv_0099e190', '0099e190', 'FUN_0099e190_cls::CombatState_FindBestDodgeLocation(',
         'float CombatTimer_GetTimer();', '    timer = CombatTimer_GetTimer();'),
    ),
    'src/fallout/ai/processlists.cpp': (
        ('fnv_009eb500', '009eb500', 'FUN_009eb500::FUN_009eb500(',
         'float __cdecl CombatTimer_GetTimer();', '    FloatValue fInitValue(CombatTimer_GetTimer());'),
    ),
    'src/staging/blk_00980000_od.cpp': (
        ('CombatPosition', '0099d480', 'bool CombatState_FindBestAdvanceLocation(',
         'float CombatTimer_GetTimer();', '    stateSlot21->time = CombatTimer_GetTimer();'),
    ),
}


# Exact worker-reviewed native-emitter input (normalized LF), before the
# current port_combat pass. In these four sources the insertion is at
# translation-unit scope with ordinary C++ linkage. A new outer namespace,
# extern "C", conditional, or other source drift requires a fresh review.
_TIMER_INPUT_SHA256 = {
    'src/fallout/ai/combat/combatmanager.cpp': '0d2a2d05211f5c60bc0459971bd134926bfebbcd795b0b3554c76f727c06b0aa',
    'src/fallout/ai/combat/combatstate.cpp': '7fd92679b91b55d203a59b677061ac31f038a5ed343a21303b899bb8560d2d4c',
    'src/fallout/ai/processlists.cpp': 'c397df1174dd3b6b1961c2592e6dfff75012106e187749aa7d2231c07ac8d6b2',
    'src/staging/blk_00980000_od.cpp': '61545210daab719bc7fdd0a98e874240e73f9c2fb7675301918037d5589bb8b5',
}


def _port_combat_timer_calls(source, path):
    sites = _COMBAT_TIMER_SITES.get(path)
    if not sites:
        return source
    from hashlib import sha256
    if sha256(source.encode('latin1')).hexdigest() != _TIMER_INPUT_SHA256[path]:
        raise ValueError(f'{path}: CombatTimer declaration context or source changed')
    edits = []
    for scope, address, signature, decl, line in sites:
        opening = f'namespace {scope} {{\n'
        marker = f'\n// @fnv 0x{address}\n'
        if source.count('\n' + opening) != 1 or source.count(marker) != 1:
            raise ValueError(f'{path}: ambiguous CombatTimer scope 0x{address}')
        ns = source.index('\n' + opening) + 1
        site = source.index(marker)
        body = source.index('\n{\n', site)
        end = source.index('\n}\n', body + 3)
        declaration_area = source[ns:site]
        if (declaration_area.count('\n' + decl + '\n') != 1
                or declaration_area.count('CombatTimer_GetTimer') != 1
                or source[site:body].count(signature) != 1
                or source[site + len(marker):end].count('// @fnv ') != 0
                or source[body:end].count('\n' + line + '\n') != 1
                or source[body:end].count('CombatTimer_GetTimer') != 1):
            raise ValueError(f'{path}: changed CombatTimer declaration or call in 0x{address}')
        edits.append((ns, source.index('\n' + line + '\n', body, end) + 1, line))
    for _, at, line in sorted(edits, key=lambda row: row[1], reverse=True):
        source = source[:at] + line.replace('CombatTimer_GetTimer()', '::CombatTimer_GetTimer()') + source[at + len(line):]
    # Introduce a declaration, never a body, immediately before the first
    # verified caller namespace. The original VC9 sources remain untouched.
    ns = min(e[0] for e in edits)
    return source[:ns] + 'float __cdecl CombatTimer_GetTimer();\n' + source[ns:]


def port_combat(source, path):
    source = _port_combat_timer_calls(source, path)
    if path == 'include/ActorCombatGroup.h':
        # PC 00985d10: slot zero, then the ID passed to the constructor.
        return source.replace('    int pad;', '    unsigned slot;\n    unsigned id;')
    if path == 'include/CombatManager.h':
        return source.replace('    void ResetFormData();', '''    CombatManager();
    void UpdateMainThread(bool);
    void ResetFormData();''')
    if path == 'include/CombatThreatMap.h':
        # 00991080 constructs CombatManager. The real 009a4fb0 map has
        # only an eight-byte lock after its hash-table base.
        source = source.replace('__declspec(novtable) CombatThreatMap', 'CombatThreatMap')
        a = source.index('    class ThreatPair')
        b = source.index('    CombatThreatMap();', a)
        source = source[:a] + '    ReadWriteLock Lock;\n' + source[b:]
        return (source.replace('    void InitThreatObjects();', '    void UpdateThreats(float now);')
                .replace('    void ClearAndDestroy(int);', '')
                .replace('    void ResetThreatObjects(int);', ''))
    if path == 'include/CombatTargetMap.h':
        return source.replace('    void CombatThreatMap_UpdateThreats();',
                              '    CombatTargetMap();\n    ~CombatTargetMap() override;')
    if path == 'include/CombatCoverMap.h':
        return ('#include "NiPointer.h"\nclass NiAVObject;\n' +
                source.replace('CoverMapPointer<CoverMapOwnerEx> spCoverSearchDebugGeometry;',
                               'NiPointer<NiAVObject> spCoverSearchDebugGeometry;')
                      .replace('    ~CombatCoverMap();', '    CombatCoverMap();\n    ~CombatCoverMap();'))
    if path == 'src/staging/blk_00960000_od.cpp':
        # 0096afc0 used a fixed four-byte stride. Native NiTMallocInterface
        # allocates by sizeof(T) and is paired with the same native Free.
        return _replace_body(source, 'template <>\nActorCombatGroup** NiTMallocInterface<ActorCombatGroup*>::Allocate(')
    if path == 'src/staging/blk_008c0000_od.cpp':
        owner = 'template <>\nBSSimpleArray<Actor*, 1024>::'
        source = source.replace(owner + '~BSSimpleArray();', '')
        source = _replace_body(source, owner + 'BSSimpleArray()')
        return _replace_body(source, owner + '~BSSimpleArray()')
    if path == 'src/staging/blk_00980000_od.cpp':
        source = _replace_body(source, 'void __thiscall CombatThreatMap::ResetThreatObjects(int)')
        a = source.index('struct ThreatObjA\n')
        b = source.index('struct CM993Key\n', a)
        source = source[:a] + source[b:]
        source, count = re.subn(r'(?ms)^template <>\nNiTMap(?:Base)?<[^\n]+ReservedCoverLocation[^\n]+\n\{.*?^\}', '', source)
        if count != 4:
            raise ValueError('Expected four original cover map specializations')
        a = source.index('    FUN_00991050_class* tmp =')
        b = source.index('\n}', a)
        return '#include "fnv_combat_api.h"\n' + source[:a] + '    ::FnvCombat::DestroyManager();' + source[b:]
    if path == 'src/fallout/ai/combat/combatcovermap.cpp':
        return source.replace('    FUN_00983130();', '    this->~CombatCoverMap();', 1)
    if path == 'src/fallout/ai/combat/combatthreatmap.cpp':
        return _replace_body(source, 'LocalCombatThreatMap::LocalCombatThreatMap()')
    if path == 'src/fallout/misc/saveload/bgssaveloadchangesmap.cpp':
        return _replace_body(source, 'BSSimpleArray<Actor*, 1024>* CombatTargetMap::GetTargetsForActor(')
    if path == 'src/fallout/ai/combat/combattargetmap.cpp':
        source = _replace_body(source, 'void CombatTargetMap::CombatThreatMap_UpdateThreats()')
        return '#include "fnv_combat_game.inl"\n' + source
    if path == 'src/fallout/misc/saveload/bgssaveloadglobaldata.cpp':
        return ('#include "fnv_combat_api.h"\n' + source
                .replace('((CombatManager*)BGSSaveLoadGlobalDataWorldspacePtr)->', '::g_011f1958->')
                .replace('::g_011f1958->FUN_00993800(', '::g_011f1958->Revert('))
    if path in ('src/fallout/ai/ailineartaskthreadmanager.cpp', 'src/fallout/misc/main.cpp'):
        if 'ailineartask' in path:
            source = _replace_body(source, 'void FUN_00991500_shell::CombatManager_Update(bool abTimeStopped)')
        else:
            source = source.replace('    CombatManager_Create();', '    ::CombatManager_Create();')
        return ('#include "fnv_combat_api.h"\n' + source
                .replace('reinterpret_cast<FUN_00991500_shell*>(BGSSaveLoadGlobalDataWorldspacePtr)->CombatManager_Update(', '::FnvCombat::Update(')
                .replace('DAT_011f1958->CombatManager_Update(', '::FnvCombat::Update(')
                .replace('CombatManager_UpdateCombatants(BGSSaveLoadGlobalDataWorldspacePtr);', '::FnvCombat::UpdateCombatants();')
                .replace('BGSSaveLoadGlobalDataWorldspacePtr->CombatManager_UpdateMainThread(', '::FnvCombat::UpdateMainThread('))
    if path == 'src/fallout/ai/combat/combatgroup.cpp':
        source = ('#include "fnv_combat_api.h"\n' + source
                  .replace('DAT_011f1958->', '::g_011f1958->')
                  .replace('g_011f1958->SwapAndDispatch(this, actor);',
                           '::g_011f1958->NotifyCombatGroupRemovedTarget(reinterpret_cast<ActorCombatGroup*>(this), static_cast<Actor*>(actor));')
                  .replace('reinterpret_cast<FUN_009926e0_shell*>(BGSSaveLoadGlobalDataWorldspacePtr)\n'
                           '        ->CombatManager_NotifyCombatGroupRemovedTarget(this, *reinterpret_cast<void**>(v));',
                           '::g_011f1958->NotifyCombatGroupRemovedTarget(reinterpret_cast<ActorCombatGroup*>(this), *reinterpret_cast<Actor**>(v));')
                  .replace('((S00992700*)BGSSaveLoadGlobalDataWorldspacePtr)->CombatManager_NotifyCombatGroupAddedMember(this, apActor);',
                           '::g_011f1958->AddCombatGroupMember(reinterpret_cast<ActorCombatGroup*>(this), reinterpret_cast<Actor*>(apActor));'))
        return source + '''
namespace FnvCombat {
void DestroyGroup(ActorCombatGroup* group, bool reset)
{
    if (reset)
        reinterpret_cast<FUN_00986b70_shell*>(group)->CombatGroup_StopCombat();
    delete group;
}
void UpdateGroup(ActorCombatGroup* group)
{
    if (group->CombatGroup_GetMemberCount())
        reinterpret_cast<FUN_00986150_shell*>(group)->CombatGroup_Update();
}
}
'''
    if path == 'src/fallout/ai/combat/combatmanager.cpp':
        # Replace integer address wrappers at 009926c0..00992700 and
        # 009929e0..00992b00. The map implementations now have one owner.
        # 00993a00 and 00993a80 are the same map operations used by
        # target notifications. Do not emit a second explicit specialization.
        a = source.index('template <>\nbool NiTMapBase<DFALL<NiTMapItem<Actor*, unsigned __int64>')
        b = source.index(' const;', a) + len(' const;')
        source = source[:a] + source[b:]
        a = source.index('// The actor-to-group mask map uses the Gamebryo map layout:')
        b = source.index('struct CombatMap\n', a)
        source = source[:a] + source[b:]
        a = source.index('struct CombatBox\n')
        b = source.index('struct CombatFlagHolder\n', a)
        source = source[:a] + source[b:]
        a = source.index('struct CombatOwner\n')
        b = source.index('// @fnv 0x009931a0', a)
        source = source[:a] + source[b:]
        source = (source.replace('CombatMapOwner::CombatManager_RemoveLocalActor((unsigned int)pActor);',
                                 'reinterpret_cast<CombatManager*>(this)->RemoveLocalActor(reinterpret_cast<Actor*>(pActor));')
                  .replace('CombatManager_AddLocalActor((unsigned int)apSpectator);',
                           'reinterpret_cast<CombatManager*>(this)->AddLocalActor(apSpectator);')
                  .replace('    void* h = map->GetFirstPos();',
                           '    auto* local = reinterpret_cast<CombatManager*>(this)->pLocalActorTargetingMap;\n'
                           '    void* h = local->GetFirstPos();')
                  .replace('map->GetNext(h, reinterpret_cast<Actor*&>(F), I);', 'local->GetNext(h, F, I);')
                  .replace('1ui64 << reinterpret_cast<unsigned int (__thiscall*)(ActorCombatGroup*)>(&ActorCombatGroup_GetIndex)(d)',
                           'd->slot < 64 ? (1ui64 << d->slot) : 0'))
        source = source.replace('if (BGSSaveLoadGlobalDataWorldspacePtr)', 'if (::g_011f1958)')
        source = source.replace('BGSSaveLoadGlobalDataWorldspacePtr = reinterpret_cast<TESWorldSpace*>(new CombatThreatMap());',
                                '::g_011f1958 = new CombatManager();')
        source = source.replace('void FUN_00991dc0_shell::CombatManager_UpdateCombatants()', 'void CombatManager::UpdateCombatants()')
        source = source.replace('((NiTPrimitiveArray<ActorCombatGroup*>*)this)->', 'CombatGroups.')
        source = source.replace('struct FUN_009932d0_shell\n', 'struct FUN_009932d0_shell : CombatManager\n')
        source = (source.replace('(char*)this + 0x34', '&iNextGroupID')
                  .replace('((S009a59e0*)*(void**)((char*)this + 0x14))->', 'pThreatMap->')
                  .replace('((CMView*)this)->m_pThreatMap', 'reinterpret_cast<ThreatShim*>(pThreatMap)')
                  .replace('((CMView*)this)\n            ->m_pActorCombatGroupMap->', 'pLocalActorTargetingMap->')
                  .replace('((S009a5f90*)((char*)this + 0x20))->', 'fCombatMusicStartedTimeStamp.')
                  .replace('((StampShim*)((char*)this + 0x20))->FUN_009a5ff0', 'fCombatMusicStartedTimeStamp.LoadGame')
                  .replace('reinterpret_cast<TimeoutTimer*>((char*)this + 0x24)->', 'CombatMusicStopTimer.')
                  .replace('reinterpret_cast<TimeoutTimer*>((char*)this + 0x2c)->', 'CombatMusicUpdateTimer.'))
        source = source.replace('void FUN_00991600_shell::CombatManager_UpdateMainThread(bool abTimeStopped)',
                                '} // namespace fnv_00991600\nvoid CombatManager::UpdateMainThread(bool abTimeStopped)')
        source = source.replace('}  // namespace fnv_00991600', '', 1)
        source = source.replace('reinterpret_cast<bool (__thiscall*)(ActorCombatGroup*)>(&ActorCombatGroup_FUN_00986c40)(pgroup)',
                                '!pgroup->CombatGroup_GetMemberCount()')
        source = source.replace('NiTArray_char_NiTMallocInterface_char_GetEffectiveSize(this)', 'CombatGroups.GetEffectiveSize()')
        source = source.replace('((FUN_00991770_obj*)this)->CombatManager_UpdateDebugGeometry();',
                                'reinterpret_cast<fnv_00991600::FUN_00991770_obj*>(this)->CombatManager_UpdateDebugGeometry();')
        source = source.replace('(*(NiTMap<Actor*, unsigned __int64>**)((char*)this + 0x10))',
                                'reinterpret_cast<CombatManager*>(this)->pLocalActorTargetingMap')
        return '#include "fnv_combat_api.h"\n' + source
    return source
