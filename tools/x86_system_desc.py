"""Win32: one DX9 system descriptor, separate TES borrower, and real adapter records."""
from x86_d3d9_interface import GETTER
from x86_d3d9_loader import LOADER, RENDERER
from x86_doors import block, edit

TES = 'src/fallout_shared/renderer.cpp'
HEADER = '#include "fnv_win32_system_desc.h"\n'


def system_desc(text, path):
    if path == TES:
        text = edit(text, 'extern "C" void* __cdecl NiDX9SystemDesc_Get(void);\nextern "C" void* DAT_011c70dc;',
                    'static FnvSystemDesc* rendererSystem; // 011C70DC, borrowed by TES')
        text = edit(text, 'if (DAT_011c70dc == 0)\n        DAT_011c70dc = NiDX9SystemDesc_Get();\n    return DAT_011c70dc;',
                    'if (!rendererSystem)\n        rendererSystem = static_cast<FnvSystemDesc*>(NiDX9SystemDesc_Get());\n'
                    '    return rendererSystem;')
        return HEADER + block(text, 'namespace fnv_004dcdb0 {', 'struct ShaderReference', '''// @fnv 0x004dcdb0
FnvAdapterDesc* __cdecl TESRenderer_GetAdapter(unsigned index)
{
    // 004DCDF0 checks the occupied extent separately from the source count.
    if (TESRenderer_GetSystemDesc() && index < rendererSystem->adapterCount)
        return rendererSystem->GetAt(index);
    return nullptr;
}

''')
    if path == GETTER:
        return HEADER + validator(text)
    if path == RENDERER:
        text = block(text, 'struct FUN_00e69a60_obj14 {', 'void* __cdecl Object_DispatchCommandFour(', '')
        text = block(text, '    if (g_0126f0e8 != 0) {', '\n}', '''    if (FnvD3D9::system || !InitD3D9CreateFunctions())
        return FnvD3D9::system;
    if (auto* api = FnvD3D9::create(0x20)) {
        FnvD3D9::system = new FnvSystemDesc(reinterpret_cast<AdapterApi*>(api), g_adapterFormats);
        reinterpret_cast<FUN_00e69a60_obj20*>(api)->v2();
    }
    return FnvD3D9::system;''')
        text = block(text, 'class E6EC20Cache {', '// Releases the E6EC20 device', '')
        text = edit(text, 'g_pkE6EC20Cache', 'FnvD3D9::system', 2)
        text = edit(text, 'struct InitAdapterList;\nextern InitAdapterList* DAT_0126f0e8;\n', '')
        text = block(text, 'struct InitBuffer {', 'struct InitCaps {', '')
        text = edit(text, 'InitAdapter* adapter;', 'FnvAdapterDesc* adapter;')
        text = edit(text, 'InitBuffer* ', 'FnvDeviceDesc* ', 2)
        text = edit(text, 'DAT_0126f0e8->GetAt(', 'FnvD3D9::system->GetAt(', 2)
        text = edit(text, '->GetBuffer2(field5c8)', '->GetDevice(field5c8)')
        return HEADER + edit(text, 'adapter->GetBuffer(field5c8)', 'adapter->GetDevice(field5c8)')
    if path != LOADER:
        return text

    # Replace the raw deleting-destructor replicas with the corresponding
    # NiTArray / NiTPrimitiveArray destructors, not retail vtable addresses.
    text = block(text, 'extern int DAT_010eec74;', 'struct FUN_00e7d490_Class', '')
    text = block(text, 'void* __cdecl _NiFree(void*);', 'extern void* const DAT_010eecac[];', '')
    text = block(text, 'class BE7BBF0Source\n{', 'struct S_00e88fc0_Callee', '')
    text = block(text, 'void* __cdecl Object_DispatchCommandFour(', '// Queries device caps,', '')
    text = block(text, 'extern int DAT_010eec9c;', 'struct DisplayMode\n{', '')
    text = edit(text, 'virtual long __stdcall f10() throw() = 0;\n    virtual long __stdcall GetDesc(int handle',
                'virtual unsigned __stdcall AdapterCount() throw() = 0;\n    virtual long __stdcall GetDesc(int handle')
    text = block(text, 'struct SpinLk\n{', '// Reads handle', '''// @fnv 0x00e7bc90 / 0x00e7bbf0
FnvSystemDesc::FnvSystemDesc(AdapterApi* api, FnvAdapterFormats& formats)
    : adapterCount(0), adapters(0, 1)
{
    adapterCount = api->AdapterCount();
    adapters.SetSize(adapterCount);
    for (unsigned i = 0; i < adapterCount; ++i)
        adapters.SetAt(i, new FnvAdapterDesc(api, i, formats));
}

FnvModeDesc::FnvModeDesc(const DisplayMode& d)
    : Width(d.width), Height(d.height), Format(d.format), rates{}
{
    AppendRate(d.refresh);
    bitsPerPixel = fnv_00e7acb0::texture_format_entry::NiDX9SystemDesc_GetBPPFromFormat(d.format);
}

''')
    text = block(text, 'FUN_00e7b7d0::FUN_00e7b7d0(', '        if (!name)', '''FnvAdapterDesc::FnvAdapterDesc(AdapterApi* apAdapter, int index, FnvAdapterFormats& names)
    : handle(index), modes(32, 16)
{
    apAdapter->GetDesc(handle, 0, identifier);
    for (auto* pos = names.m_pkHead; pos; pos = pos->m_pkNext)
    {
        int name = pos->m_element;
''')
    a = text.index('FnvAdapterDesc::FnvAdapterDesc(')
    b = text.index('struct S00e60650', a)
    body = text[a:b]
    for old, new in (('m_handle', 'handle'), ('m_entries', 'modes'), ('DisplayModeInfo', 'FnvModeDesc'),
                     ('e->width', 'e->Width'), ('e->height', 'e->Height'), ('e->format', 'e->Format'),
                     ('e->list.AddTail', 'e->AppendRate'), ('m_stage1', 'hardware'), ('m_stage2', 'reference')):
        body = body.replace(old, new)
    return '#include "fnv_win32_system_desc.inl"\n' + text[:a] + body + '''// @fnv 0x00e7bb50
FnvAdapterDesc::~FnvAdapterDesc()
{
    for (unsigned i = 0; i < ModeCount(); ++i)
        delete GetMode(i);
    delete hardware;
    delete reference;
}

// @fnv 0x004dc160
FnvDeviceDesc* FnvAdapterDesc::GetDevice(unsigned type) const
{
    auto* device = type == 1 ? hardware : reference;
    return device->caps.DeviceType ? device : nullptr;
}

// @fnv 0x004dc120
const void* FnvAdapterDesc::GetDeviceCaps(unsigned type) const
{
    auto* device = GetDevice(type);
    return device ? &device->caps : nullptr;
}

// @fnv 0x004dcd30
unsigned char FnvAdapterDesc::CanRenderWindowed(unsigned type) const
{
    auto* device = GetDevice(type);
    return device ? device->m_flag140 : 0;
}

''' + text[b:]


