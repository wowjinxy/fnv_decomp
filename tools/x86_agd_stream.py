"""Win32 additional geometry stream descriptors and their data blocks."""
from x86_doors import block, edit
from x86_light_types import MAIN


def agd_stream(text, path):
    if path == 'src/staging/blk_00620000_od.cpp':
        text = block(text, 'struct FUN_006399a0_Class\n{\n    void __thiscall SetFlagsFromValue',
                     'namespace fnv_00639a60 {', '#include "fnv_win32_agd_stream.h"\n\n')
        text = block(text, 'class FUN_00639940\n', 'class FUN_00639830 :', '')
        # Keep <new> after unrelated legacy array expressions: introducing
        # its declarations earlier changes their allocator relocations.
        text = edit(text, 'FUN_00639940', 'NiAGDDataStream', 2)
        return text + '\n#include "fnv_win32_agd_record.inl"\n'
    if path == 'src/staging/blk_00ba0000_o2.cpp':
        text = block(text, 'namespace fnv_00ba63e0 {', 'struct S_00ba63e0_ArrBase',
                     '#include "fnv_win32_agd_stream.h"\nnamespace fnv_00ba63e0 {\n')
        return edit(text, 'S_00ba63e0_Elem', 'NiAGDDataStream', 2)
    if path != MAIN + 'niadditionalgeometrydata_o2_variant.cpp':
        return text

    text = block(text, '#include "../../../../include/NiTArray.h"',
                 'namespace fnv_00a73080 {', '''#define FNV64_NITARRAY_INLINE_BODIES
#include "fnv_native_tes_array.inl"
#include "NiObject.h"
#include "fnv_win32_agd_binary.inl"

NiAGDDataBlock* __cdecl NiAdditionalGeometryData_CreateAGDDataBlock()
{
    return new NiAGDDataBlock;
}

''')
    text = block(text, 'struct S00a72330\n', 'struct FUN_00a730e0_cls',
                 'namespace fnv_00a730e0 {\n')
    text = edit(text, 'SceneElem', 'NiAGDDataStream', 4)
    text = edit(text, 'm_pRayCursor', 'm_streamCount', 3)
    text = edit(text, 'm_streamCount * 0x1c', 'm_streamCount * sizeof(NiAGDDataStream)')
    text = block(text, 'template <class T> inline unsigned int LBBinaryStreamLoad',
                 'struct LBObject :', '')
    text = edit(text, 'LBBlock', 'NiAGDDataBlock', 3)
    text = edit(text, 'LBTArray<', 'NiTPrimitiveArray<')
    text = edit(text, 'LBKey', 'NiAGDDataStream', 2)
    text = block(text, '    // Legacy base loader at', '    void NiAdditionalGeometryData_LoadBinary', '')
    text = edit(text, 'LoadBaseBinary(kStream);', 'NiObject::LoadBinary(kStream);')
    text = edit(text, 'LBStreamLoadBinary(kStream,', 'FnvStartup::ReadStreamValue(kStream,', 4)
    text = edit(text, '            pBlock->LoadBinary(kStream, j, m_pKeyArray, m_uiNumKeys, m_usKeyType);',
                '''            if (!pBlock)
                throw std::bad_alloc();
            try {
                pBlock->LoadBinary(kStream, j, m_pKeyArray, m_uiNumKeys, m_usKeyType);
            } catch (...) {
                if (pBlock->owned)
                    pBlock->FreeBuffer(nullptr);
                delete pBlock;
                throw;
            }''')
    text = block(text, 'template <class T>\ninline unsigned int WriteBinaryArray',
                 'struct FUN_00a73370Node', '')
    text = edit(text, 'ChildElem* elems;', 'NiAGDDataStream* elems;')
    text = edit(text, 'ChildObj*', 'NiAGDDataBlock*', 2)
    text = edit(text, 'elems[i].NiAdditionalGeometryData_NiAGDDataStream_SaveBinary(kStream);',
                'elems[i].SaveBinary(*kStream);')
    text = edit(text, 'c->NiAdditionalGeometryData_NiAGDDataBlock_SaveBinary(kStream,',
                'c->SaveBinary(*kStream,')
    text = edit(text, 'SerializeValue(kStream,', 'FnvStartup::WriteStreamValue(*kStream,', 4)
    text = block(text, '#include "../../../../include/NiTMallocInterface.h"',
                 'char* CreateDebugString(const char* pcName);', '')
    text = block(text, 'class NiAGDDataBlock\n', 'class NiAGDViewer :', '')
    text = block(text, 'inline unsigned int ReadBinary517(', 'struct StringArray73530', '')
    text = block(text, 'class NiAGDStream\n', 'class NiAGDObject :', '')
    return edit(text, 'NiAGDStream* m_aDataStreamEntries;', 'NiAGDDataStream* m_aDataStreamEntries;')
