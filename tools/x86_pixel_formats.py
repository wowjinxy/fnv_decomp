"""Win32 views of the Gamebryo palette, direct-color and DXT descriptors."""
import re

from x86_doors import block, edit
from x86_texture_codec import texture_codec

MAIN = 'src/gamebryo2.2/corelibs/nimain/'
USERS = {
    'src/gamebryo2.2/corelibs/niconsolerenderer/niconsolerenderer.cpp',
    'src/bsshader/bsshadermanager_nogf_variant.cpp',
    'src/fallout/misc/saveload/bgssaveloadheader.cpp',
    'src/fallout_shared/facegen/bsfacegenmanager.cpp',
    'src/fallout_shared/region system/tesregiondatalandscape.cpp',
    'src/fallout_shared/speedtree/bstreemanager.cpp',
    MAIN + 'niddsreader.cpp', MAIN + 'nidevimageconverter.cpp',
    MAIN + 'nifixedstring_h_unit.cpp', MAIN + 'nipixelformat.cpp',
    'src/staging/blk_00640000_o2_od_oy_noo2_variant.cpp',
    'src/staging/blk_00a80000_o2.cpp',
    'src/staging/blk_00a80000_o2_noehsc_variant.cpp',
}
NAMES = {
    'DAT_011aa180': 'Pal4', 'DAT_011aa1c8': 'Pal4Alpha',
    'DAT_011aa210': 'Pal8', 'DAT_011aa258': 'Pal8Alpha',
    'DAT_011aa2a0': 'Rgba32', 'DAT_011aa2e8': 'Rgb24',
    'kPAL8': 'Pal8', 'kPALA8': 'Pal8Alpha',
    'kBGRA32': 'Rgba32', 'kBGR888': 'Rgb24',
    'gNiPoint3StartupSrc': 'Rgba32', 'SOURCE_FORMAT_RGB': 'Rgba32',
    'kScreenshotPixelFormat': 'Rgb24',
    # Bind by the PC component records, not the old reconstructed labels.
    'kBGRA5551': 'Rgba4444',
    'kRGBA5551': 'Bgra5551', 'DAT_011aa3c0': 'Bgra5551',
    'kRGBA4444': 'Bgra4444', 'DAT_011aa9f0': 'Bgra4444',
    'g_kFmtRGBA16_a78a50': 'Bgra4444',
    'DAT_011aa408': 'Bump16', 'kBUMP16': 'Bump16', 'kBUMPLUMA32': 'BumpLuma32',
    'DAT_011aa498': 'Dxt1', 'DAT_011aa4e0': 'Dxt3', 'DAT_011aa528': 'Dxt5',
    'DAT_011aa570': 'Rgba32F', 'DAT_011aa5b8': 'Rgba16F',
    'DAT_011aa600': 'R32F', 'DAT_011aa648': 'Rg16F',
    'DAT_011aa690': 'Rg32F', 'DAT_011aa6d8': 'R16F',
    'DAT_011aa768': 'Alpha8', 'DAT_011aa8d0': 'Bgr565',
    'DAT_011aa960': 'RendererBgra5551', 'DAT_011aaac8': 'Bgra32',
    'DAT_011aab58': 'Bgrx32', 'DAT_011aad98': 'Luma8',
    'DAT_011aa720': 'Intensity8', 'DAT_011aa888': 'Bgrx5551', 'DAT_011aad08': 'BumpLuma16',
    'kRGB565': 'Bgr565', 'kRGBA32': 'Bgra32',
    'g_kFmtRGBA128_a78a50': 'Rgba32F', 'g_kFmtRGBA64_a78a50': 'Rgba16F',
    'g_kFmtRGB16_a78a50': 'Bgr565', 'g_kFmtDefault_a78a50': 'Argb32',
    'kDXT1': 'Dxt1', 'kDXT3': 'Dxt3', 'kDXT5': 'Dxt5',
    'g_kFmtDXT1_a78a50': 'Dxt1', 'g_kFmtDXT3_a78a50': 'Dxt3', 'g_kFmtDXT5_a78a50': 'Dxt5',
}


