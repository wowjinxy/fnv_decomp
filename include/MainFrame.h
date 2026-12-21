#pragma once

template <class T> class NiPointer;
class SceneGraph;

// Borrowed reads of the two menu roots (005BAC60/005BAC70).
SceneGraph* TESMain_GetMenuRoot();
SceneGraph* TESMain_Get3DMenuRoot();
void InterfaceSceneGraph_Destroy();
void Interface3DSceneGraph_Destroy();

// pdb: class Main, size 0xac (here 0x1), 25 members
class Main
{
  public:
    static NiPointer<SceneGraph> spMenuRoot;
    static NiPointer<SceneGraph> spMenuSceneGraph;

    static void CreateMenuRootNode3D();
    void OnIdle_UpdateImageSpace(bool advanceTime);
};
