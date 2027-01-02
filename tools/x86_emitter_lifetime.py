"""PC emitter: native ownership, bounded particle emission and time update."""
from x86_doors import block, edit


LIFETIME = '''#include "NiUpdateData.h"

static_assert(sizeof(NiPSysEmitterCtlr) == 0x5c);
static_assert(offsetof(NiPSysEmitterCtlr, m_spInterpolator) == 0x34);
static_assert(offsetof(NiPSysEmitterCtlr, m_kModifierName) == 0x38);
static_assert(offsetof(NiPSysEmitterCtlr, m_pkModifier) == 0x3c);
static_assert(offsetof(NiPSysEmitterCtlr, m_spEmitterActiveInterpolator) == 0x40);
static_assert(offsetof(NiPSysEmitterCtlr, m_pkLastBirthRateInterpolator) == 0x44);
static_assert(offsetof(NiPSysEmitterCtlr, m_fLastScaledTime) == 0x48);
static_assert(offsetof(NiPSysEmitterCtlr, m_bLastActive) == 0x4c);
static_assert(offsetof(NiPSysEmitterCtlr, m_kParticleAges) == 0x50);
static_assert(offsetof(NiPSysEmitter, m_fLifeSpan) == 0x48);
static_assert(offsetof(NiParticleSystem, m_fLastTime) == 0xd4);
static_assert(offsetof(NiUpdateData, fTime) == 0);

// @fnv 0x00c1c390
// The default PC path intentionally does not initialize +44.
NiPSysEmitterCtlr::NiPSysEmitterCtlr()
    : m_fLastScaledTime(-FLT_MAX), m_bLastActive(false), m_kParticleAges{}
{
    m_pkModifier = nullptr;
}

// @fnv 0x00c1c280
NiPSysEmitterCtlr::NiPSysEmitterCtlr(const char* name) throw()
    : m_pkLastBirthRateInterpolator(nullptr), m_fLastScaledTime(-FLT_MAX),
      m_bLastActive(false), m_kParticleAges{}
{
    m_pkModifier = nullptr;
    m_kModifierName = NiFixedString(name);
}

// @fnv 0x00c1c300
NiPSysEmitterCtlr::~NiPSysEmitterCtlr()
{
    // +50 first, then implicit release of +40, +38 and +34 in that order.
    _NiFree_00aa10f0(m_kParticleAges.m_pBase);
}

'''

# The reconstructed NiTSet field labels are reversed: +04 is capacity and
# +08 the number of live ages. Use that order in both emitter controllers.
AGES = '''#include "fnv_native_allocator.h"

static_assert(sizeof(NiTPrimitiveSet_float_) == 12);
static_assert(offsetof(NiTPrimitiveSet_float_, m_uiElementCount) == 4);
static_assert(offsetof(NiTPrimitiveSet_float_, m_uiAllocatedCapacity) == 8);

// @fnv 0x00c1beb0
static void ResizeParticleAges(NiTPrimitiveSet_float_& ages, unsigned capacity)
{
    if (capacity == ages.m_uiElementCount)
        return;
    float* data = nullptr;
    if (capacity)
    {
        data = static_cast<float*>(_NiMalloc_00aa1070(capacity * sizeof(float)));
        for (unsigned i = 0; i < ages.m_uiAllocatedCapacity; ++i)
            data[i] = ages.m_pBase[i];
    }
    _NiFree_00aa10f0(ages.m_pBase);
    ages.m_pBase = data;
    ages.m_uiElementCount = capacity;
}

'''

PUSH = '''// @fnv 0x00c1c240
void NiPSysEmitterCtlr::AppendParticleAge(float value)
{
    const unsigned capacity = m_kParticleAges.m_uiElementCount;
    unsigned& used = m_kParticleAges.m_uiAllocatedCapacity;
    if (used == capacity)
        ResizeParticleAges(m_kParticleAges, capacity ? 2 * capacity : 1);
    m_kParticleAges.m_pBase[used++] = value;
}

'''


