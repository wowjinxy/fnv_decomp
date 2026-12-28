"""Win32 viewer adjustment, destructor selection and size/flag handling."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_curve_owners import definition
from x86_viewer_deletion import CONTEXT, RADIUS, CENTRE, INERTIA, VEHICLE, STEP


# Observe calls at the teardown and allocator boundaries. The four
# adjustment and flag-handling bodies come from the generated sources.
HARNESS = r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include <new>
static void* expected;
static int selected, destroyed, freed;
static void cleanup(void* object, int id) {
    assert(object==expected && id==selected && !destroyed && !freed);
    ++destroyed;
    // Change the size to prove it is read after teardown, not before.
    const unsigned short bytes=0x8123;
    std::memcpy(static_cast<char*>(object)+4,&bytes,2);
}
struct hkMemoryRouter {
    static hkMemoryRouter& getInstance() { static hkMemoryRouter r; return r; }
    hkMemoryRouter& heap() { return *this; }
    void blockFree(void* p,int size) {
        assert(p==expected && size==0x8123 && destroyed==1 && !freed);
        ++freed;
    }
};
hkMemoryRouter& hkMemoryRouter_getInstance() { return hkMemoryRouter::getInstance(); }
hkMemoryRouter& routerHeap(hkMemoryRouter& r) { return r; }
struct FUN_00cd2690 { ~FUN_00cd2690() { cleanup(this,1); } };
struct FUN_00d690d0 { ~FUN_00d690d0() { cleanup(this,2); } };
namespace fnv_00d6a0a0 {
struct FUN_00d6a0a0 { ~FUN_00d6a0a0() { cleanup(this,3); } };
}
struct Viewer_d672 { void hkpRigidBodyInertiaViewer_dtor() { cleanup(this,4); } };
struct FUN_00d63cb0 { ~FUN_00d63cb0() { cleanup(this,5); } };
'''

CASES = (
    (CONTEXT, '00cd28a0', (88,92,96,100,8,104), 'fnv_00cd2900', 'FUN_00cd2900_owner',
     'void* FUN_00cd2900_owner::DestroyIfFlagged('),
    (RADIUS, '00d69190', (32,8,40,44), '', 'FUN_00d691d0_Class',
     'FUN_00d691d0_Class* FUN_00d691d0_Class::Destroy('),
    (CENTRE, '00d6a1b0', (8,40,44,32), 'fnv_00d6a1f0', 'Owner',
     'void* fnv_00d6a1f0::Owner::DestroyOwner('),
    (INERTIA, '00d678f0', (44,32,8,40), 'fnv_00d67930', 'FUN_00d67930',
     'void* FUN_00d67930::Destroy('),
    (VEHICLE, '00d63dd0', (32,8,40,44), 'fnv_00d63e10', 'FUN_00d63e10_cls',
     'FUN_00d63e10_cls* FUN_00d63e10_cls::Destroy('),
)


def run():
    assert 'Parent::Parent()' not in source(STEP)
    text = HARNESS
    main = 'int main() {\n'
    for i, (path, addr, offsets, ns, name, method) in enumerate(CASES, 1):
        unit = source(path)
        assert 'make_adj_owner' not in unit
        # The original units each have a private release helper. Keep
        # them distinct in the combined test translation unit, too.
        unit = unit.replace('ReleaseViewerStorage', 'Release_' + addr)
        text += definition(unit, 'static void Release_' + addr + '(void* storage)') + '\n'
        if ns:
            text += 'namespace ' + ns + ' {\n'
        types = unit.split('namespace ' + ns + ' {', 1)[1].split('}  // namespace', 1)[0] if ns else unit
        text += definition(types, 'struct ' + name + (' {' if path == INERTIA else '\n')) + ';\n'
        if path == INERTIA:
            text += definition(unit, 'FUN_00d67930::FUN_00d67930()') + '\n'
            text += definition(unit, 'FUN_00d67930::~FUN_00d67930()') + '\n'
        if path == CENTRE:
            text += '}\n'
        text += definition(unit, method) + '\n'
        if ns and path != CENTRE:
            text += '}\n'
        text += unit[unit.index('struct Secondary_' + addr):] + '\n'
        complete = ns + '::' + name if ns else name
        for index, offset in enumerate(offsets):
            entry_address = f'{int(addr,16) + 16 * index:08x}'
            main += f'''
    for (unsigned flags=0;flags<4;++flags) {{
        alignas(16) unsigned char bytes[160]={{}};
        expected=::new(bytes) {complete}();
        selected={i};
        destroyed=freed=0;
        auto* entry=reinterpret_cast<Secondary_{entry_address}*>(bytes+{offset});
        assert(entry->Destroy(flags)==expected);
        assert(destroyed==1 && freed==int(flags & 1));
    }}
'''
    text += main + '}\n'
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-viewer-') as tmp:
        cpp = Path(tmp) / 'viewer.cpp'
        cpp.write_text(text, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: viewer adjustments, flags and release passed')


if __name__ == '__main__':
    run()
