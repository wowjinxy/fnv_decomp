"""Native Win32 NiTimeController base construction in preallocated storage."""
from x86_controller_io import TIME
from x86_controller_targets import ANIM, PARTICLE
from x86_doors import edit

CALLERS = {
    ANIM + 'nicontrollermanager.cpp': ('self', 'self'),
    ANIM + 'nilookatcontroller.cpp': ('controller',),
    ANIM + 'nirollcontroller.cpp': ('pFadeNode', 'controller'),
    ANIM + 'nisingleinterpcontroller.cpp': ('pThis',),
    PARTICLE + 'nipsysresetonloopctlr.cpp': ('object',),
    'src/staging/blk_008c0000_od.cpp': ('this',),
    'src/staging/blk_00c20000_o2.cpp': ('node', 'p'),
    'src/staging/blk_00ca0000_o2.cpp': ('this',),
}
DECL = 'void __fastcall FnvConstructTimeController(void* storage) noexcept;\n'

BASE = '''
static_assert(offsetof(NiTimeController, m_uiObjectFlags) == 8);
static_assert(offsetof(NiTimeController, m_fFrequency) == 0xc);
static_assert(offsetof(NiTimeController, m_fLoKeyTime) == 0x14);
static_assert(offsetof(NiTimeController, m_fWeightedLastTime) == 0x24);
static_assert(offsetof(NiTimeController, m_fScaledTime) == 0x28);

// @fnv 0x00a6d220
NiTimeController::NiTimeController()
    : m_uiObjectFlags((CLAMP << 1) | ACTIVE_MASK | COMPUTESCALEDTIME_MASK),
      m_fFrequency(1.0f), m_fPhase(0.0f), m_fLoKeyTime(FLT_MAX), m_fHiKeyTime(-FLT_MAX),
      m_fStartTime(-FLT_MAX), m_fLastTime(-FLT_MAX), m_fWeightedLastTime(0.0f),
      m_fScaledTime(-FLT_MAX), m_pkTarget(nullptr), m_spNext()
{
}

// @fnv 0x00a6d290
// The next controller is owned; the target is borrowed. Let NiPointer
// release the next controller once, before the NiObject base destructor.
NiTimeController::~NiTimeController() = default;

void __fastcall FnvConstructTimeController(void* storage) noexcept
{
    // MSVC explicit base constructor call, as in the scene factories.
    // Slot 44 is pure; callers install their own table after this step.
    static_cast<NiTimeController*>(storage)->NiTimeController::NiTimeController();
}
'''


def controller_lifetime(text, path):
    if path == TIME:
        return text + BASE
    if path not in CALLERS:
        return text
    if path == ANIM + 'nicontrollermanager.cpp':
        text = edit(text, 'fnv_00a2efa0::FUN_00a6d220(self);', 'FUN_00a6d220(self);')
    if path == ANIM + 'nilookatcontroller.cpp':
        text = edit(text, "// The base constructor's nonthrowing entry is not declared in the shared header.\n", '')
    patterns = ('void __fastcall FUN_00a6d220(void*) throw();',
                'extern "C" void __fastcall FUN_00a6d220(void*);',
                'void __fastcall FUN_00a6d220(void* object);',
                'void __fastcall FUN_00a6d220(void* p);',
                'void __fastcall FUN_00a6d220(void*);')
    decl = next(p for p in patterns if p in text)
    text = edit(text, decl + '\n', '', 2 if path.endswith('blk_00c20000_o2.cpp') else 1)
    args = CALLERS[path]
    for var in sorted(set(args)):
        text = edit(text, f'FUN_00a6d220({var});', f'::FnvConstructTimeController({var});', args.count(var))
    return DECL + text
