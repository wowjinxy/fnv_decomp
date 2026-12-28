"""Check the Win32 borrowed bone pointers apart from scene initialization."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_skin_bones import ACTOR, BIPED, FACE, SKIN


def run():
    for path, count, writes in [(ACTOR, 1, 0), (BIPED, 2, 3), (FACE, 1, 1)]:
        text = source(path)
        assert text.count('->GetSkinData()->GetBoneCount()') == count
        assert text.count('->GetBones()') == count
        assert text.count('->SetBone(') == writes
    skin = source(SKIN)
    check('skin_bones', '\n'.join([
        LAYOUT,
        definition(skin, 'NiSkinData* NiSkinInstance::GetSkinData()'),
        definition(skin, 'unsigned int NiSkinData::GetBoneCount()'),
        definition(skin, 'NiAVObject** NiSkinInstance::GetBones()'),
        definition(source(BIPED), 'void NiSkinInstance::SetBone('),
        TEST,
    ]))


LAYOUT = r'''
#include <cassert>
#include <cstddef>
struct NiObject { unsigned table, refs; };
struct NiAVObject : NiObject {};
struct NiSkinData : NiObject {
    unsigned words[15];
    unsigned m_uiBoneCount;
    unsigned GetBoneCount();
};
struct NiSkinInstance : NiObject {
    struct { NiObject* m_pObject; } m_pSkinData;
    NiObject *partition, *root;
    NiAVObject** m_ppBones;
    NiSkinData* GetSkinData();
    NiAVObject** GetBones();
    void SetBone(unsigned index, NiAVObject* bone);
};
static_assert(offsetof(NiSkinData, m_uiBoneCount) == 0x44);
static_assert(offsetof(NiSkinInstance, m_ppBones) == 0x14);
'''

TEST = r'''
int main() {
    NiSkinInstance skin{};
    NiSkinData data{};
    NiAVObject first{}, last{};
    NiAVObject* bones[] = {&first, &first, &last};
    assert(!skin.GetSkinData() && !skin.GetBones());
    skin.m_pSkinData.m_pObject = &data;
    skin.partition = &first;
    skin.root = &last;
    skin.m_ppBones = bones;
    first.refs = 7; last.refs = 8; data.refs = 9;
    data.m_uiBoneCount = 0xfedcba98;
    assert(skin.GetSkinData() == &data && skin.GetSkinData()->GetBoneCount() == 0xfedcba98);
    assert(skin.GetBones() == bones);
    skin.SetBone(1, &last);
    assert(bones[0] == &first && bones[1] == &last && bones[2] == &last);
    skin.SetBone(1, nullptr);
    assert(bones[0] == &first && !bones[1] && bones[2] == &last);
    assert(skin.partition == &first && skin.root == &last && skin.GetBones() == bones);
    assert(first.refs == 7 && last.refs == 8 && data.refs == 9);
}
'''

if __name__ == '__main__':
    run()
