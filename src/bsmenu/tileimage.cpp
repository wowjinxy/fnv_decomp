// bsmenu/tileimage.cpp: TileImage, FileFinder, BGSTextureSet, NiNode and more (7 functions)

#include "../../include/AutoMemContext.h"
#include "../../include/GO.h"
#include "../../include/NiFixedString.h"
#include "../../include/NiNode.h"
#include "../../include/NiObject.h"
#include "../../include/NiTexture.h"
#include "../../include/NiSourceTexture.h"
#include "../../include/Setting.h"
#include "../../include/NiGeometry.h"
#include "../../include/BGSTextureSet.h"
#include "../../include/BSShaderTextureSet.h"
#include "../../include/BSTextureSet.h"
#include "../../include/ExtraDataList.h"
#include "../../include/NiPoint3.h"
#include "../../include/NiPoint2.h"
#include "../../include/NiGeometryData.h"
#include "../../include/NiTriShape.h"
#include "../../include/BSScissorTriShape.h"
#include "../../include/Interface.h"
#include "../../include/NiExtraData.h"
#include "../../include/MemoryManager.h"
#include "../../include/Tile.h"
#include "../../include/TileImage.h"
#include "../bssystem/filefinder_filefinder_decls.h"
#include <cstring>
#include "../../include/TileShaderProperty.h"
#include "../../include/BSShaderManager.h"


inline void NiTexture::IncRefCount()
{
    InterlockedIncrement((long*)&m_uiRefCount);
}
inline void NiTexture::DecRefCount()
{
    if (InterlockedDecrement((long*)&m_uiRefCount) == 0)
        DeleteThis();
}
inline void NiRefObject::IncRefCount()
{
    InterlockedIncrement((long*)&m_uiRefCount);
}
inline void NiRefObject::DecRefCount()
{
    if (InterlockedDecrement((long*)&m_uiRefCount) == 0)
        DeleteThis();
}
inline void NiNode::IncRefCount()
{
    InterlockedIncrement((long*)&m_uiRefCount);
}
inline void NiNode::DecRefCount()
{
    if (InterlockedDecrement((long*)&m_uiRefCount) == 0)
        DeleteThis();
}

template <class T> inline NiPointer<T>::NiPointer() : m_pObject(0)
{
    if (m_pObject != 0)
        m_pObject->IncRefCount();
}
template <class T> inline NiPointer<T>::NiPointer(T* pkNew) : m_pObject(pkNew)
{
    if (m_pObject != 0)
        m_pObject->IncRefCount();
}

template <class T> inline NiPointer<T>::operator T*() const
{
    return m_pObject;
}
template <class T> inline T* NiPointer<T>::operator->() const
{
    return m_pObject;
}
template <class T> __forceinline NiPointer<T>::~NiPointer()
{
    if (m_pObject != 0)
        m_pObject->DecRefCount();
}

extern Setting g_011d33f0;
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 81
typedef char tileimage_size_check[sizeof(TileImage) == 0x48 ? 1 : -1];
#endif
#line 82
typedef char tileimage_flags_check[offsetof(Tile, uiFlags) == 0x30 ? 1 : -1];
typedef char tileimage_texture_check[offsetof(TileImage, spTexture) == 0x3c ? 1 : -1];
class TextureReceiver
{
  public:
    void BSRenderedTexture_GetTexture();
};
class GlobalObject_00633c90
{
  public:
    char data[4];
};
extern GlobalObject_00633c90 g_011ded3c;
// pdb: class TaskQueueInterface, size 0x10 (here 0x1), 4 members
class TaskQueueInterface
{
  public:
    static void CopyStringToBuffer(char*, unsigned int, const char*);
    static int AppendStringToBuffer(char*, unsigned int, const char*);
};


// @fnv 0x00a20580
// pdb: TileImage::PostParse | TileImage.obj | retail, vtable slot, high
// pdb params: aiTrait, afValue, axString
Tile* TileImage::SetTraitValue(int aiTrait, float afValue, const char* axString)
{
    if ((aiTrait == 0xfa1 || aiTrait == 0xfa2) && !(uiFlags & 1))
        SetImageFlags(1);
    else if ((aiTrait == 0xfb1 || aiTrait == 0xfb0) && !(uiFlags & 16))
        SetImageFlags(16);
    else if (aiTrait == 0xfcc && GetValue(0xff9))
        SetImageFlags(16);
    return 0;
}

