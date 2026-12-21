
// src/bsshader/bsshadermanager_nogf_variant.cpp - flag-variant unit created 2026-10-24 by flag_moves.py: the bytes and the matched neighbours of these functions
// say /MT /O2 /GS /EHsc /Gy (unit src/bsshader/bsshadermanager.cpp lists /MT /O2 /GS /EHsc /Gy /GF). Declarations copied from that unit's skeleton; move the functions to their real
// unit once identified.

#include "NiShaderRTTI.h"
#include "bsshadermanager_decls.h"
#include <stddef.h>
#include "../../include/BSShaderManager.h"
#include "../../include/MemoryManager.h"
#include "../../include/NiStream.h"
#include "../../include/NiPixelData.h"
#define FNV64_NIFIXEDSTRING_OWN_BODIES
#include "../../include/NiSourceTexture.h"
#include "../../include/BSShaderTextureDefaults.h"
#include "../../include/NiSourceCubeMap.h"
#include "../../include/SkyShaderProperty.h"
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);
extern "C" int __cdecl sprintf_s(char*, size_t, const char*, ...);
extern "C" int __cdecl strcpy_s(char*, size_t, const char*);
extern "C" char* __cdecl strrchr(const char*, int);
extern "C" int __cdecl _strnicmp(const char*, const char*, size_t);
extern "C" double __cdecl sin(double);
extern "C" double __cdecl cos(double);
class NiRTTI;
class NiRenderer;
class BSFileEntry;
class BSFogProperty;
// NiRefObject release, inlined at every smart-pointer site.
__forceinline void ReleaseReference(NiRefObject* object)
{
    if (!InterlockedDecrement(reinterpret_cast<volatile long*>(&object->m_uiRefCount)))
        object->DeleteThis();
}
// pdb: class FileFinder, size 0x10 (here 0x1), 1 members
class FileFinder
{
  public:
    enum FILE_LOCATION
    {
        FILE_NOT_FOUND = 0
    };
    FILE_LOCATION GetFileLocation(char*, char*, unsigned int, unsigned int);
};
class TextureFileEntrySetter
{
  public:
    static void SetTexture(NiTexture*, const BSFileEntry*);
};
extern "C" FileFinder* g_fileFinder;
extern "C" bool fnv_NiStreamGetTexture(const char*, NiPointer<NiTexture>&);
extern NiRenderer* DAT_011f9508;
NiTexture::TextureFormatPreferences DAT_011a9598 = {
    NiTexture::TextureFormatPreferences::PIX_DEFAULT,
    NiTexture::TextureFormatPreferences::ALPHA_DEFAULT,
    NiTexture::TextureFormatPreferences::MIP_DEFAULT
};
extern NiRTTI DAT_011f444c;
extern const double DAT_01023128, DAT_010ad6d8;
extern float DAT_011adcc8;
extern unsigned int DAT_011f91b8;
extern void (*DAT_011f9f38)(), (*DAT_011f9f3c)();
extern void (*DAT_011f9f40[16])(), (*DAT_011f9f80[16])();
#pragma intrinsic(sin, cos)
// The shipped setter was built without optimization.
#pragma optimize("", off)
#pragma optimize("", on)
extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
void __cdecl BSShaderManager_SetAccumulator(NiTexture* apAccum);
struct PropHelper
{
    virtual void vfn_0();
    virtual void vfn_4();
    virtual void vfn_8();
    virtual void* vfn_c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void* vfn_18();
    void* GetProperty(unsigned int);
    char _pad[0x9C];
    void** m_children;
    unsigned short _pad2;
    unsigned short m_uiItemCount;
};
void __cdecl BSShaderManager_SetObjectTypeRecurse(PropHelper*, int);
void __cdecl BSShaderManager_SetObjectTypeRecurse(PropHelper* apObject, int aeObjectType);
BSFogProperty* __cdecl BSShaderManager_GetFogProperty(int aiShadowSceneNode);
// pdb: structure tagRECT, size 0x10, 4 members
struct tagRECT
{
    long left;
    long top;
    long right;
    long bottom;
};
extern float DAT_011f95f4;
extern float DAT_011f95f8;
extern float DAT_011f95fc;
extern float DAT_011f9600;
void __cdecl SetRectCenterAndHalfExtents(tagRECT* apLoadedRect);
NiObject* __cdecl FUN_00b60f50();
NiObject* __cdecl CreateNewObj();
NiObject* __cdecl CreateB6AE60Obj();
NiObject* __cdecl CreateShaderLightingProperty();
NiObject* __cdecl CreateBlobObj();
NiObject* __cdecl BSShaderTextureSet_CreateObject();
NiObject* __cdecl BSShaderProperty_CreateObject();
NiObject* __cdecl SkyShaderProperty_CreateObject();
NiObject* __cdecl CreateObjectDerived();
NiObject* __cdecl CreateInstance();
NiObject* __cdecl TileShaderProperty_CreateObject();
NiObject* __cdecl BSOrderedNode_CreateObject();
NiObject* __cdecl BSMaterialEmittanceMultController_CreateObject();
NiObject* __cdecl BSRefractionFirePeriodController_CreateObject();
NiObject* __cdecl CreateInterpDerivedBc36();
NiObject* __cdecl VolumetricFogShaderProperty_CreateObject();
NiObject* __cdecl HairShaderProperty_CreateObject();
NiObject* __cdecl CreateShaderAccumulator();
extern const char g_011f9140_arg0[];
extern const char g_011f9f00_arg0[];
extern const char g_011fa010_arg0[];
extern const char g_011fa018_arg0[];
extern const char g_011fa05c_arg0[];
extern const char g_011fa560_arg0[];
extern const char g_0120044c_arg0[];
extern const char g_01200464_arg0[];
extern const char g_012005b8_arg0[];
extern const char g_012007b0_arg0[];
extern const char g_012007c8_arg0[];
extern const char g_012007d8_arg0[];
extern const char g_01201f84_arg0[];
extern const char g_01201f90_arg0[];
extern const char g_01201f9c_arg0[];
extern const char g_01201fa8_arg0[];
extern const char g_01201fb0_arg0[];
extern const char g_01201fb8_arg0[];
extern const char g_01204378_arg0[];
void BSShaderManager_RegisterStreamables();
class B4F9A0Shader
{
  public:
    virtual void vfunc00();
    virtual void vfunc01();
    virtual void vfunc02();
    virtual void vfunc03();
    virtual void vfunc04();
    virtual void vfunc05();
    virtual void vfunc06();
    virtual void vfunc07();
    virtual void vfunc08();
    virtual void vfunc09();
    virtual void vfunc0A();
    virtual void vfunc0B();
    virtual void vfunc0C();
    virtual void vfunc0D();
    virtual void vfunc0E();
    virtual void vfunc0F();
    virtual void vfunc10();
    virtual void vfunc11();
    virtual void vfunc12();
    virtual void vfunc13();
    virtual void vfunc14();
    virtual void vfunc15();
    virtual void vfunc16();
    virtual void vfunc17();
    virtual void vfunc18();
    virtual void vfunc19();
    virtual void vfunc1A();
    virtual void vfunc1B();
    virtual void vfunc1C();
    virtual void vfunc1D();
    virtual void vfunc1E();
    virtual void vfunc1F();
    virtual void vfunc20();
    virtual void vfunc21();
    virtual void vfunc22();
    virtual void vfunc23();
    virtual void vfunc24();
    virtual void vfunc25();
    virtual void vfunc26();
    virtual void vfunc27();
    virtual void vfunc28();
    virtual void vfunc29();
    virtual void vfunc2A();
    virtual void vfunc2B();
    virtual void vfunc2C();
    virtual void vfunc2D();
    virtual void vfunc2E();
    virtual void vfunc2F();
    virtual void vfunc30();
    virtual void vfunc31();
    virtual void vfunc32();
    virtual void vfunc33();
    virtual void vfunc34();
    virtual void vfunc35();
    virtual void vfunc36();
    virtual void vfunc37();
    virtual void vfunc38();
    virtual void vfunc39();
    virtual void vfunc3A();
    virtual void vfunc3B();
    virtual void vfunc3C();
    virtual void vfunc3D();
    virtual void vfunc3E();
    virtual void vfunc3F();
    virtual void vfunc40();
    virtual void vfunc41();
    virtual void vfunc42();
    virtual void vfunc43();
    virtual void vfunc44();
    virtual void vfunc45();
    virtual void vfunc46();
    virtual void vfunc47();
    virtual void vfunc48();
    virtual void ClearCachedState();
};
class B4F9A0ShaderManager
{
  public:
    static B4F9A0Shader* ms_apShaders[35];

