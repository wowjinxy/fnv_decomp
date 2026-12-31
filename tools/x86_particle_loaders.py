"""Win32 NiParticleSDM: the 53 PC factory pointers are NiStream loaders, not void callbacks."""
import re
from x86_doors import block, edit

PARTICLE = 'src/gamebryo2.2/corelibs/niparticle/'
SDM = PARTICLE + 'niparticlesdm.cpp'
# 00C1AA00 in registration order. The table also pins the old spelling and
# return type so a future factory change cannot silently rebind a callback.
FACTORIES = (
    ('00c21e90', 'NiMeshParticleSystem', 'NiMeshParticleSystem_CreateObject', 'void*', 'nimeshparticlesystem'),
    ('00c30ca0', 'NiMeshPSysData', 'CreateNiMeshPSysData', 'NiMeshPSysData*', 'nimeshpsysdata'),
    ('00c1b7f0', 'NiParticleSystem', 'NiParticleSystem_CreateObject', 'NiParticleSystem*', 'niparticlesystem'),
    ('00c30790', 'NiPSysAirFieldAirFrictionCtlr', 'NiPSysAirFieldAirFrictionCtlr_CreateObject', 'void*', 'blk_00c20000_o2'),
    ('00c30600', 'NiPSysAirFieldInheritVelocityCtlr', 'NiPSysAirFieldInheritVelocityCtlr_CreateObject', 'void*', 'blk_00c20000_o2'),
    ('00c2f630', 'NiPSysAirFieldModifier', 'CreateAirTmp', 'void*', 'nipsysairfieldmodifier'),
    ('00c2f3a0', 'NiPSysAirFieldSpreadCtlr', 'NiPSysAirFieldSpreadCtlr_CreateObject', 'FUN_00c32d80*', 'nipsysagedeathmodifier'),
    ('00c2ef20', 'NiPSysAgeDeathModifier', 'NiPSysAgeDeathModifier_CreateObject', 'NiPSysPositionModifier*', 'blk_00c20000_o2'),
    ('00c2e4c0', 'NiPSysBombModifier', 'NiPSysBombModifier_CreateObject', 'NiPSysPositionModifier*', 'blk_00c20000_o2'),
    ('00c2d690', 'NiPSysBoundUpdateModifier', 'CreateNiPSysModC2D', 'NiPSysPositionModifier*', 'blk_00c20000_o2'),
    ('00c20350', 'NiPSysBoxEmitter', 'NiPSysBoxEmitter_CreateObject', 'BSFadeNode*', 'nipsysboxemitter'),
    ('00c2d5b0', 'NiPSysColliderManager', 'NiPSysColliderManager_CreateObject', 'NiPSysColliderManager*', 'nipsyscollidermanager'),
    ('00c2d180', 'NiPSysColorModifier', 'CreateColorModifier', 'void*', 'nipsyscolormodifier'),
    ('00c1fbf0', 'NiPSysCylinderEmitter', 'NiPSysCylinderEmitter_CreateObject', 'void*', 'nipsyscylinderemitter'),
    ('00c24da0', 'NiPSysData', 'NiPSysData_CreateObject', 'NiPSysData*', 'nipsysdata_o2_variant'),
    ('00c2c7b0', 'NiPSysDragFieldModifier', 'NiPSysDragFieldModifier_CreateObject', 'FUN_00c31ff0*', 'blk_00c20000_o2'),
    ('00c2c080', 'NiPSysDragModifier', 'NiPSysDragModifier_CreateObject', 'void*', 'nipsysdragmodifier'),
    ('00c1c5e0', 'NiPSysEmitterCtlr', 'NiPSysEmitterCtlr_CreateObject', 'NiPSysEmitterCtlr*', 'nipsysemitterctlr'),
    ('00c2ba60', 'NiPSysEmitterCtlrData', 'NiPSysEmitterCtlrData_CreateObject', 'BSFadeNode*', 'blk_00c20000_o2'),
    ('00c2b970', 'NiPSysEmitterDeclinationCtlr', 'NiPSysEmitterDeclinationCtlr_CreateObject', 'BSFadeNode*', 'blk_00c20000_o2'),
    ('00c2b870', 'NiPSysEmitterDeclinationVarCtlr', 'NiPSysEmitterDeclinationVarCtlr_CreateObject', 'BSFadeNode*', 'blk_00c20000_o2'),
    ('00c2b720', 'NiPSysEmitterInitialRadiusCtlr', 'NiPSysEmitterInitialRadiusCtlr_CreateObject', 'void*', 'blk_00c20000_o2'),
    ('00c2b620', 'NiPSysEmitterLifeSpanCtlr', 'NiPSysEmitterLifeSpanCtlr_CreateObject', 'void*', 'blk_00c20000_o2'),
    ('00c2b520', 'NiPSysEmitterPlanarAngleCtlr', 'CreatePSysFactoryObjectB52', 'BSFadeNode*', 'blk_00c20000_o2'),
    ('00c2b420', 'NiPSysEmitterPlanarAngleVarCtlr', 'CreatePSysFactoryObject', 'BSFadeNode*', 'blk_00c20000_o2'),
    ('00c2b330', 'NiPSysEmitterSpeedCtlr', 'CreateParticleEmitterAllocation', 'BSFadeNode*', 'blk_00c20000_o2'),
    ('00c2b200', 'NiPSysFieldAttenuationCtlr', 'NiPSysFieldAttenuationCtlr_CreateObject', 'void*', 'blk_00c20000_o2'),
    ('00c2b110', 'NiPSysFieldMagnitudeCtlr', 'NiPSysFieldMagnitudeCtlr_CreateObject', 'void*', 'blk_00c20000_o2'),
    ('00c2b010', 'NiPSysFieldMaxDistanceCtlr', 'NiPSysFieldMaxDistanceCtlr_CreateObject', 'BSFadeNode*', 'blk_00c20000_o2'),
    ('00c22ad0', 'NiPSysGravityModifier', 'NiPSysGravityModifier_CreateObject', 'BSFadeNode*', 'blk_00c20000_o2'),
    ('00c2aa50', 'NiPSysGravityFieldModifier', 'CreateGravityFieldModifier', 'NiPSysGravityFieldModifier*', 'nipsysgravityfieldmodifier'),
    ('00c2a870', 'NiPSysGravityStrengthCtlr', 'NiPSysGravityStrengthCtlr_CreateObject', 'void*', 'blk_00c20000_o2'),
    ('00c2a2b0', 'NiPSysGrowFadeModifier', 'NiPSysGrowFadeModifier_CreateObject', 'void*', 'blk_00c20000_o2'),
    ('00c2a160', 'NiPSysInitialRotAngleCtlr', 'CreateParticleObjectFactory', 'BSFadeNode*', 'blk_00c20000_o2'),
    ('00c2a050', 'NiPSysInitialRotAngleVarCtlr', 'NiPSysInitialRotAngleVarCtlr_CreateObject', 'BSFadeNode*', 'blk_00c20000_o2'),
    ('00c29f50', 'NiPSysInitialRotSpeedCtlr', 'CreateParticleFactoryObject', 'BSFadeNode*', 'blk_00c20000_o2'),
    ('00c29e50', 'NiPSysInitialRotSpeedVarCtlr', 'CreateC29E50Object', 'NiPSysInitialRotSpeedVarCtlr*', 'blk_00c20000_o2'),
    ('00c1f970', 'NiPSysMeshEmitter', 'CreateNiPSysMeshEmitterObject', 'NiPSysMeshEmitterObject*', 'nipsysmeshemitter'),
    ('00c217f0', 'NiPSysMeshUpdateModifier', 'CreateModifier', 'NiObject*', 'nipsysmeshupdatemodifier'),
    ('00c29d00', 'NiPSysModifierActiveCtlr', 'NiPSysModifierActiveCtlr_CreateObject', 'void*', 'blk_00c20000_o2'),
    ('00c29af0', 'NiPSysPlanarCollider', 'FUN_00c29af0', 'int', 'nipsysplanarcollider'),
    ('00c28b20', 'NiPSysPositionModifier', 'NiPSysPositionModifier_CreateObject', 'NiPSysPositionModifier*', 'blk_00c20000_o2'),
    ('00c28570', 'NiPSysRadialFieldModifier', 'NiPSysRadialFieldModifier_CreateObject', 'FUN_00c31ff0*', 'blk_00c20000_o2'),
    ('00c283b0', 'NiPSysResetOnLoopCtlr', 'NiPSysResetOnLoopCtlr_CreateObject', 'BSFadeNode*', 'blk_00c20000_o2'),
    ('00c20640', 'NiPSysRotationModifier', 'NiPSysRotationModifier_CreateObject', 'NiPSysRotationModifier*', 'nipsysrotationmodifier'),
    ('00c23b20', 'NiPSysSpawnModifier', 'NiPSysSpawnModifier_CreateObject', 'void*', 'blk_00c20000_o2'),
    ('00c1fff0', 'NiPSysSphereEmitter', 'NiPSysSphereEmitter_CreateObject', 'BSFadeNode*', 'nipsyssphereemitter'),
    ('00c282a0', 'NiPSysSphericalCollider', 'CreateCollider', 'Collider*', 'nipsyssphericalcollider'),
    ('00c27350', 'NiPSysTurbulenceFieldModifier', 'NiPSysTurbulenceFieldModifier_CreateObject', 'FUN_00c31ff0*', 'blk_00c20000_o2'),
    ('00c270f0', 'NiPSysUpdateCtlr', 'NiPSysUpdateCtlr_CreateObject', 'BSFadeNode*', 'blk_00c20000_o2'),
    ('00c26790', 'NiPSysVortexFieldModifier', 'NiPSysVortexFieldModifier_CreateObject', 'FUN_00c31ff0*', 'blk_00c20000_o2'),
    ('00c25820', 'BSStripParticleSystem', 'BSStripParticleSystem_CreateObject', 'BSFadeNode*', 'blk_00c20000_o2'),
    ('00c25ca0', 'BSStripPSysData', 'CreateFUN_00c24c90', 'FUN_00c24c90*', 'blk_00c20000_o2'),
)
SCOPED = {
    '00c30790', '00c30600', '00c2b870', '00c2b720', '00c2b620', '00c2b200',
    '00c2b110', '00c2a870', '00c2a050', '00c29d00', '00c28b20',
}
MESH_UPDATE = '00c217f0'


