#!/usr/bin/env python3
"""Win32 menu cache, templates, tile evaluation and settings after build_native_modules."""

import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_native_modules import MODULE_BUILD
from build_niobject import BUILD as OBJECT_BUILD, PROVIDERS, SCENE_CONSUMERS
from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_audio_core import selected_bodies
from test_pass_pool import section
from test_tile_lookup import UNITS as SCENE_UNITS, scene_support


# Keep unrelated renderer, input and filesystem calls out of this executable.
# The strict probes always include the entire libraries.
PARTS = {
    'src/bscore/bsstring.cpp': ('unsigned int __cdecl BSMAX(unsigned int auiFirst,',),
    'src/bsmenu/tile_ob1_variant.cpp': (
        'Tile__TileTemplate::Tile__TileTemplate(', 'Tile__TileTemplate::~Tile__TileTemplate(',
        'TileBuildStorage::TileBuildStorage(', 'TileBuildStorage::~TileBuildStorage(',
        'Tile__TileTemplate* TileBuildStorage::NewSubTemplate(', 'void TileBuildStorage::SetTemplate(',
        'void Tile__TileTemplate::Append(', 'Tile__TileTemplateItem* Tile__TileTemplate::PopTail(',
        'const char* __cdecl Tile_TraitToText(', 'int Tile_TextToTrait(',
        'static bool IsUserTrait(', 'int __cdecl Tile_AddUserTrait(', 'void __cdecl Tile_AddToTable(',
        'Tile__TileTemplateItem* Tile_TileTemplate_GetItem(',
        'void __cdecl Tile_TileTemplate_ThrowAway(', 'void __cdecl Tile_DeleteGlobalItems(',
        'template <> inline bool BSStringT<char>::Set(const BSStringT<char>&',
        'template <> inline BSStringT<char>& BSStringT<char>::operator=(',
        'inline BSStringT<char>& AssignParsedText(', 'void Tile__TileTemplate::AddPair(',
        'void Tile::Set(int trait, float value,', 'void Tile::Set(int trait, const char* text,',
        'Tile* Tile::GetChildByName(', 'Tile* Tile_GetTileByName(', 'void Tile::ConnectTraitsToTree('),
    'src/bsmenu/tile.cpp': (
        'void __cdecl Tile_LoadTextTable()',
        'void Tile__TileTemplate::Clear(', 'Tile__TileTemplate* TileBuildStorage::FindTemplateByName(',
        'void Tile::Tile_SetChangeFlag(', 'Tile* Tile::BuildAndNameTree(', 'Tile* Tile::GetMenuTile(',
        'const char* Tile::GetString(', 'Tile::Value* Tile::GetIndexedTraitValue(',
        'void Tile::Value::SetFloat(', 'void Tile::Value::SetString(', 'void __cdecl NotifyHandlersByKey(',
        'Tile* Tile::FinalPostParse(', 'int __cdecl Tile_TextToTraitAndParam(',
        'int __cdecl Tile_GetExtraDataFromTraitName(', 'Tile* __cdecl Tile_SearchForTileByName('),
    'src/bsmenu/tile_ob1_variant_helpers_variant.cpp': ('void Tile::Value::Evaluate(',),
    'src/bsmenu/menu.cpp': (
        'const char* Menu::StripFileName(', 'MenuValueDescriptor* __cdecl Menu_GetXML(',
        'void __cdecl Menu_SetParsedXML(', 'TileBuildStorage* Menu_GetParsedXML(',
        'void Menu_RemoveFromXMLArchive(', 'void Menu::Menu_AddTemplate(', 'Tile* Menu::CreateTileFromTemplate('),
}


