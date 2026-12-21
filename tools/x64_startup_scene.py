"""Port the scene graph and its startup camera handoff without retail object offsets."""

import re
from pathlib import Path


def port_scene_entry(prefix, body):
    for decl in ('    int FUN_006629f0();', '    void TESMain_InitSceneGraph();',
                 'int __cdecl FUN_006629f0(...);', 'int __cdecl TESMain_InitSceneGraph(...);',
                 'int __cdecl BSFaceGenManager_SetWorldCamera(...);', 'int __cdecl BSTreeManager_SetCamera(...);'):
        prefix = prefix.replace(decl + '\n', '')
    prefix = prefix.replace('extern Receiver86 g_011deb30;\n', '')
    body = body.replace('g_011deb30.Modelloader_GetReferencedThis()', 'FnvStartup::MainHasBackgroundSceneReference()')
    body = body.replace('((Receiver86*)_DAT_011dea0c)->TESMain_InitSceneGraph();',
                        'FnvStartup::InitializeMainScene(_DAT_011dea0c);')
    body = body.replace('FnvStartup::InitWorld(_DAT_011dea0c, Main_GetWorldSceneGraph());',
                        'FnvStartup::InitWorld(_DAT_011dea0c, FnvStartup::WorldScene());')
    body = body.replace('BSFaceGenManager_SetWorldCamera(((Receiver86*)Main_GetWorldSceneGraph())->FUN_006629f0());\n'
                        '                BSTreeManager_SetCamera(((Receiver86*)Main_GetWorldSceneGraph())->FUN_006629f0());',
                        'FnvStartup::PublishWorldCamera();')
    return prefix, body


SCENE_SETTINGS = {
    '01203120', '0120312c', '01203138', '01203144', '01203150', '0120315c', '01203168', '01203174',
    '01203188', '01203194', '012031a0', '012031ac',
}


def native_scene_refcounts(source):
    # Both units' 32-bit atomic operations are counters, not pointers. Do not
    # globally replace InterlockedCompareExchange on legacy lock-free pointers.
    source = re.sub(r'^(?:extern "C" )?__declspec\(dllimport\) long __stdcall '
                    r'Interlocked(?:Increment|Decrement)\([^;\n]*\);\n', '', source, flags=re.M)
    for alias, function in re.findall(r'^\s*long\(__stdcall \* (\w+)\)\(volatile long\*\) = '
                                      r'(Interlocked(?:Increment|Decrement));$', source, flags=re.M):
        source = re.sub(r'^[ \t]*long\(__stdcall \* ' + alias + r'\)\(volatile long\*\) = ' + function + r';\n',
                        '', source, flags=re.M)
        source = re.sub(r'\b' + alias + r'(?=\()', function, source)
    return re.sub(r'(?<!\w)Interlocked(Increment|Decrement)(?=\()', r'_Interlocked\1', source)


def port_scene_names(source, path):
    if path == 'src/generated/global_object_initializers_o2.cpp':
        # Typed scene and shader descriptors already supply these initializers.
        return re.sub(r'(?m)^GlobalObjectO2_00a7b610 (?:g_011f(?:49e4|4420|5ae0|a010|a560|5f74|6058|6060)'
                      r'|g_011f(?:49d8|4a20|4a40|4acc|5b24|5b2c|5b70|5f64)|NiLines_ms_RTTI|g_012024(?:b8|c0)'
                      r'|g_011f(?:4884|5b90|4a88|4a70)'
                      r'|g_011f(?:36b4|36bc|36e4|36ec|3714|3740|4200)|NiGeomMorpherController_ms_RTTI|g_012683f4'
                      r'|BSShaderAccumulator_ms_RTTI'
                      r'|g_01200464|g_012007b0|BSShaderBloodSplatterProperty_ms_RTTI'
                      r'|BSShaderNoLightingProperty_ms_RTTI|ParticleShaderProperty_ms_RTTI'
                      r'|SpeedTreeBillboardShaderProperty_ms_RTTI)\([^\n]*\);\n', '', source)
    if path.endswith('/actor_rtm_variant.cpp'):
        source = re.sub(r'(?m)^const char\* __cdecl FixedStrings_QBip01(Yaw|Pitch)\(\);\n', '', source)
        source = source.replace('NiAVObject* __cdecl BSUtilities_GetObjectByName_004ade00(NiNode* apScene, const char* apName);', '')
        return '#include "fnv_scene_names.h"\n' + source.replace(
            'BSUtilities_GetObjectByName_004ade00(pFaceRoot, FixedStrings_QBip01',
            'FnvFindSceneObject<NiAVObject>(pFaceRoot, FixedStrings_QBip01')
    if path.endswith('/bgsdehydration.cpp'):
        source = source.replace('struct FixedName;\n', '').replace('const FixedName& FixedStrings_QAttachSound();', '')
        return '#include "fnv_scene_names.h"\n' + source.replace('virtual PositionOwner* Find(const FixedName&);',
                                                               'virtual PositionOwner* Find(const ::NiFixedString&);')
    if path.endswith('/explosion_o2_variant_od_noo2_variant.cpp'):
        source = source.replace('FixedStr* __cdecl FixedStrings_QSpecialIdle_AreaEffect();', '')
        return '#include "fnv_scene_names.h"\n' + source.replace(
            '(Seq*)manager->NiControllerManager_GetSequenceByName(FixedStrings_QSpecialIdle_AreaEffect())',
            'reinterpret_cast<Seq*>(FnvFindSequence(manager, *FixedStrings_QSpecialIdle_AreaEffect()))')
    if path == 'src/staging/blk_00c40000_od.cpp':
        start = source.index('class FUN_00c4b470_owner {')
        return source[:start] + source[source.index('extern double DAT_01012060;', start):]
    if path == 'src/fallout_shared/bipedanim.cpp':
        start = source.index('void __cdecl BSUtilities_GetObjectByName_00c4b470(int, int, int);')
        end = source.index('\n}', source.index('void __cdecl BSUtilities_GetObjectByName_004ade00(', start))
        return source[:start] + '#include "fnv_scene_names.h"' + source[end + 2:]
    if path == 'src/fallout_shared/tesobjectrefr.cpp':
        start = source.index('namespace fnv_0047a520 {')
        end = source.index('}  // namespace fnv_0047a520', start) + len('}  // namespace fnv_0047a520')
        source = source[:start] + source[end:]
        source = source.replace('NiAVObject* __cdecl BSUtilities_GetObjectByName_00c4b470(NiAVObject*, NiFixedString*, bool);', '')
        return '#include "fnv_scene_names.h"\n' + source.replace(
            'return BSUtilities_GetObjectByName_00c4b470(apRoot, apSearch, true);',
            'return apSearch ? ::BSUtilities_GetObjectByName_00c4b470(apRoot, *apSearch, true) : nullptr;')
    return source