// @fnv 0x0078cdf0
// pdb: Main::GetMenuBGTexture | LoadingMenu.obj | debug, object-file gap fill, medium
void TileImage::UpdateTileImage()
{
    ((ExtraDataList*)&g_011ded3c)->GetStartingAngle(0)->BSRenderedTexture_GetTexture();
}

// @fnv 0x00a1f6e0
// pdb: TileImage::Init | TileImage.obj | retail, upstream name already matches, high
// pdb params: apParent, apName, apReplacedTile
void TileImage::Init(Tile* apParent, const char* apName, Tile* apReplacedTile)
{
    int unused[2];
    Tile::Init(apParent, apName, apReplacedTile);
    Set(0xff5, 255.0f, true);
    Set(0xfb2, 255.0f, true);
    Set(0xfb3, 255.0f, true);
    Set(0xfb4, 255.0f, true);
    Set(0xfa9, 255.0f, true);
    Set(0xfad, 1.0f, true);
    Set(0xfa3, 1.0f, true);
    SetTileType(3);
    fScale = 1.0f;
    spTexture = (NiTexture*)0;
    bIsScissor = false;
}

// Allocates a BSShaderTextureSet and copies each non-empty texture path from textures into it, prefixed with Data\Textures\.
// @fnv 0x00592d20
// pdb: BGSTextureSet::GetTextureFilename | BGSTextureSet.obj | debug, object-file run extension, low
// pdb params: aiType
// pdb locals: pretval
BSShaderTextureSet* BGSTextureSet::BuildShaderTextureSet()
{
    BSShaderTextureSet* result = new BSShaderTextureSet;
    for (int i = 0; i < 6; ++i)
    {
        const char* path = GetTexture((BSShaderProperty::TextureTypeEnum)i);
        if (path && *path)
        {
            char szFullPath[260];
            TaskQueueInterface::CopyStringToBuffer(szFullPath, 260, "Data\\Textures\\");
            TaskQueueInterface::AppendStringToBuffer(szFullPath, 260, path);
            result->SetTexture((BSShaderProperty::TextureTypeEnum)i, szFullPath);
        }
    }
    return result;
}

// Exe 0x00a1f7d0: unit-local TileimageInterfaceView view used by this matched implementation.
struct TileimageInterfaceView
{
    static float __cdecl GetInterfaceFloat();
};
extern char* EmptyFS;
inline NiFixedString& NiFixedString::operator=(const char* pc)
{
    if (m_kHandle != pc)
    {
        char* kHandle = m_kHandle;
        m_kHandle = NiGlobalStringTable::AddString(pc);
        NiGlobalStringTable::DecRefCount(kHandle);
    }
    return *this;
}
inline const char* Setting::GetString()
{
    const char* r;
    if (this)
        r = *(const char**)&uValue;
    else
        r = 0;
    return r;
}
inline GO& GO::operator=(void* pObject)
{
    if (m_pObject != pObject)
    {
        if (m_pObject)
            ((NiTexture*)m_pObject)->DecRefCount();
        m_pObject = pObject;
        if (m_pObject)
            ((NiTexture*)m_pObject)->IncRefCount();
    }
    return *this;
}

namespace L {
struct NiTexturePtr
{
    NiTexture* m_pObject;
    NiTexturePtr(NiTexture* p = 0)
    {
        m_pObject = p;
        if (m_pObject != 0)
            m_pObject->IncRefCount();
    }
    ~NiTexturePtr()
    {
        if (m_pObject != 0)
            m_pObject->DecRefCount();
    }
    bool operator==(const NiTexture* p) const
    {
        return m_pObject == p;
    }
};
}
bool fnv_NiStreamGetTexture(char*, L::NiTexturePtr*);

