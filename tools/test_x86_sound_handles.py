"""Run the four production audio globals and the byte setter in isolation."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    names = ['DAT_011dd0a0', 'DAT_011dd0d8', 'DAT_011dd5bc', 'DAT_011dd638']
    owner = source('src/generated/global_object_initializers.cpp')
    header = source('include/original_global_object_initializers.h')
    radio = source('src/fallout/audio/falloutradio.cpp')
    declarations = [f'BSSoundHandle {n};' for n in names]
    rows = [s for s in owner.splitlines() if s in declarations]
    assert rows == declarations
    assert all(header.count('extern ' + s) == 1 for s in declarations)
    assert 'extern BSSoundHandle DAT_011dd638, DAT_011dd5bc;' not in radio
    ctor = method(source('src/fallout_shared/extradatalist.cpp'), 'BSSoundHandle::BSSoundHandle()')
    dtor = 'inline BSSoundHandle::~BSSoundHandle()\n{}'
    assert dtor in source('src/bsaudio/bsaudio.cpp')
    setter = method(source('src/bsaudio/bssoundhandle.cpp'), 'void BSSoundHandle::SetAssumeSuccess(')
    check('sound_handles', '\n'.join((
        '#include <cassert>\n#include <cstring>\n#include "BSSoundHandle.h"',
        ctor, dtor, setter, *rows,
        r'''
static BSSoundHandle* const slots[] = {
    &DAT_011dd0a0, &DAT_011dd0d8, &DAT_011dd5bc, &DAT_011dd638
};

int main()
{
    static_assert(sizeof(BSSoundHandle) == 12);
    for (unsigned i = 0; i != 4; ++i) {
        auto& h = *slots[i];
        assert(h.iSoundID == ~0u && !h.bAssumeSuccess && h.eState == BSSoundHandle::ASSUMED_STATE_INITIALIZED);
        h.iSoundID = 0x81000000u + i;
        h.eState = BSSoundHandle::ASSUMED_STATE_PLAYING;
        auto* bytes = reinterpret_cast<unsigned char*>(&h);
        memset(bytes + 5, 0xa5, 3);
        unsigned char original[sizeof(h)];
        memcpy(original, bytes, sizeof(h));
        h.SetAssumeSuccess(true);
        assert(h.bAssumeSuccess);
        original[4] = 1;
        assert(!memcmp(original, bytes, sizeof(h)));
        for (unsigned j = 0; j != 4; ++j)
            assert(slots[j]->bAssumeSuccess == (j == i));
        h.SetAssumeSuccess(false);
        original[4] = 0;
        assert(!memcmp(original, bytes, sizeof(h)));
    }
    for (unsigned i = 0; i != 4; ++i)
        assert(slots[i]->iSoundID == 0x81000000u + i);
}
''')), headers=('include/BSSoundHandle.h',))


if __name__ == '__main__':
    run()
