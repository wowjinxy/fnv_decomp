// The three PC constructors start with SkyObject (0063F830).
static_assert(offsetof(Atmosphere, spAtmosphere) == 8 && offsetof(Atmosphere, spFog) == 0xc);
static_assert(offsetof(Atmosphere, spSkyQuadNode) == 0x10 && offsetof(Atmosphere, spSkyQuad) == 0x14);
static_assert(offsetof(Atmosphere, bUpdateFogDistance) == 0x18);
static_assert(offsetof(Stars, spStars) == 8 && offsetof(Stars, fAlpha) == 0xc);
static_assert(offsetof(Clouds, spClouds) == 8 && offsetof(Clouds, spTransTexture) == 0x18);
static_assert(offsetof(Clouds, pColors) == 0x28 && offsetof(Clouds, usNumLayers) == 0x58);
static_assert(offsetof(Clouds, bForceUpdate) == 0x5a);

// @fnv 0x00633080
Atmosphere::Atmosphere()
{
    spAtmosphere = nullptr;
    spSkyQuad = nullptr;
    spSkyQuadNode = nullptr;
    spFog = nullptr;
    bUpdateFogDistance = 1;
}

// @fnv 0x0063fc70
Stars::Stars()
{
    spStars = nullptr;
    fAlpha = 0.0f;
}

// @fnv 0x00633cc0
Clouds::Clouds() : pColors{NiColor(0, 0, 0), NiColor(0, 0, 0), NiColor(0, 0, 0), NiColor(0, 0, 0)}, usNumLayers(0)
{
    for (auto& geometry : spClouds)
        geometry = nullptr;
    // 00634930 visits only active layers. At construction there are none.
    bForceUpdate = false;
}
