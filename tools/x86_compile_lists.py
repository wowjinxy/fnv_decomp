"""Win32 CompileFiles: typed simple list traversal, separate from TESObjectList."""
import re

from x86_doors import edit


def compile_lists(s, relative):
    if relative != 'src/fallout_shared/tesdatahandler.cpp':
        return s
    s = edit(s, '''struct LC3_Node : public TESFormList
{
    void** _ref_006815c0();
    bool _ref_008256d0();
    void _ref_00905330(void**);
    void _ref_0063f7b0();
};
struct LC3_VBase
{
    virtual ~LC3_VBase();
};
struct LC3_RegionList : public LC3_VBase, public LC3_Node
{
};
''', '')
    s = edit(s, '    LC3_RegionList* preglist;\n', '')
    start = s.index('bool TESDataHandler::CompileFiles(bool abDownloadedContentOnly)')
    end = s.index('\n}', start)
    body = s[start:end]
    # 004639D9..00464C7B: these 43 getters already return BSSimpleList<T*>*.
    # 006815C0 returns T*&; 00726070 reads next, not an owning list's head.
    # Retain each loop's original null-item branch and virtual InitItem call.
    walks = re.findall(r'^    (\w+) = \(LC3_Node\*\)(Get\w+List)\(\);$', body, re.M)
    if len(walks) != 43 or len(set(walks)) != 43:
        raise ValueError('Unexpected CompileFiles form list walks')
    for node, getter in walks:
        body = edit(body, f'    LC3_Node* {node};\n', '')
        body = edit(body, f'    {node} = (LC3_Node*){getter}();',
                    f'    auto* {node} = {getter}();')
        body = edit(body, f'(TESForm*)*{node}->_ref_006815c0()', f'(TESForm*){node}->GetItem()')
        body = edit(body, f'    {node} = (LC3_Node*){node}->GetFirst();',
                    f'    {node} = {node}->GetNext();')
    if 'LC3_Node' in body or body.count('pObjectList->GetFirst()') != 2:
        raise ValueError('Unexpected CompileFiles object list ownership')
    return s[:start] + body + s[end:]
