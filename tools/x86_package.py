"""Win32 AI package type reads. Keep private views separate from TESPackage."""
import re
from pathlib import Path

from x86_doors import edit


# Each selected caller uses TESPackage for all of its FUN_0041ca90 calls.
# Other functions in the same units use unrelated local declarations.
CALLERS = {
    'src/fallout/ai/highprocess.cpp': {
        '008e7c70': 4, '008ecf20': 1, '008ed420': 1, '008ebc60': 4,
        '008e0f80': 3, '008e8600': 6, '008f2610': 1, '00902290': 1,
        '008eeec0': 22, '008e9640': 8, '008e5e90': 7, '008f7070': 3,
        '008f3940': 1, '008dddf0': 1, '008f4020': 3, '008da420': 1,
    },
    'src/fallout/ai/middlehighprocess_gs_nogs_rtm_variant.cpp': {'00917df0': 1},
    'src/fallout/interface/menus/companionwheelmenu.cpp': {'00756980': 3},
}


# Verified package reads on private views. Only retype the receiver of
# this specific call. Other operations may still depend on its local type.
VIEWS = {
    'src/fallout/ai/actor.cpp': {
        '00886360': ('FUN_0041ca90', {'((ActorUpdateProcessView*)pCurrentProcess)->vfn_22c()': 1}),
        '008a61b0': ('FUN_0041ca90', {'form': 1}),
        '0089a760': ('FUN_0041ca90', {'package': 1}),
        '008a3100': ('FUN_0041ca90', {'((ProcessView*)pCurrentProcess)->ActionState()': 1}),
        '008a02d0': ('FUN_0041ca90', {'result': 1}),
        '008a40e0': ('FUN_0041ca90', {'package': 1}),
        '0089d900': ('FUN_0041ca90', {'((KillSupport::ResObj*)res98)': 1}),
        '008a5580': ('FUN_0041ca90', {'form30': 1}),
        '00897de0': ('FUN_0041ca90', {'existingSlot1': 1}),
        '00881680': ('GetPackType', {'pRunOncePackage': 2, 'ppack': 1}),
        '00893340': ('GetPackType', {'ppack': 2}),
        '008a5d10': ('GetPackType', {'pCell': 1}),
        '008b0520': ('GetPackType', {'ppack': 2}),
        '00881860': ('FUN_0041ca90', {'control5': 1}),
        '00883240': ('GetPackType', {'package': 1, 'process->Package()': 1}),
        '00883800': ('FUN_0041ca90', {'currentPackage': 1, 'FUN_009344a0()': 1}),
        '00884110': ('GetPackType', {'package': 1}),
        '0088b7f0': ('get', {'m_pkPackage->GetPackageData()': 1}),
        '008935f0': ('GetPackType', {'currentPackage6': 2}),
        '008a3ed0': ('Type', {'package2': 2}),
        '008a6ce0': ('FUN_0041ca90', {'target': 1}),
        '008b1070': ('GetPackType', {'package2': 2, 'current': 1}),
        '008ba600': ('Type', {'package': 2}),
        '00895110': ('FUN_0041ca90', {'recoveryPackage': 2, 'attackPackage': 2}),
        '00881d30': ('FUN_0041ca90', {'package25': 1}),
        '00891360': ('GetPackType', {'ba': 2}),
        '00882b90': ('FUN_0041ca90', {'pkPackage': 1, 'm_pkProcess->GetCurrentPackage()': 1}),
        '00888b50': ('GetType', {'qAXSCg': 2}),
        '008a6650': ('FUN_0041ca90', {'ppack': 4}),
        '00893a40': ('FUN_0041ca90', {'package35': 2}),
    },
    'src/fallout/ai/highprocess.cpp': {
        '00962620': ('TestC', {'((B9054Ref*)item->FUN_009344a0())': 1}),
        '008dd980': ('FUN_0041ca90', {'package2': 1}),
        '008dfa10': ('FUN_0041ca90', {'tmp1bcLocal0': 1}),
        '009001c0': ('Query', {'v8': 1}),
        '008ddac0': ('FUN_0041ca90', {'a': 1}),
        '008ec460': ('FUN_0041ca90', {'process': 1, 'first': 1}),
        '008dbe30': ('GetPackType', {'((PackX*)this->GetRunOncePackage())': 1, 'pCurPackage': 3, 'pRunPackage': 9, 'pEndPackageZ3': 1}),
    },
    'src/fallout/ai/middlehighprocess.cpp': {
        '0091ab30': ('FUN_0041ca90', {'apPackage': 1}),
        '00915bc0': ('FUN_0041ca90', {'h': 1}),
        '00916880': ('FUN_0041ca90', {'reinterpret_cast<PackageCalls*>(pkg)': 1}),
        '0091aca0': ('FUN_0041ca90', {'package': 2}),
        '00916df0': ('FUN_0041ca90', {'l': 1}),
        '0091ae00': ('FUN_0041ca90', {'pB': 1}),
        '0091bc60': ('FUN_0041ca90', {'actor_->FUN_009344a0()': 1, 'package3': 1, 'finished': 2}),
        '0091d3c0': ('FUN_0041ca90', {'pPackage': 1}),
        '0091d810': ('FUN_0041ca90', {'package': 1}),
        '0091f130': ('FUN_0041ca90', {'package2': 3}),
        '0091fb30': ('FUN_0041ca90', {'q': 1}),
        '009213e0': ('FUN_0041ca90', {'anim': 3}),
        '00929960': ('FUN_0041ca90', {'curPkg7': 1}),
        '00915f10': ('FUN_0041ca90', {'pPackage': 1, '((shared_types::TESPackage*)GetCurrentPackage())': 1}),
        '00918ee0': ('FUN_0041ca90', {'pPkg': 1}),
        '00919f60': ('FUN_0041ca90', {'((PackageProcedureAccess*)p)': 11, '((PackageProcedureAccess*)h->FUN_009344a0())': 1}),
        '00919320': ('FUN_0041ca90', {'package34': 3}),
        '00917df0': ('FUN_0041ca90', {'pPackage7': 1}),
        '0091c810': ('FUN_0041ca90', {'pTargetPackageRes': 1}),
    },
    'src/fallout/ai/mobileobject.cpp': {
        '009339a0': ('FUN_0041ca90', {'form4': 1}),
    },
    'src/fallout/ai/movement/detailedactorpathhandler.cpp': {
        '009e6900': ('GetPackType', {'pTarget->GetPkg()': 1}),
    },
    'src/fallout/ai/processlists.cpp': {
        '009711e0': ('GetType', {'pExtraData': 1}),
        '0096d520': ('FUN_0041ca90', {'process': 2}),
        '00976680': ('FUN_0041ca90', {'objD4': 1, 'objC8': 1, 'pkgTmp8': 1, 'objD7': 1, 'objC2': 1, 'pkgTmp2': 1}),
        '0096dcb0': ('FUN_0041ca90', {'actor2->FUN_008d8520()->state()': 1}),
        '00971c30': ('FUN_0041ca90', {'package4': 1, '_current': 1}),
        '0096eb40': ('f41ca90', {'pPkg': 2}),
    },
    'src/fallout_shared/bgsdehydration.cpp': {
        '005fa330': ('FUN_0041ca90', {'pkEntryCur': 1, 'pkPackageCur': 1, '((AAPackage*)pkActorVal->FUN_009344a0())': 2}),
    },
    'src/fallout_shared/package.cpp': {
        '00673a40': ('FUN_0041ca90', {'this': 2}),
        '00674fd0': ('FUN_0041ca90', {'this': 1}),
        '00675360': ('GetPackType', {'this': 1}),
        '00676390': ('FUN_0041ca90', {'this': 1}),
        '006784f0': ('GetPackType', {'pkg3': 1}),
        '00672f20': ('FUN_0041ca90', {'this': 1}),
        '006787e0': ('FUN_0041ca90', {'this': 1}),
    },
    'src/fallout_shared/package_ctx_variant.cpp': {
        '00674930': ('GetPackType', {'this': 1}),
    },
    'src/fallout_shared/tesconditionfunctions.cpp': {
        '005a1770': ('FUN_0041ca90', {'pItem': 1}),
        '005a4f30': ('FUN_0041ca90', {'reinterpret_cast<Proc*>(pActor->FUN_008d8520())->GetPkg()': 1}),
        '005a0b60': ('Index', {'sel->GetSub()': 1}),
    },
    'src/fallout_shared/tesobjectrefr.cpp': {
        '006751a0': ('GetPackType', {'this': 1}),
        '00935f60': ('FUN_0041ca90', {'pPackageCur': 2, 'pCurrent': 1}),
    },
    'src/fallout_shared/tesscriptfunctions.cpp': {
        '005c8740': ('Type', {'package5': 1}),
    },
    'src/staging/blk_00880000_od.cpp': {
        '00884ae0': ('FUN_0041ca90', {'t': 2}),
    },
    'src/staging/blk_00960000_od.cpp': {
        '00967da0': ('FUN_0041ca90', {'form': 1}),
    },
    'src/staging/blk_00980000_od.cpp': {
        '009839b0': ('FUN_0041ca90', {'action': 4, 'candidatePosition': 2}),
    },
    'src/fallout/ai/lowprocess.cpp': {
        '00907ab0': ('FUN_0041ca90', {'d': 1}),
        '00911b00': ('get', {'((PkgShell*)pA_2)': 1, '((PkgShell*)pA8)': 2}),
        '0090ec70': ('FUN_0041ca90', {'form4': 1}),
    },
    'src/fallout/ai/middlehighprocess_gs_nogs_rtm_variant.cpp': {
        '00915f10': ('FUN_0041ca90', {'pPackage': 1, 'GetCurrentPackage()': 1}),
        '0091c810': ('FUN_0041ca90', {'pTargetPackageRes': 1}),
    },
}


