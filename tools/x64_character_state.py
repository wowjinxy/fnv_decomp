"""Connect PC character-controller reads without projecting Win32 offsets onto x64."""

from x64_startup_tasks import replace_region


def port_context_lifetime(source, path):
    if path == 'src/staging/blk_00c60000_od_o2_nood_variant.cpp':
        source = replace_region(source, 'struct T741_B1\n', 'struct T741_B2a\n')
        source = source.replace('T741_B1', 'hkpCharacterContext').replace('    int fa4;', '    hkpCharacterStateManager* fa4;')
        source = source.replace('    virtual ~FUN_00c741e0();', '''    virtual ~FUN_00c741e0();
    static void operator delete(void* p) noexcept { FnvCharacter::freeController(p); }''')
        return '#include "fnv_win32_character_state.h"\n' + source.replace('// @fnv 0x00c741e0', '''
static_assert(offsetof(T741_Src, fa4) == 0xa4 && offsetof(T741_Src, f09c) == 0x9c);
static_assert(offsetof(FUN_00c741e0, unk0C) == 0x3ec && offsetof(FUN_00c741e0, f414) == 0x414);
static_assert(offsetof(FUN_00c741e0, f480) == 0x480);
// @fnv 0x00c741e0''')
    if path == 'src/staging/blk_00c60000_o2.cpp':
        source = replace_region(source, 'struct SecondaryBase\n{\n    virtual void secondaryMethod();', 'struct ListenerBase\n')
        source = source.replace('DtorBase, SecondaryBase, ListenerBase', 'DtorBase, hkpCharacterContext, ListenerBase')
        source = source.replace('    virtual void secondaryMethod();',
                                '    static void operator delete(void* p) noexcept { FnvCharacter::freeController(p); }')
        source = source.replace('// @fnv 0x00c705c0', '''
static_assert(offsetof(FUN_00c705c0, unk0C) == 0x3ec && offsetof(FUN_00c705c0, ref594) == 0x594);
// @fnv 0x00c705c0''')
        return source + '''
// 00C70C60: the controller is an aligned game allocation.
void FnvCharacter::freeController(void* p) noexcept
{
    auto* bytes = static_cast<unsigned char*>(p);
    _g_memoryManager.Deallocate(bytes - bytes[-1]);
}
'''
    if path == 'include/hkpCharacterContext.h':
        return source.replace('    hkpCharacterContext* Initialize(void* arg0, int arg1);', '''
    // MSVC reuses implicit tail padding for the next base. The PC
    // listener starts at +410, not inside this +3E0..+40F subobject.
    unsigned char reserved28[8];
    hkpCharacterContext(void* manager, int initialState);
    static void operator delete(void* block) noexcept;''')
    if path.endswith('/statemachine/hkpcharactercontext.cpp'):
        source = replace_region(source, 'extern int DAT_0102e388;', '// @fnv 0x00ca9670', '''
#include "hkMemoryRouter.h"
#include <cstring>
static_assert(sizeof(hkpCharacterContext) == 0x30 && alignof(hkpCharacterContext) == 16);

// 00CA95E0: a live context always holds a reference to its manager.
hkpCharacterContext::~hkpCharacterContext() noexcept
{
    static_cast<hkReferencedObject*>(unk0C)->removeReference();
}

// 00CA9810 is for a standalone context, NOT a controller allocation.
void hkpCharacterContext::operator delete(void* block) noexcept
{
    unsigned short size;
    std::memcpy(&size, static_cast<unsigned char*>(block) + sizeof(hkBaseObject), sizeof(size));
    hkMemoryRouter::getInstance().heap().blockFree(block, size);
}

''')
        source = replace_region(source, '// @fnv 0x00ca9580', '// @fnv 0x00ca9600', '''
// 00CA9580: hkReferencedObject initializes the count, not the allocation size.
hkpCharacterContext::hkpCharacterContext(void* manager, int initialState)
    : unk08(0), unk0C(manager), unk10(initialState), unk14(initialState),
      unk18(1), unk1C(625.0f), unk20(20.0f), unk24(1.0f)
{
    static_cast<hkReferencedObject*>(unk0C)->addReference();
}

''')
        return replace_region(source, 'struct FnvCpu_FUN_00ca9810_CpuAllocator\n', 'inline hkSimdReal::hkSimdReal()')
    return source


