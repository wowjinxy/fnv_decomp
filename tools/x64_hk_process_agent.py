"""Win32 CFEDD0: reconcile the four stack arguments across all nine sites."""
from x64_hk_commands import SECTOR
from x64_hk_process_input import MULTI, VARIANT, PROVIDER
from x64_hk_sector import CONTINUOUS

MACHINE = 'src/havok/physics/collide/agent3/machine/nn/hkpagentnnmachine_rtm_variant.cpp'
CONT_EH = CONTINUOUS.replace('.cpp', '_ehsc_noehsc_variant.cpp')
CONT_RTM = CONTINUOUS.replace('.cpp', '_rtm_variant.cpp')
NAME = 'hkAgentNnMachine_ProcessAgent'


def port_process_agent(s, path):
    if path not in (MACHINE, CONTINUOUS, CONT_EH, CONT_RTM, PROVIDER, SECTOR, MULTI, VARIANT):
        return s

    def change(old, new=''):
        nonlocal s
        if s.count(old) != 1:
            raise ValueError(f'{path}: recheck {old}')
        s = s.replace(old, new)

    def call(old, entry, src, dst, manager, checks):
        # No copies or sizeof-based operations on the partial local views.
        change(old, f'''static_assert({checks});
    ::ProcessAgentCFEDD0::{NAME}(reinterpret_cast<::hkpAgentNnEntry*>({entry}),
        *reinterpret_cast<const ::hkpProcessCollisionInput*>({src}),
        *reinterpret_cast<::hkpProcessCollisionOutput*>({dst}),
        reinterpret_cast<::hkpContactMgr*>({manager}));''')

    if path == MACHINE:
        # CFE370, CFF3C0 and CFEDD0 preserve shape and key while changing
        # the motion and parent. The temporary bodies are already live;
        # do not restart their lifetimes after storing the shape/key.
        for pair, source in [(('bodyTemp.m_body', 'bodyTemp.m_trans'), 'in'),
                             (('b.', 'b.t'), 'current'),
                             (('state.m_body', 'state.m_trans'), 'current')]:
            for side in 'AB':
                suffix = side.lower() if pair[0] == 'b.' else side
                body, transform = (prefix + suffix for prefix in pair)
                parent = f'{source}.m_body{side}'
                change(f'::new (&{body}) hkpCdBody({parent}, &{transform});',
                       f'{body}.m_parent = {parent};\n    {body}.m_motion = &{transform};')
        change('hkpProcessCollisionOutput& output)\n{\n    const hkpCdBody* a = entry->getCollidableA();',
               '''hkpProcessCollisionOutput& output, hkpContactMgr*)
{
    static_assert(offsetof(hkpAgentNnEntry, m_contactMgr) == 8 && offsetof(hkpAgentNnEntry, m_collidable) == 16);
    static_assert(sizeof(hkpAgentNnMachinePaddedEntry) == 0x20 && sizeof(hkpAgentNnMachineTimEntry) == 0x30);
    static_assert(offsetof(hkpProcessCollisionInput, m_pStepInfo) == 0x50 &&
                  offsetof(hkpProcessCollisionInput, m_pCollisionQualityInfo) == 0x60);
    static_assert(offsetof(hkpProcessCollisionOutput, m_fTimeOfImpact) == 0x3010 &&
                  offsetof(hkpProcessCollisionOutput, m_potentialContacts) == 0x3080);
    const hkpCdBody* a = entry->getCollidableA();''')
    elif path in (CONTINUOUS, CONT_EH, CONT_RTM):
        change('void __cdecl hkAgentNnMachine_ProcessAgent(ThingX* apX, ThingP* apP, ThingS* apS, int aiValue);')
        if path == CONT_RTM:
            return s
        if path == CONTINUOUS:
            call('hkAgentNnMachine_ProcessAgent(entry, processInput, processOutput, (int)entry->m_pObject);',
                 'entry', 'processInput', 'processOutput', 'entry->m_pObject',
                 'offsetof(ThingX, m_pObject) == 8 && offsetof(ThingP, m_afEntries) == 0x60 && offsetof(ThingS, m_blk3080) == 0x3080')
            call('hkAgentNnMachine_ProcessAgent(x, collisionInput, (ThingS*)&s, (int)x->m_pObject);',
                 'x', 'collisionInput', '&s', 'x->m_pObject',
                 'offsetof(S00d0c9c0_Ctx, m_fValue) == 0x3030 && sizeof(S00d0c9c0_Ctx) == 0x3090')
            call('hkAgentNnMachine_ProcessAgent(x, input, (ThingS*)&out, (int)x->m_pObject);',
                 'x', 'input', '&out', 'x->m_pObject', 'offsetof(S00d0d8b0_Out, m_potential) == 0x3080')
        else:
            change('extern "C" void __cdecl hkAgentNnMachine_ProcessAgent(S_00d0d150_AgentNnEntry*, const S00d0db40_Input&, S00d0db40_Output&, hkpContactMgr*);')
            call('hkAgentNnMachine_ProcessAgent(agent, input, output, (hkpContactMgr*)agent->m_pContactManager);',
                 'agent', '&input', '&output', 'agent->m_pContactManager',
                 'offsetof(S_00d0d150_AgentNnEntry, m_pContactManager) == 8 && offsetof(S00d0db40_Input, m_quality) == 0x60 && offsetof(S00d0db40_Output, m_akContactRecords) == 0x3080')
            change('void __cdecl ProcessGskAgentInput(NarrowPhaseAgentEntry*entry,const GskAgentInput&input,WorldOperationEntry&output,hkpContactMgr*mgr);')
            call('ProcessGskAgentInput(entry,input,processOutput,entry->m_pContactManager);',
                 'entry', '&input', '&processOutput', 'entry->m_pContactManager',
                 'offsetof(NarrowPhaseAgentEntry, m_pContactManager) == 8 && offsetof(GskAgentInput, m_pCollisionQualityInfo) == 0x60 && offsetof(WorldOperationEntry, m_akContactRecords) == 0x3080')
    elif path == PROVIDER:
        change('void __cdecl hkAgentNnMachine_ProcessAgent(CollisionPairEntry* in, ContactProcessingContext* input, ContactBufferState* collector, ContactManagerDispatch* agent);')
        call('hkAgentNnMachine_ProcessAgent(entry, processInput, processOutput, entry->m_pCollisionAgent);',
             'entry', 'processInput', 'processOutput', 'entry->m_pCollisionAgent',
             'offsetof(CollisionPairEntry, m_pCollisionAgent) == 8 && offsetof(ContactProcessingContext, quality) == 0x60 && offsetof(ContactBufferState, m_hitCount) == 0x3080')
    elif path == SECTOR:
        change('void hkAgentNnMachine_ProcessAgent(Entry *, Context *, Output *, CollisionManager *);')
        for item in ('current', 'entry'):
            call(f'hkAgentNnMachine_ProcessAgent({item}, &context, &output, {item}->manager);',
                 item, '&context', '&output', item + '->manager',
                 'offsetof(Entry, manager) == 8 && offsetof(Context, quality) == 0x60 && offsetof(Output, count) == 0x3080')
    else:
        change('void __cdecl hkAgentNnMachine_ProcessAgent(Agent*, Dispatcher*, Output*, Manager*);')
        if path == VARIANT:
            return s
        call('hkAgentNnMachine_ProcessAgent(agent, d, &out, agent->manager);',
             'agent', 'd', '&out', 'agent->manager',
             'offsetof(Agent, manager) == 8 && offsetof(Dispatcher, f060) == 0x60 && offsetof(Output, potential) == 0x3080')
    return '#include "fnv_win32_hk_process_agent.h"\n' + s
