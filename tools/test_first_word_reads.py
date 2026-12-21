"""Check inventory and sound accessors at PC 00559450 and radio list traversal."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import section


def run():
    cl, env = find_msvc('x86')
    lists = 'src/bscore/bssimplelist.inl'
    inventory = 'src/fallout_shared/inventorychanges.cpp'
    tile = 'src/bsmenu/tile_ob1_variant.cpp'
    extra = 'src/fallout_shared/extradatalist.cpp'
    stage = 'src/staging/blk_00760000_od.cpp'
    globals_unit = 'src/generated/global_object_initializers2.cpp'
    bodies = [
        section(lists, 'template<class T> BSSimpleList<T>::BSSimpleList()'),
        section(lists, 'template<class T> void BSSimpleList<T>::RemoveAll()'),
        section(lists, 'template<class T> BSSimpleList<T>::~BSSimpleList()'),
        section(globals_unit, 'BSSimpleList<FalloutRadio::RadioStationState*> DAT_011dd554;', end=';'),
        section(globals_unit, 'BSSimpleList<FalloutRadio::RadioReceiver*> DAT_011dd58c;', end=';'),
        section(globals_unit, 'BSSimpleList<unsigned int> DAT_011dd59c;', end=';'),
        section(inventory, 'InventoryStackRecord::InventoryStackRecord()'),
        section(inventory, 'InventoryStackRecord::~InventoryStackRecord()'),
        section(tile, 'inline BSSoundHandle::BSSoundHandle()', end='{}'),
        section(tile, 'inline BSSoundHandle::~BSSoundHandle()', end='{}'),
        section(extra, 'bool BSSoundHandle::operator==(const BSSoundHandle& other) const'),
        section(extra, 'bool BSSoundHandle::operator!=(const BSSoundHandle& other) const'),
        section(stage, 'bool BSSoundHandle::operator==(unsigned int value) const'),
        section(stage, 'bool BSSoundHandle::operator!=(unsigned int value)'),
    ]
    with TemporaryDirectory(prefix='first-word-') as folder:
        out = Path(folder)
        (out / 'accessor_bodies.inl').write_text('\n'.join(bodies), encoding='latin1')
        exe = out / 'reads.exe'
        for optimize in ('/Od', '/O2'):
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', optimize,
                            '/I' + str(ROOT / 'include'), '/I' + str(out),
                            str(ROOT / 'tools/x64/first_word_reads_smoke.cpp'), '/Fe' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 test image')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {optimize}: radio lists, inventory list identity and sound ID comparisons passed')


if __name__ == '__main__':
    run()