// Builds a Data\Textures\ path from apFilename, looks up the texture, and falls back to a default setting string if not found.
// @fnv 0x00a1f7d0
// src: XBOX_RETAIL_PDB 0x00a1f7d0
// pdb: TileImage::ConvertToActualFilename | TileImage.obj | retail, call graph, high
// pdb params: apFilename, afScale, afZoom, axOut
// pdb locals: path, aspect, sptex
void TileImage_ConvertToActualFilename(const char* apFilename, float* afScale, float afZoom, char* axOut)
{
    if (!apFilename || !*apFilename || *apFilename == ' ')
        return;
    float aspect = TileimageInterfaceView::GetInterfaceFloat();
    *afScale = 1.0f;
    if (strlen(apFilename) > 260 - sizeof("Data\\Textures\\"))
    {
        axOut[0] = '\0';
        return;
    }
    strcpy_s(axOut, 260, "Data\\Textures\\");
    strcat_s(axOut, 260, apFilename);
    L::NiTexturePtr sptex;
    NiFixedString path((const char*)axOut);
    fnv_NiStreamGetTexture(path.m_kHandle, &sptex);
    if (sptex == 0)
    {
        if (!g_fileFinder || !g_fileFinder->GetFileLocation(axOut, axOut, 6, 0xffffffff))
        {
            if (*afScale != 1.0)
            {
                strcpy_s(axOut, 260, "Data\\Textures\\");
                strcat_s(axOut, 260, apFilename);
                if (g_fileFinder && g_fileFinder->GetFileLocation(axOut, 0, 6, 0xffffffff))
                    *afScale = 1.0f;
                else
                    strcpy_s(axOut, 260, g_011d33f0.GetString());
            }
            else
            {
                strcpy_s(axOut, 260, g_011d33f0.GetString());
            }
        }
    }
}

namespace fnv_00a1fa20 {
#ifndef _WIN64   // a 32-bit layout (4-byte pointers): checked on 32-bit builds
#line 280
typedef char _sizecheck_NiFixedString[sizeof(NiFixedString) == 4 ? 1 : -1];
#endif
#line 281
typedef char _sizecheck_AutoMemContext[sizeof(AutoMemContext) == 4 ? 1 : -1];

extern __declspec(thread) int OM06_tlsMemContext;
class BSFileEntry;
struct TextureFileEntrySetter
{
    static void __cdecl SetTexture(NiTexture*, const BSFileEntry*);
};
// Exe 0x00a1fa20: unit-local TileimageInterfaceView view used by this matched implementation.
struct TileimageInterfaceView
{
    static void __cdecl PrintDebugMessage(const char*, ...);
};
extern NiTexture::TextureFormatPreferences DAT_011a9598;
void* __cdecl _fnv_zlib_memset(void*, int, unsigned int);
void __cdecl TileImage_ConvertToActualFilename(const char*, float&, float, char*);
char* __cdecl FUN_00ec7750(const char*, const char*);
void __cdecl fnv_NiStreamGetTexture(const char*, NiPointer<NiTexture>&);
static inline int GetCurrentMemoryContext()
{
    return OM06_tlsMemContext;
}
static inline void SetCurrentMemoryContext(int context)
{
    OM06_tlsMemContext = context;
}
}  // namespace fnv_00a1fa20
inline AutoMemContext::AutoMemContext(int context)
{
    iOldMemContext = (MEM_CONTEXT)fnv_00a1fa20::GetCurrentMemoryContext();
    fnv_00a1fa20::SetCurrentMemoryContext(context);
}
inline AutoMemContext::~AutoMemContext()
{
    fnv_00a1fa20::SetCurrentMemoryContext(iOldMemContext);
}
namespace fnv_00a1fa20 {
// @fnv 0x00a1fa20
// src: XBOX_RETAIL_PDB 0x00a1fa20
// pdb: TileImage::AddToTesTextures | TileImage.obj | retail, unique string literal, high
// pdb params: apFilename, afScale, aspTexture, afZoom, apDataImage
// pdb locals: pfname, path, tempAutoPause, tempMemContext
void __cdecl TileImage_AddToTesTextures(const char* apFilename, float& afScale, NiPointer<NiTexture>& aspTexture, float afZoom,
                                NiPointer<NiTexture> apDataImage)
{
    if (!apDataImage)
    {
        char acTexturePath[1024];
        acTexturePath[0] = 0;
        _fnv_zlib_memset(acTexturePath + 1, 0, 0x3ff);
        TileImage_ConvertToActualFilename(apFilename, afScale, afZoom, acTexturePath);
        if (acTexturePath[0])
        {
            NiFixedString path((const char*)acTexturePath);
            fnv_NiStreamGetTexture(path.m_kHandle, aspTexture);
            if (!aspTexture && g_fileFinder && g_fileFinder->GetFileLocation(acTexturePath, 0, 0, 0xffffffff))
            {
                path = (const char*)acTexturePath;
                AutoMemContext tempMemContext(0xd);
                ((GO*)&aspTexture)->operator=(NiSourceTexture::Create(path, DAT_011a9598, true, false));
                if (aspTexture)
                {
                    if (!FUN_00ec7750(acTexturePath, "oading\\load_"))
                        TextureFileEntrySetter::SetTexture((NiTexture*)aspTexture, 0);
                }
                else
                {
                    TileimageInterfaceView::PrintDebugMessage("*** ERROR: Could not create ptexture '%s'!", acTexturePath);
                }
            }
        }
    }
    else
    {
        aspTexture = apDataImage;
    }
    return;
}
}  // namespace fnv_00a1fa20