def dds_bits(text):
    # 00A8C15D -> 00A62190, 00A8CCA6 -> 00A779B0. The PC reader uses
    # NiDevImageConverter's layout directly, not a separate FormatAccess.
    text = block(text, 'struct NiPixelFormatMaskView : NiPixelFormat',
                 '// Returns a canonical NiPixelFormat', '')
    text = edit(text, 'static_cast<NiPixelFormatMaskView&>(aFormat).GetMask(3)',
                'static_cast<const NiPixelFormat&>(aFormat).GetMask(3)')
    text = block(text, 'struct FormatAccess\n', '    unsigned int acc = 0;', '''
using ChannelInfo = NiDevImageConverter::PixelFormatBitLayout;
static_assert(sizeof(ChannelInfo) == 24);
static_assert(offsetof(ChannelInfo, m_ucRedDestinationShift) == 16);
static_assert(offsetof(ChannelInfo, m_ucRedSourceShift) == 20);

template <int C> static inline unsigned char Expand(unsigned int raw, const ChannelInfo& ci)
{
    static_assert(C >= 0 && C < 4);
    const unsigned char bits = C == 0 ? ci.m_ucRedSourceShift : C == 1 ? ci.m_ucGreenSourceShift :
                               C == 2 ? ci.m_ucBlueSourceShift : ci.m_ucAlphaSourceShift;
    const unsigned char shift = C == 0 ? ci.m_ucRedDestinationShift : C == 1 ? ci.m_ucGreenDestinationShift :
                                C == 2 ? ci.m_ucBlueDestinationShift : ci.m_ucAlphaDestinationShift;
    const unsigned mask = C == 0 ? ci.m_uiRedMask : C == 1 ? ci.m_uiGreenMask :
                          C == 2 ? ci.m_uiBlueMask : ci.m_uiAlphaMask;
    unsigned int v = (raw & mask) >> shift;
''')
    return '#include "NiDevImageConverter.h"\n#include <cstddef>\n' + text


def script_texture_formats(text):
    text = '#include "fnv_d3d_format_name.h"\n' + text
    text = edit(text, 'char* __cdecl NiXenonRenderer_GetD3DFormatString(int);\n', '')
    text = edit(text, 'extern unsigned int __cdecl NiXenonRenderer_GetD3DFormatString(unsigned int);\n', '')
    text = edit(text, 'char* t2620 = NiXenonRenderer_GetD3DFormatString(t18);',
                'const char* t2620 = FnvD3D::FormatName(t18);')
    text = edit(text, 'unsigned int uiBits=NiXenonRenderer_GetD3DFormatString(rawFormat);',
                'const char* formatName = FnvD3D::FormatName(rawFormat);')
    text = edit(text, 'count>>10,uiBits,largest[i]', 'count>>10,formatName,largest[i]')
    # PC 005B60C4/005C5CB2 guard the same renderer data as the format
    # reads at 005B65EE/005C6215. Do not rewrite UserInterface's getter.
    for decl in ('void* __fastcall FUN_0059bb30(void*);',
                 'void* __fastcall FUN_007d6bb0(void*);',
                 'int __cdecl FUN_00e7bd20(void*);',
                 'struct TextureAccessor { unsigned int FUN_007d6bb0(); };',
                 'extern unsigned int __cdecl FUN_00e7bd20(unsigned int);'):
        text = edit(text, decl + '\n', '')
    text = edit(text, 'FUN_0059bb30(node3)', 'static_cast<NiTexture*>(node3)->m_pkRendererData')
    text = edit(text, 'pTileTexture->FUN_0059bb30()', 'pTileTexture->m_pkRendererData')
    text = edit(text, 'FUN_00e7bd20(FUN_007d6bb0(FUN_0059bb30(Modelloader_GetReferencedThis(&arr19[i]))))',
                'NiD3DTextureData::ConvertPixelFormatToD3DFormat(\n'
                '                        static_cast<NiTexture*>(Modelloader_GetReferencedThis(&arr19[i]))->m_pkRendererData->m_kPixelFormat)')
    text = edit(text, 'FUN_00e7bd20(reinterpret_cast<TextureAccessor*>(largest[i].operator NiTexture*()->FUN_0059bb30())->FUN_007d6bb0())',
                'NiD3DTextureData::ConvertPixelFormatToD3DFormat(\n'
                '                largest[i].operator NiTexture*()->m_pkRendererData->m_kPixelFormat)')
    return edit(text, '#include "../../include/NiTexture.h"', '''#include "../../include/NiTexture.h"
#include <d3d9.h>
#include "NiPersistentSrcTextureRendererData.h"
#define FNV_USE_SDK_D3DFORMAT
#include "../gamebryo2.2/corelibs/niconsolerenderer/niconsolepixelformat_pc_types.h"
#undef FNV_USE_SDK_D3DFORMAT
static_assert(offsetof(NiTexture, m_pkRendererData) == 0x24);
static_assert(offsetof(NiTexture::RendererData, m_kPixelFormat) == 0x14);''')


