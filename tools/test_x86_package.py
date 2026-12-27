"""Win32 package identity tests; the full unit checks the real TESPackage layout."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from x64_sources import port_source
from x86_package import check_definitions


def run():
    cl, env = find_msvc('x86')
    path = 'src/fallout/ai/actor.cpp'
    source = port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')
    start = source.index('const char* B88B7F0Process::GetPackageTypeName()')
    reader = source[start:source.index('\n}', start) + 2]
    start = source.index('struct _Proc9344a0\n{')
    current = source[start:source.index('\n}', source.index('// @fnv 0x009344a0', start)) + 2]
    mobile = 'src/fallout/ai/mobileobject.cpp'
    source = port_source((ROOT / mobile).read_text(encoding='latin1'), mobile, 'x86')
    start = source.index('bool MobileObject::IsCombatStateActive() const')
    dialogue = source[start:source.index('\n}', start) + 2]
    path = 'src/fallout_shared/package.cpp'
    source = port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')
    start = source.index('void TESPackage::SetMustComplete(')
    setter = source[start:source.index('\n}', start) + 2]
    path = 'src/fallout_shared/packagelocation.cpp'
    source = port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')
    for name in ('SetMustReachLocation', 'FUN_00826b90'):
        start = source.index('void TESPackage::' + name + '(')
        setter += '\n' + source[start:source.index('\n}', start) + 2]
    path = 'src/fallout_shared/packagetarget.cpp'
    source = port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86')
    targets = []
    for method in ('PackageTargetRecord', 'GetTargetKind', 'GetReferenceTarget',
                   'GetTargetForm', 'GetTargetObjectType'):
        start = source.index('PackageTargetRecord::' + method + '()')
        start = source.rindex('\n', 0, start) + 1
        targets.append(source[start:source.index('\n}', start) + 2])
    form_source = (ROOT / 'tools/x64/fnv_native_tes_form_types.inl').read_text(encoding='latin1')
    start = form_source.index('unsigned TESForm::GetFormID() {')
    form_id = form_source[start:form_source.index('\n', start)]
    traps = '\n'.join(f'void _Proc9344a0::v{i:02}() {{ assert(false); }}' for i in range(159))
    with TemporaryDirectory(prefix='fnv-packages-') as tmp:
        cpp = Path(tmp) / 'package.cpp'
        cpp.write_text(r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include <initializer_list>
#include <new>
#include "PackageTargetRecord.h"
#include "PTYPE.h"

// Isolate the real nonvirtual method without a TESForm vtable or game startup.
struct TESDataHandler { bool FormIDExists(unsigned); };
#include "fnv_x86_form_id.inl"
static TESDataHandler handler;
static TESDataHandler* g_dataHandler = &handler;
struct TESForm {
    unsigned char header[12];
    unsigned iFormID;
    unsigned char tail[12];
    unsigned GetFormID();
};
''' + form_id + r'''
struct TESPackage : TESForm {
    unsigned long PackData;
    unsigned char type, gap[15];
    struct TargetData {
        unsigned char targetType, pad[3];
        TESForm* target;
        unsigned long count;
        float unk0C;
    };
    TargetData* pPackTarg;
    unsigned char suffix[0x4c];
    PackageTargetRecord* GetTarget();
    int GetPackType();
    bool IsMustComplete();
    void SetMustComplete(bool);
    void SetMustReachLocation(bool);
    void FUN_00826b90(bool);
    bool IsPackageBlockingGreeting();
};
#include "fnv_x86_package.inl"
#include "fnv_x86_package_target.inl"
''' + '\n'.join(targets) + r'''
''' + check_definitions() + '\n' + setter + r'''
// Isolate 0088B7F0's virtual package provider, retaining its actual reader.
struct PackageProvider {
    TESPackage* package;
    int reads;
    virtual TESPackage* GetPackageData() { ++reads; return package; }
};
struct B88B7F0Process {
    PackageProvider* m_pkPackage;
    const char* GetPackageTypeName();
};
struct _Proc9344a0;
using BaseProcess = _Proc9344a0;
struct MobileObject {
    unsigned char prefix[0x68];
    BaseProcess* pCurrentProcess;
    unsigned char suffix[0x1c];
    TESPackage* GetCurrentPackage();
    bool IsCombatStateActive() const;
    BaseProcess* GetCurrentAIProcess() const;
    BaseProcess* GetCurrentProcess();
    BaseProcess* FUN_008d8520();
    BaseProcess* FUN_008d8520() const;
};
struct Actor : MobileObject {
    BaseProcess* GetProcess();
    BaseProcess* GetCurrentProcess();
    BaseProcess* GetCurrentProcess() const;
    BaseProcess* FUN_008d8520();
};
#include "fnv_x86_actor_process.inl"
''' + reader + '\n' + current + '\n' + traps + '\n' + dialogue + r'''

// The private process view must dispatch through slot 159, never slot 139.
static TESPackage* currentPackage;
static unsigned calls;
static _Proc9344a0* expected;
TESPackage* _Proc9344a0::GetCurrentPackage() {
    assert(this == expected);
    ++calls;
    return currentPackage;
}

static void checkProcess(Actor& actor, BaseProcess* value) {
    MobileObject& mobile = actor;
    const MobileObject& cm = actor;
    const Actor& ca = actor;
    const Actor before = actor;
    assert(cm.GetCurrentAIProcess() == value);
    assert(mobile.GetCurrentProcess() == value);
    assert(mobile.FUN_008d8520() == value);
    assert(cm.FUN_008d8520() == value);
    assert(actor.GetProcess() == value);
    assert(actor.GetCurrentProcess() == value);
    assert(ca.GetCurrentProcess() == value);
    assert(actor.FUN_008d8520() == value);
    assert(!std::memcmp(&before, &actor, sizeof(actor)));
}

int main() {
    TESPackage pkg;
    _Proc9344a0 proc;
    expected = &proc;
    Actor actor;
    std::memset(&actor, 0x5a, sizeof(actor));
    actor.pCurrentProcess = nullptr;
    checkProcess(actor, nullptr);
    assert(!actor.GetCurrentPackage() && !actor.IsCombatStateActive() && calls == 0);
    actor.pCurrentProcess = &proc;
    checkProcess(actor, &proc);
    const Actor original = actor;
    assert(!actor.GetCurrentPackage() && calls == 1);
    currentPackage = &pkg;
    assert(actor.GetCurrentPackage() == &pkg && calls == 2);
    pkg.type = 28;
    assert(actor.IsCombatStateActive() && calls == 3);
    pkg.type = 27;
    assert(!actor.IsCombatStateActive() && calls == 4);
    assert(!std::memcmp(&actor, &original, sizeof(actor)));
    std::memset(&pkg, 0xa5, sizeof(pkg));
    pkg.pPackTarg = nullptr;
    assert(!pkg.GetTarget());
    alignas(PackageTargetRecord) unsigned char storage[sizeof(PackageTargetRecord)];
    auto* target = new (storage) PackageTargetRecord;
    assert(target->GetTargetKind() == 2 && !target->GetTargetObjectType());
    pkg.pPackTarg = reinterpret_cast<TESPackage::TargetData*>(target);
    assert(pkg.GetTarget() == target);
    auto* ref = reinterpret_cast<TESObjectREFR*>(&pkg);
    for (int kind = 0; kind < 256; ++kind) {
        target->eTargType = static_cast<unsigned char>(kind);
        if (kind == 0) target->m_pWorldReferenceInfo = ref;
        else if (kind == 1) target->pObject = &pkg;
        else target->eObjType = PACKAGE_OBJECT_TYPE_POTYPE_DOOR;
        assert(pkg.GetTarget()->GetTargetKind() == kind);
        assert(target->GetReferenceTarget() == (kind == 0 ? ref : nullptr));
        assert(target->GetTargetForm() == (kind == 1 ? &pkg : nullptr));
        assert(target->GetTargetObjectType() == (kind == 2 ? 6 : 0));
    }
    pkg.pPackTarg = nullptr;
    for (unsigned high = 0; high < 256; ++high) {
        for (unsigned low : {0u, 1u, 0xffffffu}) {
            pkg.iFormID = (high << 24) | low;
            assert(handler.FormIDExists(pkg.iFormID) == (high == 255));
            for (unsigned initial : {0u, ~0u, 0xaaaaaaaau, 0x55555555u}) {
                pkg.PackData = initial;
                TESPackage expected = pkg;
                for (bool enable : {true, false}) {
                    pkg.SetMustReachLocation(enable);
                    expected.PackData = (expected.PackData & ~2u) | (enable ? 2u : 0u);
                    assert(!std::memcmp(&pkg, &expected, sizeof(pkg)));
                    pkg.FUN_00826b90(enable);
                    expected.PackData = (expected.PackData & ~4u) | (enable ? 4u : 0u);
                    assert(!std::memcmp(&pkg, &expected, sizeof(pkg)));
                }
            }
            pkg.PackData = 0xaaaaf7ffu;
            const TESPackage before = pkg;
            pkg.SetMustComplete(true);
            assert(pkg.IsMustComplete() == (high == 255));
            pkg.SetMustComplete(false);
            assert(!std::memcmp(&pkg, &before, sizeof(pkg)));
            pkg.PackData |= 0x800;
            pkg.SetMustComplete(false);
            assert(pkg.IsMustComplete() == (high != 255));
        }
    }
    for (int value = 0; value < 256; ++value) {
        pkg.type = static_cast<unsigned char>(value);
        const TESPackage before = pkg;
        assert(pkg.GetPackType() == (value < 128 ? value : value - 256));
        // PC 0067865C maps the two holes to the false branch.
        assert(pkg.IsPackageBlockingGreeting() ==
               (value >= 18 && value <= 36 && value != 26 && value != 30));
        assert(!std::memcmp(&before, &pkg, sizeof(pkg)));
    }
    for (int bit = 0; bit < 32; ++bit) {
        pkg.PackData = 1UL << bit;
        assert(pkg.IsMustComplete() == (bit == 11));
        pkg.PackData = ~pkg.PackData;
        assert(pkg.IsMustComplete() == (bit != 11));
    }
    assert(pkg.GetPackType() == PTYPE_NONE);
    B88B7F0Process process{};
    assert(!process.GetPackageTypeName());
    PackageProvider provider{};
    process.m_pkPackage = &provider;
    assert(!process.GetPackageTypeName() && provider.reads == 1);
    provider.package = &pkg;
    for (int i = 0; i <= PTYPE_COUNT; ++i) {
        pkg.type = static_cast<unsigned char>(i);
        provider.reads = 0;
        assert(g_packageTypeNames[i] && *g_packageTypeNames[i]);
        assert(process.GetPackageTypeName() == g_packageTypeNames[i]);
        assert(provider.reads == 2);
    }
    assert(g_packageTypeNames[PTYPE_EXPLORE] == g_packageTypeNames[PTYPE_FIND]);
    assert(!std::strcmp(g_packageTypeNames[PTYPE_GREET], "ReactToDead"));
    assert(!std::strcmp(g_packageTypeNames[PTYPE_STEAL_WARNING], " Steal Warning "));
    assert(!std::strcmp(g_packageTypeNames[PTYPE_PICKPOCKET_WARNING], " PickPocket Warning "));
    assert(!std::strcmp(g_packageTypeNames[PTYPE_COUNT], " NONE"));
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'include'), '/I' + str(ROOT / 'tools/x64'),
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 package test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: process, package, dialogue, greeting, flags, type and names passed')


if __name__ == '__main__':
    run()
