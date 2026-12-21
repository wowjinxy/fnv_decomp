// Keep the shared string operations inline, as in the original water displacement update.
#define inline __forceinline
#include "../../include/NiFixedString.h"
#undef inline
#include "../../include/ImageSpaceBlur.h"
#include "../../include/MemoryManager.h"
#include "../../include/NiMemObject.h"
#include "../../include/NiPoint2.h"
#include "../../include/NiUpdateData.h"
#include "../../include/NiScreenElementsData.h"
#include "../../include/NiScreenElements.h"
#include "../../include/ImageSpaceManager.h"
#include "../../include/ImageSpaceTexture.h"
#include "../../include/BSRenderedTexture.h"
#include "../../include/ImageSpaceEffectParam.h"
#include "../../include/NiPoint4.h"
#include "imagespaceeffect_setup.h"

// src/bsshader/imagespaceeffectwaterdisplacement.cpp - unit created 2026-10-16 from the whole-binary attribution (360 source path: d:/_fallout3/platforms/common/code/bsshader/imagespaceeffectwaterdisplacement.cpp).
// Functions are listed by their @fnv annotations; compile flags inferred from the PC code.


struct RenderTargetGroup
{
    virtual void vfn_0000();
    virtual void vfn_0004();
    virtual void vfn_0008();
    virtual void vfn_000c();
    virtual void vfn_0010();
    virtual void vfn_0014();
    virtual void vfn_0018();
    virtual void vfn_001c();
    virtual void vfn_0020();
    virtual void vfn_0024();
    virtual void vfn_0028();
    virtual void vfn_002c();
    virtual void vfn_0030();
    virtual void vfn_0034();
    virtual void vfn_0038();
    virtual void vfn_003c();
    virtual void vfn_0040();
    virtual void vfn_0044();
    virtual void vfn_0048();
    virtual void vfn_004c();
    virtual void vfn_0050();
    virtual void vfn_0054();
    virtual void vfn_0058();
    virtual void vfn_005c();
    virtual void vfn_0060();
    virtual void vfn_0064();
    virtual void vfn_0068();
    virtual void vfn_006c();
    virtual void vfn_0070();
    virtual void vfn_0074();
    virtual void vfn_0078();
    virtual void vfn_007c();
    virtual void vfn_0080();
    virtual void vfn_0084();
    virtual void vfn_0088();
    virtual void vfn_008c();
    virtual void vfn_0090();
    virtual void vfn_0094();
    virtual void vfn_0098();
    virtual void vfn_009c();
    virtual void vfn_00a0();
    virtual void vfn_00a4();
    virtual void vfn_00a8();
    virtual void vfn_00ac();
    virtual void vfn_00b0();
    virtual void* GetView();
};

// The shared layout lacks constructor 0x00b6b380; expose it on a fieldless derived helper.
struct RenderedTextureWrapper : public BSRenderedTexture, public NiMemObject
{
    RenderedTextureWrapper(void*, int, int, void*);
};

struct HolderForAccum
{
    virtual void Dispose();
    virtual void Dispatch(void*, void*, void*, int);
    void SetAccumulatorAt(unsigned int, void*, unsigned int);
};

extern "C" __declspec(dllimport) long __stdcall InterlockedIncrement(volatile long*);
extern "C" __declspec(dllimport) long __stdcall InterlockedDecrement(volatile long*);

template <class T> inline NiPointer<T>::NiPointer() : m_pObject(0)
{}

template <class T> __forceinline NiPointer<T>::NiPointer(T* p) : m_pObject(p)
{
    if (m_pObject)
    {
        InterlockedIncrement((volatile long*)&m_pObject->m_uiRefCount);
    }
}

template <class T> __forceinline NiPointer<T>::~NiPointer()
{
    if (m_pObject)
    {
        if (InterlockedDecrement((volatile long*)&m_pObject->m_uiRefCount) == 0)
        {
            m_pObject->DeleteThis();
        }
    }
}

template <class T> inline NiPointer<T>::operator T*() const
{
    return m_pObject;
}