def port_player_nodes(source):
    # These are four cached, non-owning model objects, not separate variables
    # in each reconstructed function's namespace.
    source = source.replace('extern Obj117 *DAT_011e07d0, *DAT_011e07d4, *DAT_011e07d8;', '')
    source = re.sub(r'(?m)^extern (?:Node|void|NiCamera|ViewNode)\* DAT_011e07(?:cc|d[048]);\n', '', source)
    source = source.replace('DAT_011e07cc->SetRotation(&result3);',
                            'reinterpret_cast<ViewNode*>(DAT_011e07cc)->SetRotation(&result3);')
    source = source.replace('virtual Node* Find(const char*);', 'virtual ::NiAVObject* Find(const ::NiFixedString&);')
    source = source.replace('virtual int v9c(int);', 'virtual ::NiAVObject* v9c(const ::NiFixedString&);')
    source = source.replace('extern int DAT_011e07d4;', '')
    source = source.replace('cameraHeight = DAT_011e07d0->NiAVObject_GetWorldTranslate()->z;',
                            'cameraHeight = DAT_011e07d0 ? DAT_011e07d0->m_kWorld.m_Translate.z : 0.0f;')
    source = source.replace('            DAT_011e07d0 = 0;', '            DAT_011e07cc = nullptr;\n            DAT_011e07d0 = 0;')
    first = source.index('namespace fnv_0094ae40 {')
    last = source.index('}  // namespace fnv_0094ae40', first)
    before, update, after = source[:first], source[first:last], source[last:]
    for suffix, name in [('cc', 'looking'), ('d0', 'first'), ('d4', 'third'), ('d8', 'skeleton')]:
        old, new = 'DAT_011e07' + suffix, '::FnvPlayerNodes::' + name
        before = before.replace(old, new)
        update = update.replace(old, 'reinterpret_cast<Obj117*>(' + new + ')')
        after = after.replace(old, new)
    return before + update + after


