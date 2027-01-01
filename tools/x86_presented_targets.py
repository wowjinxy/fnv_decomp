"""Win32 E74F40: native and legacy BeginScene retire the same target list."""
from x86_doors import block, edit
from x86_geometry_groups import CONSOLE


def presented_targets(text, path):
    if path == 'include/NiDX9Renderer.h':
        return edit(text, '    void FlushQueuedDraws();\n', '')
    if path != CONSOLE + '.cpp':
        return text

    # Keep the external E6E830 entry. The local List74 previously called an
    # undefined member with a different name and the wrong calling convention.
    text = block(text, 'void __stdcall ReleaseRefCountedNode(void* pkItem)',
                 'struct FUN_00e76500_shell', '''void __stdcall ReleaseRefCountedNode(void* pkItem)
{
    FnvPresentedTargets::ReleaseNode(static_cast<FnvPresentedTargets::Node*>(pkItem));
}

''')
    text = block(text, 'class RObj74 { public:', 'struct Dev74 {', '')
    text = edit(text, 'List74 m_kList;', 'FnvPresentedTargets::List m_kList;')
    text = edit(text, '// If HandleDeviceLost is true,',
                'static_assert(offsetof(Rend74, m_kList) == 0x900);\n// If HandleDeviceLost is true,')
    text = block(text, '        unsigned int remaining = reinterpret_cast<const volatile List74&>(m_kList).count;',
                 '    }\n    return true;', '        FnvPresentedTargets::Drop(m_kList);\n')
    return '#include "fnv_win32_presented_targets.h"\n' + text