template <class T> inline T* NiPointer<T>::operator->() const
{
    return m_pObject;
}

inline NiUpdateData::NiUpdateData(float t) : fTime(t), pad1(false), pad2(false), pad3(false), pad4(false), pad5(false)
{}

inline NiFixedString::operator const void*() const
{
    return &m_kHandle;
}

struct Allocator
{
    virtual void Delete0();
    virtual void Delete1();
    virtual void Free(void*);
};

struct GameObject
{
    int unk00;
    int unk04;
    int unk08;
    HolderForAccum** nodes;
    int unk10;
    int unk14;
    int unk18;
    ImageSpaceShaderParam** emitters;
    int unk20;
    int unk24;
    int unk28;
    ImageSpaceTexture** assets;
    template <int I> ImageSpaceTexture*& GetAsset()
    {
        return assets[I];
    }
    int unk30;
    int unk34;
    int unk38;
    int unk3C;
    int unk40;
    int unk44;
    int unk48;
    int unk4C;
    int unk50;
    int unk54;
    NiPointer<NiScreenElements> widget;
    float time;
    float previous;
    int unk64;
    float accumulated;
    float step;

    void ImageSpaceEffectWaterDisplacement_Render(void* apGeometry, void* apRenderer, int apParam, int abEndFrame);
};

extern float DAT_010313d4;
extern float DAT_011f9410;
extern float g_ISParam0;
extern float DAT_010542a4;
extern float DAT_01013ea4;
extern unsigned char DAT_011fffec;
extern unsigned char DAT_011fffed;
extern unsigned char DAT_01200000;
extern int DAT_011ffffc;
extern int DAT_011ada08;
extern int DAT_011ada0c;
extern int DAT_011ada18;
extern int DAT_011ada1c;
extern NiPoint2* DAT_011ada04;
extern NiPoint2* DAT_011ada14;
extern Allocator DAT_011ada00;
extern Allocator DAT_011ada10;
extern NiPoint4 DAT_01200004;
extern NiPoint4 DAT_01200014;
extern NiPoint2 DAT_01200024;
extern NiPoint4 DAT_0120002c;
extern NiPoint4 DAT_0120003c;
extern void* DAT_011f9508;
extern ImageSpaceManager* DAT_011f91ac;

static HolderForAccum* GetNode(HolderForAccum* p)
{
    void* d = p ? (void*)((char*)p - 0x6c) : 0;
    return d ? (HolderForAccum*)((char*)d + 0x6c) : 0;
}

