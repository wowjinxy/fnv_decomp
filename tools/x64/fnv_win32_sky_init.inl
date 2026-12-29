// @fnv 0x0063a630
// Sky::Initialize. The input node belongs to Main's scene graph. The
// no-root case makes a new multibound node instead of using Weather.
static_assert(offsetof(Sky, spRoot) == 4 && offsetof(Sky, spMoonsRoot) == 8);
static_assert(offsetof(Sky, pAtmosphere) == 0x20 && offsetof(Sky, pStars) == 0x24);
static_assert(offsetof(Sky, pSun) == 0x28 && offsetof(Sky, pClouds) == 0x2c);
static_assert(offsetof(Sky, pPrecip) == 0x38);
static_assert(sizeof(Atmosphere) == 0x1c && sizeof(Stars) == 0x10 && sizeof(Sun) == 0x2c);
static_assert(sizeof(Clouds) == 0x5c && sizeof(Precipitation) == 0x18);
static_assert(sizeof(BSMultiBoundNode) == 0xb4 && offsetof(BSMultiBoundNode, unkB0) == 0xb0);

void Sky::Initialize(NiNode* apRoot, NiFogProperty* apFog)
{
    AutoMemContext context(MEM_CONTEXT_MEM_CONTEXT_SKY, true,
                           "D:\\_Fallout3\\Platforms\\Common\\Code\\Fallout Shared\\Sky\\Sky.cpp", 0x152);
    if (spRoot.m_pObject)
    {
        if (spRoot.m_pObject->GetParent())
            spRoot.m_pObject->GetParent()->RemoveObject(spRoot.m_pObject);
        spRoot = nullptr;
    }
    if (apRoot)
        spRoot = apRoot;
    else
    {
        spRoot = new BSMultiBoundNode;
        static_cast<BSMultiBoundNode*>(spRoot.m_pObject)->unkB0 = 1;
        spRoot.m_pObject->SetBit(true, 2);
    }
    spRoot.m_pObject->NiAVObject_SetTranslate(NiPoint3::ZERO);
    delete pAtmosphere;
    pAtmosphere = new Atmosphere;
    // The Win32 virtual declaration still takes a 32-bit word for the fog pointer.
    static_assert(sizeof(apFog) == sizeof(int));
    static_cast<Atmosphere*>(pAtmosphere)->Init2(static_cast<NiNode*>(spRoot.m_pObject), reinterpret_cast<int>(apFog));
    delete pStars;
    pStars = new Stars;
    pStars->Initialize(static_cast<NiNode*>(spRoot.m_pObject));
    delete pSun;
    pSun = new Sun;
    pSun->Initialize(static_cast<NiNode*>(spRoot.m_pObject));
    spMoonsRoot = new NiNode(0);
    static_cast<NiNode*>(spRoot.m_pObject)->AttachChildInAvailableSlot(spMoonsRoot.m_pObject, true);
    delete pPrecip;
    if (*g_011ccb8c.Bool())
    {
        pPrecip = new Precipitation;
        pPrecip->InitParent();
    }
    else
        pPrecip = nullptr;
    delete pClouds;
    pClouds = new Clouds;
    pClouds->Initialize(static_cast<NiNode*>(spRoot.m_pObject));
    {
        NiPointer<NiAlphaProperty> alpha = new NiAlphaProperty;
        alpha->NiAlphaProperty_SetSrcBlendMode(6);
        alpha->NiAlphaProperty_SetDestBlendMode(7);
        alpha->NiAlphaProperty_SetAlphaBlending(true);
        alpha->NiAlphaProperty_SetNoSorter(true);
        spRoot.m_pObject->AttachProperty(static_cast<NiObject*>(alpha.m_pObject));
        alpha = nullptr;
    }
    if (DAT_011f941e)
    {
        DAT_011ad87c = 1.0f;
        DAT_011ad880 = 1.0f;
    }
    spRoot.m_pObject->UpdateProperties();
}
