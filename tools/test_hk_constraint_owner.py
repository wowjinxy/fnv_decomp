"""Win32: check actual island callback bits and both notification walks."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function
from test_hk_relocation_support import native_support
from test_vector_checks import release_image
from x64_hk_union_find import OPS, SPLIT, WORLD
from x64_hk_runtime_storage import STRING, READER, CONSTRAINT, JOBS, SEMAPHORE, MT_SYSTEM
from x64_hk_job_wait import WAIT, FIND, RULES, QUERY
from x64_hk_job_handles import WORKER, THREAD, CLOSE
from x64_hk_job_pool import CPU, START
from link_x64 import compile_support
from x64_hk_constraint_array import RESERVE, BACKWARD, GROUPS
from x64_hk_constraint_info import ATOM, DATA
from x64_sources import prepare_selected_tree
from x64_hk_sector import UTILS, SECTOR
from x64_hk_commands import MACHINE, SPLIT as COMMAND_INIT
from x64_hk_process_input import PROVIDER


def main():
    cl, env = find_msvc('x86')
    callbacks = WORLD + 'util/hkpworldcallbackutil.cpp'
    with TemporaryDirectory(prefix='hk-constraint-') as folder:
        temp = Path(folder)
        src = temp / 'sources'
        units = [callbacks, OPS, SPLIT, STRING, READER, CONSTRAINT, RESERVE, BACKWARD, GROUPS, ATOM, DATA, JOBS]
        base_system = 'src/havok/common/base/system/hkbasesystem.cpp'
        prepare_selected_tree(ROOT, src, units + [SEMAPHORE, MT_SYSTEM, WAIT, FIND, RULES, base_system,
                                                  WORKER, THREAD, CLOSE, CPU, START, QUERY, UTILS, SECTOR,
                                                  MACHINE, COMMAND_INIT, PROVIDER], 'x86')
        assert 'fnv_win32_hk_constraint_info.inl' in (src / OPS).read_text(encoding='latin1')
        assert 'fnv_win32_hk_constraint_owner.inl' in (src / SPLIT).read_text(encoding='latin1')
        owner = (src / 'include/fnv_win32_hk_constraint_owner.inl').read_text(encoding='latin1')
        s = (src / callbacks).read_text(encoding='latin1')
        code = owner[owner.index('void hkpConstraintOwner::'):owner.index('static_assert(')]
        code += function(owner, '// @fnv 0x00d07100')
        code += s[s.index('static __forceinline void D00370Array_removeAtAndCopy'):s.index('// Callers so the file-static')]
        code += s[s.index('class ProfTarget'):s.index('// Iterates m_kTargets in reverse, calling v2')]
        code += function(s, '// @fnv 0x00d00a00')
        code += function(s, 'struct D00960Listener') + ';\n'
        code += function(s, '// @fnv 0x00d00960')
        code += function((src / STRING).read_text(encoding='latin1'), '// @fnv 0x00cb1270')
        code += function((src / STRING).read_text(encoding='latin1'), '// @fnv 0x00cb1280')
        code += function((src / STRING).read_text(encoding='latin1'), '// @fnv 0x00cb1260')
        jobs = (src / JOBS).read_text(encoding='latin1')
        assert 'fnv_win32_hk_job_ring.h' in jobs
        code += '#include <fnv_win32_hk_job_ring.h>\n'
        code += function(jobs, 'struct S_00d05020_Job\n{') + ';\n'
        code += function(jobs, '// @fnv 0x00d056d0')
        for name in ('Item', 'LunaCallbackItem'):
            code += function(jobs, 'struct ' + name + '\n{') + ';\n'
        assert 'fnv_win32_hk_job_setup.inl' in (src / MT_SYSTEM).read_text(encoding='latin1')
        assert 'fnv_win32_hk_job_shutdown.inl' in jobs
        code += function(jobs, '// @fnv 0x00d056a0')
        code += '#include <fnv_win32_hk_lock.inl>\n#include <fnv_win32_hk_semaphore.h>\n'
        code += function((src / SEMAPHORE).read_text(encoding='latin1'), '// @fnv 0x00d04370')
        code += '#include <fnv_win32_hk_job_storage.h>\n#include <fnv_win32_hk_job_setup.inl>\n'
        code += '#include <fnv_win32_hk_job_shutdown.inl>\n'
        code += function(jobs, '// @fnv 0x00d04890')
        semaphore = (src / SEMAPHORE).read_text(encoding='latin1')
        code += function(semaphore, '// @fnv 0x00d04350')
        code += '#include <fnv_win32_hk_thread_handle.h>\n'
        for unit, address in ((THREAD, 'd87910'), (CLOSE, 'd87920'), (THREAD, 'd87a70')):
            code += function((src / unit).read_text(encoding='latin1'), '// @fnv 0x00' + address)
        worker = (src / WORKER).read_text(encoding='latin1')
        code += '#include <fnv_win32_hk_worker.h>\n'
        code += function(worker, '// @fnv 0x00d2cd80')
        code += function(worker, '// @fnv 0x00d2cda0')
        assert 'fnv_win32_hk_job_rules.inl' in (src / RULES).read_text(encoding='latin1')
        create = (src / 'include/fnv_win32_hk_job_create.inl').read_text(encoding='latin1')
        assert 'queue->updateJobQueryRules();' in create and '0x00d05490' in create
        code += '#include <fnv_win32_hk_job_rules.inl>\n'
        code += function(semaphore, '// @fnv 0x00d04380')
        code += function(semaphore, '// @fnv 0x00d04390')
        code += function((src / WAIT).read_text(encoding='latin1'), '// @fnv 0x00d043b0')
        code += function(jobs, '// @fnv 0x00d043c0')
        assert 'fnv_win32_hk_job_wake.inl' in jobs
        code += '#include <fnv_win32_hk_job_wake.inl>\n'
        assert 'fnv_win32_hk_job_lock.inl' in jobs
        code += '#include <fnv_win32_hk_job_lock.inl>\n'
        code += '#include <fnv_win32_hk_job_thread.h>\n'
        code += function((src / base_system).read_text(encoding='latin1'), '// @fnv 0x00cbb960')
        code += function(jobs, '// @fnv 0x00d05450')
        setup = (src / WAIT).read_text(encoding='latin1')
        assert 'fnv_win32_hk_job_assign.inl' in setup
        code += '#include <fnv_win32_hk_job_assign.inl>\n'
        code += function(setup, '// @fnv 0x00d043d0')
        code += function(setup, '// @fnv 0x00d043e0')
        code += function(setup, '// @fnv 0x00d04570')
        finder = (src / FIND).read_text(encoding='latin1')
        assert 'fnv_win32_hk_job_find.inl' in finder
        dispatch = (src / 'include/fnv_win32_hk_job_dispatch.inl').read_text(encoding='latin1')
        assert 'S_00d05020_JobQueue::' not in jobs and 'Worker::hkJobQueue_finishJob' not in jobs
        assert dispatch.count('findJobInternal(') == 3
        assert 'findJobInternal(-1, lockQueue(nullptr), waitStatus, slot)' in dispatch
        assert 'fnv_win32_hk_job_dispatch.inl' in jobs
        code += function(jobs, '// @fnv 0x00d04550')
        code += '#include <fnv_win32_hk_job_find.inl>\n'
        code += '#include <fnv_win32_hk_job_dispatch.inl>\n'
        assert 'fnv_win32_hk_job_insert.inl' in jobs
        code += '#include <fnv_win32_hk_job_insert.inl>\n'
        assert 'fnv_win32_hk_sector.inl' in (src / UTILS).read_text(encoding='latin1')
        code += '#include <fnv_win32_hk_sector.inl>\n'
        assert 'fnv_win32_hk_process_input.inl' in (src / PROVIDER).read_text(encoding='latin1')
        code += '#include <fnv_win32_hk_process_input.inl>\n'
        sector = (src / SECTOR).read_text(encoding='latin1')
        code += '#include <fnv_win32_hk_commands.h>\n'
        code += function((src / COMMAND_INIT).read_text(encoding='latin1'), '// @fnv 0x00d93310')
        machine = (src / MACHINE).read_text(encoding='latin1')
        code += machine[machine.index('struct CommandFlags\n'):] + '\n'
        code += 'namespace SectorWorker {\n'
        code += sector[sector.index('struct AddCommand {'):sector.index('struct __declspec(align(16)) Owner')]
        code += function(sector, 'struct __declspec(align(16)) Owner') + ';\n'
        code += function(sector, '__forceinline void storeResults(')
        code += '\n}\n'
        assert 'fnv_win32_hk_job_create.inl' in jobs
        assert 'fnv_win32_hk_mt.inl' in (src / MT_SYSTEM).read_text(encoding='latin1')
        code += '#include <fnv_win32_hk_job_create.inl>\n'
        code += '#include <AutoMemContext.h>\n#include <fnv_win32_hk_mt.h>\n'
        mt = (src / 'include/fnv_win32_hk_mt.inl').read_text(encoding='latin1')
        code += function(mt, '// @fnv 0x00cbf2f0')
        query = (src / QUERY).read_text(encoding='latin1')
        assert 'fnv_win32_hk_query_callbacks.inl' in query
        code += query[query.index('struct SDF7_Cmd16\n'):query.index('// @fnv 0x00df7ad0')]
        code += function(query, '// @fnv 0x00df7ad0')
        code += function(query, 'struct Param3Struct\n') + ';\n'
        code += function(query, '// @fnv 0x00df9880')
        code += '#include <fnv_win32_hk_queries.h>\n'
        from textwrap import dedent
        adapters = (src / 'include/fnv_win32_hk_query_callbacks.inl').read_text(encoding='latin1')
        adapters = dedent(adapters.split('namespace FnvHkQueries {', 1)[1].rsplit('}', 1)[0])
        for name in ('popQuery', 'popRay'):
            code += 'namespace FnvHkQueries {\n' + function(adapters, 'int __cdecl ' + name + '(') + '}\n'
        reader = (src / READER).read_text(encoding='latin1')
        code += 'class BufferedReaderSource;\n' + function(reader, 'class BufferedReaderBuffer\n{') + ';\n'
        code += function(reader, '// @fnv 0x00d2b900')
        ops = (src / CONSTRAINT).read_text(encoding='latin1')
        code += next(l for l in ops.splitlines() if l.startswith('const unsigned short FnvConstraint::extraBytes')) + '\n'
        code += ops[ops.index('struct S_00d27820_Node;'):ops.index('// @fnv 0x00d27820')]
        code += function(ops, '// @fnv 0x00d27820')
        assert 'fnv_win32_hk_constraint_array.inl' in (src / GROUPS).read_text(encoding='latin1')
        reserve = (src / RESERVE).read_text(encoding='latin1')
        code += function(reserve, 'struct FUN_00d06c30_cls\n{') + ';\n'
        code += function(reserve, '// @fnv 0x00d06c30')
        code += function((src / BACKWARD).read_text(encoding='latin1'), '// @fnv 0x00d2cb70')
        code += '#include <fnv_win32_hk_constraint_array.inl>\n'
        assert 'fnv_win32_hk_modifier.inl' in (src / GROUPS).read_text(encoding='latin1')
        code += '#include <fnv_win32_hk_modifier.inl>\n'
        atoms = (src / ATOM).read_text(encoding='latin1')
        code += function(atoms, 'class hkpIgnoreModifierConstraintAtom :') + ';\n'
        for marker in ('0x00d22030', '0x00d22090', '0x00d22120'):
            code += function(atoms, '// @fnv ' + marker)
        (temp / 'callbacks.inl').write_text(code, encoding='latin1')
        support = native_support(cl, env, temp, src, reflection=False)
        support.append(compile_support(cl, env, temp, 'fnv_native_havok_system', (src / 'include',),
                                       cxx=True, options=('/std:c++17', '/Zc:sizedDealloc-', '/Gy', '/O2')))
        for mode in ('Od', 'O2'):
            exe = temp / (mode + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Gy', '/' + mode,
                            '/I' + folder, '/I' + str(src / 'include'), '/Zc:sizedDealloc-',
                            str(ROOT / 'tools/x64/hk_constraint_owner_smoke.cpp'),
                            str(src / DATA), str(src / CPU), str(src / START), '/Fe:' + str(exe),
                            *support, '/link', '/OPT:REF', 'advapi32.lib'], cwd=temp, env=env, check=True)
            subprocess.run([exe], cwd=temp, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', mode, 'queue dispatch, CPU pool, shutdown, modifiers, totals, notifications, insertion, removal and moves passed')


if __name__ == '__main__':
    main()
