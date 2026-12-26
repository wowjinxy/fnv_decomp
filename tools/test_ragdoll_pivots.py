"""Isolate the Win32 ragdoll selectors and two alignment loops from the physics world."""
import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_aabb_index import function, unit
from test_vector_checks import release_image
from x64_ragdoll import BASE, CHILD, FIRST, SECOND


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--build', type=Path, required=True)
    args = parser.parse_args()
    cl, env = find_msvc('x86')
    include = args.build.resolve() / 'sources/include'
    child, second = unit(CHILD), unit(SECOND)
    code = (function(unit(BASE), 'bool FnvRagdoll::supported(') +
            function(unit(FIRST), 'void* FnvRagdoll::pivotA(') +
            function(second, 'void* FnvRagdoll::pivotB(') +
            child[child.index('struct __declspec(align(16)) PivotVec\n'):] +
            second[second.index('__declspec(align(16)) struct RagdollVectorWords'):])
    with TemporaryDirectory(prefix='ragdoll-') as tmp:
        work = Path(tmp)
        (work / 'ragdoll_methods.inl').write_text(code, encoding='latin1')
        for opt in ('Od', 'O2'):
            exe = work / (opt + '.exe')
            subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/' + opt,
                            '/I' + tmp, '/I' + str(include),
                            str(ROOT / 'tools/x64/ragdoll_pivots_smoke.cpp'),
                            '/Fe:' + str(exe)], cwd=work, env=env, check=True)
            subprocess.run([exe], cwd=work, env=env, timeout=15, check=True)
            release_image(exe)
            print('Win32', opt, 'ragdoll selectors and alignment loops passed')


if __name__ == '__main__':
    main()
