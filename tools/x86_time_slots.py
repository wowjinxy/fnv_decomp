"""Win32 NiTimeController slots +A8 (pre-display) and +B0 (current target)."""
from x86_controller_targets import ANIM, PARTICLE
from x86_doors import block, edit

TIME = 'src/gamebryo2.2/corelibs/nimain/nitimecontroller.cpp'
DOOR = 'src/fallout/ai/bsplayerdistancecheckcontroller.cpp'
FORCE = 'src/staging/blk_00ca0000_o2_rtm_variant.cpp'
MULTI = ANIM + 'nimultitargettransformcontroller.cpp'
MORPH = ANIM + 'nigeommorphercontroller.cpp'
EMITTER = PARTICLE + 'nipsysemitterctlr.cpp'
PREDICATES = {
    'NiPathController': 'HasAVObjectTarget',
    'NiMultiTargetTransformController': 'HasAVObjectTarget',
    'NiUVController': 'IsGeometryTarget',
    'NiGeomMorpherController': 'IsGeometryTarget',
}

TIME_BODY = '''
#include "NiNode.h"
#include "NiGeometry.h"
namespace FnvStartup { extern const NiRTTI NiAVObjectRTTI; }
static_assert(offsetof(NiTimeController, m_pkTarget) == 0x2c);

// 0109C874 + A8 -> 00A29680 (ret). UV and morph have real overrides.
void NiTimeController::OnPreDisplay() {}

namespace {
bool ControllerTargetHasType(const NiObjectNET* obj, const NiRTTI& expected)
{
    for (auto* type = obj ? obj->GetRTTI() : nullptr; type; type = type->m_pkBaseRTTI)
        if (type == &expected)
            return true;
    return false;
}
}

// 00A302A0 (path, multi-target and force); 008D1720 via 0043B300.
bool NiTimeController::HasAVObjectTarget() const
{
    return ControllerTargetHasType(m_pkTarget, FnvStartup::NiAVObjectRTTI);
}

// 00A3AFE0, folded UV and geometry morph check.
bool NiTimeController::IsGeometryTarget() const
{
    return ControllerTargetHasType(m_pkTarget, NiGeometry::ms_kRTTI);
}

// 00A55130. Bone LOD requires a node, not just an AV object.
bool NiTimeController::IsNodeTarget() const
{
    return ControllerTargetHasType(m_pkTarget, NiNode::ms_kRTTI);
}
'''

MORPH_PRE = '''#include "NiGeometry.h"
#include "NiGeometryData.h"
static_assert(offsetof(NiGeomMorpherController, m_uFlags) == 0x34);
static_assert(offsetof(NiGeomMorpherController, m_bNeedPreDisplay) == 0x40);
static_assert(offsetof(NiGeometry, m_spModelData) == 0xb8);
static_assert(offsetof(NiGeometryData, m_pkNormal) == 0x24);

// @fnv 0x00a3aba0
void NiGeomMorpherController::OnPreDisplay()
{
    if (m_pkTarget && m_bNeedPreDisplay)
    {
        auto* data = static_cast<NiGeometry*>(m_pkTarget)->m_spModelData.m_pObject;
        data->SetDirtyFlags(1);
        if ((m_uFlags & 1) && data->m_pkNormal)
            data->RecalculateNormals();
        m_bNeedPreDisplay = false;
    }
}

'''

EMITTER_BODY = '''#include "NiParticleSystem.h"
#include "NiPSysEmitter.h"

// @fnv 0x00c1bff0
bool NiPSysEmitterCtlr::TargetIsRequiredType() const
{
    if (!NiSingleInterpController::TargetIsRequiredType())
        return false;
    // C1BFF0 looks up the current target again after virtual +E8.
    auto* modifier = static_cast<NiParticleSystem*>(m_pkTarget)->GetModifier(m_kModifierName);
    return modifier && modifier->IsKindOfType(&NiPSysEmitter::ms_RTTI);
}

// @fnv 0x00c2b7d0
bool NiPSysEmitterCtlr::TargetIsRequired(NiObjectNET* candidate) const
{
    if (!NiPSysModifierCtlr::TargetIsRequired(candidate))
        return false;
    auto* modifier = static_cast<NiParticleSystem*>(candidate)->GetModifier(m_kModifierName);
    return modifier && modifier->IsKindOfType(&NiPSysEmitter::ms_RTTI);
}

'''


