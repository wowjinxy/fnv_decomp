"""The MSVC model-side deleting destructors already belong to the real forms."""
from x86_doors import block

NPC = 'src/fallout_shared/tesnpc_o2_variant.cpp'
IMOD = 'src/fallout_shared/tesobjectimod_o2_variant.cpp'


def model_deletion(text, path):
    if path == NPC:
        # 6013C0 writes 104A1A4 at +DC, slot 4 -> 60C440 -> 601370.
        return block(text, '// Adjustor thunk for FUN_0060c440:',
                     '// FUN_0060c450 is a MSVC this-adjusting thunk',
                     '''// TESNPC's TESModel vtable already emits 0060C440.
static_assert(offsetof(TESModel, m_kModelFilePath) == 4);
static_assert(offsetof(TESNPC, m_kModelFilePath) == 0xDC + 4);

''')
    if path == IMOD:
        # 519E70 writes 102B570 at +3C, slot 4 -> 51A680 -> 519E40.
        start = text.index('struct B1\n')
        if not text[start:].rstrip().endswith('Derived::Derived()\n{}') or text.count('// @fnv') != 1:
            raise ValueError('Recheck the IMOD variant for additional definitions')
        return text[:start] + '''// TESObjectIMOD's TESModelTextureSwap vtable already emits 0051A680.
static_assert(offsetof(TESModelTextureSwap, m_kModelFilePath) == 4);
static_assert(offsetof(TESObjectIMOD, m_kModelFilePath) == 0x3C + 4);
'''
    return text
