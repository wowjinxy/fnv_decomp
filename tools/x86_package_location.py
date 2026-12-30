"""Use the native package location descriptor and real mobile/process slots."""
from x86_doors import block


def package_location(s, path):
    if path != 'src/fallout_shared/package.cpp':
        return s
    # Each removed local view declares just one routine. Position returns
    # NiPoint3 through a hidden pointer; world and cell return pointers.
    s = block(s, 'namespace fnv_00675a50 {', 'class BGSSaveFormBuffer;\nnamespace fnv_00676140 {',
              '#include "../../include/TESWorldSpace.h"\n#include "fnv_win32_package_location.inl"\n\n')
    s = block(s, 'class xPt3\n{', 'namespace fnv_006780e0 {', '')
    return block(s, 'namespace fnv_00675c20 {', 'namespace fnv_00679340 {', '')
