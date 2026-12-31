"""Check the Win32 borrowed bone pointers apart from scene initialization."""
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_skin_bones import ACTOR, BIPED, DECAL, FACE, FACE_MODEL, SKIN


def run():
    for path, count, writes in [(ACTOR, 1, 0), (BIPED, 2, 3), (FACE, 1, 1)]:
        text = source(path)
        assert text.count('->GetSkinData()->GetBoneCount()') == count
        assert text.count('->GetBones()') == count
        assert text.count('->SetBone(') == writes
    skin = source(SKIN)
    for path, reads, writes in [(BIPED, 2, 1), (DECAL, 0, 2), (FACE, 2, 1), (FACE_MODEL, 2, 1)]:
        text = source(path)
        assert text.count('->GetSkinPartition()') == reads
        assert text.count('->SetSkinPartition(') == writes
    pointer = source(SKIN.replace('.cpp', '_decls.h'))
    check('skin_partition', '\n'.join([
        PARTITION,
        definition(pointer, 'template <class T> __forceinline NiPointer<T>& NiPointer<T>::operator='),
        definition(skin, 'NiSkinPartition* NiSkinInstance::GetSkinPartition()'),
        definition(skin, 'void NiSkinInstance::SetSkinPartition('),
        REPLACE,
    ]))
    check('skin_bones', '\n'.join([
        LAYOUT,
        definition(skin, 'NiSkinData* NiSkinInstance::GetSkinData()'),
        definition(skin, 'unsigned int NiSkinData::GetBoneCount()'),
        definition(skin, 'NiAVObject** NiSkinInstance::GetBones()'),
        definition(source(BIPED), 'void NiSkinInstance::SetBone('),
        TEST,
    ]))

    check('skin_handoff', '\n'.join([
        HANDOFF,
        definition(pointer, 'template <class T> __forceinline NiPointer<T>& NiPointer<T>::operator='),
        definition(skin, 'void NiSkinInstance::PostLinkObject('),
        '#include "fnv_win32_skin_clone_check.inl"',
        TRANSFER,
    ]))


HANDOFF = r'''
#include <cassert>
#include <cstddef>
struct NiStream { unsigned m_uiNifFileVersion; };
struct NiObject {
    unsigned table = 0, m_uiRefCount = 0;
    void DeleteThis() { assert(false); }
};
long FnvWin32InterlockedIncrement(volatile long* refs) { return ++*refs; }
long FnvWin32InterlockedDecrement(volatile long* refs) { return --*refs; }
template<class T> struct NiPointer {
    T* m_pObject = nullptr;
    NiPointer& operator=(T*);
};
template<class K, class V> struct NiTPointerMap {
    K match, calls[3];
    unsigned n = 0;
    bool GetAt(K key, V& value) {
        assert(n < 3);
        calls[n++] = key;
        if (key != match) return false;
        value = nullptr;
        return true;
    }
};
struct CloningProcess { NiTPointerMap<NiObject*,NiObject*>* map; };
struct NiSkinData : NiObject {
    NiPointer<NiObject> m_spPartition;
    char transformAndBones[0x38];
    unsigned m_uiBoneCount;
};
struct NiSkinInstance : NiObject {
    NiPointer<NiObject> m_pSkinData, m_pkSkinMeshPartition;
    NiObject* m_pRootParent;
    NiObject** m_ppBones;
    unsigned rendererCache[7];
    void PostLinkObject(NiStream&);
    bool IsCloneable(CloningProcess&);
};
static_assert(offsetof(NiSkinData, m_uiBoneCount) == 0x44 && sizeof(NiSkinInstance) == 0x34);
'''

TRANSFER = r'''
int main() {
    NiObject root, first, last, partition, unrelated;
    NiObject* bones[] = {&first, &last};
    NiSkinData data{};
    NiSkinInstance instance{};
    NiStream old{0x0a010064}, modern{0x0a010065};
    instance.PostLinkObject(old);
    data.m_uiBoneCount = 2;
    data.m_spPartition = &partition;
    instance.m_pSkinData = &data;
    instance.m_pRootParent = &root;
    instance.m_ppBones = bones;
    instance.PostLinkObject(modern);
    assert(partition.m_uiRefCount == 1 && !instance.m_pkSkinMeshPartition.m_pObject);
    instance.PostLinkObject(old);
    assert(partition.m_uiRefCount == 1 && !data.m_spPartition.m_pObject);
    assert(instance.m_pkSkinMeshPartition.m_pObject == &partition);
    NiTPointerMap<NiObject*,NiObject*> map{&root};
    CloningProcess context{&map};
    assert(instance.IsCloneable(context) && map.n == 1 && map.calls[0] == &root);
    map = {&last};
    assert(instance.IsCloneable(context) && map.n == 3);
    assert(map.calls[0] == &root && map.calls[1] == &first && map.calls[2] == &last);
    map = {&unrelated};
    assert(!instance.IsCloneable(context) && map.n == 3);
    assert(!root.m_uiRefCount && !first.m_uiRefCount && !last.m_uiRefCount);
}
'''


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

PARTITION = r'''
#include <cassert>
#include <cstddef>
struct NiObject {
    unsigned table, m_uiRefCount;
    void DeleteThis();
};
template<class T> struct NiPointer {
    T* m_pObject;
    NiPointer& operator=(T*);
};
struct NiSkinPartition : NiObject {};
struct NiSkinInstance : NiObject {
    NiObject* data;
    NiPointer<NiObject> m_pkSkinMeshPartition;
    NiObject* parent;
    NiSkinPartition* GetSkinPartition();
    void SetSkinPartition(NiSkinPartition*);
};
static_assert(offsetof(NiSkinInstance, m_pkSkinMeshPartition) == 12);
static NiSkinInstance skin{};
static unsigned sequence;
static void record(volatile long* refs, unsigned event) {
    assert(refs == (volatile long*)&skin.GetSkinPartition()->m_uiRefCount);
    sequence = sequence * 10 + event;
}
long FnvWin32InterlockedIncrement(volatile long* refs) { record(refs, 1); return ++*refs; }
long FnvWin32InterlockedDecrement(volatile long* refs) { record(refs, 2); return --*refs; }
void NiObject::DeleteThis() {
    assert(this == skin.GetSkinPartition() && !m_uiRefCount);
    sequence = sequence * 10 + 3;
}
'''

REPLACE = r'''
int main() {
    NiSkinPartition old{}, next{};
    NiObject other{};
    skin.data = skin.parent = &other;
    next.m_uiRefCount = 8;
    assert(!skin.GetSkinPartition());
    skin.SetSkinPartition(&old);
    skin.SetSkinPartition(&old);
    assert(skin.GetSkinPartition() == &old && old.m_uiRefCount == 1 && sequence == 1);
    skin.SetSkinPartition(&next);
    assert(sequence == 1231 && !old.m_uiRefCount && next.m_uiRefCount == 9);
    skin.SetSkinPartition(nullptr);
    skin.SetSkinPartition(nullptr);
    assert(sequence == 12312 && next.m_uiRefCount == 8 && !skin.GetSkinPartition());
    assert(skin.data == &other && skin.parent == &other);
}
'''

if __name__ == '__main__':
    run()
