"""Exercise native radio/list cleanup without a playback engine or dialogue loader."""

from pathlib import Path
from tempfile import TemporaryDirectory
import subprocess

from build_x64 import ROOT, find_msvc
from test_x86_actor_stop import method
from test_vector_checks import release_image
from x64_sources import port_source


def main():
    cl, env = find_msvc('x86')
    unit = 'src/fallout/audio/falloutradio.cpp'
    radio = port_source((ROOT / unit).read_text(encoding='latin1'), unit, 'x86')
    start = radio.index('void FalloutRadio::RefreshRadioReceivers(bool')
    end = radio.index('// @fnv 0x00832ad0', start)
    constructor = method(radio, 'FalloutRadio::RadioStationState::RadioStationState()')
    lists = (ROOT / 'src/bscore/bssimplelist.inl').read_text(encoding='latin1')
    bodies = lists[lists.index('// @fnv 0x0096a2d0'):lists.index('template class BSSimpleList<InventoryStackRecord*>')]
    with TemporaryDirectory(prefix='fnv-radio-shutdown-') as scratch:
        temp = Path(scratch)
        header = 'include/FalloutRadio.h'
        (temp / 'FalloutRadio.h').write_text(
            port_source((ROOT / header).read_text(encoding='latin1'), header, 'x86'), encoding='latin1')
        (temp / 'radio_test_inputs.inl').write_text(
            '\n'.join([bodies, constructor, radio[start:end]]), encoding='latin1')
        for opt in ('/Od', '/O2'):
            image = temp / ('radio-' + opt[1:] + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/Zc:sizedDealloc-', opt,
                            '/I' + str(temp), '/I' + str(ROOT / 'include'),
                            str(ROOT / 'tools/x64/radio_shutdown_smoke.cpp'), '/Fe:' + str(image)],
                           cwd=temp, env=env, check=True)
            try:
                subprocess.run([image], cwd=temp, env=env, check=True, timeout=10)
            finally:
                release_image(image)
            print('Win32', opt, 'radio ownership and list cleanup passed')


if __name__ == '__main__':
    main()