def emitter_lifetime(text, path):
    if path == 'include/NiPSysEmitterCtlr.h':
        return edit(text, '    virtual ~NiPSysEmitterCtlr();', '''    ~NiPSysEmitterCtlr() override;
    void Update(NiUpdateData&) override;
    void EmitParticles(float, float, float, float, float, float);
    void AppendParticleAge(float);''')
    if path != 'src/gamebryo2.2/corelibs/niparticle/nipsysemitterctlr.cpp':
        return text
    text = edit(text, 'extern void* kVtbl_NiPSysEmitterCtlr;', '')
    text = block(text, 'void* __cdecl _NiMalloc(unsigned int);', '#include "NiParticleSystem.h"', AGES)
    text = block(text, '// Grows the storage when full, then appends the value.',
                 'extern int DAT_0109a864;', PUSH + LIFETIME)
    text = block(text, 'extern char* g_pcC1C280NullString;', '// @fnv 0x00c1bc10', '')
    text = block(text, 'struct EmitterStandIn\n', 'unsigned short DAT_011ae75c = 15;', '')
    text = block(text, 'struct AgeSet :', '// @fnv 0x00c1c3c0', '')
    text = edit(text, 'void EmitCtlr::NiPSysEmitterCtlr_EmitParticles(', 'void NiPSysEmitterCtlr::EmitParticles(')
    text = edit(text, '((AgeSet&)m_kParticleAges).Add(m_fFirstFloatValue);', 'AppendParticleAge(m_fFirstFloatValue);')
    text = edit(text, '((EmitterStandIn*)m_pkModifier)->UpdateEmitter(fTime, uiElementCount,',
                'static_cast<NiPSysEmitter*>(m_pkModifier)->vf41(fTime, static_cast<unsigned short>(uiElementCount),')
    text = block(text, 'struct ParticleAgeSet :', '// @fnv 0x00c1c570', '')
    text = edit(text, 'ConstructEmitterCtlr(clone)', '::new (clone) NiPSysEmitterCtlr')
    text = edit(text, 'ConstructEmitterCtlr(controller)', '::new (controller) NiPSysEmitterCtlr')
    text = block(text, '// Key-based operations whose declarations', 'extern const float NiInterpController_INVALID_TIME;', '')
    text = block(text, 'extern double DAT_010241b0;', '// Updates the particle controller time', '')
    text = edit(text, 'void C630Ctlr::NiPSysEmitterCtlr_Update(float* UpdateData)',
                'void NiPSysEmitterCtlr::Update(NiUpdateData& update)')
    prefix, update = text.split('void NiPSysEmitterCtlr::Update(')
    for old, new, count in (
        ('*UpdateData', 'update.fTime', 4),
        ('((C630Modifier*)m_pkTargetModifier)->span', 'static_cast<NiPSysEmitter*>(m_pkModifier)->m_fLifeSpan', 1),
        ('m_pkTargetModifier', 'm_pkModifier', 1),
        ('((C630Target*)m_pkTarget)->offset', 'static_cast<NiParticleSystem*>(m_pkTarget)->m_fLastTime', 2),
        ('Manager()', '(m_uiObjectFlags & MANAGERCONTROLLED_MASK)', 2),
        ('DAT_010241b0', '(-FLT_MAX)', 4),
        ('DAT_01011588', '0.5', 2),
        ('m_fControllerTime', 'm_fScaledTime', 2),
        ('m_spVisibilityInterpolator', 'm_spEmitterActiveInterpolator', 4),
        ('m_spControllerInterpolator', 'm_spInterpolator', 4),
        ('m_bIsInitialized', 'm_bLastActive', 4),
        ('m_pEmitterActiveInterpolator', 'm_pkLastBirthRateInterpolator', 3),
        ('m_fScaledLastTime', 'm_fLastScaledTime', 8),
        ('NiPSysEmitterCtlr_EmitParticles(', 'EmitParticles(', 4),
    ):
        update = edit(update, old, new, count)
    return prefix + 'void NiPSysEmitterCtlr::Update(' + update