def unit(stem):
    if stem == 'blk_00c20000_o2':
        return 'src/staging/' + stem + '.cpp'
    if stem == 'nipsysrotationmodifier':
        return 'src/' + stem + '.cpp'
    return PARTICLE + stem + '.cpp'


UNITS = {unit(row[-1]) for row in FACTORIES}


def target(address, name):
    if address == MESH_UPDATE:
        return 'NiPSysMeshUpdateModifier::CreateModifier'
    if address == '00c29af0':
        return 'CreatePlanarCollider'
    return f'fnv_{address}::{name}' if address in SCOPED else name


def registration(text):
    # C1A7D0 unregisters the first 51 only; the two BSStrip keys survive
    # until stream shutdown. Both entry points share exactly one flag.
    text = edit(text, 'extern bool g_bInitialized_012024d0;', 'bool DAT_012024d0;')
    text = edit(text, 'g_bInitialized_012024d0', 'DAT_012024d0', 2)
    declarations = []
    for address, cls, name, _, _ in FACTORIES:
        callback = target(address, name)
        if address != MESH_UPDATE:
            if address in SCOPED:
                decl = f'namespace fnv_{address} {{ NiObject* __cdecl {name}(); }}'
            else:
                decl = f'NiObject* __cdecl {callback}();'
            declarations.append(decl)
        text = edit(text, f'FUN_00a64900("{cls}", {name});',
                    f'NiStream::RegisterObjectLoader("{cls}", {callback});')
    return block(text, 'typedef void* (*S_00c1aa00_CreateFunc)();', 'DWORD DAT_012024dc;',
                 '#include "NiStream.h"\n#include "NiPSysMeshUpdateModifier.h"\n' +
                 '\n'.join(declarations) + '\n\n')