def screenshot_formats(text):
    # Only auto-named captures increment the preferences index. 008798E0
    # opens the current file for writing, writes all preferences and closes.
    text = block(text, 'struct TgtOps\n', 'struct FUN_0087d340_Class\n',
                 '#include "fnv_setting_globals.h"\n#include "fnv_startup_settings.h"\n\n')
    text = block(text, 'struct SSMenuState\n', 'SSRenderer* Renderer_GetNIRenderer();', '')
    text = edit(text, 'SSMenuState* FUN_004de490();\n', '')
    text = edit(text, 'DAT_011df0f8.FUN_00403df0()', 'g_011df0f8.GetString()')
    text = edit(text, 'DAT_011df124.Setting_Int()', 'g_011df124.Int()', 3)
    text = edit(text, 'FUN_004de490()->OpenAtPosition();', 'FnvStartup::WritePreferences();')
    text = block(text, 'struct FUN_00878f20_shell', 'struct FUN_00879860_Class',
                 '''#include "NiDX9Renderer.h"
#include "NiPixelData.h"
#include <d3d9.h>
#define FNV_USE_SDK_D3DFORMAT
#include "../gamebryo2.2/corelibs/niconsolerenderer/niconsolepixelformat_pc_types.h"
#undef FNV_USE_SDK_D3DFORMAT
#include "fnv_backbuffer_format.inl"

''')
    # 004BC3F0 borrows the startup renderer; 004DC020 reads its device.
    # Use the SDK surface types for the PC COM slots 48h/30h/34h/38h.
    text = block(text, 'struct SSSurfaceDesc\n', 'class SSFile\n',
                 'static_assert(offsetof(NiDX9Renderer, pD3DDevice) == 0x288);\n'
                 'static_assert(D3DLOCK_NOSYSLOCK == 0x800 && D3DBACKBUFFER_TYPE_MONO == 0);\n\n')
    text = edit(text, 'SSRenderer* Renderer_GetNIRenderer();', 'NiDX9Renderer* Renderer_GetNIRenderer();')
    text = edit(text, 'SSRenderer* pkRendererVal', 'NiDX9Renderer* pkRendererVal')
    text = edit(text, 'SSDevice* pkDevicePos = pkRendererVal->NiXenonRenderer_GetD3DDevice();',
                'IDirect3DDevice9* pkDevicePos = pkRendererVal->pD3DDevice;')
    text = edit(text, 'SSSurface* pkSurfaceInfo;', 'IDirect3DSurface9* pkSurfaceInfo;')
    text = edit(text, 'GetBackBuffer(0, 0, 0, &pkSurfaceInfo)', 'GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &pkSurfaceInfo)')
    text = edit(text, 'SSSurfaceDesc kDescEntry;', 'D3DSURFACE_DESC kDescEntry;')
    text = edit(text, 'SSLockedRect kRectValue;', 'D3DLOCKED_RECT kRectValue;')
    text = edit(text, 'LockRect(&kRectValue, 0, 0x800)', 'LockRect(&kRectValue, nullptr, D3DLOCK_NOSYSLOCK)')
    text = edit(text, 'unsigned char* pucSrc = kRectValue.pBits;',
                'auto* pucSrc = static_cast<unsigned char*>(kRectValue.pBits);')
    text = edit(text, 'kRectValue.m_cPitchAdjustment', 'kRectValue.Pitch')
    text = edit(text, 'int FUN_00e7bd20(SSFormat* kDesc);\n', '')
    text = edit(text, 'SSFormat kFormatRes;', 'NiPixelFormat kFormatRes;')
    # 008788CC copies all 17 words, even though the getter can return null.
    text = edit(text, 'pkRendererVal->GetFormatSource()->DeallocateSound()',
                '*FnvTexture::BackBufferFormat(pkRendererVal->GetDefaultBackBuffer())')
    text = edit(text, 'FUN_00e7bd20(&kFormatRes)', 'NiD3DTextureData::ConvertPixelFormatToD3DFormat(kFormatRes)')
    text = edit(text, 'SSImage* pkImageNew = new SSImage(Renderer_GetScreenWidth(), Renderer_GetScreenHeight(), &kFormatRes, true, true);',
                '''static_assert(sizeof(NiPixelData) == 0x74);
    static_assert(offsetof(NiPixelData, m_puiWidth) == 0x54);
    static_assert(offsetof(NiPixelData, m_uiPixelStride) == 0x64);
    NiPixelData* pkImageNew = new NiPixelData(Renderer_GetScreenWidth(), Renderer_GetScreenHeight(), kFormatRes, 1, 1);''')
    text = edit(text, 'pkImageNew->NiPixelData_GetWidth(0, 0)', 'pkImageNew->GetWidth(0)', 2)
    text = edit(text, 'pkImageNew->DetailedActorPathHandler_GetCurrentNodeIndex()', 'pkImageNew->m_uiPixelStride', 2)
    return edit(text, 'pkImageNew->NiPixelData_GetPixels(0, 0)', 'pkImageNew->GetPixels(0, 0)', 2)


