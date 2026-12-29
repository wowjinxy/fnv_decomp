"""The console request, one-shot capture, and owned RenderPasses node on Win32."""
from x86_doors import block, edit

ACCUM = 'src/bsshader/bsshaderaccumulator.cpp'
MAIN = 'src/fallout/misc/main.cpp'
CONSOLE = 'src/fallout_shared/tesscriptfunctions.cpp'
HEADER = '#include "fnv_win32_pass_tree.h"\n'

OWNER = '''
NiNode* __cdecl BSShaderAccumulator_CreateRenderPassTree();
namespace FnvPassTree {
bool requested; // 011F9FC0
bool armed;     // 011F9FC1
Owner tree{};   // 011FA008

void Owner::Assign(NiNode* next)
{
    if (node == next)
        return;
    if (node)
        node->NiRefObject::DecRefCount();
    node = next;
    if (node)
        node->NiRefObject::IncRefCount();
}

// 00FDCCA0 releases any outstanding tree at process exit.
Owner::~Owner()
{
    if (node)
        node->NiRefObject::DecRefCount();
}
}
'''


def pass_tree(text, path):
    if path == CONSOLE:
        text = edit(text, 'extern char DAT_011f9fc0;\n', '')
        return HEADER + edit(text, 'DAT_011f9fc0 = 1;', 'FnvPassTree::requested = true;')
    if path == MAIN:
        text = edit(text, 'extern unsigned char DAT_011f9fc0;\nextern unsigned char DAT_011f9fc1;\n', '')
        text = edit(text, 'if (DAT_011f9fc0)', 'if (FnvPassTree::requested)')
        text = edit(text, 'DAT_011f9fc0 = 0;', 'FnvPassTree::requested = false;')
        text = edit(text, 'DAT_011f9fc1 = 1;', 'FnvPassTree::armed = true;')
        text = edit(text, 'extern Flt DAT_011fa008;\n', '')
        text = edit(text, 'if ((unsigned int)DAT_011fa008)', 'if (FnvPassTree::tree.node)')
        # Keep the still-unlinked Win32 viewer constructor and both reads.
        text = edit(text, '(unsigned int)DAT_011fa008,', 'reinterpret_cast<unsigned>(FnvPassTree::tree.node),')
        return HEADER + edit(text, '(GO&)DAT_011fa008 = 0;', 'FnvPassTree::tree.Assign(nullptr);')

    if path != ACCUM:
        return text
    text = edit(text, 'namespace fnv_00b65ae0 {\nextern GO DAT_011fa008;\nextern bool DAT_011f9fc1;',
                OWNER + '\nnamespace fnv_00b65ae0 {')
    text = edit(text, 'extern NP DAT_011fa008;\nextern bool DAT_011f9fc1;\n', '')
    text = block(text, 'struct AccumView\n{\n    void* BSShaderAccumulator_CreateRenderPassTree();',
                 '// @fnv 0x00b65ae0', '')
    text = block(text, 'class AccumWIP2 : public AccumWIP\n', 'struct VtblSlot41\n', '')
    text = edit(text, 'static_cast<AccumWIP2*>(receiver)', 'static_cast<AccumWIP*>(receiver)')
    for obj in ('((AccumView*)apAccumulator)', 'apAccumWIP'):
        text = edit(text, f'DAT_011fa008 = {obj}->BSShaderAccumulator_CreateRenderPassTree();',
                    'FnvPassTree::tree.Assign(BSShaderAccumulator_CreateRenderPassTree());')
    return HEADER + edit(text, 'DAT_011f9fc1', 'FnvPassTree::armed', 4)