def port_pending_state(source, path):
    if path == 'src/staging/blk_00cc0000_o2.cpp':
        # Replace the five retail-table initializers with native construction
        # at 00C6DA50; the update bodies live in the other two variants.
        source = replace_region(source, 'extern int DAT_010cb3c4;', 'extern "C" void HasFinitePoseValuesEntry();')
        return replace_region(source, 'extern int DAT_010cb344;', 'namespace fnv_00cd7d60 {')
    if path == 'src/staging/blk_00c60000_o2.cpp':
        source = '#include "fnv_win32_character_states.inl"\n' + source
        source = source.replace('extern int DAT_010c4944;\nextern int DAT_010c496c;', '')
        source = replace_region(source, 'struct MyAlloc\n', 'extern float DAT_01267e30;')
        source = replace_region(source, 'struct AllocHeader\n', 'struct RefPtr\n')
        states = ((0, 'OnGround'), (5, 'Swimming'), (1, 'Jumping'), (2, 'InAir'),
                  (3, 'Climbing'), (4, 'Flying'), (6, 'Projectile'))
        registration = ''.join(
            f'            auto* entry{i} = new bhkCharacterState{name}();\n'
            f'            DAT_01267bb8->registerState(entry{i}, {i});\n'
            f'            entry{i}->removeReference();\n' for i, name in states)
        source = replace_region(source, '            FUN_00cd47e0* pEntry0 =',
                                '        }\n        m_a4 = DAT_01267bb8;', registration)
        return replace_region(source, 'struct FUN_00c6cba0_class\n', 'struct FUN_00c6cca0\n', '''
// PC 00C6CBA0: 11 means no state pending.
void FnvCharacter::PendingStateView::applyPending()
{
    if (pending != 11) {
        active = pending;
        pending = 11;
    }
}

''')
    counts = {
        'src/staging/blk_00cc0000_o2_rtm_variant.cpp': 5,
        'src/staging/blk_00cc0000_od_o2_nood_variant.cpp': 1,
        'src/staging/blk_00cc0000_od_o2_nood_variant_rtm_variant.cpp': 4,
    }
    if path not in counts:
        return source
    if path == 'src/staging/blk_00cc0000_od_o2_nood_variant.cpp':
        source = source.replace('// @fnv 0x00cd3c20', '''
static_assert(offsetof(S_00cd3c20_Obj, unk414) == 0x414 && offsetof(S_00cd3c20_Obj, unk4f0) == 0x4f0);
static_assert(offsetof(S_00cd3c20_Obj, unk514) == 0x514 && offsetof(S_00cd3c20_Obj, unk520) == 0x520);
// @fnv 0x00cd3c20''')
    for expr in ('reinterpret_cast<FUN_00c6cba0_class*>(arInput)',
                 '((S00cd3fb0_FUN_00c6cba0_class*)arInput)'):
        source = source.replace(expr + '->bhkCharacterController_UpdateState();',
                                'arInput->bhkCharacterController_UpdateState();')
    call = 'arInput->bhkCharacterController_UpdateState();'
    if source.count(call) != counts[path]:
        raise ValueError(f'Unexpected pending state calls in {path}')
    return '#include "fnv_win32_character_state.h"\n' + source.replace(
        call, 'reinterpret_cast<FnvCharacter::PendingStateView*>(arInput)->applyPending();')