def direct_formats(text, cube):
    # The PC passes the format of the *persistent* renderer data. The
    # cached surface, source preferences and output have different layouts.
    if cube:
        text = ('#define FNV_LOCAL_FORMAT_ALIAS\n'
                '#include "../gamebryo2.2/corelibs/niconsolerenderer/niconsolepixelformat_pc_types.h"\n'
                '#undef FNV_LOCAL_FORMAT_ALIAS\n'
                '#include "NiPersistentSrcTextureRendererData.h"\n') + text
        text = edit(text, 'extern int __cdecl FUN_00e7bd20(TextureDescription*);\n', '')
        # 00E8AD63: only when the fallback flag is clear.
        call = 'FUN_00e7bd20(description)'
        owner, member, layout, field, record = 'TextureInput', 'direct', 'DirectResource', 'description', 'directResource'
    else:
        text = edit(text, '#include "../../../../include/NiPixelFormat.h"', '''#include "../../../../include/NiPixelFormat.h"
#define FNV_USE_SDK_D3DFORMAT
#include "niconsolepixelformat_pc_types.h"
#undef FNV_USE_SDK_D3DFORMAT
#include "NiPersistentSrcTextureRendererData.h"''')
        text = edit(text, 'int __cdecl FUN_00e7bd20(const SourcePixelFormat*);\n', '')
        # 00E690CD: still queries the existing format after dispatching fallback.
        call = 'FUN_00e7bd20(&reinterpret_cast<ExistingFields*>(existing)->format)'
        owner, member, layout, field, record = 'SourceFields', 'existing', 'ExistingFields', 'format', 'existing'
    checks = f'''static_assert(offsetof({owner}, {member}) == 0x38);
static_assert(offsetof({layout}, {field}) == 0x14);
static_assert(sizeof({layout}::{field}) == sizeof(NiPixelFormat));
static_assert(offsetof(NiPersistentSrcTextureRendererData, m_kPixelFormat) == 0x14);
static_assert(offsetof({layout}, width) == offsetof(NiPersistentSrcTextureRendererData, m_puiWidth));
static_assert(offsetof({layout}, height) == offsetof(NiPersistentSrcTextureRendererData, m_puiHeight));'''
    line = next(line for line in text.splitlines() if call in line)
    indent = line[:len(line) - len(line.lstrip())]
    selector = ('NiD3DTextureData::ConvertPixelFormatToD3DFormat(\n' + indent +
                f'    reinterpret_cast<const NiPersistentSrcTextureRendererData*>({record})->m_kPixelFormat)')
    return edit(text, line, ''.join(indent + c + '\n' for c in checks.splitlines()) + line.replace(call, selector))


