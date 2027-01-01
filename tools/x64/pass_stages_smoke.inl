int main()
{
    assert(FnvMemory::Initialize());
    NiD3DTextureStageGroup_InitializePools();
    CreateStagePool();
    NiD3DPass_SetMaxTextureBlendStages(2);
    NiD3DPass_SetMaxSamplers(8);
    auto& pool = *DAT_0126f6cc;
    for (unsigned round = 0; round < 3; ++round)
    {
        {
            NiD3DPass pass;
            auto& slots = pass.m_kStages;
            assert(slots.m_usMaxSize == 2 && slots.m_usGrowBy == 4 && !slots.m_usSize);
            StageReturn *a = nullptr, *b = nullptr;
            AssignStageFromPool(a);
            AssignStageFromPool(b);
            assert(pool.available == 6);
            a->m_pkTexture = &pass; // borrowed
            auto* data = slots.m_pBase;
            assert(pass.SetStage(8, a) == 1 && data == slots.m_pBase && a->m_uiRefCount == 1);
            assert(!slots.m_usSize && !pass.m_uiStageCount);
            pass.NiD3DPass_SetStage(0, a);
            assert(slots.m_pBase[0].m_pObject == a && a->m_uiRefCount == 2);
            assert(pass.m_uiCurrentStage == 1 && pass.m_uiTexturesPerPass == 1);
            a->DecRefCount(); // only the first slot retains it
            assert(!pass.SetStage(0, a) && a->m_uiRefCount == 1 && pool.available == 6);
            assert(!pass.SetStage(5, a) && a->m_uiRefCount == 2);
            assert(slots.m_usMaxSize == 9 && slots.m_usSize == 6 && slots.m_usESize == 2);
            assert(slots.m_pBase[0].m_pObject == a && slots.m_pBase[5].m_pObject == a);
            for (unsigned i = 1; i < 9; ++i)
                assert(i == 5 || !slots.m_pBase[i].m_pObject);
            assert(a->m_uiStage == 5 && a->m_pkTexture == &pass);
            assert(pass.m_uiStageCount == 3 && pass.m_uiTexturesPerPass == 3);
            assert(!pass.SetStage(1, b) && pass.m_uiCurrentStage == 2);
            assert(!pass.SetStage(1, nullptr) && pass.m_uiCurrentStage == 1);
            assert(!pass.SetStage(7, nullptr) && slots.m_usSize == 8 && slots.m_usESize == 2);
            assert(!pass.SetStage(5, b) && slots.m_usESize == 2 && a->m_uiRefCount == 1);
            b->DecRefCount();
            auto& array = reinterpret_cast<StageSet&>(pass).m_kStages;
            data = slots.m_pBase;
            array.NiD3DPass_SetAtGrow(9);
            assert(slots.m_pBase == data && b->m_uiRefCount == 1);
            array.NiD3DPass_SetAtGrow(3);
            assert(pool.available == 7 && slots.m_usMaxSize == 3);
            assert(slots.m_usSize == 3 && slots.m_usESize == 1 && a->m_uiRefCount == 1);
            if (round == 0)
                array.NiD3DPass_SetAtGrow(0);
            else if (round == 1)
                slots.RemoveAll();
            else
                continue; // pass destruction must release the last live stage
            assert(!slots.m_usSize && !slots.m_usESize && pool.available == 8);
            assert((slots.m_pBase == nullptr) == (round == 0));
        }
        assert(pool.available == 8);
    }
    assert(pool.available == 8);
    DestroyStagePool();
    NiD3DTextureStageGroup_ShutdownPools();
}
