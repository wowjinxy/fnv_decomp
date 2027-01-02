// Main INI strings (0045CFE0), not game-setting or preference entries.
FNV_SETTING(011ded5c, Main, "sStartingCell:General", "")
FNV_SETTING(011deb48, Main, "sStartingWorld:General", "")
FNV_SETTING(011dee8c, Main, "sStartingCellX:General", "")
FNV_SETTING(011debc4, Main, "sStartingCellY:General", "")
// TESDataHandler::CompileFiles, 00F38F30 and 00F38F60. Only the first
// warning takes a filename; the summary ends in a PC line break.
FNV_SETTING(011c4024, Main, "sMasterMismatchWarning:GeneralWarnings",
    "One of the files that \"%s\" is dependent on has changed since the last save.")
FNV_SETTING(011c4048, Main, "sGeneralMasterMismatchWarning:GeneralWarnings",
    "One or more plugins could not find the correct versions of the master files they depend on. "
    "Errors may occur during load or game play. Check the \"Warnings.txt\" file for more information.\r\n")
// Main float registrations (0044F440); both timing and animation use 011C5724.
FNV_SETTING(011c5724, Main, "fAnimationMult:General", 1.0f)
FNV_SETTING(011c56fc, Main, "fAnimationDefaultBlend:General", 0.2f)
FNV_SETTING(011c5740, Main, "fMenuModeAnimBlend:Interface", 0.0f)
FNV_SETTING(011e0474, Main, "fAimChaseLookingMult:Combat", 3.0f)
// PC 00F9E3C0, threshold for station static in 00833D00.
FNV_SETTING(011dd580, Main, "fRadioStaticAtOuterRadiusPct:Audio", 0.1f)
// F9E420 / F9E450: station update uses max for cutoff and both for attenuation.
FNV_SETTING(011dd5b0, Main, "fCreatureRadioMin:Audio", 200.0f)
FNV_SETTING(011dd62c, Main, "fCreatureRadioMax:Audio", 2000.0f)
// ImagespaceInit (0086C010); retain the PC spelling of "Emmisive".
FNV_SETTING(011c72a0, Main, "fSunBrightness:BlurShader", 0.0f)
FNV_SETTING(011c774c, Main, "fSkyBrightness:BlurShader", 0.5f)
FNV_SETTING(011c7314, Main, "fSISpecularMult:BlurShader", 1.0f)
FNV_SETTING(011c768c, Main, "fSIEmmisiveMult:BlurShader", 1.0f)
FNV_SETTING(011c7758, Main, "fSunBrightness:BlurShaderHDR", 0.0f)
FNV_SETTING(011c75bc, Main, "fSkyBrightness:BlurShaderHDR", 0.5f)
FNV_SETTING(011c7458, Main, "fSISpecularMult:BlurShaderHDR", 1.0f)
FNV_SETTING(011c74a0, Main, "fSIEmmisiveMult:BlurShaderHDR", 1.0f)
// 00FA2910: the frame timer samples this flag even in menu mode.
FNV_SETTING(011dedbc, Main, "bChangeTimeMultSlowly:General", 1)
// ShaderInit (0086BF70), in PC registration order FA2AF0..FA2BE0.
FNV_SETTING(011ded68, Main, "bUseHardDriveCache:General", 0)
FNV_SETTING(011deea8, Main, "bDisplayLODLand:LOD", 1)
// FA2C14: 01083538/01083550, registered by 0044F440.
FNV_SETTING(011dedc8, Main, "fLODLandDropAmount:LOD", 230.0f)
FNV_SETTING(011dec18, Main, "fLocalTreeMipMapLODBias:SpeedTree", -0.25f)
FNV_SETTING(011deb70, Main, "fLODTreeMipMapLODBias:SpeedTree", -0.75f)
// Renderer, 00F3FEE0..00F40000 and 00F40570, all Main (0045CF30).
FNV_SETTING(011c75a4, Main, "bDoCanopyShadowPass:Display", 1)
FNV_SETTING(011c7154, Main, "bDoAmbientPass:Display", 1)
FNV_SETTING(011c7544, Main, "bDoDiffusePass:Display", 1)
FNV_SETTING(011c712c, Main, "bDoSpecularPass:Display", 1)
FNV_SETTING(011c7180, Main, "bDoTexturePass:Display", 1)
FNV_SETTING(011c7368, Main, "bDoActorShadows:Display", 1)
FNV_SETTING(011c7380, Main, "bDoStaticAndArchShadows:Display", 0)
FNV_SETTING(011c7550, Main, "bStaticMenuBackground:Display", 1)
// 00F416F0 and 00F41850 both call 0045CF30 with default 1.
FNV_SETTING(011c77f4, Main, "bCustomSplatterEnabled:ScreenSplatter", 1)
FNV_SETTING(011c784c, Main, "bBloodSplatterEnabled:ScreenSplatter", 1)
// 00FB9550, 00FB9570: 0045CF30, not the following Renderer integer.
FNV_SETTING(011f94d4, Main, "bDo30VFog:Display", 1)
FNV_SETTING(011f94e0, Main, "bImageSpaceEffects:Display", 1)
// 00F40AE0..00F40DB0: the renderer preferences copy their own defaults
// before any INI is read. The limits, defaults and ranges belong to Main.
FNV_SETTING(011c744c, Main, "fLightLODDefaultStartFade:Display", 1000.f)
FNV_SETTING(011c7740, Renderer, "fLightLODStartFade:Display", g_011c744c.uValue.f)
FNV_SETTING(011c72ac, Main, "fLightLODMinStartFade:Display", 200.f)
FNV_SETTING(011c74ec, Main, "fLightLODMaxStartFade:Display", 1200.f)
FNV_SETTING(011c7278, Main, "fShadowLODDefaultStartFade:Display", 200.f)
FNV_SETTING(011c7568, Renderer, "fShadowLODStartFade:Display", g_011c7278.uValue.f)
FNV_SETTING(011c7294, Main, "fShadowLODMinStartFade:Display", 100.f)
FNV_SETTING(011c71b8, Main, "fShadowLODMaxStartFade:Display", 300.f)
FNV_SETTING(011c7494, Main, "fSpecularLODDefaultStartFade:Display", 500.f)
FNV_SETTING(011c7598, Renderer, "fSpecularLODStartFade:Display", g_011c7494.uValue.f)
FNV_SETTING(011c7440, Main, "fSpecularLODMinStartFade:Display", 200.f)
FNV_SETTING(011c71d0, Main, "fSpecularLODMaxStartFade:Display", 600.f)
FNV_SETTING(011c3be4, Main, "fLODBoundRadiusMult:LOD", 3.f)
FNV_SETTING(011c3bb8, Main, "fLODFadeOutPercent:LOD", 0.9f)
