"""Exercise the native Win32 formatter and queued file descriptions without opening files."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import section


def run():
    cl, env = find_msvc('x86')
    runtime = ROOT / 'tools/x64'
    bodies = [
        section('src/fallout_shared/magic/effectitemlist.cpp', 'int __cdecl BSsprintf('),
        section('src/staging/blk_00c20000_od_ob1_variant.cpp', 'struct QEntry\n{',
                'bool QRequest::QueuedFileEntry_GetDescription('),
    ]
    scratch = ROOT / 'out'
    scratch.mkdir(exist_ok=True)
    with TemporaryDirectory(prefix='queued-description-', dir=scratch) as folder:
        out = Path(folder)
        env.update(TEMP=folder, TMP=folder)
        (out / 'queued_description.inl').write_text('\n'.join(bodies), encoding='latin1')
        for opt in ('/Od', '/O2'):
            image = out / ('queued_description_' + opt[1:] + '.exe')
            subprocess.run([
                cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', opt,
                '/I' + folder, '/I' + str(ROOT / 'include'),
                str(runtime / 'queued_description_smoke.cpp'), '/Fe:' + str(image),
                '/link', '/INCREMENTAL:NO', '/MACHINE:X86',
            ], cwd=out, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 queued description test')
            subprocess.run([image], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {opt}: formatting, queue descriptions, exact capacity and guards passed')


if __name__ == '__main__':
    run()
