"""Win32 alchemy/ingredient automatic cost flags and MagicItem entries."""
from x86_doors import block, edit

ROOT = 'src/fallout_shared/'
ALCHEMY = ROOT + 'magic/alchemyitem.cpp'
READ = ALCHEMY[:-4] + '_o2_variant.cpp'
WRITE = ROOT + 'tesmodel_o2_variant.cpp'
SETTERS = ROOT + 'tesobject.cpp'
INGREDIENT = ROOT + 'tesmodeltextureswap.cpp'
FLAGS = 'src/staging/blk_00400000_od.cpp'
COST = ROOT + 'bgsequiptype.cpp'
HEADER = '#include "fnv_win32_auto_calc.h"\n'

WRITE_BODY = '''
// @fnv 0x00403a40
void FnvAutoCalc::AlchemyMagic::setAutoCalc(bool value) {
    auto* root = reinterpret_cast<char*>(this) - offsetof(Alchemy, magic);
    reinterpret_cast<Alchemy*>(root)->setAutoCalc(value);
}
// @fnv 0x0040a110
void IngredientMagicEntry::setAutoCalc(bool value) {
    auto* root = reinterpret_cast<char*>(this) - offsetof(FnvAutoCalc::Ingredient, magic);
    reinterpret_cast<FnvAutoCalc::Ingredient*>(root)->setAutoCalc(value);
}
'''
READ_BODY = '''
// @fnv 0x00403a50
bool FnvAutoCalc::AlchemyMagic::isAutoCalc() {
    auto* root = reinterpret_cast<char*>(this) - offsetof(Alchemy, magic);
    return reinterpret_cast<Alchemy*>(root)->isAutoCalc();
}

'''

SET_BODY = '''
// @fnv 0x004029f0
void FnvAutoCalc::Alchemy::setAutoCalc(bool value) { setFlag(1, !value); }
// @fnv 0x00409a70
void FnvAutoCalc::Ingredient::setAutoCalc(bool value) { setFlag(1, !value); }

'''

ALCHEMY_READ = '''
static_assert(offsetof(AlchemyItem, unk0BC) == offsetof(FnvAutoCalc::Alchemy, flags));
// @fnv 0x004029d0
bool AlchemyItem::AlchemyItem_IsFlagSet(int mask) {
    return (unk0BC & mask) != 0;
}
// @fnv 0x004029b0
bool FnvAutoCalc::Alchemy::isAutoCalc() {
    return !reinterpret_cast<AlchemyItem*>(this)->AlchemyItem_IsFlagSet(1);
}

'''


def flag_writer(name, address):
    return f'''// @fnv 0x{address}
void FnvAutoCalc::{name}::setFlag(unsigned mask, bool set) {{
    if (set)
        flags |= mask;
    else
        flags &= ~mask;
}}

'''


def auto_calc(text, path):
    if path == WRITE:
        if text.count('// @fnv') != 2 or not text.rstrip().endswith('}  // namespace fnv_0040a110'):
            raise ValueError('Review TESModel setter variant')
        return text[:text.index('// sub ecx,0x30; jmp FUN_004029f0')] + HEADER + WRITE_BODY
    if path == READ:
        return block(text, '// sub ecx,0x30; jmp FUN_004029b0', '// sub ecx,0x4c; jmp target',
                     HEADER + READ_BODY)
    if path == SETTERS:
        return block(text, 'struct S_4029f0\n', 'struct Holder\n', HEADER + SET_BODY)
    if path == INGREDIENT:
        return block(text, 'struct FUN_00409aa0_shell\n', 'struct BipedAnim;',
                     HEADER + flag_writer('Ingredient', '00409aa0'))
    if path == FLAGS:
        return block(text, 'struct FUN_00402a20_class\n', '// If the 16-byte slot at index param_1',
                     HEADER + flag_writer('Alchemy', '00402a20'))
    if path == ALCHEMY:
        text = block(text, 'struct FUN_004029d0_shell : public AlchemyItem', 'extern int DAT_01011d68;',
                     HEADER + ALCHEMY_READ)
        text = block(text, 'namespace fnv_004029b0 {', 'void _Deallocate(void* p);', '')
    if path in (COST, ALCHEMY):
        view = 'struct FUN_004029d0_shell\n{\n    bool AlchemyItem_IsFlagSet(int);\n};'
        count = 1 if path == COST else 2
        text = edit(text, view, '#include "AlchemyItem.h"' if path == COST else '', count)
        return edit(text, '((FUN_004029d0_shell*)((char*)this - 0x3c))',
                    'reinterpret_cast<AlchemyItem*>(reinterpret_cast<char*>(this) - 0x3c)', count)
    return text
