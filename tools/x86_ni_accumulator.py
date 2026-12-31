"""PC NiAccumulator family: typed loaders and native virtual dispatch."""
from x86_doors import block, edit
from x86_light_types import MAIN
from x86_scene_defaults import SDM

FACTORY = 'NiObject* __cdecl CreateNiAlphaAccumulator()'
STAGING = 'src/staging/blk_00a80000_o2'
TAGS = {
    'niaccumulator.cpp': (0xaa0b00, 0xaa0b10),
    'nibacktofrontaccumulator.cpp': (
        0xaa0fc0, 0xaa0a20, 0xaa0b40, 0xaa0ae0, 0xaa0e50, 0xaa0d00, 0xaa0f30,
        0xaa0f50, 0xaa0ac0, 0xaa0dc0, 0xaa0c00, 0xaa0e60),
    'nialphaaccumulator.cpp': (
        0xaa0f00, 0xa9b510, 0xa9b530, 0xa9b850, 0xa9b4f0, 0xa9b500,
        0xa9b570, 0xa9b540, 0xa9b790, 0xa9b730),
}


def ni_accumulator(text, path):
    if path == SDM:
        text = edit(text, 'void __cdecl CreateNiAlphaAccumulator();', FACTORY + ';')
        for name in ('NiAlphaAccumulator', 'NiClusterAccumulator'):
            call = f'("{name}", CreateNiAlphaAccumulator);'
            text = edit(text, 'FUN_00a64900' + call, 'NiStream::RegisterObjectLoader' + call)
        return text
    if path == STAGING + '.cpp':
        return block(text, 'extern unsigned int kVtbl_NiAlphaAccumulator;', 'struct FUN_00a9be80 {',
                     FACTORY + ' { return new NiAlphaAccumulator; }\n\n')
    if path in (STAGING + '_ehsc_noehsc_variant.cpp', STAGING + '_noehsc_variant.cpp'):
        return edit(text, 'NiAlphaAccumulator* CreateNiAlphaAccumulator();', FACTORY + ';')
    if path == MAIN + 'nizbufferproperty.cpp':
        return block(text, 'extern unsigned int kVtbl_NiAlphaAccumulator;', 'extern char const* const g_011f4454_arg1;',
                     '''// A9B480: the base initializes the embedded list and scratch pointers.
NiAlphaAccumulator::NiAlphaAccumulator()
    : m_bObserveNoSortHint(true), m_bSortByClosestPoint(false), m_bInterfaceSort(false) {}

''')
    if path == 'include/NiAccumulator.h':
        text = edit(text, '    virtual ~NiAccumulator();',
                    '    NiAccumulator();\n    ~NiAccumulator() override;')
        text = edit(text, 'RegisterObjectArray(NiVisibleArray* pkVisibleArray);',
                    'RegisterObjectArray(NiVisibleArray* pkVisibleArray) = 0;')
        # AA09D0 returns true and pops one word. Its argument semantics are unknown.
        return edit(text, 'virtual void vf9c();', 'virtual bool vf9c(unsigned);')
    if path == 'include/NiBackToFrontAccumulator.h':
        text = edit(text, 'class ItemListNode;', '#include "NiTListBase.h"\n#include "NiTPointerAllocator.h"')
        text = edit(text, ': m_kItemsToSortAndRender(0)', ': m_kItems{}, m_kItemsToSortAndRender(0)')
        text = edit(text, '    virtual void Sort();', '''    NiObject* MakeClone(CloningProcess&) override;
    void FinishAccumulating() override;
    void RegisterObjectArray(NiVisibleArray*) override;
    virtual void Sort();''')
        text = edit(text, '    void NiCollisionObject_CopyMembers(NiBackToFrontAccumulator* pkClone, CloningProcess& kCloning);',
                    '''    void AppendGeometry(NiGeometry*);
    void SortByDepth(bool interfaceSort, bool closest);''')
        return block(text, '    struct ItemList\n', '    ItemList m_kItems;',
                     '    using ItemList = NiTListBase<NiTPointerAllocator<unsigned>, NiGeometry*>;\n')
    if path == 'include/NiAlphaAccumulator.h':
        # Slots 19..23 are forwarding thunks to NiObject; no flags are streamed or compared.
        return block(text, '    virtual void LoadBinary(', '    virtual void RegisterObjectArray(', '')
    if path.startswith(MAIN) and path[len(MAIN):] in TAGS:
        name = path[len(MAIN):]
        tags = tuple(int(line.split()[2], 16) for line in text.splitlines() if line.startswith('// @fnv '))
        if tags != TAGS[name]:
            raise ValueError(f'Review {name} accumulator entries: {tags}')
        if name == 'niaccumulator.cpp':
            return text[:text.index('void __cdecl _delete(')] + '''// AA0FC0, AA0B10 and slots 35..40 of 010A2304.
NiAccumulator::NiAccumulator() : m_pkCamera(nullptr) {}
NiAccumulator::~NiAccumulator() = default;
void NiAccumulator::StartAccumulating(const NiCamera* camera) { SetSortingCamera(camera); }
void NiAccumulator::FinishAccumulating() { ClearCamera(); }
bool NiAccumulator::RegisterObject(NiGeometry*) { return false; } // C9A420
bool NiAccumulator::vf9c(unsigned) { return true; } // AA09D0
void NiAccumulator::vfa0() {} // A29680
'''
        if name == 'nibacktofrontaccumulator.cpp':
            # Keep the PC median-of-three, paired swaps and tie behavior.
            sort = text[text.index('// @fnv 0x00aa0a20'):text.index('unsigned char __stdcall BSAnimNotes_IsEqual')]
            rtti = text[text.index('// @fnv 0x00aa0e50'):text.index('struct S_00aa0d00_Renderer;')]
            return '#include "fnv_win32_back_to_front.inl"\n' + sort + rtti
        return '#include "fnv_win32_alpha_accumulator.inl"\n'
    return text
