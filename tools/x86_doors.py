"""Win32 door lookups: keep type 2B (pointer) distinct from type 68 (inline)."""

SHARED = 'src/fallout_shared/'
AI = 'src/fallout/ai/'
RECORD = 'teleportdata_types_DoorTeleportData.h'


def edit(text, before, after, count=1):
    if text.count(before) != count:
        raise ValueError(f'Door pattern {before!r}: expected {count}, found {text.count(before)}')
    return text.replace(before, after)


def block(text, begin, end, replacement):
    if text.count(begin) != 1:
        raise ValueError(f'Ambiguous door block {begin}')
    i = text.index(begin)
    return text[:i] + replacement + text[text.index(end, i + len(begin)):]


def record_include(depth=''):
    return f'#include "{depth}{RECORD}"\n'


def scene_slots(text):
    # These local views still have distinct virtual methods. Convert only
    # at the two verified NiNode child accesses, not the surrounding code.
    node = 'reinterpret_cast<::NiNode*>(apNode)'
    text = edit(text, '((FUN_00453470_shell*)apNode)->NiNode_GetChildCount()',
                f'FnvSceneSlots::Occupied({node})', 2)
    text = edit(text, 'struct FUN_00453470_shell\n{\n    int NiNode_GetChildCount();\n};\n', '', 2)
    for receiver, count in (('apNode', 4), ('((StkNodeObj*)apNode)', 1), ('((_FakeNiNode*)apNode)', 1)):
        text = edit(text, receiver + '->FUN_0043b480()', f'FnvSceneSlots::Size({node})', count)
    for cls, var, receiver, index in (
            ('NodeView', 'object', 'apNode', 'index'),
            ('_FakeNiNode', 'child', 'apNode', 'i'),
            ('StkNodeObj', 'child', '((StkNodeObj*)apNode)', 'i'),
            ('TraversalNode', 'child', 'apNode', 'i'),
            ('TraversalNode', 'child2', 'apNode', 'j')):
        lhs = f'{cls}* {var} = '
        text = edit(text, lhs + f'{receiver}->FUN_0043b4a0({index})',
                    lhs + f'reinterpret_cast<{cls}*>(FnvSceneSlots::At({node}, {index}))')
    text = edit(text, '((_FakeNiNode*)apNode)->FUN_0043b4a0(b)', 'FnvSceneSlots::At(apNode, b)')
    text = edit(text, '    unsigned int FUN_0043b480();\n', '', 5)
    for cls in ('NodeView', '_FakeNiNode', 'StkNodeObj', 'NiAVObject', 'TraversalNode'):
        arg = 'unsigned int i' if cls in ('_FakeNiNode', 'StkNodeObj') else 'unsigned int'
        text = edit(text, f'    {cls}* FUN_0043b4a0({arg});\n', '')
    text = edit(text, 'struct _FakeNiNode\n{\n};\n', '')
    text = block(text, 'struct FUN_00570ee0_class\n', 'char TESObjectREFR_RemoveSounds(', '')
    text = edit(text, '((FUN_00570ee0_class*)apNode)->NiAVObject_GetHasMovingSound()',
                '(apNode->m_uFlags & 0x20000u) != 0')
    text = edit(text, '((FUN_00578250_class*)apNode)->GetNumChildren()', f'FnvSceneSlots::Size({node})')
    return edit(text, '((FUN_00578250_class*)apNode)->GetAt(i)', f'FnvSceneSlots::At({node}, i)')


def scene_emittance(text):
    text = block(text, 'struct PropHelper\n', 'struct XExtraList;',
                 '#include "fnv_scene_controllers.inl"\n#include "fnv_scene_emittance.inl"\n\n')
    text = edit(text, 'bool __cdecl FindEmittanceProperty(void*);\n', '')
    text = edit(text, 'bemits = FindEmittanceProperty(((void*(__fastcall*)(void*))',
                'bemits = ::FindEmittanceProperty(((::NiAVObject*(__fastcall*)(void*))')
    text = edit(text, 'struct ChildHelper\n{\n    void NiAVObject_DetachParent();\n};\n', '')
    text = edit(text, '((NiObjectNET*)node)->GetNumChildren()',
                'FnvSceneSlots::Size(static_cast<::NiNode*>(node))')
    text = edit(text, 'void* child = ((NiNode*)node)->GetAt(i);',
                'auto* child = FnvSceneSlots::At(static_cast<::NiNode*>(node), i);')
    # 0050F5A0 is only the parent store, before the +F8 virtual call.
    return edit(text, '((ChildHelper*)child)->NiAVObject_DetachParent();', 'child->m_pkParent = nullptr;')


