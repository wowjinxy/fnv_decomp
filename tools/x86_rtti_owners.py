"""Use the existing native NiRTTI objects instead of a second CRT initializer."""
from x86_doors import block, edit

# 00A7B610 writes (name, parent), not two strings. These records already
# have a typed owner in the Win32 link. Keep cases with mismatched parents
# or remaining GlobalObject consumers out of this table.
# PC destination, type, base type, optional recovered global name.
OWNERS = {
    'global_object_initializers': (
        ('01203340', 'BSPSysMultiTargetEmitterCtlr', 'NiPSysEmitterCtlr', None),
        ('01203110', 'BSParticleSystemManager', 'NiNode', None),
        ('0120436c', 'BSMasterParticleSystem', 'NiNode', None),
        ('011d5bf8', 'BSFaceGenNiNode', 'NiNode', None),
        ('01202de8', 'BSValueNode', 'BSNiNode', None),
        ('01204390', 'BSPSysSimpleColorModifier', 'NiPSysModifier', None),
        ('01202810', 'BSMultiBound', 'NiObject', None),
        ('01202818', 'BSMultiBoundOBB', 'BSMultiBoundAABB', 'BSMultiBoundOBB_ms_RTTI'),
        ('01202820', 'BSMultiBoundAABB', 'BSMultiBoundShape', None),
        ('01202de0', 'BSXFlags', 'NiIntegerExtraData', None),
        ('01202df8', 'BSTempNodeManager', 'NiNode', None),
        ('01202e00', 'BSTempNode', 'NiNode', None),
        ('01202e0c', 'BSRangeNode', 'BSNiNode', None),
        ('01202e7c', 'BSBlastNode', 'BSRangeNode', None),
        ('01202e84', 'BSDebrisNode', 'BSRangeNode', None),
        ('01202e8c', 'BSDamageStage', 'BSRangeNode', None),
        ('01202e74', 'BSMultiBoundNode', 'BSNiNode', None),
        ('012030c0', 'BSMultiBoundShape', 'NiObject', None),
        ('01203108', 'BSMultiBoundSphere', 'BSMultiBoundShape', None),
        ('01203180', 'BSSceneGraph', 'NiNode', None),
        ('012031c4', 'BSFurnitureMarker', 'NiExtraData', None),
        ('012031e8', 'BSBound', 'NiExtraData', None),
        ('01204380', 'BSNiNode', 'NiNode', None),
        ('01204398', 'BSMultiBoundCapsule', 'BSMultiBoundShape', None),
        ('012043a4', 'BSWArray', 'NiIntegersExtraData', None),
        ('012043d4', 'BSDecalPlacementVectorExtraData', 'NiIntegerExtraData', None),
        ('012043dc', 'BSReference', 'NiObject', None),
        ('012043e4', 'BSNodeReferences', 'NiObject', None),
    ),
    'global_object_initializers_o2': (
        ('011f5e38', 'NiMaterial', None, None),
        ('011f6048', 'NiSingleShaderMaterial', 'NiMaterial', 'NiSingleShaderMaterial_ms_RTTI'),
        ('011f5afc', 'NiTask', 'NiObject', None),
        ('01202580', 'NiPSysUpdateTask', 'NiTask', 'NiPSysUpdateTask_ms_RTTI'),
        ('01201f84', 'BSOrderedNode', 'BSNiNode', 'BSOrderedNode_ms_RTTI'),
        ('011f4884', 'NiGeometryData', 'NiObject', None),
        ('011f4acc', 'NiGeometry', 'NiAVObject', None),
        ('011f5b70', 'NiTriBasedGeom', 'NiGeometry', None),
        ('011f4a40', 'NiTriShape', 'NiTriBasedGeom', None),
        ('011f4a20', 'NiTriStrips', 'NiTriBasedGeom', None),
        ('011f5b48', 'NiScreenElements', 'NiTriShape', 'NiScreenElements_ms_RTTI'),
        ('011f5e5c', 'NiScreenGeometry', 'NiTriShape', None),
        ('011f5e54', 'NiScreenGeometryData', 'NiTriShapeData', 'NiScreenGeometryData_ms_RTTI'),
        ('011f5b90', 'NiTriBasedGeomData', 'NiGeometryData', None),
        ('011f4a88', 'NiTriShapeData', 'NiTriBasedGeomData', None),
        ('011f4a70', 'NiTriStripsData', 'NiTriBasedGeomData', None),
        ('011f5af4', 'NiTriShapeDynamicData', 'NiTriShapeData', None),
        ('011f5e8c', 'NiTriStripsDynamicData', 'NiTriStripsData', None),
        ('011f5b50', 'NiScreenElementsData', 'NiTriShapeData', 'NiScreenElementsData_ms_RTTI'),
        ('011f5ef0', 'NiParticlesData', 'NiGeometryData', None),
        ('011f5f64', 'NiParticles', 'NiGeometry', None),
        ('011f5f14', 'NiParticleMeshes', 'NiParticles', 'NiParticleMeshes_ms_RTTI'),
        ('011f5f0c', 'NiParticleMeshesData', 'NiParticlesData', 'NiParticleMeshesData_ms_RTTI'),
        ('01202558', 'NiPSysData', 'NiParticlesData', None),
        ('012024e0', 'NiParticleSystem', 'NiParticles', None),
        ('01202560', 'BSStripParticleSystem', 'NiParticleSystem', None),
        ('012027c0', 'NiMeshPSysData', 'NiPSysData', None),
        ('012027d0', 'NiPSysModifier', 'NiObject', None),
        ('012026b8', 'NiPSysPositionModifier', 'NiPSysModifier', 'NiPSysPositionModifier_ms_RTTI'),
        ('012027c8', 'NiPSysModifierCtlr', 'NiSingleInterpController', None),
        ('012024e8', 'NiPSysEmitterCtlr', 'NiPSysModifierCtlr', None),
        ('011f49a4', 'NiTexturingProperty', 'NiProperty', 'NiTexturingProperty_ms_RTTI'),
        ('012027e0', 'NiPSysFieldModifier', 'NiPSysModifier', None),
        ('012027a8', 'NiPSysAirFieldModifier', 'NiPSysFieldModifier', None),
        ('01202548', 'NiPSysGravityModifier', 'NiPSysModifier', None),
        ('01202528', 'NiPSysRotationModifier', 'NiPSysModifier', None),
        ('012027f0', 'NiPSysModifierBoolCtlr', 'NiPSysModifierCtlr', None),
        ('012026d0', 'NiPSysModifierActiveCtlr', 'NiPSysModifierBoolCtlr', 'NiPSysModifierActiveCtlr_ms_RTTI'),
        ('012027f8', 'NiPSysModifierFloatCtlr', 'NiPSysModifierCtlr', None),
        ('012027b8', 'NiPSysAirFieldAirFrictionCtlr', 'NiPSysModifierFloatCtlr', 'NiPSysAirFieldAirFrictionCtlr_ms_RTTI'),
        ('012027b0', 'NiPSysAirFieldInheritVelocityCtlr', 'NiPSysModifierFloatCtlr', None),
        ('012027a0', 'NiPSysAirFieldSpreadCtlr', 'NiPSysModifierFloatCtlr', None),
        ('01202758', 'NiPSysEmitterDeclinationCtlr', 'NiPSysModifierFloatCtlr', 'NiPSysEmitterDeclinationCtlr_ms_RTTI'),
        ('01202750', 'NiPSysEmitterDeclinationVarCtlr', 'NiPSysModifierFloatCtlr', None),
        ('01202748', 'NiPSysEmitterInitialRadiusCtlr', 'NiPSysModifierFloatCtlr', None),
        ('01202740', 'NiPSysEmitterLifeSpanCtlr', 'NiPSysModifierFloatCtlr', 'NiPSysEmitterLifeSpanCtlr_ms_RTTI'),
        ('01202738', 'NiPSysEmitterPlanarAngleCtlr', 'NiPSysModifierFloatCtlr', None),
        ('01202730', 'NiPSysEmitterPlanarAngleVarCtlr', 'NiPSysModifierFloatCtlr', None),
        ('01202728', 'NiPSysEmitterSpeedCtlr', 'NiPSysModifierFloatCtlr', None),
        ('01202720', 'NiPSysFieldAttenuationCtlr', 'NiPSysModifierFloatCtlr', None),
        ('01202718', 'NiPSysFieldMagnitudeCtlr', 'NiPSysModifierFloatCtlr', 'NiPSysFieldMagnitudeCtlr_ms_RTTI'),
        ('01202710', 'NiPSysFieldMaxDistanceCtlr', 'NiPSysModifierFloatCtlr', None),
        ('01202700', 'NiPSysGravityStrengthCtlr', 'NiPSysModifierFloatCtlr', None),
        ('012026f0', 'NiPSysInitialRotAngleCtlr', 'NiPSysModifierFloatCtlr', 'NiPSysInitialRotAngleCtlr_ms_RTTI'),
        ('012026e8', 'NiPSysInitialRotAngleVarCtlr', 'NiPSysModifierFloatCtlr', None),
        ('012026e0', 'NiPSysInitialRotSpeedCtlr', 'NiPSysModifierFloatCtlr', 'NiPSysInitialRotSpeedCtlr_ms_RTTI'),
        ('012026d8', 'NiPSysInitialRotSpeedVarCtlr', 'NiPSysModifierFloatCtlr', 'NiPSysInitialRotSpeedVarCtlr_ms_RTTI'),
        ('01202540', 'NiPSysEmitter', 'NiPSysModifier', None),
        ('01202500', 'NiPSysMeshEmitter', 'NiPSysEmitter', None),
        ('011f3748', 'NiFloatData', 'NiObject', 'NiFloatData_ms_RTTI'),
        ('011f3750', 'NiColorData', 'NiObject', 'NiColorData_ms_RTTI'),
        ('011f3f68', 'NiPosData', 'NiObject', None),
        ('011f3f50', 'NiRotData', 'NiObject', 'NiRotData_ms_RTTI'),
        ('011f3fbc', 'NiTransformData', 'NiObject', 'NiTransformData_ms_RTTI'),
        ('011f3f60', 'NiQuaternionInterpolator', 'NiKeyBasedInterpolator', 'NiQuaternionInterpolator_ms_RTTI'),
        ('011f3f70', 'NiPoint3Interpolator', 'NiKeyBasedInterpolator', None),
        ('011f3730', 'NiColorInterpolator', 'NiKeyBasedInterpolator', 'NiColorInterpolator_ms_RTTI'),
        ('011f3738', 'NiFloatInterpolator', 'NiKeyBasedInterpolator', None),
        ('011f3f30', 'NiStringPalette', 'NiObject', None),
        ('011f3f00', 'BSAnimNotes', 'NiObject', None),
        ('011f3ef8', 'BSAnimNote', 'NiObject', None),
        ('011f3ef0', 'BSGrabIKNote', 'BSAnimNote', None),
        ('011f3ee8', 'BSLookIKNote', 'BSAnimNote', None),
        ('011f4200', 'NiInterpolator', 'NiObject', None),
        ('011f3f90', 'NiLookAtInterpolator', 'NiInterpolator', None),
        ('011f36fc', 'NiBlendInterpolator', 'NiInterpolator', None),
        ('011f371c', 'NiBlendAccumTransformInterpolator', 'NiBlendInterpolator', 'NiBlendAccumTransformInterpolator_ms_RTTI'),
        ('011f3e58', 'NiBlendFloatInterpolator', 'NiBlendInterpolator', None),
        ('011f407c', 'NiBlendBoolInterpolator', 'NiBlendInterpolator', None),
        ('011f406c', 'NiBlendPoint3Interpolator', 'NiBlendInterpolator', None),
        ('011f4064', 'NiBlendQuaternionInterpolator', 'NiBlendInterpolator', None),
        ('011f4074', 'NiBlendColorInterpolator', 'NiBlendInterpolator', 'NiBlendColorInterpolator_ms_RTTI'),
        ('011f3e64', 'NiBlendTransformInterpolator', 'NiBlendInterpolator', None),
        ('011f3ed0', 'BSBlendTreadTransfInterpolator', 'NiBlendInterpolator', 'BSBlendTreadTransfInterpolator_ms_RTTI'),
        ('011f3ed8', 'BSTreadTransfInterpolator', 'NiKeyBasedInterpolator', 'BSTreadTransfInterpolator_ms_RTTI'),
        ('011f4034', 'NiBSplineData', 'NiObject', 'NiBSplineData_ms_RTTI'),
        ('011f403c', 'NiBSplineBasisData', 'NiObject', None),
        ('011f3740', 'NiKeyBasedInterpolator', 'NiInterpolator', None),
        ('011f3e50', 'NiTransformInterpolator', 'NiKeyBasedInterpolator', None),
        ('011f3ee0', 'BSRotAccumTransfInterpolator', 'NiTransformInterpolator', None),
        ('011f3f38', 'NiSequenceStreamHelper', 'NiObjectNET', None),
        ('011f3f48', 'NiSequence', 'NiObject', 'NiSequence_ms_RTTI'),
        ('011f3fb4', 'NiKeyframeManager', 'NiTimeController', 'NiKeyframeManager_ms_RTTI'),
        ('011f4084', 'NiAlphaController', 'NiFloatInterpController', 'NiAlphaController_ms_RTTI'),
        ('011f3f10', 'NiUVData', 'NiObject', None),
        ('011f4a5c', 'NiMaterialProperty', 'NiProperty', 'NiMaterialProperty_ms_RTTI'),
        ('011f3f28', 'NiTextKeyExtraData', 'NiExtraData', None),
        ('011f36b4', 'NiInterpController', 'NiTimeController', None),
        ('011f3714', 'NiSingleInterpController', 'NiInterpController', None),
        ('011f36ec', 'NiTransformController', 'NiSingleInterpController', None),
        ('011f4220', 'NiFloatInterpController', 'NiSingleInterpController', None),
        ('011f4238', 'NiPoint3InterpController', 'NiSingleInterpController', None),
        ('011f3fa0', 'NiLightDimmerController', 'NiFloatInterpController', 'NiLightDimmerController_ms_RTTI'),
        ('011f3fa8', 'NiLightColorController', 'NiPoint3InterpController', None),
        ('011f3f88', 'NiMaterialColorController', 'NiPoint3InterpController', None),
        ('011f4218', 'NiExtraDataController', 'NiSingleInterpController', None),
        ('011f3e6c', 'NiFloatExtraDataController', 'NiExtraDataController', None),
        ('011f3fdc', 'NiColorExtraDataController', 'NiExtraDataController', None),
        ('011f3fcc', 'NiFloatsExtraDataController', 'NiExtraDataController', None),
        ('011f3fc4', 'NiFloatsExtraDataPoint3Controller', 'NiExtraDataController', None),
        ('011f4054', 'NiBoolData', 'NiObject', 'NiBoolData_ms_RTTI'),
        ('011f404c', 'NiBoolInterpolator', 'NiKeyBasedInterpolator', None),
        ('011f4044', 'NiBoolTimelineInterpolator', 'NiBoolInterpolator', 'NiBoolTimelineInterpolator_ms_RTTI'),
        ('011f4230', 'NiFloatController', 'NiTimeController', None),
        ('011f4228', 'NiBoolInterpController', 'NiSingleInterpController', None),
        ('011f3f08', 'NiVisController', 'NiBoolInterpController', None),
        ('011f3ec8', 'BSFrustumFOVController', 'NiFloatInterpController', 'BSFrustumFOVController_ms_RTTI'),
        ('01201f90', 'BSMaterialEmittanceMultController', 'NiFloatInterpController', None),
        ('01201f9c', 'BSRefractionFirePeriodController', 'NiFloatInterpController', 'BSRefractionFirePeriodController_ms_RTTI'),
        ('01201fa8', 'BSRefractionStrengthController', 'NiFloatInterpController', None),
        ('011f3f18', 'NiUVController', 'NiTimeController', None),
        ('011f3f58', 'NiRollController', 'NiFloatController', None),
        ('011f3f98', 'NiLookAtController', 'NiTimeController', 'NiLookAtController_ms_RTTI'),
        ('011f3f80', 'NiPathController', 'NiTimeController', None),
        ('011f4280', 'NiAVObject', 'NiObjectNET', None),
        ('011f4418', 'NiObject', None, None),
        ('011f4428', 'NiNode', 'NiAVObject', None),
        ('011f444c', 'NiSourceTexture', 'NiTexture', None),
        ('011f450c', 'NiTexture', 'NiObjectNET', None),
        ('011f4758', 'NiRenderer', 'NiObject', None),
        ('011f4a18', 'NiCamera', 'NiAVObject', None),
        ('011f4988', 'NiDynamicEffect', 'NiAVObject', None),
        ('011f4a28', 'NiLight', 'NiDynamicEffect', None),
        ('011f4a30', 'NiAdditionalGeometryData', 'NiObject', None),
        ('011f4aac', 'BSPackedAdditionalGeometryData', 'NiAdditionalGeometryData',
         'BSPackedAdditionalGeometryData_ms_RTTI'),
        ('011f4a68', 'NiDirectionalLight', 'NiLight', None),
        ('011f4a98', 'NiPointLight', 'NiLight', None),
        ('011f4aa0', 'NiBillboardNode', 'NiNode', None),
        ('011f5b24', 'NiSkinData', 'NiObject', None),
        ('011f5b2c', 'NiSkinInstance', 'NiObject', None),
        ('011f5b1c', 'NiSkinPartition', 'NiObject', None),
        ('011f49d8', 'BSDismemberSkinInstance', 'NiObject', None),
        ('011f5ec4', 'NiSpotLight', 'NiPointLight', 'NiSpotLight_ms_RTTI'),
        ('011f5f6c', 'NiAmbientLight', 'NiLight', None),
        ('011f5f04', 'NiPersistentSrcTextureRendererData', 'NiObject', None),
        ('0126f9f8', 'NiDX9PersistentSrcTextureRendererData', 'NiPersistentSrcTextureRendererData', None),
        ('011f5e6c', 'NiScreenSpaceCamera', 'NiCamera', 'NiScreenSpaceCamera_ms_RTTI'),
        ('011f5ee0', 'NiScreenTexture', 'NiObject', None),
        ('011f5f48', 'NiDitherProperty', 'NiProperty', 'NiDitherProperty_ms_RTTI'),
        ('011f5ecc', 'NiSpecularProperty', 'NiProperty', 'NiSpecularProperty_ms_RTTI'),
        ('011f4430', 'NiVertexColorProperty', 'NiProperty', None),
        ('011f4408', 'NiAlphaProperty', 'NiProperty', 'NiAlphaProperty_ms_RTTI'),
        ('011f4a0c', 'NiStencilProperty', 'NiProperty', None),
        ('011f5b58', 'NiAVObjectPalette', 'NiObject', None),
        ('011f4a04', 'NiDefaultAVObjectPalette', 'NiAVObjectPalette', 'NiDefaultAVObjectPalette_ms_RTTI'),
        ('011f5f34', 'NiFogProperty', 'NiProperty', None),
        ('012007e0', 'BSFogProperty', 'NiFogProperty', 'BSFogProperty_ms_RTTI'),
        ('01200444', 'BSTextureSet', 'NiObject', None),
        ('0120044c', 'BSShaderTextureSet', 'BSTextureSet', 'BSShaderTextureSet_ms_RTTI'),
        ('011f4a38', 'NiStringExtraData', 'NiExtraData', None),
        ('011f4a80', 'NiExtraData', 'NiObject', None),
        ('011f4a90', 'NiPixelData', 'NiObject', 'NiPixelData_ms_RTTI'),
        ('011f4ab8', 'NiBinaryExtraData', 'NiExtraData', None),
        ('011f5b60', 'NiFloatsExtraData', 'NiExtraData', 'NiFloatsExtraData_ms_RTTI'),
        ('011f5b68', 'NiColorExtraData', 'NiExtraData', 'NiColorExtraData_ms_RTTI'),
        ('011f5b78', 'NiVertWeightsExtraData', 'NiExtraData', None),
        ('011f5d00', 'Ni2DBuffer', 'NiObject', None),
        ('011f5d08', 'NiShader', None, None),
        ('0126f754', 'NiD3DShader', 'NiD3DShaderInterface', None),
        ('0126f9f0', 'NiDX9ErrorShader', 'NiD3DShader', None),
        ('0126f75c', 'NiD3DShaderInterface', 'NiShader', None),
        ('011f5e84', 'NiVectorExtraData', 'NiExtraData', 'NiVectorExtraData_ms_RTTI'),
        ('011f5eac', 'NiSwitchStringExtraData', 'NiExtraData', 'NiSwitchStringExtraData_ms_RTTI'),
        ('011f5eb4', 'NiSwitchNode', 'NiNode', None),
        ('011f5ebc', 'NiStringsExtraData', 'NiExtraData', 'NiStringsExtraData_ms_RTTI'),
        ('011f5ed8', 'NiSortAdjustNode', 'NiNode', 'NiSortAdjustNode_ms_RTTI'),
        ('011f5ee8', 'NiScreenLODData', 'NiLODData', 'NiScreenLODData_ms_RTTI'),
        ('011f5f1c', 'NiLODNode', 'NiSwitchNode', 'NiLODNode_ms_RTTI'),
        ('011f5f24', 'NiIntegersExtraData', 'NiExtraData', None),
        ('011f5f2c', 'NiIntegerExtraData', 'NiExtraData', None),
        ('011f5f40', 'NiFloatExtraData', 'NiExtraData', 'NiFloatExtraData_ms_RTTI'),
        ('011f5f54', 'NiBSPNode', 'NiNode', 'NiBSPNode_ms_RTTI'),
        ('011f5f5c', 'NiBooleanExtraData', 'NiExtraData', None),
        ('011f603c', 'NiDepthStencilBuffer', 'Ni2DBuffer', 'NiDepthStencilBuffer_ms_RTTI'),
        ('011f9140', 'BSFadeNode', 'NiNode', None),
        ('01201f74', 'BSClearZNode', 'NiNode', 'BSClearZNode_ms_RTTI'),
        ('0126f0f0', 'NiDX9Renderer', 'NiRenderer', None),
        ('0126f59c', 'NiDX92DBufferData', None, None),
        ('0126f5ac', 'NiDX9DepthStencilBufferData', 'NiDX92DBufferData', None),
        ('0126f5b4', 'NiDX9ImplicitDepthStencilBufferData', 'NiDX9DepthStencilBufferData', None),
        ('0126f5c4', 'NiDX9AdditionalDepthStencilBufferData', 'NiDX9DepthStencilBufferData', None),
        ('0126f9a4', 'NiD3DShaderProgram', 'NiGPUProgram', None),
        ('0126f9ac', 'NiD3DPixelShader', 'NiD3DShaderProgram', None),
        ('0126f9b4', 'NiD3DVertexShader', 'NiD3DShaderProgram', None),
        ('012708ec', 'NiRenderTargetGroup', 'NiObject', 'NiRenderTargetGroup_ms_RTTI'),
        ('01270908', 'NiSCMExtraData', 'NiExtraData', 'NiSCMExtraData_ms_RTTI'),
        ('01270910', 'NiGPUProgram', None, None),
    ),
}


