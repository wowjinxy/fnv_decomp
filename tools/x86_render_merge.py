"""Win32 BSShaderAccumulator::RenderBatches and the two alpha sort lists."""
from x86_doors import block, edit

BATCH = 'src/bsshader/bsbatchrenderer.cpp'
PRIVATE = 'src/bsshader/bsbatchrenderer_private.h'
ACCUM = 'src/bsshader/bsshaderaccumulator.cpp'
WATER = 'src/staging/blk_00b60000_o2.cpp'
HEADER = '#include "fnv_win32_render_merge.h"\n'


def sort_passes(text):
    text = block(text, 'struct FUN_00b99630_Arg\n', '// @fnv 0x00b99a10', '''
int __cdecl CompareSortPassesByDepth(const void*, const void*);
static bool DAT_011ffe35;
static const NiCamera* DAT_011ffe38;
static_assert(offsetof(BSBatchRenderer, pAlphaGroupA) == 0x70);
static_assert(offsetof(BSBatchRenderer__GeometryGroup, PassTextureSlotCollection) == 0xc);
static_assert(offsetof(BSBatchRenderer__PassList, pHead) == 4);

''')
    text = edit(text, '''void __fastcall BSBatchRenderer_SortAlphaPasses(char* this_ptr, int, int param_1, char param_2)
{
    DAT_011ffe38 = param_1;
    DAT_011ffe35 = param_2;
    FUN_00b99630_Arg arg = {CompareSortPassesByDepth};
    SortList(*(char**)(this_ptr + 0x70) + 0xc, arg);
    SortList(*(char**)(this_ptr + 0x74) + 0xc, arg);
}''', '''void __fastcall BSBatchRenderer_SortAlphaPasses(BSBatchRenderer* batch, int, const NiCamera* camera, bool closest)
{
    DAT_011ffe35 = closest;
    DAT_011ffe38 = camera;
    for (auto* group : batch->pAlphaGroupA)
        group->PassTextureSlotCollection.SortList(CompareSortPassesByDepth);
}''')
    text = block(text, 'struct FUN_00b99630_shell : public BSBatchRenderer__PassList\n',
                 '// Bottom-up merge sort', '')
    text = edit(text, 'void FUN_00b99630_shell::SortList(', 'void BSBatchRenderer__PassList::SortList(')
    text = edit(text, 'extern char DAT_011ffe35;\nextern int DAT_011ffe38;\n', '')
    # 00B98B20 reads three floats at +68, +74, +80, not the translation.
    text = edit(text, 'NiPoint3 GetWorldTranslation() const\n    {\n        NiPoint3 kPt;',
                'NiPoint3 SortAxis() const\n    {\n        NiPoint3 kPt;')
    return edit(text, '((SortCamera*)DAT_011ffe38)->GetWorldTranslation()',
                'reinterpret_cast<const SortCamera*>(DAT_011ffe38)->SortAxis()')