def reference(text):
    text = scene_slots(text)
    text = block(text, '// Recursively applies a value to every time controller on an object,',
                 '// Sound setup for a reference,', '')
    for view, arg in (('Node', 'scene.Modelloader_GetReferencedThis()->AsNode()'),
                      ('TraversalNode', 'pAddedNode')):
        text = edit(text, f'void TESObjectREFR_RandomizeAddons({view}*, float);\n', '')
        text = edit(text, f'TESObjectREFR_RandomizeAddons({arg}, phase)',
                    f'::TESObjectREFR_RandomizeAddons(reinterpret_cast<::NiAVObject*>({arg}), phase)')
    text = block(text, 'namespace fnv_00565580 {', 'namespace fnv_00569880 {', '')
    text = scene_emittance(text)
    text = edit(text, '((TESRecipe*)this)->GetData()->field08', 'GetAngleOnReference().z')
    text = edit(text, 'extern void FNV2062_matrixInit();\n', '')
    text = block(text, 'extern void FNV2062_ThreeByThreeMatrix_FUN_004a0c90_target();',
                 'namespace fnv_00572770 {', '''float __cdecl WrapAngle(float);

// 00572500: rotate the positive Y axis by the wrapped reference heading.
NiPoint3 TESObjectREFR::GetDeltaForAngle(float angle)
{
    const float yaw = WrapAngle(GetAngleOnReference().z + angle);
    NiMatrix3 rotation;
    rotation.MakeZRotation(yaw);
    NiPoint3 delta = rotation * NiPoint3(0.0f, 1.0f, 0.0f);
    delta.Unitize();
    return delta;
}

''')
    text = block(text, 'namespace fnv_00569b20 {', 'namespace fnv_0056b1d0 {',
                 '// 00569B20: borrow the marker from this reference, not from its destination.\n'
                 'TESObjectREFR* TESObjectREFR::GetRandomTeleportMarker()\n'
                 '{\n    return GetExtraData()->GetRandomTeleportMarker();\n}\n\n')
    text = edit(text, '    RemapRef* TESObjectREFR_GetRandomTeleportMarker();\n', '')
    text = edit(text, 'RemapRef* ownerPos = TESObjectREFR_GetRandomTeleportMarker();',
                'auto* ownerPos = reinterpret_cast<RemapRef*>(\n'
                '                    reinterpret_cast<::TESObjectREFR*>(this)->GetRandomTeleportMarker());')
    text = block(text, 'namespace fnv_00578870 {', '}  // namespace fnv_00578870',
                 '#include "fnv_reference_map_name.inl"\n')
    text = edit(text, '}  // namespace fnv_00578870', '')
    # The second declaration belongs to a private namespace.
    start = text.index('struct TeleportableReference\n{')
    text = text[:start] + record_include() + text[text.index('};', start) + 2:]
    for address, body in [('00568fa0', '#include "fnv_linked_door.inl"\n'), ('00569000', '')]:
        end = '}  // namespace fnv_' + address
        text = block(text, 'namespace fnv_' + address + ' {', end, body)
        text = edit(text, end, '')
    text = block(text, 'namespace s575ca0 {', 'class FUN_00575e30_cls;', '#include "fnv_reference_space.inl"\n\n')
    # 00568EA2 also uses type 2B, before the allocation path. Keep its
    # separate setter and allocation work visible to the strict linker.
    return edit(text, '((ExtraDataList*)this->GetExtra())->GetExtraRadioData()',
                'reinterpret_cast<ExtraRadioData*>(((ExtraDataList*)this->GetExtra())->GetTeleport())')


