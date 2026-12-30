"""Keep the mapped game bodies, not copies carried into context variants."""
from x86_curve_owners import definition
from x86_doors import edit

TES = 'src/fallout_shared/tes'
# These matching-only layouts emitted a second adjusted entry without
# implementing the deleting destructor. The real class already supplies it.
FORM_ADJUSTORS = {
    'bgsexplosion': '004fb9f0',
    'bgsheadpart': '005e7a80',
    'bgsprojectile': '004fe250',
    'teshair': '005fe030',
    'tesobjectdoor': '00519cb0',
    'tesammo': '00503bb0',
    'bgstextureset': '00593230',
}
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
    if path.startswith('src/fallout_shared/') and path.endswith('_o2_variant.cpp'):
        stem = path[len('src/fallout_shared/'):-len('_o2_variant.cpp')]
        if stem in FORM_ADJUSTORS:
            address = FORM_ADJUSTORS[stem]
            anchor = text.index('// @fnv 0x' + address)
            first = text.index('\n', text.rindex('#include ', 0, anchor)) + 1
            # The texture unit has two unrelated shader routines after the driver.
            if stem == 'bgstextureset':
                first = text.index('// FUN_00593230 : sub ecx,0x30')
            name = 'ThunkDerived' if stem in ('tesammo', 'bgstextureset') else 'Derived'
            ctor = name + '::' + name + '()\n{}'
            last = text.index(ctor, anchor) + len(ctor)
            if stem == 'tesammo':
                last = text.index('ThunkDerived g_thunkDerived;', last) + len('ThunkDerived g_thunkDerived;')
            block = text[first:last]
            if block.count('// @fnv ') != 1 or '#include' in block:
                raise ValueError('unexpected secondary adjustor block: ' + path)
            return edit(text, block, '// ' + address + ' emitted with the full form in ' + stem + '.cpp.\n')
    if path == 'src/havok/common/base/math/qstransform/hkqstransform.cpp':
        # 00CE5070 takes translation at +30 after converting the rotation
        # at +00. 010C7170 is four 3F800000 words, not mutable state.
        start = text.index('struct S_00ce5070_Vector4\n')
        end = text.index('extern const S_00ce5070_Vector4 DAT_010c7170;', start)
        text = text[:start] + text[end:]
        text = edit(text, 'extern const S_00ce5070_Vector4 DAT_010c7170;', '')
        text = edit(text, 'void hkQsTransform::setFromTransformNoScale(',
                    'static_assert(offsetof(hkTransform, m_vTranslation) == 48);\n'
                    'void hkQsTransform::setFromTransformNoScale(')
        return edit(text, 'm_vScale.m_vComponents = DAT_010c7170.m_vComponents;',
                    'm_vScale.m_vComponents = _mm_set1_ps(1.0f);')
    if path == 'src/fallout_shared/havok/teswaterlistener_o2_variant_od_oy_noo2_variant.cpp':
        # Read-only 16-byte SIMD literal at 010C71E0, not a scalar pointer.
        return edit(text, 'extern const __m128 DAT_010c71e0;',
                    'extern const __m128 DAT_010c71e0 = {-0.5f, -0.5f, -0.5f, -0.5f};')
    if path in ('src/havok/animation/animation/rig/hkaskeletonutils_gs_ehsc_nogs_noehsc_variant.cpp',
                'src/havok/animation/ragdoll/instance/hkaragdollinstance_gs_ehsc_nogs_noehsc_variant.cpp'):
        # 00630BB0 is the vector overload; keep quaternion and inverse paths.
        text = edit(text, definition(text, '__forceinline void hkVector4::SetRotatedDirection(const hkVector4&'), '')
        ragdoll = '/ragdoll/' in path
        if ragdoll:
            # 00CE1760 passes body+F0 to 00CE5070 before applying bone scales.
            sig = '__declspec(noinline) void hkQsTransform::setFromTransformNoScale('
            text = edit(text, '// src: COMMUNITY 0x00ce5070\n' + definition(text, sig), '')
            text = edit(text, 'extern __declspec(align(16)) const float DAT_010c71e0;', '')
        return edit(text, 'extern __m128 DAT_010c71e0;', 'extern const __m128 DAT_010c71e0;', 5 if ragdoll else 1)
    if path == 'src/gamebryo2.2/corelibs/nimain/nioldscreenspace.cpp':
        # 0096AE90 (1232) updates the occupancy only on null transitions.
        return edit(text, definition(text, 'inline void StrArr::SetAt(unsigned int uiIndex, char*&'), '')
    if path == 'src/fallout_shared/magic/magicformulas_packet.h':
        return edit(text, definition(text, 'class FlaggedData\n') + ';',
                    '#include "fnv_win32_magic_flags.h"')
    if path == 'src/fallout_shared/magic/enchantmentitem.cpp':
        return '#include "fnv_win32_magic_flags.h"\n' + edit(
            text, definition(text, 'struct FlaggedData\n') + ';', '')
    if path in ('src/staging/blk_008c0000_od.cpp', 'src/staging/blk_008c0000_od_rtti_variant.cpp'):
        text = edit(text, definition(text, 'struct FlaggedData\n') + ';', '')
        text = edit(text, definition(text, 'int FlaggedData::ContainsAnyFlag(unsigned int)'), '')
        if path.endswith('_od.cpp'):
            return '#include "fnv_win32_magic_flags.h"\n' + text
        return text
    if path == 'src/fallout_shared/settings/xgamesetting.cpp':
        # 0096A610 calls 00470000. Its inline copy used to be emitted
        # only by the unrelated NiTransformData viewer implementation.
        return edit(text, 'void StrArr::AddFirstEmpty(char*& element)', '''unsigned int StrArr::SetAtGrow(unsigned int index, char*& element)
{
    if (index >= m_usMaxSize)
        SetSize(index + m_usGrowBy);
    SetAt(index, element);
    return index;
}

void StrArr::AddFirstEmpty(char*& element)''')
    if path in ('src/fallout_shared/speedtree/bstreenode_o2_variant.cpp',
                'src/staging/blk_00c80000_o2.cpp'):
        # Use XGameSetting's 00C4C8D0 and 00470000.
        text = edit(text, definition(text, 'inline unsigned int StrArr::SetAtGrow('), '')
        return edit(text, definition(text, 'inline unsigned int StrArr::Add(char*&'), '')
    if path == 'src/bsshader/bsshaderpplightingproperty.cpp':
        # 00B67380 clears array entries. Its local release-only body
        # cannot serve non-null assignments in other translation units.
        return edit(text, 'inline GO& GO::operator=(void* value) { if (m_pObject != value) { '
                    'if (m_pObject) static_cast<NiRefObject*>(m_pObject)->DecRefCount(); '
                    'm_pObject = value; } return *this; }', '')
    if path == 'src/bsmenu/tileimage.cpp':
        # 0066B0D0 is shared by one-slot intrusive owners, not only textures.
        # 00401970 releases the old object before 0040F6E0 retains the new one.
        body = definition(text, 'inline GO& GO::operator=(void* pObject)')
        shared = edit(body, 'inline GO&', 'GO&')
        shared = edit(shared, '((NiTexture*)m_pObject)', 'static_cast<NiRefObject*>(m_pObject)', 2)
        return edit(text, body, 'static_assert(sizeof(GO) == sizeof(void*));\n' + shared)
    if path == 'src/fallout/interface/menus/caravanmenu.cpp':
        # 00740F30: only the local accumulator is owning. Preserve the
        # borrowed camera read and the unrelated GO integer conversions.
        text = edit(text, definition(text, 'GO& GO::operator=(void* value)'), '')
        text = edit(text, '    GO animation((int)_FUN_004b7210()->RaceSexMenu_GetProjectorFile());',
                    '    NiPointer<NiRefObject> accumulator(reinterpret_cast<NiRefObject*>(\n'
                    '        _FUN_004b7210()->RaceSexMenu_GetProjectorFile()));')
        text = edit(text, '(AnimIdle*)animation.operator unsigned int()',
                    'reinterpret_cast<AnimIdle*>(accumulator.m_pObject)', 2)
        return edit(text, '    animation.operator=(0);', '    accumulator = nullptr;')
    if path == 'src/fallout_shared/bgsaddonnode_o2_variant.cpp':
        # 004F8B00 also emits the -30 adjustor. Only that constructor
        # initializes the index, assigns type 58 and calls ResetFormData.
        return edit(text, '''// Emit the vtables and the secondary-base deleting-destructor thunk at 0x004f93a0.
// The TESModelTextureSwap base starts at +0x30 in BGSAddonNode.
BGSAddonNode::BGSAddonNode()
{}''', '// 004F93A0 is emitted with the full constructor in bgsaddonnode.cpp.')
    if path == 'src/fallout_shared/bgsragdoll_o2_variant.cpp':
        # Keep the independent comparison in this variant. 005ED680
        # supplies type 63, reset and the identical -18 adjustor.
        return edit(text, '''// Constructing the shared class emits its TESModel destructor adjustment thunk.
// @fnv 0x005effb0 (compiler-generated destructor thunk)
BGSRagdoll::BGSRagdoll()
{}''', '// 005EFFB0 is emitted with the full constructor in bgsragdoll.cpp.')
    if path == TES + 'key_o2_variant.cpp':
        return edit(text, '''// Constructing TESKey emits its deleting-destructor adjustor thunk for the
// TESModelTextureSwap subobject at offset 0x3c.
// @fnv 0x0050a760
TESKey::TESKey()
{}''', '// 0050A760 (-3C) is emitted by 0050A5A0 in blk_00500000_od.cpp.')
    if path == 'src/fallout_shared/pathfinding/navmesh_loadsave_o2_variant.cpp':
        return edit(text, '''// Emit the NiRefObject-base deleting-destructor adjustment thunk at 0x00692940
// from the shared NavMesh inheritance layout (NiRefObject is at +0x1C).
NavMesh::NavMesh()
{}''', '// 00692940 (-1C) is emitted by 0068EB80 in bgsdefaultobjectmanager.cpp.')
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
