"""Exercise Win32 manager streaming with the production slots, name map and binary transfers."""
from test_x86_actor_stop import ROOT, method, source
from test_x86_pair_map import check
from x86_controller_containers import MANAGER


def run():
    unit = source(MANAGER)
    binary = (ROOT / 'tools/x64/fnv_native_binary_stream.inl').read_text()
    refs = unit[unit.index('inline void AcquireSequenceReference('):
                unit.index('#include "fnv_win32_controller_containers.inl"')]
    code = '\n'.join([r'''
#include <cassert>
#include <intrin.h>
#include <cctype>
#include "MemoryManagerGlobals.h"
#include "fnv_native_pointer_pool.inl"
#include "NiPointer.h"
#include "NiMemObject.h"
#include "NiBinaryStream.h"
#define FnvWin32InterlockedIncrement _InterlockedIncrement
#define FnvWin32InterlockedDecrement _InterlockedDecrement
#include "NiFixedString.h"
char* NiGlobalStringTable::ms_pcEmptyString = nullptr;
''', binary[binary.index('NiBinaryStream::NiBinaryStream()'):binary.index('void NiBinaryStream::Seek(int offset')],
        method(binary, 'unsigned NiBinaryStream::BinaryRead(void* data, unsigned bytes, unsigned*'),
        method(binary, 'unsigned NiBinaryStream::BinaryWrite(const void* data, unsigned bytes, unsigned*'),
        method(source('src/unmapped/nitlargearray.cpp'), 'inline NiFixedString& NiFixedString::operator='),
        r'''
struct NiControllerManager;
struct NiRefObject {
    long m_uiRefCount = 1;
    void DeleteThis() { assert(false); }
};
struct NiObject : NiRefObject {};
struct NiAVObject : NiObject { NiFixedString m_kName; };
struct NiStream;
struct CloningProcess;
struct NiControllerSequence : NiObject {
    NiControllerManager* m_pkOwnerManager = nullptr;
    NiFixedString m_kName, m_kAccumulationRootName;
    int value = 0, comparisons = 0, registrations = 0;
    NiAVObject *seen = nullptr, *redirect = nullptr;
    NiControllerSequence* copy = nullptr;
    bool reject = false;
    bool StoreTargets(NiAVObject*);
    NiObject* MakeClone(CloningProcess&) { return copy; }
    void ProcessClone(CloningProcess&);
    virtual bool RegisterStreamables(NiStream&) { ++registrations; return false; }
    virtual bool IsEqual(NiObject* obj) {
        ++comparisons;
        return value == static_cast<NiControllerSequence*>(obj)->value;
    }
};
''', refs, '#include "fnv_win32_controller_containers.inl"',
        method(source('src/gamebryo2.2/corelibs/nisystem/console/nisystem.cpp'), 'int NiStricmp('),
        unit[unit.index('// @fnv 0x00a2ec90'):unit.index('namespace fnv_00a2f170 {')],
        r'''
struct NiAVObjectPalette : NiObject {
    int registrations = 0;
    int processed = 0;
    void ProcessClone(CloningProcess&) { ++processed; }
    NiObject* MakeClone(CloningProcess&) { return this; }
    virtual bool RegisterStreamables(NiStream&) { ++registrations; return false; }
    void IncRefCount() { ++m_uiRefCount; }
    void DecRefCount() { --m_uiRefCount; }
};
struct NiDefaultAVObjectPalette : NiAVObjectPalette {
    NiAVObject* target;
    NiDefaultAVObjectPalette(NiAVObject* root, unsigned buckets) : target(root) {
        assert(buckets == 37);
        m_uiRefCount = 0;
    }
};
struct NiStream {
    NiBinaryStream binary, *m_pkIstr = &binary, *m_pkOstr = &binary;
    unsigned m_uiNifFileVersion = 0x0a010067;
    NiObject* palette = nullptr;
    NiObject* incoming[5]{};
    const NiObject* saved[5]{};
    unsigned count = 0, at = 0, writes = 0, arrays = 0, deserialized = 0;
    bool enabled = true;
    void ReadLinkArray() { assert(binary.GetPosition() == 1); ++arrays; }
    NiObject* DeserializeObject() { assert(arrays); ++deserialized; return palette; }
    unsigned GetLinkID() { return count; }
    NiObject* GetLoadedObject() { assert(at < count); return incoming[at++]; }
    void SaveLinkID(const NiObject* p) { assert(binary.GetPosition()==5); saved[writes++] = p; }
};
struct NiTimeController : NiObject {
    unsigned loads = 0, links = 0, saves = 0, registered = 0;
    NiAVObject* m_pkTarget = nullptr;
    bool equal = true;
    virtual void LoadBinary(NiStream&) { ++loads; }
    virtual void LinkObject(NiStream&) { ++links; }
    virtual bool RegisterStreamables(NiStream& stream) { ++registered; return stream.enabled; }
    virtual void SaveBinary(NiStream&) { ++saves; }
    virtual bool IsEqual(NiObject*) const { return equal; }
    virtual void PostLinkObject(NiStream&) { ++links; }
    virtual void ProcessClone(CloningProcess&) {}
};
struct CloneMap {
    NiObject *key, *dest, *original, *copy;
    bool GetAt(NiObject* p, NiObject*& out) {
        if (p == key) out = dest;
        else if (p == original) out = copy;
        else return false;
        return true;
    }
};
struct CloningProcess { CloneMap* m_pCloneMap; };
#include "NiTSet.h"
using BlendSequences = NiTSet<SequenceSlot, NiTNewInterface<SequenceSlot>>;
template<> BlendSequences::NiTSet(unsigned n) : m_pBase(nullptr), m_uiAlloced(0), m_uiUsed(0) { assert(!n); }
template<> BlendSequences::~NiTSet() { FnvScreenCamera::Release(m_pBase); }
''', method(unit, 'template<> void BlendSequences::Realloc('),
        method(unit, 'template<> void BlendSequences::Add('), r'''
struct NiControllerManager : NiTimeController {
    BlendSequences m_kSequenceSet;
    void CopyMembers(NiControllerManager*, CloningProcess*);
    void ProcessClone(CloningProcess&) override;
    void PostLinkObject(NiStream&) override;
    bool AttachSequence(NiControllerSequence*, const NiFixedString&, bool);
    SequenceArray m_kSequenceArray{0, 10};
    SequenceNameMap m_kStringMap{37, false};
    bool m_bCumulative = false;
    struct { NiAVObjectPalette* m_pObject = nullptr; } m_spControllerManager;
    void LoadBinary(NiStream&) override;
    void LinkObject(NiStream&) override;
    bool RegisterStreamables(NiStream&) override;
    void SaveBinary(NiStream&) override;
    bool IsEqual(NiObject*) const override;
};
void CopyTimeControllerMembers(NiControllerManager* a, int, NiControllerManager* b, CloningProcess&) {
    b->m_pkTarget = a->m_pkTarget;
}
bool NiControllerSequence::StoreTargets(NiAVObject* target) {
    seen = target;
    if (redirect) m_pkOwnerManager->m_pkTarget = redirect;
    return !reject;
}
void NiControllerSequence::ProcessClone(CloningProcess&) {
    if (redirect) m_pkOwnerManager->m_pkTarget = redirect;
}
namespace fnv_00a2efa0 {
''', method(unit, 'inline void SetPalette(NiControllerManager* self,'), '}',
        *(method(unit, sig + ' NiControllerManager::' + name + '(')
          for sig, name in [('void', 'LoadBinary'), ('void', 'LinkObject'),
                            ('bool', 'RegisterStreamables'), ('void', 'SaveBinary'), ('bool', 'IsEqual'),
                            ('bool', 'AttachSequence'), ('void', 'CopyMembers'),
                            ('void', 'PostLinkObject'), ('void', 'ProcessClone')]),
        r'''
unsigned char flag;
unsigned readByte(NiBinaryStream*, void* dst, unsigned bytes, unsigned* width, unsigned count) {
    assert(bytes == 1 && *width == 1 && count == 1);
    *static_cast<unsigned char*>(dst) = flag;
    return 1;
}
unsigned char written[5];
unsigned writeValue(NiBinaryStream* out, const void* src, unsigned bytes, unsigned* width, unsigned count) {
    const auto offset = out->GetPosition();
    assert(count == 1 && bytes == *width && ((offset == 0 && bytes == 1) || (offset == 1 && bytes == 4)));
    std::memcpy(written + offset, src, bytes);
    return bytes;
}
struct Name { unsigned refs, len; char text[8]; };
int main() {
    Name root{1,4,"Root"}, first{1,3,"Run"}, last{1,4,"Walk"};
    NiAVObject target;
    target.m_kName.m_kHandle = root.text;
    NiAVObjectPalette old, newer;
    NiControllerSequence a, b, owned;
    a.m_kName.m_kHandle = first.text;
    b.m_kName.m_kHandle = last.text;
    b.m_kAccumulationRootName = b.m_kName;
    b.value = 1;
    {
        NiControllerManager m, other;
        NiTimeController& base = m;
        m.m_pkTarget = &target;
        NiStream s;
        s.binary.m_pfnRead = readByte;
        s.binary.m_pfnWrite = writeValue;
        fnv_00a2efa0::SetPalette(&m, &old);
        s.palette = &newer;
        flag = 0x80;
        base.LoadBinary(s);
        assert(m.loads == 1 && m.m_bCumulative && s.arrays == 1 && !s.deserialized && old.m_uiRefCount == 2);
        ++s.m_uiNifFileVersion;
        flag = 0;
        for (int i=0; i<2; ++i) {
            s.binary.m_uiAbsoluteCurrentPos = 0;
            base.LoadBinary(s);
            assert(!m.m_bCumulative && old.m_uiRefCount == 1 && newer.m_uiRefCount == 2);
        }
        assert(s.deserialized == 2 && s.arrays == 3);

        owned.m_pkOwnerManager = &other;
        s.count = 4;
        s.incoming[0] = &a; s.incoming[1] = &owned; s.incoming[2] = &a; s.incoming[3] = &b;
        base.LinkObject(s);
        auto& slots = m.m_kSequenceArray;
        assert(m.links == 1 && s.at == 4 && slots.m_usMaxSize == 4 && slots.m_usSize == 2);
        assert(owned.m_pkOwnerManager == &other && owned.m_uiRefCount == 1);
        assert(a.m_pkOwnerManager == &m && b.m_pkOwnerManager == &m);
        assert(a.m_kAccumulationRootName.m_kHandle == root.text && root.refs == 2);
        assert(b.m_kAccumulationRootName.m_kHandle == last.text && a.m_uiRefCount == 2);
        NiControllerSequence* found;
        // A4D6D0 hashes the original bytes before the bucket's NiStricmp.
        assert(m.m_kStringMap.GetAt("Run", found) && found == &a);
        assert(m.m_kStringMap.GetAt("Walk", found) && found == &b);
        assert(m.m_kStringMap.IsKeysEqual("run", "Run") && !m.m_kStringMap.GetAt("run", found));

        other.m_kSequenceArray.AddFirstEmpty(SequenceSlot(&a));
        other.m_kSequenceArray.AddFirstEmpty(SequenceSlot(&b));
        assert(!base.IsEqual(&other));
        other.m_kStringMap.SetAt("Run", &a);
        other.m_kStringMap.SetAt("Walk", &b);
        other.m_kStringMap.SetAt("extra", &owned);
        a.comparisons = b.comparisons = 0;
        assert(base.IsEqual(&other) && a.comparisons == 2 && b.comparisons == 2);
        assert(!other.IsEqual(&m));
        m.equal = false;
        assert(!base.IsEqual(&other));
        m.equal = true;
        other.m_kStringMap.SetAt("Walk", &a);
        assert(!base.IsEqual(&other));
        other.m_kStringMap.SetAt("Walk", &b);
        slots.RemoveAt(0);
        assert(!base.IsEqual(&other));
        other.m_kSequenceArray.RemoveAt(0);
        assert(base.IsEqual(&other));

        s.enabled = false;
        assert(!base.RegisterStreamables(s) && !b.registrations && !newer.registrations);
        s.enabled = true;
        assert(base.RegisterStreamables(s) && b.registrations == 1 && newer.registrations == 1);
        s.binary.m_uiAbsoluteCurrentPos = 0;
        m.m_bCumulative = true;
        base.SaveBinary(s);
        unsigned char expected[] = {1,2,0,0,0};
        assert(m.saves == 1 && !std::memcmp(written, expected, 5));
        assert(s.writes == 2 && s.saved[0] == &b && s.saved[1] == &newer);
        fnv_00a2efa0::SetPalette(&m, nullptr);
        s.binary.m_uiAbsoluteCurrentPos = s.writes = 0;
        base.SaveBinary(s);
        assert(s.writes == 2 && s.saved[0] == &b && !s.saved[1]);
        assert(base.RegisterStreamables(s));
        auto* palette = static_cast<NiDefaultAVObjectPalette*>(m.m_spControllerManager.m_pObject);
        assert(palette && palette->target == &target && palette->m_uiRefCount == 1 && !palette->registrations);
        assert(base.RegisterStreamables(s) && palette->registrations == 1 && !a.registrations);
        fnv_00a2efa0::SetPalette(&m, nullptr);
        assert(!palette->m_uiRefCount);
        palette->~NiDefaultAVObjectPalette();
        NiMemObject::operator delete(palette, sizeof(*palette));
    }
    assert(a.m_uiRefCount == 1 && b.m_uiRefCount == 1 && newer.m_uiRefCount == 1);
    a.m_pkOwnerManager = b.m_pkOwnerManager = nullptr;
    NiControllerSequence ca, cb;
    ca.m_kName = a.m_kName;
    cb.m_kName = b.m_kName;
    a.copy = &ca;
    b.copy = &cb;
    NiAVObject second;
    {
        NiControllerManager m, dest;
        m.m_pkTarget = &target;
        m.m_bCumulative = true;
        NiStream s;
        a.reject = true;
        assert(!m.AttachSequence(&a, NiFixedString(), true));
        assert(!a.m_pkOwnerManager && a.seen == &target && !m.m_kSequenceArray.m_usSize);
        a.reject = false;
        assert(m.AttachSequence(&a, NiFixedString(), false));
        assert(!dest.AttachSequence(&a, NiFixedString(), false));
        assert(m.AttachSequence(&b, NiFixedString(), true));
        fnv_00a2efa0::SetPalette(&m, &old);
        CloneMap map{&m, &dest, &a, &ca};
        CloningProcess process{&map};
        m.CopyMembers(&dest, &process);
        assert(dest.m_bCumulative && ca.m_pkOwnerManager == &dest && cb.m_pkOwnerManager == &dest);
        assert(!ca.seen && !cb.seen && dest.m_spControllerManager.m_pObject == &old);
        assert(old.m_uiRefCount == 3);
        a.redirect = &second;
        m.PostLinkObject(s);
        assert(m.links == 1 && m.m_pkTarget == &second && a.seen == &target && b.seen == &target);
        m.m_pkTarget = &target;
        m.m_kSequenceSet.Add(SequenceSlot(&a));
        m.m_kSequenceSet.Add(SequenceSlot(&b));
        m.m_kSequenceSet.Add(SequenceSlot(nullptr));
        m.ProcessClone(process);
        auto& result = dest.m_kSequenceSet;
        assert(old.processed == 1 && a.seen == &second && b.seen == &second);
        assert(result.m_uiUsed == 3 && result.m_uiAlloced == 4);
        assert(result.m_pBase[0].m_pObject == &ca && result.m_pBase[1].m_pObject == &b);
        assert(!result.m_pBase[2].m_pObject && ca.m_uiRefCount == 3 && b.m_uiRefCount == 4);
        result.Realloc(65537);
        assert(reinterpret_cast<unsigned*>(result.m_pBase)[-1] == 65537);
        assert(result.m_pBase[1].m_pObject == &b && b.m_uiRefCount == 4);
        fnv_00a2efa0::SetPalette(&m, nullptr);
        fnv_00a2efa0::SetPalette(&dest, nullptr);
    }
    assert(ca.m_uiRefCount == 1 && cb.m_uiRefCount == 1 && old.m_uiRefCount == 1);
    assert(a.m_uiRefCount == 1 && b.m_uiRefCount == 1);
}
'''])
    check('manager_stream', code, headers=('include/NiTMapStorage.inl', 'include/NiTMapIteration.inl',
          'include/NiFixedString.h', 'include/NiGlobalStringTable.h'), native_allocator=True,
          companions=((ROOT / 'tools/x64/fnv_native_global_new.cpp').read_text(),))


if __name__ == '__main__':
    run()