# Units with local views but no definition of the global TESPackage.
EXTRA = {
    'src/fallout/ai/combatcontroller.cpp': {
        '00980ae0': ('GetPackType', {'reinterpret_cast<Package*>(apCurrentPackage)': 1}),
    },
    'src/fallout/ai/highprocess_rtti_variant.cpp': {
        '008db810': ('FUN_0041ca90', {'current': 1}),
    },
    'src/fallout/ai/middlehighprocess_rtm_variant.cpp': {
        '00922670': ('FUN_0041ca90', {'f': 1}),
    },
    'src/fallout/interface/interface.cpp': {
        '008a7760': ('FUN_0041ca90', {'active': 1}),
    },
    'src/fallout/magic/commandeffect.cpp': {
        '0080b8f0': ('FUN_0041ca90', {'reinterpret_cast<ResultRef*>(w3)': 1}),
        '0080b850': ('get', {'pkPackage3': 1}),
    },
    'src/fallout_shared/extradatalist.cpp': {
        '0041c930': ('FUN_0041ca90', {'apPack': 3}),
    },
    'src/fallout_shared/extradatalist_rtti2_variant.cpp': {
        '004235e0': ('FUN_0041ca90', {'x->package': 1}),
    },
    'src/fallout_shared/package_rtti_variant.cpp': {
        '008bed50': ('GetPackType', {'process->GetAssignedPackage()': 1, 'GetCurrentPackage()': 1}),
    },
    'src/fallout_shared/tesform.cpp': {
        '0067acd0': ('GetType', {'this': 1}),
    },
    'src/fallout_shared/tesobjectweap.cpp': {
        '00523150': ('GetPackType', {'process39->package()': 1}),
    },
    'src/havok/unplaced/loadedareabound.cpp': {
        '00972d30': ('FUN_0041ca90', {'tmp26': 3}),
    },
    'src/staging/blk_00940000_od.cpp': {
        '00954a70': ('Type', {'package': 3}),
    },
}