def port_fixed_string_callers(source, path):
    # These are file-local reconstructions of global PC getters. Drop only
    # the forward declarations, keeping the matched getter bodies in place.
    if path.rsplit('/', 1)[-1] not in {
        'actor.cpp', 'playercharacter.cpp', 'middlehighprocess.cpp', 'magicballprojectile.cpp',
        'tesconditionfunctions.cpp', 'inventorychanges.cpp', 'testerrainlodmanager.cpp',
        'teslight.cpp', 'bgsdecalmanager.cpp', 'bstempeffectsimpledecal.cpp',
        'missileprojectile.cpp', 'missileprojectile_o2_variant_od_oy_noo2_variant.cpp',
    }:
        return source
    names = (r'FixedStrings_(?:QWeapon|QBip01(?:Head|Neck|Spine1?|Yaw)|QRaceHead(?:Biped|Skinned)|'
             r'QHeadAnims|QMagicNode|GetGrass|GetDecal|GetBip|GetBip01Looking|GetCamera1st|'
             r'GetAttachLight|QSkinnedDecalNode|QPinnedLimb)')
    source = re.sub(r'(?m)^(?:extern )?(?:const )?(?:::)?(?:NiFixedString|FixedName|CStringProvider|int|char|void)'
                    r'[*&]? (?:__cdecl )?' + names + r'\((?:void)?\);\n', '', source)
    if path.endswith('/testerrainlodmanager.cpp'):
        source = source.replace('struct FixedName;\n', '').replace('virtual TerrainNode* Find(FixedName*);',
                                                                  'virtual TerrainNode* Find(::NiFixedString*);')
        source = source.replace('    void AssignFixedString(FixedName*);\n', '')
        source = source.replace('DAT_011ca438->AssignFixedString(FixedStrings_GetGrass());',
                                'FnvSetSceneName(DAT_011ca438, *FixedStrings_GetGrass());')
    if path.endswith('/bgsdecalmanager.cpp'):
        source = source.replace('arDecalData->skin->AssignFixedString(FixedStrings_QSkinnedDecalNode());',
                                'FnvSetSceneName(arDecalData->skin, FixedStrings_QSkinnedDecalNode());')
    if path.endswith('/missileprojectile_o2_variant_od_oy_noo2_variant.cpp'):
        source = source.replace('p60->AssignFixedString(fnv_009b90b0::FixedStrings_QPinnedLimb());',
                                'FnvSetSceneName(p60, FixedStrings_QPinnedLimb());')
    if path.endswith('/magicballprojectile.cpp'):
        source = source.replace('pkCtrl->NiControllerManager_GetSequenceByName(FixedStrings_QTalking())',
                                'reinterpret_cast<Sub*>(FnvFindSequence(pkCtrl, FixedStrings_QTalking()))')
    if path.endswith('/actor.cpp'):
        source = source.replace('int BSUtilities_GetObjectByName_004ade00(int apScene, int apName);', '')
        source = source.replace('unsigned long pObj3D6;', '::NiAVObject* pObj3D6;')
        source = source.replace('BSUtilities_GetObjectByName_004ade00((int)apObject, (int)FixedStrings_QBip01Yaw())',
                                'FnvFindSceneObject<::NiAVObject>(apObject, FixedStrings_QBip01Yaw())')
        source = re.sub(r'(?m)^(?:extern )?(?:FaceRoot|ObjectView)\* (?:__cdecl )?'
                        r'BSUtilities_GetObjectByName_004ade00\((?:ObjectView|void)\*, void\*\);\n', '', source)
        source = source.replace('BSUtilities_GetObjectByName_004ade00(scene, FixedStrings_Q',
                                'FnvFindSceneObject<FaceRoot>(scene, FixedStrings_Q')
        source = re.sub(r'BSUtilities_GetObjectByName_004ade00\((\(\((?:NodeView|RefVirtual)\*\)this\)->'
                        r'(?:GetNode|Node)\(\), FixedStrings_QBip01Head\(\))\)', r'FnvFindSceneObject<ObjectView>(\1)', source)
    if path.endswith('/middlehighprocess.cpp'):
        source = source.replace('Node* __cdecl BSUtilities_GetObjectByName_004ade00(Node*, NiFixedString*);', '')
        source = source.replace('    Node* TESObjectREFR_GetActorBone_00571530(Node*, const char*);\n', '')
        source = source.replace('apActor->TESObjectREFR_GetActorBone_00571530(', 'FnvFindSceneObject<Node>(')
        source = source.replace('BSUtilities_GetObjectByName_004ade00(root, FixedStrings_',
                                'FnvFindSceneObject<Node>(root, FixedStrings_')
    if path.endswith('/tesconditionfunctions.cpp'):
        # GetActorBone forwards directly to 00c4b470 with searchGraph=true.
        start = source.index('namespace fnv_005a0710 {')
        end = source.index('namespace fnv_005a09b0 {', start)
        # Both tests call 0043fcd0 (TESObjectREFR::Get3D), not the form-type getter.
        block = re.sub(r'(?:class P09H|struct P09H : Actor)\n\{\n(?:  public:\n)?    (?:NiAVObject\*|int) GetReferenceType\(\);\n\};\n',
                       '', source[start:end])
        block = re.sub(r'reinterpret_cast<P09H\*>\((?:pactor|p3d)\)->GetReferenceType\(\)', 'apRefObject->Get3D()', block)
        block = block.replace('    int pactor;', '    NiAVObject* pactor;')
        block = re.sub(r'struct FUN_00571550_shell(?: : Actor)?\n\{\n    Model\* TESObjectREFR_GetActorBone_00571530\([^\n]*\n\};\n', '', block)
        block = block.replace('reinterpret_cast<FUN_00571550_shell*>(pactor)->TESObjectREFR_GetActorBone_00571530(proot, FixedStrings_QBip01Spine())',
                              'FnvFindSceneObject<NiAVObject>(proot, FixedStrings_QBip01Spine())')
        block = block.replace('reinterpret_cast<NiAVObject*>(\n            reinterpret_cast<FUN_00571550_shell*>(p3d)->TESObjectREFR_GetActorBone_00571530(pactor, reinterpret_cast<int>(FixedStrings_QBip01Spine())))',
                              'FnvFindSceneObject<NiAVObject>(pactor, FixedStrings_QBip01Spine())')
        source = source[:start] + block + source[end:]
    return '#include "fnv_scene_names.h"\n' + source