def factory(text, address, name, old):
    if address == MESH_UPDATE:
        return text  # already a typed static member
    start = text.index('// @fnv 0x' + address + '\n')
    end = text.index('\n}', start) + 2
    fragment = text[start:end]
    fn = target(address, name).split('::')[-1]
    signature = rf'(?m)^{re.escape(old)} (?:__cdecl )?{fn}\((?:void)?\)$'
    fragment, count = re.subn(signature, f'NiObject* __cdecl {fn}()', fragment)
    if count != 1:
        raise ValueError('Unexpected particle factory at ' + address)

    # Every allocation here calls 00AA13E0; avoid the unrelated dispatcher
    # and the local stand-ins' unimplemented operator new overloads.
    fragment = re.sub(r'\b(?:BSFadeNode::operator new|Object_DispatchCommandFour)\(',
                      'NiMemObject::operator new(', fragment)
    if address in ('00c29e50', '00c1f970'):
        cls = old[:-1]
        fragment = edit(fragment, f'return new {cls};',
                        f'void* storage = NiMemObject::operator new(sizeof({cls}));\n'
                        f'    return storage ? reinterpret_cast<NiObject*>(::new (storage) {cls}) : nullptr;')
    elif address == '00c29af0':
        fragment = edit(fragment, 'return reinterpret_cast<int>(reinterpret_cast<InitializePlanarColliderFunction>(&InitializePlanarCollider)(helper, ',
                        'return static_cast<NiObject*>(InitializePlanarCollider(helper, 0, ')
    elif old in ('void*', 'BSFadeNode*', 'Collider*') or old.startswith('FUN_'):
        # Some reconstruction units still hold the object in a partial view
        # (even BSFadeNode*). Return the unadjusted object start, not a cast
        # of the factory function, or an inheritance adjustment on that view.
        if 'return new ' not in fragment:
            fragment, n = re.subn(r'(?m)^(\s*)return (?!0;|NULL;)([^;\n]+);',
                                  r'\1return reinterpret_cast<NiObject*>(\2);', fragment)
            if n != 1:
                raise ValueError('Unexpected particle object result at ' + address)
    return text[:start] + fragment + text[end:]


