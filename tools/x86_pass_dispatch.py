"""Win32 00B64020: route shader submissions through the renderer's own pass and group types."""
from x86_doors import block, edit

BATCH = 'src/bsshader/bsbatchrenderer.cpp'
PRIVATE = 'src/bsshader/bsbatchrenderer_private.h'
STAGES = 'src/staging/blk_00b80000_o2.cpp'
SUBMIT = 'src/staging/blk_00b60000_o2.cpp'
ACCUM = 'src/bsshader/bsshaderaccumulator.cpp'


# Both PC helpers belong to the batch renderer, not separate local shader classes.
STAGE_METHODS = '''
// @fnv 0x00b9b3b0
void BSBatchRenderer::DispatchToSlot(BSBatchPass::RenderPass* pass, unsigned slot, bool front)
{
    pGeometryGroupsA[slot]->DispatchPass(pass, front);
}

// @fnv 0x00b9b3d0
void BSBatchRenderer::SetupStage(BSBatchPass::RenderPass* pass, unsigned side)
{
    auto* group = iGroupingAlphas > 0 ? pCurrentAlphaGroup[side] : pAlphaGroupA[side];
    group->DispatchPass(pass, false);
}

static_assert(offsetof(BSBatchRenderer, iGroupingAlphas) == 0x34);
static_assert(offsetof(BSBatchRenderer, bAlphaGroupZPrePass) == 0x38);
static_assert(offsetof(BSBatchRenderer, pGeometryGroupsA) == 0x3c);
static_assert(offsetof(BSBatchRenderer, pAlphaGroupA) == 0x70);
static_assert(offsetof(BSBatchRenderer, pCurrentAlphaGroup) == 0x90);
static_assert(sizeof(BSBatchRenderer) == 0x98);

'''


def renderer(text):
    # Both list insertions take a pass by reference and call 0043A010 on a cache miss.
    text = block(text, '// Appends a new node holding *elem', '// @fnv 0x00b99990', '''
static BatchPassNode* AcquireBatchNode(BSBatchRenderer__PassList& list);

// @fnv 0x00b99840
static void PersistentPassList_AddBack(BSBatchRenderer__PassList& list, BSBatchPass::RenderPass* const& pass)
{
    auto* node = AcquireBatchNode(list);
    auto* tail = static_cast<BatchPassNode*>(list.pTail);
    *node = {nullptr, tail, pass};
    if (tail)
        tail->m_pkNext = node;
    else
        list.pHead = node;
    list.pTail = node;
    ++list.Allocator.ItemUpdateArray;
}

''')
    text = block(text, 'struct NodePoolView\n', 'struct FUN_00b998e0\n', '''
// @fnv 0x00b99890
static void PersistentPassList_PushFront(BSBatchRenderer__PassList& list, BSBatchPass::RenderPass* const& pass)
{
    auto* node = AcquireBatchNode(list);
    auto* head = static_cast<BatchPassNode*>(list.pHead);
    *node = {head, nullptr, pass};
    if (head)
        head->m_pkPrev = node;
    else
        list.pTail = node;
    list.pHead = node;
    ++list.Allocator.ItemUpdateArray;
}

''')
    return block(text, 'struct PassListStandin\n', 'struct SortCamera\n', '''
// @fnv 0x00b9abc0
void BSBatchRenderer__GeometryGroup::DispatchPass(BSBatchPass::RenderPass* pass, bool front)
{
    if (m_ucEntryType & 1)
    {
        if (front)
            PersistentPassList_PushFront(PassTextureSlotCollection, pass);
        else
            PersistentPassList_AddBack(PassTextureSlotCollection, pass);
    }
    else
    {
        if (!m_pGroupRenderer)
            m_pGroupRenderer = new BSBatchRenderer(auiGroupKey, 0x64);
        m_pGroupRenderer->AddPassToGroup(pass, pass->m_usShaderPassType);
    }
    ++m_usPassCountLocal;
}

''')


