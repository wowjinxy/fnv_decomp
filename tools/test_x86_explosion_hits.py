"""Exercise the generated Win32 explosion hit reads and signed count."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition


def run():
    path = 'src/fallout/ai/combat/explosion'
    main = source(path + '.cpp')
    getter = 'NavMesh* NavMeshPtr::AnimatingText_GetFullText()'
    assert getter not in main and getter not in source(path + '_o2_nood_variant.cpp')
    text = r'''
#include <cassert>
#include <cstddef>
#include "NavMeshPtr.h"
static_assert(sizeof(NavMeshPtr)==4 && offsetof(NavMeshPtr,m_pObject)==0);
'''
    # Load the actual getter. Observe the outgoing hit notification.
    text += definition(main, 'struct H00622570\n') + r''';
static int notified;
void H00622570::UpdateState_00622570(bool hit) { notified=hit; }
'''
    text += definition(source('tools/x64/fnv_native_obstacles.inl'), getter) + '\n'
    for name, result in [('FUN_009afc30_shell', 'NavMesh* '), ('FUN_009afc50_shell', 'NavMesh* '),
                         ('S009afc70', 'void* __thiscall ')]:
        text += definition(main, 'struct ' + name + '\n') + ';\n'
        text += definition(main, result + name + '::hkpFixedBufferCdPointCollector_') + '\n'
    text += r'''
static_assert(offsetof(FUN_009afc50_shell,m_navMeshPtr)==20);
static_assert(offsetof(S009afc70,m_navMeshPtr)==20);
int main() {
    // ABI views of the six Win32 words in the real fixed-buffer collector.
    unsigned words[6]={1,2,0x12345678,4,5,0};
    H00622570 notification;
    for (int count=-1; count<=2; ++count) {
        words[5]=count;
        auto* hits=reinterpret_cast<FUN_009afc30_shell*>(words);
        assert((unsigned)hits->hkpFixedBufferCdPointCollector_getHits()==words[2]);
        auto* size=reinterpret_cast<FUN_009afc50_shell*>(words);
        assert((int)size->hkpFixedBufferCdPointCollector_getHits()==count);
        auto* check=reinterpret_cast<S009afc70*>(words);
        notified=-1;
        assert(check->hkpFixedBufferCdPointCollector_hasHit(&notification)==&notification);
        assert(notified==(count>0) && words[5]==unsigned(count));
    }
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-hit-') as tmp:
        cpp = Path(tmp) / 'hit.cpp'
        cpp.write_text(text, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: explosion hit reads passed')


if __name__ == '__main__':
    run()
