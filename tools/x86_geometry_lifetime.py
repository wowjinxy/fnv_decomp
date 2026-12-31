"""Win32 geometry ownership shared by screens, meshes, particles and lines."""
from x86_doors import block, edit
from x86_scene_state import GEOMETRY, TEARDOWN, NI


def geometry_lifetime(text, path):
    if path == 'include/NiGeometry.h':
        text = edit(text, '    NiGeometry();', '''    static const NiRTTI ms_kRTTI;
    NiGeometry();
    ~NiGeometry() override;
    NiGeometry* IsGeometry() const override { return const_cast<NiGeometry*>(this); }''')
        # The other state users still explicitly drop their references.
        return edit(text, '    NiPropertyState m_PropertyState;', '''    struct PropertySlots : NiPropertyState {
        using NiPropertyState::operator=;
        ~PropertySlots();
    };
    PropertySlots m_PropertyState;''')
    if path == 'src/generated/global_object_initializers_o2.cpp':
        return '#include "NiGeometry.h"\n' + text + '''
namespace FnvStartup { extern const NiRTTI NiAVObjectRTTI; }
// 00FB5D50
const NiRTTI NiGeometry::ms_kRTTI("NiGeometry", &FnvStartup::NiAVObjectRTTI);
'''
    if path == TEARDOWN:
        return block(text, 'extern int DAT_0109e04c;', 'extern const void* DAT_0109e174;', '')
    if path != GEOMETRY:
        return text
    text = '#define FNV_X86_POINTER_DTOR\n' + text
    text = edit(text, 'extern const char* const g_011f4a48_arg1;', '')
    text = edit(text, 'return (const NiRTTI*)&g_011f4a48_arg1;', 'return &ms_kRTTI;')
    text = block(text, 'extern const char* DAT_011f4acc;', 'extern char* g_pcEmptyFixedString;', VIEWER)
    return text + LIFETIME


LIFETIME = r'''
static_assert(sizeof(NiGeometry::PropertySlots) == 0x1c);
static_assert(offsetof(NiGeometry, m_PropertyState) == 0x9c);
static_assert(offsetof(NiGeometry, m_spModelData) == 0xb8);
static_assert(offsetof(NiGeometry, m_spSkinInstance) == 0xbc);
static_assert(offsetof(NiGeometry, m_spShader) == 0xc0);
static_assert(sizeof(NiGeometry) == 0xc4);

// 00A80580 first releases the model and clears it. Automatic member
// destruction then drops the skin, rechecks the model, and finally drops
// all seven property slots before the NiAVObject destructor.
NiGeometry::~NiGeometry()
{
    m_spModelData = static_cast<NiGeometryData*>(nullptr);
}

NiGeometry::PropertySlots::~PropertySlots()
{
    NiPropertyState_dtor();
}

// 00A80400: the destination replaces its model through slot 57 first.
void NiGeometry::CopyMemberData(NiGeometry* dest, CloningProcess* process)
{
    dest->ReplaceModelData(m_spModelData.m_pObject);
    NiAVObject::CopyMembers_00a5ac90(dest, *process);
}
'''


VIEWER = r'''
#include "NiViewerStrings.h"
#include <cstring>
static_assert(offsetof(NiSkinInstance, m_pkSkinMeshPartition) == 0xc);

// 00A80E70. The shared partition header has no count field yet.
void NiGeometry::GetViewerStrings(NiViewerStringsArray* strings)
{
    NiAVObject::GetViewerStrings(strings);
    AppendViewerString(*strings, NiViewerStrings_NiGetViewerString_Title(ms_kRTTI.m_pcName));
    AppendViewerString(*strings, NiGetViewerString_00a7d5a0("GeomData", m_spModelData.m_pObject));
    if (m_spShader)
        AppendViewerString(*strings, NiGetViewerString_00a7d5e0("shader", m_spShader->GetRTTI()->GetName()));
    auto* skin = m_spSkinInstance.m_pObject;
    if (skin && skin->m_pkSkinMeshPartition.m_pObject) {
        unsigned count;
        std::memcpy(&count, reinterpret_cast<const char*>(skin->m_pkSkinMeshPartition.m_pObject) + 8, sizeof(count));
        AppendViewerString(*strings, NiGetViewerString_00a7d510("skin partitions", count));
    }
}

'''