def port_doors(text, path):
    interface = 'src/fallout/interface/'
    # The two NiGeometry overloads hide NiAVObject::GetProperty. All
    # these accesses are calls to 00A59D30, not reads from cached slots.
    geometry_reads = {
        interface + 'fopipboymanager.cpp': 4,
        interface + 'forenderedmenu.cpp': 4,
        SHARED + 'bgsprimitive.cpp': 1,
        SHARED + 'distant terrain system/bgsterrainchunk.cpp': 1,
        SHARED + 'sky/stars.cpp': 3,
        SHARED + 'sky/clouds.cpp': 3,
        SHARED + 'bipedanim_o2_variant.cpp': 2,
    }
    if path in geometry_reads:
        text = edit(text, '->GetProperty(', '->NiAVObject::GetProperty(', geometry_reads[path])
    elif path == SHARED + 'teswater.cpp':
        text = edit(text, 'geometry->GetProperty(3)', 'geometry->NiAVObject::GetProperty(3)', 2)
    elif path == interface + 'menus/loadingmenu.cpp':
        text = edit(text, 'object->GetProperty((int)NiMaterialProperty_GetType())',
                    'object->NiAVObject::GetProperty((int)NiMaterialProperty_GetType())')
    if path in (interface + 'fopipboymanager.cpp', interface + 'forenderedmenu.cpp',
                interface + 'interfacemanager.cpp', interface + 'menus/mapmenu.cpp',
                SHARED + 'extradataobjects.cpp'):
        prefix = '__cdecl ' if path.endswith(('/interfacemanager.cpp', '/extradataobjects.cpp')) else ''
        text = edit(text, f'unsigned int {prefix}NiShadeProperty_GetType();\n', '')
        if path == interface + 'interfacemanager.cpp':
            text = edit(text, 'int NiShadeProperty_GetType();\n', '')
        text = '#include "fnv_shade_type.h"\n' + text
    if path == 'src/gamebryo2.2/corelibs/nimain/niavobject_od_variant.cpp':
        text = '#include "fnv_shade_type.h"\n' + text
    if path == SHARED + 'bgsdecalmanager.cpp':
        return block(text, 'struct Fake_FUN_004a2020\n', '#include "../../include/BGSTerrainManager.h"', '')
    if path == SHARED + 'bipedanim.cpp':
        return edit(text, 'apLightingProperty->FUN_004a2020(10)',
                    'apLightingProperty->BSShaderProperty::GetFlag(10)')
    if path == 'src/bsshader/bsshaderproperty.cpp':
        return text + '\n#include "fnv_shader_flag.inl"\n'
    if path in ('src/bsshader/bsshaderlightingproperty.cpp', 'src/bsshader/bsshaderpplightingproperty.cpp'):
        text = edit(text, 'struct Fake_FUN_004a2020\n{\n    bool GetFlag(unsigned int) const;\n};\n', '')
        if path.endswith('/bsshaderlightingproperty.cpp'):
            return block(text, '    bool GetFlag(unsigned int index) const\n',
                         '    BSShaderProperty__RenderPassArray* BuildRenderPassList(', '')
        text = edit(text, 'return ((Fake_FUN_004a2020*)this)->GetFlag(n);',
                    'return reinterpret_cast<::BSShaderProperty*>(this)->GetFlag(n);')
        return block(text, '__pragma(comment(\n    linker,\n    "/alternatename:?FUN_004a2020@BSPPL_b68880',
                     '    FUN_00bb4540* BSShaderPPLightingProperty_ClarifyShader(',
                     'struct BSPPL_b68880\n{\n    bool FUN_004a2020(int index)\n    {\n'
                     '        return reinterpret_cast<::BSShaderProperty*>(this)->GetFlag(index);\n    }\n')
    if path == SHARED + 'bgssceneinfo.cpp':
        text = edit(text, 'bool __cdecl TESObjectREFR_HasTimeControllers(StatObject*);\n', '')
        text = edit(text, 'TESObjectREFR_HasTimeControllers(ap3D)',
                    '::TESObjectREFR_HasTimeControllers(reinterpret_cast<::NiAVObject*>(ap3D))')
        text = '#include "fnv_scene_controllers.h"\n' + text
    elif path == SHARED + 'tesobjectcell.cpp':
        text = edit(text, '    bool __cdecl TESObjectREFR_HasTimeControllers(void*);\n', '')
        text = edit(text, 'TESObjectREFR_HasTimeControllers(apRef->v1d0())',
                    '::TESObjectREFR_HasTimeControllers(reinterpret_cast<::NiAVObject*>(apRef->v1d0()))')
        text = '#include "fnv_scene_controllers.h"\n' + text
    if path == 'include/TESObjectREFR.h':
        text = edit(text, '    ExtraRadioData* GetExtraRadioData();',
                    '    void GetMapNameForLocation(::BSStringT<char>&);\n'
                    '    TeleportableReference* GetTeleport();\n'
                    '    TESObjectREFR* GetRandomTeleportMarker();\n'
                    '    NiPoint3 GetDeltaForAngle(float angle);\n'
                    '    const NiPoint3& GetLinkedDoorTeleportPosition();\n'
                    '    const NiPoint3& GetLinkedDoorTeleportRotation();\n'
                    '    void* GetSpace();')
    elif path == 'include/Actor.h':
        text = edit(text, '    void TESObjectREFR_GetDeltaForAngle(NiPoint3&, float);        // 0x00572500\n', '')
    elif path == 'include/TESRecipe.h':
        text = edit(text, '    NiPoint3* TESObjectREFR_GetDeltaForAngle(NiPoint3* point, float value);\n', '')
    elif path == 'include/ExtraDataList.h':
        text = edit(text, '    ExtraRadioData* GetExtraRadioData();',
                    '    TeleportableReference* GetTeleport();\n    TESObjectREFR* GetRandomTeleportMarker();')
    elif path == SHARED + RECORD:
        text = edit(text, '    TESForm* GetTeleportDestinationForm(void);',
                    '    void GetTeleportCellMapName(::BSStringT<char>&);\n    TESForm* GetTeleportDestinationForm(void);')
        text = edit(text, '    DoorCell* DoorTeleportData_GetTeleportCell(void);',
                    '    TESObjectCELL* GetTeleportCell();\n    void* GetTeleportSpace();')
        text += """
static_assert(sizeof(TeleportableReference) == 32);
static_assert(offsetof(TeleportableReference, m_pLinkedDoorReference) == 0);
static_assert(offsetof(TeleportableReference, position) == 4);
static_assert(offsetof(TeleportableReference, rotation) == 16);
static_assert(offsetof(TeleportableReference, cFlags) == 28);
"""
    elif path == 'src/bssystem/console/bscontentpackage_console.cpp':
        text = text[text.index('#include "layout_support.h"'):]
        text = edit(text, 'ExtraRadioData* TESObjectREFR::GetExtraRadioData()', 'TeleportableReference* TESObjectREFR::GetTeleport()')
        text = edit(text, 'return GetExtraData()->GetExtraRadioData();', 'return GetExtraData()->GetTeleport();')
    elif path == SHARED + 'extradatalist.cpp':
        text = block(text, 'struct FUN_0041e220_StandIn : BaseExtraList', 'struct FUN_0041eff0\n',
                     '#include "ExtraRandomTeleportMarker.h"\n'
                     'static_assert(sizeof(ExtraRandomTeleportMarker) == 0x10);\n'
                     'static_assert(offsetof(ExtraRandomTeleportMarker, pTeleportMarker) == 0xC);\n'
                     '// 0041E220: type 3B stores the reference directly, unlike type 2B.\n'
                     'TESObjectREFR* ExtraDataList::GetRandomTeleportMarker()\n'
                     '{\n    auto* extra = static_cast<ExtraRandomTeleportMarker*>(BaseExtraList::GetExtraData(0x3B));\n'
                     '    return extra ? extra->pTeleportMarker : nullptr;\n}\n\n')
        text = block(text, 'struct FUN_00418460_shell : public ExtraDataList', 'struct MapMarkerData;',
                     '#include "ExtraTeleport.h"\n#include "fnv_extra_teleport.inl"\n\n')
    elif path == SHARED + 'tesobjectrefr.cpp':
        return reference(text)
    elif path == SHARED + 'teleportdata.cpp':
        text = edit(text, record_include(), record_include() + '#include "TESObjectCELL.h"\n')
        text = block(text, 'extern const char $SG4382[];', 'struct UnkArg\n',
                     '#include "fnv_teleport_map_name.inl"\n\n')
        text = edit(text, 'DoorCell* TeleportableReference::DoorTeleportData_GetTeleportCell(void)',
                    'TESObjectCELL* TeleportableReference::GetTeleportCell()')
        text = edit(text, 'return (DoorCell*)m_pLinkedDoorReference->GetParentCell();',
                    'return m_pLinkedDoorReference->GetParentCell();')
        text = edit(text, '    DoorCell* cell;', '    TESObjectCELL* cell;')
        text = edit(text, 'cell = DoorTeleportData_GetTeleportCell();', 'cell = GetTeleportCell();')
        text = edit(text, 'cell = (DoorCell*)apDoorRef->GetParentCell();', 'cell = apDoorRef->GetParentCell();')
        text = block(text, 'struct Callee_575ca0\n', 'unsigned int __fastcall _FNV_GetFormID',
                     '// 0043A3F0\nvoid* TeleportableReference::GetTeleportSpace()\n'
                     '{\n    return m_pLinkedDoorReference ? m_pLinkedDoorReference->GetSpace() : nullptr;\n}\n\n')
    elif path == SHARED + 'doorlock.cpp':
        text = block(text, 'struct TeleportableReference\n{', 'struct FUN_00501e80_shell', '')
        text = edit(text, 'struct DoorLockCtorLocals', record_include() + 'struct DoorLockCtorLocals')
        text = edit(text, 'ExtraRadioData* pRadioData;', '::TeleportableReference* teleport;')
        text = edit(text, 'data.pRadioData', 'data.teleport', 3)
        text = edit(text, 'ExtraRadioData* ptel;', '::TeleportableReference* ptel;')
        text = edit(text, '->DoorTeleportData_GetTeleportCell()', '->GetTeleportCell()', 2)
        text = edit(text, '->GetExtraRadioData()', '->GetTeleport()', 2)
    elif path == SHARED + 'pathfinding/teleportdoorsearch.cpp':
        text = edit(text, '#include "teleportdoorsearch_decls.h"',
                    '#include "teleportdoorsearch_decls.h"\n' + record_include('../'))
        text = edit(text, 'reinterpret_cast<ExtraLock*>(a00->GetExtraRadioData())->FUN_0043a320()',
                    'a00->GetTeleport()->GetTeleportWorldspace()', 7)
        text = edit(text, 'a00->GetExtraRadioData()->DoorTeleportData_GetTeleportCell()',
                    'a00->GetTeleport()->GetTeleportCell()', 3)
        text = edit(text, '*reinterpret_cast<NiPoint3*>(\n'
                    '                    reinterpret_cast<QuestDialogueInfo*>(a00->GetExtraRadioData())->GetInfoArray())',
                    'a00->GetTeleport()->position')
    elif path == 'src/staging/blk_00500000_od.cpp':
        # 00519810 checks both existing links before it attempts either
        # allocation. ReferenceGetTeleportData is actually AddTeleport,
        # not the read-only 00568E50 used for the two checks.
        text = block(text, 'class NiPoint3Init : public NiPoint3',
                     '// These nonvirtual helpers', record_include('../fallout_shared/') + '\n')
        text = edit(text, 'extern "C" void ReferenceGetDoorData();\n', '')
        text = edit(text, 'extern "C" void ReferenceGetDoorMarker();\n', '')
        text = edit(text, 'extern "C" void ReferenceGetDoorOffset();\n', '')
        text = edit(text, 'typedef NiPoint3* (__thiscall *GetDoorOffsetFn)(TESObjectREFR*, NiPoint3*, float);\n', '')
        text = edit(text, 'typedef TESObjectREFR* (__thiscall *GetDoorMarkerFn)(TESObjectREFR*);\n', '')
        text = edit(text, 'typedef void* (__thiscall *GetDoorDataFn)(TESObjectREFR*);\n', '')
        text = edit(text, 'extern "C" void ReferenceGetDoorRotation();\n', '')
        text = block(text, 'typedef const NiPoint3& (__thiscall *GetDoorRotationFn)',
                     'float __cdecl BSMAX_00404010(', '\n')
        for side, door in [('A', 'apDoor2'), ('B', 'apDoor1')]:
            text = edit(text, f'reinterpret_cast<GetDoorDataFn>(ReferenceGetDoorData)({door})',
                        door + '->GetTeleport()')
            text = edit(text, f'reinterpret_cast<GetDoorMarkerFn>(ReferenceGetDoorMarker)({door})',
                        door + '->GetRandomTeleportMarker()')
            text = edit(text, f'reinterpret_cast<GetDoorRotationFn>(ReferenceGetDoorRotation)({door})',
                        door + '->GetAngleOnReference()')
            dest = 'pTeleportData' + side + '->'
            # 00537E90, 006F4ED0, 0043A280 write +0, +4, +10h respectively.
            text = edit(text, dest + f'FUN_00537e90({door});', dest + f'm_pLinkedDoorReference = {door};')
            text = edit(text, dest + 'FUN_006f4ed0(', dest + 'position = (', 2)
            text = edit(text, dest + 'SetVec(', dest + 'rotation = (', 2)
            offset = 'kOffset' + ('B' if side == 'A' else 'A')
            text = edit(text, f'float {offset}[3];\n                        '
                        f'reinterpret_cast<GetDoorOffsetFn>(ReferenceGetDoorOffset)({door}, '
                        f'reinterpret_cast<NiPoint3*>({offset}), fPi);',
                        f'NiPoint3 {offset} = {door}->GetDeltaForAngle(fPi);')
            text = edit(text, f'(*reinterpret_cast<NiPoint3*>({offset}))', offset, 2)
            text = edit(text, f'*reinterpret_cast<NiPoint3*>({offset})', offset)
        text = edit(text, 'reinterpret_cast<GetDoorRotationFn>(ReferenceGetDoorRotation)(pMarkerB)',
                    'pMarkerB->GetAngleOnReference()', 2)
        text = edit(text, 'NiPoint3Init(0.0f, 0.0f, ', 'NiPoint3(0.0f, 0.0f, ', 2)
    elif path == 'src/staging/blk_00980000_od.cpp':
        text = edit(text, 'ExtraRadioData* radioData = pRef->GetExtraRadioData();', 'auto* teleport = pRef->GetTeleport();')
        text = edit(text, '!radioData || !reinterpret_cast<GO*>(radioData)->operator unsigned int()',
                    '!teleport || !teleport->m_pLinkedDoorReference')
        text = edit(text, 'reinterpret_cast<GO*>(radioData)->operator unsigned int()',
                    'reinterpret_cast<int>(teleport->m_pLinkedDoorReference)')
        text = record_include('../fallout_shared/') + text
    elif path == AI + 'combat/combatproceduresearch.cpp':
        text = block(text, 'struct S00568fa0\n', 'struct RangeSub\n',
                     record_include('../../../fallout_shared/') +
                     text[text.index('struct SearchRef : S00568fa0'):text.index('struct RangeSub\n')].replace(
                         'struct SearchRef : S00568fa0', 'struct SearchRef'))
        for decl in ('NiPoint3* TESObjectREFR_GetLinkedDoorTeleportRotation()', 'void* TESObjectREFR_GetSpace()',
                     'void* FUN_00568e50()', 'void* DoorTeleportData_GetTeleportSpace()', 'void* FUN_00717e50()'):
            text = edit(text, '    ' + decl + ';\n', '', 2 if 'GetSpace' in decl else 1)
        for obj in ('pObjE0', 'pObj460'):
            cast = f'reinterpret_cast<::TESObjectREFR*>({obj})'
            text = edit(text, f'(void*){obj}->TESObjectREFR_GetLinkedDoorTeleportPosition(), {obj}->TESObjectREFR_GetSpace()',
                        f'&{cast}->GetLinkedDoorTeleportPosition(), {cast}->GetSpace()')
        text = edit(text, '*pObjE0->TESObjectREFR_GetLinkedDoorTeleportRotation()',
                    'reinterpret_cast<::TESObjectREFR*>(pObjE0)->GetLinkedDoorTeleportRotation()')
        text = edit(text, '*reinterpret_cast<SearchRef*>(this->pSearchDoor)->TESObjectREFR_GetLinkedDoorTeleportRotation()',
                    'reinterpret_cast<::TESObjectREFR*>(this->pSearchDoor)->GetLinkedDoorTeleportRotation()')
        text = edit(text, 'SearchRef* p3a0 = (SearchRef*)reinterpret_cast<SearchRef*>(this->pSearchDoor)->FUN_00568e50();',
                    'auto* p3a0 = reinterpret_cast<::TESObjectREFR*>(this->pSearchDoor)->GetTeleport();')
        text = edit(text, 'p3a0->FUN_00717e50(), p3a0->DoorTeleportData_GetTeleportSpace()',
                    '&p3a0->position, p3a0->GetTeleportSpace()')
        text = edit(text, 'actor->TESObjectREFR_GetSpace()', 'reinterpret_cast<::TESObjectREFR*>(actor)->GetSpace()')
        text = edit(text, 'pActor2->TESObjectREFR_GetSpace()', 'reinterpret_cast<::TESObjectREFR*>(pActor2)->GetSpace()', 3)
    elif path == AI + 'fleepackage.cpp':
        text = edit(text, '((ReferenceAccess*)reference)->FUN_00568e50()', 'reinterpret_cast<::TESObjectREFR*>(reference)->GetTeleport()')
        text = edit(text, '((ReferenceAccess*)reference)->TESObjectREFR_GetLinkedDoorTeleportPosition()',
                    'reinterpret_cast<::TESObjectREFR*>(reference)->GetLinkedDoorTeleportPosition()')
    elif path == AI + 'lowprocess.cpp':
        text = edit(text, '#include "../../../include/ExtraLock.h"', record_include('../../fallout_shared/'))
        text = edit(text, 'ExtraLock* data = reinterpret_cast<ExtraLock*>(apRef->GetExtraRadioData());',
                    'auto* data = apRef->GetTeleport();', 2)
        text = edit(text, 'ExtraLock* current = reinterpret_cast<ExtraLock*>(apRef->GetExtraRadioData());',
                    'auto* current = apRef->GetTeleport();')
        text = edit(text, 'data->FUN_0043a320()', 'data->GetTeleportWorldspace()')
    elif path == SHARED + 'package.cpp':
        text = edit(text, 'ptargref->GetExtraRadioData()', 'ptargref->GetTeleport()')
        text = edit(text, '*reinterpret_cast<NiPoint3*>(ptargref->TESObjectREFR_GetLinkedDoorTeleportPosition())',
                    'ptargref->GetLinkedDoorTeleportPosition()')
    elif path in RADIO_LABELS:
        text = edit(text, 'GetExtraRadioData()', 'GetTeleport()', RADIO_LABELS[path])
    return door_record_users(door_consumers(text, path), path)


