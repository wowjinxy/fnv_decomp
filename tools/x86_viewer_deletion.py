"""Win32 secondary-base deletion entries for the physics context and viewers."""
from hashlib import sha256

from x86_curve_owners import definition
from x86_doors import edit


ROOT = 'src/havok/physics/utilities/visualdebugger/'
CONTEXT = ROOT + 'hkpphysicscontext.cpp'
RADIUS = ROOT + 'viewer/collide/hkpconvexradiusviewer.cpp'
CENTRE = ROOT + 'viewer/dynamics/hkprigidbodycentreofmassviewer.cpp'
INERTIA = ROOT + 'viewer/dynamics/hkprigidbodyinertiaviewer.cpp'
VEHICLE = ROOT + 'viewer/vehicle/hkpvehicleviewer.cpp'
STEP = VEHICLE[:-4] + '_ehsc_noehsc_variant_rtm_variant.cpp'

# The PC entries each subtract a fixed secondary-base offset then jump
# to the same scalar deleting destructor for the whole object. The old
# matching-only classes have no consumers outside these files. The
# addresses run consecutively in steps of 0x10, not in base-class order.
ENTRIES = {
    VEHICLE: (0xd63dd0, (0x20, 8, 0x28, 0x2c), 'fnv_00d63e10::FUN_00d63e10_cls', 'Destroy'),
    CONTEXT: (0xcd28a0, (0x58, 0x5c, 0x60, 0x64, 8, 0x68),
              'fnv_00cd2900::FUN_00cd2900_owner', 'DestroyIfFlagged'),
    RADIUS: (0xd69190, (0x20, 8, 0x28, 0x2c), 'FUN_00d691d0_Class', 'Destroy'),
    CENTRE: (0xd6a1b0, (8, 0x28, 0x2c, 0x20), 'fnv_00d6a1f0::Owner', 'DestroyOwner'),
    INERTIA: (0xd678f0, (0x2c, 0x20, 8, 0x28), 'fnv_00d67930::FUN_00d67930', 'Destroy'),
}

# Pin only the helper groups. Fail closed if any matching code changes.
GROUPS = {
    VEHICLE: ('// VC9 adjustor thunk', 'template <class T>\ninline int indexOf',
              '33d4baf9d0f0fab4f439b93eee2454bd8f1194eba90af106d327106756d0e3e8'),
    STEP: ('// VC9 adjustor thunk', '// Inline definitions stay',
           '3b428b38943a6c28fe6df50649af2259d8d3a935a4282bcfa07aaa44e758cacd'),
    CONTEXT: ('struct PrimaryBase\n', 'struct FUN_00cd1eb0_StandIn',
              '84836450070ea53ce8e71a2b545e97af5221c0bd820f13df93c51d56bbdb570c'),
    RADIUS: ('struct D69190Primary', 'namespace fnv_00d68c00 {',
             'dec78b45b4049083cd5d814ce3b21a211ab3ba56969f836e86835e27222f2e03'),
    CENTRE: ('struct PrimaryBase\n', '#include <math.h>',
             '57762c7df3df94889bda715d04b52c596be5ba28947e0f5dd8b4fb585acabe53'),
    INERTIA: ('struct D678F0Primary', 'namespace fnv_00d67930 {',
              'f779e9bd81b20c75d992143ad91d1071e85f3c50bb31c5ee34535daef2dd5888'),
}