def port_fixed_strings(source, path):
    source = port_scene_names(source, path)
    source = port_fixed_string_callers(source, path)
    # Only the PC FixedStrings slots from 004b7920, not similarly named
    # settings or global declarations in unrelated units.
    if path == 'src/fallout_shared/globalfunc.cpp':
        rows = re.findall(r'^    (DAT_011c\w+) = new NiFixedString\(("[^"]+")\);$', source, re.M)
        catalog = Path(__file__).with_name('x64') / 'fnv_fixed_strings.inl'
        if len(rows) != 54 or rows != re.findall(r'^FNV_FIXED_STRING\((\w+), ("[^"]+")\)$',
                                                  catalog.read_text(encoding='ascii'), re.M):
            raise ValueError('PC fixed string catalog no longer matches GlobalFunc')
        first = source.index('extern NiFixedString* DAT_011c61a4;')
        last = source.index('extern NiFixedString* DAT_011c6278;', first) + len('extern NiFixedString* DAT_011c6278;')
        source = source[:first] + '#include "fnv_native_fixed_strings.inl"' + source[last:]
        for function in ('void BipedNodeNames::FixedStrings_InitSDM()', 'void __cdecl FreeNiNodeBlocks()'):
            start = source.index(function + '\n{')
            source = source[:start] + source[source.index('\n}', start) + 2:]
        return source
    if not re.search(r'DAT_011c(?:61[a-f][048c]|62[0-7][048c])\b|FixedStrings_', source):
        return source

    if path == 'src/fallout/ai/actor.cpp':
        source = source.replace('::NiAVObject* __cdecl BSUtilities_GetObjectByName_004ade00(NiNode*, int*);', '')
        source = source.replace('::NiAVObject* BSUtilities_GetObjectByName_004ade00(::NiAVObject*, int*);', '')
        source = re.sub(r'BSUtilities_GetObjectByName_004ade00\((pSortAdjustNode|root), FixedStrings_QWeapon\(\)\)',
                        r'::BSUtilities_GetObjectByName_004ade00(\1, *::FixedStrings_QWeapon())', source)
        for address in ('6234', '6244'):
            source = source.replace('::NiFixedString* DAT_011c' + address + ';',
                                    'extern ::NiFixedString* DAT_011c' + address + ';')

    if path.endswith('/blk_00920000_od.cpp'):
        source = source.replace('namespace fnv_00935ef0 {', '').replace('}  // namespace fnv_00935ef0', '')
    if path.endswith('/playercharacter.cpp'):
        source = port_player_nodes(source)
    if path.endswith('/teslight.cpp'):
        source = source.replace('virtual Extra* GetExtra(const char*);', 'virtual Extra* GetExtra(const ::NiFixedString&);')
    if 'FixedStrings_QPinnedLimb' in source:
        source = source.replace('    using fnv_009ba660::FixedStrings_QPinnedLimb;\n', '')
        source = source.replace('virtual Obj_b9999* v39(int);', 'virtual Obj_b9999* v39(const ::NiFixedString&);')
        source = source.replace('virtual MissileNode* Find(int);', 'virtual MissileNode* Find(const ::NiFixedString&);')

    # A PC getter loads the address of the NiFixedString, not
    # its character buffer. Keep the reference ABI at its callers too.
    slots = r'DAT_011c(?:61[a-f][048c]|62[0-7][048c])'
    source = re.sub(r'(?m)^(?:extern (?:"C" )?)?(?:(?:unsigned )?int\*?|void\*|NiFixedString\*) ('
                    + slots + r');$', r'extern ::NiFixedString* \1;', source)
    getters = (r'FixedStrings_(?:GetBip|GetBip01Looking|GetCamera1st|Get_Camera3rd|QDecalNode|QSkinnedDecalNode|'
               r'GetArrowQuiver|GetAttachLight|QTalking|QPinnedLimb)')
    source = re.sub(r'(?m)^(?:int|unsigned int|const char\*|void\*|CStringProvider\*) (?:__cdecl )?('
                    + getters + r'\(\))', r'const ::NiFixedString& \1', source)
    source = re.sub(r'(?m)^(const ::NiFixedString& ' + getters + r'\(\)\n\{\n    return )(' + slots + r');',
                    r'\1*\2;', source)
    source = re.sub(r'(?m)^(?:int\*?|void\*) (?:__cdecl )?'
                    r'((?:FixedStrings_QWeapon|Object_GetDAT_011c623c_00951920|get_g_LaserSight)\(\))',
                    r'::NiFixedString* \1', source)
    if '::NiFixedString' in source:
        source = 'class NiFixedString;\n' + source
    return source


