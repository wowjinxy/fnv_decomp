// PC 00636A40. Own the two model roots, borrow the parent and queued model.
static_assert(sizeof(Precipitation) == 0x18);
static_assert(offsetof(Precipitation, spCurrentPrecipRoot) == 4);
static_assert(offsetof(Precipitation, spLastPrecipRoot) == 8);
static_assert(offsetof(Precipitation, pParent) == 0xc);
static_assert(offsetof(Precipitation, fBirthRate) == 0x10);
static_assert(offsetof(Precipitation, pQueuedModel) == 0x14);

Precipitation::Precipitation() : spCurrentPrecipRoot(nullptr), spLastPrecipRoot(nullptr)
{
    spCurrentPrecipRoot = nullptr;
    spLastPrecipRoot = nullptr;
    fBirthRate = 0.0f;
    pQueuedModel = nullptr;
    pParent = nullptr;
}