RADIO_LABELS = {
    AI + 'highprocess.cpp': 6,
    SHARED + 'bgsloadedreferencecollection.cpp': 1,
    SHARED + 'bgsopencloseform.cpp': 1,
}


def high_process(text):
    get = '((Actor*)pTarget)->GetLinkedDoorTeleportPosition()'
    old = 'reinterpret_cast<const FUN_006815c0*>(((Actor*)pTarget)->TESObjectREFR_GetLinkedDoorTeleportPosition())'
    text = edit(text, old + '->SubtractIntoVector(*reinterpret_cast<const FUN_006815c0*>(static_cast<const Actor*>(apActor)->GetPos()))',
                get + ' - *static_cast<const Actor*>(apActor)->GetPos()', 2)
    for name in ('difference', 'difference2'):
        text = edit(text, 'FUN_006815c0 ' + name + ' = ' + get, 'const ::NiPoint3 ' + name + ' = ' + get)
        text = edit(text, name + '.FUN_00457990()', name + '.ComputeMagnitude()')
    text = edit(text, 'FUN_006815c0 kPosition;', '::NiPoint3 kPosition;')
    text = edit(text, '*reinterpret_cast<const FUN_006815c0*>(static_cast<const Actor*>(((Actor*)pTarget))->GetPos())',
                '*static_cast<const Actor*>(((Actor*)pTarget))->GetPos()')
    text = edit(text, '*' + old, get)
    text = edit(text, 'reinterpret_cast<const NiPoint3&>(kPosition), ((Actor*)pTarget)', 'kPosition, ((Actor*)pTarget)')
    text = edit(text, '    NiPoint3* TESObjectREFR_GetLinkedDoorTeleportPosition();\n', '')
    text = edit(text, '((TESObjectREFREx*)this->pTarget)->FUN_00568e50()', 'this->pTarget->GetTeleport()', 2)
    old = '((TESObjectREFREx*)this->pTarget)->TESObjectREFR_GetLinkedDoorTeleportPosition()'
    text = edit(text, '*' + old, 'this->pTarget->GetLinkedDoorTeleportPosition()')
    # 008B3690 forwards a borrowed position. Keep the private pointer ABI.
    text = edit(text, old, 'const_cast<::NiPoint3*>(&this->pTarget->GetLinkedDoorTeleportPosition())')
    return edit(text, '*pTarget->TESObjectREFR_GetLinkedDoorTeleportPosition()',
                'pTarget->GetLinkedDoorTeleportPosition()', 2)


