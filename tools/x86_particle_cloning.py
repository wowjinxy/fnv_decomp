"""Win32 particle remaps all share the object-pointer lookup at A53C30."""
from x86_doors import block, edit
from x86_particle_loaders import PARTICLE

_HEADER = '#include "fnv_win32_particle_cloning.h"\n'
_REMAP = {PARTICLE + 'nipsys' + stem + '.cpp' for stem in (
    'agedeathmodifier', 'bombmodifier', 'volumeemitter', 'vortexfieldmodifier')}


def particle_cloning(text, path):
    if path == PARTICLE + 'nipsysmodifier_decls.h':
        return block(text, 'class CloningProcess\n{', 'template <class T> inline void NiBinaryStreamLoad', _HEADER)
    if path == PARTICLE + 'niparticlesystem.cpp':
        text = block(text, 'struct S_00c1b060_Cloning;', '// Calls the base clone handler', _HEADER)
        text = edit(text, '    S_00c1b060_Cloning* pkCloning = (S_00c1b060_Cloning*)&cloning;\n', '')
        text = edit(text, 'pkCloning->m_pCloneMap->GetAt((NiObject*)this, pkClone);',
                    'cloning.m_pCloneMap->GetAt(this, pkClone);')
        return edit(text, 'ProcessClone(*(CloningProcess*)pkCloning);', 'ProcessClone(cloning);', 2)
    if path not in _REMAP:
        return text
    begin = text.index('struct CloningProcess\n{')
    end = text.index('\n};', begin) + 3
    text = edit(text, text[begin:end], _HEADER)
    if path.endswith('nipsysvolumeemitter.cpp'):
        text = edit(text, 'class ShaderBufferRecord;', '#include "NiAVObject.h"')
        text = edit(text, '''((NiTStringPointerMap<ShaderBufferRecord*>*)kCloning.m_pCloneMap)
        ->GetAt((const char*)this, (ShaderBufferRecord*&)pkClone)''', 'kCloning.m_pCloneMap->GetAt(this, pkClone)')
        text = edit(text, '''((NiTStringPointerMap<ShaderBufferRecord*>*)kCloning.m_pCloneMap)
                ->GetAt((const char*)m_pkEmitterObj, (ShaderBufferRecord*&)pkClone)''',
                    'kCloning.m_pCloneMap->GetAt(m_pkEmitterObj, pkClone)')
    if path.endswith('nipsysbombmodifier.cpp'):
        text = edit(text, '(void*&)pkClone', 'pkClone', 2)
    if path.endswith('nipsysvortexfieldmodifier.cpp'):
        text = edit(text, '((NiTPointerMap<NiObject*, NiObject*>*)aCloneProcess.m_pCloneMap)',
                    'aCloneProcess.m_pCloneMap', 2)
    return text
