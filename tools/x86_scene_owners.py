"""C40000 native Win32 owners; keep every variant's mapped entry points."""
import hashlib

from x86_curve_owners import definition
from x86_doors import edit


BASE = 'src/staging/blk_00c40000_od'
OWNER = BASE + '.cpp'
EHS = BASE + '_ehs_ob1_noehsc_variant.cpp'
OB1 = BASE + '_ob1_variant.cpp'
HELPERS = BASE + '_ob1_variant_helpers_variant.cpp'
RTM = BASE + '_ob1_variant_rtm_variant.cpp'
VARIANTS = (EHS, OB1, HELPERS, RTM)

# These include pre-existing empty reconstructions. Keep one definition;
# do not confuse them with the differently cased mapped BSRangeNode methods.
COMMON = (
    'FUN_00a744a0::FUN_00a744a0(',
    'void FUN_00c452a0_class::BSRangeNode_LinkObject(',
    'void __thiscall FUN_00c452f0_cls::BSRangeNode_SaveBinary(',
    'void __thiscall FUN_00c3a250_Obj::FUN_00c3a250(',
    'bool __cdecl Runtime_ProcessEntries_00c5e010(',
    'void __stdcall S_00c4ed70_Object::vfn_0018(',
    'FUN_00c5fd30* Owner30::CreateMorphData(',
) + tuple(f'void S_00c4ed70_Object::vfn_{slot:04x}(' for slot in range(0, 24, 4))
POSITION = 'NiPSysPositionModifier::NiPSysPositionModifier('
INIT = 'S_00c46530_Class* __thiscall S_00c46530_Class::FUN_00c46530('
DTOR = 'FUN_00c504e0::~FUN_00c504e0('
CAMERA = 'void Owner::BSSceneGraph_SetCameraScene('
TRANSFORM = 'FUN_00c5f680::FUN_00c5f680('
REMOVE = 'void FUN_00c5bef0_class::RemoveRange('
ADD = 'unsigned int NiTArray<NiPointer<NiRefObject>, NiTNewInterface<NiPointer<NiRefObject> > >::Add('


def redundant(path):
    if path == EHS:
        return COMMON + (POSITION, INIT.replace('thiscall ', 'thiscall\n'))
    if path == OB1:
        return COMMON + ('inline ' + REMOVE, 'template <> inline ' + ADD)
    if path in (HELPERS, RTM):
        return COMMON + (POSITION, DTOR, CAMERA, 'inline ' + REMOVE) + (
            (TRANSFORM,) if path == RTM else ())
    return ()


def audited(text, path):
    signatures = redundant(path)
    if path == OWNER:
        signatures = COMMON + (REMOVE, ADD)
    if path == OB1:
        signatures += (POSITION, INIT, DTOR, CAMERA, TRANSFORM)
    return [definition(text, sig) for sig in signatures]


PINS = {
    OWNER: '5a1ccb1a9a0cc3234024d948afb2bcda3f2865b2761df3e3a8c5cd8079ec9efc',
    EHS: '7976cc03ef462d620dc59a1cee4e3f08ae2dfe485ab7984366880835311a0be1',
    OB1: '4aa1962bfd4291c27c0dd65e4c519ed247264204ee257fa542205690d6e34675',
    HELPERS: 'b62ed2c6a308cda8ec6d5c4989a16c9b8d2d7fa58b1a3ee8b29cafa52fa19afd',
    RTM: 'f55be2e6f7dcd56a2bb5bba1acd95d6a9dffdd645f53f50494229baf1107a3e7',
}


