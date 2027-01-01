"""Win32 E74F40: native and legacy BeginScene retire the same target list."""
from x86_doors import block, edit
from x86_geometry_groups import CONSOLE


def presented_targets(text, path):
    if path == 'include/NiDX9Renderer.h':
        text = edit(text, '    void FlushQueuedDraws();\n', '')
        text = edit(text, '    bool BeginScene();\n    bool EndScene();\n', '')
        for i, method in [(95, 'BeginScene'), (96, 'EndScene'), (97, 'DisplayFrame'),
                          (102, 'EndUsingRenderTargetGroup')]:
            text = edit(text, f'    virtual void vf{i}();', f'    virtual bool {method}(); // {i}')
        # Preserve the offsets of the native extension after moving the
        # device-lost byte back into the PC portion of the renderer.
        text = edit(text, '    bool m_deviceLost = false;', '    unsigned char _reservedNative;')
        return edit(text, '    unsigned char _undescribed_88C[20];',
                    '    unsigned m_targetBinding = 0;\n    unsigned char _undescribed_890[16];')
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
    # E75000 and E74DC0 use this same list and pool, not the raw
    # DAT_011c5f58 list of the previous partial reconstructions.
    text = block(text, 'struct RefObj_e75 {', '__forceinline void* NiPropertyState::operator new(size_t amount)', '')
    text = block(text, '// The type FUN_00e74dc0 checks', '// @fnv 0x00e76e30', '')
    return '#include "fnv_win32_presented_targets.h"\n' + text