def merge(text):
    text = edit(text, '    void RenderPassGroup(int aePass, int aePassEnd, bool abAlphaPass, int aeGroup);\n', '')
    text = edit(text, 'RenderPassGroup(', 'RenderBatches(', 15)
    text = block(text, 'struct RenderBatch : BSBatchRenderer\n', '// Runs each renderer', '''
static_assert(offsetof(BSShaderAccumulator, bWaterReflection) == 0x164);
static_assert(offsetof(BSShaderAccumulator, bWaterRefraction) == 0x165);
static_assert(offsetof(BSShaderAccumulator, pBatchRenderer) == 0x174);
static_assert(offsetof(BSShaderAccumulator, puicurrentPassA) == 0x17c);
static_assert(offsetof(BSShaderAccumulator, picurrentBucketA) == 0x180);
static_assert(offsetof(BSShaderAccumulator, pbcurrentFirstPassA) == 0x184);
static_assert(offsetof(BSShaderAccumulator, pbcurrentActiveA) == 0x188);
static_assert(offsetof(BSShaderAccumulator, uiBatchRendererCount) == 0x18c);
static_assert(offsetof(BSBatchRenderer, uiCurrentFirstPass) == 0x20);
static_assert(offsetof(BSBatchRenderer, uiCurrentLastPass) == 0x24);
static_assert(offsetof(BSBatchRenderer, pGeometryGroupsA) == 0x3c);
static_assert(offsetof(BSBatchRenderer__GeometryGroup, m_pGroupRenderer) == 8);

''')
    text = edit(text, 'void RenderAccumulator::BSShaderAccumulator_RenderBatches(',
                'void BSShaderAccumulator::RenderBatches(')
    text = edit(text, 'RenderBatch* renderers[2];', 'BSBatchRenderer* renderers[2];')
    text = edit(text, 'RenderGroup* groups[2];', 'BSBatchRenderer__GeometryGroup* groups[2];')
    text = edit(text, '(RenderGroup*)pBatchRenderer[i]', 'pBatchRenderer[i]')
    text = edit(text, 'groups[i]->renderer;', 'groups[i]->m_pGroupRenderer;')
    text = edit(text, '(RenderBatch*)pBatchRenderer[i]', 'pBatchRenderer[i]')
    text = edit(text, 'FUN_00b9a090(&puicurrentPassA[i], &picurrentBucketA[i], &pbcurrentFirstPassA[i])',
                'FindPassBucket(puicurrentPassA[i], picurrentBucketA[i], pbcurrentFirstPassA[i])')
    for op, prefix in (('Skip', 'fnv_00b9a3c0::'), ('Render', '')):
        name = f'BSBatchRenderer_{op}NextRenderPass'
        text = edit(text, f'renderers[selected]->{name}(', f'{prefix}{name}(renderers[selected], 0,')
    text = edit(text, '&puicurrentPassA[selected], &picurrentBucketA[selected], &pbcurrentFirstPassA[selected]',
                'puicurrentPassA[selected], picurrentBucketA[selected], pbcurrentFirstPassA[selected]', 2)
    text = edit(text, 'groups[i]->FUN_00b9a490();', 'groups[i]->ClearPassTextureSlots();')

    text = block(text, 'namespace fnv_00b63a50 {', '}  // namespace fnv_00b63a50', '''
static_assert(offsetof(BSShaderAccumulator, m_pkCamera) == 8);
static_assert(offsetof(BSShaderAccumulator, m_bSortByClosestPoint) == 0x31);
// @fnv 0x00b63a50
void BSShaderAccumulator::SortAlphaPasses()
{
    for (unsigned i = 0; i < uiBatchRendererCount; ++i)
        BSBatchRenderer_SortAlphaPasses(pBatchRenderer[i], 0, m_pkCamera, m_bSortByClosestPoint);
}
''')
    text = edit(text, '}  // namespace fnv_00b63a50', '')
    text = edit(text, '    void BSShaderAccumulator_SortAlphaPasses();\n', '', 2)
    text = edit(text, '    void BSShaderAccumulator_RenderBlendedDecals();\n', '')
    text = edit(text, '((AccumView*)apAccumulator)->BSShaderAccumulator_RenderBlendedDecals();',
                'BSShaderAccumulator_RenderBlendedDecals(apAccumulator);')
    text = edit(text, '((AccumView*)apAccumulator)->BSShaderAccumulator_SortAlphaPasses();',
                'apAccumulator->SortAlphaPasses();')
    return edit(text, 'apAccumWIP->BSShaderAccumulator_SortAlphaPasses();', 'apAccumWIP->SortAlphaPasses();')


def render_merge(text, path):
    if path == 'include/BSShaderAccumulator.h':
        return edit(text, '    void StopGroupingAlphas();', '''    void StopGroupingAlphas();
    void RenderBatches(unsigned first, unsigned last, bool alpha, int group);
    void SortAlphaPasses();''')
    if path == PRIVATE:
        return edit(text, '    __declspec(nothrow) void ResetPassList();',
                    '    __declspec(nothrow) void ResetPassList();\n    void SortList(int(__cdecl*)(const void*, const void*));')
    if path == BATCH:
        return HEADER + sort_passes(text)
    if path not in (ACCUM, WATER):
        return text
    lighting = 'lighting30shader.h' if path == ACCUM else '../bsshader/lighting30shader.h'
    text = edit(text, 'void __cdecl FUN_00bbb840();\n', '')
    text = edit(text, 'FUN_00bbb840();', 'Lighting30Shader::InvalidateShaderConstants();')
    text = edit(text, '#include "../../include/BSShaderAccumulator.h"',
                '#include "../../include/BSShaderAccumulator.h"\n#include "' + lighting + '"')
    if path == ACCUM:
        return HEADER + merge(text)
    text = block(text, 'struct AccumWIP\n', '// @fnv 0x00b64530', '')
    text = edit(text, 'auto* apAccumulator = static_cast<AccumWIP*>(receiver);',
                'auto* apAccumulator = static_cast<BSShaderAccumulator*>(receiver);')
    return edit(text, 'apAccumulator->RenderPassGroup(', 'apAccumulator->RenderBatches(')
