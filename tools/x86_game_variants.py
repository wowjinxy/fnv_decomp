"""Keep the mapped game bodies, not copies carried into context variants."""
from x86_curve_owners import definition
from x86_doors import edit

TES = 'src/fallout_shared/tes'
ACTIVATOR = 'src/fallout_shared/tesobjectacti.cpp'
INVENTORY = 'src/fallout_shared/inventorychanges'
ROULETTE = 'src/fallout/interface/menus/roulettemenu'
DUPLICATE = 'void Inventory::InventoryChanges_DuplicateAllItems('
VARIANTS = {
    ROULETTE + '_ctx_variant.cpp': (
        'FUN_007b9020::~FUN_007b9020()',
        'int RouletteMenu::GetBetIndex()',
    ),
    INVENTORY + '_ctxr_variant.cpp': (
        DUPLICATE,
        'void Inventory::InventoryChanges_CreateCopyofList(',
    ),
    TES + '_ob1_variant.cpp': ('bool n451::Grid::ContainsPoint(',),
}

# PC 00408DA0 reads the pointer at +4 and returns the empty string for
# null. 00454B50 passes this+E0; both 00459D20 paths pass cell+18.
COMPONENT = '''struct TESStringComponentView
{
    void* table;
    const char* text;
    const char* GetText() const { return text ? text : ""; }
};
static_assert(offsetof(TESStringComponentView, text) == 4);'''


def game_variants(text, path):
    if path == TES + 'objectacti_o2_variant.cpp':
        # TESFurniture already emits the 00511940 (-0x3C) deleting-dtor
        # adjustor with 005104F0. This emission-only ctor omits the ACTI
        # type, reset and initialization calls and is not a second owner.
        return edit(text, '''// Constructing the shared class emits its model-component destructor thunk.
TESObjectACTI::TESObjectACTI()
{}''', '// 00511940 is emitted by the full constructor in tesfurniture.cpp.')
    if path == TES + 'datahandler.cpp':
        # 00460BCD and 00469B98 target 00564E00, which checks only
        # the placed base, not the reference's own distant flag.
        text = edit(text, 'TESObject* __fastcall GetReferenceBaseObject(TESObjectREFR*);\n', '')
        return edit(text, 'GetReferenceBaseObject(this)', 'GetObjectReference()', 2)
    if path == ACTIVATOR:
        # Both 00511840 and the changed-name path at 00511860 call
        # 00408DA0 on the component at +30, not on the enclosing form.
        text = edit(text, definition(text, 'struct TESFullName_ext : TESFullName\n') + ';', COMPONENT)
        text = edit(text, definition(text, 'struct FNStub\n') + ';', '')
        text = edit(text, '((TESFullName_ext*)(apObject + 0x30))->GetFullName()',
                    'reinterpret_cast<const TESStringComponentView*>(apObject + 0x30)->GetText()')
        text = edit(text, '((FNStub*)((char*)this + 0x30))->GetFullName()',
                    'reinterpret_cast<const TESStringComponentView*>('
                    'reinterpret_cast<const char*>(this) + 0x30)->GetText()')
        return '#include <stddef.h>\n' + text
    for signature in VARIANTS.get(path, ()):
        text = edit(text, definition(text, signature), '')
    if path in (TES + '.cpp', TES + '_ob1_variant.cpp'):
        text = edit(text, definition(text, 'char const* FNStub::GetFullName() const'), '')
        old = definition(text, 'struct FNStub\n') + ';'
        if path == TES + '.cpp':
            text = edit(text, old, COMPONENT)
            text = edit(text, '((FNStub*)((char*)this + 0xe0))->GetFullName()',
                        'reinterpret_cast<const TESStringComponentView*>('
                        'reinterpret_cast<const char*>(this) + 0xe0)->GetText()')
            text = edit(text, 'reinterpret_cast<FNStub*>(reinterpret_cast<unsigned char*>(apCell) + 0x18)->GetFullName()',
                        'reinterpret_cast<const TESStringComponentView*>('
                        'reinterpret_cast<const unsigned char*>(apCell) + 0x18)->GetText()', 2)
            text = '#include <stddef.h>\n' + text
        else:
            text = edit(text, old, '')
    if path == INVENTORY + '.cpp':
        # All eight calls in 004CD9C0 target 00401000, alternating
        # between 12-byte item records and 32-byte extra-data lists.
        original = definition(text, DUPLICATE)
        updated = edit(original, '= new Item(', '= ::new Item(', 4)
        updated = edit(updated, '= new Extra;', '= ::new Extra;', 4)
        text = edit(text, original, 'static_assert(sizeof(Item)==12 && sizeof(Extra)==32);\n' + updated)
    return text
