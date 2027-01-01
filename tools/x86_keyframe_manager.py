"""Win32 NiKeyframeManager and KF conversion: one sequence type, not GPU programs."""
from x86_doors import block
from x86_startup_loaders import MAIN, ANIM, STAGE

MANAGER = ANIM + 'nikeyframemanager_o2_variant.cpp'


def keyframe_manager(text, path):
    if path == MANAGER:
        if text.count('// @fnv ') != 7 or 'NiKeyframeManager_CreateObject' not in text:
            raise ValueError('Unexpected keyframe manager unit')
        # This unit also supplies primitive Add / SetAt to other callers.
        begin = text.index('template <class T, class TAlloc> inline unsigned int NiTArray')
        arrays = text[begin:text.index('struct SequenceData', begin)]
        return '#include "NiTArray.h"\n' + arrays + '''#include "fnv_win32_keyframe_manager.inl"
#include "fnv_win32_keyframe_file.inl"

// 00A4DB60
NiObject* __cdecl NiKeyframeManager_CreateObject()
{
    void* storage = NiMemObject::operator new(sizeof(NiKeyframeManager));
    return storage ? ::new (storage) NiKeyframeManager : nullptr;
}
'''
    if path == ANIM + 'niflipcontroller.cpp':
        return block(text, 'void* _NiMalloc_00aa1070(unsigned int uiSize);',
                     '// NiFlipController::Update: advance', '')
    if path == MAIN + 'nistream.cpp':
        return block(text, 'struct S_00a48070_Obj\n',
                     'void __cdecl FUN_00a61c50(NiObject* apTex, void* apEntry);', '')
    if path != STAGE + 'blk_00a40000_o2.cpp':
        return text
    # Preserve the independent node map and GPU pointer operators. Only
    # the sequence-specific map, string and stream shells move to the owner.
    for begin, end in (
        ('typedef NiTMapBase<NiTPointerAllocator<unsigned int>, const char*, NiPointer<NiSequence>',
         'typedef NiTMapBase<NiTPointerAllocator<unsigned int>, NiNode*, unsigned int> NodeMapBase;'),
        ('void __cdecl NiFreeA4D(void* pvMem)', 'template <> void NodeMapBase::RemoveAll()'),
        ('template <> __forceinline SequenceMapBase::~NiTMapBase()', 'void __fastcall FUN_00a57f80(void*);'),
        ('// @fnv 0x00a4d6d0', 'extern "C" void NiFree(void*);'),
        ('// @fnv 0x00a4d700', 'void* __cdecl NiMalloc(unsigned int);'),
        ('// @fnv 0x00a4d740', 'struct FUN_00a57890_shell'),
        ('struct RTT\n', 'template <> __forceinline NiPointer<NiGPUProgram>::~NiPointer()'),
        ('struct BinaryDataRecord\n', '// @fnv 0x00a420e0'),
        ('// Stores the key and referenced sequence in a map entry.', 'void __cdecl _NiFree_00aa10f0(void*);'),
        ('struct FUN_00a473d0_class\n', 'extern "C" volatile unsigned long _tls_index;'),
    ):
        text = block(text, begin, end, '')
    # The removed GPU-typed sequence shell used to instantiate this live
    # operator for TileShader. Keep the real pointer implementation.
    return text + '\ntemplate NiPointer<NiGPUProgram>& NiPointer<NiGPUProgram>::operator=(NiGPUProgram*);\n'