def view_calls(s, path):
    owner = '::TESPackage'
    if path in EXTRA:
        s = '#include "TESPackage.h"\n' + s
    if path == 'src/fallout/ai/actor.cpp':
        # 008C0050 passes the package in ECX, not a stack argument.
        s = edit(s, 'FUN_0041ca90(::FUN_008d8520(this)->vfn_27c())',
                 'reinterpret_cast<::TESPackage*>(::FUN_008d8520(this)->vfn_27c())->GetPackType()')
    if path == 'src/fallout/ai/middlehighprocess.cpp':
        owner = '::shared_types::TESPackage'
        header = '#include "../../../include/TESPackage.h"'
        s = edit(s, header, header + '\n#include "fnv_x86_package_type.inl"')
    for addr, (method, receivers) in VIEWS.get(path, EXTRA.get(path, {})).items():
        start = s.index('// @fnv 0x' + addr)
        end = s.index('\n}', start)
        body = s[start:end]
        for receiver, count in receivers.items():
            call = ('' if receiver == 'this' else receiver + '->') + method + '()'
            pattern = r'(?<![\w>.])' + re.escape(call)
            read = f'reinterpret_cast<{owner}*>({receiver})->GetPackType()'
            body, found = re.subn(pattern, read, body)
            if count != found:
                raise ValueError(f'{path} {addr}: expected {count} {call}, found {found}')
        s = s[:start] + body + s[end:]
    return s