def port_scene(source, path):
    if path == 'include/NiGlobalStringTable.h':
        # Windows headers may already map the Win32 names to cdecl intrinsics.
        # Redeclaring them as stdcall imports conflicts on x86.
        source = re.sub(r'(?m)^(extern "C" __declspec\(dllimport\) long __stdcall (Interlocked(?:Increment|Decrement))\(.*?\);)$',
                        r'#ifndef \2\n\1\n#endif', source)
        return source.replace('    InterlockedIncrement(', '    _InterlockedIncrement(').replace(
            '    InterlockedDecrement(', '    _InterlockedDecrement(')
    if path == 'include/BSSceneGraph.h':
        return '''#pragma once
#include "NiNode.h"
#include <memory>

class BSShaderAccumulator;
class BSCullingProcess;
class NiCamera;

class BSSceneGraph : public NiNode
{
public:
    BSSceneGraph(const char* name, bool menuSceneGraph, NiCamera* camera);
    ~BSSceneGraph() override;
    const NiRTTI* GetRTTI() const override;
    virtual float GetFarDistance();
    virtual void SetViewDistanceBasedOnFrameRate(float seconds);

    NiCamera* GetCamera();
    NiNode* GetCameraRoot();
    BSCullingProcess* GetCullingProcess() const;
    void SetCameraScene();
    void SetCameraFOV(float degrees, bool force, NiCamera* camera, bool setLODMult);
    void UpdateCameraFOV();
    float GetCameraFOV() const noexcept { return cameraFov; }
    static const NiRTTI ms_kRTTI;

protected:
    // The original fields following NiNode at AC, B0, B4, B8, BC.
    NiPointer<NiCamera> camera;
    void* extraSceneData = nullptr;
    std::unique_ptr<BSCullingProcess> culler;
    bool menuSceneGraph;
    float cameraFov = 0.0f;
};
'''
    if path == 'include/SceneGraph.h':
        return source.replace('    NiCamera* GetCamera();',
                              '    NiCamera* GetCamera();\n    float GetFarDistance() override;').replace('    char _pad_ac[0x14];', '')
    if path == 'src/gamebryo2.2/corelibs/nimain/niavobject.cpp':
        return native_scene_refcounts(source) + '\n#include "fnv_native_avobject.inl"\n'
    if path == 'src/gamebryo2.2/corelibs/nimain/nicullingprocess.cpp':
        return '#include "NiCullingProcess.h"\n' + source + '''
NiCullingProcess::NiCullingProcess(NiVisibleArray* visible)
    : m_bUseVirtualAppend(false), m_pkVisibleSet(visible), m_pkCamera(nullptr), m_kFrustum{}, m_kPlanes{}
{
    m_kPlanes.m_uiActivePlaneMask = 0x3f;
}
'''
    if path == 'src/fallout/misc/scenegraph.cpp':
        return '#include "fnv_native_scene.inl"\n'
    if path == 'src/fallout/misc/main.h':
        return source.replace('template <> NiPointer<SceneGraph>& NiPointer<SceneGraph>::operator=(SceneGraph* object);', '')
    if path == 'src/generated/setting_eh_initializers.cpp':
        for addr in SCENE_SETTINGS:
            source = re.sub(r'^Setting_\w+ g_' + addr + r'\([^\n]*\);\n', '', source, flags=re.M)
        return source
    if path == 'src/generated/global_object_initializers.cpp':
        return re.sub(r'^GlobalObject_\w+ g_(?:011deb30|011deb7c|011dee84|011df0c0)\([^\n]*\);\n', '', source, flags=re.M)
    if path == 'src/fallout_shared/tes.cpp':
        a = source.index('struct Flt\n{\n    operator unsigned int(void) const;')
        b = source.index('\n\nvoid TESObjectREFR_AddMasterParticleAddonNodes', a)
        return '#include "fnv_startup_scene.h"\n' + source[:a] + '''SceneGraph* Main_GetWorldSceneGraph()
{
    return FnvStartup::WorldScene();
}
''' + source[b:]
    if path == 'src/fallout_shared/tesobjectcell.cpp':
        return '#include "fnv_startup_scene.h"\n' + source.replace('extern unsigned int DAT_011d5c44;', 'extern NiCamera* DAT_011d5c44;').replace(
            'unsigned int BSTreeManager_GetCamera()', 'extern "C" NiCamera* BSTreeManager_GetCamera()')
    if path.startswith('src/fallout_shared/speedtree/bstreenode') and path.endswith('.cpp'):
        return source.replace('extern "C" unsigned int __cdecl BSTreeManager_GetCamera();',
                              'class NiCamera;\nextern "C" NiCamera* BSTreeManager_GetCamera();')
    if path == 'src/fallout_shared/tesobjectcell_rtti_variant.cpp':
        return source.replace('unsigned int BSTreeManager_GetCamera();',
                              'class NiCamera;\nextern "C" NiCamera* BSTreeManager_GetCamera();').replace(
            'NodeInFrustum(NodeView* pkNode, unsigned int uiCamera)', 'NodeInFrustum(NodeView* pkNode, NiCamera* camera)')
    if path == 'src/gamebryo2.2/corelibs/nimain/niglobalstringtable.cpp':
        a = source.index('char* NiGlobalStringTable::AddString(const char* s)')
        b = source.index('#pragma optimize("", off)', a)
        return '#include <cstring>\n#include <mutex>\n#include <new>\n#include <vector>\n' + source[:a] + (
            '#include "fnv_native_string_table.inl"\n' + source[b:])
    if path == 'src/gamebryo2.2/corelibs/nimain/niglobalstringtable_o2_variant.cpp':
        return source[:source.index('struct P03MM')]
    if path == 'src/gamebryo2.2/corelibs/nimain/ninode.cpp':
        source = source.replace('inline void* operator new(size_t, void* memory)\n{\n    return memory;\n}\n', '')
        return '#include <new>\n' + native_scene_refcounts(source) + '\n#include "fnv_native_node.inl"\n'
    if path == 'src/fallout_shared/bgsdecalmanager.cpp':
        return '#include "BSShaderAccumulator.h"\n#include "BSCullingProcess.h"\n' + source + '''
BSCullingProcess::BSCullingProcess(NiVisibleArray* visible) : NiCullingProcess(visible), m_acRendererDataA(nullptr)
{
    unk90 = 0;
    unkBc = 0;
    unkC0 = 0;
}

BSCullingProcess::~BSCullingProcess() = default;

void BSShaderAccumulator::BSShaderAccumulator_SetShadowSceneNode(void* node)
{
    pActiveShadowSceneNode = static_cast<ShadowSceneNode*>(node);
}
'''
    if path == 'src/staging/blk_00c40000_od_ob1_variant.cpp':
        return '#include "fnv_startup_scene.h"\n' + source + '''
void FnvStartup::DestroySceneExtraData(void* data) { delete static_cast<OwnedB*>(data); }
'''
    if path == 'src/staging/blk_00a40000_o2.cpp':
        # Their native providers live beside AddString. Leave the original
        # matching-only functions in place outside the x64 overlay.
        for signature in ('void __cdecl NiGlobalStringTable_FreeUnusedStrings()',
                          'unsigned int __stdcall NiGlobalStringTable_HashFunction(const char* pcString, unsigned int uiLength)'):
            start = source.index(signature + '\n{')
            end = source.index('\n}', start) + 2
            source = source[:start] + source[end:]
        return source
    if path == 'src/fallout/misc/main.cpp':
        return port_main_scene(source)
    return source


