"""Win32 PC collision input copies and temporary spare-sector ownership."""
from x64_hk_job_insert import SIM, WORLD_DIR
from x64_hk_dynamics import SECTOR

PHANTOM = 'src/havok/physics/dynamics/phantom/hkpcachingshapephantom.cpp'
PROVIDER = WORLD_DIR + 'simulation/hkpsimulation.cpp'
MULTI = SIM + '.cpp'
VARIANT = SIM + '_rtm_variant.cpp'


def port_process_input(s, path):
    if path not in (PHANTOM, PROVIDER, SECTOR, MULTI, VARIANT):
        return s

    def change(old, new):
        nonlocal s
        if s.count(old) != 1:
            raise ValueError(f'{path}: recheck {old}')
        s = s.replace(old, new)

    def copy(decl, old, dst, src, check):
        change(decl, '')
        change(old, f'static_assert({check});\n'
               f'    reinterpret_cast<FnvProcessInput*>({dst})->copyFields('
               f'*reinterpret_cast<const FnvProcessInput*>({src}));')

    if path == PROVIDER:
        a = s.index('struct FUN_00cfa7d0\n')
        b = s.index('\n}', s.index('// @fnv 0x00cfa7d0', a)) + 2
        if s[a:b].count('// @fnv ') != 1:
            raise ValueError(path)
        s = s[:a] + '#include "fnv_win32_hk_process_input.inl"\n' + s[b:]
        copy('void __thiscall FUN_00cfa7d0(const int* source);', 'state.FUN_00cfa7d0(source);',
             '&state', 'source', 'sizeof(state) == 0x80 && offsetof(FNVState_CFA5F0, result64) == 0x64')
        a = s.index('struct FNVAudio_CFA5F0 {')
        b = s.index('extern "C" void __cdecl hkpSimulation_collideEntitiesBroadPhaseDiscrete', a)
        s = s[:a] + s[b:]
        change('FNVAudioHolder_CFA5F0* __cdecl hkMemoryRouter_getInstance();', '')
        change('''if (state.result64) {
        FNVAudioHolder_CFA5F0* holder = hkMemoryRouter_getInstance();
        holder->audio10->v2(state.result64, 0x200);
    }''', 'FnvProcessInput::releaseSpare(reinterpret_cast<void*>(state.result64));')
    elif path == PHANTOM:
        copy('void FUN_00cfa7d0(const hkpProcessCollisionInput& kOther);', 'FUN_00cfa7d0(kOther);',
             'this', '&kOther', 'sizeof(*this) == 0x80 && offsetof(hkpProcessCollisionInput, m_spareAgentSector) == 0x64')
        change('if (m_spareAgentSector)\n            hkMemoryRouter_getInstance().heap().blockFree(m_spareAgentSector, 0x200);',
               'FnvProcessInput::releaseSpare(m_spareAgentSector);')
    elif path == SECTOR:
        copy('void FUN_00cfa7d0(const Input *);', 'context.FUN_00cfa7d0(&tl->input);',
             '&context', '&tl->input', 'sizeof(Context) == 0x80 && offsetof(Context, allocation) == 0x64')
        a = s.index('struct Allocator { virtual void v0(); virtual void v1(); virtual void release')
        b = s.index('__forceinline Quality *qualityAt', a)
        s = s[:a] + s[b:]
        change('if (context.allocation) { Memory *m = hkMemoryRouter_getInstance(); Allocator *a = m->allocator; a->release(context.allocation, 512); }',
               'FnvProcessInput::releaseSpare(context.allocation);')
    elif path == MULTI:
        copy('void FUN_00cfa7d0(HkFloatHolder* h);', 'collector.sub2.FUN_00cfa7d0(world->unk78);',
             '&collector.sub2', 'world->unk78',
             'offsetof(HkCollector, sub2) == 0x90 && sizeof(HkSub2) == 0x80 && offsetof(HkSub2, unk64) == 0x64')
        copy('void FUN_00cfa7d0(const CollisionInput*);', 'context.input.FUN_00cfa7d0(world->input);',
             '&context.input', 'world->input',
             'offsetof(ProcessingContext, input) == 0x90 && sizeof(CollisionInput) == 0x80 && offsetof(CollisionInput, scratch) == 0x64')
        change('''if (collector.sub2.unk64)
        {
            HkMemHolder* h = hkMemoryRouter_getInstance();
            h->m10->free(collector.sub2.unk64, 0x200);
        }''', 'FnvProcessInput::releaseSpare(collector.sub2.unk64);')
        change('if (context.input.scratch)\n                    ((ThreadState*)hkMemoryRouter_getInstance())->heap().freeBlock(context.input.scratch, 512);',
               'FnvProcessInput::releaseSpare(context.input.scratch);')
    else:
        change('void FUN_00cfa7d0(const CollisionInput*);', '')
        copy('void FUN_00cfa7d0(Sub78* s);', 'edi->m_90.FUN_00cfa7d0(m_0c->m_78);',
             '&edi->m_90', 'm_0c->m_78', 'offsetof(EdiObj, m_90) == 0x90 && sizeof(RegB) == 0x80')
    return '#include "fnv_win32_hk_process_input.h"\n' + s
