"""Build the Win32 response test with the game's list and string bodies."""

from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from x64_sources import port_source
from x64_radio import port_radio
from x86_radio_dialogue import PRECACHE
from x86_radio_stations import RADIO


def main():
    cl, env = find_msvc('x86')
    lists = (ROOT / 'src/bscore/bssimplelist.inl').read_text(encoding='latin1')
    strings = (ROOT / 'src/bscore/bsstring.cpp').read_text(encoding='latin1')
    tile = (ROOT / 'src/bsmenu/tile3d.cpp').read_text(encoding='latin1')
    loader = (ROOT / 'src/fallout/misc/saveload/bgsloadgamebuffer.cpp').read_text(encoding='latin1')
    path = 'src/fallout/dialogue/dialogueitem.cpp'
    item = port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')
    conversation = (ROOT / 'src/fallout/dialogue/conversation.cpp').read_text(encoding='latin1')
    flags = (ROOT / 'tools/x64/fnv_native_topic_flags.inl').read_text(encoding='latin1')
    parts = [
        lists[lists.index('// @fnv 0x0096a2d0'):lists.index('template class BSSimpleList<InventoryStackRecord*>')],
        strings[strings.index('unsigned int __cdecl BSMAX'):strings.index('struct FUN_00403a00_class')],
        tile[tile.index('template <class T> inline const T* BSStringT<T>::String()'):
             tile.index('template <class T> inline BSStringT<T>& BSStringT<T>::operator=')],
        tile[tile.index('template <class T> inline unsigned int BSStringT<T>::Length()'):
             tile.index('// Comparison operators')],
        loader[loader.index('// @fnv 0x00864980'):loader.index('class BGSSaveFormBuffer;')],
        loader[loader.index('void BGSLoadGameBuffer::ReadTypedData(NiQuaternion*'):loader.index('struct FUN_00857bd0')],
        loader[loader.index('// @fnv 0x008646b0'):loader.index('void ReadFileIntoBuffer')],
        loader[loader.index('// @fnv 0x008649a0'):loader.index('namespace fnv_0043aaa0')],
        item[item.index('// @fnv 0x0083c820'):item.index('// @fnv 0x005e3fa0')],
        item[item.index('// @fnv 0x0083c7e0'):item.index('void __cdecl Deallocate')],
        conversation[conversation.index('// @fnv 0x0083c7b0'):conversation.index('// Methods missing')],
    ]
    with TemporaryDirectory(ignore_cleanup_errors=True) as scratch:
        temp = Path(scratch)
        # The native legacy stream uses the Win32 form-header accessors.
        save_header = 'include/TESSaveLoadGame.h'
        (temp / 'TESSaveLoadGame.h').write_text(
            port_source((ROOT / save_header).read_text(encoding='latin1'), save_header, 'x86'),
            encoding='latin1')
        header = 'include/DialogueItem.h'
        (temp / 'DialogueItem.h').write_text(
            port_radio((ROOT / header).read_text(encoding='latin1'), header), encoding='latin1')
        (temp / 'dialogue_test_inputs.inl').write_text('\n'.join(parts), encoding='latin1')
        (temp / 'dialogue_precache.inl').write_text(PRECACHE, encoding='latin1')
        radio = port_source((ROOT / RADIO).read_text(encoding='latin1'), RADIO, 'x86')
        start = radio.index('        DialogueItem* track = DAT_011dd42c->station.conversation->GetCurrentItem();')
        end = radio.index('        unsigned int age =', start)
        wav = next(line for line in radio.splitlines() if 'static constexpr char DAT_0107ce2c[]' in line)
        (temp / 'dialogue_pipboy.inl').write_text(wav + '\n' + radio[start:end], encoding='latin1')
        (temp / 'dialogue_test_flags.inl').write_text(flags[flags.index('// 00619DF0'):], encoding='latin1')
        for opt in ('/Od', '/O2'):
            image = temp / ('dialogue-' + opt[1:] + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/Zc:sizedDealloc-', opt,
                            '/I' + scratch, '/I' + str(ROOT / 'include'),
                            str(ROOT / 'tools/x64/dialogue_response_smoke.cpp'), '/Fe:' + str(image)],
                           cwd=temp, env=env, check=True)
            subprocess.run([image], cwd=temp, env=env, check=True, timeout=15)
            print('Win32', opt, 'dialogue response checks passed')


if __name__ == '__main__':
    main()
