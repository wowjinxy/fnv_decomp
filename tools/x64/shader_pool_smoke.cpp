#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "fnv_x64.h"
#include <windows.h>
#include "BSShaderStagePool.h"
#include "fnv_native_allocator.h"
#include <stdio.h>

char *DAT_0109b220 = nullptr;
unsigned constants = 0;
void FnvReleaseShaderConstantHandle(const char*)
{
    ++constants;
}
StagePool *DAT_0126f6cc = nullptr;
StageStatePool *DAT_0126f9a0 = nullptr;
#include "stage_bodies.inl"

#define CHECK(x)                                                                                             \
    do                                                                                                       \
    {                                                                                                        \
        if (!(x))                                                                                            \
        {                                                                                                    \
            printf("FAIL %d %s\n", __LINE__, #x);                                                            \
            return 1;                                                                                        \
        }                                                                                                    \
    } while (0)
int main()
{
    CHECK(FnvMemory::Initialize());
    CHECK(sizeof(StageReturn) == 104 && sizeof(StagePool) == 24 && sizeof(BeamTextureState) == 184);
    for (unsigned round = 0; round < 3; ++round)
    {
        NiD3DTextureStageGroup_InitializePools();
        CreateStagePool();
        StagePool &pool = *DAT_0126f6cc;
        StageStatePool &states = *DAT_0126f9a0;
        CHECK(!pool.available && !states.available);
        StageReturn *a[56] = {};
        for (unsigned i = 0; i < 56; ++i)
        {
            AssignStageFromPool(a[i]);
            auto t = a[i];
            CHECK(t && t->m_bPooled && t->m_bEnableState && t->m_uiRefCount == 1);
            CHECK(t->m_pTextureState && t->m_pTextureState->pooled);
            CHECK(i < 8    ? pool.available == 7 - i
                  : i < 24 ? pool.available == 23 - i
                           : pool.available == 55 - i);
            for (unsigned j = 0; j < i; ++j)
                CHECK(t != a[j] && t->m_pTextureState != a[j]->m_pTextureState);
            t->m_uiStage = i;
        }
        CHECK(pool.blocks->count == 32 && pool.blocks->next->count == 16 &&
              pool.blocks->next->next->count == 8);
        CHECK(!pool.available && !states.available && pool.growth == 64 && states.growth == 64);
        auto stage = a[9];
        auto settings = stage->m_pTextureState;
        BeamStageConstantRef ref{};
        stage->m_pConstant = &ref;
        stage->m_pkTexture = a[2];
        settings->current.enabled[5] = true;
        settings->savedSamplers.enabled[4] = true;
        settings->flagged[4] = true;
        settings->flaggedCount = 1;
        if (round == 1)
        {
            BeamStage *passSlot = stage;
            CHECK(--passSlot->m_uiRefCount == 0);
            passSlot->ReturnToPool();
        }
        else
            stage->DecRefCount();
        CHECK(pool.available == 1 && states.available == 0 && constants == round + 1);
        pool.Put(stage);
        CHECK(pool.available == 1);
        a[9] = nullptr;
        AssignStageFromPool(a[9]);
        CHECK(a[9] == stage && stage->m_pTextureState == settings && !stage->m_pConstant &&
              !stage->m_pkTexture);
        CHECK(!settings->current.enabled[5] && !settings->savedSamplers.enabled[4] && !settings->flagged[4] &&
              !settings->flaggedCount);
        for (unsigned i = 0; i < 56; ++i)
        {
            CHECK(a[i]->m_uiStage == (i == 9 ? 0 : i));
            a[i]->DecRefCount();
        }
        CHECK(pool.available == 56 && states.available == 0);
        a[0] = nullptr;
        AssignStageFromPool(a[0]);
        AssignStageFromPool(a[0]);
        CHECK(pool.available == 55 && a[0]->m_uiRefCount == 1);
        a[0]->DecRefCount();
        DestroyStagePool();
        CHECK(!DAT_0126f6cc && states.available == 56);
        StageReturn *standalone = new StageReturn;
        CHECK(!standalone->m_bPooled && states.available == 55);
        standalone->IncRefCount();
        standalone->DecRefCount();
        CHECK(states.available == 56);
        NiD3DTextureStageGroup_ShutdownPools();
        CHECK(!DAT_0126f9a0);
    }
    printf("PASS native x86 stage pool: 3 cycles; 8+16+32 stages and settings each, duplicate return, "
           "recycle, replace, shutdown.\n");
}
