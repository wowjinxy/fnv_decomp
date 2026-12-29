"""Win32 splatter cameras: production frustum, aspect, initial and independent state."""
from test_aabb_index import function
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_splatter import CUSTOM, NORMAL


def run():
    custom, normal = source(CUSTOM), source(NORMAL)
    code = r'''
#include <cassert>
#include <cstring>
#include "fnv_win32_splatter_view.h"
class NiFixedString;
struct Renderer {
    unsigned width, height, calls;
    unsigned GetRenderTargetWidth() { assert(calls++ == 0); return width; }
    unsigned GetRenderTargetHeight() { assert(calls++ == 1); return height; }
};
'''
    code += function(source('src/gamebryo2.2/corelibs/nimain/niavobject.cpp'), 'void NiFrustum::Init(bool')
    for unit, prefix in ((custom, 'g_fDebrisRange'), (normal, 'xScale')):
        assert 'FnvSplatter::Aspect(' in unit and 'FnvSplatter::InitFrustum(' in unit
        assert 'FnvSplatter::CameraDepth' in unit and 'FnvBasis::UnitY()' in unit
        code += '\n'.join(line for line in unit.splitlines() if line.startswith((
            'unsigned int DAT_011c78', 'unsigned int DAT_011c77', 'unsigned char DAT_011c77',
            'float DAT_011c77', 'NiFixedString* DAT_011c7', 'float ' + prefix))) + '\n'
    code += r'''
int main() {
    unsigned bits;
    memcpy(&bits, &FnvSplatter::CameraDepth, sizeof(bits));
    assert(bits == 0x3f800054);
    assert(!DAT_011c77dc && !DAT_011c77e9 && !DAT_011c77ec && !DAT_011c77e4);
    assert(!DAT_011c7828 && !DAT_011c7830);
    assert(g_fDebrisRangeX == .5f && g_fDebrisRangeY == .5f);
    assert(xScaleX == .5f && xScaleY == .5f);
    Renderer wide{1920,1080}, narrow{768,1024};
    struct Guard { unsigned before; NiFrustum f; unsigned after; };
    Guard frame;
    memset(&frame, 0xa5, sizeof(frame));
    NiFrustum& f = frame.f;
    FnvSplatter::InitFrustum(f, FnvSplatter::Aspect(&wide));
    assert(wide.calls == 2 && f.left == -8.f/9 && f.right == 8.f/9);
    assert(f.top == .5f && f.bottom == -.5f && !f.ortho);
    assert(f.nearPlane == 1.f && f.farPlane == 10000.f);
    assert(f.pad1 == 0xa5 && f.pad2 == 0xa5a5);
    g_fDebrisRangeX = f.right;
    DAT_011c77dc = 7;
    FnvSplatter::InitFrustum(f, FnvSplatter::Aspect(&narrow));
    xScaleX = f.right;
    assert(narrow.calls == 2 && f.left == -.375f && xScaleX == .375f);
    assert(g_fDebrisRangeX == 8.f/9 && DAT_011c77dc == 7 && !DAT_011c7828);
    assert(frame.before == 0xa5a5a5a5 && frame.after == 0xa5a5a5a5);
    Renderer large{16777217u, 16777218u};
    assert(FnvSplatter::Aspect(&large) == static_cast<float>(16777217.0/16777218.0));
}
'''
    check('splatter_view', code)


if __name__ == '__main__':
    run()
