#pragma once

#include <stddef.h>
#include "NiAVObject.h"
#include "NiLayoutCheck.h"
#if defined(_M_X64)
#pragma pack(push, 8)
#endif
class FaceGenUndo;
template <class T> class NiTPrimitiveArray;

class GeometryData;
class Tile__Extra;
class NiPointLight;
class Motion;
class UpdData;
class TreeCloneProcess;
class FloatMatrix3;
namespace L { class NiFixedString; }
template <class T> class ChildPtr;
template <class T> class ChildArray;

#include "NiTNewInterface.h"
#include "NiTObjectArray.h"

// pdb: class NiNode, size 0xd0 (here 0xac), bases: NiAVObject, 1 members
class NiNode : public NiAVObject
{
  public:
    NiNode(unsigned short arraySize);
    const NiRTTI* GetRTTI() const override;
    static const NiRTTI ms_kRTTI;
    virtual ~NiNode();

    virtual void LoadBinary(NiStream& stream);
    virtual void LinkObject(NiStream& kStream);
    virtual void SaveBinary(NiStream& stream);
    bool IsEqual(NiObject* other) const override;
    void GetViewerStrings(NiViewerStringsArray* strings) override;
    void UpdateControllers(NiUpdateData& data) override;
    virtual void ProcessClone(CloningProcess& process);
    virtual NiAVObject* GetObjectByName(const NiFixedString& kName) const;
    virtual void UpdateDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);
    virtual void UpdateSelectedDownwardPass(NiUpdateData& UpdateData, unsigned int uFlags);
    void UpdateRigidDownwardPass(NiUpdateData& data, unsigned flags) override;
    virtual void UpdatePropertiesDownwardPass(NiPropertyState* pkParentState);
    void UpdatePropertiesUpward(NiPropertyState*& output);
    virtual void UpdateWorldBound();
    virtual void UpdateTransformAndBounds(NiUpdateData& UpdateData);
    virtual void OnVisible(NiCullingProcess& culler);

    virtual void AttachChildInAvailableSlot(NiAVObject* child, bool bFirstAvail);
    virtual void AddObjectAt(unsigned int index, NiAVObject* object);
    virtual void RemoveObject2(NiAVObject* object, NiAVObject** removed);
    virtual void RemoveObject(NiAVObject* object);
    virtual void RemoveNthObject2(unsigned int index, NiAVObject** removed);
    virtual void RemoveNthObject(unsigned int index);
    virtual void ReplaceNthObject2(unsigned int index, NiAVObject* object, NiAVObject** removed);
    virtual void ReplaceNthObject(unsigned int index, NiAVObject* object);
    virtual void UpdateUpwardPass();

    static const unsigned int APP_CULLED_MASK = 1;

    void IncRefCount();
    void DecRefCount();
    void AssignFixedString(const L::NiFixedString& name);
    void SetName(const NiFixedString& name);
    using NiAVObject::SetName;
    void SetExtraDataName(void* extra);
    void SetExtraDataName(Motion* motion);
    bool AddExtraData(Tile__Extra* extra);
    using NiAVObject::AddExtraData;
    GeometryData* GetGeometryData();
    void SetExtraBuffer(void* buffer);
    void SetHidden(bool hidden, unsigned int mask);
    void Update(const UpdData& data);
    using NiAVObject::Update;
    void SetSelectiveUpdateFlags(bool& selective, bool transforms, bool& rigid) override;
    void PurgeRendererData(NiRenderer* renderer) override;
    void CopyMemberData(NiNode* target, CloningProcess& process);
    using NiAVObject::CopyMemberData;
    void ReadChildListFromStream(NiStream& kStream);
    void ReadChildListFromStream(void* kStream);

    using NiAVObject::NiAVObject_AttachProperty;
    NiBound* NiAVObject_GetWorldBound();
    using NiAVObject::NiAVObject_GetWorldBound;
    NiAVObject* NiNode_GetAtChecked(unsigned int i);
    using NiAVObject::NiNode_GetAtChecked;
    unsigned int NiNode_GetChildCount();
    unsigned int FUN_0043b480();
    NiAVObject* FUN_0043b4a0(unsigned int i);

    void BSShaderPPLightingProperty_SetLODTexParams(float x, float y, float z);
    void SetRotate_0043fa80(const FloatMatrix3& rotation);
    using NiAVObject::SetRotate_0043fa80;
    void NiNode_RemoveAllChildren();
    void NiAVObject_SetSelectiveUpdate(bool enabled);
    void NiNode_CompactChildArray();
    void NiAVObject_SetAlwaysDraw(bool enabled);
    void DetachAllChildren_00572160();
    NiAVObject* NiAVObject_GetWorldRotate(bool flag);
    using NiAVObject::NiAVObject_GetWorldRotate;
    void NiAVObject_SetDisplayObject(bool enabled);
    void FUN_006404b0(float fAngle, float x, float y, float z);
    void UpdateDownwardPass_00a7dae0(NiUpdateData& data, unsigned int flags);
    void BSMultiBoundNode_LoadBinary(NiStream& arStream);

    void RemoveControlledTargets(NiAVObject* object);
    unsigned int GetNumChildren();
    NiAVObject* GetAt(unsigned int i);
    NiAVObject* GetChildAt(unsigned int i);
    ChildArray<ChildPtr<NiAVObject> >& GetChildren();
    void DetachAllChildren();
    NiPoint3& GetLocalTranslate();
    void SetLocalTranslate(const NiPoint3& position);
    void SetLocalTranslate(float x, float y, float z);
    using NiAVObject::GetBoundingVolume;
    using NiAVObject::GetParent;
    using NiAVObject::GetName;
    using NiAVObject::AttachProperty;
    NiObject* GetControllers();
    using NiAVObject::GetControllers;
    NiNode* Clone();
    NiNode* CloneWithProcess(TreeCloneProcess* process);
    void ApplyRDTNodeScales();
    NiAVObject* operator->();

    void AttachChildInAvailableSlot(NiPointLight* child, bool firstAvailable);
    void AttachChildInAvailableSlot(NiObject* child, bool firstAvailable);
    void AddObject(NiAVObject* object, bool firstAvailable);
    void AddObject(NiNode* object, bool firstAvailable);
    void PlaceChildAtIndex(unsigned int index, NiAVObject* child);
    void DetachChildAlt(NiAVObject* child, NiPointer<NiAVObject>& removed);
    void DetachChildAlt(NiAVObject* child);
    void DetachChildAlt(NiNode* child);
    void InsertChild(NiAVObject* child);
    void InsertChild(NiNode* child);
    void InsertChild(const char* child);
    void DetachChildAtAlt(unsigned int index, NiPointer<NiAVObject>& removed);
    void RemoveChildAt(unsigned int index);
    void SetAt(unsigned int index, NiAVObject* child);
    NiAVObject* GetObjectByBone(int bone);
    NiObject* MakeClone(CloningProcess& process) override;
    int GetPropertyType();
    const void* GetType();
    NiNode* GetNiNode();
    BSFadeNode* GetFadeNode();
    void SetBool(int a, int b, int c);

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;

  protected:
    static void AssignChildResult(NiAVObject** output, const NiPointer<NiAVObject>& child);
  private:
    void DetachChildAt(unsigned index, NiAVObject** removed);
};

FNV_NI_LAYOUT_CHECK(NiNode_size_check, sizeof(NiNode), 172, 232);
FNV_NI_LAYOUT_CHECK(NiNode_children_offset_check, offsetof(NiNode, m_kChildren), 0x9c, 0xd0);
#if defined(_M_X64)
#pragma pack(pop)
#endif
