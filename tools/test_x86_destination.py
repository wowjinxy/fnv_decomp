"""Win32 request destination and hide behavior, isolated from navigation."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import source, method
from x86_destination import SHARED


def run():
    cl, env = find_msvc('x86')
    hide = source(SHARED + 'pathingrequesthide.cpp')
    flee = source(SHARED + 'pathingrequestflee.cpp')
    base = source(SHARED + 'pathingrequest.cpp')
    data_start = base.index('PathingActorData::PathingActorData()')
    data_end = base.index('\n{}', data_start) + 3
    methods = '\n'.join([
        method(source(SHARED + 'pathfind.cpp'), 'void PathingLocation::SetUnused()'),
        method(source(SHARED + 'pathinglocation.cpp'), 'PathingLocation& PathingLocation::operator=('),
        method(source('src/staging/blk_008c0000_od.cpp'),
               'void PathingRequest::PathingRequest_SetNoDestination()'),
        method(hide, 'PathingRequestHide::PathingRequestHide()'),
        method(hide, 'void PathingRequestHide::CopyTo('),
        base[data_start:data_end],
        method(base, 'PathingRequest::PathingRequest(PathingRequest*'),
        method(hide, 'PathingRequestHide::PathingRequestHide(PathingRequestHide*'),
        method(flee, 'PathingRequestFlee::PathingRequestFlee(PathingRequestFlee*'),
        method(flee, 'void PathingRequestFlee::CopyTo('),
        method(base, 'PATHING_REQUEST_TYPE PathingRequest::GetType()'),
        method(hide, 'PATHING_REQUEST_TYPE PathingRequestHide::GetType()'),
        method(flee, 'PATHING_REQUEST_TYPE PathingRequestFlee::GetType()'),
    ])
    with TemporaryDirectory(prefix='fnv-hide-') as tmp:
        cpp = Path(tmp) / 'hide.cpp'
        cpp.write_text(r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include "PATHING_REQUEST_TYPE.h"

struct PathingActorData {
    void* m_pActorBaseFormItem;
    void* m_pInventoryChangesValue;
    bool m_bCanIgnoreLocks;
    PathingActorData();
};

struct PathingLocation {
    unsigned table = 0;
    struct Point { float x, y, z; } Location{};
    unsigned pNavMesh{}, pNavMeshes{}, pCell{}, pWorldSpace{}, iCellKey{};
    unsigned short usTriangle{};
    unsigned char uiFlags = 0x81, pad = 0x55;
    void SetUnused();
    PathingLocation& operator=(const PathingLocation&);
};
struct PathingRequest {
    virtual void slot0() { assert(false); }
    virtual void slot1() { assert(false); }
    // Spy on the base copy; it depends on separate game services.
    virtual void CopyTo(PathingRequest* to) {
        assert(to && to != this);
        ++copies;
        if (copyDestination) to->Destination = Destination;
    }
    static inline bool copyDestination = false;
    virtual void slot3() { assert(false); }
    virtual PATHING_REQUEST_TYPE GetType();
    PathingRequest() = default;
    PathingRequest(PathingRequest*);
    unsigned copies = 0, owner = 0;
    PathingLocation Origin, Destination;
    union { PathingActorData PathingActorState{}; };
    unsigned char tail[0x2C]{};
    void* spAvoidNodeArray = nullptr;
    unsigned char suffix[0x18]{};
    void PathingRequest_SetNoDestination();
};
struct PathingRequestHide : PathingRequest {
    PathingLocation ThreatLocation;
    float fMinHideDistance;
    PathingRequestHide();
    PathingRequestHide(PathingRequestHide*);
    PATHING_REQUEST_TYPE GetType() override;
    void CopyTo(PathingRequest*) override;
};
struct PathingRequestFlee : PathingRequest {
    float fMinFleeDistance;
    PathingRequestFlee() = default;
    PathingRequestFlee(PathingRequestFlee*);
    PATHING_REQUEST_TYPE GetType() override;
    void CopyTo(PathingRequest*) override;
};
static_assert(offsetof(PathingRequest, Destination) == 0x34);
static_assert(offsetof(PathingRequestHide, ThreatLocation) == 0xB0);
static_assert(sizeof(PathingRequestHide) == 0xDC);
''' + methods + r'''
__declspec(noinline) void copy(PathingRequest* src, PathingRequest* dst) {
    src->CopyTo(dst);
}
__declspec(noinline) int type(PathingRequest* p) { return p->GetType(); }
int main() {
    PathingRequest standard;
    assert(type(&standard) == 0);
    for (unsigned i = 0; i < 256; ++i) {
        PathingRequest::copyDestination = false;
        PathingRequestHide src, dst;
        assert(src.Destination.uiFlags == 0x83 && src.Origin.uiFlags == 0x81);
        assert(src.ThreatLocation.uiFlags == 0x81 && src.fMinHideDistance == 128.0f);
        src.Destination.uiFlags = static_cast<unsigned char>(i);
        unsigned char bytes[sizeof(src)];
        std::memcpy(bytes, &src, sizeof(src));
        bytes[0x34 + 0x26] |= 2;
        src.PathingRequest_SetNoDestination();
        src.PathingRequest_SetNoDestination();
        assert(!std::memcmp(bytes, &src, sizeof(src)));
        src.ThreatLocation.Location = {1, 2, 3};
        src.ThreatLocation.iCellKey = i + 0x12340000;
        src.ThreatLocation.uiFlags = static_cast<unsigned char>(i);
        src.ThreatLocation.pad = 0xA5;
        src.fMinHideDistance = 2.5f + i;
        dst.Destination.uiFlags = 0x42;
        copy(&src, &dst);
        assert(src.copies == 1 && dst.copies == 0);
        assert(dst.Destination.uiFlags == 0x42);
        assert(dst.ThreatLocation.Location.z == 3);
        assert(dst.ThreatLocation.iCellKey == src.ThreatLocation.iCellKey);
        assert(dst.ThreatLocation.uiFlags == i && dst.ThreatLocation.pad == 0x55);
        assert(dst.fMinHideDistance == src.fMinHideDistance);
        PathingRequest::copyDestination = true;
        src.Destination.uiFlags = static_cast<unsigned char>(i);
        PathingRequestHide clone(&src);
        assert(type(&clone) == 4 && src.copies == 2);
        assert(clone.Destination.uiFlags == (i | 2));
        assert(src.Destination.uiFlags == i);
        assert(clone.ThreatLocation.iCellKey == src.ThreatLocation.iCellKey);
        assert(clone.fMinHideDistance == src.fMinHideDistance);
        assert(!clone.PathingActorState.m_pActorBaseFormItem);
        assert(!clone.PathingActorState.m_pInventoryChangesValue);
        assert(!clone.PathingActorState.m_bCanIgnoreLocks);
        PathingRequestFlee flee;
        flee.Destination.uiFlags = static_cast<unsigned char>(i);
        flee.fMinFleeDistance = i + 0.25f;
        PathingRequestFlee other(&flee);
        assert(type(&other) == 3 && flee.copies == 1);
        assert(other.Destination.uiFlags == i && other.fMinFleeDistance == i + 0.25f);
        flee.fMinFleeDistance += 2.0f;
        copy(&flee, &other);
        assert(flee.copies == 2 && other.fMinFleeDistance == flee.fMinFleeDistance);
    }
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(Path(__file__).resolve().parents[1] / 'include'),
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 request test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: request types, 256 flag values, flee and hide copies passed')


if __name__ == '__main__':
    run()
