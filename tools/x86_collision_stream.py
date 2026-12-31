"""Win32 collision stream records and the native NiSphereBV method table."""
from x86_collision_tables import COLLISION, OWNER, READER
from x86_doors import block, edit

SPHERE = COLLISION + 'nispherebv.cpp'
HALF = COLLISION + 'nihalfspacebv.cpp'
DATA = COLLISION + 'nicollisiondata.cpp'


# Each of these five PC units uses a different compiler recipe. Keep
# method ownership in its original object; DBBC10 is shared with a shader.
UNION_UNITS = {
    'niunionbv.cpp': ('e9efb0 e9ecc0 e9e860', '''
// E9EFB0 / E9ECC0
NiBoundingVolume* NiUnionBV::Clone()
{
    void* mem = FnvMemory::Allocate(sizeof(NiUnionBV));
    return mem ? ::new (mem) NiUnionBV(*this) : nullptr;
}

int NiUnionBV::F3() const { return 4; }
unsigned NiUnionBV::WhichObjectIntersect() const { return m_uiWhichObjectIntersect; }

// E9E860 deletes all children before zeroing any of the entries.
void NiUnionBV::NiUnionBV_RemoveAllBoundingVolumes()
{
    auto& a = m_kBoundingVolume;
    for (unsigned i = 0; i < a.m_usSize; ++i)
        delete a.m_pBase[i];
    for (unsigned i = 0; i < a.m_usSize; ++i)
        a.m_pBase[i] = nullptr;
    a.m_usSize = a.m_usESize = 0;
}
'''),
    'niunionbv_o2_noo1_nooy_noehsc_variant.cpp': ('e9ee20', '''
// E9EE20 then releases the pointer array via AA10F0, not AA4060.
template<> NiTArray<NiBoundingVolume*, NiTMallocInterface<NiBoundingVolume*>>::~NiTArray()
{
    _NiFree_00aa10f0(m_pBase);
}

NiUnionBV::~NiUnionBV()
{
    NiUnionBV_RemoveAllBoundingVolumes();
}
'''),
    'niunionbv_o2_noo1_nooy_variant.cpp': (
        'a64330 e9efe0 e9f020 e9e8c0 e9e930 e9ed50 e9f0b0 e9edd0',
        '#include "fnv_win32_union_volume.inl"\n'),
    'niunionbv_o2_noo1_variant.cpp': ('e9ee60', '''
// E9EE60: deep-copy non-null children by index. Unlike E9EDD0 this
// constructor does not write the last-intersection field at +14.
NiUnionBV::NiUnionBV(const NiUnionBV& src) : m_kBoundingVolume(0, 1)
{
    const auto& a = src.m_kBoundingVolume;
    m_kBoundingVolume.SetSize(a.m_usSize);
    for (unsigned i = 0; i < a.m_usSize; ++i)
        if (a.m_pBase[i])
            m_kBoundingVolume.SetAt(i, a.m_pBase[i]->Clone());
}
'''),
    'niunionbv_o2_ob1_noo1_variant.cpp': ('e9ecd0 e9eef0', '''
// E9ECD0 creates, then copies each child. This is not the clone path.
void NiUnionBV::Copy(const NiBoundingVolume& other)
{
    if (other.F3() != 4)
        return;
    NiUnionBV_RemoveAllBoundingVolumes();
    const auto& a = static_cast<const NiUnionBV&>(other).m_kBoundingVolume;
    m_kBoundingVolume.SetSize(a.m_usSize);
    for (unsigned i = 0; i < a.m_usSize; ++i) {
        auto* child = a.m_pBase[i]->v6();
        child->Copy(*a.m_pBase[i]);
        m_kBoundingVolume.SetAt(i, child);
    }
}

// E9EEF0 builds a world-volume tree containing default shapes.
NiBoundingVolume* NiUnionBV::v6()
{
    void* mem = FnvMemory::Allocate(sizeof(NiUnionBV));
    auto* out = mem ? ::new (mem) NiUnionBV : nullptr;
    out->m_kBoundingVolume.SetSize(m_kBoundingVolume.m_usSize);
    for (unsigned i = 0; i < m_kBoundingVolume.m_usSize; ++i)
        out->m_kBoundingVolume.SetAt(i, m_kBoundingVolume.m_pBase[i]->v6());
    return out;
}
'''),
}


def union_volume(text, filename):
    addresses, body = UNION_UNITS[filename]
    prefix = ''
    if filename == 'niunionbv.cpp':
        prefix = text[:text.index('extern MemoryManager g_memoryManager;')]
        text = text[len(prefix):]
    if [line.split()[-1] for line in text.splitlines() if line.startswith('// @fnv ')] != [
            '0x00' + a for a in addresses.split()]:
        raise ValueError('Unexpected NiUnionBV ownership: ' + filename)
    return prefix + '#include "NiUnionBV.h"\n#include "fnv_native_allocator.h"\n#include <new>\n' + body


