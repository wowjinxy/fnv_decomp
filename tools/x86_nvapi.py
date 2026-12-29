"""Use typed, optional driver queries at the sole PC NVAPI call site."""
from x86_doors import block, edit


def nvidia_probe(text, path):
    if path == 'src/fallout_shared/renderer.cpp':
        text = edit(text, '#include "fnv_d3d9_device.h"',
                    '#include "fnv_d3d9_device.h"\n#include "fnv_win32_nvapi.h"')
        text = block(text, 'int __cdecl FUN_009fea2a();', 'typedef int(__cdecl* Fn0)();', '')
        return block(text, '        DriverVersion driverVersionV52;', '    }\n    else if (::BSRenderState_GetGPUVendor() == 3)',
                     '''        if (FnvStartup::Nv::ClearTargets(device.api))
        {
            DAT_011f9440 = 1;
            DAT_011f9181 = 0;
        }
''')
    if path == 'src/staging/blk_009e0000_o2.cpp':
        # These two no-argument forwards and their unavailable result belong
        # to the same import table. Neither forward has any other PC caller.
        return block(text, 'extern int DAT_011a6224;', 'namespace fnv_009f9cd0 {', '')
    return text