def viewer_deletion(text, path):
    if path not in GROUPS:
        return text
    start, stop, digest = GROUPS[path]
    first = text.index(start)
    end = text.index(stop, first)
    if sha256(text[first:end].encode()).hexdigest() != digest:
        raise ValueError('Review changed secondary bases: ' + path)
    text = text[:first] + text[end:]
    if path == STEP:
        return text
    base, offsets, owner, method = ENTRIES[path]
    if path == INERTIA:
        tail = text[text.index('struct D67910Primary'):]
        if sha256(tail.encode()).hexdigest() != '51e6efbb7f73144d97ef9355e42eb1699ea5a63b8e472c705127950ffd21cf62':
            raise ValueError('Review D67910 adjustment')
        text = text[:-len(tail)]
    # Move the release after the actual destructor's class definition, so
    # the explicit nonvirtual call does not recurse through a deleting slot.
    if path == VEHICLE:
        text = edit(text, 'namespace fnv_00d63e10 {\nhkMemoryRouter* __cdecl hkMemoryRouter_getInstance() throw();',
                    'namespace fnv_00d63e10 {')
        text = edit(text, '    void FUN_00d63cb0();', '')
        text = edit(text, '    FUN_00d63cb0();',
                    '    reinterpret_cast<::FUN_00d63cb0*>(this)->FUN_00d63cb0::~FUN_00d63cb0();')
    elif path == CONTEXT:
        body = definition(text, 'void* FUN_00cd2900_owner::DestroyIfFlagged(')
        text = edit(text, body, '')
        text = edit(text, '    void FUN_00cd2690();', '')
        body = edit(body, '    FUN_00cd2690();',
                    '    reinterpret_cast<FUN_00cd2690*>(this)->FUN_00cd2690::~FUN_00cd2690();')
        text += '\nnamespace fnv_00cd2900 {\n' + body + '\n}\n'
    elif path == RADIUS:
        body = definition(text, 'FUN_00d691d0_Class* FUN_00d691d0_Class::Destroy(')
        text = edit(text, body, '')
        text = edit(text, 'struct Destructor\n{\n    void FUN_00d690d0();\n};', '')
        text += '\n' + edit(body, '((Destructor*)this)->FUN_00d690d0();',
                            'reinterpret_cast<FUN_00d690d0*>(this)->FUN_00d690d0::~FUN_00d690d0();') + '\n'
    elif path == CENTRE:
        # Reuse the same C85750 declaration as this unit's allocation path.
        text = edit(text, 'virtual void* AllocateMemoryBlock(int numBytes);',
                    'virtual void* AllocateMemoryBlock(int numBytes);\n    virtual void blockFree(void*, int);')
        start = text.index('namespace fnv_00d6a1f0 {')
        stop = text.index('}  // namespace fnv_00d6a1f0', start)
        text = text[:start] + '''namespace fnv_00d6a1f0 {
struct Owner
{
    unsigned int vptr;
    unsigned short unk04;
    unsigned short unk06;
    void* DestroyOwner(unsigned int flags);
};
''' + text[stop:]
        text += '''
static_assert(offsetof(D6A140MemoryRouter, m_pStreamAllocator) == 0x10);
void* fnv_00d6a1f0::Owner::DestroyOwner(unsigned int flags)
{
    using fnv_00d6a0a0::FUN_00d6a0a0;
    reinterpret_cast<FUN_00d6a0a0*>(this)->FUN_00d6a0a0::~FUN_00d6a0a0();
    if (flags & 1)
        ::hkMemoryRouter_getInstance().heap().blockFree(this, unk04);
    return this;
}
'''
    else:
        text = edit(text, '    FUN_00d67930();', '    FUN_00d67930();\n    void* Destroy(unsigned flags);')
        text += '''
namespace fnv_00d67930 {
FUN_00d67930::~FUN_00d67930() throw()
{
    reinterpret_cast<Viewer_d672*>(this)->hkpRigidBodyInertiaViewer_dtor();
}
void* FUN_00d67930::Destroy(unsigned flags)
{
    this->FUN_00d67930::~FUN_00d67930();
    if (flags & 1)
        FUN_00d67930::operator delete(this, sizeof(*this));
    return this;
}
}
'''
    # The compiler's own scalar deleting destructor must use the same
    # allocator as the explicit entry. Read the two storage bytes after
    # teardown without accessing a member of an object whose lifetime ended.
    if path != INERTIA:
        dtor = {VEHICLE: 'virtual ~FUN_00d63cb0() throw();',
                CONTEXT: 'virtual ~FUN_00cd2690() throw();',
                RADIUS: 'virtual ~FUN_00d690d0() throw();',
                CENTRE: 'virtual ~FUN_00d6a0a0();'}[path]
        text = edit(text, dtor, dtor + '''
    static void operator delete(void* storage) noexcept
    {
        ReleaseViewerStorage(storage);
    }''')
        call = {VEHICLE: '''hkMemoryRouter* pHolder = hkMemoryRouter_getInstance();
        hkMemoryAllocator* pAllocator = reinterpret_cast<hkMemoryAllocator*>(pHolder->m_heap);
        pAllocator->blockFree(this, m_uSize);''',
                CONTEXT: 'hkMemoryRouter::getInstance().heap().blockFree(this, unk04);',
                RADIUS: 'hkMemoryRouter& holder = hkMemoryRouter::getInstance();\n        holder.heap().blockFree(this, allocationSize);',
                CENTRE: '::hkMemoryRouter_getInstance().heap().blockFree(this, unk04);'}[path]
        text = edit(text, call, 'ReleaseViewerStorage(this);')
    else:
        text = edit(text, '''FUN_00d67930* b = static_cast<FUN_00d67930*>(p);
        routerHeap(hkMemoryRouter::getInstance()).blockFree(p, b->m_usMemSizeAndFlags);''',
                    'ReleaseViewerStorage(p);')
    heap = ('::hkMemoryRouter_getInstance().heap()' if path == CENTRE else
            'hkMemoryRouter::getInstance().heap()')
    text = 'static void ReleaseViewerStorage(void*) noexcept;\n' + text + f'''
static void ReleaseViewerStorage(void* storage) noexcept
{{
    const auto* bytes = static_cast<const unsigned char*>(storage);
    {heap}.blockFree(storage, bytes[4] | (bytes[5] << 8));
}}
'''
    size = {VEHICLE: 'm_uSize', CONTEXT: 'unk04', RADIUS: 'allocationSize', CENTRE: 'unk04',
            INERTIA: 'm_usMemSizeAndFlags'}[path]
    text += f'''
static_assert(offsetof({owner}, {size}) == 4);
'''
    for index, offset in enumerate(offsets):
        address = f'{base + 16 * index:08x}'
        text += f'''
struct Secondary_{address}
{{
    void* Destroy(unsigned flags);
}};
// @fnv 0x{address}
void* Secondary_{address}::Destroy(unsigned flags)
{{
    auto* complete = reinterpret_cast<unsigned char*>(this) - 0x{offset:x};
    return reinterpret_cast<{owner}*>(complete)->{method}(flags);
}}
'''
    return text
