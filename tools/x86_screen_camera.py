"""Win32 screen-space camera: actual NiTObjectArray types from the PC RTTI."""
from x86_camera_stream import CAMERA, SCREEN, SDM
from x86_doors import block, edit


def pointer_arrays(instances, *, external_resize=()):
    # Specialize only the verified slot types; primitive arrays have different ownership.
    code = '#include "fnv_win32_screen_arrays.h"\n'
    for name, target, address in instances:
        slot = f'{name}Ptr'
        array = f'{name}Array'
        code += f'''using {slot} = NiPointer<{target}>;
using {array} = NiTArray<{slot}, NiTNewInterface<{slot}>>;
template<> {array}::NiTArray(unsigned capacity, unsigned grow)
{{
    m_usMaxSize = static_cast<unsigned short>(capacity);
    m_usGrowBy = static_cast<unsigned short>(grow);
    m_usSize = m_usESize = 0;
    m_pBase = FnvScreenCamera::Allocate<{slot}>(m_usMaxSize);
}}
template<> {array}::~NiTArray() {{ FnvScreenCamera::Release(m_pBase); }}
template<> NiTObjectArray<{slot}>::NiTObjectArray(unsigned capacity, unsigned grow)
    : {array}(capacity, grow) {{}}
'''
        if name not in external_resize:
            code += f'template<> void {array}::SetSize(unsigned capacity) {{ FnvScreenCamera::Resize(*this, capacity); }}\n'
        code += f'''// @fnv 0x{address}
template<> void {array}::SetAt(unsigned index, const {slot}& element) throw()
{{
    FnvScreenCamera::Assign(*this, index, element);
}}
'''
    return code + '\n'


def screen_arrays():
    return pointer_arrays([('ScreenPolygon', 'NiScreenPolygon', '00a908b0'),
                           ('ScreenTexture', 'NiScreenTexture', '00a90980')])