def check_scene_layout_guards(cl, env, headers, out):
    # Compile private copies with only one intentionally wrong expectation.
    # The normal generated inputs must still pass the same compiler.
    include = headers / 'include'
    probe = out / 'invalid_scene_layout.cpp'
    layout_checks = (
        ('NiDynamicEffect.h', 'unaffectedNodes) == 0xb8', 'unaffectedNodes) == 0xac', 'PC dynamic effect layout'),
        ('NiLight.h', 'm_fDimmer) == 0xc4', 'm_fDimmer) == 0xc0', 'PC light layout'),
        ('NiPointLight.h', 'm_fAtten1) == 0xf4', 'm_fAtten1) == 0xf0', 'PC point-light attenuation layout'),
        ('NiCamera.h', 'm_kViewFrustum) == 0xdc', 'm_kViewFrustum) == 0xe0', 'PC camera frustum'),
        ('NiCollisionObject.h', 'm_pkSceneObject) == 8', 'm_pkSceneObject) == 4', 'PC collision owner layout'),
        ('NiUnionBV.h', 'm_uiWhichObjectIntersect) == 0x14', 'm_uiWhichObjectIntersect) == 0x10', 'PC NiUnionBV layout'),
        ('NiSphereBV.h', 'm_kSphere) == 4', 'm_kSphere) == 8', 'PC NiSphereBV layout'),
        ('NiBox.h', 'm_afExtent) == 0x30', 'm_afExtent) == 0x2c', 'PC NiBox layout'),
        ('NiBoxBV.h', 'm_kBox) == 4', 'm_kBox) == 8', 'PC NiBoxBV layout'),
        ('NiOBBox.h', 'world) == 0x3c', 'world) == 0x40', 'PC NiOBBox layout'),
        ('NiOBBRoot.h', 'm_uiChangeStamp) == 0x50', 'm_uiChangeStamp) == 0x54', 'PC OBB root layout'),
        ('NiOBBNode.h', 'm_pLeft) == 0x80', 'm_pLeft) == 0x84', 'PC OBB node layout'),
        ('NiOBBNode.h', 'm_pWorldVertex) == 0x8c', 'm_pWorldVertex) == 0x90', 'PC OBB leaf layout'),
        ('NiOBBContact.h', 'vertices0) == 0x38', 'vertices0) == 0x3c', 'PC OBB collision record layout'),
        ('NiHalfSpaceBV.h', 'm_kCenter) == 0x14', 'm_kCenter) == 0x10', 'PC NiHalfSpaceBV layout'),
        ('NiCapsuleBV.h', 'm_kDirection) == 0x2c', 'm_kDirection) == 0x30', 'PC NiCapsuleBV layout'),
        ('NiSegment.h', 'm_kDirection) == 0xc', 'm_kDirection) == 0x10', 'PC capsule segment layout'),
        ('NiTrigon.h', 'edge1) == 0x18', 'edge1) == 0x1c', 'PC NiTrigon layout'),
        ('NiSegmentQueries.h', 'm_kPoint2) == 0x18', 'm_kPoint2) == 0x1c', 'PC NiParallelogram layout'),
        ('NiIntersector.h', 'm_kNormal) == 0x2c', 'm_kNormal) == 0x30', 'PC NiIntersector layout'),
        ('NiTriIntersector.h', 'm_fParameter1) == 0x68', 'm_fParameter1) == 0x64', 'PC triangle intersector layout'),
        ('NiBoxIntersector.h', 'NiBoxCapsuleIntersector, m_afParameter) == 0x44', 'NiBoxCapsuleIntersector, m_afParameter) == 0x40', 'PC box capsule intersector layout'),
        ('NiBoxIntersector.h', 'NiBoxSphereIntersector, m_pkSphere) == 0x3c', 'NiBoxSphereIntersector, m_pkSphere) == 0x38', 'PC box sphere intersector layout'),
        ('NiCapsuleIntersector.h', 'NiCapsuleSphereIntersector, m_fParameter) == 0x44', 'NiCapsuleSphereIntersector, m_fParameter) == 0x40', 'PC capsule sphere intersector layout'),
        ('NiCapsuleIntersector.h', 'NiCapsuleCapsuleIntersector, m_pkCapsule1) == 0x3c', 'NiCapsuleCapsuleIntersector, m_pkCapsule1) == 0x38', 'PC capsule pair intersector layout'),
        ('NiCollisionData.h', 'm_pkModelABV) == 0x2c', 'm_pkModelABV) == 0x30', 'PC collision data layout'),
        ('NiSpotLight.h', 'm_f0110) == 0x110', 'm_f0110) == 0x108', 'PC spot-light layout'),
        ('NiSkinBoneData.h', 'm_pkVertexWeights) == 0x44', 'm_pkVertexWeights) == 0x40', 'PC skin bone layout'),
    )
    for name, expected, wrong, diagnostic in layout_checks:
        content = (include / name).read_text(encoding='latin1')
        if content.count(expected) != 1:
            raise RuntimeError(f'Missing generated layout check: {diagnostic}')
        for invalid in (False, True):
            probe.write_text(content.replace(expected, wrong) if invalid else content, encoding='latin1')
            result = subprocess.run(
                [cl, '/nologo', '/std:c++17', '/Zs', '/I' + str(include),
                 '/FI' + str(include / 'fnv_x64.h'), str(probe)],
                cwd=out, env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT,
                text=True, errors='replace')
            rejected = any('C2338' in line and diagnostic in line for line in result.stdout.splitlines())
            if bool(result.returncode) != invalid or rejected != invalid:
                raise RuntimeError(f'Unexpected scene layout result for {name} (invalid={invalid}): {result.stdout}')
    print(f'Win32: scene layouts passed; {len(layout_checks)} incorrect offsets rejected', flush=True)