MAIN = 'src/gamebryo2.2/corelibs/nimain/'
TRACK = 'src/gamebryo2.2/corelibs/nianimation/nifloatdata.cpp'
TITLE = 'NiViewerStrings_NiGetViewerString_Title'


def viewer_type(text, cls, old):
    # PC reads the name of the declaring class, even on a subclass.
    text = edit(text, 'char* __cdecl _FUN_00a7d330(GlobalObjectO2_00a7b610* object);', '')
    text = edit(text, old, f'{TITLE}(self->{cls}::GetRTTI()->m_pcName)')
    return '#include "NiRTTI.h"\n#include "NiViewerStrings.h"\n' + text


def consumers(text, path):
    if path == MAIN + 'niswitchstringextradata.cpp':
        # Keep the unrelated 00A918E0 destructor between switch routines.
        text = block(text, 'extern NiRTTI NiSwitchStringExtraData_ms_RTTI;',
                     'void __cdecl ReleaseObjectArray(void*);', '')
        head, marker, tail = text.partition('// NiExtraData viewer strings are not yet declared by the shared header.')
        addresses = [line.split()[2] for line in tail.splitlines() if line.startswith('// @fnv ')]
        if not marker or addresses != ['0x00a93a60', '0x00a93680', '0x00a937a0',
                                        '0x00a939d0', '0x00a938d0', '0x00a93930']:
            raise ValueError('Review NiSwitchStringExtraData ownership')
        if not tail.rstrip().endswith('NiBinaryStreamLoad(kStream.m_pkIstr, &m_uiIndex, 1);\n}'):
            raise ValueError('Unexpected code after NiSwitchStringExtraData::LoadBinary')
        return head
    if path == MAIN + 'niintegersextradata_o2_variant.cpp':
        # 00A99940 returns 011F5F24, the descriptor itself, not the
        # address of a string variable. The native virtual is its owner.
        return block(text, 'extern char const* const g_012043a4_arg1;',
                     'extern "C" void __cdecl NiFreeAlias(void* p);', '')
    if path.startswith('include/BSMultiBound') or path.startswith('src/fallout_shared/'):
        text = bound_viewers(text, path)
    # Several recovered "string" arguments are actually addresses of the
    # parent descriptor. The virtual getters already return those addresses.
    if path == 'src/gamebryo2.2/corelibs/niconsolerenderer/nid3dshaderinterface.cpp':
        return block(text, 'extern const char* const g_011f603c_arg1;',
                     'extern const char* const g_0126f75c_arg1;', '')  # Ni2DBuffer
    if path == MAIN + 'niavobject.cpp':
        return block(text, 'extern char const* const g_011f4428_arg1;',
                     'extern const void* DAT_011f9140;', '')  # NiAVObject
    if path == MAIN + 'nirenderer.cpp':
        text = block(text, 'extern char const* const g_0126f0f0_arg1;',
                     'void __stdcall AppendCameraPathEntries(', '')
        text = edit(text, 'char* __cdecl _FUN_00a7d330(const char*);',
                    '#include "NiRTTI.h"\n#include "NiViewerStrings.h"')
        return edit(text, '_FUN_00a7d330(g_0126f0f0_arg1)', TITLE + '(NiRenderer::ms_RTTI.m_pcName)')
    if path == MAIN + 'niextradata.cpp':  # 00A7B580
        text = block(text, 'extern const char* const g_01270908_arg1;',
                     '// @fnv 0x00a7b580', '#include "NiRTTI.h"\n#include "NiViewerStrings.h"\n')
        text = edit(text, TITLE + '(g_01270908_arg1)', TITLE + '(self->NiExtraData::GetRTTI()->m_pcName)')
        return edit(text, 'NiGetViewerString_00a7d5e0(DAT_01097790,', 'NiGetViewerString_00a7d5e0("m_pcName",')
    if path == MAIN + 'niintegerextradata.cpp':  # 00A99C60, 00A99D70
        text = block(text, 'extern char const* const g_01202de0_arg1;', 'extern int DAT_010a0d24;', '')
        text = block(text, '// NiExtraData has no shared declaration', '// Appends the base viewer strings',
                     '#include "NiRTTI.h"\n#include "NiViewerStrings.h"\n'
                     'void __fastcall GetExtraDataViewerStrings(NiExtraData*, void*, StrArr*);\n\n')
        text = block(text, '    typedef void (__thiscall* GetBaseViewerStrings)', '    unsigned int index = apViewerStrings->m_usSize;',
                     '    GetExtraDataViewerStrings(data, nullptr, apViewerStrings);\n'
                     f'    char* pString = {TITLE}(data->NiIntegerExtraData::GetRTTI()->m_pcName);\n\n')
        return text
    # The five recovered alternate getters have no consumers. Their real
    # virtual implementations already return the descriptors listed above.
    if path == 'src/fallout_shared/tes.cpp':  # 00450620
        return block(text, 'struct GlobalObject_00a7b610\n',
                     'extern "C" void __cdecl FUN_00c44e20(BSTempNodeManager*);', '')
    if path == 'src/fallout_shared/tesimagespacemodifier.cpp':  # 0052CF80
        return block(text, 'struct GlobalObjectO2_00a7b610;', 'extern NiRTTI NiColorData_ms_RTTI;', '')
    if path == 'src/fallout_shared/tesland_od_variant.cpp':  # 00539FC0
        return block(text, 'struct GlobalObjectO2_00a7b610;', 'void __cdecl operator delete(void* p, size_t size);', '')
    if path == 'src/staging/blk_00e60000_o2.cpp':  # 00E7CD30
        return block(text, 'class GlobalObjectO2_00a7b610;', 'class FUN_00e7a5e0_Object\n', '')
    if path == TRACK:  # 00A3D050
        text = block(text, 'struct GlobalObjectO2_00a7b610\n', 'void __stdcall AppendCameraPathEntries(', '')
        return viewer_type(text, 'NiFloatData', '_FUN_00a7d330(NiFloatData_ms_RTTI)')
    if path == MAIN + 'nifloatextradata.cpp':  # 00A9A420 and 00A9A520
        text = block(text, 'struct GlobalObjectO2_00a7b610\n', 'extern void* DAT_010a0ec4;', '')
        return viewer_type(text, 'NiFloatExtraData',
                           '_FUN_00a7d330(reinterpret_cast<GlobalObjectO2_00a7b610*>('
                           '*reinterpret_cast<unsigned int*>(&NiFloatExtraData_ms_RTTI)))')
    # Native virtuals now supply the complete title + State and title +
    # File: sequences. Neither untyped alternate viewer has a caller.
    if path == MAIN + 'nitexture.cpp':  # 00A62A40
        return block(text, 'struct ActorCombatGroup;\ntemplate <class T, class A> struct ViewerFieldArray',
                     'struct TexInfo\n', '')
    if path == 'src/staging/blk_00a60000_o2.cpp':  # 00A60770
        return block(text, 'class GlobalObjectO2_00a7b610;', 'namespace A61F {', '')
    if path == MAIN + 'nistream.cpp':  # 00A63D10: compare descriptor identity, not names.
        text = block(text, 'struct Link\n', 'struct Item\n', '')
        text = edit(text, 'virtual Link* Query();', 'virtual const NiRTTI* Query();')
        text = edit(text, 'Link* value = item->Query();', 'const NiRTTI* value = item->Query();')
        text = edit(text, '(Link*)&g_011f4280', '&FnvStartup::NiAVObjectRTTI')
        text = edit(text, 'value = value->unk04;', 'value = value->m_pkBaseRTTI;')
        return '#include "NiRTTI.h"\nnamespace FnvStartup { extern const NiRTTI NiAVObjectRTTI; }\n' + text
    return text


