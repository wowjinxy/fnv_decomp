// ImageSpaceTexture is a tagged NiPointer<NiObject>, not a raw texture.
static_assert(sizeof(ImageSpaceTexture) == 0x10);
static_assert(offsetof(ImageSpaceTexture, bIsRenderedTexture) == 1);
static_assert(offsetof(ImageSpaceTexture, bIsTextureBorrowed) == 2);
static_assert(offsetof(ImageSpaceTexture, pTexture) == 4);
static_assert(offsetof(ImageSpaceTexture, iFilterMode) == 8);
static_assert(offsetof(ImageSpaceTexture, iClampMode) == 12);

// @fnv 0x00ba3770
BSRenderedTexture* ImageSpaceTexture::GetRenderedTexture() const
{
    return bIsRenderedTexture ? static_cast<BSRenderedTexture*>(pTexture.m_pObject) : nullptr;
}

BSRenderedTexture* ImageSpaceTexture::ImageSpaceTexture_GetRenderedTexture()
{
    return GetRenderedTexture();
}

// @fnv 0x00ba3780
NiTexture* ImageSpaceTexture::GetTexture() const
{
    if (!bIsRenderedTexture)
        return static_cast<NiTexture*>(pTexture.m_pObject);
    // 004BC320 returns a null pointer for an empty wrapper, even in
    // the rendered case. Check the receiver before calling the method.
    auto* target = GetRenderedTexture();
    return target ? target->GetTexture(0) : nullptr;
}

NiTexture* ImageSpaceTexture::GetTexture()
{
    return static_cast<const ImageSpaceTexture*>(this)->GetTexture();
}

// @fnv 0x00ba38b0
void ImageSpaceTexture::ImageSpaceTexture_ClearTexture()
{
    if (auto* object = pTexture.m_pObject) {
        // The PC keeps the old pointer visible through DeleteThis.
        object->DecRefCount();
        pTexture.m_pObject = nullptr;
    }
    bIsRenderedTexture = false;
    iFilterMode = NiTexturingProperty::FILTER_NEAREST;
    iClampMode = NiTexturingProperty::CLAMP_S_CLAMP_T;
}

// @fnv 0x00ba39a0
void ImageSpaceTexture::ImageSpaceTexture_ReturnRenderedTexture()
{
    if (!bIsTextureBorrowed)
        return;
    bIsTextureBorrowed = false;
    DAT_011f91a8->AddRenderedTexture(GetRenderedTexture());
    ImageSpaceTexture_ClearTexture();
}

void ImageSpaceTexture::AddRenderedTexture()
{
    ImageSpaceTexture_ReturnRenderedTexture();
}