def port_controller_reads(source, path):
    source = port_pending_state(source, path)
    source = port_context_lifetime(source, path)
    header = '#include "fnv_win32_character_state.h"\n'
    if path.endswith('/statemachine/hkpcharactercontext.cpp'):
        source = replace_region(source, 'struct StateManager\n', '// @fnv 0x00ca96a0')
        return source.replace('static_cast<StateManager*>(context->unk0C)->GetReferenceTimeStep(context->unk10)',
                              'reinterpret_cast<State*>(static_cast<hkpCharacterStateManager*>(context->unk0C)->getState(context->unk10))')
    if path in ('src/fallout/ai/middlehighprocess.cpp', 'src/fallout_shared/tesscriptfunctions.cpp',
                'src/staging/blk_00c60000_o2.cpp', 'src/staging/blk_00c60000_od_o2_nood_variant_rtm_variant.cpp'):
        # 00CA9600 reads the ID, not the pointer returned by 00CBC510.
        if path.endswith('/middlehighprocess.cpp'):
            source = replace_region(source, 'struct RecordValue\n', 'struct RecordFlags\n')
            source = source.replace('((RecordValue*)((char*)record + 0x3e0))->hkpCharacterContext_getState()',
                                    'hkpCharacterContext_getState(&reinterpret_cast<FnvCharacter::ControllerView*>(record)->context)')
        for parameter in ('void*', 'char*', 'char* pcState'):
            source = source.replace('int __fastcall hkpCharacterContext_getState(' + parameter + ');', '')
        for argument in ('(char*)&p->unk3e0', 'this_ptr + 0x3e0', '(char*)this + 0x3e0', 'm_acState', '&this->nearProxy'):
            source = source.replace(f'hkpCharacterContext_getState({argument})',
                                    f'hkpCharacterContext_getState(reinterpret_cast<hkpCharacterContext*>({argument}))')
        return header + source
    if path == 'src/staging/blk_00920000_od.cpp':
        source = replace_region(source, 'struct FUN_00cbc510\n', 'namespace fnv_00935cc0 {', '''
// PC 00933810 returns the current state without retaining it.
hkReferencedObject* FnvCharacter::ControllerView::currentState() const
{
    return static_cast<hkpCharacterStateManager*>(context.unk0C)->getState(context.unk10);
}

''')
        source = source.replace('    VirtualElement* FUN_00933810();', '''
    VirtualElement* currentState() {
        auto* controller = reinterpret_cast<FnvCharacter::ControllerView*>(this);
        return reinterpret_cast<VirtualElement*>(controller->currentState());
    }''')
        return header + source.replace('pointer->FUN_00933810()', 'pointer->currentState()')

    if path == 'src/fallout/ai/mobileobject_o2_variant_rtm_variant.cpp':
        source = source.replace('    int hkpCharacterContext_getState();', '')
        source = source.replace('    Action* FUN_00933810();', '')
        source = source.replace('self->state.hkpCharacterContext_getState()',
                                'hkpCharacterContext_getState(&reinterpret_cast<FnvCharacter::ControllerView*>(self)->context)')
        source = source.replace('self->FUN_00933810()', 'reinterpret_cast<Action*>(reinterpret_cast<FnvCharacter::ControllerView*>(self)->currentState())')
        source = replace_region(source, 'struct ActionSet {', 'struct RefObj {')
        fields = ('MovementController', 'actions', 'actionIndex', 'ActionSet', 'Action', 'self', '00c73170')
    elif path == 'src/staging/blk_00cc0000_o2_rtm_variant.cpp':
        header = '#include "fnv_win32_character_states.inl"\n'
        source = replace_region(source, 'struct MotionController\n', '// @fnv 0x00cd4800')
        source = source.replace(
            'void MotionController::bhkCharacterStateOnGround_Update(FUN_00c6cba0_class* arInput)\n{',
            '''void bhkCharacterStateOnGround::updateController(void* controller)
{
    auto* arInput = static_cast<FUN_00c6cba0_class*>(controller);''')
        source += '''
void bhkCharacterStateSwimming::updateController(void* controller)
{
    fnv_00cd44e0::bhkCharacterStateSwimming_Update(static_cast<fnv_00cd44e0::MotionState*>(controller));
}
'''
        source = replace_region(source, 'struct MotionStateManager\n', 'struct CharacterVtable\n')
        fields = ('FUN_00c6cba0_class', 'stateManager', 'stateId', 'MotionStateManager', 'MotionState', 'arInput', '00cd4800')
    elif path == 'src/staging/blk_00cc0000_od_o2_nood_variant_rtm_variant.cpp':
        header = '#include "fnv_win32_character_states.inl"\n'
        source = replace_region(source, 'struct S00cd3fb0_MotionContext {', 'struct S00cd3fb0_MotionScalarLane {')
        source = source.replace('struct FUN_00c6cba0_class { void bhkCharacterController_UpdateState(); };', '')
        source = source.replace(
            'void S00cd3fb0_MotionContext::bhkCharacterStateInAir_Update(S00cd3fb0_MotionObject* arInput)\n{',
            '''void bhkCharacterStateInAir::updateController(void* controller)
{
    auto* arInput = static_cast<S00cd3fb0_MotionObject*>(controller);''')
        source += '''
void bhkCharacterStateJumping::updateController(void* controller)
{
    bhkCharacterStateJumping_Update(static_cast<MotionController*>(controller));
}
void bhkCharacterStateProjectile::updateController(void* controller)
{
    bhkCharacterStateProjectile_Update(static_cast<Motion*>(controller));
}
'''
        source = replace_region(source, 'struct ListenerTable {', 'struct MotionVTable {')
        fields = ('MotionController', 'listeners', 'listenerIndex', 'ListenerTable', 'MotionListener', 'arInput', '00cd4280')
    else:
        return source

    # These four lookups call state slot 8 with the full controller, not
    # the context passed to transition slots 4 and 5.
    controller, manager, index, old, dispatch, obj, address = fields
    source = source.replace(f'{old}* {manager};', f'hkpCharacterStateManager* {manager};')
    call = f'{obj}->{manager}->GetIndexedValue_00cbc510({obj}->{index})'
    if source.count(call) != (2 if obj == 'self' else 1):
        raise ValueError(f'Unexpected state lookup calls in {path}')
    if obj == 'arInput':
        method = 'enter' if dispatch == 'MotionState' else 'update'
        original = f'{call}->{method}(arInput)'
        if source.count(original) != 1:
            raise ValueError(f'Unexpected controller dispatch in {path}')
        source = source.replace(original, f'static_cast<FnvSimpleCharacterState*>(arInput->{manager}->getState(arInput->{index}))->updateController(arInput)')
    else:
        source = source.replace(call, f'reinterpret_cast<{dispatch}*>({obj}->{manager}->getState({obj}->{index}))')
    marker = '// @fnv 0x' + address
    checks = (f'static_assert(offsetof({controller}, {manager}) == 0x3ec);\n'
              f'static_assert(offsetof({controller}, {index}) == 0x3f0);\n')
    return header + source.replace(marker, checks + marker)
