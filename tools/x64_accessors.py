"""Disambiguate PC 009611e0 from the actual calendar method at 00867de0.

The former is a shared x86 read of [this+18h]. There is no corresponding
single offset, width, or even return type across native object layouts.
"""

import hashlib

# The three named no-argument callers use the raw unsigned byte returned at
# PC 00456c70; keep the distinct C-linkage caller and all setters untouched.
_COLLISION_BYTE_SITES = {
    'src/fallout_shared/tes.cpp': (
        '00456be0', 'extern unsigned char TES_QCollisionDisableFlag();',
        '    bool bcol = !TES_QCollisionDisableFlag();'),
    'src/fallout_shared/tesobjectcell.cpp': (
        '00552970', 'unsigned char TES_QCollisionDisableFlag();',
        '        ((ShWorld*)world)->bhkWorld_SetEnabled(TES_QCollisionDisableFlag() == 0);'),
    'src/fallout_shared/tesscriptfunctions.cpp': (
        '005b9640', 'unsigned char __cdecl TES_QCollisionDisableFlag(void);',
        '                TES_QCollisionDisableFlag() ? "Off" : "On");'),
}


# Authenticated at *this* pass, after earlier native transforms, in Latin-1
# with LF line breaks. All three components are identical on both targets.
# Pinning the enclosing text matters: braces, preprocessor directives or C
# linkage outside the selected namespace can change ownership or remove code.
_COLLISION_BYTE_CONTEXT = {
    '00456be0': ('0dc2b6c729104873fb899dbc7b41a1391d918a33ff6851ed1ea5781b54f7ca12',
                 '62f2f1e014fb8fd3251a2a6641f0738359769f9d567d2ef4baca90a47056835f',
                 '550274dd80a61e8345c1fa5d9102139ace1e389902442683a54e64d48af484fc'),
    '00552970': ('e68c830f2f0c6ddd864a1a41a30667ff0b4e0f68a7d586bc622923ba7a367cee',
                 '96ca74da3806212a859f62edb4873581fe5a605eae058df1e9bf807825e801c2',
                 'b258c6cb54bd7647c7a173a68234be818d36c488aaf6784429e15da4f82d07ca'),
    '005b9640': ('0fbba69808fda2eb0e7c2d3fd4517e9f62526850bcd52c78add0e529b632c124',
                 '9d5230917c099582559317239e81361cb52f8c8ba858ef977691049e02525476',
                 '6dca7ba1272bb3bd680e8f69dfd39c812c85481212054ac780d66415db47ae73'),
}


def _port_collision_byte_query(source, path):
    spec = _COLLISION_BYTE_SITES.get(path)
    if spec is None:
        return source
    scope, decl, call = spec
    begin = '\nnamespace fnv_' + scope + ' {\n'
    end = '\n}  // namespace fnv_' + scope + '\n'
    lines = source.split('\n')
    if (lines.count(begin[1:-1]) != 1 or lines.count(end[1:-1]) != 1
            or begin not in source or end not in source):
        raise ValueError('Unexpected collision byte scope in ' + path)
    prefix, _, rest = source.partition(begin)
    body, sep, tail = rest.partition(end)
    name = 'TES_QCollisionDisableFlag'
    decl, call = '\n' + decl + '\n', '\n' + call + '\n'
    if (not sep or body.count(name) != 2 or body.count(decl) != 1
            or body.count(call) != 1 or body.index(decl) >= body.index(call)):
        raise ValueError('Unexpected collision byte query or use in ' + path)
    for label, text, expected in zip(('prefix', 'body', 'tail'), (prefix, body, tail),
                                     _COLLISION_BYTE_CONTEXT[scope]):
        if hashlib.sha256(text.encode('latin1')).hexdigest() != expected:
            raise ValueError('Unexpected collision byte ' + label + ' in ' + path)
    # Match the already defined global C++ provider; no thunk, alias or cast.
    body = body.replace(decl, '\n').replace(call, call.replace(name, '::' + name))
    return prefix + '\nunsigned char __cdecl TES_QCollisionDisableFlag();' + begin + body + sep + tail


