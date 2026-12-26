"""Win32 Havok fixed command queue and shared DF25F0 dispatch."""
from x64_hk_dynamics import POST, SECTOR
from x64_hk_job_insert import SPLIT, WORLD_DIR

MACHINE = WORLD_DIR + 'commandqueue/hkpphysicscommandmachine.cpp'


def port_commands(s, path):
    if path not in (SPLIT, MACHINE, SECTOR, POST):
        return s

    def change(old, new, n=1):
        nonlocal s
        if s.count(old) != n:
            raise ValueError(f'{path}: recheck {old}')
        s = s.replace(old, new)

    init = 'hkpFixedSizePhysicsCommandQueue_256_hkpFixedSizePhysicsCommandQueue_256'
    if path == SPLIT:
        a = s.index('struct FUN_00d93310_cls {')
        b = s.index('\n}', s.index('// @fnv 0x00d93310', a)) + 2
        if s[a:b].count(init) != 2 or s[a:b].count('// @fnv ') != 1:
            raise ValueError('recheck D93310')
        s = s[:a] + '''// @fnv 0x00d93310
FnvFixedPhysicsCommands* FnvFixedPhysicsCommands::initialize()
{
    offset = offsetof(FnvFixedPhysicsCommands, commands);
    size = 0;
    capacity = sizeof(commands);
    return this;
}''' + s[b:]
    elif path == SECTOR:
        a = s.index('struct PhysicsCommand {')
        b = s.index('extern int DAT_010d3df8', a)
        if init not in s[a:b] or '// @fnv ' in s[a:b]:
            raise ValueError('recheck worker commands')
        s = s[:a] + s[b:]
        change('CommandBuffer commands;', 'FnvFixedPhysicsCommands commands;')
        change('PhysicsCommand *', 'FnvPhysicsCommand *', 4)
        change('owner.commands.' + init + '();', 'owner.commands.initialize();')
        change('void hkPhysicsCommandMachineProcess(World *, void *, int);', '')
        change('hkPhysicsCommandMachineProcess(tl->world,',
               'hkPhysicsCommandMachineProcess(reinterpret_cast<hkpWorld*>(tl->world),')
    elif path == POST:
        change('extern "C" int __cdecl hkPhysicsCommandMachineProcess(Worker* world, char* begin, int size);', '')
        change('hkPhysicsCommandMachineProcess(*tl,',
               'hkPhysicsCommandMachineProcess(reinterpret_cast<hkpWorld*>(*tl),')
    else:
        change('void hkPhysicsCommandMachineProcess(int world, CommandRecord* begin, int size)\n{',
               '''void __cdecl hkPhysicsCommandMachineProcess(hkpWorld* world, void* bytes, int size)
{
    static_assert(sizeof(CommandRecord) == sizeof(FnvPhysicsCommand));
    static_assert(offsetof(CommandRecord, x) == 4 && offsetof(CommandRecord, y) == 8);
    static_assert(offsetof(CommandObject, state30) == 0x30 && offsetof(CommandFlags, flags12) == 0x12);
    auto* begin = static_cast<CommandRecord*>(bytes);''')
        change('int ctx = *(volatile int*)&world;', 'int ctx = reinterpret_cast<int>(world);')
    return '#include "fnv_win32_hk_commands.h"\n' + s
