// PC 005BAC60/70: non-owning reads of distinct smart pointers.
SceneGraph* TESMain_GetMenuRoot() { return g_011dee84; }
SceneGraph* TESMain_Get3DMenuRoot() { return g_011deca4; }

// PC 004DC560/590: the read is followed by the empty 00483710.
// Only the assignment to null releases a reference.
void InterfaceSceneGraph_Destroy()
{
    g_011dee84 = nullptr;
}

void Interface3DSceneGraph_Destroy()
{
    g_011deca4 = nullptr;
}
