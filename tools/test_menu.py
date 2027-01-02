#!/usr/bin/env python3
"""Win32 menu cache, templates, tile evaluation and settings after build_native_modules."""

import argparse
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_native_modules import MODULE_BUILD
from build_niobject import BUILD as OBJECT_BUILD, PROVIDERS
from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_audio_core import selected_bodies
from test_scene_bounds import excerpt
from test_tile_lookup import UNITS as SCENE_UNITS
from test_x86_actor_stop import method, source
from x86_curve_owners import definition
from x86_menu_strings import EXTRA, FONT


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
    font = source(FONT)
    (out / 'menu_bodies.inl').write_text(
        '\n'.join(declarations) + '\n' + ctx + aspect + '\n' +
        definition(font, 'inline unsigned int FontStringRuntimeLength') + '\n' +
        definition(font, 'template <class T> __forceinline unsigned int BSStringT<T>::Length') + '\n' +
        method(source(EXTRA), 'template <> bool BSStringT<char>::Set(const BSStringT<char>&') +
        '\n' + selected_bodies(sources, PARTS) + '\n' + strings[start:end] + '\n',
        encoding='latin1')
    image = out / 'menu.exe'
    lookup = excerpt('src/gamebryo2.2/corelibs/nimain/niavobject.cpp',
                     'NiProperty* NiAVObject::GetProperty(unsigned int type)', '\n}')
    (out / 'menu_property_lookup.inl').write_text(lookup + '\n', encoding='latin1')
    collision = excerpt('src/gamebryo2.2/corelibs/nimain/nicollisionobject.cpp',
                        'bool NiCollisionObject::IsEqual(NiObject* pkObject) const', '\n}')
    (out / 'menu_collision_equal.inl').write_text(collision + '\n', encoding='latin1')
    headers = niobject / 'sources' if niobject else sources
    if niobject:
        from x86_net_copy import NET
        from x86_manager_slots import FACE
        from x86_scene_defaults import ALPHA, FOG, WATER, STENCIL, STENCIL_CTOR
        main = 'src/gamebryo2.2/corelibs/'
        # Compile the production screen-LOD entry points against a recording
        # child update, without importing the renderer or the switch-node tree.
        primitive = source('src/fallout_shared/bgsprimitive.cpp')
        scale = main + 'nianimation/niposdata'
        dot = source('src/fallout_shared/globalfunc.cpp')
        matrix = source(main + 'nimain/console/nimatrix3.inl')
        decal = source('src/fallout_shared/bgsdecalmanager.cpp')
        lod = source(main + 'nimain/nilodnode.cpp')
        rtti = source(main + 'nimain/niintegersextradata_ob1_variant.cpp')
        geometry = source(main + 'niconsolerenderer/nidynamicgeometrygroup.cpp')
        from x64_startup_crt import numeric_storage
        crt = numeric_storage()
        point = source(main + 'nimain/console/nipoint3.inl')
        transform = source(main + 'nimain/nitransform.cpp')
        skin = source(main + 'nimain/niskininstance.cpp')
        partition = source(main + 'nimain/niskinpartition.cpp')
        # Exercise the actual factories, queue, virtuals and paired quicksort.
        # Keep the menu fixture independent of unrelated renderer units.
        from x86_ni_accumulator import FACTORY, STAGING
        image_space = source('src/bsshader/imagespacemanager.cpp')
        ni_geometry = source(main + 'nimain/nigeometry.cpp')
        (out / 'ni_accumulator_bodies.inl').write_text('\n'.join((
            definition(image_space, 'inline void NiGeometryData::IncRefCount('),
            definition(image_space, 'inline void NiGeometryData::DecRefCount('),
            source(main + 'nimain/niaccumulator.cpp').replace('../../../../include/', ''),
            source(main + 'nimain/nibacktofrontaccumulator.cpp'),
            source(main + 'nimain/nialphaaccumulator.cpp'),
            definition(source(main + 'nimain/nizbufferproperty.cpp'), 'NiAlphaAccumulator::NiAlphaAccumulator()'),
            definition(partition, 'void NiAccumulator::SetSortingCamera('),
            definition(source(main + 'nimain/niextradata.cpp'), 'void NiAccumulator::ClearCamera()'),
            definition(source(STAGING + '.cpp'), FACTORY),
            definition(source(main + 'nimain/nitribasedgeom.cpp'), 'NiGeometry::NiGeometry()'),
            definition(ni_geometry, 'NiGeometry::~NiGeometry()'),
            definition(ni_geometry, 'NiGeometry::PropertySlots::~PropertySlots()'),
            definition(source(main + 'nimain/ninode.cpp'), 'void NiPropertyState::NiPropertyState_dtor()'),
        )), encoding='latin1')
        from x86_skin_partition import CTOR, LOAD
        (out / 'skin_stream_bodies.inl').write_text('\n'.join((
            definition(source(main + 'nisystem/console/nisystem.cpp'), 'int NiStricmp('),
            definition(matrix, 'bool NiMatrix3::operator==('),
            '#include "fnv_win32_skin_points.inl"',
            definition(transform, 'void NiTransform::LoadBinary('),
            definition(transform, 'void NiTransform::SaveBinary('),
            definition(transform, 'unsigned int __fastcall TransformNotEqual('),
            '#include "fnv_win32_skin_data.inl"',
            source(CTOR),
            source(LOAD),
            definition(partition, 'unsigned int NiSkinPartition::Partition::GetStripLengthSum()'),
            '#include "fnv_win32_skin_partition.inl"',
            'template<>',
            definition(source(main + 'nianimation/nicontrollermanager.cpp'),
                       'bool NiTMapBase<NiTPointerAllocator<unsigned int>, NiObject*, NiObject*>::GetAt('),
            definition(source('src/staging/blk_00a80000_o2.cpp'), 'int __cdecl CompareBoneNames('),
            '#include "NiSkinInstance.h"',
            skin[skin.index('// @fnv 0x00a86340'):skin.index('#include <cstddef>')],
            '#include "fnv_win32_skin_clone_check.inl"',
            source(main + 'nimain/bsdismemberskininstance.cpp').replace(
                '../../../../include/BSDismemberSkinInstance.h', 'BSDismemberSkinInstance.h'),
            '#include "fnv_win32_dismember_skin.inl"',
        )), encoding='latin1')
        quat = source(main + 'nimain/niquaternion.cpp')
        node = source(main + 'nimain/ninode.cpp')
        (out / 'billboard_bodies.inl').write_text('\n'.join((
            '#define FNV_TEST_NODE_PASSES',
            node[node.index('inline bool& UpdateControllersFlag('):node.index('inline void DestroyPropertyState(')],
            node[node.index('extern NiBound DAT_011f4288;'):node.index('// The approved NiAVObject header')],
            definition(node, 'void NiNode::UpdateDownwardPass('),
            definition(node, 'void NiNode::UpdateSelectedDownwardPass('),
            definition(source(main + 'nimain/nibillboardnode.cpp'), 'const NiRTTI* NiBillboardNode::GetRTTI()'),
            definition(source(main + 'nimain/nitrishape_od_oy_noo2_variant.cpp'),
                       'void NiBillboardNode::SetMode_0051d000('),
            crt[crt.index('double FUN_00ec6054('):crt.index('\n', crt.index('float sqrt_004019b0('))],
            definition(source('src/staging/blk_00440000_od.cpp'), 'float __cdecl NiSqrt_004579e0(float value)'),
            definition(source('src/fallout_shared/tesland.cpp'), 'NiPoint3 NiPoint3::ProcessAndReturnValue_0053d280('),
            definition(point, 'float NiPoint3::ComputeMagnitude() const'),
            definition(point, 'NiPoint3 NiPoint3::CrossProduct('),
            definition(source(main + 'niparticle/nipsysgravityfieldmodifier_od_variant.cpp'),
                       'void NiPoint3::Unitize()'),
            transform[transform.index('#define XF_M3_ROW'):transform.index('#undef XF_M3_ROW') + len('#undef XF_M3_ROW')],
            definition(transform, 'void NiTransform::ResetToIdentity()'),
            definition(matrix, 'NiTransform NiTransform::operator*('),
            definition(source('src/fallout_shared/tesobjectweap.cpp'), 'void __cdecl NiSinCos_004169a0(float fRadians'),
            definition(matrix, 'void NiMatrix3::MakeRotation(float fAngle,float x'),
            quat[quat.index('static constexpr float g_fQuatPi'):quat.index('inline float NiSin(')],
        )), encoding='latin1')
        (out / 'screen_lod_bodies.inl').write_text('\n'.join((
            definition(source(main + 'nimain/niswitchnode.cpp'), 'NiSwitchNode::NiSwitchNode()'),
            method(geometry, 'template <class T, class TAlloc>\ninline T NiTArray<T, TAlloc>::RemoveAt('),
            definition(rtti, 'inline const NiRTTI* NiRTTI::GetBaseRTTI() const'),
            definition(rtti, 'inline bool NiObject::IsKindOfType('),
            definition(source(main + 'nimain/niobject.h'), 'NiObject* NiObject::DynamicCast('),
            definition(lod, 'bool NiLODNode::RegisterStreamables('),
            definition(lod, 'void NiLODNode::LinkObject('),
            definition(lod, 'void NiLODNode::UpdateWorldData('),
            definition(primitive, 'void NiBound::SetCenterAndRadius(const NiPoint3&'),
            definition(primitive, 'const NiBound& NiBound::operator=(const NiBound&'),
            definition(source('src/bsshader/bsorderednode.cpp'), 'inline bool NiBound::operator==('),
            source(main + 'nimain/nibound_h_unit.cpp').split('#include "../../../../include/NiTransform.h"')[1],
            dot[dot.index('#define M3_ROW_DOT_V'):dot.index('#undef M3_ROW_DOT_V') + len('#undef M3_ROW_DOT_V')],
            definition(source('src/bsshader/particleshaderproperty.cpp'), 'inline void NiPoint3::Set('),
            definition(decal, 'NiPoint3 NiPoint3::GetNegatedVector() const'),
            definition(decal, 'void NiMatrix3::SetCol(unsigned int uiCol, const float*'),
            definition(source('src/fallout_shared/bgsdestructibleobjectform.cpp'),
                       'NiMatrix3::NiMatrix3(const NiPoint3&'),
            definition(matrix, 'void NiMatrix3::GetRow('),
            definition(matrix, 'NiMatrix3 NiMatrix3::Transpose() const'),
            definition(dot, 'float NiPlane::Distance(const NiPoint3&'),
            definition(source('src/effectsetting.cpp'), 'double NiAbs_00408820(float fValue)'),
            definition(matrix, 'bool NiMatrix3::Inverse('),
            definition(source(scale + '.inl'), 'NiPoint3* NiPosData::ComputePositionAtTime('),
            definition(source(scale + '_h_unit.cpp'), 'NiPoint3 NiPosData::ComputePositionAtTime('),
            definition(source(main + 'nimain/console/nitransform.inl'), 'void NiTransform::CalculateInverse('),
            (support / 'fnv_win32_screen_lod.inl').read_text().replace('#include "NiLODNode.h"', ''),
        )), encoding='latin1')
        light = source(main + 'nimain/nilight.cpp')
        (out / 'menu_light_bodies.inl').write_text(
            light.replace('../../../../include/', '')
            + '\n' + method(source(main + 'nimain/nitarray.inl'), 'void NiDynamicEffect::IncRevisionID()')
            + '\n' + method(ni_geometry, 'void NiAVObject::CopyMembers_00a5ac90(')
            + '\n' + method(source(main + 'nimain/nicollisionobject.cpp'), 'void NiCollisionObject::SetSceneObject(')
            + '\n' + method(source(main + 'nimain/ninode.cpp'), 'void NiNode::CopyMemberData(')
            + '\n' + '\n'.join(source(main + 'nimain/ni' + kind + 'light.cpp')
                               for kind in ('ambient', 'point', 'spot')),
            encoding='latin1')
        fog = source(FOG)
        (out / 'menu_fog_bodies.inl').write_text(
            method(source(main + 'nisystem/console/nisystem.inl'), 'int __cdecl NiSprintf(')
            + '\n' + method(source(main + 'nimain/nicolor.cpp'), 'char* NiColor::GetViewerString(')
            + '\n' + fog[fog.index('// @fnv 0x00a99ed0'):], encoding='latin1')
        (out / 'menu_stencil_bodies.inl').write_text(
            source(STENCIL)
            + '\n' + definition(source(STENCIL_CTOR), 'NiStencilProperty::NiStencilProperty()')
            + '\n' + definition(source(main + 'nimain/nistencilproperty.cpp'),
                                'const NiRTTI* NiStencilProperty::GetRTTI() const'),
            encoding='latin1')
        from x86_av_palette import PALETTE
        from x86_scene_defaults import CULLING, GLOBALS, SHADE
        culling = source(CULLING)
        desc, = (s for s in source(GLOBALS).splitlines() if s.startswith('const NiRTTI g_cullingPropertyRTTI('))
        (out / 'menu_culling_property_bodies.inl').write_text(
            '#include "NiCullingProperty.h"\n' + desc + '\n'
            + definition(culling, 'const NiRTTI* __cdecl NiCullingProperty_GetRTTI()') + '\n'
            + culling[culling.index('#include "fnv_win32_scene_defaults.h"'):culling.index('void* __cdecl _NiMalloc_00aa1070(')],
            encoding='latin1')
        shade = source(SHADE)
        (out / 'menu_shade_bodies.inl').write_text(
            shade[shade.index('#include "fnv_win32_scene_defaults.h"'):], encoding='latin1')
        (out / 'menu_av_palette_bodies.inl').write_text(
            source(main + 'nimain/niavobjectpalette.cpp')
            + '\n#include "nitfixedstringmap.inl"\n#include "fnv_win32_palette.inl"\n'
            + definition(source(PALETTE), 'bool NiDefaultAVObjectPalette::RegisterStreamables('),
            encoding='latin1')
        clear = (ROOT / 'tools/x64/fnv_native_tes_world_scene.inl').read_text()
        (out / 'clear_z_bodies.inl').write_text(
            '#include "fnv_native_clear_z_node.h"\n'
            + next(line for line in clear.splitlines() if line.startswith('const NiRTTI clearZRTTI(')) + '\n'
            + clear[clear.index('BSClearZNode::BSClearZNode()'):clear.index('// 0x00bc2ae0')]
            + definition(source('src/staging/blk_00bc0000_o2.cpp'), 'NiObject* BSClearZNode::MakeClone('),
            encoding='latin1')
        face_node = source('src/fallout_shared/facegen/bsfacegenninode.cpp')
        (out / 'face_node_bodies.inl').write_text(
            face_node[face_node.index('// @fnv 0x006629e0'):face_node.index('// @fnv 0x006633f0')],
            encoding='latin1')
        face = source(FACE)
        alpha_init = face[face.index('    m_spAlpha = new NiAlphaProperty;'):
                          face.index('    pbasepixeldata = new NiPixelData(')]
        # These two units are not members of BSMenu or NiObject. Extract
        # only the native clone and startup bodies, as for ordered nodes.
        (out / 'menu_alpha_bodies.inl').write_text(
            source('src/gamebryo2.2/corelibs/nianimation/nitransformcontroller_types_NiCloningProcess.h')
            .replace('../../../../include/NiObjectNET.h', 'NiObjectNET.h')
            + '\n' + '\n'.join(method(source(path), name) for path, name in (
                (NET, 'void __fastcall AssignFixedString('),
                (NET, 'void NiObjectNET::CopyMemberData('),
                (NET, 'void NiObjectNET::ProcessClone('),
                (NET, 'void NiObjectNET::NiAlphaProperty_SetTestMode('),
                (WATER, 'void NiObjectNET::SetField_00439360('),
                (ALPHA, 'void NiAlphaProperty__SDMInit('),
                (ALPHA, 'void NiAlphaProperty__SDMShutdown('),
                (ALPHA, 'NiObject* __cdecl CreateNiAlphaProperty(')))
            + '\nnamespace FaceAlphaProbe {\n'
            + 'struct Manager { NiPointer<NiAlphaProperty> m_spAlpha; };\n'
            + 'static Manager* DAT_011d59e8;\n'
            + 'void Initialize(NiPointer<NiAlphaProperty>& m_spAlpha) {\n' + alpha_init + '}\n'
            + method(face, 'NiAlphaProperty* __cdecl BSFaceGenManager_GetHairTeethAlphaProperty(')
            + '\n}\n',
            encoding='latin1')
        # The ordered-node factory shares the cell descriptor and parent copy
        # with range nodes. Avoid pulling the rendering or physics units in.
        parent = (support / 'fnv_win32_range_clone.inl').read_text()
        cells = (support / 'fnv_native_cell_bounds.inl').read_text()
        (out / 'ordered_parent.inl').write_text('\n'.join((
            next(line for line in cells.splitlines() if line.startswith('extern const NiRTTI cellBSNodeType(')),
            'BSNiNode::~BSNiNode() = default;',
            definition(cells, 'const NiRTTI* BSNiNode::GetRTTI()'),
            definition(parent, 'void BSNiNode::CopyMemberData('),
            definition(parent, 'NiObject* BSNiNode::MakeClone('),
        )), encoding='latin1')
        (out / 'ordered_stream_bodies.inl').write_text(selected_bodies(sources, {
            'src/bsshader/bsorderednode.cpp': [
                'void BSOrderedNode::LoadBinary(', 'void BSOrderedNode::SaveBinary(',
                'void BSOrderedNode::GetViewerStrings('],
        }), encoding='latin1')
        # Use the game implementations without pulling the entire renderer
        # into this executable. Archive-level links still use every member.
        shader = sources / 'src/bsshader/bsshaderproperty.cpp'
        # Instantiate the actual NiTexture pointer operations without
        # pulling the water renderer into the stream round-trip fixture.
        water = source('src/bsshader/watershader.cpp')
        (out / 'texture_refcount_bodies.inl').write_text('\n'.join((
            definition(water, 'inline void NiTexture::IncRefCount()'),
            definition(water, 'inline void NiTexture::DecRefCount()'),
        )), encoding='latin1')
        body = shader.read_text(encoding='latin1')
        rtti = [line for line in body.splitlines() if line.startswith((
            'const NiRTTI BSShaderProperty::ms_RTTI(', 'const NiRTTI* NiShadeProperty::GetRTTI()',
            'const NiRTTI* BSShaderProperty::GetRTTI()'))]
        if len(rtti) != 3:
            raise ValueError('Shader descriptor or getter changed')
        lighting = (sources / 'src/bsshader/bsshaderlightingproperty.cpp').read_text(encoding='latin1')
        pp = (sources / 'src/bsshader/bsshaderpplightingproperty.cpp').read_text(encoding='latin1')
        for provider, cls in ((lighting, 'BSShaderLightingProperty'), (pp, 'BSShaderPPLightingProperty')):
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
            }) + '\n' + pp[pp.index('float DAT_011f9454,'):pp.index('// @fnv 0x00b671c0')], encoding='latin1')
    subprocess.run([
        cl, '/nologo', '/std:c++17', '/EHsc', '/MT', '/Zc:sizedDealloc-', '/MP4', '/FIintrin.h',
        *(['/DFNV_TEST_COMPILED_NIOBJECT',
           '/I' + str(headers / 'src/gamebryo2.2/corelibs/nimain'),
           *(str(niobject / (name + '.lib')) for name in ('NiRangeLODData', *PROVIDERS))] if niobject else []),
        '/I' + str(headers / 'include'), '/I' + str(headers / 'src/bsmenu'), '/I' + str(out),
        str(support / 'menu_smoke.cpp'),
        *(str(support / (name + '.cpp')) for name in SCENE_UNITS
          if name.startswith('fnv_native_') and not (niobject and name == 'fnv_native_allocator')),
        str(support / 'fnv_native_global_new.cpp'), str(maps),
        str(build / 'BSMain.lib'), str(build / 'BSCore.lib'), str(build / 'BSShader.lib'),
        '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86', 'advapi32.lib',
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
        if not all((provider / (name + '.lib')).is_file() for name in ('NiRangeLODData', *PROVIDERS)):
            parser.error('Run tools/build_niobject.py first')
    with TemporaryDirectory(prefix='fnv-menu-') as temp:
        run(MODULE_BUILD, Path(temp), niobject=provider)
