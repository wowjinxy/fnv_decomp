"""PC C28B20: native position modifier, distinct from the provisional layout class."""
from x86_doors import block, edit
from x86_particle_float import PARTICLE, STAGE, check_methods


def particle_position(text, path):
    if path == STAGE:
        return block(text, 'namespace fnv_00c28b20 {', 'namespace fnv_00c2a050 {', '')
    if path == PARTICLE + 'nipsyspositionmodifier.cpp':
        check_methods(text, 'c31720 c28b90 c28ba0 c28cb0 c28bc0 c28c60 c28b50 c28b80 c28b70')
        return '#include "nipsysdata_types_NiParticleInfo.h"\n#include "fnv_win32_particle_position.inl"\n'
    if path == PARTICLE + 'nipsysmodifier.cpp':
        # The shared default constructor already uses the PC 0109B220 sentinel.
        return block(text, '        if (pcName != EmptyFS.m_kHandle)', '        pkDest->m_kName.m_kHandle = pcName;', '''        NiGlobalStringTable::IncRefCount(pcName);
        NiGlobalStringTable::DecRefCount(pkDest->m_kName.m_kHandle);
''')
    if path == PARTICLE + 'nipsysmodifier_decls.h':
        return edit(text, 'extern NiFixedString EmptyFS;\n', '')
    return text
