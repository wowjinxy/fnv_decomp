"""Native Win32 NiSkinPartition (0109E47C) and partition records (0109E470)."""
from x86_bound_owners import MAIN
from x86_doors import block, edit
from x86_scene_defaults import SDM

CTOR = 'src/fallout_shared/tempeffects/bstempeffectgeometrydecal_o2_variant.cpp'
LOAD = MAIN + 'niskinpartition_noehsc_variant.cpp'


def skin_partition(text, path):
    if path == SDM:
        text = edit(text, 'void __cdecl NiSkinPartition_CreateObject();',
                    'NiObject* __cdecl NiSkinPartition_CreateObject();')
        return edit(text, 'FUN_00a64900("NiSkinPartition", NiSkinPartition_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiSkinPartition", NiSkinPartition_CreateObject);')
    if path == 'include/NiSkinPartition.h':
        text = edit(text, 'size 0x10 (here 0x8)', 'size 0x10')
        text = edit(text, '        virtual ~Partition();', '''        Partition();
        virtual ~Partition();
        static void* operator new[](size_t);
        static void operator delete[](void*) noexcept;
        void LoadBinary(NiStream&);
        void SaveBinary(NiStream&);
        bool IsEqual(const Partition&) const;''')
        return edit(text, '        unsigned int GetStripLengthSum();\n    };', '''        unsigned int GetStripLengthSum() const;
    };

    NiSkinPartition();
    ~NiSkinPartition() override;
    const NiRTTI* GetRTTI() const override;
    void LoadBinary(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    static const NiRTTI ms_RTTI;
    unsigned m_uiPartitionCount;
    Partition* m_pPartitions;''')
    if path == 'include/NiSkinPartitionGlobals.h':
        return edit(text, 'extern const void* g_011f5b1c;', '// Owned by NiSkinPartition::ms_RTTI.')
    if path in (CTOR, LOAD):
        # Each variant has only these methods. A85580 is now owned by
        # NiSkinInstance itself, not a second unrelated decal shell.
        tags = [line.split()[2] for line in text.splitlines() if line.startswith('// @fnv ')]
        if path == CTOR and tags == ['0x00a81f90', '0x00a85580']:
            return '''#include "NiSkinPartition.h"
// A81F90 initializes only the array, not the count at +08.
NiSkinPartition::NiSkinPartition() : m_pPartitions(nullptr) {}
'''
        if path == LOAD and tags == ['0x00a83c30']:
            return '''#include "NiSkinPartition.h"
#include "fnv_native_stream_bytes.h"
// A83C30: the PC array cookie belongs to the game heap.
void NiSkinPartition::LoadBinary(NiStream& stream)
{
    NiObject::LoadBinary(stream);
    FnvStartup::ReadStreamValue(stream, m_uiPartitionCount);
    m_pPartitions = new Partition[m_uiPartitionCount];
    for (unsigned i = 0; i < m_uiPartitionCount; ++i)
        m_pPartitions[i].LoadBinary(stream);
}
'''
        raise ValueError(f'Review partition ownership in {path}: {tags}')
    if path == 'src/staging/blk_00a80000_o2.cpp':
        text = block(text, 'extern const void* DAT_0109e47c;', '// @fnv 0x00a88ac0', '')
        text = block(text, 'extern int DAT_0109e470;\nvoid NiFree(void*);', 'struct Stub {', '')
        return block(text, '// FUN_00a81ba0 : constructor', 'struct FUN_00a84c60_cls', '')
    if path == MAIN + 'niskinpartition.cpp':
        text = edit(text, 'unsigned int NiSkinPartition::Partition::GetStripLengthSum()',
                    'unsigned int NiSkinPartition::Partition::GetStripLengthSum() const')
        text = block(text, 'const void* g_011f5b1c;', '// @fnv 0x00a82600', '')
        text = block(text, 'extern int DAT_0109e47c;', '// @fnv 0x00a82620', '')
        text = block(text, 'void __cdecl _delete(void*, unsigned int);', 'struct C082d30', '')
        text = block(text, 'struct FUN_00a81ff0_elem', '// Updates the matching weight', '')
        text = block(text, '__forceinline bool EqualBuffers(', 'struct CA82250IndexArray', '')
        text = block(text, 'template <class T, class TAlloc> inline void NiTArray<T, TAlloc>::SetAt(',
                     'struct Skp_00a828d0_pair', '')
        text = block(text, 'template <class T> inline unsigned int NiBinaryStream::BinaryRead(',
                     'struct NormalizedWeight', '')
        return text + '\n#include "fnv_win32_skin_partition.inl"\n'
    return text
