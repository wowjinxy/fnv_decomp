"""Win32: distinguish borrowed navmeshes from owned handles and biped views."""
from x86_doors import block, edit


def startup_accessors(text, path):
    if path == 'src/fallout_shared/modelloader.cpp':
        # 00480DB0 is implemented here already. Both non-const signatures
        # pass a form, not a pointer to its embedded biped subobject.
        return edit(text, '// @fnv 0x00448bf0', '''TESBipedModelForm* TESBipedModelForm::GetFormAsBipedModel(TESForm* form)
{
    return GetFormAsBipedModel(static_cast<const TESForm*>(form));
}

TESBipedModelForm* TESBipedModelForm::GetFormAsBipedModel(TESBoundObject* form)
{
    return GetFormAsBipedModel(static_cast<const TESForm*>(form));
}

// @fnv 0x00448bf0''')
    if path == 'include/NavMeshInfo.h':
        return edit(text, '    bool NavMeshInfo_GetDisabled() const;',
                    '    bool NavMeshInfo_GetDisabled() const;\n    bool BorrowNavMesh(NavMesh** out) const;')
    if path == 'src/fallout_shared/pathfinding/navmesh.cpp':
        text = edit(text, 'bool __fastcall NavMeshInfo_GetDisabled(const NavMeshInfo* apNavMeshInfo)\n'
                    '{\n    return (apNavMeshInfo->uiFlags & 0x10) != 0;\n}',
                    '''static_assert(sizeof(NavMeshInfo) == 0x5C && offsetof(NavMeshInfo, uiFlags) == 8);
static_assert(offsetof(NavMeshInfo, pNavMesh) == 0x54);
bool NavMeshInfo::NavMeshInfo_GetDisabled() const
{
    return (uiFlags & 0x10) != 0;
}''')
        text = block(text, 'struct NavMeshInfoProxy\n', 'struct FUN_00844160_shell\n',
                     '''// 0068F2E0 clears the raw output on failure. 0069AD00 has
// separate ref-counted semantics and does not perform that clear.
bool NavMeshInfo::BorrowNavMesh(NavMesh** out) const
{
    if (NavMeshInfo_GetDisabled())
    {
        *out = nullptr;
        return false;
    }
    *out = pNavMesh;
    return pNavMesh != nullptr;
}

''')
        text = block(text, 'struct ProxyX\n', 'struct EInfoX\n', '')
        text = edit(text, '    ProxyX* portal;', '    const NavMeshInfo* portal;')
        text = edit(text, 'pEdgeInfo->portal->NavMeshInfo_GetNavMesh_0((void**)&pMesh)',
                    'pEdgeInfo->portal->BorrowNavMesh(&pMesh)')
        return edit(text, 'reinterpret_cast<const void*>(pE->portal) == this->GetNavMeshInfo_0068efb0()',
                    'pE->portal == this->GetNavMeshInfo_0068efb0()')
    return text