def run(build, out, *, niobject=None):
    cl, env = find_msvc('x86')
    sources = build / 'sources'
    support = ROOT / 'tools/x64'
    # Link the same map object as BSMenu.lib without selecting Tile's
    # original translation units via their incidental template definitions.
    maps, = (build / 'obj').glob('*-menu_h_unit.obj')
    tile = (sources / 'src/bsmenu/tile_ob1_variant.cpp').read_text(encoding='latin1')
    declarations = [line for line in tile.splitlines() if line.startswith((
        'static Tile__TileTemplateItem* spareTokens[', 'static unsigned spareCount =', 'static int DAT_011a6d74 =',
        'template <class T> inline const T* BSStringT<T>::String() const'))]
    if len(declarations) != 4:
        raise ValueError('Parser token storage and string declarations changed')
    strings = (sources / 'src/bscore/bsstring.cpp').read_text(encoding='latin1')
    helpers = (sources / 'src/bsmenu/tile_ob1_variant_helpers_variant.cpp').read_text(encoding='latin1')
    ctx = helpers[helpers.index('namespace fnv_00a09410 {'):helpers.index('// @fnv 0x00a09410')]
    start = strings.index('namespace {\nenum')
    end = strings.index('\n', strings.index('template BSStringT<char>& BSStringT<char>::operator=(', start))
    aspect = selected_bodies(ROOT, {
        'src/fallout/interface/interface.cpp': (
            'bool Renderer_GetWidescreen()', 'bool Interface::IsWideScreen()', 'bool __cdecl IsEyefinity()',
            'float InterfaceManager::GetRealScreenWidth()', 'float InterfaceManager::GetRealScreenHeight()',
            'float Interface::GetRealScreenWidth()', 'float Interface::GetRealScreenHeight()',
            'float Interface::GetScreenWidth()', 'float Interface::GetScreenHeight()'),
        'src/fallout/interface/interfacemanager.cpp': (
            'float InterfaceManager::GetScreenWidth()', 'float InterfaceManager::GetScreenHeight()',
            'float InterfaceManager::GetScreenSafeX()', 'float InterfaceManager::GetScreenSafeY()'),
        'src/fallout/misc/bgsmovieplayer.cpp': ('float Get_1280_()',),
        'src/staging/blk_004c0000_od.cpp': (
            'unsigned int __cdecl Renderer_GetScreenWidth()', 'int __cdecl Renderer_GetScreenHeight()'),
    })
    (out / 'menu_bodies.inl').write_text(
        '\n'.join(declarations) + '\n' + ctx + aspect + '\n' + selected_bodies(sources, PARTS) + '\n' + strings[start:end] + '\n',
        encoding='latin1')
    image = out / 'menu.exe'
    headers = niobject / 'sources' if niobject else sources
    if niobject:
        check_scene_layout_guards(cl, env, headers, out)
        face = 'src/fallout_shared/facegen/bsfacegenninode.cpp'
        (out / 'facegen_clone_bodies.inl').write_text('\n'.join((
            section(face, 'inline void BSFaceGenAnimationData::IncRefCount()',
                    'inline void BSFaceGenAnimationData::DecRefCount()', end=' }'),
            section(face, 'BSFaceGenAnimationData* BSFaceGenNiNode::GetAnimationData()'),
            section(face, 'void BSFaceGenNiNode::SetAnimationData('),
            section(face, 'void BSFaceGenNiNode::SetAnimationUpdate('),
            section(face, 'void BSFaceGenNiNode::SetApplyRotToParent(bool'),
            section(face, 'BSFaceGenNiNode::BSFaceGenNiNode()'),
            section(face, 'BSFaceGenNiNode::~BSFaceGenNiNode()'),
            section(face, 'NiObject* BSFaceGenNiNode::MakeClone('),
            section(face, 'void BSFaceGenNiNode::CopyMembers('),
        )), encoding='latin1')
        caravan = 'src/fallout/interface/menus/caravanmenu.cpp'
        (out / 'caravan_track_bodies.inl').write_text('\n'.join((
            section(caravan, 'static NiAVObject** CaravanTrackSlots('),
            section(caravan, 'void CaravanMenu::SelectWholeTrack('),
            section(caravan, 'void __thiscall CaravanMenu::DeselectWholeTrack('),
            section(caravan, 'void CaravanMenu::DeselectTrackCard('),
        )), encoding='latin1')
        # Use production temporary-node overrides without the unrelated world startup code.
        tes = 'src/fallout_shared/tes.cpp'
        (out / 'temp_node_bodies.inl').write_text('\n'.join((
            section('src/staging/blk_00440000_od.cpp', 'BSTempNodeManager::BSTempNodeManager()'),
            section('src/staging/blk_00c40000_od.cpp', 'BSTempNodeManager::~BSTempNodeManager()', end=';'),
            section(tes, 'const NiRTTI BSTempNodeManager::ms_kRTTI', end=';'),
            section(tes, 'const NiRTTI BSTempNode::ms_kRTTI', end=';'),
            section(tes, 'const NiRTTI* BSTempNodeManager::GetRTTI()'),
            section(tes, 'const NiRTTI* BSTempNode::GetRTTI()'),
            section(tes, 'BSTempNode::BSTempNode('),
            section(tes, 'BSTempNode::~BSTempNode()', end=';'),
            section(tes, 'void BSTempNodeManager::UpdateDownwardPass('),
            section(tes, 'void BSTempNodeManager::UpdateSelectedDownwardPass('),
            section(tes, 'void BSTempNodeManager::UpdateRigidDownwardPass('),
            section('src/fallout_shared/tes_ob1_variant.cpp', 'void BSTempNodeManager::RemoveExpired('),
        )), encoding='latin1')
        # NiSwitchNode comes from the complete scene archive. Only isolate
        # the shader's queue adapter from its renderer dependencies.
        queue = 'src/bsshader/shadowscenenode.cpp'
        (out / 'queued_children.inl').write_text('\n'.join((
            section('include/ShadowSceneQueue.h', 'inline bool UseSingleLightList('),
            section(queue, 'NiAVObject* NiSwitchNode::GetActiveChild()'),
            section(queue, 'template <class Recurse, class Apply>'),
        )), encoding='latin1')
        (out / 'ordered_stream_bodies.inl').write_text(selected_bodies(sources, {
            'src/bsshader/bsorderednode.cpp': [
                'void BSOrderedNode::LoadBinary(', 'void BSOrderedNode::SaveBinary(',
                'void BSOrderedNode::GetViewerStrings(', 'bool BSOrderedNode::IsEqual('],
        }), encoding='latin1')
        # Use the game implementations without pulling the entire renderer
        # into this executable. Archive-level links still use every member.
        shader = sources / 'src/bsshader/bsshaderproperty.cpp'
        body = shader.read_text(encoding='latin1')
        rtti = [line for line in body.splitlines() if line.startswith((
            'const NiRTTI BSShaderProperty::ms_RTTI(',
            'const NiRTTI* BSShaderProperty::GetRTTI()'))]
        if len(rtti) != 2:
            raise ValueError('Shader descriptor or getter changed')
        lighting = (sources / 'src/bsshader/bsshaderlightingproperty.cpp').read_text(encoding='latin1')
        pp = (sources / 'src/bsshader/bsshaderpplightingproperty.cpp').read_text(encoding='latin1')
        for provider, cls in ((lighting, 'BSShaderLightingProperty'), (pp, 'BSShaderPPLightingProperty'),
                              (pp, 'Lighting30ShaderProperty')):
            descriptor, = (s for s in provider.splitlines() if s.startswith(f'const NiRTTI {cls}::ms_RTTI('))
            rtti.append(descriptor)
        (out / 'shader_viewer_bodies.inl').write_text(
            '\n'.join(rtti) + '\n' + selected_bodies(sources, {
                'src/bsshader/bsshadermanager.cpp': ['const char* BSShaderManager_GetPassName(int passNo)'],
                'src/bsshader/bsshaderproperty.cpp': ['void BSShaderProperty::GetViewerStrings('],
                'src/bsshader/bsshaderlightingproperty.cpp': [
                    'const NiRTTI* BSShaderLightingProperty::GetRTTI()',
                    'void BSShaderLightingProperty::GetViewerStrings('],
                'src/bsshader/bsshaderpplightingproperty.cpp': [
                    'const NiRTTI* BSShaderPPLightingProperty::GetRTTI()',
                    'int BSShaderPPLightingProperty::GetClampNI()',
                    'void BSShaderPPLightingProperty::GetViewerStrings('],
            }) + '\n' + selected_bodies(ROOT, {
                'src/staging/blk_00ba0000_o2.cpp': [
                    'const NiRTTI* Lighting30ShaderProperty::GetRTTI()',
                    'void Lighting30ShaderProperty::GetViewerStrings('],
            }) + '\n' + pp[pp.index('float DAT_011f9454,'):pp.index('// @fnv 0x00b671c0')], encoding='latin1')
    subprocess.run([
        cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Zc:sizedDealloc-', '/MP4', '/FIintrin.h',
        *(['/DFNV_TEST_COMPILED_NIOBJECT',
           '/I' + str(headers / 'src/gamebryo2.2/corelibs/nimain'),
           *(str(niobject / (name + '.lib')) for name in (*SCENE_CONSUMERS, *PROVIDERS))] if niobject else []),
        '/I' + str(headers / 'include'), '/I' + str(headers / 'src/bsmenu'), '/I' + str(out),
        *(['/I' + str(ROOT / 'src/bsshader')] if niobject else []),
        str(support / 'menu_smoke.cpp'),
        *([] if niobject else [str(scene_support(out))]),
        *(str(support / (name + '.cpp')) for name in SCENE_UNITS
          if name.startswith('fnv_native_') and not (niobject and name == 'fnv_native_allocator')),
        str(support / 'fnv_native_global_new.cpp'), str(maps),
        str(build / 'BSMain.lib'), str(build / 'BSCore.lib'), str(build / 'BSShader.lib'),
        *([str(build / 'BSHavok.lib')] if niobject else []),
        '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86', 'advapi32.lib', 'user32.lib',
    ], cwd=out, env=env, check=True)
    if not is_native_image(image, 'x86'):
        raise RuntimeError('Not a Win32 test executable')
    subprocess.run([image], cwd=out, env=env, check=True, timeout=20)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--niobject', action='store_true',
                        help='Test the library from build_niobject.py in place of the inline object code')
    args = parser.parse_args()
    provider = None
    if args.niobject:
        provider = OBJECT_BUILD
        if not all((provider / (name + '.lib')).is_file() for name in (*SCENE_CONSUMERS, *PROVIDERS)):
            parser.error('Run tools/build_niobject.py first')
    with TemporaryDirectory(prefix='fnv-menu-') as temp:
        run(MODULE_BUILD, Path(temp), niobject=provider)