def shader(text):
    text = block(text, '// 0x00b7af80 calls 0x00c663d0', 'struct MyContext\n', '')
    for slot, src in (('vertex', 'defaultVertex'), ('pixel', 'defaultPixel')):
        text = edit(text, f'reinterpret_cast<OutlinedShaderReferenceAssignment*>(&{slot})->Assign({src});',
                    f'{slot} = {src};')
    text = edit(text, 'MyContext* __cdecl BSShaderManager_GetShader(int aiShaderIndex);', '''
static_assert(offsetof(MyContext, unk30) == 0x30 && offsetof(MyContext, unk34) == 0x34);
static_assert(offsetof(MyContext, unk7c) == 0x7c && offsetof(MyContext, unk88) == 0x88);''')
    # 00B7A870 accepts a second stack word from both callers; it is never read.
    text = edit(text, 'ShadowLightShader_EnableConstantsForPass(unsigned int uiStageId)',
                'ShadowLightShader_EnableConstantsForPass(unsigned int uiStageId, unsigned int)')
    for index, name in ((1, 'p1'), (14, 'pContext14'), (15, 'pContext15'), (13, 'pContext13')):
        text = edit(text, f'MyContext* {name} = BSShaderManager_GetShader({index});',
                    f'auto* {name} = reinterpret_cast<MyContext*>(BSShaderManager::GetShader({index}));')
        # 00C663D0 is NiPointer copy assignment, including the same-object test.
        for dst, src in (('30', '7c'), ('34', '80'), ('30', '84'), ('34', '88')):
            text = edit(text, f'reinterpret_cast<OutlinedShaderReferenceAssignment*>(&{name}->unk{dst})->Assign({name}->unk{src});',
                        f'{name}->unk{dst} = {name}->unk{src};')
    return text


