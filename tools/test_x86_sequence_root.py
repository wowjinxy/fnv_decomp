"""Keep A32C70's three object pointers distinct through the full Win32 method."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_controller_targets import ANIM


def run():
    seq = source(ANIM + 'nicontrollersequence.cpp')
    check('sequence_root', '\n'.join([r'''
#include <cassert>
#include <cstring>
#include "NiPointer.h"
struct NiGlobalStringTable { static constexpr char* ms_pcEmptyString = nullptr; };
struct NiFixedString { const char* m_kHandle; };
struct NiInterpController { static constexpr unsigned short INVALID_INDEX = 0xffff; };
struct NiBlendInterpolator { static constexpr int ms_RTTI = 1; };
struct NiObject { void* DynamicCast(const int*) { assert(false); return nullptr; } };
struct NiAVObject {
    int calls = 0;
    virtual void SetSelectiveUpdateFlags(bool& selective, bool transforms, bool& rigid) {
        assert(transforms && rigid);
        selective = true;
        rigid = false;
        ++calls;
    }
};
struct NiAVObjectPalette {
    int lookups = 0;
    NiAVObject result;
    virtual NiAVObject* FindAVObject(const NiFixedString& name) {
        ++lookups;
        assert(!std::strcmp(name.m_kHandle, "root"));
        return &result;
    }
};
''', seq[seq.index('struct BindObj;'):seq.index('// Resolves interpolators, objects, and controllers')],
        r'''
void BindObj::NiObjectNET_RemoveController(BindCtrl*) { assert(false); }
void BindCtrl::FUN_00a67260(BindCtrl*) { assert(false); }
void CtrlPtr::FUN_0066b0d0(BindCtrl*) { assert(false); }
struct NiControllerSequence {
    BindOwner* m_pkOwnerManager;
    NiFixedString m_kAccumulationRootName;
    NiAVObject* m_pkAccumulationRoot;
    NiAVObject* passed = nullptr;
    unsigned m_uiNumControlledBlocks = 0;
    BindItem* m_pInterpArray = nullptr;
    BindTag* m_pkIDTags = nullptr;
    bool m_bHasAnimNotes = false, added = false;
    bool StoreTargets(NiAVObject*);
    bool ResolveTransformInterpolators(NiAVObject* root, NiAVObjectPalette* palette, int count) {
        assert(palette == m_pkOwnerManager->palette && count == 0);
        passed = root;
        return added;
    }
};
''', method(seq, 'bool NiControllerSequence::StoreTargets('),
        r'''
int main() {
    NiAVObject root, target;
    NiAVObjectPalette palette;
    BindOwner owner{};
    owner.target = reinterpret_cast<BindObj*>(&target);
    owner.palette = &palette;
    NiControllerSequence seq{&owner, {"root"}, nullptr};
    assert(seq.StoreTargets(&root) && seq.passed == &root && seq.m_pkAccumulationRoot == &palette.result);
    assert(palette.lookups == 1 && !target.calls && !root.calls);
    seq.added = true;
    seq.m_kAccumulationRootName.m_kHandle = nullptr;
    assert(seq.StoreTargets(&root) && seq.passed == &root);
    assert(palette.lookups == 1 && target.calls == 1 && !root.calls);
    assert(seq.StoreTargets(nullptr) && !seq.passed && target.calls == 2);
}
''']))


if __name__ == '__main__':
    run()
