static_assert(sizeof(NiTexturingProperty) == 0x30);
static_assert(offsetof(NiTexturingProperty, m_uFlags) == 0x18);
static_assert(offsetof(NiTexturingProperty, m_kMaps) == 0x1c);
static_assert(offsetof(NiTexturingProperty, m_pkShaderMaps) == 0x2c);
static_assert(sizeof(NiTexturingProperty::Map) == 0x10);
static_assert(offsetof(NiTexturingProperty::Map, m_uFlags) == 4);
static_assert(offsetof(NiTexturingProperty::Map, m_spTexture) == 8);
static_assert(offsetof(NiTexturingProperty::Map, m_pkTextureTransform) == 0xc);
static_assert(offsetof(NiTexturingProperty::ShaderMap, m_uiID) == 0x10);

const NiRTTI* NiTexturingProperty::GetRTTI() const { return &NiTexturingProperty_ms_RTTI; }
enum NiProperty::Type NiTexturingProperty::GetType() const { return TEXTURING; }

// 005B8FC0 -> 004DC540 -> 0066B0D0. A null texture still needs a base map.
void NiTexturingProperty::SetBaseTexture(NiTexture* texture)
{
    Map* base = m_kMaps.GetAt(0);
    if (!base)
    {
        base = new Map;
        m_kMaps.SetAt(0, base);
    }
    base->SetTexture(texture);
}

void NiTexturingProperty::Map::SetTexture(NiTexture* texture)
{
    auto& current = m_spTexture.m_pObject;
    if (current == texture)
        return;
    if (current)
        current->DecRefCount();
    current = texture;
    if (current)
        current->IncRefCount();
}

// 00A6A050/80: the pointer storage is NiMalloc'd, not an array of owners.
void __cdecl _NiFree(void*);
template <> NiTArray<NiTexturingProperty::Map*, NiTMallocInterface<NiTexturingProperty::Map*>>::~NiTArray()
{
    _NiFree(m_pBase);
}
template <> NiTArray<NiTexturingProperty::ShaderMap*, NiTMallocInterface<NiTexturingProperty::ShaderMap*>>::~NiTArray()
{
    _NiFree(m_pBase);
}

// 00A6A0B0: walk the logical extent, including holes, before freeing storage.
NiTexturingProperty::~NiTexturingProperty()
{
    for (unsigned i = 0; i < m_kMaps.m_usSize; ++i)
        delete m_kMaps.m_pBase[i];
    if (m_pkShaderMaps)
    {
        for (unsigned i = 0; i < m_pkShaderMaps->m_usSize; ++i)
            delete m_pkShaderMaps->m_pBase[i];
        m_pkShaderMaps->~NiTPrimitiveArray();
        g_memoryManager.Deallocate(m_pkShaderMaps);
    }
}

// 00A6A9F0. TexturePtr is a single raw slot; its containing map releases it.
NiTexturingProperty::Map::~Map()
{
    g_memoryManager.Deallocate(m_pkTextureTransform);
    if (m_spTexture.m_pObject)
        m_spTexture.m_pObject->DecRefCount();
}

void NiTexturingProperty::Map::operator delete(void* object) noexcept
{
    g_memoryManager.Deallocate(object);
}

NiTexturingProperty::ShaderMap::~ShaderMap() = default;
unsigned NiTexturingProperty::Map::GetClassID() { return 0; }       // E7CD40
unsigned NiTexturingProperty::BumpMap::GetClassID() { return 1; }   // B6F470
unsigned NiTexturingProperty::ParallaxMap::GetClassID() { return 2; } // C1BA40
unsigned NiTexturingProperty::ShaderMap::GetClassID() { return 3; } // A6A000

// A6B830, A6BA80, A6BAC0. The transform is optional, not a second link ID.
void NiTexturingProperty::Map::SaveBinary(NiStream& stream)
{
    stream.SaveLinkID(m_spTexture.m_pObject);
    SerializeValue(stream, m_uFlags);
    SerializeValue(stream, m_pkTextureTransform != nullptr);
    if (m_pkTextureTransform)
        m_pkTextureTransform->SaveBinary(stream);
}

void NiTexturingProperty::ShaderMap::LoadBinary(NiStream& stream)
{
    Map::LoadBinary(stream);
    ReadBinaryValue(stream, m_uiID);
}

void NiTexturingProperty::ShaderMap::SaveBinary(NiStream& stream)
{
    Map::SaveBinary(stream);
    SerializeValue(stream, m_uiID);
}

// A6BA80/A6BAC0 are shared with ShaderMap, but this word is a float.
void NiTexturingProperty::ParallaxMap::LoadBinary(NiStream& stream)
{
    Map::LoadBinary(stream);
    ReadBinaryValue(stream, m_fOffset);
}

void NiTexturingProperty::ParallaxMap::SaveBinary(NiStream& stream)
{
    Map::SaveBinary(stream);
    SerializeValue(stream, m_fOffset);
}

// A6B9A0: six independent four-byte transfers, in A6B8C0 read order.
void NiTexturingProperty::BumpMap::SaveBinary(NiStream& stream)
{
    Map::SaveBinary(stream);
    SerializeValue(stream, m_fLumaScale);
    SerializeValue(stream, m_fLumaOffset);
    SerializeValue(stream, m_fBumpMat00);
    SerializeValue(stream, m_fBumpMat01);
    SerializeValue(stream, m_fBumpMat10);
    SerializeValue(stream, m_fBumpMat11);
}