def volume_copy(text):
    # C31B10 jumps directly to C21F60. The two old adapters incorrectly
    # required a box even for cylinders and spheres. C31780 is the parent.
    begin = text.index('void NiPSysBoxEmitter::NiPSysEmitter_CopyMembers(')
    end = text.index('\n}', begin) + 2
    text = edit(text, text[begin:end], '''static void CopyEmitterMembers(NiPSysEmitter* src, NiPSysEmitter* dst, CloningProcess& process)
{
    src->NiPSysModifier::CopyMembers(dst, process);
    dst->m_fSpeed = src->m_fSpeed;
    dst->m_fSpeedVar = src->m_fSpeedVar;
    dst->m_fDeclination = src->m_fDeclination;
    dst->m_fDeclinationVar = src->m_fDeclinationVar;
    dst->m_fPlanarAngle = src->m_fPlanarAngle;
    dst->m_fPlanarAngleVar = src->m_fPlanarAngleVar;
    dst->m_kInitialColor = src->m_kInitialColor;
    dst->m_fInitialRadius = src->m_fInitialRadius;
    dst->m_fLifeSpan = src->m_fLifeSpan;
    dst->m_fLifeSpanVar = src->m_fLifeSpanVar;
    dst->m_fRadiusVar = src->m_fRadiusVar;
}''')
    text = block(text, 'struct NiPSysBoxEmitterWrapper :', '// @fnv 0x00c31b10', '')
    return block(text, 'void NiPSysBoxEmitterWrapper::NiPSysVolumeEmitter_CopyMembers(', '\n}', '''void NiPSysVolumeEmitter::CopyMemberData(NiPSysVolumeEmitter* dst, CloningProcess& process)
{
    CopyEmitterMembers(this, dst, process);''')


def volume_factory(text, shape, receiver):
    # Each PC factory and clone constructs only the common 58h bytes here.
    # Keep the following per-shape table and tail writes, including their order.
    for name in (receiver, 'pkObject'):
        text = edit(text, f'{name}->FUN_00c31af0();', f'::new ({name}) NiPSysVolumeEmitter;')
    if shape == 'box':
        text = edit(text, 'extern NiColorA DAT_011a9be0;', '')
        text = edit(text, 'm_kInitialColor(DAT_011a9be0)', 'm_kInitialColor(1.0f, 1.0f, 1.0f, 1.0f)')
        text = block(text, 'struct VolumeEmitterCloneData :', 'struct BoxEmitterClone :', '')
        text = edit(text, 'static_cast<VolumeEmitterCloneData*>(static_cast<NiPSysVolumeEmitter*>(this))->CopyTo(',
                    'NiPSysVolumeEmitter::CopyMemberData(')
    if shape == 'sphere':
        text = edit(text, 'struct SphereEmitterCloneView\n{\n'
                    '    void* NiPSysVolumeEmitter_CopyMembers(BSFadeNode* pkDest, void* kCloning);',
                    'struct SphereEmitterCloneView : NiPSysVolumeEmitter\n{')
        text = edit(text, 'NiPSysVolumeEmitter_CopyMembers(pkObject, pkCloningProcess);',
                    'CopyMemberData(reinterpret_cast<NiPSysVolumeEmitter*>(pkObject), '
                    '*static_cast<CloningProcess*>(pkCloningProcess));')
    return '#include <new>\n' + text + '''
#include <cstddef>
static_assert(sizeof(NiPSysEmitter) == 0x54 && sizeof(NiPSysVolumeEmitter) == 0x58);
static_assert(offsetof(NiPSysEmitter, m_kInitialColor) == 0x30);
static_assert(offsetof(NiPSysEmitter, m_fScale) == 0x50);
static_assert(offsetof(NiPSysVolumeEmitter, m_pkEmitterObj) == 0x54);
'''


def particle_loaders(text, relative):
    if relative == SDM:
        return registration(text)
    if relative not in UNITS:
        return text
    for address, _, name, old, stem in FACTORIES:
        if relative == unit(stem):
            text = factory(text, address, name, old)
    if relative == unit('blk_00c20000_o2'):
        text = volume_copy(text)
    for shape, receiver in (('box', 'node'), ('sphere', 'p'), ('cylinder', 'pFadeNode')):
        if relative == unit('nipsys' + shape + 'emitter'):
            text = volume_factory(text, shape, receiver)
    if relative in ('src/staging/blk_00c20000_o2.cpp', PARTICLE + 'nipsysmeshemitter.cpp'):
        text = '#include <new>\n' + text
    return 'class NiObject;\n#include "NiMemObject.h"\n' + text
