"""Check inventory and sound accessors at PC 00559450 and radio/dialogue ownership."""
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
    radio_stage = 'src/staging/blk_00820000_od.cpp'
    strings = 'src/bscore/bsstring.cpp'
    list_unit = 'src/bscore/bssimplelist_h_unit.cpp'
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
        section(radio, 'bool DAT_011dd434 =', end=';'),
        section(radio, 'unsigned char DAT_011dd435 =', end=';'),
        section(radio, 'unsigned char DAT_011dd436 =', end=';'),
        section(radio, 'unsigned char DAT_011dd437 =', end=';'),
        section(radio, 'unsigned int DAT_011dd424 =', end=';'),
        section(radio, 'unsigned int DAT_011dd428 =', end=';'),
        section(radio, 'unsigned int FalloutRadio::ms_uiRadioSyncFlags =', end=';'),
        section(radio, 'unsigned int DAT_011dd43c =', end=';'),
        section(radio, 'TESSound* DAT_011dd440 =', end=';'),
        section(radio, 'const char DAT_0107ce14[] =', end=';'),
        section(inventory, 'InventoryStackRecord::InventoryStackRecord()'),
        section(inventory, 'InventoryStackRecord::~InventoryStackRecord()'),
        section(tile, 'inline BSSoundHandle::BSSoundHandle()', end='{}'),
        section(tile, 'inline BSSoundHandle::~BSSoundHandle()', end='{}'),
        section(radio, 'FalloutRadio::RadioReceiver::RadioReceiver()', end='{}'),
        section(radio, 'FalloutRadio::RadioStationState::RadioStationState()', end='{}'),
        section(radio, 'FalloutRadio::RadioConversation::RadioConversation()'),
        section(radio_stage, 'FalloutRadio::RadioReceiver::~RadioReceiver()', end='{}'),
        section(radio_stage, 'FalloutRadio::RadioStationState::~RadioStationState()', end='{}'),
        section(radio_stage, 'FalloutRadio::RadioConversation::~RadioConversation()'),
        section('include/BSStringReads.inl', 'template <class T> inline const T* BSStringT<T>::String() const'),
        section(strings, 'unsigned int __cdecl BSMAX(unsigned int auiFirst,'),
        section(strings, 'namespace {\nenum', 'template BSStringT<char>& BSStringT<char>::operator=(', end=';'),
        section('src/fallout/dialogue/dialogueresponse.cpp', 'DialogueResponse::DialogueResponse()'),
        section(radio_stage, 'DialogueResponse::~DialogueResponse()', end='{}'),
        section('src/fallout/ai/highprocess.cpp', 'DialogueItem::DialogueItem()'),
        section('src/fallout/dialogue/dialogueitem.cpp', 'DialogueItem::~DialogueItem()'),
        section('src/fallout/ai/dialoguepackage.cpp', 'Conversation::Conversation()', end='{}'),
        section(list_unit, 'Conversation::~Conversation()'),
        section(list_unit, 'void Conversation::ClearList()'),
        section(list_unit, 'struct FUN_0083dec0 :', 'FUN_0083dec0::~FUN_0083dec0()'),
        section('src/bsaudio/bsaudio.cpp', 'void* Conversation::FUN_00798450('),
        section(radio, 'FalloutRadio::RadioReceiver* __cdecl FalloutRadio::GetActiveReceiver('),
        section(radio, 'void FalloutRadio::RefreshRadioReceivers('),
        section(list_unit, 'void FalloutRadio_Shutdown()'),
        section(radio, 'void __cdecl FalloutRadio_RadioSynchPaused()'),
        section(radio, 'void FalloutRadio::RadioSynchUnPaused()'),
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
                            '/Zc:sizedDealloc-', '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 test image')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {optimize}: radio sync, shutdown, dialogue and menu topic lifetimes, inventory list identity and sound IDs passed')


if __name__ == '__main__':
    run()