def submit(text):
    text = edit(text, '#include "../../include/BSBatchRenderer.h"',
                '#include "../../include/BSBatchRenderer.h"\n#include "../../include/NiGeometry.h"\n#include "../../include/NiGeometryBound.inl"')
    text = block(text, 'struct FUN_00b63320_Geometry\n', 'extern unsigned char DAT_011f91a7;', '')
    text = edit(text, 'FUN_00b63320_Pass* apRenderPass', 'BSBatchPass::RenderPass* apRenderPass')
    text = edit(text, 'FUN_00b63320_Property* prop = apRenderPass->m_pSourceGeometry->FUN_00a59d30(3);',
                'auto* prop = reinterpret_cast<FUN_00b63320_Property*>(apRenderPass->m_pShaderGeometry->NiAVObject::GetProperty(3));')
    text = edit(text, 'apRenderPass->m_numLights', 'apRenderPass->m_ucLightCount')
    text = edit(text, 'apRenderPass->m_ppLights[i]',
                'reinterpret_cast<FUN_00b71360_water*>(apRenderPass->m_ppShadowSceneLights[i])')
    text = edit(text, 'apRenderPass->m_pSourceGeometry->vf37(surface);',
                'apRenderPass->m_pShaderGeometry->RenderImmediate(surface);')
    text = block(text, 'struct RSCmdOwnerParam\n', 'struct RSCommandList\n',
                 'using RSCommand = BSBatchPass::RenderPass;\n')
    text = block(text, 'struct RSGroup\n', 'struct RSDirty\n', '')
    text = edit(text, 'RSGroup* m_apGroups[6];', 'BSBatchRenderer* m_apGroups[6];')
    text = edit(text, 'RSGroup* pGroup =', 'BSBatchRenderer* pGroup =')
    text = edit(text, 'pGroup->IsActive()', '(pGroup->iGroupingAlphas > 0 && pGroup->bAlphaGroupZPrePass)', 2)
    text = edit(text, 'pCmd->m_usId', 'pCmd->m_usShaderPassType', 3)
    text = edit(text, 'switch (pCmd->m_ucType)', 'switch (pCmd->m_ucLightIndex)')
    text = edit(text, '''RSCmdOwner* pOwner = pCmd->m_pSharedOwner;
                    const float z = pOwner->m_pParam ? pOwner->m_pParam->m_fValue : DAT_011f4288.m_kCenter.z;''',
                'const float z = pCmd->m_pShaderGeometry->GetBoundingVolume().m_kCenter.z;')
    text = edit(text, '->Submit(pCmd, ', '->AddPassToGroup(pCmd, ', 2)
    text = edit(text, 'RSEffect* pEffect = RSHelpers::BSShaderManager_GetShader(1);',
                'auto* pEffect = reinterpret_cast<RSEffect*>(BSShaderManager::GetShader(1));')
    text = edit(text, 'ShadowLightShader_EnableConstantsForPass(pCmd->m_usShaderPassType);',
                'ShadowLightShader_EnableConstantsForPass(pCmd->m_usShaderPassType, 0);')
    text = edit(text, 'RSHelpers::BSShaderAccumulator_RenderPassImmediately(', 'BSShaderAccumulator_RenderPassImmediately(')
    return block(text, 'struct RSHelpers\n', '// @fnv 0x00b64020', '''
static_assert(offsetof(RSSettings, m_bSubmitExtra) == 0x3a);
static_assert(offsetof(RSSettings, m_bAlt) == 0x84 && offsetof(RSSettings, m_bExtra) == 0x85);
static_assert(offsetof(RSSettings, m_bSkipShadow) == 0x164 && offsetof(RSSettings, m_bLodTest) == 0x166);
static_assert(offsetof(RSSettings, m_iLodLevel) == 0x168 && offsetof(RSSettings, m_bDecals) == 0x16c);
static_assert(offsetof(RSSettings, m_apGroups) == 0x174 && offsetof(RSSettings, m_uiGroupCount) == 0x18c);
static_assert(offsetof(RSSettings, mode) == 0x19c && offsetof(RSResponse, m_iType) == 0x68);
static_assert(offsetof(RSCommand, m_ucLightIndex) == 6 && offsetof(RSCommand, m_ucLightCount) == 9);
static_assert(offsetof(RSCommand, m_ppShadowSceneLights) == 0xc && offsetof(RSCommandList, m_uiCount) == 0x10);
static_assert(offsetof(RSEffect, m_pNode30) == 0x30 && offsetof(RSEffect, m_pNode34) == 0x34);
static_assert(offsetof(FUN_00b63320_Property, m_type) == 0x1c && offsetof(FUN_00b63320_Property, m_vScale) == 0x6c);
''')


def pass_dispatch(text, relative):
    if relative == BATCH:
        return renderer(text) + STAGE_METHODS
    if relative == STAGES:
        return block(text, 'struct FUN_00b9abc0_class\n', 'extern unsigned char DAT_011ad900[256];', '')
    if relative == SUBMIT:
        return submit(shader(text))
    if relative == ACCUM:
        text = edit(text, 'ShadowLightShader_EnableConstantsForPass(unsigned int);',
                    'ShadowLightShader_EnableConstantsForPass(unsigned int, unsigned int);')
        return edit(text, 'ShadowLightShader_EnableConstantsForPass(9);',
                    'ShadowLightShader_EnableConstantsForPass(9, 0);')
    if relative == 'include/BSBatchRenderer.h':
        return edit(text, '    void ReleaseGeometryGroups();', '''    void DispatchToSlot(BSBatchPass::RenderPass* pass, unsigned slot, bool front);
    void SetupStage(BSBatchPass::RenderPass* pass, unsigned side);
    void ReleaseGeometryGroups();''')
    if relative == PRIVATE:
        return edit(text, '    void ClearPassTextureSlots();', '''    void DispatchPass(BSBatchPass::RenderPass* pass, bool front);
    void ClearPassTextureSlots();''')
    return text