inline void NiNode::SetExtraBuffer(void* buffer)
{
    ((NiGeometry*)this)->m_spShader = (NiShader*)buffer;
}

template <class T> inline NiPointer<T>& NiPointer<T>::operator=(const NiPointer<T>& kSrc)
{
    if (m_pObject != kSrc.m_pObject)
    {
        if (m_pObject != 0)
            m_pObject->DecRefCount();
        m_pObject = kSrc.m_pObject;
        if (m_pObject != 0)
            m_pObject->IncRefCount();
    }
    return *this;
}

namespace ImageNodeBuild {
extern MemoryManager g_GameAllocator;
}  // namespace ImageNodeBuild

inline NiPoint3::NiPoint3(float vx, float vy, float vz) : x(vx), y(vy), z(vz)
{}

inline NiPoint2::NiPoint2(float vx, float vy) : x(vx), y(vy)
{}

__forceinline void* NiPoint2::operator new[](size_t n)
{
    return ImageNodeBuild::g_GameAllocator.Game_DoHeapAlloc((unsigned)n);
}

namespace ImageNodeBuild {
extern void* __cdecl _NiMalloc_00aa1070(unsigned int);
extern void* __cdecl Object_DispatchCommandFour(unsigned int);
extern void* __cdecl Interface_GetInterfaceRoot();
extern void* __cdecl Interface_AttachDefaultAlphaProperty(void*);
extern void __cdecl Interface_SetNeedToUpdate(int);
extern void __cdecl FUN_00a5b690_(const char*);
extern char DAT_010954cc[];
struct FUN_00a1f610 : NiExtraData
{
    void* tile;
    NiNode* node;
    static __forceinline void* operator new(size_t)
    {
        return Object_DispatchCommandFour(0x14);
    }
    FUN_00a1f610(void* owner, NiNode* model) : tile(owner), node(model)
    {
        SetName(NiFixedString((const char*)DAT_010954cc));
    }
};
extern void* __cdecl FUN_00a5b690(const char*);
extern char kGeometryName[];
static __forceinline void GD(NiNode* n)
{
    ((NiGeometry*)n)->m_spModelData->FUN_00a67050(0);
}
static __forceinline NiNode* AsN(NiNode* p)
{
    return p;
}

}  // namespace ImageNodeBuild