def validator(text):
    # 004DCD00 returns a ModeDesc, not a D3DDISPLAYMODE: +8 is bpp.
    text = block(text, 'struct FUN_004dc1c0_Class\n{', 'char DAT_011c6fc8[260];', '')
    text = block(text, 'struct Arr\n{\n    unsigned int GetSize();', 'struct FUN_004dd220_Class', '')
    text = block(text, 'struct TgtOps\n{\n    void* GetPosition();', 'struct GlobalObject_004a4a40', '')
    text = block(text, 'struct FUN_004dcd30_Class', 'struct G7d1', '')
    text = block(text, 'struct MyArr_GetAt\n{', '// If the pointer stored at p is non-null', '')
    text = block(text, 'struct DisplayAdapter\n{', 'struct GlobalObject_0045cf30', '''static_assert(sizeof(D3DADAPTER_IDENTIFIER9) == sizeof(FnvAdapterDesc::identifier));
static_assert(sizeof(D3DCAPS9) == 0x130 && offsetof(D3DCAPS9, DevCaps) == 0x1c);
static_assert(offsetof(D3DCAPS9, VertexShaderVersion) == 0xc4 && offsetof(D3DCAPS9, PixelShaderVersion) == 0xcc);
''')
    text = edit(text, 'DisplayAdapter* adapter = GetFltValueAt(', 'auto* adapter = TESRenderer_GetAdapter(')
    text = edit(text, 'adapter->NiDX9AdapterDesc_CanDeviceRenderWindowed(1)', 'adapter->CanRenderWindowed(1)')
    text = edit(text, 'adapter->NiDX9AdapterDesc_GetModeCount()', 'adapter->ModeCount()', 5)
    text = edit(text, 'D3DDISPLAYMODE* mode = adapter->GetElementAt(indexInfo);',
                'auto* mode = adapter->GetMode(indexInfo);')
    text = edit(text, 'adapter->GetElementAt(selectedPos)', 'adapter->GetMode(selectedPos)', 2)
    text = edit(text, 'mode->RefreshRate >= 32', 'mode->bitsPerPixel >= 32')
    return edit(text, 'D3DCAPS9* caps = adapter->NiXAdapaterDesc_GetDeviceCaps_004dc120(1);',
                'auto* caps = static_cast<const D3DCAPS9*>(adapter->GetDeviceCaps(1));')
