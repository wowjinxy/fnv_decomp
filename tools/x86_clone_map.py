"""Win32: distinguish the destination table from the processed-object table."""
from x86_doors import block, edit

CORE = 'src/gamebryo2.2/corelibs/'
MAIN = CORE + 'nimain/'
STAGE = 'src/staging/blk_'

# Calls of 00A5D450. Keep the source/destination identity at shared properties.
OBJECT = {
    'src/fallout_shared/bgsprimitive.cpp': (
        'NiObject::CopyMembersStream((unsigned int)pDest, pArg);',
        'NiObject::CopyMemberData(pDest, *static_cast<CloningProcess*>(pArg));'),
    CORE + 'nianimation/nibsplinebasisdata.cpp': (
        'pkThis->CreateVertexBufferSet(pResult, cloning);',
        'pkThis->NiObject::CopyMemberData(pResult, cloning);'),
    CORE + 'niconsolerenderer/niconsolepersistentsrctexturerendererdata_od_variant_ob1_variant.cpp': (
        'CopyMembersStream((unsigned int)pkDest, (void*)kCloning);',
        'NiObject::CopyMemberData(pkDest, *reinterpret_cast<CloningProcess*>(kCloning));'),
    MAIN + 'nimaterialproperty.cpp': (
        'pThis->NiObject::CopyMembersStream(pThis, &kCloning);',
        'pThis->NiObject::CopyMemberData(pThis, kCloning);'),
    MAIN + 'nistencilproperty_o2_variant.cpp': (
        '((NiObject*)this)->CopyMembersStream((NiObject*)this, (void*)&kCloning);',
        'NiObject::CopyMemberData(this, kCloning);'),
    CORE + 'niparticle/nipsysdata_o2_variant.cpp': (
        'NiObject::CopyMembersStream(pkDest, (void*)&kCloning);',
        'NiObject::CopyMemberData(pkDest, kCloning);'),
    **dict.fromkeys((MAIN + 'niscreentexture.cpp', MAIN + 'nitimecontroller.cpp',
                     CORE + 'niparticle/nipsysmodifier.cpp'),
                    ('NiObject::CreateVertexBufferSet(', 'NiObject::CopyMemberData(')),
}

EXTRA = {
    MAIN + 'nifloatextradata.cpp': ('pkObject, kCloning', 'pkObject, static_cast<CloningProcess*>(kCloning)'),
    MAIN + 'niintegerextradata.cpp': ('result, reinterpret_cast<void*>(argument)',
                                      'result, reinterpret_cast<CloningProcess*>(argument)'),
    MAIN + 'niintegersextradata_o2_variant.cpp': ('pDest, pCloning', 'pDest, static_cast<CloningProcess*>(pCloning)'),
    MAIN + 'niswitchstringextradata.cpp': ('pDest, kCloning', 'pDest, static_cast<CloningProcess*>(kCloning)'),
}


def clone_map(text, path):
    if path in OBJECT:
        return edit(text, *OBJECT[path])
    if path in EXTRA:
        return edit(text, *(f'CopyMembers_00a7b330({args});' for args in EXTRA[path]))
    if path == STAGE + '00a40000_o2.cpp':
        text = edit(text, 'CopyMembersStream((unsigned int)dst, proc);',
                    'NiObject::CopyMemberData(dst, *proc);')
        return block(text, '// @fnv 0x00a5d450', '// @fnv 0x00a5d610', '')
    if path == MAIN + 'niextradata.cpp':
        return block(text, '// @fnv 0x00a7b330', 'inline void* __cdecl operator new(size_t, void* p)', '')
    if path == STAGE + '00c60000_od.cpp':
        text = edit(text, 'CopyMembers_00a7b330(a, b);',
                    'CopyMembers_00a7b330(a, static_cast<CloningProcess*>(b));')
        return edit(text, 'CopyMembers_00a7b330((void*)pTarget, (void*)cc);',
                    'CopyMembers_00a7b330((void*)pTarget, reinterpret_cast<CloningProcess*>(cc));')
    if path in (CORE + 'nianimation/nilookatinterpolator.cpp', MAIN + 'nivectorextradata.cpp'):
        return edit(text, 'struct CloningProcess\n{', 'class CloningProcess\n{\npublic:')
    if path == MAIN + 'nitexturingproperty.cpp':
        text = edit(text, 'struct CloningProcess\n{', 'class CloningProcess\n{\npublic:')
        text = block(text, 'struct TexturingPropertyCopyOperation', '// @fnv 0x00a6c610',
                     'namespace fnv_00a6bb00 {\n'
                     'struct CloneProc;\n'
                     'void __fastcall CopyTexturingProperty(NiTexturingProperty*, int, NiTexturingProperty*, CloneProc&);\n'
                     '}\n')
        text = edit(text, 'reinterpret_cast<TexturingPropertyCopyOperation*>(self)->CloneTo(p, pCloningProcess);',
                    'fnv_00a6bb00::CopyTexturingProperty(self, 0, p, '
                    '*reinterpret_cast<fnv_00a6bb00::CloneProc*>(pCloningProcess));')
        return edit(text, 'self->CopyMembersStream(self, pCloningProcess);',
                    'self->NiObject::CopyMemberData(self, *pCloningProcess);')
    return text