// @fnv 0x00ba0900
// src: XBOX_PDB 0x00ba0900
// pdb: ImageSpaceEffectWaterDisplacement::Render | ImageSpaceEffectWaterDisplacement.obj | retail, string-set bridge, high
// pdb params: apGeometry, apRenderer, apParam, abEndFrame
// pdb locals: pparam, tempviewport, peffect, UpdateData, spPartialScreenTriShapeData, i, tmp
void GameObject::ImageSpaceEffectWaterDisplacement_Render(void* apGeometry, void* apRenderer, int apParam, int abEndFrame)
{
    if (DAT_011fffed)
    {
        step = DAT_010313d4;
        float nextTime = time + DAT_011f9410;
        time = nextTime;
        accumulated += nextTime;
    }
    else
    {
        step = DAT_010313d4;
        float nextTime = time + DAT_011f9410;
        time = nextTime;
        accumulated += nextTime;
    }

    ImageSpaceTexture tex54;
    ImageSpaceTexture tex64;
    ImageSpaceTexture tex34;

    tex64.ImageSpaceTexture_BorrowRenderedTexture(8);

    tex34.ImageSpaceTexture_SetTexture((BSRenderedTexture*)new RenderedTextureWrapper(tex64.ImageSpaceTexture_GetRenderedTexture()->BSRenderedTexture_GetTexture(), 0, 1,
                                         ((RenderTargetGroup*)GetAsset<1>()->ImageSpaceTexture_GetRenderedTexture()->GetGroup())->GetView()));

    ImageSpaceTexture tex44;

    if (DAT_011fffec)
    {
        HolderForAccum* node = GetNode(nodes[0]);
        ImageSpaceShaderParam* pEmitter = emitters[0];

        node->SetAccumulatorAt(0, &tex34, 0);
        node->SetAccumulatorAt(1, assets[1], 1);
        node->Dispatch(apGeometry, apRenderer, pEmitter, 1);

        tex44.InitializeFields_00ba3940(assets[1]);
        tex54.InitializeFields_00ba3940(&tex34);
        tex34.InitializeFields_00ba3940(&tex44);
        DAT_011fffec = 0;
    }

    if (DAT_011fffed)
    {
        HolderForAccum* node = GetNode(nodes[1]);
        ImageSpaceShaderParam* pEmitter = emitters[1];

        pEmitter->SetShaderConstantVector4(0, time, 0.0f, 0.0f, 0.0f);
        pEmitter->SetShaderConstantVector4(1, g_ISParam0, 0.0f, 0.0f, 0.0f);
        pEmitter->SetShaderConstantVector4(2, DAT_01200024.x, DAT_01200024.y, 0.0f, 0.0f);
        pEmitter->SetShaderConstantVector4(4, DAT_01200004.x, DAT_01200004.y, DAT_01200004.z, DAT_01200004.w);
        pEmitter->SetShaderConstantVector4(5, DAT_01200014.x, DAT_01200014.y, DAT_01200014.z, DAT_01200014.w);

        node->SetAccumulatorAt(0, &tex34, 0);
        node->SetAccumulatorAt(1, assets[1], 0);
        node->Dispatch(apGeometry, apRenderer, pEmitter, 1);

        if (DAT_011fffed)
        {
            DAT_011ffffc = 0;
            HolderForAccum* handler = GetNode(nodes[2]);
            ImageSpaceShaderParam* secondary = emitters[2];
            handler->SetAccumulatorAt(0, &tex34, 0);

            if ((unsigned int)DAT_011ada08 > 0)
            {
                if (!widget.m_pObject)
                {
                    NiPointer<NiScreenElementsData> spScreenData(
                        new NiScreenElementsData(false, false, 1, 1, 1, 4, 1, 2, 1));
                    widget = new NiScreenElements(spScreenData);

                    NiScreenElementsData* localData0 = (NiScreenElementsData*)widget->m_spModelData.m_pObject;
                    localData0->Insert(4, 0, 0);
                    NiScreenElementsData* localData1 = (NiScreenElementsData*)widget->m_spModelData.m_pObject;
                    localData1->SetRectangle(0, 0.0f, DAT_01013ea4, 1.0f, DAT_010542a4);
                    ((NiScreenElementsData*)widget->m_spModelData.m_pObject)->NiScreenElementsData_UpdateBound();
                    NiScreenElementsData* localData2 = (NiScreenElementsData*)widget->m_spModelData.m_pObject;
                    localData2->FUN_00a88130(0, 0, 0.0f, 0.0f, 1.0f, 1.0f);
                    widget->NiAVObject::UpdateProperties();

                    NiUpdateData kData(0.0f);
                    widget->NiAVObject::Update(kData);

                    widget->SetName(NiFixedString("Partial Screen Trishape"));
                }

                for (int i = 0; i < DAT_011ada08; ++i)
                {
                    NiPoint2* endpoint = &DAT_011ada14[i];
                    DAT_0120002c.x = DAT_011ada04[i].x - DAT_011ada14[i].x;
                    DAT_0120003c.x = DAT_011ada04[i].y - endpoint->y;
                    DAT_0120002c.z = DAT_011ada14[i].x;
                    NiPoint2 tangent;
                    tangent.x = -DAT_0120003c.x;
                    tangent.y = DAT_0120002c.x;
                    tangent.Unitize();
                    DAT_0120002c.y = tangent.x;
                    DAT_0120003c.y = tangent.y;
                    DAT_0120003c.z = endpoint->y;
                    secondary->SetVertexConstantVector4(0, DAT_0120002c.x, DAT_0120002c.y, DAT_0120002c.z, DAT_0120002c.w);
                    secondary->SetVertexConstantVector4(1, DAT_0120003c.x, DAT_0120003c.y, DAT_0120003c.z, DAT_0120003c.w);
                    handler->Dispatch(widget, apRenderer, secondary, 1);
                    ++DAT_011ffffc;
                }

                if (DAT_011ada04)
                {
                    Allocator* a = &DAT_011ada00;
                    a->Free(DAT_011ada04);
                    DAT_011ada04 = 0;
                    DAT_011ada0c = 0;
                    DAT_011ada08 = 0;
                }
                if (DAT_011ada14)
                {
                    Allocator* a = &DAT_011ada10;
                    a->Free(DAT_011ada14);
                    DAT_011ada14 = 0;
                    DAT_011ada1c = 0;
                    DAT_011ada18 = 0;
                }
            }
        }
    }

    DAT_01200000 = 0;
    tex44.InitializeFields_00ba3940(assets[1]);
    tex54.InitializeFields_00ba3940(&tex34);
    tex34.InitializeFields_00ba3940(&tex44);

    int frames = 0;
    while (time - previous > step)
    {
        previous = previous + step;
        if (DAT_011fffed)
        {
            ++frames;
            HolderForAccum* node = GetNode(nodes[4]);
            ImageSpaceShaderParam* pEmitter = emitters[4];
            pEmitter->SetShaderConstantVector4(0, time, 0.0f, 0.0f, 0.0f);
            pEmitter->SetShaderConstantVector4(1, g_ISParam0, 0.0f, 0.0f, 0.0f);
            pEmitter->SetShaderConstantVector4(2, DAT_01200024.x, DAT_01200024.y, 0.0f, 0.0f);
            pEmitter->SetShaderConstantVector4(4, DAT_01200004.x, DAT_01200004.y, DAT_01200004.z, DAT_01200004.w);
            pEmitter->SetShaderConstantVector4(5, DAT_01200014.x, DAT_01200014.y, DAT_01200014.z, DAT_01200014.w);
            node->SetAccumulatorAt(0, &tex34, 0);
            node->SetAccumulatorAt(1, &tex54, 1);
            node->Dispatch(apGeometry, apRenderer, pEmitter, 1);
            DAT_01200000 = 1;
            tex44.InitializeFields_00ba3940(&tex54);
            tex54.InitializeFields_00ba3940(&tex34);
            tex34.InitializeFields_00ba3940(&tex44);
        }
    }

    if (frames % 2 == 0)
    {
        void* renderer = DAT_011f9508;
        ImageSpaceManager* pManager = DAT_011f91ac;
        pManager->ImageSpaceManager_RenderEffect(0x22, renderer, tex54.ImageSpaceTexture_GetRenderedTexture(), tex34.ImageSpaceTexture_GetRenderedTexture(), 0, 1);
    }

    if (tex64.GetTexture())
    {
        tex64.ImageSpaceTexture_ReturnRenderedTexture();
    }
}