    static void ClearAllCachedStates();
};
int sprintf_s(char* apBuffer, size_t auiSize, const char* apFormat, ...);
const char* BSShaderManager_GetPassName(int passNo);
void __cdecl BSShaderManager_ReloadShaders();
struct FUN_00b55b00_prop
{
    char unk00[0x1c];
    unsigned int m_uiType;
    char unk20[0x6c - 0x20];
    float m_fValue;
};
void __cdecl BSShaderManager_RecursiveSetForcedDarkness(PropHelper* apObj, float afForcedDarkness);
extern "C" int __cdecl sprintf_s(char*, size_t, const char*, ...);
struct ShProp;
struct PropPtr
{
    ShProp* m_p;
    PropPtr& operator=(ShProp*);
};
struct AVObj
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual int vfn_30();
    int unk04;
    const char* m_name;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
    int unk6c;
    int unk70;
    int unk74;
    int unk78;
    int unk7c;
    int unk80;
    int unk84;
    int unk88;
    int unk8c;
    int unk90;
    int unk94;
    int unk98;
    PropPtr m_props[8];
    int unkbc;
    struct Shader* m_shaderC0;
    void* GetProperty(unsigned int);
    void RemoveProperty(unsigned int);
};
struct ShProp
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual int vfn_8c();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9c();
    virtual void va0();
    virtual void va4();
    virtual void va8();
    virtual void vac();
    virtual ShProp* vfn_b0(AVObj*, int, int);
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    unsigned char flags38;
    unsigned char unk39;
    unsigned short unk3a;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    unsigned int shaderIndex;
};
struct Shader
{
    virtual void v00();
    virtual void v04();
    virtual const NiRTTI* vfn_8();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void vfn_50(AVObj*);
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8c();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9c();
    virtual void va0();
    virtual void va4();
    virtual void va8();
    virtual void vac();
    virtual void vb0();
    virtual void vb4();
    virtual void vb8();
    virtual void vbc();
    virtual void vc0();
    virtual void vc4();
    virtual void vc8();
    virtual void vcc();
    virtual void vd0();
    virtual void vd4();
    virtual void vd8();
    virtual void vdc();
    virtual void ve0();
    virtual void ve4();
    virtual void ve8();
    virtual void vec();
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfc();
    virtual void v100();
    virtual void v104();
    virtual void v108();
    virtual void v10c();
    virtual void v110();
    virtual void v114();
    virtual int vfn_118(AVObj*, ShProp*);
};
// pdb: class Renderer, size 0x1 (here 0x4), 0 members
struct Renderer
{
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3c();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4c();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5c();
    virtual void v60();
    virtual void v64();
    virtual void v68();
    virtual void v6c();
    virtual void v70();
    virtual void v74();
    virtual void v78();
    virtual void v7c();
    virtual void v80();
    virtual void v84();
    virtual void v88();
    virtual void v8c();
    virtual void v90();
    virtual void v94();
    virtual void v98();
    virtual void v9c();
    virtual void va0();
    virtual void va4();
    virtual void va8();
    virtual void vac();
    virtual void vb0();
    virtual void vb4();
    virtual void vb8();
    virtual void vbc();
    virtual void vc0();
    virtual void vc4();
    virtual void vc8();
    virtual void vcc();
    virtual void vd0();
    virtual void vd4();
    virtual void vd8();
    virtual void vdc();
    virtual void ve0();
    virtual void ve4();
    virtual void ve8();
    virtual void vfn_ec(AVObj*, int, int, int);
};
extern Renderer* DAT_011f4748;
inline bool IsExactB(Shader* s, const NiRTTI* r)
{
    bool b = s->vfn_8() == r;
    return b;
}
void __cdecl BSShaderManager_PrepareGeometry(AVObj* apGeometry, bool aeObjectType, bool abFaceGenModel, bool abSkipPreCache);
#include <math.h>
// Shared checkpoint chk_eaaefe0e50c64877994e, revalidated 28 October 2026.