def time_slots(text, path):
    if path == 'include/NiTimeController.h':
        text = edit(text, 'virtual void Unk_2A();', 'virtual void OnPreDisplay();')
        return edit(text, 'virtual void Unk_2C();', '''virtual bool TargetIsRequiredType() const = 0;

    bool HasAVObjectTarget() const;
    bool IsGeometryTarget() const;
    bool IsNodeTarget() const;''')
    if path == TIME:
        return text + TIME_BODY
    if path in ('include/NiSingleInterpController.h', 'include/NiPSysEmitterCtlr.h'):
        decl = '    bool TargetIsRequiredType() const override;\n'
        if path.endswith('NiPSysEmitterCtlr.h'):
            decl += '    bool TargetIsRequired(NiObjectNET*) const override;\n'
        return edit(text, 'public:\n', 'public:\n' + decl)
    if path == 'include/BSPlayerDistanceCheckController.h':
        text = edit(text, '    void TargetIsRequiredType();\n', '')
        return edit(text, 'virtual void Unk_2C();', 'bool TargetIsRequiredType() const override;')
    if path == DOOR:
        return block(text, 'namespace fnv_008d1720 {', '// @fnv 0x008d1650', '''// @fnv 0x008d1720
bool BSPlayerDistanceCheckController::TargetIsRequiredType() const
{
    return HasAVObjectTarget();
}

''')
    if path == FORCE:
        # Both views construct the same force type (table 010C8A2C).
        for head in ('struct ForceControllerStorage : NiTimeController\n{\n',
                     'class bhkForceController : public NiTimeController\n{\n  public:\n'):
            text = edit(text, head, head + '    bool TargetIsRequiredType() const override { return HasAVObjectTarget(); }\n')
        return text
    if path == 'include/NiBoneLODController.h':
        return edit(text, 'bool IsTargetOfType() const;', 'bool TargetIsRequiredType() const override;')
    if path == ANIM + 'nibonelodcontroller.cpp':
        return block(text, 'extern NiRTTI DAT_011f4428;', 'extern int DAT_011a90c4;', '''// @fnv 0x00a55130
bool NiBoneLODController::TargetIsRequiredType() const
{
    return IsNodeTarget();
}

''')
    if path == MULTI:
        return block(text, 'extern const NiRTTI g_targetRTTI;', '// The shared controller has no default-construction', '')
    for cls, predicate in PREDICATES.items():
        if path == f'include/{cls}.h':
            decl = '    bool TargetIsRequiredType() const override { return ' + predicate + '(); }\n'
            if cls == 'NiUVController':
                text = edit(text, 'virtual void Unk_2A();', 'void OnPreDisplay() override;')
            if cls == 'NiGeomMorpherController':
                decl += '    void OnPreDisplay() override;\n'
            return edit(text, 'public:\n', 'public:\n' + decl)
    if path == MORPH:
        text = block(text, 'struct GeomData\n{\n    virtual void s0();', '// @fnv 0x00a3adc0', MORPH_PRE)
        text = block(text, 'struct FUN_00a3afe0_rtti\n', 'struct MorphPoint3\n', '')
        text = edit(text, 'struct GeomData\n{\n    void SetDirtyFlags(unsigned int);\n};\n', '')
        return edit(text, '((GeomData*)*(void**)((char*)self->m_pkTarget + 0xb8))->SetDirtyFlags(1);',
                    'static_cast<NiGeometry*>(self->m_pkTarget)->m_spModelData.m_pObject->SetDirtyFlags(1);')
    if path == EMITTER:
        text = block(text, 'bool __fastcall CheckSingleInterpTarget(', '// Grows the storage when full, then appends the value.', EMITTER_BODY)
        return block(text, 'namespace fnv_00c2b7d0 {', '// @fnv 0x00c1bbc0', '')
    return text