# 009344A0: the receiver is a MobileObject, not a process. The destination
# views used by this unit can differ even within the same enclosing function.
# PC caller -> (old method, result view or None for TESPackage, receivers).
# Only rewrite calls verified on the actor. In particular, a bare virtual
# GetCurrentPackage() in a process routine can read a different slot.
CURRENT = {
    'src/fallout/ai/actor.cpp': {
        '008b2170': ('FUN_009344a0', 'Pkg2170', {'other': 1}),
        '00881d30': ('FUN_009344a0', 'Package89', {'this': 1}),
        '00897de0': ('FUN_009344a0', None, {'this': 1}),
        '008d2db0': ('FUN_009344a0', 'TargetInfo', {'this': 2}),
        '008a9940': ('FUN_009344a0', 'ActorLoadPackageReceiver', {'this->': 1}),
        '008a6650': ('FUN_009344a0', 'FleePackageView', {'((FleePackageActorView*)this)': 1}),
        '008b19c0': ('FUN_009344a0', 'FUN_009edd80', {'this': 1}),
        '00899cb0': ('FUN_009344a0', 'void', {'this': 1}),
        '00883800': ('FUN_009344a0', 'TransitionPackage', {'this': 2}),
        '008d2800': ('GetAssignedPackage', 'Pkg8d2800', {'this': 2}),
        '008a2ed0': ('GetCurrentPackage', None, {'this': 1}),
        '0089fb80': ('GetCurrentPackage', None, {'((fnv_0089fb80::Actor*)this)': 1}),
        '008a6730': ('GetCurrentPackage', None, {'reinterpret_cast<ActorHelper*>(this)': 2}),
        '008a6210': ('GetCurrentPackage', None, {'reinterpret_cast<ActorPkgHelper*>(this)': 1}),
        '008a20d0': ('GetCurrentPackage', None, {'((ActorStub*)aTargetAngle)': 1}),
        '008a6170': ('GetCurrentPackage', None, {'pThis': 1}),
        '00893190': ('GetCurrentPackage', 'Package8931', {'this': 2}),
        '008bc7f0': ('GetCurrentPackage', None, {'this': 1}),
        '008d24f0': ('GetCurrentPackage', None, {'this': 4}),
        '008a3ed0': ('Package', 'TargetPackage', {'this': 1}),
        '008b1070': ('m_kProcessData', 'MatchPackage', {'second6': 1}),
    },
    'src/fallout/ai/character.cpp': {
        '008bf7b0': ('FUN_009344a0', None, {'this': 2}),
        '008d2a80': ('FUN_009344a0', 'AssignedPackageView', {'this': 2}),
    },
    'src/fallout/ai/combat/projectile.cpp': {
        '009ab390': ('FUN_009344a0', 'PVPackage', {'pkActor': 1}),
    },
    'src/fallout/ai/highprocess.cpp': {
        '008e8600': ('FUN_009344a0', None, {'fnv_008e8600::DAT_011dea3c': 2}),
        '008dfa10': ('FUN_009344a0', None, {'p1cLocal57': 1}),
        '00962620': ('FUN_009344a0', None, {'item': 2}),
        '008ec460': ('FUN_009344a0', None, {'actorTmp': 2, 'actor': 2}),
        '008f4020': ('FUN_009344a0', None, {'actor18': 1}),
        '008da420': ('FUN_009344a0', None, {'((Actor*)g_thePlayer)': 2}),
    },
    'src/fallout/ai/highprocess_rtti_variant.cpp': {
        '008db810': ('FUN_009344a0', None, {'apActor': 1}),
    },
    'src/fallout/ai/lowprocess.cpp': {
        '0090ec70': ('FUN_009344a0', 'PkgForm', {'actor': 1}),
        '0090e970': ('FUN_009344a0', None, {'targetActor': 1}),
    },
    'src/fallout/ai/middlehighprocess.cpp': {
        '0091bc60': ('FUN_009344a0', 'RunningPackage', {'actor_': 6}),
        '00919f60': ('FUN_009344a0', None, {'h': 1}),
        '00917df0': ('GetCurrentPackage', None, {'apActor': 1}),
        '0091fd90': ('GetProcessTarget', None, {'pkTarget': 1, 'apActor': 1}),
    },
    'src/fallout/ai/middlehighprocess_gs_nogs_rtm_variant.cpp': {
        '00917df0': ('GetCurrentPackage', None, {'apActor': 1}),
    },
    'src/fallout/ai/mobileobject.cpp': {
        '009344d0': ('FUN_009344a0', 'Package', {'c': 1}),
        '00935480': ('GetCurrentPackage', 'xPkg', {'this': 1}),
    },
    'src/fallout/ai/processlists.cpp': {
        '00973590': ('FUN_009344a0', None, {'((::Actor*)actor)': 3}),
        '00976680': ('FUN_009344a0', 'Obj', {'objB4': 3, 'item5': 2}),
        '00971c30': ('FUN_009344a0', 'ZPack', {'actor': 1}),
        '009719e0': ('GetCurrentPackage', None, {'pActor': 1}),
        '009711e0': ('GetExtra', 'R9711', {'ref': 1}),
        '0096f600': ('GetProcessTarget', 'SandboxTargetInfo',
                     {'((ActorTargetSource*)bed1)': 4, '((ActorTargetSource*)ti6)': 3}),
        '00972840': ('Package', 'PackageView', {'actor': 2}),
    },
    'src/fallout/ai/sandboxpackage.cpp': {
        '009f5070': ('FUN_009344a0', None, {'actor': 1}),
        '009f56b0': ('GetCurrentPackage', None, {'state.actor': 1}),
        '009f4700': ('GetCurrentPackage', None, {'apActor': 2}),
        '009f54d0': ('GetCurrentPackage', None, {'apActor': 1}),
        '009f43c0': ('GetProcessTarget', 'SandboxTargetInfo', {'((ActorTargetSource*)apActor)': 1}),
    },
    'src/fallout/interface/menus/companionwheelmenu.cpp': {
        '00756980': ('FUN_009344a0', None, {'player2': 5}),
    },
    'src/fallout/interface/menus/dialogmenu.cpp': {
        '00761A20': ('GetCurrentPackage', None, {'apSpeaker': 1}),
    },
    'src/fallout/magic/magicballprojectile.cpp': {
        '00933d20': ('GetCurrentPackage', None, {'first7': 1, 'second': 1}),
    },
    'src/fallout_shared/bgsdehydration.cpp': {
        '005fa330': ('FUN_009344a0', None, {'pkActivator': 1, 'pkActorVal': 3}),
    },
    'src/fallout_shared/modelloader.cpp': {
        '004419a0': ('GetCurrentPackage', 'MLPackage', {'pTaskActor': 1}),
    },
    'src/fallout_shared/package.cpp': {
        '006784f0': ('GetCurrentPackage', 'PickPackage', {'actor': 1}),
    },
    'src/fallout_shared/package_rtti_variant.cpp': {
        '008bed50': ('GetCurrentPackage', 'P', {'this': 4, 'locationX': 1}),
    },
    'src/fallout_shared/packagelist.cpp': {
        '0067e780': ('GetCurrentPackage', None, {'apActor': 1}),
        '0067ec40': ('GetCurrentPackage', None, {'actor': 1}),
    },
    'src/fallout_shared/tesconditionfunctions.cpp': {
        '005a1770': ('FUN_009344a0', None, {'pActor': 1}),
        '005a0b60': ('GetSub', 'Sub', {'sel': 2}),
    },
    'src/fallout_shared/tesnpc.cpp': {
        '00606540': ('FUN_009344a0', None, {'actor': 1}),
    },
    'src/fallout_shared/tesobjectrefr.cpp': {
        '00935f60': ('FUN_009344a0', 'DlgPackage', {'this': 2}),
        '005710c0': ('FUN_009344a0', 'ModelEquipment', {'actor89': 1}),
    },
    'src/fallout_shared/tesobjectweap.cpp': {
        '00523150': ('GetCurrentPackage', 'FirePackage', {'actor19': 1}),
    },
    'src/fallout_shared/tessaveloadgame.cpp': {
        '008591b0': ('FUN_009344a0', None, {'actor': 1}),
    },
    'src/fallout_shared/tesscriptfunctions.cpp': {
        '005c8740': ('GetAssignedPackage', 'Package', {'actor3': 1}),
    },
    'src/havok/unplaced/loadedareabound.cpp': {
        '00972d30': ('FUN_009344a0', None, {'j': 1}),
    },
    'src/staging/blk_00880000_od.cpp': {
        '008855f0': ('FUN_009344a0', 'TargetInfo', {'this': 1}),
    },
    'src/staging/blk_008a0000_od.cpp': {
        '008bf500': ('GetCurrentPackage', 'CurPkg', {'this': 2}),
    },
    'src/staging/blk_00960000_od.cpp': {
        '00967da0': ('FUN_009344a0', 'void', {'ref': 1}),
    },
}


