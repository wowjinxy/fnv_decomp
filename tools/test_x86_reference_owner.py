"""PC ownership precedence using generated Win32 bodies, with fixture records."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x86_reference_owner import EXTRA, REF, ZONE


def run():
    cl, env = find_msvc('x86')
    extra, ref, zone = map(source, (EXTRA, REF, ZONE))
    cell = (ROOT / 'tools/x64/fnv_native_tes_cell.inl').read_text(encoding='latin1')
    bodies = '\n'.join([
        method(extra, 'TESForm* ExtraDataList::GetOwner()'),
        method(extra, 'BGSEncounterZone* ExtraDataList::FindEncounterZone() const'),
        method(zone, 'BGSEncounterZone* TESWorldSpace::FindEncounterZone() const'),
        method(zone, 'BGSEncounterZone* TESObjectREFR::FindEncounterZone()'),
        method(cell, 'BGSEncounterZone* TESObjectCELL::FindEncounterZone() const'),
        method(cell, 'TESForm* TESObjectCELL::GetOwner()'),
        method(ref, 'BGSEncounterZone* BGSEncounterZone_GetNoZone()\n{'),
        method(ref, 'static TESForm* DirectReferenceOwner('),
        method(ref, 'bool TESObjectREFR::TESObjectREFR_IsFurniture()'),
        method(ref, 'TESForm* TESObjectREFR::GetOwner()'),
    ])
    with TemporaryDirectory(prefix='fnv-ownership-') as tmp:
        cpp = Path(tmp) / 'ownership.cpp'
        cpp.write_text(r'''
#include <cassert>
#include <initializer_list>
struct TESForm {
    int type = 1;
    int GetFormType() const { return type; }
};
struct BGSEncounterZone {
    static BGSEncounterZone* ms_pDefaultEncounterZone;
    struct { TESForm* m_pOwnerForm = nullptr; } Data;
};
BGSEncounterZone* BGSEncounterZone::ms_pDefaultEncounterZone = nullptr;
struct BSExtraData { virtual ~BSExtraData() = default; };
struct ExtraOwnership : BSExtraData { void* pOwner = nullptr; };
struct ExtraEncounterZone : BSExtraData { BGSEncounterZone* pZone = nullptr; };
struct BaseExtraList {
    ExtraOwnership* owner = nullptr;
    ExtraEncounterZone* zone = nullptr;
    mutable int direct = 0, zones = 0;
    BSExtraData* GetExtraData(unsigned char tag) const {
        if (tag == 0x21) { ++direct; return owner; }
        assert(tag == 0x74);
        ++zones;
        return zone;
    }
};
struct ExtraDataList : BaseExtraList {
    TESForm* GetOwner();
    BGSEncounterZone* FindEncounterZone() const;
};
struct TESWorldSpace {
    BGSEncounterZone* pEncounterZone = nullptr;
    BGSEncounterZone* FindEncounterZone() const;
};
struct TESObjectCELL {
    ExtraDataList extraData;
    TESWorldSpace* pParentWorldSpace = nullptr;
    bool interior = false;
    bool IsCellInterior() const { return interior; }
    BGSEncounterZone* FindEncounterZone() const;
    TESForm* GetOwner();
};
struct TESObjectREFR;
struct TeleportableReference { TESObjectREFR* m_pLinkedDoorReference = nullptr; };
struct TESObjectREFR {
    ExtraDataList extra;
    struct { TESForm* m_pPlacedObject = nullptr; } data;
    TESObjectCELL* parent = nullptr;
    TESWorldSpace* world = nullptr;
    TeleportableReference* link = nullptr;
    int teleportReads = 0;
    bool actor = false;
    bool IsActor() const { assert(extra.direct); return actor; }
    ExtraDataList* GetExtraData() { return &extra; }
    TeleportableReference* GetTeleport() { ++teleportReads; return link; }
    TESForm* GetObjectReference() { return data.m_pPlacedObject; }
    TESObjectCELL* GetParentCell() { return parent; }
    TESWorldSpace* GetParentWorldSpace() { return world; }
    bool TESObjectREFR_IsFurniture();
    BGSEncounterZone* FindEncounterZone();
    TESForm* GetOwner();
};
''' + bodies + r'''
int main()
{
    TESForm form, direct, linked, zoneOwner, cellOwner, worldOwner, ignored;
    ExtraOwnership own, peer, local;
    own.pOwner = &direct; peer.pOwner = &linked; local.pOwner = &cellOwner;
    BGSEncounterZone sentinel, refZone, cellZone, worldZone;
    sentinel.Data.m_pOwnerForm = &ignored;
    BGSEncounterZone::ms_pDefaultEncounterZone = &sentinel;
    refZone.Data.m_pOwnerForm = &zoneOwner;
    cellZone.Data.m_pOwnerForm = &cellOwner;
    worldZone.Data.m_pOwnerForm = &worldOwner;
    ExtraEncounterZone refEntry, cellEntry;
    refEntry.pZone = &refZone;
    cellEntry.pZone = &cellZone;
    TESObjectCELL cell;
    TESWorldSpace world;
    world.pEncounterZone = &worldZone;
    cell.extraData.owner = &local;
    cell.extraData.zone = &cellEntry;
    TESObjectREFR ref, other;
    ref.parent = &cell;
    ref.data.m_pPlacedObject = &form;
    ref.extra.owner = &own;
    ref.extra.zone = &refEntry;
    other.extra.owner = &peer;
    TeleportableReference forward{&other}, back{&ref};
    ref.link = &forward; other.link = &back;
    assert(ref.GetOwner() == &direct && !ref.teleportReads);
    ref.actor = true;
    assert(ref.GetOwner() == &direct);
    own.pOwner = nullptr;
    assert(!ref.GetOwner() && !ref.teleportReads && !ref.extra.zones);
    ref.actor = false;
    assert(ref.GetOwner() == &linked && !other.teleportReads && !ref.extra.zones);
    other.extra.owner = nullptr;
    assert(ref.GetOwner() == &zoneOwner && !other.teleportReads && !cell.extraData.direct);
    forward.m_pLinkedDoorReference = nullptr;
    for (int id : {0x27, 0x1c, 0x15}) {
        form.type = id;
        assert(!ref.GetOwner() && ref.extra.zones == 1);
    }
    ref.data.m_pPlacedObject = nullptr;
    assert(!ref.GetOwner());
    ref.link = nullptr;
    ref.data.m_pPlacedObject = &form;
    form.type = 1;
    refEntry.pZone = &sentinel;
    assert(ref.GetOwner() == &cellOwner);
    cell.extraData.owner = nullptr;
    assert(ref.GetOwner() == &cellOwner);
    cellEntry.pZone = &sentinel;
    assert(!ref.GetOwner());
    ref.extra.zone = nullptr;
    cellEntry.pZone = nullptr;
    cell.pParentWorldSpace = &world;
    assert(ref.GetOwner() == &worldOwner);
    cell.interior = true;
    assert(!ref.GetOwner());
    ref.parent = nullptr;
    ref.world = &world;
    assert(ref.GetOwner() == &worldOwner);
    ref.world = nullptr;
    assert(!ref.GetOwner());
}
''', encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'), '/I' + str(ROOT / 'include'), str(cpp),
                            '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 ownership test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: owner precedence, linked door, exclusions, zone and cell passed')


if __name__ == '__main__':
    run()
