"""Share the storage mesh destructor's real three-array layout in Win32."""
from x86_doors import block, edit

MESH = 'src/havok/physics/collide/shape/deprecated/storagemesh/hkpstoragemeshshape.cpp'

# D4B400 releases children in forward order. After that the compiler destroys
# the pointer array and invokes D4BD60 for welding data, triangles and base.
LAYOUT = '''
static_assert(sizeof(fnv_00d4bd60::hkD4BD::TriangleD4BD) == 0x38);
static_assert(offsetof(fnv_00d4bd60::FUN_00d4bd60, m_kTriangles) == 0x34);
static_assert(offsetof(fnv_00d4bd60::FUN_00d4bd60, m_kMaterialIndices) == 0x40);
static_assert(sizeof(fnv_00d4bd60::FUN_00d4bd60) == 0x60);
static_assert(offsetof(hkpShapeCollection, m_memSizeAndFlags) == 4);

class FUN_00d4b400 : public fnv_00d4bd60::FUN_00d4bd60
{
  public:
    hkArray<hkReferencedObject*> m_children;
    virtual ~FUN_00d4b400() throw();
};
static_assert(offsetof(FUN_00d4b400, m_children) == 0x60);

'''

ENTRIES = '''
namespace fnv_00d4be00 {
class FUN_00d4be00_cls : public FUN_00d4b400
{
  public:
    FUN_00d4be00_cls* FUN_00d4be00(int flags);
};

// @fnv 0x00d4be00
FUN_00d4be00_cls* FUN_00d4be00_cls::FUN_00d4be00(int flags)
{
    unsigned int size = m_memSizeAndFlags;
    this->FUN_00d4b400::~FUN_00d4b400();
    if (flags & 1)
        hkMemoryRouter::getInstance().heap().blockFree(this, size);
    return this;
}

struct StorageMeshContainerEntry {
    FUN_00d4be00_cls* Destroy(int flags);
};
static_assert(sizeof(hkpShape) == 0x10);
// @fnv 0x00d4bdf0
FUN_00d4be00_cls* StorageMeshContainerEntry::Destroy(int flags)
{
    auto* owner = reinterpret_cast<unsigned char*>(this) - sizeof(hkpShape);
    return reinterpret_cast<FUN_00d4be00_cls*>(owner)->FUN_00d4be00(flags);
}
}  // namespace fnv_00d4be00

'''


def mesh_secondary(text, path):
    if path != MESH:
        return text
    start = text.index('namespace fnv_00d4bd60 {')
    end = text.index('namespace fnv_00dcebd0 {', start)
    base = text[start:end]
    if base.count('// @fnv ') != 1 or '// @fnv 0x00d4bd60' not in base:
        raise ValueError('Review mesh release')
    # Keep the original abstract shape interfaces. The destructor does
    # not construct a second concrete collection inside the mesh.
    base = block(base, '// Concrete collection interface for the mesh owner;',
                 'class FUN_00d4bd60\n', '')
    base = edit(base, 'class FUN_00d4bd60\n', 'class FUN_00d4bd60 : public hkpShapeCollection\n')
    base = edit(base, '    MeshShapeCollectionD4BD m_kCollection;\n', '')
    base = edit(base, '    hkArray<unsigned short> m_kMaterialIndices;',
                '    hkArray<unsigned short> m_kMaterialIndices;\n    unsigned char tail4c[0x14];')
    text = edit(text, text[start:end], '')
    text = block(text, 'namespace fnv_00d4be00 {', '// Destructor that calls FUN_00c905b0', base + LAYOUT)
    return block(text, '// sub ecx,0x10; jmp target  ==  MSVC adjustor thunk for a virtual inherited',
                 'struct SubpartFlags480', ENTRIES)