def current_package_calls(s, path):
    if path not in CURRENT:
        return s
    if path == 'src/fallout/ai/actor.cpp':
        s = edit(s, 'fnv_008bcc80::FUN_009344a0(this)',
                 'static_cast<::MobileObject*>(this)->GetCurrentPackage()')
        s += '\n#include "fnv_x86_actor_process.inl"\n'
    elif path == 'src/fallout/ai/mobileobject.cpp':
        # The PC dialogue check calls the same read-only, non-const method.
        s = edit(s, 'TESPackage* package = GetCurrentPackage();',
                 'TESPackage* package = const_cast<MobileObject*>(this)->GetCurrentPackage();')
    elif path in ('src/fallout/interface/menus/dialogmenu.cpp',
                  'src/fallout_shared/package_rtti_variant.cpp'):
        s = '#include "MobileObject.h"\n' + s
    for address, (method, view, receivers) in CURRENT[path].items():
        # TESNPC has an earlier forward declaration with the same marker.
        start = s.rindex('// @fnv 0x' + address)
        end = s.index('\n}', start)
        body = s[start:end]
        for receiver, count in receivers.items():
            prefix = '' if receiver == 'this' else receiver.removesuffix('->') + '->'
            old = prefix + method + '()'
            ptr = receiver.removesuffix('->')
            call = f'reinterpret_cast<::MobileObject*>({ptr})->GetCurrentPackage()'
            if view:
                call = f'reinterpret_cast<{view}*>({call})'
            body, found = re.subn(r'(?<![\w>.])' + re.escape(old), call, body)
            if found != count:
                raise ValueError(f'{path} {address}: expected {count} {old}, found {found}')
        s = s[:start] + body + s[end:]
    return s