def middle_process(text, variant):
    text = edit(text, '    const NiPoint3& TESObjectREFR_GetLinkedDoorTeleportPosition();\n', '')
    text = edit(text, '    ActPoint* TESObjectREFR_GetLinkedDoorTeleportPosition();\n', '')
    ref = 'reinterpret_cast<::TESObjectREFR*>(pTarget)'
    text = edit(text, 'pTarget->FUN_00568e50()', ref + '->GetTeleport()', 2)
    read = 'fnvDoorPoint<ActPoint>(' + ref + '->GetLinkedDoorTeleportPosition())'
    old = 'pTarget->TESObjectREFR_GetLinkedDoorTeleportPosition()'
    text = edit(text, '*' + old, read)
    text = edit(text, old + '->SubtractIntoVector', read + '.SubtractIntoVector')
    if variant:
        return text
    text = edit(text, '((ActivationReference*)pTarget)->FUN_00568e50()', ref + '->GetTeleport()', 2)
    text = edit(text, '((ActivationReference*)pTarget)->TESObjectREFR_GetLinkedDoorTeleportPosition()',
                ref + '->GetLinkedDoorTeleportPosition()', 2)
    # 0091F6C0: Position precedes the no-argument getter. The result is
    # the subtraction receiver; only the subtraction has an output buffer.
    text = edit(text, '    NiPoint3* TESObjectREFR_GetLinkedDoorTeleportPosition(void*, const NiPoint3*);\n'
                '    NiPoint3* Relative(int, int);\n', '')
    text = edit(text, 'typedef bool(__thiscall* TransferShort)(Proc*, Actor*, NiPoint3);\n', '')
    text = edit(text, 'int interacting = component40->FUN_00568e50();',
                'auto* door = reinterpret_cast<::TESObjectREFR*>(component40);\n        auto* interacting = door->GetTeleport();')
    text = edit(text, 'int nextState = component40->FUN_00568e50();', 'auto* nextState = door->GetTeleport();')
    text = block(text, 'PointStorage local;\n            component40->TESObjectREFR_GetLinkedDoorTeleportPosition',
                 ' <= DAT_0102e430)',
                 'const auto* actorPos = ((ActorAdapter*)apActor)->Position();\n'
                 '            const ::NiPoint3 local = door->GetLinkedDoorTeleportPosition() - *actorPos;\n'
                 '            if (local.ComputeMagnitude()')
    # 0091F8D8: slot 824 takes both cell and world after the by-value point.
    return block(text, 'if (!((TransferShort)vtable[0x824 / 4])(', '\n                        return;',
                 'const int world = component40->TESObjectREFR_GetWorldSpace();\n'
                 '                    const int cell = component40->FUN_008d6f30();\n'
                 '                    const auto& dest = door->GetLinkedDoorTeleportPosition();\n'
                 '                    if (!((Transfer)vtable[0x824 / 4])(this, apActor, dest, cell, world))')


