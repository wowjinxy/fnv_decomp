#pragma once

class AnimIdle;
class BSShaderAccumulator;
class NiCamera;
class NiFixedString;
class NiNode;

class BSShaderUtil
{
public:
    bool IsRenderTargetId(unsigned int value);
    static void InitSDM();
    static void SetRenderCamera(NiCamera* apCamera, BSShaderAccumulator* apAccumulator, bool abUseSPU);
    static void SetRenderCamera(AnimIdle* camera, AnimIdle* accumulator, bool unused);
    static void SetRenderCamera(void* camera, unsigned int accumulator, bool unused);
    static void RecursiveSetPropertyFadeAlpha(NiNode* apNode, float afAlpha);
};

namespace FnvShader {
extern bool Initialized;                       // 01201F70
extern NiFixedString* ConvertedTexture;        // 011FA050
extern NiFixedString* BackgroundConvertedTexture; // 011FA054
}
void __cdecl BSFadeNode_KillSDM();
void __cdecl ReleaseStringHolders();
