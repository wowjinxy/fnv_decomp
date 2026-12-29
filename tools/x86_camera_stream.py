"""Win32 camera NIF reader and loader registration. Leave matching units intact."""
from x86_camera_aim import CAMERA, MAIN
from x86_doors import block, edit

SDM = MAIN + 'nimainsdm.cpp'
SCREEN = MAIN + 'nioldscreenspace.cpp'


def camera_stream(text, path):
    if path == SDM:
        text = edit(text, 'void __cdecl NiCamera_CreateObject();', 'NiObject* __cdecl NiCamera_CreateObject();')
        return edit(text, 'FUN_00a64900("NiCamera", NiCamera_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiCamera", NiCamera_CreateObject);')
    if path == SCREEN:
        # 00A90000 tail-jumps to the base loader. 00A91F00 is the subsequent
        # linking step and calls 00A711D0, not 00A71450, before clearing arrays.
        text = edit(text, 'void __cdecl NiCamera_LoadBinary();\n', '')
        text = edit(text, 'void __cdecl NiScreenSpaceCamera_LoadBinary()\n{\n    NiCamera_LoadBinary();',
                    'void NiScreenSpaceCamera::LoadBinary(NiStream& stream)\n{\n    NiCamera::LoadBinary(stream);')
        return edit(text, 'self->NiCamera::LoadBinary(kStream);', 'self->NiCamera::LinkObject(kStream);')
    if path == 'include/NiScreenSpaceCamera.h':
        return edit(text, '    NiScreenSpaceCamera();',
                    '    NiScreenSpaceCamera();\n    void LoadBinary(NiStream& stream) override;')
    if path != CAMERA:
        return text

    text = edit(text, 'namespace fnv_00a71430 {\n', '')
    text = block(text, 'CameraCloneStorage* NiCamera_CreateObject()', '// 0x00a5ad00 is', '''NiObject* __cdecl NiCamera_CreateObject()
{
    static_assert(sizeof(NiCamera) == 0x114);
    return new NiCamera();
}

''')
    text = block(text, 'inline NiBinaryStream* NiStream::GetBinaryStream()', 'extern MemoryManager g_memoryManager;',
                 '#include "fnv_native_stream_bytes.h"\n\n')
    text = block(text, 'struct NiCameraHack : NiCamera', '// @fnv 0x00a71450', '')
    text = edit(text, 'void NiCameraHack::NiCamera_LoadBinary(', 'void NiCamera::LoadBinary(')
    text = block(text, '    unsigned int uiAVObjectFlags;', '    ReadBinaryValue(kStream, m_kViewFrustum.m_fLeftBound);',
                 '''    // Older versions reuse saved AV flags and consume no extra word.
    if (kStream.m_uiNifFileVersion >= 0x0A000102) {
        unsigned short obsolete;
        FnvStartup::ReadStreamValue(kStream, obsolete);
    }
''')
    text = edit(text, 'ReadBinaryValue(kStream, ', 'FnvStartup::ReadStreamValue(kStream, ', 12)
    text = edit(text, 'if (kStream.GetFileVersion() < 0x0A000105)', 'if (kStream.m_uiNifFileVersion < 0x0A000105)')
    # A645B0 queues a single ID. A64670 queues a count plus its IDs. They
    # must remain available to NiCamera::LinkObject and later stream objects.
    return block(text, '    kStream.ResetStreamState();', '\n}\n\n#include <math.h>', '''    kStream.ReadLinkID();
    kStream.ReadLinkArray();
    const unsigned version = kStream.m_uiNifFileVersion;
    if (version >= 0x04010004)
        kStream.ReadLinkArray();
    if (version >= 0x0A000107 && version < 0x0A00010F)
        kStream.ReadLinkArray();''')
