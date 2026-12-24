// CameraPathManager.h: camera path manager declarations
#ifndef FNV_CAMERA_PATH_MANAGER_H
#define FNV_CAMERA_PATH_MANAGER_H

#include "bgscamerapathmanager_layout_support.h"
#include "../include/NiLayoutCheck.h"
#include "../include/BGSCameraPath.h"
#include "../include/CameraShotData.h"
#include "../include/NiFormArray.h"
#include "../include/TESForm.h"

#include "../include/NiTPrimitiveArray.h"
class CameraPathManager
{
  public:
    NiFormArray PathArray; // src: XBOX_RETAIL_PDB +0x0 (old: m_kCameraPathArray)
    NiTPrimitiveArray<BGSCameraPath*> m_kCameraPathList;
    void CreateDefaultPath();
    static BGSCameraPath* GetTextureResourcePath();
    void UpdateCameraPaths();
    void DestroyCameraPaths();
    BGSCameraPath* GetCameraPathToPlay(TESObjectREFR* apActionRef, TESObjectREFR* apTargetRef);

  protected:
    static BGSCameraPath* ms_pDefaultCameraPath;
};
extern CameraPathManager* DAT_011ca700;
// The original PC layouts and these native layouts follow the same arrays' pointer widths.
FNV_NI_LAYOUT_CHECK(CameraPathManager_PathArraySize, sizeof(NiFormArray), 24, 32);
FNV_NI_LAYOUT_CHECK(CameraPathManager_ShotArraySize, sizeof(NiTPrimitiveArray<BGSCameraPath*>), 16, 24);
FNV_NI_LAYOUT_CHECK(CameraPathManager_Size, sizeof(CameraPathManager), 40, 56);
FNV_NI_LAYOUT_CHECK(CameraPathManager_PathListOffset, offsetof(CameraPathManager, m_kCameraPathList), 24, 32);
#endif
