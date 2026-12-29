"""Exercise the Win32 image-space writer with effect dispatch inactive."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check


def run():
    image = source('src/bsshader/imagespacemanager.cpp')
    scripts = source('src/fallout_shared/tesscriptfunctions.cpp')
    begin = image.index('float DAT_011ad87c = 1.0f')
    end = image.index('DAT_011f9190;', begin) + len('DAT_011f9190;')
    # Exercise the actual paired argument lists, without invoking unrelated
    # diagnostic calls or loading an image-space effect.
    logs = '\n'.join(line for line in method(scripts, 'bool Script_PrintHDRParamFunction()').splitlines()
                     if 'fSunlightDimmer:' in line or 'fTreeDimmer:' in line)
    check('image_dimmers', '\n'.join((
        '#include <cassert>\n#include <cstring>\n#include "imagespacemanager_globals.h"',
        image[begin:end],
        image[image.index('struct VTableObj\n'):image.index('// @fnv 0x00b8b440')],
        r'''
struct ImageSpaceManager {
    char hdr[8];
    PtrTable* table;
    float params[40];
    void ApplyCurrentParameterData(bool);
};
int seen;
void DebugLog(const char* label, double first, double second) {
    if (std::strstr(label, "fSunlightDimmer:")) {
        assert(first == 2 && second == 6);
        seen |= 1;
    } else {
        assert(first == 4 && second == 3);
        seen |= 2;
    }
}
''',
        method(image, 'void ImageSpaceManager::ApplyCurrentParameterData('),
        r'''
int main() {
    assert(DAT_011ad87c == 1 && DAT_011ad880 == 1);
    PtrTable empty{};
    ImageSpaceManager m{};
    m.table = &empty;
    m.params[(0x34-12)/4] = 6;
    m.params[(0x40-12)/4] = 2;
    m.params[(0x44-12)/4] = 3;
    m.params[(0x48-12)/4] = 4;
    m.params[(0x1c-12)/4] = 5;
    m.ApplyCurrentParameterData(false);
    assert(DAT_011ad87c == 6 && DAT_011ad880 == 1 && DAT_011f9184 == 5);
    m.params[(0x34-12)/4] = 7;
    m.ApplyCurrentParameterData(true);
    assert(DAT_011ad87c == 6 && DAT_011ad880 == 7);
''',
        logs,
        'assert(seen == 3); }',
    )), headers=('src/bsshader/imagespacemanager_globals.h',))


if __name__ == '__main__':
    run()