def scene_owners(text, path):
    if path == 'src/gamebryo2.2/corelibs/nimain/niavobject.cpp':
        return text + '''
// @fnv 0x00440460: the reference overload writes only the local translation.
void NiAVObject::NiAVObject_SetTranslate(const NiPoint3& position)
{
    static_assert(offsetof(NiAVObject, m_kLocal) + offsetof(NiTransform, m_Translate) == 0x58 &&
                  sizeof(NiPoint3) == 12, "Win32 local translation");
    m_kLocal.m_Translate = position;
}
'''
    if path == 'include/NiAVObject.h':
        return edit(text, '    void EnsureWorldBound();',
                    '    void EnsureWorldBound();\n    void NiAVObject_SetAlwaysDraw(bool enabled);')
    if path == 'include/NiNode.h':
        return edit(text, '    void NiAVObject_SetAlwaysDraw(bool enabled);', '')
    if path == 'src/fallout/misc/main.cpp':
        # 875960 clears, 87678D restores, 86DA7E sets. These three callers
        # see only partial views of AV objects, unlike the typed LOD nodes.
        for obj, arg in (('aliasSlot0', '0'), ('f', 'eb'),
                         ('DAT_011deda4.Modelloader_GetReferencedThis()', '1')):
            text = edit(text, f'{obj}->NiAVObject_SetAlwaysDraw({arg});',
                        f'reinterpret_cast<::NiAVObject*>({obj})->NiAVObject_SetAlwaysDraw({arg});')
        return text
    if path == 'src/staging/blk_006e0000_od.cpp':
        text = edit(text, 'void __cdecl NiAVObject_SetAlwaysDraw();', '')
        return edit(text, '''reinterpret_cast<void (__thiscall*)(NiNode*, bool)>(&NiAVObject_SetAlwaysDraw)((NiNode*)spLODRoot, true);
                reinterpret_cast<void (__thiscall*)(NiNode*, bool)>(&NiAVObject_SetAlwaysDraw)(
                    reinterpret_cast<NiNode* (__thiscall*)(NiNode*)>(&NiAVObject_GetParent)((NiNode*)spLODRoot), true);''',
                    '''((NiNode*)spLODRoot)->NiAVObject_SetAlwaysDraw(true);
                reinterpret_cast<NiNode* (__thiscall*)(NiNode*)>(&NiAVObject_GetParent)(
                    (NiNode*)spLODRoot)->NiAVObject_SetAlwaysDraw(true);''')
    if path == 'src/gamebryo2.2/corelibs/nimain/ninode.cpp':
        return first_empty(text)
    if path not in PINS:
        return text
    bodies = audited(text, path)
    normalized = '\n'.join(' '.join(v.split()) for v in bodies)
    if hashlib.sha256(normalized.encode()).hexdigest() != PINS[path]:
        raise ValueError(f'Recheck C40000 ownership: {path}')
    # C5FE30 allocates 0x1c bytes in the PC build (not the variants' 0x24).
    # C5BA50 uses 2769's C5BEF0; C45830 uses 2769's C45E00 specialization.
    for sig, body in zip(redundant(path), bodies):
        declaration = ''
        if sig.endswith(ADD):
            declaration = body.split('{', 1)[0].strip().replace('inline ', '', 1) + ';'
        text = text.replace(body, declaration + '\n' * body.count('\n'), 1)
    if path in (OB1, HELPERS, RTM):
        text = occlusion_planes(text, path)
        text = portal_graph(text, path)
        text = draw_flags(text, path)
    return text


def draw_flags(text, path):
    # The variants' private receiver writes arithmetic padding to +30.
    # The PC visits every child slot, but only after an RTTI parent walk.
    end = (definition(text, 'void __cdecl BSUtilities_SetAlwaysDraw(') if path == OB1 else
           'void __cdecl BSUtilities_SetAlwaysDraw(FUN_00546780_shell* apObject);')
    block = text[text.index('struct FUN_00546780_shell'):text.index(end) + len(end)]
    expected = ('8c045acde31643cb1e239bd7a8e8cadc018e6d2c6f177f6d3f707ab9053d52cd' if path == OB1 else
                '5646d5f05ab34b1f121ffd31f413ac27cb278fbe47f038a8707baded2db2e474')
    if hashlib.sha256(' '.join(block.split()).encode()).hexdigest() != expected:
        raise ValueError('Review C4B220 traversal: ' + path)
    if path != OB1:
        return edit(text, block, '')
    text = edit(text, '    void NiAVObject_SetAlwaysDraw(bool value);', '')
    return edit(text, block, '''// @fnv 0x00c4b220
void __cdecl BSUtilities_SetAlwaysDraw(NiAVObject* object)
{
    if (!object)
        return;
    object->NiAVObject_SetAlwaysDraw(true);
    object->m_uFlags |= 0x2000;
    for (const NiRTTI* type = object->GetRTTI(); type; type = type->m_pkBaseRTTI) {
        if (type != &NiNode::ms_kRTTI)
            continue;
        auto& children = static_cast<NiNode*>(object)->m_kChildren;
        for (unsigned int i = 0; i < children.m_usSize; ++i)
            BSUtilities_SetAlwaysDraw(children.m_pBase[i].m_pObject);
        break;
    }
}''')


def portal_graph(text, path):
    # Only OB1 owns C5A9D0 and C5B5F0. The other two variants reconstruct
    # private Array/RefObj types, not overloads called by other game code.
    # HELPERS also specializes NiPointer between two fnv5b5f0 blocks.
    ctor = definition(text, 'namespace reconstruct_c5a9d0')
    end = definition(text, 'namespace fnv5b5f0 {')
    attach = text[text.index('namespace fnv5b5f0'):text.index(end) + len(end)]
    expected = {
        OB1: ('33f2c100a990895a3fa97a56a30163375efe7cfaf593095c8a29f80ae25a14fa',
              '56105ee78eaceb6619e40816b01411b3f899f8565b2e2e52b0e3e568e37b24a9'),
        HELPERS: ('f25bdfb12c23cb11f07fc39d1c5829d4e555c3a522617a3642874e717937de64',
                  '7a7479f27e8b379a50625473825fe49008e64a0e3d2391fdc2eaa3f8d4cf8be4'),
        RTM: ('f25bdfb12c23cb11f07fc39d1c5829d4e555c3a522617a3642874e717937de64',
              '1167c8045f8eefbf4e2f8706a99f4e8d3c042a6aaae936889f7973bba37369eb'),
    }
    for block, digest in zip((ctor, attach), expected[path]):
        if hashlib.sha256(' '.join(block.split()).encode()).hexdigest() != digest:
            raise ValueError('Review portal graph implementation: ' + path)
        if path != OB1:
            text = text.replace(block, '\n' * block.count('\n'), 1)
    if path == OB1:
        text = attach_child(text, attach)
        text += '''
static_assert(offsetof(reconstruct_c5a9d0::FUN_00c5a9d0, field_3c) == 0x3c);
static_assert(offsetof(reconstruct_c5a9d0::FUN_00c5a9d0, field_68) == 0x68);
static_assert(offsetof(fnv5b5f0::Owner_c5b5f0, m_kArray) == 0x3c);
static_assert(offsetof(fnv5b5f0::Children, m_pBase) == 4);
static_assert(offsetof(fnv5b5f0::Children, m_usSize) == 10);
static_assert(offsetof(fnv5b5f0::Children, m_usESize) == 12);
'''
    return text