def path_builder(text):
    text = block(text, 'struct S00568fa0\n', 'struct Mid\n', '')
    text = edit(text, '((S006dd460*)((char*)this + 4))->FUN_006dd460((*(S00568fa0**)((char*)this + 0x38))->TESObjectREFR_GetLinkedDoorTeleportPosition());',
                'auto* door = reinterpret_cast<::TESObjectREFR*>(aiValue);\n'
                '    auto* location = reinterpret_cast<::PathingLocation*>((char*)this + 4);\n'
                '    location->SetLocationSimple(const_cast<::NiPoint3*>(&door->GetLinkedDoorTeleportPosition()));')
    text = edit(text, '    RoutePoint& TESObjectREFR_GetLinkedDoorTeleportPosition();\n', '')
    return edit(text, 'portalRes->TESObjectREFR_GetLinkedDoorTeleportPosition()',
                'fnvDoorPoint<RoutePoint>(reinterpret_cast<::TESObjectREFR*>(portalRes)->GetLinkedDoorTeleportPosition())', 2)


def door_consumers(text, path):
    middle = AI + 'middlehighprocess.cpp'
    variant = AI + 'middlehighprocess_gs_nogs_rtm_variant.cpp'
    if path == AI + 'highprocess.cpp':
        return high_process(text)
    if path in (middle, variant):
        text = middle_process(text, path == variant)
    elif path == SHARED + 'pathfinding/pathbuilder.cpp':
        text = path_builder(text)
    elif path == SHARED + 'tesscriptfunctions.cpp':
        text = edit(text, 'class S00568fa0 { public: int TESObjectREFR_GetLinkedDoorTeleportPosition(); };\n', '')
        return edit(text, '*(NiPoint3*)((S00568fa0*)aBId.m_10.GetAt(aD1x).m_00)->TESObjectREFR_GetLinkedDoorTeleportPosition()',
                    'reinterpret_cast<::TESObjectREFR*>(aBId.m_10.GetAt(aD1x).m_00)->GetLinkedDoorTeleportPosition()')
    elif path == 'src/staging/blk_006c0000_od.cpp':
        text = block(text, 'struct PathDoorView\n', 'struct DoorStep\n',
                     '#include "fnv_door_point.h"\nstruct PathDoorView;\n')
        for door in ('dataB.doors.GetFirst()->door', 'dataB.doors.GetElementAddress16(i + 1).door'):
            text = edit(text, '*' + door + '->TESObjectREFR_GetLinkedDoorTeleportPosition()',
                        'fnvDoorPoint<PodPoint3>(reinterpret_cast<::TESObjectREFR*>(' + door + ')->GetLinkedDoorTeleportPosition())')
        return text
    else:
        return text
    return '#include "TESObjectREFR.h"\n#include "fnv_door_point.h"\n' + text