// Builds a quad geometry object, attaches it beneath a node returned by FUN_00a089c0() or a fallback, and returns the containing node.
// @fnv 0x00a1fd50
// pdb: TileImage::MakeNode | TileImage.obj | retail, string-set bridge, high
// pdb locals: apParent, pvert_order, pvertices, pbar, pcolors, pshader, ptileShader, ptextures, pnormals
NiNode* TileImage::CalculateNode()
{
    using namespace ImageNodeBuild;
    NiNode* cnt_lgft;
    cnt_lgft = GetNiNode();
    NiPointer<NiNode> ptr_k;

    NiPoint3* vertices_nriq;
    vertices_nriq = new NiPoint3[4];
    void* s_xx;
    s_xx = 0;
    NiPoint2* extraBuffer_tjnslw;
    extraBuffer_tjnslw = new NiPoint2[4];
    unsigned short* indices_tyg;
    indices_tyg = static_cast<unsigned short*>(_NiMalloc_00aa1070(6 * sizeof(unsigned short)));
    NiPoint3* previous_zphzqj;
    previous_zphzqj = 0;

    vertices_nriq[0] = NiPoint3(0.0f, 0.0f, 0.0f);
    vertices_nriq[1] = NiPoint3(0.0f, 0.0f, -1.0f);
    vertices_nriq[2] = NiPoint3(1.0f, 0.0f, 0.0f);
    vertices_nriq[3] = NiPoint3(1.0f, 0.0f, -1.0f);
    indices_tyg[0] = 0;
    indices_tyg[1] = 1;
    indices_tyg[2] = 2;
    indices_tyg[3] = 2;
    indices_tyg[4] = 1;
    indices_tyg[5] = 3;

    extraBuffer_tjnslw[0] = NiPoint2(0.0f, 0.0f);
    extraBuffer_tjnslw[1] = NiPoint2(0.0f, 1.0f);
    extraBuffer_tjnslw[2] = NiPoint2(1.0f, 0.0f);
    extraBuffer_tjnslw[3] = NiPoint2(1.0f, 1.0f);

    if (IsTraitNonZero(0xfae))
    {
        // PC 00a20047: truncate both logical menu dimensions, not the renderer's pixel size.
        ((GO*)&ptr_k)->operator=(
            new BSScissorTriShape(4, vertices_nriq, previous_zphzqj, nullptr, extraBuffer_tjnslw, 1,
                                  DataFlags_None, 2, indices_tyg, 0, 0,
                                  static_cast<int>(Interface::GetScreenWidth()),
                                  static_cast<int>(Interface::GetScreenHeight())));
        bIsScissor = true;
    }
    else
    {
        ((GO*)&ptr_k)->operator=(
            new NiTriShape(4, vertices_nriq, previous_zphzqj, nullptr, extraBuffer_tjnslw, 1, DataFlags_None, 2, indices_tyg));
        bIsScissor = false;
    }

    ptr_k->SetName(NiFixedString((const char*)kGeometryName));
    GD(ptr_k);

    ((GO*)&spTSP)->operator=(
        new TileShaderProperty(false));
    ptr_k->AttachProperty(spTSP.m_pObject);

    void* v_r;
    void* kIter_bw;
    kIter_bw = BSShaderManager::GetShader(0x20);
    v_r = kIter_bw;
    ptr_k->SetExtraBuffer(v_r);

    ((GO*)&spModel)->operator=(new NiNode(0));
    spModel->AttachChildInAvailableSlot((NiAVObject*)(NiNode*)ptr_k, true);
    if (0 == cnt_lgft)
        cnt_lgft = (NiNode*)Interface_GetInterfaceRoot();
    cnt_lgft->AttachChildInAvailableSlot((NiAVObject*)(NiNode*)spModel, true);

    spModel->SetName(NiFixedString((const char*)xName.pString));
    Interface_AttachDefaultAlphaProperty(ptr_k);
    spModel->UpdateProperties();
    Interface_SetNeedToUpdate(1);

    spModel->SetExtraDataName(new FUN_00a1f610(this, (NiNode*)spModel));

    Tile_FinalPostParse(0xfad, FUN_00a011b0(0xfad, 0));
    if (IsTraitNonZero(0xfae))
        Tile_SetChangeFlag(0x100);
    Tile_SetChangeFlag(0x3d);
    return (NiNode*)spModel;
}
