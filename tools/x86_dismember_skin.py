"""BSDismemberSkinInstance loader, distinct from NiSkinInstance (01069A84)."""
from x86_doors import block, edit
from x86_scene_defaults import SDM
from x86_skin_bones import DECAL, DISMEMBER


def dismember_skin(text, path):
    if path == SDM:
        text = edit(text, 'void __cdecl BSDismemberSkinInstance_CreateObject();',
                    'NiObject* __cdecl BSDismemberSkinInstance_CreateObject();')
        return edit(text, 'FUN_00a64900("BSDismemberSkinInstance", BSDismemberSkinInstance_CreateObject);',
                    'NiStream::RegisterObjectLoader("BSDismemberSkinInstance", BSDismemberSkinInstance_CreateObject);')
    if path == 'include/BSDismemberSkinInstance.h':
        text = edit(text, 'class ObjC;\nclass Entry4;\n', '')
        return block(text, '    BSDismemberSkinInstance(NiSkinData*', '    static const NiRTTI ms_kRTTI;', '''    BSDismemberSkinInstance();
    BSDismemberSkinInstance(NiSkinData*, NiObject*, NiAVObject**, Partition*, unsigned);
    ~BSDismemberSkinInstance() override;
    const NiRTTI* GetRTTI() const override;
    NiObject* MakeClone(CloningProcess&) override;
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
    void GetViewerStrings(NiViewerStringsArray*) override;
    Partition* GetField38();

''')
    if path == DISMEMBER:
        tags = [line.split()[2] for line in text.splitlines() if line.startswith('// @fnv ')]
        if tags != ['0x00a6c8a0', '0x00a6c720', '0x00a6c7c0', '0x00a6c900', '0x00a6cac0', '0x00a6c9c0']:
            raise ValueError('Review dismember skin methods')
        return '#define FNV64_NIPOINTER_INLINE_BODIES\n#include "fnv_win32_dismember_skin.inl"\n'
    if path == DECAL:
        text = block(text, 'struct GlobalObjectO2_00a7b610\n', 'struct FUN_00685e60_shell', '')
        text = block(text, 'extern int DAT_01069a84;', 'struct Flt\n', '')
        text = block(text, 'struct SpawnBase\n', 'struct A8660Skin;', '')
        text = edit(text, 'extern GlobalObjectO2_00a7b610 g_011f49d8;\n', '', 2)
        text = edit(text, 'unsigned char __cdecl NiObject_IsExactKindOf(GlobalObjectO2_00a7b610* g, void* p);', '')
        text = edit(text, 'bool __cdecl NiObject_IsExactKindOf(GlobalObjectO2_00a7b610*, DSkin*);', '')
        # 683C6B / 685F5C use 45BAD0: null check, then slot 2 identity.
        for local in ('skinInstLocalAA', 'skin_1'):
            text = edit(text, f'NiObject_IsExactKindOf(&g_011f49d8, {local})',
                        f'{local} && reinterpret_cast<NiObject*>({local})->GetRTTI() == &BSDismemberSkinInstance::ms_kRTTI')
        text = block(text, 'struct Entry4\n', 'struct Ctrl150', 'using Entry4 = BSDismemberSkinInstance::Partition;\n')
        # 687F3C / 687F6F read the data and count. 688167 reads the
        # root at +10, not a thread. Leave ObjC's unresolved ctor visible.
        text = edit(text, '    int TESMain_GetThread();\n', '')
        text = edit(text, 'count->FUN_005585e0()->FUN_008041a0()',
                    'reinterpret_cast<NiSkinInstance*>(count)->GetSkinData()->GetBoneCount()')
        text = edit(text, 'count->FUN_005585e0()->GetOffsetC(apVertices)',
                    'reinterpret_cast<SkinDataX*>(reinterpret_cast<NiSkinInstance*>(count)->GetSkinData())->GetOffsetC(apVertices)')
        text = block(text, '    int* s;\n    s = count->FUN_00825c00();', '    int skin;', '''    auto** s = reinterpret_cast<NiSkinInstance*>(count)->GetBones();
    auto** partList = new NiAVObject*[objD];
    for (long i = 0; i < objD; ++i)
        partList[i] = s[i];
''')
        text = edit(text, 'new BSDismemberSkinInstance(textObj, count->TESMain_GetThread(), partList, kIter, skin);',
                    '''new BSDismemberSkinInstance(
        reinterpret_cast<NiSkinData*>(textObj), reinterpret_cast<NiSkinInstance*>(count)->m_pRootParent,
        partList, kIter, skin);''')
        return '#include "NiSkinData.h"\n' + text
    return text
