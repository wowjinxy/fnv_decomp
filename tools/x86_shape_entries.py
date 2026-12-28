"""Win32 Havok shape secondary entries, backed by concrete cleanup bodies."""
from x86_doors import block, edit
from x86_curve_owners import definition

SHAPE = 'src/havok/physics/collide/shape/'
COLLECTION = SHAPE + 'compound/collection/'
BASIC = COLLECTION + 'hkpshapecollection.cpp'
LIST = COLLECTION + 'list/hkplistshape.cpp'
MESH = COLLECTION + 'extendedmeshshape/hkpextendedmeshshape.cpp'
STORAGE = COLLECTION + 'storageextendedmesh/hkpstorageextendedmeshshape.cpp'
CONVEX = SHAPE + 'deprecated/convexlist/hkpconvexlistshape.cpp'
PIECE = SHAPE + 'deprecated/convexpiecemesh/hkpconvexpiecemeshshape.cpp'
STAGE = 'src/staging/blk_00d40000_o2.cpp'

# The compiler already emits secondary deleting destructors for four
# concrete shapes. Only the base collection and mesh use explicit views.
OFFSETS = {
    BASIC: ('00cf57d0', 16),
    LIST: ('00cf5820', 16),
    STORAGE: ('00d4ad50', 16),
    CONVEX: ('00d5e840', 20),
    PIECE: ('00e01040', 16),
    STAGE: ('00d57110', 16),
}


def replace_entry(text, path):
    address, offset = OFFSETS[path]
    start = text.index(f'// sub ecx,0x{offset:x}; jmp ')
    last = 'Derived::Derived()\n{}'
    end = text.index(last, start) + len(last)
    region = text[start:end]
    if (region.count('// @fnv ') != 1 or '// @fnv 0x' + address not in region
            or 'struct Derived : PrimaryBase, SecondaryBase' not in region):
        raise ValueError('Review shape secondary: ' + path)
    return edit(text, region, '')


