// imagespaceshaderblur_blur_reload_support.h: blur shader support declarations
#ifndef FNV_BLUR_RELOAD_SUPPORT_H
#define FNV_BLUR_RELOAD_SUPPORT_H

#include "../include/BSShader.h"
#include "../include/BSShaderManager.h"
#include "../include/INISettingCollection.h"
#include "../include/Setting.h"

// Declaration facts: public yvileapsis/yUI-NVSE CommonLib shader headers;
// NiTArray/ImageSpaceEffect layout follows the accepted bloom declarations
// (decomp/src/bsshader/imagespaceeffectbloom_decls.h).
extern "C" void* __cdecl fnv_zlib_memset(void*, int, unsigned int);
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 14
typedef char ShaderMacroSize[(sizeof(BSShaderManager::BSShaderMacro) == 76) ? 1 : -1];
#endif
#line 15
#include "../include/NiTMallocInterface.h"
#include "../include/NiTArray.h"
#include "../include/NiTPrimitiveArray.h"
class ImageSpaceTexture;
class ImageSpaceEffectParam;
// pdb: class ImageSpaceEffect, size 0x58, 7 members
class ImageSpaceEffect
{
  public:
    virtual ~ImageSpaceEffect();
    bool bIsActive;
    bool bParamsChanged;
    unsigned char layoutPadding6[2];
    NiTPrimitiveArray<ImageSpaceEffect*> pEffectList;
    NiTPrimitiveArray<ImageSpaceEffectParam*> pEffectParamList;
    NiTPrimitiveArray<ImageSpaceTexture*> pTextures;
    struct ImageSpaceEffectInput;
    NiTPrimitiveArray<ImageSpaceEffectInput*> pEffectInputs;
    NiTPrimitiveArray<int> pEffectOutput;
};
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 35
typedef char ImageSpaceEffectSizeCheck[sizeof(ImageSpaceEffect) == 88 ? 1 : -1];
typedef char BSShaderSizeCheck[sizeof(BSShader) == 108 ? 1 : -1];
#endif
#line 37
class ImageSpaceEffectShader : public BSShader, public ImageSpaceEffect
{
  public:
    ImageSpaceEffectShader();
    virtual void InitShaders(const BSShaderManager::BSShaderMacro&, const BSShaderManager::BSShaderMacro&, const char*,
                             const char*, const char*);
    virtual void SetupShaderDeclaration();
    virtual void Func_81();
    virtual void SetParameters();
    virtual bool SetupPasses();
};
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 48
typedef char ImageSpaceShaderSizeCheck[sizeof(ImageSpaceEffectShader) == 196 ? 1 : -1];
#endif
#line 49
#endif