// WIP: 6253 bytes, four native displacement bytes differ in positive-Z face.

// staged0..15 are shared cube coordinates; staged19..24 are inverse lengths.

// staged25 preserves the first-face row snapshot; staged16..18 are attenuation.

// Keep the scalar sharing and the two first-reference markers when resuming.

extern "C" void _ReadWriteBarrier();


class PixelOwner
{

  public:
    NiPixelData* object;

    PixelOwner(NiPixelData* p) : object(p)
    {

        if (p)
            InterlockedIncrement(reinterpret_cast<volatile long*>(&p->m_uiRefCount));
    }

    ~PixelOwner()
    {
        if (object)
            ReleaseReference(object);
    }

    void Assign(NiPixelData* p)
    {

        if (object != p)
        {

            if (object)
                ReleaseReference(object);

            object = p;

            if (p)
                InterlockedIncrement(reinterpret_cast<volatile long*>(&p->m_uiRefCount));
        }
    }
};

extern const NiPixelFormat DAT_011aaac8(NiPixelFormat::ByteLayout::BGRA);


extern const NiPixelFormat DAT_011aa2e8(NiPixelFormat::ByteLayout::RGB);

NiPointer<NiTexture> DAT_011f9510, DAT_011f9514, DAT_011f9518, DAT_011f951c;
NiPointer<NiTexture> DAT_011f9520, DAT_011f9524, DAT_011f9528, DAT_011f952c;
NiPointer<NiTexture> DAT_011f9530, DAT_011f9534, DAT_011f9538, DAT_011f953c;
NiPointer<NiTexture> DAT_011f9540, DAT_011f9544, DAT_011f95d4;