def shape_entries(text, path):
    if path in OFFSETS:
        text = replace_entry(text, path)
    elif path != MESH:
        return text
    if path == BASIC:
        text = block(text, 'struct Allocator\n', 'extern char DAT_010c6fb0;',
                     '#include "hkMemoryRouter.h"\n')
        text = edit(text, '    MemorySystem* __thiscall hkMemoryRouter_getInstance();', '')
        text = edit(text, '''        MemorySystem* memory = hkMemoryRouter_getInstance();
        memory->allocator->Free(this, memSizeAndFlags);''',
                    '        hkMemoryRouter::getInstance().heap().blockFree(this, memSizeAndFlags);')
        return text + '''
static_assert(offsetof(Holder, memSizeAndFlags) == 4);
static_assert(offsetof(Holder, shapeVtable) == 0x10);
struct CollectionEntry { void* Destroy(unsigned); };
// @fnv 0x00cf57d0
void* CollectionEntry::Destroy(unsigned flags)
{
    auto* full = reinterpret_cast<unsigned char*>(this) - offsetof(Holder, shapeVtable);
    return reinterpret_cast<Holder*>(full)->Destroy(static_cast<unsigned char>(flags));
}
'''
    if path == LIST:
        # CF5890 calls CF5750 then frees the complete object iff bit 0.
        sig = 'FnvCpu_FUN_00cf5890_CpuObject* FnvCpu_FUN_00cf5890_CpuObject::Destroy('
        body = definition(text, sig)
        text = edit(text, body, '')
        text = edit(text, '    void FUN_00cf5750();', '')
        body = edit(body, '    FUN_00cf5750();',
                    '    reinterpret_cast<fnv_00cf5750::FUN_00cf5750*>(this)->FUN_00cf5750::~FUN_00cf5750();')
        body = edit(body, '''        hkMemoryRouter* pAllocatorHolder = hkMemoryRouter_getInstance();
        pAllocatorHolder->heap().blockFree(this, size);''',
                    '        hkMemoryRouter::getInstance().heap().blockFree(this, size);')
        return text + '''
static_assert(offsetof(fnv_00cf5750::FUN_00cf5750, m_kChildInfoList) == 0x18);
static_assert(offsetof(FnvCpu_FUN_00cf5890_CpuObject, size) == 4);
''' + body + '\n'
    if path == STORAGE:
        text = block(text, 'struct FUN_00d56800\n', 'struct FUN_00d56e00 :',
                     '''#include "fnv_win32_mesh_part.h"
struct FUN_00d56800 : fnv_00d56e00::Elem40
{
    ~FUN_00d56800() throw() { ProcessEntries_00d56800(); }
};
static_assert(sizeof(FUN_00d56800) == 0x40);

''')
        text = edit(text, '    void FUN_00d49cb0();', '')
        text = edit(text, '    FUN_00d49cb0();',
                    '    reinterpret_cast<FUN_00d49cb0*>(this)->FUN_00d49cb0::~FUN_00d49cb0();')
        return text + '''
static_assert(offsetof(FUN_00d4aec0_Class, m_usMemSizeAndFlags) == 4);
static_assert(offsetof(FUN_00d49cb0, m_kTrianglesSubparts) == 0xc0);
static_assert(offsetof(FUN_00d49cb0, m_kMeshSubparts) == 0xf0);
static_assert(offsetof(FUN_00d49cb0, m_kShapeSubparts) == 0xfc);
'''
    if path == CONVEX:
        return text + '''
static_assert(offsetof(hkpConvexListShape, m_childShapes) == 0x44);
static_assert(sizeof(hkpConvexShape) == 0x14);
'''
    if path == PIECE:
        text = block(text, 'struct HkpStandIn;', 'struct HkpStandIn\n', '#include "hkMemoryRouter.h"\n')
        text = edit(text, '    void ForwardCall_00e490d0();\n    HkpStandIn*', '    HkpStandIn*')
        text = edit(text, 'HkpRouter* _D1A0E0GetMemoryRouter();', '')
        sig = 'HkpStandIn* HkpStandIn::FUN_00e01010('
        body = definition(text, sig)
        text = edit(text, body, '')
        body = edit(body, 'this->ForwardCall_00e490d0();',
                    'reinterpret_cast<D*>(this)->ForwardCall_00e490d0();')
        body = block(body, '        HkpRouter* router =', '\n    }',
                     '        hkMemoryRouter::getInstance().heap().blockFree(this, value);')
        text = edit(text, 'struct D : P, S\n{', '''struct D : P, S
{
    static void operator delete(void* p) {
        hkMemoryRouter::getInstance().heap().blockFree(
            p, static_cast<HkpStandIn*>(p)->value);
    }''')
        return text + '''
static_assert(offsetof(HkpStandIn, value) == 4);
static_assert(sizeof(P) == 0x10 && offsetof(D, m18) == 0x18 && offsetof(D, m1c) == 0x1c);
''' + body + '\n'
    if path == MESH:
        text = block(text, 'struct Container\n', '// @fnv 0x00d56800',
                     '#include "fnv_win32_mesh_part.h"\n')
        text = edit(text, 'void Container::ProcessEntries_00d56800()',
                    'void fnv_00d56e00::Elem40::ProcessEntries_00d56800()')
        text = block(text, 'struct Elem40\n', 'struct Elem60\n', '')
        text = edit(text, '    void ReleaseMeshArrays();', '''    void ReleaseMeshArrays();
    Obj* DestroyMesh(unsigned);''')
        text = edit(text, '    void* m_vtbl;\n    int unk04, unk08, unk0c;\n    void* m_vtbl10;',
                    '''    void* m_vtbl;
    unsigned short allocationSize, referenceCount;
    int unk08, unk0c;
    void* m_vtbl10;''')
        end = '}  // namespace fnv_00d56e00'
        return edit(text, end, '''
static_assert(offsetof(Obj, allocationSize) == 4);
static_assert(offsetof(Obj, m_vtbl10) == 0x10);
static_assert(offsetof(Obj, mb4) == 0xb4 && offsetof(Obj, mc0) == 0xc0 && offsetof(Obj, mcc) == 0xcc);
// @fnv 0x00d57120
Obj* Obj::DestroyMesh(unsigned flags)
{
    ReleaseMeshArrays();
    if (flags & 1)
        hkMemoryRouter::getInstance().heap().blockFree(this, allocationSize);
    return this;
}

struct MeshEntry { void* Destroy(unsigned); };
// @fnv 0x00d57110
void* MeshEntry::Destroy(unsigned flags)
{
    auto* full = reinterpret_cast<unsigned char*>(this) - offsetof(Obj, m_vtbl10);
    return reinterpret_cast<Obj*>(full)->DestroyMesh(flags);
}
''' + end)
    if path == STAGE:
        # D4B380 is a cdecl tail call to D56800. Keep the original entry's
        # pointer signature (also declared in the RTM translation unit).
        text = block(text, 'struct TailTarget\n', '// @fnv 0x00d4b380',
                     '#include "fnv_win32_mesh_part.h"\nstruct TailTarget;\n')
        text = edit(text, '    pTarget->Run();',
                    '    reinterpret_cast<fnv_00d56e00::Elem40*>(pTarget)->ProcessEntries_00d56800();')
        text = block(text, 'namespace fnv_00d57120 {', '}  // namespace fnv_00d57120', '')
        return edit(text, '}  // namespace fnv_00d57120', '')
    return text
