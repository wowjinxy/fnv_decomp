"""Share Win32 DX9 display-format ownership between probing, lookup and shutdown."""
from x86_d3d9_loader import LOADER, RENDERER
from x86_doors import block, edit


def render_formats(text, path):
    if path == RENDERER:
        text = block(text, 'struct Mgr_e6e\n{', 'struct Map_e6e', '')
        text = edit(text, 'Mgr_e6e* m_5dc;', 'FnvDeviceDesc* m_5dc;')
        text = block(text, 'class DepthStencilE7B {', '// Searches m_kBuffers', '')
        text = edit(text, 'void* DepthStencilFormatRegistry::NiDX9SystemDesc_GetNearestDepthStencilFormat',
                    'unsigned FnvDeviceDesc::NiDX9SystemDesc_GetNearestDepthStencilFormat')
        text = block(text, '    NiTListItem<DepthStencilE7B*>* kPos =', '            if (uiStencilBits)', '''    for (auto* node = items.m_pkHead; node; node = node->m_pkNext) {
        auto* pkBuffer = node->m_element;
        if (static_cast<unsigned>(pkBuffer->key) == uiBufferKey) {
''')
        return '#include "fnv_win32_render_formats.h"\n' + text
    if path != LOADER:
        return text
    text = block(text, '// The shared NiDX9RenderTargetInfo', 'void* __cdecl _NiFree(void*);',
                 '#include "fnv_win32_render_formats.inl"\n\n')
    text = block(text, 'void __cdecl BE7B040SizedFree(', 'struct Entry\n{', '')
    text = block(text, 'struct FUN_00e7b550_cls\n{', 'class BE7BBF0Source', '')

    # E7BB50 releases the two stages using E7B550 and AA1460.
    text = block(text, 'struct FUN_00e7b550_Class\n{', 'struct FUN_00e7bb50_Class', '')
    for offset in ('460', '464'):
        text = edit(text, f'reinterpret_cast<FUN_00e7b550_Class*>(pObject{offset})->DeleteAllItems();\n'
                          f'        _delete(pObject{offset}, 0x144);',
                    f'delete static_cast<FnvDeviceDesc*>(pObject{offset});')

    text = block(text, 'struct S00e7b590_Caps\n{', 'struct S00e7b590_D3D', '')
    text = block(text, 'struct ModeItem404\n{', '// Queries device caps, builds items', '''void* __cdecl Object_DispatchCommandFour(unsigned int size);
void __cdecl NiTAbstractPoolAllocator_unsigned_int_CreateFreeMem();

''')
    text = edit(text, 'FUN_00e7b590::FUN_00e7b590(', 'FnvDeviceDesc::FnvDeviceDesc(')
    text = edit(text, 'FUN_00e7b590* m_stage', 'FnvDeviceDesc* m_stage', 2)
    text = edit(text, 'new (Object_DispatchCommandFour(sizeof(FUN_00e7b590)))\n        FUN_00e7b590(',
                'new FnvDeviceDesc(', 2)
    text = block(text, '                    BlkListNodeView* pos =', '                }\n            }\n        }',
                 '''                    auto* pos = items.m_pkHead;
                    while (pos && pos->m_element->key != desc.Format)
                        pos = pos->m_pkNext;
                    if (pos)
                        continue;
                    auto* item = new FnvDisplayFormat(dev, aiAdapter, m_iOwnerObjectOffset,
                                                     desc.Format, fullscreen, windowed);
                    auto* entry = ::new (items.m_kItemCount.Allocate()) Node{nullptr, items.m_pkTail, item};
                    if (items.m_pkTail)
                        items.m_pkTail->m_pkNext = entry;
                    else
                        items.m_pkHead = entry;
                    ++items.m_kItemCount.m_uiCount;
                    items.m_pkTail = entry;
''')
    text = block(text, '    BlkListNodeView* pos =', 'struct FUN_00e7ce10_cls', '''    auto* pos = items.m_pkHead;
    while (pos && pos->m_element->key != a4)
        pos = pos->m_pkNext;
    m_flag140 = pos && pos->m_element->windowedSupported;
}

''')
    text = block(text, 'struct SearchIndex\n{', '// Returns the DAT_011bf140', '''extern "C" int __cdecl abs(int v);
void NiDX9DeviceDesc_DisplayFormatInfo_GetDepthStencilBPPFromFormat(int, int*, int*);

''')
    text = edit(text, 'int DepthStencilSearch::FindBestFullscreenFormat',
                'int FnvDisplayFormat::FindBestFullscreenFormat')
    text = edit(text, 'm_08.Lookup(p1, &pRenderTargetInfo)',
                'modes.GetAt(static_cast<_D3DFORMAT>(p1), pRenderTargetInfo)')
    text = edit(text, 'unsigned int stencil = 0;\n                NiDX9DeviceDesc_', 'int stencil = 0;\n                NiDX9DeviceDesc_')
    text = edit(text, 'DAT_011bf140[', 'depthFormats[', 2)

    text = block(text, 'extern int DAT_010eec54;', 'struct D3DProbe\n{',
                 'unsigned __cdecl MapIndexToValue(unsigned);\n\n')
    text = block(text, 'struct ModeItemInit\n{', '    for (unsigned int i = 0; i < 19; i++)', '''// @fnv 0x00e7b260
FnvDisplayFormat::FnvDisplayFormat(S00e7b590_D3D* apD3D, int aiAdapter, D3DDEVTYPE eDeviceType,
                                   D3DFORMAT eAdapterFormat, bool bFullscreen, bool bWindowed)
    : modes(37)
{
    auto* pkD3D = reinterpret_cast<D3DProbe*>(apD3D);
    unsigned uiAdapter = aiAdapter;
    key = eAdapterFormat;
    fullscreenSupported = bFullscreen;
    windowedSupported = bWindowed;

''')
    text = edit(text, 'NiDX9RenderTargetInfo* pkInfo = new RTInfoZ;',
                'void* storage = NiMemObject::operator new(sizeof(NiDX9RenderTargetInfo));\n'
                '        auto* pkInfo = ::new (storage) NiDX9RenderTargetInfo{};')
    text = edit(text, '                if (uiBit | uiWindowedMask)',
                '                // E7B454 / E7B492 use OR: probe both depth paths even with a zero mask.\n'
                '                if (uiBit | uiWindowedMask)')
    return edit(text, 'FUN_00aa1460(pkInfo, 0x48);\n    }\n    return self;',
                'NiMemObject::operator delete(pkInfo, sizeof(*pkInfo));\n    }')