def door_record_users(text, path):
    if path == AI + 'highprocess.cpp':
        text = edit(text, 'FollowVec prediction;\n                '
                    'targetRef4->TESObjectREFR_GetDeltaForAngle(*(NiPoint3*)&prediction, predictionTime);',
                    'FollowVec prediction = fnvDoorPoint<FollowVec>(targetRef4->GetDeltaForAngle(predictionTime));')
        # 008DDDF0 tests the *source* record only; do not substitute the
        # zero-fallback getter or cache the far side across other calls.
        text = edit(text, 'struct FleeHandle120;\n', '')
        text = block(text, 'struct FleeHandle120 {', 'struct Request120;', '')
        text = edit(text, 'FleeHandle120* handle32 = (FleeHandle120*)destination12->FUN_00568e50();',
                    'auto* handle32 = destination12->GetTeleport();')
        point = 'handle32->m_pLinkedDoorReference->GetTeleport()->position'
        old = 'handle32->Modelloader_GetReferencedThis()->FUN_00568e50()->FUN_00717e50()'
        text = edit(text, 'squared39 = (' + old + ' - (*(const V120*)((const MobileObject*)actor)->GetPos())).FUN_00457990();',
                    '{\n                    const ::NiPoint3 delta = ' + point + ' - *static_cast<const ::MobileObject*>(actor)->GetPos();\n'
                    '                    squared39 = delta.ComputeMagnitude();\n                }')
        text = edit(text, 'Target120(' + old + ', destination12)',
                    'Target120(fnvDoorPoint<V120>(' + point + '), destination12)')
        text = edit(text, '!reference28->FUN_00568e50()', '!reference28->GetTeleport()')
        return record_include('../../fallout_shared/') + '#include "fnv_door_point.h"\n' + text
    if path == AI + 'processlists.cpp':
        text = block(text, 'struct Z9715\n', 'struct Obj9715 : Mob9715', '')
        text = edit(text, '    Z9715* FUN_00568e50();\n', '')
        text = edit(text, 'Z9715* obj48 = nodeVal->FUN_00568e50();',
                    'auto* obj48 = reinterpret_cast<::TESObjectREFR*>(nodeVal)->GetTeleport();')
        text = edit(text, 'obj4c = obj48->Modelloader_GetReferencedThis();',
                    'obj4c = reinterpret_cast<W9715*>(obj48->m_pLinkedDoorReference);')
        return record_include('../../fallout_shared/') + text
    if path == SHARED + 'pathfinding/pathbuilder.cpp':
        text = block(text, 'struct RouteCell\n', 'struct RouteInfos\n', 'struct RoutePortal;\n')
        text = edit(text, 'portalRes->FUN_00568e50()->FUN_00717e50()',
                    'fnvDoorPoint<RoutePoint>(reinterpret_cast<::TESObjectREFR*>(portalRes)->GetTeleport()->position)', 2)
        return record_include('../') + text
    if path == SHARED + 'doorlock.cpp':
        text = block(text, 'struct Position\n{\n    NiPoint3& FUN_00717e50();', 'struct Location\n', 'struct Door;\n')
        return edit(text, 'doors.FUN_00877a30(i)->FUN_00568e50()->FUN_00717e50()',
                    'reinterpret_cast<::TESObjectREFR*>(doors.FUN_00877a30(i))->GetTeleport()->position')
    if path == SHARED + 'tesscriptfunctions.cpp':
        text = edit(text, '    ExtraLock* FindExtraLock();\n', '')
        text = edit(text, 'ExtraLock* pExtra = apRefObject->FindExtraLock();',
                    'auto* pExtra = apRefObject->GetTeleport();')
        text = edit(text, 'struct UnlockDoorAccess { void SetConnectedCellsPublic(TESObjectREFR*, bool); };\n', '')
        text = edit(text, '    UnlockDoorAccess* FUN_00568e50();\n', '')
        text = edit(text, 'UnlockDoorAccess* ptel = ((UnlockRefAccess*)apRefObject)->FUN_00568e50();',
                    'auto* ptel = apRefObject->GetTeleport();')
        text = edit(text, 'class S00568e50 { public: int FUN_00568e50();', 'class S00568e50 { public:')
        text = edit(text, 'int aux3 = ((S00568e50*)refr6)->FUN_00568e50();', 'auto* aux3 = refr6->GetTeleport();')
        text = edit(text, '((S59450*)aux3)->Modelloader_GetReferencedThis()', 'aux3->m_pLinkedDoorReference', 2)
        return record_include() + text
    if path == 'src/fallout/interface/menus/mapmenu.cpp':
        text = block(text, 'struct DoorInfoView\n', 'struct MarkerRefView : TESObjectREFR', '')
        text = edit(text, '    DoorInfoView* FUN_00568e50();\n', '')
        text = edit(text, 'DoorInfoView* f = e->FUN_00568e50();', 'auto* f = e->GetTeleport();')
        text = edit(text, 'f->SetString(locationName);', 'f->GetTeleportCellMapName(locationName);')
        text = block(text, 'struct TargetPtr\n', 'struct HitList\n', 'struct SearchHit;\n')
        text = block(text, 'struct RefHandle053\n', '    bool TESObjectREFR_GetInterior();',
                     'struct Ref053 : TESObjectREFR\n{\n')
        old = '->FUN_00568e50()->Modelloader_GetReferencedThis()'
        hit = '*results.hits.BSSimpleArray_TeleportLink_1024_GetLast()'
        text = edit(text, '(' + hit + ')' + old,
                    'reinterpret_cast<Reference*>(reinterpret_cast<::TESObjectREFR*>(' + hit + ')->GetTeleport()->m_pLinkedDoorReference)')
        text = edit(text, old, '->GetTeleport()->m_pLinkedDoorReference', 5)
        return record_include('../../../fallout_shared/') + text
    return text
