"""Bind the two actual Win32 camera clone slots without changing matching sources."""
from x86_camera_stream import CAMERA, SCREEN
from x86_doors import block, edit


def camera_clone(text, path):
    if path == 'include/NiCamera.h':
        return edit(text, '    NiCamera();', '''    NiCamera();
    NiObject* MakeClone(CloningProcess& process) override;
    void CopyCameraMembers(NiCamera* dest, CloningProcess& process);''')
    if path == 'include/NiScreenSpaceCamera.h':
        return edit(text, '    NiScreenSpaceCamera();', '''    NiScreenSpaceCamera();
    NiObject* MakeClone(CloningProcess& process) override;''')
    if path == CAMERA:
        # Use the same class tag as NiAVObject. The private struct tag changes
        # MSVC decorations even for unrelated methods emitted in this unit.
        text = block(text, 'struct CloningProcess\n', '// @fnv 0x00a713e0', '')
        text = block(text, 'void* __fastcall NiCamera_CreateClone(', '// @fnv 0x00a71430', '''NiObject* NiCamera::MakeClone(CloningProcess& process)
{
    NiCamera* dest = new NiCamera();
    CopyCameraMembers(dest, process);
    return dest;
}

''')
        text = block(text, 'union FUN_00a70f60_FloatBits', '// @fnv 0x00a70f60', '')
        return block(text, 'void __thiscall FUN_00a70f60_Obj::NiCamera_CopyMembers(',
                     'struct CameraWindowRay : NiCamera', '''void NiCamera::CopyCameraMembers(NiCamera* dest, CloningProcess& process)
{
    static_assert(offsetof(NiCamera, m_aafWorldToCam) == 0x9C && sizeof(m_aafWorldToCam) == 0x40);
    static_assert(offsetof(NiCamera, m_kWorld.m_Translate) == 0x8C && sizeof(m_kWorld.m_Translate) == 12);
    static_assert(offsetof(NiCamera, m_kViewFrustum) == 0xDC && sizeof(m_kViewFrustum) == 28);
    static_assert(offsetof(NiCamera, m_kPort) == 0x100 && sizeof(m_kPort) == 16);
    static_assert(offsetof(NiCamera, m_fLODAdjust) == 0x110);
    static_assert(offsetof(NiCamera, m_fMinNearPlaneDist) == 0xF8);
    static_assert(offsetof(NiCamera, m_fMaxFarNearRatio) == 0xFC);
    NiAVObject::CopyMembers_00a5ac90(dest, process);
    ::memmove(dest->m_aafWorldToCam, m_aafWorldToCam, sizeof(m_aafWorldToCam));
    // The PC copies world translation, not the world rotation or scale.
    ::memmove(&dest->m_kWorld.m_Translate, &m_kWorld.m_Translate, sizeof(m_kWorld.m_Translate));
    ::memmove(&dest->m_kViewFrustum, &m_kViewFrustum, sizeof(m_kViewFrustum));
    ::memmove(&dest->m_kPort, &m_kPort, sizeof(m_kPort));
    dest->m_fLODAdjust = m_fLODAdjust;
    dest->m_fMinNearPlaneDist = m_fMinNearPlaneDist;
    dest->m_fMaxFarNearRatio = m_fMaxFarNearRatio;
}

''')
    if path != SCREEN:
        return text
    # 0109FAB4+48 overrides the camera slot. Never slice this to NiCamera.
    text = block(text, 'struct ScreenCameraCopyOperation', '// @fnv 0x00a91e90', '''namespace fnv_00a916a0 {
void __fastcall CopyScreenSpaceCameraMembers(NiScreenSpaceCamera*, void*, NiScreenSpaceCamera*, CloningProcess&) throw();
}

''')
    text = block(text, 'NiScreenSpaceCamera* __fastcall CreateScreenSpaceCamera(', 'struct ElemRef\n',
                 '''NiObject* NiScreenSpaceCamera::MakeClone(CloningProcess& process)
{
    static_assert(sizeof(NiScreenSpaceCamera) == 0x134);
    auto* p = static_cast<NiScreenSpaceCamera*>(NiScreenSpaceCamera::operator new(sizeof(NiScreenSpaceCamera)));
    auto* dest = p ? p->NiScreenSpaceCamera_00a91d80() : nullptr;
    fnv_00a916a0::CopyScreenSpaceCameraMembers(this, nullptr, dest, process);
    return dest;
}

''')
    text = block(text, 'struct CameraCopyCalls', 'inline NiTObjectArray<NiScreenPolygonPtr>& ScreenCameraSequencesA', '')
    return edit(text, 'reinterpret_cast<CameraCopyCalls*>(self)->CopyBaseMembers(pkDest, kCloning);',
                'self->NiCamera::CopyCameraMembers(pkDest, kCloning);')