// Own bodies (as in bsshadermanager.cpp): the shared constructor's null test, folded away for these arguments,
// still changes register choices in FUN_00b55bb0.
__forceinline NiFixedString::NiFixedString(const char* text)
{
    m_kHandle = NiGlobalStringTable::AddString(text);
}

__forceinline NiFixedString::~NiFixedString()
{
    NiGlobalStringTable::DecRefCount(m_kHandle);
}

template <class T> __forceinline NiPointer<T>& NiPointer<T>::operator=(T* p)
{

    if (m_pObject != p)
    {

        if (m_pObject)
            ReleaseReference(m_pObject);

        m_pObject = p;

        if (p)
            InterlockedIncrement(reinterpret_cast<volatile long*>(&p->m_uiRefCount));
    }

    return *this;
}

#include "bsprojectedshadows.inl"

void ReleaseShaderTextures()
{
    NiPointer<NiTexture>* const textures[] = {
        &DAT_011f9510, &DAT_011f9514, &DAT_011f9518, &DAT_011f951c,
        &DAT_011f9520, &DAT_011f9524, &DAT_011f9528, &DAT_011f952c,
        &DAT_011f9530, &DAT_011f9534, &DAT_011f9538, &DAT_011f953c,
        &DAT_011f9540, &DAT_011f9544, &DAT_011f95d4,
    };
    for (auto* slot : textures)
        *slot = static_cast<NiTexture*>(nullptr);
}

__forceinline void CopyTextureReference(NiPointer<NiTexture>& to, const NiPointer<NiTexture>& from)
{
    if (to.m_pObject != from.m_pObject)
    {
        if (to.m_pObject)
            ReleaseReference(to.m_pObject);
        to.m_pObject = from.m_pObject;
        if (to.m_pObject)
            InterlockedIncrement(reinterpret_cast<volatile long*>(&to.m_pObject->m_uiRefCount));
    }
}

__forceinline float AttenuationCoordinate(float f)
{
    float r;
    if (f < 63.5)
        r = (float)(1.0 - f / 63.5);
    else
        r = (float)((f - 63.5) / 63.5);
    return r;
}

__forceinline float ClampUpper(float f, float d)
{
    return d < f ? d : f;
}

__forceinline float ClampLower(float f, float d)
{
    return d > f ? d : f;
}

__forceinline unsigned char ToByte(double f)
{
    return (unsigned char)f;
}