def pixel_formats(text, path):
    text = texture_codec(text, path)
    if path == 'src/generated/global_object_initializers.cpp':
        return edit(text, 'GlobalObject_00719c00 g_011df124(g_011df124_arg0, 0);\n', '')
    if path == 'src/generated/global_object_initializers2.cpp':
        return edit(text, 'GlobalObject2_0045cfe0 g_011df0f8(g_011df0f8_arg0, g_011df0f8_arg1);\n', '')
    renderer = 'src/gamebryo2.2/corelibs/niconsolerenderer/'
    if path == 'src/staging/blk_00860000_od.cpp':
        return screenshot_formats(text)
    if path == renderer + 'niconsolepersistentsrctexturerendererdata.cpp':
        return direct_formats(text, False)
    if path == 'src/staging/blk_00e80000_o2.cpp':
        return direct_formats(text, True)
    if path == 'src/fallout_shared/tesdatahandler.cpp':
        return edit(text, 'xDAT_01015890', 'DAT_01015890', 2)
    if path == 'src/staging/blk_00c20000_od.cpp':
        text = edit(text, 'extern char DAT_01015890[];', 'extern const char DAT_01015890[];')
        return edit(text, 'char* prefix = DAT_01202d58 + 8;', 'const char* prefix = DAT_01202d58 + 8;')
    if path == 'src/fallout_shared/tesscriptfunctions.cpp':
        return script_texture_formats(text)
    if path == renderer + 'niconsolepixelformat_pc_types.h':
        # Some consumers include the global D3D9 SDK enum, while other
        # units use the game's _D3DFORMAT and isolate SDK types by namespace.
        text = edit(text, 'typedef _D3DFORMAT D3DFORMAT;',
                    '#ifndef FNV_LOCAL_FORMAT_ALIAS\ntypedef _D3DFORMAT D3DFORMAT;\n#endif')
        text = edit(text, 'static D3DFORMAT __cdecl', 'static _D3DFORMAT __cdecl')
        text = edit(text, 'sizeof(D3DFORMAT)', 'sizeof(_D3DFORMAT)')
        return edit(text, '#include "../../../../include/_D3DFORMAT.h"',
                    '#ifndef FNV_USE_SDK_D3DFORMAT\n#include "../../../../include/_D3DFORMAT.h"\n#endif')
    if path == 'src/bsshader/bsshaderutil.cpp':
        text = edit(text, 'int FUN_00e7bd20(const NiPixelFormat*);\n', '')
        text = edit(text, '#include "../../include/NiPixelFormat.h"', '''#include "../../include/NiPixelFormat.h"
#define FNV_USE_SDK_D3DFORMAT
#include "../gamebryo2.2/corelibs/niconsolerenderer/niconsolepixelformat_pc_types.h"
#undef FNV_USE_SDK_D3DFORMAT''')
        return edit(text, 'FUN_00e7bd20(&format)', 'NiD3DTextureData::ConvertPixelFormatToD3DFormat(format)')
    if path == renderer + 'nid3dshader_depth.h':
        text = block(text, 'enum D3DFORMAT\n', 'class NiPixelFormat;',
                     '#include "niconsolepixelformat_pc_types.h"\n')
        return block(text, 'class NiD3DTextureData\n', 'NiPixelFormat* CreatePixelFormat(', '')
    if path == renderer + 'nid3dshader.cpp':
        return edit(text, 'NiD3DTextureData::ConvertPixelFormatToD3DFormat(pixelFormat);',
                    'NiD3DTextureData::ConvertPixelFormatToD3DFormat(*pixelFormat);')
    if path == renderer + 'niconsolerenderer.cpp':
        text = edit(text, ' static const char* NiXenonRenderer_GetD3DFormatString(_D3DFORMAT);\n', '')
        start, end = '// @fnv 0x00e7a9a0', 'extern "C" void* g_011f4430;'
        names = re.findall(r'return (DAT_\w+);', text[text.index(start):text.index(end, text.index(start))])
        if len(set(names)) != 60 or names[-1] != 'DAT_01015890':
            raise ValueError('Unexpected PC D3D format name table')
        for name in names:
            text = edit(text, f'extern const char {name}[];\n', '')
        text = block(text, start, end, '#include "fnv_d3d_format_name.inl"\n\n')
        text = '#include "niconsolepixelformat_pc_types.h"\n' + text
        text = edit(text, 'int __cdecl FUN_00e7bd20(int kDesc);\n', '')
        text = edit(text, 'FUN_00e7bd20((int)p);', 'NiD3DTextureData::ConvertPixelFormatToD3DFormat(*p);', 20)
        # 00E6EE00 forwards the first argument as the format address.
        text = edit(text, 'FUN_00e7bd20(iFormat);',
                    'NiD3DTextureData::ConvertPixelFormatToD3DFormat(*reinterpret_cast<const NiPixelFormat*>(iFormat));')
    if path == 'src/gamebryo2.2/corelibs/niconsolerenderer/niconsolepixelformat.cpp':
        # 00E7BD20 passes 0, 9 and 3 to the same 00A62190 as the DDS
        # loader. Select the existing const int overload, not the enum copy.
        for component, count in (('RED', 17), ('LUMA', 2), ('ALPHA', 1)):
            text = edit(text, f'kDesc.GetMask(COMP_{component})',
                        f'kDesc.GetMask(static_cast<int>(COMP_{component}))', count)
        return text
    if path == MAIN + 'nidevimageconverter.cpp':
        # PC 00A77920/40/60. Use the same power-of-two predicate as
        # width, and the existing const range check for DXT1 through DXT5.
        text = edit(text, 'NiIsPowerOf2(pkSrc->GetHeight())', 'IsPowerOf2(pkSrc->GetHeight())')
        text = edit(text, '.IsField4InRange()', '.IsCompressed()', 6)
        # Keep the fastcall entry and its integer result; the first argument
        # is the pixel format in ECX and the unused EDX carries no state.
        text = 'int __fastcall IsPalettizedFormat(const NiPixelFormat*, void*);\n' + text
        for name, count in (('kDest', 2), ('kDesiredFmt', 2), ('kDestFmt', 1)):
            text = edit(text, f'const_cast<NiPixelFormat&>({name}).GetPalettized()',
                        f'IsPalettizedFormat(&{name}, nullptr)', count)
        text = edit(text, 'kFormat.GetPalettized()', 'IsPalettizedFormat(&kFormat, nullptr)')
    if path == 'src/staging/blk_00e60000_o2.cpp':
        text = '#include "fnv_d3d_format_name.h"\n' + text
        text = edit(text, 'const char* NiXenonRenderer_GetD3DFormatString(int);\n', '')
        text = edit(text, 'NiXenonRenderer_GetD3DFormatString(kDesc.Format)', 'FnvD3D::FormatName(kDesc.Format)')
        text = ('#define FNV_LOCAL_FORMAT_ALIAS\n'
                '#include "../gamebryo2.2/corelibs/niconsolerenderer/niconsolepixelformat_pc_types.h"\n'
                '#undef FNV_LOCAL_FORMAT_ALIAS\n') + text
        text = edit(text, 'D3DFORMAT GetD3DFormat(const NiPixelFormat* kDesc);\n', '')
        text = edit(text, 'D3DFORMAT eFormat = GetD3DFormat(&m_kPixelFormat);',
                    '''static_assert(offsetof(NiDX9SourceTextureData, m_kPixelFormat) == 0x14);
    D3DFORMAT eFormat = static_cast<D3DFORMAT>(NiD3DTextureData::ConvertPixelFormatToD3DFormat(m_kPixelFormat));''')
        # 00E7C1E0 copies 17 words before stamping the output's renderer
        # hint and extra data. Copy representations, not type-punned objects.
        for suffix in ('210', '2a0', '498', '4e0', '528', '570', '5b8',
                       '600', '648', '690', '6d8', '408', '9f0',
                       '768', '8d0', '960', 'ac8', 'b58', 'd98', 'd08'):
            old = 'DAT_011aa' + suffix
            text = edit(text, f'extern const PixelTemplate {old};\n', '')
            text = edit(text, f'pTemplate = &{old};', f'pTemplate = &FnvPixel::{NAMES[old]};',
                        2 if suffix == '5b8' else 1)
        text = edit(text, '    const PixelTemplate* pTemplate;', '''    static_assert(sizeof(PixelTemplate) == sizeof(NiPixelFormat) && sizeof(PixelTemplate) == 68);
    static_assert(offsetof(PixelTemplate, field0c) == 12 && offsetof(PixelTemplate, field10) == 16);
    const void* pTemplate;''')
        text = edit(text, '    output = *pTemplate;', '    ::memcpy(&output, pTemplate, sizeof(output));')
        return '#include "fnv_pixel_formats.h"\n#include <stddef.h>\n#include <string.h>\n' + text
    if path == MAIN + 'niddsreader.cpp':
        text = dds_bits(text)
    if path == 'include/NiPixelFormat.h':
        return edit(text, '    NiPixelFormat() throw();', '''    NiPixelFormat() throw();
    constexpr NiPixelFormat(Format fmt, unsigned char bpp, NiComponentSpec c0,
                            NiComponentSpec c1, NiComponentSpec c2, NiComponentSpec c3) noexcept
        : m_uiObjectFlags(1), m_ucBitsPerPixel(bpp), unk02(0), m_eFormat(fmt),
          m_eTiling(TILE_NONE), m_uiRendererHint(0xffffffffu), m_uiExtraData(0),
          m_akComponents{c0, c1, c2, c3} {}''')
    if path in (MAIN + 'nidevimageconverter_decls.h', MAIN + 'nifixedstring_facegen.h'):
        text = edit(text, 'struct NiPoint3StartupTable;\nextern NiPoint3StartupTable gNiPoint3StartupSrc;\n', '')
        if path.endswith('converter_decls.h'):
            text = edit(text, '#define SOURCE_FORMAT_RGB reinterpret_cast<const NiPixelFormat&>(gNiPoint3StartupSrc)\n', '')
    elif path not in USERS and path != MAIN + 'nifixedstring.inl':
        return text
    for old, new in NAMES.items():
        if old in text:
            text = text.replace(f'extern const NiPixelFormat {old};\n', '')
            if path == MAIN + 'niddsreader.cpp':
                text = text.replace(f'extern NiPixelFormat {old};\n', '')
            text = re.sub(rf'\b{old}\b', 'FnvPixel::' + new, text)
    return ('#include "fnv_pixel_formats.h"\n' if path in USERS else '') + text
