"""Native sequence helper: PC factory A47380, table 010983BC, descriptor FB4F60."""
from x86_doors import block, edit

TEXTURE = 'src/gamebryo2.2/corelibs/nimain/nitexture.cpp'
ANIMATION = 'src/gamebryo2.2/corelibs/nianimation/nianimationsdm.cpp'
CONVERSION = 'src/staging/blk_00a40000_o2.cpp'
HEADER = '#include "fnv_win32_sequence_helper.h"\n'


def sequence_helper(text, path):
    if path == ANIMATION:
        text = edit(text, 'void NiSequenceStreamHelper_CreateObject();', '')
        text = edit(text, 'FUN_00a64900(s_sz52, NiSequenceStreamHelper_CreateObject);',
                    'NiStream::RegisterObjectLoader(s_sz52, NiSequenceStreamHelper_CreateObject);')
        return HEADER + edit(text, 'NiStream_UnregisterLoader(s_sz52);',
                             'NiStream::UnregisterObjectLoader(s_sz52);')
    if path == TEXTURE:
        text = block(text, 'extern int DAT_010983bc;', 'extern MemoryManager g_memoryManager;',
                     HEADER + '#include "fnv_win32_sequence_helper.inl"\n\n')
        # A47370 returns the native descriptor; A473B0 calls the NiObjectNET
        # destructor and sized NiMemObject deallocator, not fog cleanup.
        return block(text, 'struct GlobalObjectO2_00a7b610;', 'struct TexInfo\n', '')
    if path == CONVERSION or path == 'src/staging/blk_00a40000_o2_noehsc_variant.cpp':
        text = edit(text, 'g_011f3f38, g_011f3f28,', 'g_011f3f28,')
        if path == CONVERSION:
            # A47D12 passes this descriptor directly to NiObject::DynamicCast (653290).
            return HEADER + edit(text, 'Obj* source = object ? object->Cast(&g_011f3f38) : 0;',
                                 'Obj* source = object ? reinterpret_cast<Obj*>(reinterpret_cast<NiObject*>(object)->'
                                 'DynamicCast(&NiSequenceStreamHelper::ms_RTTI)) : nullptr;')
    return text
