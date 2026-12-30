"""Check the FaceGen byte across distinct manager, animation and script objects."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_face_dimensions import MANAGER


def run():
    header = '#include "fnv_win32_eye_blink.h"\n'
    manager = source(MANAGER)
    animation = source('src/fallout_shared/facegen/bsfacegenanimationdata.cpp')
    script = source('src/fallout_shared/tesscriptfunctions.cpp')
    for part in (manager, animation, script):
        assert header in part
    assert manager.count('unsigned char FnvFace::eyeBlink;') == 1
    assert manager.count('FnvFace::eyeBlink = 1;') == 1
    assert script.count('::BSFaceGenManager_SetUseProceduralEyeBlinking(') == 2
    assert animation.count('BSFaceGenManager_GetUseProceduralEyeBlinking()') == 3
    check('eye_blink', header + r'''
#include <cassert>
unsigned char FnvFace::eyeBlink;
int main() {
    assert(BSFaceGenManager_GetUseProceduralEyeBlinking() == 0);
    FnvFace::eyeBlink = 1;
    assert(BSFaceGenManager_GetUseProceduralEyeBlinking() == 1);
    for (unsigned i = 0; i <= 255; ++i) {
        BSFaceGenManager_SetUseProceduralEyeBlinking(static_cast<unsigned char>(i));
        assert(FnvFace::eyeBlink == i);
        assert(BSFaceGenManager_GetUseProceduralEyeBlinking() == i);
    }
}
''', companions=[header + method(script, 'void BSFaceGenManager_SetUseProceduralEyeBlinking('),
                 header + method(animation, 'unsigned char __cdecl BSFaceGenManager_GetUseProceduralEyeBlinking(')])


if __name__ == '__main__':
    run()