def first_empty(text):
    # A5EB20 increments the live count, not the high-water mark, for a
    # hole. Appending uses the same resize and write as Add/SetAtGrow.
    body = definition(text, 'unsigned int S_00a5eb20_Arr::')
    block = text[text.index('struct S_00a5eb20_Obj'):text.index(body) + len(body)]
    if hashlib.sha256(' '.join(block.split()).encode()).hexdigest() != (
            'a643fe827373a353774b3e9ddbc37d404873702bb6b7fe0063dfe99526b5cfdc'):
        raise ValueError('Recheck NiNode A5EB20')
    return text.replace(block, '''// @fnv 0x00a5eb20
template<> unsigned int NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject>>>::AddFirstEmpty(
    const NiPointer<NiAVObject>& element)
{
    if (!element.m_pObject)
        return ~0u;
    for (unsigned int i = 0; i < m_usSize; ++i) {
        if (!m_pBase[i].m_pObject) {
            m_pBase[i] = element;
            ++m_usESize;
            return i;
        }
    }
    return Add(element);
}''', 1)


def attach_child(text, block):
    # C5B5F0 holds a reference while inspecting each slot. Use the array
    # constructed at C5AB11; don't shallow-copy the temporary into a hole.
    start = block.index('struct Owner_c5b5f0')
    body = block[start:].replace('LocalObjectArrayForB5F0 m_kArray;', 'Children m_kArray;')
    body = body.replace('RefPtr spEntry = m_kArray[i];', 'Child spEntry = m_kArray.m_pBase[i];')
    body = body.replace('spEntry && spEntry == pkChild', 'spEntry.m_pObject && spEntry.m_pObject == pkChild')
    body = body.replace('RefPtr spNew = pkChild;', 'Child spNew(static_cast<NiAVObject*>(pkChild));')
    body = body.replace('NiTArray_NiPointer_NiAVObject_NiTNewInterface_NiPointer_NiAVObject_AddFirstEmpty',
                        'AddFirstEmpty')
    return text.replace(block, '''#include "fnv_win32_portal_children.h"
namespace fnv5b5f0 {
using Child = NiPointer<NiAVObject>;
using Children = NiTObjectArray<Child>;
''' + body, 1)


def occlusion_planes(text, path):
    from x86_doors import edit
    # C47E11 calls 0045C620: six 10h NiPlane constructions and mask 3Fh.
    # Reuse NiFrustumPlanes, not the local triangle-plane constructor.
    local = definition(text, 'struct FUN_0045c620') + ';'
    if ' '.join(local.split()) != (
            'struct FUN_0045c620 { FUN_00a699d0 planes[6]; int unk60; FUN_0045c620() '
            '{ unk60 = 0x3f; } __forceinline void ClearPlane(int bit) { unk60 &= ~(1 << bit); } };'):
        raise ValueError('Recheck C47D20 command plane layout: ' + path)
    text = edit(text, local, '''static_assert(sizeof(NiPlane) == 0x10 && sizeof(NiFrustumPlanes) == 0x64);
static_assert(offsetof(NiFrustumPlanes, m_uiActivePlanes) == 0x60);''')
    text = edit(text, 'FUN_0045c620* data;', 'NiFrustumPlanes* data;')
    text = edit(text, 'FUN_0045c620& operator[](int i)', 'NiFrustumPlanes& operator[](int i)')
    if path == OB1:
        text = edit(text, 'FUN_0045c620 record2_2;', 'NiFrustumPlanes record2_2;')
        text = edit(text, '.ClearPlane(kA114_2);', '.m_uiActivePlanes &= ~(1u << kA114_2);', 2)
        # C51BCD..C51C51 store three xyz rows with stride 12, matching
        # 007133B0 in InterfaceManager, including row order.
        text = edit(text, definition(text, 'inline void NiMatrix3::SetRow(unsigned int row,'), '')
    return '#include "NiFrustumPlanes.h"\n' + text
