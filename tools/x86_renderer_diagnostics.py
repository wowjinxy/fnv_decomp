"""Separate PC renderer diagnostics and body hooks folded to A29680."""
from x86_doors import edit

RENDERER = 'src/gamebryo2.2/corelibs/niconsolerenderer/'
PRINTS = {
    'niconsoleibmanager.cpp': 3,
    'niconsolerenderer.cpp': 4,
    'niconsolerenderstate.cpp': 4,
    'nid3dshader.cpp': 2,
    'nid3dshaderfactory.cpp': 1,
    'nid3dshaderinterface.cpp': 1,
}
OLD = 'NiD3DDefaultShader::SetShaderName'


def renderer_diagnostics(text, path):
    if path == 'include/bhkRigidBody.h':
        key = '    virtual void SetPosition(const NiPoint3&);'
        return edit(text, key, '    void PositionUpdateHook();\n' + key)
    if path == 'src/bshavok/bhkrigidbody.h':
        # C8D170 and C8D1A0 keep this in ECX and push no arguments for
        # either hook. No data is read or written by the PC target.
        text = edit(text, '((void(__thiscall*)(bhkRigidBody*))' + OLD + ')(this);',
                    'PositionUpdateHook();', 4)
        marker = '// @fnv 0x00c8d170'
        return edit(text, marker, '''// PC A29680: ret (also folded with unrelated diagnostics).
__declspec(noinline) void bhkRigidBody::PositionUpdateHook() {}

''' + marker)
    if not path.startswith(RENDERER):
        return text
    unit = path[len(RENDERER):]
    if unit not in PRINTS:
        return text
    if text.count(OLD) != PRINTS[unit]:
        raise ValueError(f'Unexpected renderer diagnostic calls in {path}')
    if unit == 'niconsolerenderer.cpp':
        text = edit(text, 'typedef void (__cdecl *CopyMsgFn)(const char*, ...);\n', '')
        text = edit(text, '((CopyMsgFn)&' + OLD + ')', OLD, 3)
    if unit == 'nid3dshader.cpp':
        text = edit(text, '((void(__cdecl*)(const char*, ...)) & ' + OLD + ')', OLD, 2)
    return '#include "fnv_win32_renderer_diagnostics.h"\n' + text.replace(OLD, 'FnvDX9::Diagnostic')
