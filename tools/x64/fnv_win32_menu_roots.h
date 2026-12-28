#pragma once
#include "NiPointer.h"

class SceneGraph;
extern NiPointer<SceneGraph> g_011dee84;
extern NiPointer<SceneGraph> g_011deca4;
SceneGraph* TESMain_GetMenuRoot();
SceneGraph* TESMain_Get3DMenuRoot();
void InterfaceSceneGraph_Destroy();
void Interface3DSceneGraph_Destroy();
void TESMain_CreateMenuRootNode();
void CreateMenuRootNode3D();