extern const float DAT_011add48[];

struct ElevenPassEffect : ImageSpaceEffect
{
    void InitFromEffectInitData(ImageSpaceManager* manager, int unused);
};

// @fnv 0x00ba4940
void ElevenPassEffect::InitFromEffectInitData(ImageSpaceManager* manager, int unused)
{
    SetTextureArraySize(11);

    auto* param = new ImageSpaceShaderParam();
    param->AllocateShaderConstants(0, 0x18);
    param->m_bTextureFlags[1] = false;
    param->CopyParamData(3, DAT_011add48, 0x40);
    SetEffectAt(0, manager->GetEffect(65), param, 2);
    pEffectParamList.SetAt(0, param);
    SetEffectParamAt(0, 1, 1);

    for (int i = 1; i <= 7; ++i)
    {
        pEffectParamList.SetAt(i, nullptr);
        SetArrayEntry(i, 2, 3, 0, 0);
        SetEffectAt(i, manager->GetEffect(15 + i), nullptr, 2);
    }

    for (int i = 8; i <= 9; ++i)
    {
        param = new ImageSpaceShaderParam();
        param->AllocateShaderConstants(0, 0x18);
        param->CopyParamData(3, DAT_011add48, 0x40);
        SetEffectAt(i, manager->GetEffect(65), param, 0);
        pEffectParamList.SetAt(i, param);
        SetEffectParamAt(i, 2, 1);
    }

    param = new ImageSpaceShaderParam();
    param->AllocateShaderConstants(0, 0x18);
    SetEffectAt(10, manager->GetEffect(34), param, 0);
    pEffectParamList.SetAt(10, param);
    SetEffectParamAt(10, 1, 0);
}