def screen_camera(text, path):
    if path == SDM:
        text = edit(text, 'void __cdecl NiScreenSpaceCamera_CreateObject();',
                    'NiObject* __cdecl NiScreenSpaceCamera_CreateObject();')
        return edit(text, 'FUN_00a64900("NiScreenSpaceCamera", NiScreenSpaceCamera_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiScreenSpaceCamera", NiScreenSpaceCamera_CreateObject);')
    if path == 'include/NiScreenSpaceCamera.h':
        text = edit(text, '#include "NiCamera.h"', '''#include "NiCamera.h"
#include "NiPointer.h"
#include "NiTObjectArray.h"
class NiScreenPolygon;
class NiScreenTexture;''')
        text = block(text, '    template <class T> class Array', '    NiScreenSpaceCamera();', '')
        return block(text, '    void __thiscall FUN_00a915d0();', '\n};', '''    const NiRTTI* GetRTTI() const override;
    void LinkObject(NiStream& stream) override;
    void ProcessClone(CloningProcess& process) override;
    void GetViewerStrings(NiViewerStringsArray* strings) override;

    NiTObjectArray<NiPointer<NiScreenPolygon>> m_polygons;
    NiTObjectArray<NiPointer<NiScreenTexture>> m_textures;''')
    if path == 'include/NiCamera.h':
        return edit(text, '    NiCamera();', '''    NiCamera();
    void GetViewerStrings(NiViewerStringsArray* strings) override;''')
    if path == CAMERA:
        text = block(text, 'struct FUN_00a71920_shell', '// @fnv 0x00a71920',
                     '#include "NiRTTI.h"\nchar* __cdecl NiViewerStrings_NiGetViewerString_Title(const char*);\n\n')
        text = edit(text, 'void FUN_00a71920_shell::NiCamera_GetViewerStrings(StrArr* pkStrings)\n{',
                    '''void NiCamera::GetViewerStrings(NiViewerStringsArray* strings)
{
    auto* pkStrings = reinterpret_cast<StrArr*>(strings);''')
        return edit(text, 'value = _FUN_00a7d330(g_011f5e6c_arg1);',
                    'value = NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName);')
    if path != SCREEN:
        return text

    text = block(text, 'typedef NiPointer<NiScreenPolygon> ScreenPolygonPtr;',
                 '// The seven-property state', '#include "NiScreenTexture.h"\n' + screen_arrays())
    text = block(text, 'extern "C" void* g_011f5e74;', 'inline unsigned int StrArr::AddInline', '')
    text = block(text, 'extern unsigned int g_screenNullInitialized;', 'template <class T> inline NiPointer<T>::NiPointer()', '')
    text = block(text, 'extern NiRTTI NiScreenSpaceCamera_ms_RTTI;', 'NiRTTI* NiScreenSpaceCamera_GetRTTI()',
                 'static const NiRTTI NiScreenSpaceCamera_ms_RTTI("NiScreenSpaceCamera", &NiCamera::ms_kRTTI);\n// @fnv 0x00a91690\n')
    text = edit(text, 'NiRTTI* NiScreenSpaceCamera_GetRTTI()', 'const NiRTTI* NiScreenSpaceCamera::GetRTTI() const')
    text = block(text, 'namespace fnv_00a91890 {', 'void __cdecl _delete(void*, unsigned int);', '''char* __cdecl NiViewerStrings_NiGetViewerString_Title(const char*);

// @fnv 0x00a91890
void NiScreenSpaceCamera::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiCamera::GetViewerStrings(strings);
    auto* array = reinterpret_cast<StrArr*>(strings);
    char* title = NiViewerStrings_NiGetViewerString_Title(NiScreenSpaceCamera_ms_RTTI.m_pcName);
    unsigned index = array->m_usSize;
    if (index >= array->m_usMaxSize)
        array->SetSize(array->m_usGrowBy + index);
    array->SetAt(index, title);
}

''')
    text = block(text, '// @fnv 0x00a91e60', '// @fnv 0x00a91ee0', '')
    text = block(text, 'BSFadeNode* NiScreenSpaceCamera_CreateObject()', 'namespace fnv_00a90560 {',
                 '''NiObject* __cdecl NiScreenSpaceCamera_CreateObject()
{
    return new NiScreenSpaceCamera();
}

''')
    text = block(text, '// @fnv 0x00a90100', 'extern int DAT_0109f814;', '''// @fnv 0x00a90100
void NiScreenSpaceCamera::ProcessClone(CloningProcess& cloning)
{
    NiAVObject::ProcessClone(cloning);
    for (unsigned i = 0; i < m_polygons.m_usSize; ++i)
        if (auto* p = m_polygons.m_pBase[i].m_pObject)
            p->ProcessClone(cloning);
    for (unsigned i = 0; i < m_textures.m_usSize; ++i)
        if (auto* p = m_textures.m_pBase[i].m_pObject)
            p->ProcessClone(cloning);
}

''')
    text = block(text, 'void* NiTObjectArray_NiPointer_NiScreenTexture_', 'namespace fnv_00a916a0 {',
                 '''#include "NiUpdateData.h"
inline NiUpdateData::NiUpdateData()
    : fTime(0.0f), pad1(false), pad2(false), pad3(false), pad4(false), pad5(false)
{}

// @fnv 0x00a91d80
NiScreenSpaceCamera::NiScreenSpaceCamera() : m_polygons(5, 5), m_textures(5, 5)
{
    static_assert(sizeof(NiScreenSpaceCamera) == 0x134);
    static_assert(offsetof(NiScreenSpaceCamera, m_polygons) == 0x114);
    static_assert(offsetof(NiScreenSpaceCamera, m_textures) == 0x124);
    m_kViewFrustum.m_bOrthographic = true;
    NiUpdateData update;
    NiCamera::UpdateWorldData(update);
    NiCamera::UpdateWorldBound();
}

''')
    text = block(text, '    auto* p = static_cast<NiScreenSpaceCamera*>', '    fnv_00a916a0::CopyScreenSpaceCameraMembers(',
                 '    auto* dest = new NiScreenSpaceCamera();\n')
    text = block(text, 'inline NiTPrimitiveArray<ScreenPolygonPtr>& ScreenCameraArrayA(',
                 'extern "C" void* __cdecl FUN_00ec44d0(', '''// @fnv 0x00a91f00
void NiScreenSpaceCamera::LinkObject(NiStream& stream)
{
    NiCamera::LinkObject(stream);
    const unsigned polygons = m_polygons.m_usSize;
    for (unsigned i = 0; i < polygons; ++i)
        m_polygons.Add(m_polygons.GetAt(i));
    m_polygons.RemoveAll();
    const unsigned textures = m_textures.m_usSize;
    for (unsigned i = 0; i < textures; ++i)
        m_textures.Add(m_textures.GetAt(i));
    m_textures.RemoveAll();
}

''')
    text = block(text, 'void ReleaseObjectArray(void*) throw();', 'inline unsigned int Version91950(',
                 '''// @fnv 0x00a915d0
NiScreenSpaceCamera::~NiScreenSpaceCamera()
{
    for (unsigned i = 0; i < m_polygons.m_usSize; ++i)
        m_polygons.SetAt(i, ScreenPolygonPtr());
    m_polygons.RemoveAll();
    for (unsigned i = 0; i < m_textures.m_usSize; ++i)
        m_textures.SetAt(i, ScreenTexturePtr());
    m_textures.RemoveAll();
}

''')
    text = block(text, 'typedef ScreenPolygonPtr NiScreenPolygonPtr;', '// @fnv 0x00a916a0', '')
    text = edit(text, 'NiScreenPolygonPtr pListSequence', 'ScreenPolygonPtr pListSequence')
    text = edit(text, 'NiScreenGeometryPtr pListSequence', 'ScreenTexturePtr pListSequence')
    text = edit(text, '(NiScreenGeometry*)pListSequence->MakeClone', '(NiScreenTexture*)pListSequence->MakeClone')
    for kind, member in [('A', 'm_polygons'), ('B', 'm_textures')]:
        for obj, count in [('self', 4), ('pkDest', 4)]:
            text = edit(text, f'ScreenCameraSequences{kind}({obj})', f'{obj}->{member}', count)
    return text
