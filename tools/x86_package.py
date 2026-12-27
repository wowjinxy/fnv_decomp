"""Win32 AI package type reads. Keep private views separate from TESPackage."""
import re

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


def port_package(s, path):
    s = view_calls(s, path)
    if path == 'src/fallout_shared/package.cpp':
        return s + '\n#include "fnv_x86_package.inl"\n'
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