// @fnv 0x00b55bb0
// src: COMMUNITY 0x00b55bb0
// pdb: BSShaderManager::GenerateNormalizationCubeMap | BSShaderManager.obj | retail, upstream name already matches, high
// pdb locals: pPath, ppixelDataTexEffect, ppixelDataAttXY, pheight, pemptynoisedata, ppixelDataEmptyNoise, z, ppixelDataDebug, phidesecret, pfilename, pattenuationxy, ppixelData, ppixelDataError, ppixelDataHideSecret, halfMapSize, iface, mapSize, pcubemap, prefs, ptexeffect, pnormal, x, y, pdebugtex ...
void BSShaderManager_GenerateNormalizationCubeMap()
{

    NiPixelData* faceData;
    unsigned int* faceOffsets;

    NiPixelFormat cubePixelFormat = DAT_011aaac8;

    PixelOwner cube(new NiPixelData(128, 128, cubePixelFormat, 1, 6));

    cube.object->m_uiRevID += 1;

    unsigned char* pixel = cube.object->m_pucPixels + cube.object->m_puiOffsetInBytes[0];

    float staged0;
    float staged1;
    float staged2;
    float staged3;
    float staged4;
    float staged5;
    float staged6;
    float staged7;
    float staged8;
    float staged9;
    float staged10;
    float staged11;
    float staged12;
    float staged13;
    float staged14;
    float staged15;
    float staged16;
    float staged17;
    float staged18;

    float staged19;
    float staged20;
    float staged21;
    float staged22;
    float staged23;
    float staged24;
    int loopIndex0;
    int loopIndex1;
    int loopIndex2;

    (void)staged1;
    int snapshotIndex;
    float staged25;
    (void)staged13;
    for (loopIndex0 = 0; (float)loopIndex0 < 128.0f; ++loopIndex0)
    {

        loopIndex1 = 0;
        goto firstBody;
    firstTest: {
        ++loopIndex1;
        snapshotIndex = loopIndex1;
        if ((float)snapshotIndex < 128.0f)
            goto firstBody;
        goto firstEnd;
    }
    firstBody: {

        staged4 = (float)(64.0);
        staged25 = (float)(64.0 - (float)loopIndex0);
        staged1 = staged25;
        staged2 = (float)(64.0 - (float)loopIndex1);

        staged19 = (float)sqrt((double)(float)(staged4 * staged4 + staged1 * staged1 + staged2 * staged2));
        staged19 = 1.0f / staged19;

        staged0 = staged4 * staged19;
        staged1 *= staged19;
        staged2 *= staged19;

        {
            unsigned char channel = (unsigned char)((staged2 + 1.0) * 0.5 * 255.0);
            *pixel++ = channel;
        }

        {
            unsigned char channel = (unsigned char)((staged1 + 1.0) * 0.5 * 255.0);
            *pixel++ = channel;
        }

        {
            unsigned char channel = (unsigned char)((staged0 + 1.0) * 0.5 * 255.0);
            *pixel++ = channel;
        }

        *pixel++ = 0;

        goto firstTest;
    }

    firstEnd:;
    }

    faceData = cube.object;
    faceOffsets = faceData->m_puiOffsetInBytes;
    pixel = faceData->m_pucPixels + faceOffsets[0] + faceOffsets[faceData->m_uiMipmapLevels];

    for (loopIndex0 = 0; (float)loopIndex0 < 128.0f; ++loopIndex0)
    {

        for (loopIndex1 = 0; (float)loopIndex1 < 128.0f; ++loopIndex1)
        {

            staged2 = (float)(64.0 - (float)loopIndex0);
            staged3 = (float)(-64.0);
            staged12 = (float)((float)loopIndex1 - 64.0);

            staged20 = staged3 * staged3 + staged2 * staged2 + staged12 * staged12;
            staged20 = sqrtf(staged20);
            staged20 = 1.0f / staged20;

            staged3 *= staged20;
            staged2 *= staged20;
            staged4 = staged12 * staged20;

            {
                unsigned char channel = (unsigned char)((staged4 + 1.0) * 0.5 * 255.0);
                *pixel++ = channel;
            }

            {
                unsigned char channel = (unsigned char)((staged2 + 1.0) * 0.5 * 255.0);
                *pixel++ = channel;
            }

            {
                unsigned char channel = (unsigned char)((staged3 + 1.0) * 0.5 * 255.0);
                *pixel++ = channel;
            }

            *pixel++ = 0;
        }
    }

    pixel = cube.object->m_pucPixels + cube.object->m_puiOffsetInBytes[0] + 2 * cube.object->m_puiOffsetInBytes[cube.object->m_uiMipmapLevels];

    for (loopIndex1 = 0; (float)loopIndex1 < 128.0f; ++loopIndex1)
    {

        for (loopIndex2 = 0; (float)loopIndex2 < 128.0f; ++loopIndex2)
        {

            staged6 = (float)(64.0);
            staged5 = (float)((float)loopIndex2 - 64.0);
            staged7 = (float)((float)loopIndex1 - 64.0);

            staged21 = sqrtf(staged5 * staged5 + staged6 * staged6 + staged7 * staged7);
            staged21 = 1.0f / staged21;

            staged5 *= staged21;
            staged8 = staged6 * staged21;
            staged7 *= staged21;

            {
                unsigned char channel = (unsigned char)((staged7 + 1.0) * 0.5 * 255.0);
                *pixel++ = channel;
            }

            {
                unsigned char channel = (unsigned char)((staged8 + 1.0) * 0.5 * 255.0);
                *pixel++ = channel;
            }

            {
                unsigned char channel = (unsigned char)((staged5 + 1.0) * 0.5 * 255.0);
                *pixel++ = channel;
            }

            *pixel++ = 0;
        }
    }

    pixel = cube.object->m_pucPixels + cube.object->m_puiOffsetInBytes[0] + 3 * cube.object->m_puiOffsetInBytes[cube.object->m_uiMipmapLevels];

    for (loopIndex1 = 0; (float)loopIndex1 < 128.0f; ++loopIndex1, _ReadWriteBarrier())
    {

        loopIndex2 = 0;
        goto test3_1;
    body3_1: {

        staged9 = (float)((float)loopIndex2 - 64.0);
        staged10 = (float)(-64.0);
        staged11 = (float)(64.0 - (float)loopIndex1);

        staged22 = 1.0f / sqrtf(staged10 * staged10 + staged9 * staged9 + staged11 * staged11);

        staged9 *= staged22;
        staged10 *= staged22;
        staged11 *= staged22;

        {
            unsigned char channel = (unsigned char)((staged11 + 1.0) * 0.5 * 255.0);
            *pixel++ = channel;
        }

        {
            unsigned char channel = (unsigned char)((staged10 + 1.0) * 0.5 * 255.0);
            *pixel++ = channel;
        }

        {
            unsigned char channel = (unsigned char)((staged9 + 1.0) * 0.5 * 255.0);
            *pixel++ = channel;
        }

        *pixel++ = 0;

        ++loopIndex2;
    }
    test3_1:
        if ((float)loopIndex2 < 128.0f)
            goto body3_1;
    }

    pixel = cube.object->m_pucPixels + cube.object->m_puiOffsetInBytes[0] + 4 * cube.object->m_puiOffsetInBytes[cube.object->m_uiMipmapLevels];

    for (loopIndex0 = 0; (float)loopIndex0 < 128.0f; ++loopIndex0)
    {

        for (loopIndex2 = 0; (float)loopIndex2 < 128.0f; ++loopIndex2)
        {

            staged14 = (float)(64.0);
            staged13 = (float)((float)loopIndex2 - 64.0);
            staged4 = (float)(64.0 - (float)loopIndex0);

            staged23 = sqrtf(staged13 * staged13 + staged4 * staged4 + staged14 * staged14);
            staged23 = 1.0f / staged23;

            staged13 *= staged23;
            staged4 *= staged23;
            staged14 *= staged23;

            {
                unsigned char channel = (unsigned char)((staged14 + 1.0) * 0.5 * 255.0);
                *pixel++ = channel;
            }

            {
                unsigned char channel = (unsigned char)((staged4 + 1.0) * 0.5 * 255.0);
                *pixel++ = channel;
            }

            {
                unsigned char channel = (unsigned char)((staged13 + 1.0) * 0.5 * 255.0);
                *pixel++ = channel;
            }

            *pixel++ = 0;
        }
    }

    pixel = cube.object->m_pucPixels + cube.object->m_puiOffsetInBytes[0] + 5 * cube.object->m_puiOffsetInBytes[cube.object->m_uiMipmapLevels];

    for (loopIndex0 = 0; (float)loopIndex0 < 128.0f; ++loopIndex0)
    {

        for (loopIndex2 = 0; (float)loopIndex2 < 128.0f; ++loopIndex2)
        {

            staged15 = (float)(-64.0);
            staged13 = (float)(64.0 - (float)loopIndex2);
            staged12 = (float)(64.0 - (float)loopIndex0);

            staged24 = (float)sqrt((double)(float)(staged13 * staged13 + staged12 * staged12 + staged15 * staged15));
            staged24 = 1.0f / staged24;

            staged13 *= staged24;
            staged12 *= staged24;
            staged15 *= staged24;

            {
                unsigned char channel = (unsigned char)((staged15 + 1.0) * 0.5 * 255.0);
                *pixel++ = channel;
            }

            {
                unsigned char channel = (unsigned char)((staged12 + 1.0) * 0.5 * 255.0);
                *pixel++ = channel;
            }

            {
                unsigned char channel = (unsigned char)((staged13 + 1.0) * 0.5 * 255.0);
                *pixel++ = channel;
            }

            *pixel++ = 0;
        }
    }

    NiTexture::TextureFormatPreferences prefs;
    prefs.m_ePreferredPixelLayout = NiTexture::TextureFormatPreferences::TRUE_COLOR_32;
    prefs.m_eMipFlag = NiTexture::TextureFormatPreferences::NO;
    prefs.m_eAlphaFormat = NiTexture::TextureFormatPreferences::NONE;

    PixelOwner error(new NiPixelData(16, 16, gNiPoint3StartupSrc, 1, 1));

    pixel = error.object->m_pucPixels + error.object->m_puiOffsetInBytes[0];

    for (int row = 0; 16 > row; ++row)
        for (int column = 0; column < 16; ++column)
        {

            *pixel++ = 255;

            *pixel++ = 0;

            *pixel++ = 0;

            *pixel++ = 255;
        }

    error.object->bNoConvert = true;
    error.object->m_uiRevID += 1;

    {
        NiFixedString name("BSShader_DefErrorMap");
        DAT_011f9514 = NiSourceTexture::Create(error.object, name.m_kHandle, DAT_011a9598);
    }

    PixelOwner normal(new NiPixelData(16, 16, DAT_011aa2e8, 1, 1));

    pixel = normal.object->m_pucPixels + normal.object->m_puiOffsetInBytes[0];

    for (int row = 0; row < 16; ++row)
        for (int column = 0; column < 16; ++column)
        {

            *pixel++ = 128;

            *pixel++ = 128;

            *pixel++ = 255;
        }

    normal.object->bNoConvert = true;
    ++normal.object->m_uiRevID;

    {
        NiFixedString name("BSShader_DefNormalMap");
        DAT_011f9510 = NiSourceTexture::Create(normal.object, name.m_kHandle, DAT_011a9598);
    }

    PixelOwner gloss(new NiPixelData(16, 16, gNiPoint3StartupSrc, 1, 1));

    pixel = gloss.object->m_pucPixels + gloss.object->m_puiOffsetInBytes[0];

    for (int row = 0; 16 > row; ++row)
        for (int column = 0; 16 > column; ++column)
        {

            *pixel++ = 128;

            *pixel++ = 128;

            *pixel++ = 255;

            *pixel++ = 64;
        }

    gloss.object->bNoConvert = true;
    ++gloss.object->m_uiRevID;

    {
        NiFixedString name("BSShader_DefNormalGlossMap");
        DAT_011f9518 = NiSourceTexture::Create(gloss.object, name.m_kHandle, DAT_011a9598);
    }

    normal.Assign(new NiPixelData(16, 16, DAT_011aa2e8, 1, 1));

    pixel = normal.object->m_pucPixels + normal.object->m_puiOffsetInBytes[0];

    for (int row = 0; row < 16; ++row)
        for (int column = 0; column < 16; ++column)
        {

            *pixel++ = 0;
            *pixel++ = 0;
            *pixel++ = 0;
        }

    normal.object->bNoConvert = true;
    normal.object->m_uiRevID += 1;

    {
        NiFixedString name("BSShader_DefHeightMap");
        DAT_011f951c = NiSourceTexture::Create(normal.object, name.m_kHandle, DAT_011a9598);
    }

    BSShaderManager::GetTexture("Data\\Textures\\Effects\\WindowEnvironmentMap01.dds", true, DAT_011f9520, true, false);

    BSShaderManager::GetTexture("Data\\Textures\\Effects\\WindowEnvironmentMap02.dds", true, DAT_011f9524, true, false);

    PixelOwner secret(new NiPixelData(4, 4, gNiPoint3StartupSrc, 1, 1));

    pixel = secret.object->m_pucPixels + secret.object->m_puiOffsetInBytes[0];

    for (int row = 4; row; --row)
        for (int column = 4; column; --column)
        {

            *pixel++ = 0;

            *pixel++ = 0;

            *pixel++ = 0;

            *pixel++ = 64;
        }

    ++secret.object->m_uiRevID;
    secret.object->bNoConvert = true;

    {
        NiFixedString name("BSShader_HideSecretMap");
        DAT_011f9528 = NiSourceTexture::Create(secret.object, name.m_kHandle, DAT_011a9598);
    }

    PixelOwner effect(new NiPixelData(4, 4, gNiPoint3StartupSrc, 1, 1));

    pixel = effect.object->m_pucPixels + effect.object->m_puiOffsetInBytes[0];

    for (int row = 4; row; --row)
        for (int column = 4; column; --column)
        {

            *pixel++ = 0;

            *pixel++ = 0;

            *pixel++ = 0;

            *pixel++ = 255;
        }

    effect.object->bNoConvert = true;
    effect.object->m_uiRevID++;

    {
        NiFixedString name("BSShader_DefTexEffectMap");
        DAT_011f952c = NiSourceTexture::Create(effect.object, name.m_kHandle, DAT_011a9598);
    }

    char texturePath[260];

    sprintf_s(texturePath, 260, "%seyereflection.dds", "Data\\Textures\\Effects\\");

    {
        NiFixedString name("EyeReflectionCubeMap");
        DAT_011f9544 = CreateCubeMap(texturePath, texturePath, texturePath, texturePath, texturePath, texturePath,
                                    DAT_011f9508, name, DAT_011a9598);
    }

    sprintf_s(texturePath, 260, "%sreflection.dds", "Data\\Textures\\Effects\\");

    {
        NiFixedString name("ArmorReflectionCubeMap");
        DAT_011f95d4 =
            CreateCubeMap(texturePath, texturePath, texturePath, texturePath, texturePath, texturePath, DAT_011f9508,
                         name, DAT_011a9598);
    }

    sprintf_s(texturePath, 260, "%saniso.dds", "Data\\Textures\\Effects\\");

    {
        NiFixedString name(static_cast<const char*>(texturePath));
        DAT_011f9530 = NiSourceTexture::Create(name, DAT_011a9598, true, false);
    }

    sprintf_s(texturePath, 260, "%sNoiseMap.dds", "Data\\Textures\\Effects\\");

    {
        NiFixedString name(static_cast<const char*>(texturePath));
        DAT_011f953c = NiSourceTexture::Create(name, DAT_011a9598, true, false);
    }

    PixelOwner noise(new NiPixelData(4, 4, gNiPoint3StartupSrc, 1, 1));

    pixel = noise.object->m_pucPixels + noise.object->m_puiOffsetInBytes[0];

    for (int row = 4; row; --row)
        for (int column = 4; column; --column)
        {

            *pixel++ = 143;
            *pixel++ = 143;
            *pixel++ = 143;
            *pixel++ = 255;
        }

    noise.object->bNoConvert = true;
    ++noise.object->m_uiRevID;

    {
        NiFixedString name("BSShader_EmptyNoiseMap");
        DAT_011f9540 = NiSourceTexture::Create(noise.object, name.m_kHandle, DAT_011a9598);
    }

    PixelOwner attenuation(new NiPixelData(128, 128, DAT_011aa2e8, 1, 1));

    pixel = attenuation.object->m_pucPixels + attenuation.object->m_puiOffsetInBytes[0];

    for (loopIndex0 = 0; 128 > loopIndex0; ++loopIndex0)
        for (loopIndex2 = 0; loopIndex2 < 128; ++loopIndex2)
        {
            staged16 = AttenuationCoordinate((float)loopIndex2);
            staged17 = AttenuationCoordinate((float)loopIndex0);

            staged18 = staged16 * staged16 + staged17 * staged17;

            staged18 = (float)ClampLower(ClampUpper((float)staged18, (float)1.0), (float)0.0);

            if (BSShaderManager::GetSupportedShaderLevel(false) == BSShaderManager::BSSM_SV_1_X)
                staged18 = 1.0f - staged18;

            staged18 = (float)(staged18 * 255.0);

            const unsigned char shade = ToByte(floor(static_cast<double>(staged18)));

            *pixel++ = shade;
            *pixel++ = shade;
            *pixel++ = shade;
        }

    prefs.m_ePreferredPixelLayout = NiTexture::TextureFormatPreferences::TRUE_COLOR_32;
    prefs.m_eMipFlag = NiTexture::TextureFormatPreferences::NO;
    prefs.m_eAlphaFormat = NiTexture::TextureFormatPreferences::NONE;

    attenuation.object->bNoConvert = true;
    attenuation.object->m_uiRevID++;

    {
        NiFixedString name("BSShader_AttenuationXYZ");
        DAT_011f9534 = NiSourceTexture::Create(attenuation.object, name.m_kHandle, prefs);
    }

    CopyTextureReference(DAT_011f9538, DAT_011f9534);
}
