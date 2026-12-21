"""Check inventory and sound accessors at PC 00559450 and radio receiver lifetimes."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import prepare_headers, section


def run():
    cl, env = find_msvc('x86')
    lists = 'src/bscore/bssimplelist.inl'
    inventory = 'src/fallout_shared/inventorychanges.cpp'
    tile = 'src/bsmenu/tile_ob1_variant.cpp'
    extra = 'src/fallout_shared/extradatalist.cpp'
    stage = 'src/staging/blk_00760000_od.cpp'
    radio = 'src/fallout/audio/falloutradio.cpp'
    globals_unit = 'src/generated/global_object_initializers2.cpp'
    bodies = [
        section(lists, 'template<class T> BSSimpleList<T>::BSSimpleList()'),
        section(lists, 'template<class T> BSSimpleList<T>::BSSimpleList(T& item)'),
        section(lists, 'template<class T> void BSSimpleList<T>::AddHead(T& item)'),
        section(lists, 'template<class T> void BSSimpleList<T>::RemoveHead()'),
        section(lists, 'template<class T> void BSSimpleList<T>::RemoveAll()'),
        section(lists, 'template<class T> BSSimpleList<T>::~BSSimpleList()'),
        section(globals_unit, 'BSSimpleList<FalloutRadio::RadioStationState*> DAT_011dd554;', end=';'),
        section(globals_unit, 'BSSimpleList<FalloutRadio::RadioReceiver*> DAT_011dd58c;', end=';'),
        section(globals_unit, 'BSSimpleList<unsigned int> DAT_011dd59c;', end=';'),
        section(inventory, 'InventoryStackRecord::InventoryStackRecord()'),
        section(inventory, 'InventoryStackRecord::~InventoryStackRecord()'),
        section(tile, 'inline BSSoundHandle::BSSoundHandle()', end='{}'),
        section(tile, 'inline BSSoundHandle::~BSSoundHandle()', end='{}'),
        section(radio, 'FalloutRadio::RadioReceiver::RadioReceiver()', end='{}'),
        section(radio, 'FalloutRadio::RadioStationState::RadioStationState()', end='{}'),
        section(radio, 'FalloutRadio::RadioConversation::RadioConversation()'),
        section('src/staging/blk_00820000_od.cpp', 'FalloutRadio::RadioReceiver::~RadioReceiver()', end='{}'),
        section(radio, 'FalloutRadio::RadioReceiver* __cdecl FalloutRadio::GetActiveReceiver('),
        section(extra, 'bool BSSoundHandle::operator==(const BSSoundHandle& other) const'),
        section(extra, 'bool BSSoundHandle::operator!=(const BSSoundHandle& other) const'),
        section(stage, 'bool BSSoundHandle::operator==(unsigned int value) const'),
        section(stage, 'bool BSSoundHandle::operator!=(unsigned int value)'),
    ]
    runtime = ROOT / 'tools/x64'
    (ROOT / 'out').mkdir(exist_ok=True)
    with TemporaryDirectory(prefix='first-word-', dir=ROOT / 'out') as folder:
        out = Path(folder)
        env.update(TEMP=folder, TMP=folder)
        prepare_headers(out, runtime, 'first_word_reads_smoke.cpp')
        (out / 'accessor_bodies.inl').write_text('\n'.join(bodies), encoding='latin1')
        exe = out / 'reads.exe'
        for optimize in ('/Od', '/O2'):
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', optimize,
                            '/FI' + str(runtime / 'fnv_x64.h'), '/I' + folder, '/I' + str(runtime),
                            str(runtime / 'first_word_reads_smoke.cpp'), str(runtime / 'fnv_native_allocator.cpp'),
                            str(runtime / 'fnv_native_global_new.cpp'), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 test image')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {optimize}: radio lists and receiver lifetime, inventory list identity and sound IDs passed')


if __name__ == '__main__':
    run()