def bound_viewers(text, path):
    for suffix in ('Shape', 'AABB', 'OBB', 'Sphere', 'Capsule'):
        if path == f'include/BSMultiBound{suffix}.h':
            decl = '    void GetViewerStrings(NiViewerStringsArray*) override;\n'
            if suffix == 'Shape':
                decl += '    const NiRTTI* GetRTTI() const override;\n'
                # 010C2324 slots 35, 36, 43, 44 point to __purecall.
                for sig in ('int GetShapeType()', 'float GetRadius() const',
                            'int GetDebugGeomShapeSize()'):
                    text = edit(text, f'    virtual {sig};', f'    virtual {sig} = 0;')
                text = edit(text, '    virtual void vf43();', '    virtual int vf43() = 0;')
            elif suffix == 'AABB':
                # 00471840 / 004A7030. OBB inherits both.
                decl += '    int vf43() override { return 24; }\n'
                text = edit(text, '    virtual int GetDebugGeomShapeSize();',
                            '    int GetDebugGeomShapeSize() override;')
            elif suffix in ('Sphere', 'Capsule'):
                # 009B3120 / 009CBB10. Keep slot 43 unnamed until its callers establish the units.
                decl += ('    int vf43() override { return 2; }\n'
                         '    int GetDebugGeomShapeSize() override { return 3; }\n')
            return edit(text, 'public:\n', 'public:\n' + decl)
    if path == 'src/fallout_shared/bgsprimitive.cpp':
        text = block(text, 'extern int BSMultiBoundOBB_ms_RTTI;', '// @fnv 0x00c365e0', '')
        text = block(text, 'extern char const* const g_01202820_arg1;', '// Returns the logical negation of color equality.', '')
        text = block(text, 'extern char const* const g_01202818_arg1;\n\nstruct FUN_004a7020_shell', '// @fnv 0x004a7130', '')
        text = block(text, 'extern "C" void* g_01203108;', 'namespace fnv_004a7c20 {', '')
        text = block(text, 'struct FUN_00c4fab0_shell\n{\n    void __thiscall AppendCameraPathEntries', 'struct FUN_00c4fa10_shell\n', '')
        text = block(text, 'namespace fnv_00c38220 {', 'namespace fnv_00c4f620 {', '')
        return block(text, 'struct NodeArgB9733\n', 'struct Point2_construct_shell\n', '')
    if path == 'src/fallout_shared/bgsprimitive_ob1_variant.cpp':
        return block(text, 'extern int BSMultiBoundOBB_ms_RTTI;', '// Previous geometry reconstruction', '')
    if path == 'src/fallout_shared/tesleveledlist.cpp':
        return block(text, 'extern "C" void* g_01204398;', '// Keep the scalar-deletion entry', '')
    if path == 'src/fallout_shared/tesleveledlist_ob1_variant.cpp':
        # FormatToBuffer and both CreateDebugString overloads have external
        # callers. Keep them even after retiring the unrelated modifier view.
        # With no local call MSVC otherwise drops all three inline bodies.
        text = edit(text, 'inline char* NiPoint3::FormatToBuffer(', 'char* NiPoint3::FormatToBuffer(')
        text = edit(text, 'inline char* CreateDebugString(', 'char* CreateDebugString(', 2)
        tail = '    apStrings->Add(CreateDebugString(str_01015a9c, GetAttributeStrength()));\n}'
        return edit(block(text, 'class NiBaseModifier\n', tail, ''), tail, '')
    return text


def rtti_owners(text, path):
    for unit, rows in OWNERS.items():
        header = path == f'include/original_{unit}.h'
        if not header and path != f'src/generated/{unit}.cpp':
            continue
        wrapper = 'GlobalObjectO2' if unit.endswith('_o2') else 'GlobalObject'
        for key, _, parent, symbol in rows:
            decl = f'{wrapper}_00a7b610 {symbol or "g_" + key}'
            if header:
                text = edit(text, f'extern {decl};', '')
            else:
                base = f'g_{key}_arg1' if parent else '(const char*)0'
                text = edit(text, f'{decl}(g_{key}_arg0, {base});', '')
    return consumers(text, path)