# 00678610 and 00674D40: retain the private package producer, but read
# the returned object with TESPackage's type switch and PackData flag.
GREETING = {
    'src/fallout/ai/actor.cpp': {
        '00882b90': {'m_pkProcess->GetCurrentPackage()': 1},
        '00886360': {'((ActorUpdateProcessView*)pCurrentProcess)->vfn_22c()': 1},
        '00881510': {'((Obj*)result)': 1},
        '00893190': {'GetCurrentPackage()': 1},
        '008a6a40': {'package': 1},
        '00883240': {'process->Package()': 1},
        '008d24f0': {'((ProcessVtbl*)GetProcess())->v27c()': 1},
        '008ac680': {'ppack': 1},
        '008d2db0': {'FUN_009344a0()': 1},
        '008d2800': {'GetAssignedPackage()': 1},
        '00881680': {'ppack': 1},
    },
    'src/fallout/ai/character.cpp': {
        '008d2a80': {'FUN_009344a0()': 1},
        '008bf7b0': {'((TargetBF*)FUN_009344a0())': 1},
    },
    'src/fallout/ai/highprocess.cpp': {
        '00901990': {'this->GetCurrentPackage()': 1},
        '008dfa10': {'((MobileObject*)p1cLocal57)->GetCurrentPackage()': 1},
        '008eeec0': {'this->GetCurrentPackage()': 1, 'after7e': 3},
        '008f4020': {'this->GetCurrentPackage()': 1},
    },
    'src/fallout/ai/lowprocess.cpp': {
        '0090ec70': {'form4': 1},
        '00911b00': {'((PkgShell*)pA_2)': 1, '((PkgShell*)pA8)': 1},
        '0090e970': {'package2': 1},
    },
    'src/fallout/ai/middlehighprocess.cpp': {
        '00916df0': {'((P114Package*)((MobileObject*)f)->GetCurrentPackage())': 1},
        '00916880': {'reinterpret_cast<PackageCalls*>(runningPackage)': 1},
        '0091bc60': {'GetInfo()': 1},
        '00919f60': {'((PackageProcedureAccess*)p)': 1},
    },
    'src/fallout/interface/menus/companionwheelmenu.cpp': {
        '00756980': {'player2->FUN_009344a0()': 1},
    },
    'src/fallout_shared/package_rtti_variant.cpp': {
        '008bed50': {'package2': 1, 'GetCurrentPackage()': 1},
    },
    'src/staging/blk_008a0000_od.cpp': {
        '008bf500': {'GetCurrentPackage()': 1},
    },
}


USE_ITEM = {'0091c810': {'pTargetPackageRes': 1, 'm_pReference->FUN_008d8520()->FUN_vt27c()': 1}}
COMPLETE = {
    'src/fallout/ai/actor.cpp': {'00883800': {'package2': 1}},
    'src/fallout/ai/highprocess.cpp': {
        '008dfa10': {'tmp1bcLocal0': 1},
        '008e0f80': {'packageTmp': 4},
        '008f2610': {'targetPackage': 1, '((const BaseProcess*)target->FUN_008d8520())->GetOneTimePackage()': 1},
        '008f4020': {'this->GetCurrentPackage()': 1},
    },
    'src/fallout/ai/middlehighprocess.cpp': {
        '00916df0': {'l': 1, '((P114Package*)static_cast<const BaseProcess*>(other2->GetCurrentAIProcess())->GetOneTimePackage())': 1},
        '0091d3c0': {'pPackage': 1},
        '0091bc60': {'GetInfo()': 1},
        '00919f60': {'((PackageProcedureAccess*)p)': 1,
                     '((PackageProcedureAccess*)(shared_types::TESPackage*)GetCurrentPackage())': 1},
        '00918ee0': {'pPkg': 1},
        '0091ae00': {'((PkgB*)pB)': 2},
        **USE_ITEM,
    },
    'src/fallout/ai/middlehighprocess_gs_nogs_rtm_variant.cpp': USE_ITEM,
    'src/fallout/ai/middlelowprocess.cpp': {'0092d050': {'GetAssignedPackage()': 1}},
    'src/fallout/ai/processlists.cpp': {
        '0096f600': {'((FUN_00674d40_shell*)((ActorTargetSource*)bed1)->GetProcessTarget())': 1,
                     '((FUN_00674d40_shell*)((ActorTargetSource*)ti6)->GetProcessTarget())': 1},
        '00976680': {'objD4': 1, 'objC8': 1, 'objB4->FUN_009344a0()': 1,
                     'objD7': 1, 'objC2': 1, 'item5->FUN_009344a0()': 1},
    },
    'src/fallout_shared/extradatalist.cpp': {'0041c930': {'apPack': 1}},
    'src/fallout_shared/package.cpp': {'006780e0': {'this': 1}},
    'src/fallout_shared/tesscriptfunctions.cpp': {'005cc7c0': {'pPackage': 1}},
}


