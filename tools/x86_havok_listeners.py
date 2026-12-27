"""Win32 Havok post-simulation ownership and vehicle allocator access."""
from x86_curve_owners import definition
from x86_doors import edit


FILTER = 'src/havok/common/base/reflection/hkclass.cpp'
TREE = 'src/havok/physics/dynamics/world/util/aabbtree/hkpaabbtreeworldmanager.cpp'
VIEWERS = {'src/havok/physics/utilities/visualdebugger/viewer/' + name + '.cpp'
           for name in ('collide/hkpcontactpointviewer', 'collide/hkpcontactpointviewer_rtmfull_variant',
                        'collide/hkpmidphaseviewer', 'dynamics/hkpphantomdisplayviewer',
                        'vehicle/hkpvehicleviewer')}
VEHICLE = 'src/havok/physics/vehicle/hkpvehicleinstance.cpp'
DTOR = 'hkpWorldPostSimulationListener::~hkpWorldPostSimulationListener() throw()'


def havok_listeners(text, path):
    if path == VEHICLE:
        return vehicle_router(text)
    if path == TREE:
        # 00D08330 owns the deleting destructor and the base table at 010CCF7C.
        return edit(text, 'inline ' + DTOR + ' {}', DTOR + ' {}')
    if path in VIEWERS:
        # The RTM contact viewer also put the viewer-specific DDCC60
        # cleanup here. It belongs to the complete viewer, not this base.
        prefix = '__forceinline ' if 'hkpcontactpointviewer' in path else 'inline '
        return edit(text, definition(text, prefix + DTOR), '')
    if path != FILTER:
        return text
    # D87BF0: RTTI at 010D3D18 identifies the constraint collision
    # filter. 010CB1E4 installed at +40h is the constraint listener.
    text = edit(text, definition(text, DTOR), '')
    filters = ('hkpCollidableCollidableFilter', 'hkpShapeCollectionFilter',
               'hkpRayShapeCollectionFilter', 'hkpRayCollidableFilter')
    for old, new in zip(('hkpActionListener', 'hkpEntityListener', 'hkpPhantomListener',
                         'hkpWorldPostSimulationListener'), filters):
        text = edit(text, f'include/{old}.h"', f'include/{new}.h"')
    bases = '''public hkpEntityListener,
                     public hkpConstraintListener,
                     public hkpActionListener,
                     public hkpPhantomListener'''
    text = edit(text, bases, ',\n                     '.join('public ' + name for name in filters))
    text = edit(text, 'public FUN_00def160, public hkpWorldPostSimulationListener',
                'public FUN_00def160, public hkpConstraintListener')
    return text + '''
static_assert(sizeof(FUN_00def160) == 0x40);
static_assert(sizeof(FUN_00d87bf0) == 0x44);
'''


def vehicle_router(text):
    from_alias = definition(text, 'hkMemoryAllocator& hkContainerHeapAllocator::get(const void*)')
    text = edit(text, from_alias, '')
    text = edit(text, 'void* hkMemoryRouter_getInstance() throw();', '', 2)
    text = edit(text, 'hkMemoryRouter* _D1A0E0GetMemoryRouter();', '')
    text = edit(text, 'hkMemoryRouter& __cdecl GetMemoryRouterE39() throw();', '')
    # C85750 returns this thread's router. Keep the stack cursor at
    # offset zero distinct from the heap pointer at +10h.
    text = edit(text, 'hkMemoryRouter_getInstance()', '(&hkMemoryRouter::getInstance())', 12)
    text = edit(text, '_D1A0E0GetMemoryRouter()', '(&hkMemoryRouter::getInstance())', 3)
    return edit(text, 'GetMemoryRouterE39()', 'hkMemoryRouter::getInstance()', 2)
