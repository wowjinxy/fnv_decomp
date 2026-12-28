// Main INI strings (0045CFE0), not game-setting or preference entries.
FNV_SETTING(011ded5c, Main, "sStartingCell:General", "")
FNV_SETTING(011deb48, Main, "sStartingWorld:General", "")
FNV_SETTING(011dee8c, Main, "sStartingCellX:General", "")
FNV_SETTING(011debc4, Main, "sStartingCellY:General", "")
// Main float registrations (0044F440); both timing and animation use 011C5724.
FNV_SETTING(011c5724, Main, "fAnimationMult:General", 1.0f)
FNV_SETTING(011c56fc, Main, "fAnimationDefaultBlend:General", 0.2f)
FNV_SETTING(011c5740, Main, "fMenuModeAnimBlend:Interface", 0.0f)
FNV_SETTING(011e0474, Main, "fAimChaseLookingMult:Combat", 3.0f)
// ShaderInit (0086BF70), in PC registration order FA2AF0..FA2BE0.
FNV_SETTING(011ded68, Main, "bUseHardDriveCache:General", 0)
FNV_SETTING(011deea8, Main, "bDisplayLODLand:LOD", 1)
FNV_SETTING(011dec18, Main, "fLocalTreeMipMapLODBias:SpeedTree", -0.25f)
FNV_SETTING(011deb70, Main, "fLODTreeMipMapLODBias:SpeedTree", -0.75f)