def collision_stream(text, path):
    if path == 'include/NiBoundingVolume.h':
        text = edit(text, '    NiBoundingVolume();', '''    NiBoundingVolume() = default;
    static void operator delete(void*) noexcept;
    static NiBoundingVolume* CreateFromStream(NiStream&);''')
        # 010F16F4 has seven trailing pure virtuals, not seven missing functions.
        text = edit(text, 'virtual void v10();', 'virtual unsigned WhichObjectIntersect() const;')
        i = text.index('    virtual void v5(')
        assert text[i:].count(';') == 8
        return text[:i] + text[i:].replace(';', ' = 0;', 7)

    if path == 'include/NiSphereBV.h':
        return edit(text, '    void CopySphereFrom(const NiBoundingVolume&);', '''    int F3() const override;
    void v5(NiBoundingVolume*, void*) override;
    NiBoundingVolume* v6() override;
    NiBoundingVolume* Clone() override;
    void Copy(const NiBoundingVolume&) override;
    int IsEqual(const NiBoundingVolume&) const override;
    bool IsDifferent(NiBoundingVolume*) override;
    void AddViewerStrings(char*, NiTPrimitiveArray<char*>*) override;''')

    if path == 'include/NiHalfSpaceBV.h':
        text = block(text, '    union\n', '    NiPoint3 m_kCenter;', '    NiPlane m_kHalfSpacePlane;\n')
        text = block(text, '    void SetFromPlane(const NiPlane& source);', '\n};', '''
    void TransformPlane(const NiHalfSpaceBV&, const AffineMatrix&);
    NiHalfSpaceBV(const NiHalfSpaceBV&);''')
        text = edit(text, '    virtual void v10();\n', '')
        return edit(text, 'virtual void v28();', 'bool IsDifferent(NiBoundingVolume*) override;')

    if path == 'include/NiUnionBV.h':
        text = edit(text, '#include "NiTexturingProperty.h"', '#include "NiTPrimitiveArray.h"')
        text = edit(text, '    NiUnionBV* NiUnionBV_NiUnionBV(void* pkOtherRaw);',
                    '    NiUnionBV(const NiUnionBV&);')
        text = edit(text, '    void AddViewerStrings_00e9f0b0(char* pcPrefix, NiTPrimitiveArray<char*>* pkStrings);', '')
        text = edit(text, 'void* m_uiWhichObjectIntersect;', 'unsigned m_uiWhichObjectIntersect;')
        return edit(text, 'virtual void v10();', 'unsigned WhichObjectIntersect() const override;')

    if path == OWNER:
        text = edit(text, 'void __cdecl NiHalfSpaceBV_CreateFromStream();', '')
        text = edit(text, 'tables.loaders[5] = NiHalfSpaceBV_CreateFromStream;',
                    'tables.loaders[5] = reinterpret_cast<PFN>(FnvCollision::LoadHalfSpace);')
        text = block(text, 'struct FUN_00eac170_Ret;', 'void __cdecl SphereTriangleSweepTest();', '')
        text = edit(text, 'void __cdecl ReadObjB0();', '')
        text = edit(text, 'void __cdecl NiUnionBV_CreateFromStream();', '')
        text = edit(text, 'tables.loaders[4] = NiUnionBV_CreateFromStream;',
                    'tables.loaders[4] = reinterpret_cast<PFN>(FnvCollision::LoadUnion);')
        for index, name, new in ((0, '(PFN)NiSphereBV_CreateFromStream', 'LoadSphere'),
                                 (3, 'ReadObjB0', 'LoadLozenge')):
            text = edit(text, f'tables.loaders[{index}] = {name};',
                        f'tables.loaders[{index}] = reinterpret_cast<PFN>(FnvCollision::{new});')
        return text
    if path == READER:
        assert '// @fnv 0x00e9cab0' in text and '// @fnv 0x00e9cb10' in text
        return text[:text.index('struct S_00e9cb10_BinStream;')] + '#include "fnv_win32_volume_stream.inl"\n'
    if path == HALF:
        text = edit(text, 'inline NiBoundingVolume::NiBoundingVolume() {}', '')
        text = block(text, 'extern "C" void __cdecl SetFromPlane(', 'struct D_00e9e980\n', '')
        text = block(text, '// Links the object to the stream, then loads the plane',
                     '// Copies the plane normal', '')
        # Despite its name this is 00457910: normalizes in place and returns
        # the original length or zero. The division is unconditional in E9CBB0.
        text = edit(text, 'reinterpret_cast<NiPoint3*>(&normalized)->FUN_00457910()',
                    'normalized.GetLengthSquared()')
        return block(text, '#pragma warning(disable: 4483)', '// @fnv 0x00e9d070',
                     '#include "fnv_win32_halfspace_volume.inl"\n\n')
    if path == DATA:
        text = edit(text, 'extern void* __cdecl NiBoundingVolume_CreateFromStream(void*);', '')
        text = edit(text, 'NiBoundingVolume* __cdecl LoadBoundingVolume(void* kStream);', '')
        text = edit(text, '''        void* bv = NiBoundingVolume_CreateFromStream(*(void**)((char*)pSource + 12));
        self->SetModelSpaceABV((NiBoundingVolume*)bv);''', '''        auto* stream = *reinterpret_cast<NiStream**>(static_cast<char*>(pSource) + 12);
        self->SetModelSpaceABV(NiBoundingVolume::CreateFromStream(*stream));''')
        return edit(text, 'LoadBoundingVolume(source);', 'NiBoundingVolume::CreateFromStream(stream);')
    if path.startswith(COLLISION) and path[len(COLLISION):] in UNION_UNITS:
        return union_volume(text, path[len(COLLISION):])
    if path == SPHERE:
        text = block(text, '// @fnv 0x00eab860', 'inline LocalPt3 operator*(float s,', '')
        text = block(text, 'extern "C" size_t __cdecl strlen(', 'struct Triangle3\n', '')
        text = block(text, 'inline NiColor::NiColor()', 'extern "C" void _ReadWriteBarrier',
                     '#include "fnv_win32_sphere_volume.inl"\n\n')
        return text
    return text