def port_accessors(source, path):
    source = _port_collision_byte_query(source, path)
    if not path.endswith('.cpp'):
        return source
    file = path.rsplit('/', 1)[-1]
    if file in ('bgshunger.cpp', 'bgssleepdeprevation.cpp'):
        field = 'm_uiStageLevel' if file == 'bgshunger.cpp' else 'm_uiSpellValue'
        return source.replace('reinterpret_cast<Calendar*>(stage)->GetDaysPassed()', 'stage->data.' + field)
    if file == 'statsmenu.cpp':
        return source.replace('((Calendar*)pstage)->GetDaysPassed()', 'pstage->data.SpellEntryRecord')
    if file == 'tesobjectrefr.cpp':
        return source.replace('(TESForm*)((Calendar*)pzone)->GetDaysPassed()', 'pzone->Data.m_pOwnerForm')
    if file == 'animation.cpp':
        return source.replace('(NiNode*)((Calendar*)apNode)->GetDaysPassed()', 'apNode->m_pkParent')
    if file == 'package.cpp':
        source = source.replace('reinterpret_cast<Calendar*>(this)->GetDaysPassed()',
                                'reinterpret_cast<const TESPackage*>(this)->ePROCEDURE_TYPE')
        return source.replace('GetDaysPassed() ==', 'reinterpret_cast<const TESPackage*>(this)->ePROCEDURE_TYPE ==')
    if file == 'pathingrequest.cpp':
        return source.replace('reinterpret_cast<Calendar*>(package)->GetDaysPassed()', 'package->ePROCEDURE_TYPE')
    if file == 'middlehighprocess.cpp':
        for var in ('pPackage', 'pTargetPackage'):
            source = source.replace('reinterpret_cast<Calendar*>(' + var + ')->GetDaysPassed()',
                                    var + '->ePROCEDURE_TYPE')
        source = source.replace('((Calendar*)pTargetPackage)->GetDaysPassed()', 'pTargetPackage->ePROCEDURE_TYPE')
        return source.replace('pCalendar->GetDaysPassed()',
                              'reinterpret_cast<shared_types::TESPackage*>(pCalendar)->ePROCEDURE_TYPE')
    if file == 'combatgroup.cpp':
        return ('#include "../../../../include/CombatGoal.h"\n' +
                source.replace('apGoal->GetDaysPassed()',
                               'reinterpret_cast<CombatGoal*>(apGoal)->iGroupStrategyAssignment'))
    if file == 'combatcovermap.cpp':
        source = source.replace('((Calendar*)BGSSaveLoadGlobalDataWorldspacePtr)->GetDaysPassed()',
                                '::g_011f1958->pCoverMap')
        source = source.replace('BGSSaveLoadGlobalDataWorldspacePtr->GetDaysPassed()->',
                                'reinterpret_cast<FUN_00983520_obj*>(::g_011f1958->pCoverMap)->')
        return '#include "CombatManager.h"\nextern CombatManager* g_011f1958;\n' + source + '\n#include "fnv_cover_writes.inl"\n'
    if file == 'combatcontroller.cpp':
        first = source.index('bool __fastcall CombatCoverMap_IsCurrentThreadWriting(unsigned int);')
        last = source.index('\n}', source.index('void CombatPlanner::CleanUp_00995830()', first))
        return source[:first] + '''void ReleaseOwnedCoverWrites();

// 00995830. Unlock only this thread's outstanding recursive entries.
void CombatPlanner::CleanUp_00995830()
{
    ReleaseOwnedCoverWrites();''' + source[last:]
    if file == 'muzzleflash.cpp':
        # 009badc0: remove the scene child now or queue a retained reference.
        first = source.index('struct TaskQueueInterface\n')
        source = source[:first] + source[source.index('struct ModelLoader\n', first):]
        first = source.index('struct Flt\n')
        source = source[:first] + source[source.index('struct FUN_009badc0\n', first):]
        first = source.index('    if (*(Flt*)&m_pController')
        last = source.index('    MuzzleFlash_DetachLight();', first)
        return '#include "fnv_native_task_interface.h"\n#include "NiNode.h"\n' + source[:first] + '''    auto* child = static_cast<NiAVObject*>(m_pController.p);
    if (child && child->m_pkParent) {
        if (!IsConditionMet())
            child->m_pkParent->RemoveObject(child);
        else
            TaskQueueInterface::GetInstance()->QueueNodeDetach(child);
    }
    m_pController = nullptr;
''' + source[last:]
    if file == 'telekinesiseffect.cpp':
        first = source.index('// This nullable reference-flags accessor')
        last = source.index('// As above, retain the unsupported getter', first)
        return '#include "bhkRefObject.h"\n#include "hkpUnaryAction.h"\n' + source[:first] + '''
// 0082aee0: the wrapper contains the Havok action; the action holds the entity.
void* NativeUnaryEntity(const void* wrapper)
{
    auto* object = static_cast<const bhkRefObject*>(wrapper);
    if (!object || !object->phkObject)
        return nullptr;
    return static_cast<hkpUnaryAction*>(object->phkObject)->m_entity;
}

void* FUN_0082aeb0_shell::bhkUnaryAction_GethkRigidBody()
{
    return NativeUnaryEntity(this);
}

''' + source[last:]
    if file == 'playercharacter.cpp':
        source = source.replace('static_cast<const GO&>(m_go).operator unsigned int()', 'm_go.p')
        source = source.replace('reinterpret_cast<FUN_0082aee0_shell*>(m_go.p)->bhkUnaryAction_GethkRigidBody()',
                                '::NativeUnaryEntity(m_go.p)')
        return 'void* NativeUnaryEntity(const void* wrapper);\n' + source
    return source