def check_definitions():
    original = Path(__file__).resolve().parents[1] / 'src/fallout_shared/package.cpp'
    source = original.read_text(encoding='latin1')
    methods = []
    for name in ('IsMustComplete', 'IsPackageBlockingGreeting'):
        start = source.index('bool TESPackage::' + name + '()')
        methods.append(source[start:source.index('\n}', start) + 2])
    return '\n'.join(methods)


def package_checks(s, path):
    if path in ('src/fallout/ai/character.cpp', 'src/staging/blk_008a0000_od.cpp'):
        s = '#include "TESPackage.h"\n' + s
    scoped = path == 'src/fallout/ai/middlehighprocess.cpp'
    owner = '::shared_types::TESPackage' if scoped else '::TESPackage'
    if scoped:
        # This unit includes TESPackage.h in its own namespace. Reuse the
        # two real definitions rather than depending on a global class here.
        s = edit(s, '#include "fnv_x86_package_type.inl"',
                 '#include "fnv_x86_package_type.inl"\n' + check_definitions())
    for table, old, name in [(GREETING, 'FUN_00678610', 'IsPackageBlockingGreeting'),
                             (COMPLETE, 'FUN_00674d40', 'IsMustComplete')]:
        for address, receivers in table.get(path, {}).items():
            start = s.index('// @fnv 0x' + address)
            end = s.index('\n}', start)
            body = s[start:end]
            method = {'008d2800': 'IsActive', '00881680': 'IsPackageBlockingGreeting',
                      '0092d050': 'FlagD'}.get(address, old)
            for ptr, count in receivers.items():
                prefix = '' if ptr == 'this' else re.escape(ptr) + r'\s*->'
                pattern = r'(?<![\w>.])' + prefix + re.escape(method + '()')
                read = f'reinterpret_cast<{owner}*>({ptr})->{name}()'
                body, found = re.subn(pattern, read, body)
                if found != count:
                    raise ValueError(f'{path} {address} {ptr}: expected {count} {method}, found {found}')
            s = s[:start] + body + s[end:]
    return s


# Ordered by the actual PC targets: 00826B40 (2), 00826B90 (4),
# 00674D70 (0x800, dynamic forms only). Six calls to SetMustComplete
# already link but target the wrong bit. Never redirect that name globally.
_reach = 'SetMustReachLocation'
_complete = 'SetMustComplete'
_two = 'FUN_00826b40'
_four = 'FUN_00826b90'
_both = (_two, _four)
_named = (_reach, _complete)
FLAG_WRITES = {
    'src/fallout/ai/actor.cpp': {
        '008982c0': ('ppack', (None, _complete)),
        '008a8060': ('resource', (None, _four)),
        '008ad970': ('p', _named),
        '008b2170': ('p', _both),
        '009f0e00': ('this', (*_named, 'SetEnabled')),
        '008b19c0': ('created2', _both),
        '0087eac0': ('((FUN_00674d70_shell*)apPack)', (None, None, 'SetFlag800')),
        '008d2db0': ('p', _both),
    },
    'src/fallout/ai/actor_magic.cpp': {
        '008985d0': ('p', (None, _four)),
        '008a75a0': ('pNewPkg3', (None, _complete)),
    },
    'src/fallout/ai/backuppackage.cpp': {'00897bd0': ('value', (None, _complete))},
    'src/fallout/ai/character.cpp': {
        '009694d0': ('A5', _both),
        '008d2a80': ('location', _both),
        '008bf7b0': ('pack', _both),
    },
    'src/fallout/ai/fleepackage.cpp': {'009f9250': ('this', (None, _complete))},
    'src/fallout/ai/highprocess.cpp': {'008f7070': ('aCreated', (_two,))},
    'src/fallout/ai/lowprocess.cpp': {
        '00908cd0': ('pPackage', ('SetMustReach', 'SetMustDone')),
    },
    'src/fallout/ai/mobileobject.cpp': {
        '00934fd0': ('((PackageMethods*)location)', _both),
        '00935480': ('qxQHW', ('SetMustReach', _complete)),
    },
    'src/fallout/ai/playercharacter.cpp': {
        '00953d80': ('package', _named),
        '009ed0d0': ('this', (*_both, 'SetFlag800')),
        '00969260': ('pkg', (None, _complete)),
    },
    'src/fallout/interface/interface.cpp': {'008a7760': ('menuContext', _both)},
    'src/fallout/magic/reanimateeffect.cpp': {'008267b0': ('package', ('SetReach', 'SetComplete'))},
    'src/fallout_shared/extradatalist.cpp': {
        '0041cda0': ('pExtra->pTargetPackage', (None, None, 'SetTrespassEnabled')),
    },
    'src/fallout_shared/extradataobjects.cpp': {'00432900': ('pData', (None, None, 'SetFlag800'))},
    'src/fallout_shared/package.cpp': {
        '006709d0': ('this', (None, None, 'SetTrespassEnabled')),
        '006708b0': ('((TESPackage*)this)', (None, None, 'SetTrespassEnabled')),
    },
    'src/fallout_shared/package_rtti_variant.cpp': {'008bed50': ('current', _named)},
    'src/staging/blk_00880000_od.cpp': {'008984c0': ('packageLocation', (None, _complete))},
    'src/staging/blk_008a0000_od.cpp': {'008bf500': ('pNewPkg', _named)},
}