class ImageSpaceEffectWaterDisplacement : public ImageSpaceEffect
{
  public:
    void Setup(ImageSpaceManager*, ImageSpaceEffectParam*) override;
};

// @fnv 0x00ba04c0
// pdb: ImageSpaceEffectWaterDisplacement::Setup | ImageSpaceEffectWaterDisplacement.obj | retail, object-file run extension, low
void ImageSpaceEffectWaterDisplacement::Setup(ImageSpaceManager* manager, ImageSpaceEffectParam*)
{
    SetTextureArraySize(9);
    pTextures.SetSize(2);
    for (int i = 0; i < 9; ++i)
    {
        auto* param = new ImageSpaceShaderParam;
        param->AllocateShaderConstants(2, 6);
        param->m_bTextureFlags[1] = false;
        if (i < 2 || i >= 6)
            param->SetBlurClearMode();
        pEffectParamList.SetAt(i, param);
        SetEffectAt(i, manager->GetEffect(105 + i), param, 0);
    }
}

#include <math.h>
extern int DAT_011ff9f0;

void __cdecl FUN_00b97fa0(int abEnabled, int aeLock);
void __cdecl BSRenderState_SetAlphaBlendFunc(int aeSrcRGB, int aeDestRGB, int aeLock);

// Image-space effects share this virtual render interface (slot 4).
struct DrawOwner384
{
    virtual void v0();
    // The final argument is a boolean forwarded to each sub-effect.
    virtual void Draw(void* a1, void* a2, void* a3, bool a4);
    virtual void v2();
    virtual void v3();
    virtual void Begin(void* a3);
    virtual void End();
    virtual void v6();
    virtual void Bind(void* a3);
    int unk04;
    int unk08;
    DrawOwner384** m_parts;
    int unk10;
    int unk14;
    int unk18;
    void** m_data;
    void SetEffectParams(int index);
};

// Begins a draw pass, iterates over m_parts to recursively draw, and ends the pass.
// @fnv 0x00ba4d20
void DrawOwner384::Draw(void* apArg1, void* apArg2, void* a3, bool abFlag)
{
    Begin(a3);
    float t = (float)ceil(ImageSpaceBlur::amount);
    int n = (int)t;
    if (ImageSpaceBlur::HasCameraMotion() && n < 2)
        n = 2;
    for (int i = 0; i < 8; i++)
    {
        if (i < 1 || i == n)
        {
            SetEffectParams(i);
            Bind(a3);
            m_parts[i]->Draw(apArg1, apArg2, m_data[i], abFlag);
        }
    }
    int iFinalIndex;
    if (ImageSpaceBlur::amount < 1.0f)
    {
        SetEffectParams(10);
        Bind(a3);
        m_parts[10]->Draw(apArg1, apArg2, m_data[10], abFlag);
        if (ImageSpaceBlur::amount < 1.0f)
        {
            iFinalIndex = 9;
            FUN_00b97fa0(1, 1);
            BSRenderState_SetAlphaBlendFunc(6, 7, 0);
        }
        else
        {
            iFinalIndex = 8;
        }
    }
    else
    {
        iFinalIndex = 8;
    }
    SetEffectParams(iFinalIndex);
    Bind(a3);
    m_parts[iFinalIndex]->Draw(apArg1, apArg2, m_data[iFinalIndex], abFlag);
    if (ImageSpaceBlur::amount < 1.0f)
    {
        DAT_011ff9f0--;
        FUN_00b97fa0(0, 0);
    }
    End();
}