def port_main_scene(source):
    source = source.replace('void InitWorld(void*, void*);', 'void InitWorld(void*, SceneGraph*);')
    source = source.replace('extern int DAT_011d5c44;', 'NiCamera* DAT_011d5c44 = nullptr;')
    source = source.replace('void BSTreeManager_SetCamera(int value)', 'void BSTreeManager_SetCamera(NiCamera* value)')
    source = source.replace('extern NiNode* DAT_011d59ec;', 'NiCamera* DAT_011d59ec = nullptr;')
    source = source.replace('void BSFaceGenManager_SetWorldCamera(NiNode* value)',
                            'void BSFaceGenManager_SetWorldCamera(NiCamera* value)')
    source = source.replace('extern NiPointer<NiNode> DAT_011f9508;', 'NiRenderer* DAT_011f9508 = nullptr;')
    source = source.replace('void __cdecl BSShaderManager_SetRenderer(NiNode* apRenderer)',
                            'void __cdecl BSShaderManager_SetRenderer(NiRenderer* apRenderer)')
    source = source.replace('    DAT_011f9508 = apRenderer;', '''    auto* previous = DAT_011f9508;
    if (apRenderer == previous)
        return;
    if (apRenderer)
        apRenderer->IncRefCount();
    DAT_011f9508 = apRenderer;
    if (previous)
        previous->DecRefCount();''')
    source = source.replace('extern NiPointer<NiNode> g_011dee84;', 'NiPointer<NiNode> g_011dee84;', 1)
    source = source.replace('g_011dee84 = reinterpret_cast<NiNode*>(new SceneGraph("Menu", true, 0));',
                            'g_011dee84 = new SceneGraph("Menu", true, nullptr);')
    source = source.replace('extern int DAT_011f9644;\n\n// @fnv 0x0086e620',
                            'NiNode* DAT_011f9644 = nullptr;\n\n// @fnv 0x0086e620')
    source = source.replace('void DistantLODShaderProperty_SetLODTreeParent(int apLODTreeParent)',
                            'void DistantLODShaderProperty_SetLODTreeParent(NiNode* apLODTreeParent)')

    # These two slots are shared with the scene accessors and reset routine.
    source = source.replace(
        'extern int DAT_011dea18;\nextern int DAT_011dea1c;\nnamespace fnv_0086d590 {',
        'NiNode* DAT_011dea18 = nullptr;\nNiNode* DAT_011dea1c = nullptr;\nnamespace fnv_0086d590 {')
    a = source.index('namespace fnv_0086d590 {')
    b = source.index('}  // namespace fnv_0086d590', a)
    scene = source[a:b]
    start = scene.index('struct RenderSystem\n{')
    end = scene.index('extern Resource DAT_011deb7c;', start)
    scene = scene[:start] + scene[end:].replace('extern Resource DAT_011deb7c;\n', '', 1)
    scene = scene.replace('extern Resource DAT_011f95d8;\n', '')
    scene = scene.replace('extern int DAT_011ad840;', '')
    scene = scene.replace('extern NiNode* Renderer_GetNIRenderer();', '')
    for name in ('BSShaderManager_SetRenderer', 'BSShaderManager_SetSeparateAmbientLight',
                 'BSShaderManager_SetSeparateSpecularColor', 'BSShaderManager_SetObjectTypeCallback',
                 'DistantLODShaderProperty_SetLODTreeParent', 'BSShaderManager_SetDefaultShaderPath',
                 'BSShaderManager_Initialize', 'BSShaderManager_SetShadowSceneNode', 'FUN_00450b80',
                 'TESMain_CreateMenuRootNode', 'CreateMenuRootNode3D', 'FUN_00b55540'):
        scene = re.sub(r'^(?:extern )?(?:void|int) ' + name + r'\([^\n]+;\n|'
                       r'^(?:extern )?void ' + name + r'\(\);\n', '', scene, flags=re.M)
    scene = scene.replace('extern InputObject* DAT_011dea14;', 'InputObject* DAT_011dea14 = nullptr;')
    scene = scene.replace('extern int DAT_011ad82c;', 'unsigned int DAT_011ad82c = 0;')
    scene = scene.replace('extern float DAT_011fd870;', 'float DAT_011fd870 = 0.0f;')
    scene = scene.replace('extern float DAT_0101e704;', 'constexpr float DAT_0101e704 = 128.0f;')
    strings = {'01082c9c': 'World', '01082c8c': 'data\\shaders\\', '01082c88': 'Sky', '01082c80': 'LODRoot',
               '01082c78': 'LandLOD', '01082c68': 'DistantRefLOD', '01082c5c': 'WaterLOD', '01082c50': 'LOD Trees',
               '01082c40': 'ObjectLODRoot', '01082c28': 'Master Particle Systems', '0101fe78': 'Weather',
               '010829c4': r'D:\_Fallout3\Platforms\Common\Code\Fallout\Misc\Main.cpp'}
    for address, value in strings.items():
        scene = scene.replace(f'extern const char str_{address}[];',
                              f'constexpr char str_{address}[] = "{value.replace(chr(92), chr(92) * 2)}";')

    scene = scene.replace('void RenderSystem::TESMain_InitSceneGraph()',
                          'void InitializeSceneGraph(const FnvStartup::MainSceneAccumulators& accumulators)')
    scene = scene.replace('    DAT_011deb7c.FUN_0066b0d0(new SceneGraph(str_01082c9c, false, 0));',
                          '    auto* world = new SceneGraph(str_01082c9c, false, nullptr);\n'
                          '    FnvStartup::SetWorldScene(world);')
    scene = scene.replace('    DataObject* p = (DataObject*)new FUN_00b5e0f0;',
                          '    auto* p = new ShadowSceneNode;')
    scene = scene.replace('(BSShaderManager_SetRenderer)(Renderer_GetNIRenderer());',
                          '::BSShaderManager_SetRenderer(::Renderer_GetNIRenderer());')
    scene = scene.replace('    DAT_011deb7c.Modelloader_GetReferencedThis()->FUN_006629f0()->FUN_00712e60(&DAT_011ad840);',
                          '    auto* camera = world->GetCamera();\n'
                          '    camera->m_kPort = FnvStartup::WorldViewport;')
    scene = scene.replace('((ResourceObject*)p)->ShadowSceneNode_SetSceneGraphIndex(0);', 'p->cSceneGraphIndex = 0;')
    scene = scene.replace('BSShaderManager_SetShadowSceneNode(0, p);', '::BSShaderManager_SetShadowSceneNode(0, p);')
    for i, address in enumerate(('88', '8c', '90', '94', '98')):
        value = 'p' if i < 4 else 'NiAdditionalGeometryData::GetShadowSceneNodeForIndex(1)'
        scene = re.sub(r'    this->resource' + address + r'[^\n]+;\n',
                       f'    accumulators[{i}]->BSShaderAccumulator_SetShadowSceneNode({value});\n', scene)
    scene = scene.replace('(BSShaderManager_SetObjectTypeCallback)(TESObjectREFR_GetLightingObjectType);',
                          '::BSShaderManager_SetObjectTypeCallback(TESObjectREFR_GetLightingObjectType);')
    scene = scene.replace('    DAT_011f95d8.FUN_0066b0d0(DAT_011deb7c.Modelloader_GetReferencedThis()->FUN_006629f0());\n'
                          '    ((ModuleRoot*)DAT_011deb7c.Modelloader_GetReferencedThis())->virtual_dc(p, 1);',
                          '    FnvStartup::SetShaderSceneCamera(camera);\n'
                          '    world->AttachChildInAvailableSlot(static_cast<NiAVObject*>(p), true);')
    scene = scene.replace('FUN_00b55540(0, DAT_011deb00.Modelloader_GetReferencedThis());',
                          'BSShaderManager::SetFogPropertyForIndex(0, reinterpret_cast<BSFogProperty*>(DAT_011deb00.Modelloader_GetReferencedThis()));')
    scene = scene.replace('    CreateMenuRootNode3D();', '    Main::CreateMenuRootNode3D();')
    scene = re.sub(r'\bp->virtual_f8\((\d+), (.+)\);', r'p->ReplaceNthObject(\1, reinterpret_cast<NiAVObject*>(\2));', scene)
    for name in ('011dea18', '011dea1c'):
        scene = scene.replace(f'DAT_{name} = (int)(InputObject*)new FUN_00a5ecb0(0);',
                              f'DAT_{name} = new NiNode(0);')
        scene = scene.replace(f'((InputObject*)DAT_{name})->NiAVObject_SetAlwaysDraw(1);',
                              f'DAT_{name}->NiAVObject_SetAlwaysDraw(true);')
        scene = scene.replace(f'((InputObject*)DAT_{name})->NiAVObject_SetFixedBound(1);',
                              f'DAT_{name}->SetBit(true, 0x2000);')
        scene = scene.replace(f'((InputObject*)DAT_{name})->AssignFixedString(', f'DAT_{name}->SetName(')
    scene = scene.replace('DistantLODShaderProperty_SetLODTreeParent((int)a);',
                          'DistantLODShaderProperty_SetLODTreeParent(reinterpret_cast<NiNode*>(a));')
    scene = scene.replace('DAT_011deb7c.Modelloader_GetReferencedThis()->BSSceneGraph_GetCameraRoot()->',
                          'world->GetCameraRoot()->')
    scene = scene.replace('DAT_011deb7c.Modelloader_GetReferencedThis()->UpdateProperties();', 'world->UpdateProperties();')
    scene = scene.replace('DAT_011deb7c.Modelloader_GetReferencedThis()->NiAVObject_Update(&i);',
                          'world->NiAVObject::Update(i);')

    source = source[:a] + scene + source[b:]
    source = source.replace('    pScene->Reset();\n    UpdateInfo update9(0.0f, false, false);\n    pScene->Update(update9);',
                            '    pScene->UpdateProperties();\n    NiUpdateData update9(0.0f, false, false);\n'
                            '    pScene->NiAVObject::Update(update9);')
    source = source.replace('void Main_InitTES(ScenePart*);', 'void Main_InitTES(SceneGraph*);').replace(
        'void BootInit::Main_InitTES(ScenePart* pScene)', 'void BootInit::Main_InitTES(SceneGraph* pScene)')
    source = source.replace('void InitWorld(void* main, void* scene)', 'void InitWorld(void* main, SceneGraph* scene)').replace(
        '->Main_InitTES(static_cast<ScenePart*>(scene));', '->Main_InitTES(scene);')
    # Position the existing camera-root node; never reinterpret a SceneGraph as a BSFaceGenNiNode.
    source = source.replace('BSSceneGraph_GetCameraRoot((NiNode*)Main_GetWorldSceneGraph())', 'FnvStartup::WorldCameraRoot()')
    source = source.replace('    ((NiNode*)FnvStartup::WorldCameraRoot())->Update(UpdateData);',
                            '    FnvStartup::WorldCameraRoot()->NiAVObject::Update(UpdateData);')
    return '''#include "fnv_startup_scene.h"
#include "ShadowSceneNode.h"
class BSFogProperty;
class NiDX9Renderer;
NiDX9Renderer* Renderer_GetNIRenderer();
void BSShaderManager_Initialize();
void BSShaderManager_SetShadowSceneNode(int, ShadowSceneNode*);
''' + source + '''
NiPointer<SceneGraph> Main::spMenuSceneGraph;

namespace {
// PC 0x011deb30 is an erased NiRefObject smart pointer initialized to
// null by 0x00fa2f10. Only WinMain and WinProc read it in the PC build.
NiPointer<NiRefObject> backgroundSceneReference(static_cast<NiRefObject*>(nullptr));
}

bool FnvStartup::MainHasBackgroundSceneReference() noexcept
{
    return backgroundSceneReference.m_pObject != nullptr;
}

void FnvStartup::InitializeMainScene(void* main)
{
    fnv_0086d590::InitializeSceneGraph(GetMainSceneAccumulators(main));
}

void FnvStartup::PublishWorldCamera()
{
    auto* world = WorldScene();
    auto* camera = world ? world->GetCamera() : nullptr;
    BSFaceGenManager_SetWorldCamera(camera);
    BSTreeManager_SetCamera(camera);
}
'''