def flag_writes(s, path):
    if path == 'src/fallout_shared/packagelocation.cpp':
        s = edit(s, '#define SetMustComplete SetMustComplete_fnv_00826b90\n', '')
        return edit(s, 'void TESPackage::SetMustComplete(bool enabled)',
                    'void TESPackage::FUN_00826b90(bool enabled)')
    if path in FLAG_WRITES and 'TESPackage.h"' not in s:
        s = '#include "TESPackage.h"\n' + s
    for addr, (receiver, methods) in FLAG_WRITES.get(path, {}).items():
        start = s.index('// @fnv 0x' + addr)
        end = s.index('\n}', start)
        body = s[start:end]
        old = '' if receiver == 'this' else receiver + '->'
        new = f'reinterpret_cast<::TESPackage*>({receiver})->'
        for method, target in zip(methods, (_reach, _four, _complete)):
            if method:
                body = edit(body, old + method + '(', new + target + '(')
        s = s[:start] + body + s[end:]
    return s


def port_package(s, path):
    s = package_checks(view_calls(s, path), path)
    s = current_package_calls(s, path)
    s = flag_writes(s, path)
    if path == 'src/fallout_shared/package.cpp':
        return s + '\n#include "fnv_x86_package.inl"\n#include "fnv_x86_package_target.inl"\n'
    if path == 'src/fallout/ai/highprocess.cpp':
        # Only these callers use TESPackage's nonvirtual target pointer.
        for addr, count in [('008e7c70', 1), ('008e0f80', 3), ('008e8600', 4),
                            ('008f2610', 2), ('009026c0', 1), ('008f9320', 2),
                            ('008e5e90', 3), ('008f7070', 4), ('008dddf0', 6)]:
            start = s.index('// @fnv 0x' + addr)
            end = s.index('\n}', start)
            body = edit(s[start:end], 'FUN_00671d10()', 'GetTarget()', count)
            s = s[:start] + body + s[end:]
    if path == 'src/fallout/ai/middlelowprocess.cpp':
        s = edit(s, 'extern int DAT_0119bcb0[];\n', '')
        s = edit(s, 'const char* ConvertFromUni(int a, int b);\n', '')
        s = edit(s, 'ConvertFromUni(DAT_0119bcb0[GetAssignedPackage()->GetProcType()], 0)',
                 '::PrepareScriptMessage(::g_packageTypeNames[GetAssignedPackage()->GetProcType()], false)', 3)
        s = edit(s, '    int GetProcType();\n', '')
        for ptr, count in [('GetAssignedPackage()', 4), ('pPkg', 2)]:
            s = edit(s, ptr + '->GetProcType()', f'reinterpret_cast<::TESPackage*>({ptr})->GetPackType()', count)
        return ('#include "fnv_x86_identity.h"\n#include "TESPackage.h"\n'
                'extern const char* g_packageTypeNames[];\n' + s)
    for addr, count in CALLERS.get(path, {}).items():
        start = s.index('// @fnv 0x' + addr)
        end = s.index('\n}', start)
        body = edit(s[start:end], '->FUN_0041ca90()', '->GetPackType()', count)
        s = s[:start] + body + s[end:]
    return s
