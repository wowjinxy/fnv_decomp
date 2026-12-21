"""Exercise native script manager, runner and 0x0D extra-data access on Win32."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import prepare_headers, section

MANAGER = 'src/fallout_shared/tesscriptrunmanager.cpp'
EXTRA = 'src/fallout_shared/extradatalist.cpp'
LOOKUP = 'tools/x64/fnv_native_tes_extra_list.inl'


def fixture():
    return '\n'.join((
        section('src/fallout_shared/expression.cpp', 'CExpression::CExpression()'),
        section('src/fallout_shared/expression.cpp', 'CExpression::~CExpression()', end=';'),
        section(MANAGER, 'ScriptRunManager::ScriptRunManager()'),
        section(MANAGER, 'ScriptRunner::ScriptRunner()'),
        section('src/staging/blk_005e0000_od.cpp', 'bool ScriptRunner::IsRunning() const'),
        section('src/fallout_shared/tesscript.cpp', 'ScriptHeaderData* Script::GetHeader()'),
        section(LOOKUP, 'std::recursive_mutex& NativeExtraListLock()'),
        section(LOOKUP, 'BSExtraData* FindExtra('),
        section(LOOKUP, 'BSExtraData* BaseExtraList::GetExtraData(unsigned char type) {',
                'BSExtraData* BaseExtraList::GetExtraData(unsigned char type) const'),
        section(LOOKUP, 'BSExtraData* ExtraDataList::GetExtraData(unsigned char type)', end='}'),
        section(EXTRA, 'Script* ExtraDataList::ExtraDataList_GetScript()'),
        section(EXTRA, 'ScriptLocals* ExtraDataList::ExtraDataList_GetScriptLocals()'),
        section(EXTRA, 'ScriptLocals* ExtraDataList::GetScriptLocalData()'),
    ))


def run():
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    probe = Path(__file__).resolve().parent / 'x64/script_access_smoke.cpp'
    scratch = ROOT / 'out'
    scratch.mkdir(parents=True, exist_ok=True)
    with TemporaryDirectory(prefix='script-access-', dir=scratch) as folder:
        out = Path(folder)
        env.update(TEMP=folder, TMP=folder)
        prepare_headers(out, runtime, str(probe))
        (out / 'script_access_bodies.inl').write_text(fixture(), encoding='latin1')
        for opt in ('Od', 'O2'):
            exe = out / ('script_access_' + opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', '/' + opt,
                            '/FI' + str(runtime / 'fnv_x64.h'), '/I' + folder, '/I' + str(runtime),
                            str(probe), '/Fe:' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 script access test')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 /{opt}: script manager, active runner, writable header and 0x0D script/locals passed')


if __name__ == '__main__':
    run()
