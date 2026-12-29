"""Native Win32 NiScreenTexture lifecycle and NIF record layout."""
from x86_camera_stream import SDM
from x86_camera_aim import MAIN
from x86_doors import block, edit

TEXTURE = MAIN + 'niscreentexture.cpp'


def screen_texture(text, path):
    if path == SDM:
        text = edit(text, 'void __cdecl NiScreenTexture_CreateObject();',
                    'NiObject* __cdecl NiScreenTexture_CreateObject();')
        return edit(text, 'FUN_00a64900("NiScreenTexture", NiScreenTexture_CreateObject);',
                    'NiStream::RegisterObjectLoader("NiScreenTexture", NiScreenTexture_CreateObject);')
    if path == 'include/NiScreenTexture.h':
        text = edit(text, '    virtual ~NiScreenTexture();', '''    NiScreenTexture();
    ~NiScreenTexture() override;''')
        return block(text, '    bool FUN_00a954f0(', '    NiTexturingProperty* m_spTexProp;', '''    void CopyScreenMembers(NiScreenTexture* dest, CloningProcess& cloning);
    void AddScreenRect(const RendererDataRecord& rect);
    void ReallocateScreenRects(unsigned capacity);

    RendererDataRecord* m_kScreenRects;
    unsigned m_rectCapacity;
    unsigned m_rectCount;
''')
    if path != TEXTURE:
        return text
    text = block(text, '// The shared color header', '// @fnv 0x00a955f0', '''#include "NiRTTI.h"
#include "fnv_native_stream_bytes.h"
#include <new>

static const NiRTTI screenTextureRTTI("NiScreenTexture", &NiObject::ms_RTTI);
void* __cdecl _NiMalloc_00aa1070(unsigned bytes);
void __cdecl _NiFree_00aa10f0(void*);

struct RendererDataRecord
{
    short top, left;
    unsigned short width, height, texTop, texLeft;
    float r, g, b, a;
};
static_assert(sizeof(RendererDataRecord) == 0x1c && offsetof(RendererDataRecord, r) == 12);
static_assert(sizeof(NiScreenTexture) == 0x20);
static_assert(offsetof(NiScreenTexture, m_kScreenRects) == 8);
static_assert(offsetof(NiScreenTexture, m_rectCapacity) == 0x0c);
static_assert(offsetof(NiScreenTexture, m_rectCount) == 0x10);
static_assert(offsetof(NiScreenTexture, m_spTexProp) == 0x14);
static_assert(offsetof(NiScreenTexture, m_usDirtyFlags) == 0x18);
static_assert(offsetof(NiScreenTexture, m_pkBuffData) == 0x1c);

NiScreenTexture::NiScreenTexture()
    : m_kScreenRects(nullptr), m_rectCapacity(0), m_rectCount(0),
      m_spTexProp(nullptr), m_usDirtyFlags(0), m_pkBuffData(nullptr)
{}

''')
    text = edit(text, 'return reinterpret_cast<const NiRTTI*>(&g_011f5ee0);', 'return &screenTextureRTTI;')
    text = block(text, 'extern int DAT_010a048c;', '// @fnv 0x00a95a90', '''// @fnv 0x00a95590
NiScreenTexture::~NiScreenTexture()
{
    if (auto* renderer = NiRenderer::ms_pRenderer)
        renderer->PurgeScreenTexture(this);
    NiRefObject* prop = m_spTexProp;
    if (prop && !FnvWin32InterlockedDecrement(reinterpret_cast<volatile long*>(&prop->m_uiRefCount)))
        prop->DeleteThis();
    _NiFree_00aa10f0(m_kScreenRects);
}

''')
    text = block(text, 'void NiScreenTexture::SaveBinary(', '// @fnv 0x00a95520', '''void NiScreenTexture::SaveBinary(NiStream& kStream)
{
    NiObject::SaveBinary(kStream);
    const unsigned count = m_rectCount;
    FnvStartup::WriteStreamValue(kStream, count);
    for (unsigned i = 0; i < count; ++i) {
        const auto& rect = m_kScreenRects[i];
''' + rect_io('Write') + '''    }
    kStream.SaveLinkID(m_spTexProp);
}

''')
    text = block(text, 'void ScreenRectArray::NiTSet_', '// @fnv 0x00a95760', '''void NiScreenTexture::ReallocateScreenRects(unsigned capacity)
{
    if (capacity == m_rectCapacity)
        return;
    RendererDataRecord* next = nullptr;
    if (capacity) {
        next = static_cast<RendererDataRecord*>(_NiMalloc_00aa1070(capacity * sizeof(RendererDataRecord)));
        for (unsigned i = 0; i < m_rectCount; ++i)
            ::new (next + i) RendererDataRecord(m_kScreenRects[i]);
    }
    _NiFree_00aa10f0(m_kScreenRects);
    m_kScreenRects = next;
    m_rectCapacity = capacity;
}

void NiScreenTexture::AddScreenRect(const RendererDataRecord& rect)
{
    if (m_rectCount == m_rectCapacity)
        ReallocateScreenRects(m_rectCapacity ? m_rectCapacity * 2 : 1);
    ::new (m_kScreenRects + m_rectCount) RendererDataRecord(rect);
    ++m_rectCount;
}

''')
    text = block(text, 'void ScreenCopy::NiScreenTexture_CopyMembers(', '    if (pkDest->m_spTexProp != m_spTexProp)',
                 '''void NiScreenTexture::CopyScreenMembers(NiScreenTexture* pkDest, CloningProcess& cloning)
{
    NiObject::CopyMemberData(pkDest, cloning);
    for (unsigned i = 0; i < m_rectCount; ++i) {
        const auto rect = m_kScreenRects[i];
        pkDest->AddScreenRect(rect);
    }
''')
    text = block(text, 'void* __cdecl Object_DispatchCommandFour(', '// @fnv 0x00a958b0', '')
    text = block(text, 'NiScreenTexture* __cdecl NiScreenTexture_CreateObject()', '// @fnv 0x00a95600',
                 '''NiObject* __cdecl NiScreenTexture_CreateObject()
{
    return new NiScreenTexture();
}

''')
    text = block(text, 'template <class T> inline void NiBinaryStreamLoad(', '// @fnv 0x00a958f0', '')
    text = block(text, 'void NiScreenTexture::LoadBinary(', '// @fnv 0x00a95660', '''void NiScreenTexture::LoadBinary(NiStream& kStream)
{
    NiObject::LoadBinary(kStream);
    unsigned count;
    FnvStartup::ReadStreamValue(kStream, count);
    for (unsigned i = 0; i < count; ++i) {
        RendererDataRecord rect;
''' + rect_io('Read') + '''        AddScreenRect(rect);
    }
    kStream.ReadLinkID();
}

''')
    text = block(text, 'bool NiScreenTexture::IsEqual(', '// @fnv 0x00a95c10', '''bool NiScreenTexture::IsEqual(NiObject* object) const
{
    if (!NiObject::IsEqual(object))
        return false;
    auto* other = static_cast<NiScreenTexture*>(object);
    if (m_rectCount != other->m_rectCount)
        return false;
    for (unsigned i = 0; i < m_rectCount; ++i) {
        const auto& x = m_kScreenRects[i];
        const auto& y = other->m_kScreenRects[i];
        // PC 00A956B0 skips color comparison on *any* equal coordinate.
        if (x.top != y.top && x.left != y.left && x.width != y.width &&
            x.height != y.height && x.texTop != y.texTop && x.texLeft != y.texLeft &&
            (x.r != y.r || x.g != y.g || x.b != y.b || x.a != y.a))
            return false;
    }
    return m_spTexProp->IsEqual(other->m_spTexProp);
}

''')
    return block(text, '    NiScreenTexture* object = static_cast<NiScreenTexture*>(Object_DispatchCommandFour(',
                 '    return object;', '''    auto* object = new NiScreenTexture();
    CopyScreenMembers(object, cloning);
''')


def rect_io(op):
    fields = 'top left width height texTop texLeft r g b a'.split()
    return ''.join(f'        FnvStartup::{op}StreamValue(kStream, rect.{field});\n' for field in fields)
