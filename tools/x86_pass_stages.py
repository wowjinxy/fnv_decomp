"""PC E802B0 pass insertion and the E7FB80/E7FD20 stage storage."""
from x86_doors import block, edit
from x86_shader_packing import CONSOLE


def pass_stages(text, path):
    if path == 'include/NiD3DPass.h':
        text = edit(text, 'class BeamStage;', 'class BeamStage;\nstruct StageReturn;')
        # Older shader headers disagree on the class-key of BeamStage. Convert
        # where both their typed pointer and the index are still available.
        return edit(text, '    void NiD3DPass_SetStage(unsigned int stageNum, BeamStage* stage);',
                    '''    int SetStage(unsigned index, StageReturn* stage);
    void NiD3DPass_SetStage(unsigned index, BeamStage* stage)
    {
        SetStage(index, reinterpret_cast<StageReturn*>(stage));
    }''')
    if path == CONSOLE + 'nid3dpass.cpp':
        text = block(text, 'inline void DecRef_e7fd20(', 'namespace BSStageState\n',
                     '#include "fnv_win32_pass_stages.inl"\n\n')
        end = '}  // namespace fnv_00e7fb80'
        text = block(text, 'namespace fnv_00e7fb80 {', end, '')
        return edit(text, end, '')
    if path == 'src/bsshader/bsshaderbloodsplatter.cpp':
        return block(text, '// The shared header has no indexed stage setter yet.',
                     'inline void NiD3DPass::Release()', '''inline void NiD3DPass::AppendStage(BeamStage* stage)
{
    NiD3DPass_SetStage(m_uiCurrentStage, stage);
}
''')
    if path == 'src/bsshader/geometrydecalshader.cpp':
        text = block(text, '// The shared pass currently omits the indexed stage setter.',
                     'struct PtrPass\n', '')
        return edit(text, 'static_cast<IndexedD3DPass*>(spRenderPass.m_pObject)->SetStage(',
                    'spRenderPass->SetStage(', 4)
    if path == 'src/fallout_shared/globalfunc_o2_variant.cpp':
        text = block(text, 'void SetPassStage(NiD3DPass*, unsigned int, StageReturn*);',
                     'struct NiD3DPassPtr\n', '')
        return edit(text, 'reinterpret_cast<SetPassStageFunction>(SetPassStage)'
                    '(spRenderPass, spRenderPass->m_uiCurrentStage, spStage);',
                    'spRenderPass->SetStage(spRenderPass->m_uiCurrentStage, spStage.m_pStage);', 2)
    return text
