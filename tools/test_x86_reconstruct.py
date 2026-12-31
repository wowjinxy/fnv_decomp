"""Win32 save reconstruction: real routing, typed tables and record lifetimes."""
from test_x86_actor_stop import method, source
from test_x86_pair_map import check
from x86_reconstruct import ALL, FILE, OWNER


def run():
    maps = source(OWNER)
    tes = source('src/fallout_shared/tesform.cpp')
    types = source('tools/x64/fnv_native_tes_form_types.inl')
    tag_begin = types.index('constexpr char kFormNames')
    tag_end = types.index('};', tag_begin) + 2
    record = source('src/fallout_shared/tesfile.cpp')
    code = [
        PREAMBLE,
        maps[maps.index('#include "NiTMapStorage.inl"'):maps.index('struct ChangedFormRecord\n')],
        FIXTURE,
        types[tag_begin:tag_end],
        method(tes, 'const char* TESForm::TESForm_GetFormTypeString()'),
        method(maps, 'BGSReconstructFormsInAllFilesMap::~BGSReconstructFormsInAllFilesMap()\n{'),
        maps[maps.index('BGSReconstructFormsInAllFilesMap::BGSReconstructFormsInAllFilesMap()\n'):
             maps.index('// @fnv 0x008439e0')],
        method(maps, 'void BGSReconstructFormsInAllFilesMap::Clear()'),
        method(maps, 'BGSReconstructFormsInFileMap::BGSReconstructFormsInFileMap()\n'),
        method(maps, 'BGSReconstructFormsInFileMap::~BGSReconstructFormsInFileMap()\n{'),
        method(maps, 'BGSReconstructFormsMap::BGSReconstructFormsMap()\n'),
        method(maps, 'BGSReconstructFormsMap::~BGSReconstructFormsMap()\n{'),
        method(record, 'void BGSReconstructFormsMap::AddForm('),
        maps[maps.index('static_assert(sizeof(BGSReconstructFormsInAllFilesMap)'):
             maps.index('namespace fnv_00844040 {')],
        maps[maps.index('// @fnv 0x00843630'):maps.index('namespace fnv_00844c90 {')],
        method(maps, 'void BGSReconstructFormsInFileMap::AddForm('),
        TEST,
    ]
    check('reconstruct', '\n'.join(code), headers=(
        ALL, FILE, 'include/BGSReconstructFormsMap.h', 'include/NiTMapIteration.inl', 'include/NiTMapStorage.inl'))


PREAMBLE = r'''
#include <cassert>
#include <cstddef>
#include <cstring>
#include <cstdlib>
#include "BGSReconstructFormsInAllFilesMap.h"
#include "BGSReconstructFormsInFileMap.h"
#include "BGSReconstructFormsMap.h"
static int allocated, released;
void* _NiMalloc_00aa1070(unsigned bytes) { ++allocated; assert(bytes==37*4); return malloc(bytes); }
void _NiFree_00aa10f0(void* block) { ++released; free(block); }
'''

FIXTURE = r'''
nitmapbase_FormMap::nitmapbase_FormMap() {}
nitmapbase_FormMap::~nitmapbase_FormMap() {}
FormChangeMap::FormChangeMap() {}
FormChangeMap::~FormChangeMap() {}
struct FormChangeMapOperations : FormChangeMap { void BGSConstructedForms_Clear() {} };
class BGSReconstructCellBlocksMap {};
class BGSReconstructWorldSpacesMap {};
void* BGSReconstructFormsInAllFilesMap::GetFirstPos() {
    return NiTMap<TESFile*,BGSReconstructFormsInFileMap*>::GetFirstPos();
}
template<class T> class BSSimpleList {};
struct NiPoint3 { float x, y, z; };
static unsigned warned, temporary, indexed, readFiles;
static int lastX, lastY;
static unsigned lastID, lastFlags;
static TESForm* lastForm;
static TESObjectCELL* lastCell;
static TESWorldSpace* lastWorld;
static TESForm* found;
static TESFile *owner, *plugin;
void SaveGameWarning(const char*, ...) { ++warned; }

class TESFile {
public:
    unsigned marker;
    static TESFile* GetTempIDOwnerFile(unsigned) { ++temporary; return owner; }
};
struct Handler {
    TESFile* GetCompiledFileByIndex(unsigned idx) { indexed = idx; return plugin; }
} handler, *g_dataHandler = &handler;
class TESForm {
public:
    unsigned cFormType = 0, id = 0, iFormFlags = 0;
    TESFile* file = nullptr;
    bool isRef = false;
    static TESForm* GetFormByID(unsigned) { return found; }
    TESFile* GetFile(int index) { assert(index == -1); return file; }
    BSSimpleList<TESFile*>* GetSourceFiles() { readFiles = id; return nullptr; }
    unsigned GetTypeID() { return cFormType; }
    unsigned GetFormType() const { return cFormType; }
    bool GetIsReference() const { return isRef; }
    const char* TESForm_GetFormTypeString();
    unsigned GetFormID() { return id; }
    const char* GetName() { return "test"; }
};
class TESWorldSpace : public TESForm {};
class TESObjectCELL : public TESForm {
public:
    TESWorldSpace* parent = nullptr;
    TESWorldSpace* GetParentWorldSpace() { return parent; }
    bool IsInterior() { return !parent; }
    int GetCellGridX() { return -3; }
    int GetCellGridY() { return 9; }
};
class TESObjectREFR : public TESForm {
public:
    TESObjectCELL* cell = nullptr;
    TESWorldSpace* world = nullptr;
    TESForm* start = nullptr;
    NiPoint3 pos{-1,4096,0};
    bool GetStartingPosition(NiPoint3* p, NiPoint3*, TESForm** out, TESForm*) {
        if (!start) return false;
        *out = start;
        *p = {4095,-4097,0};
        return true;
    }
    TESWorldSpace* GetParentWorldSpace() { return world; }
    TESObjectCELL* GetParentCell() { return cell; }
    const NiPoint3* GetPos() const { return &pos; }
};
namespace FnvTES {
unsigned FormTag(unsigned type) { assert(type==24); return 0x4f4d5241; }
}
int FloatToInt(float x) { return static_cast<int>(x); }
class NavMesh : public TESForm { public: TESObjectCELL* cell; };
TESObjectCELL* GetReconstructionNavCell(TESForm* f) { return static_cast<NavMesh*>(f)->cell; }
bool GetCellAndWorldspaceForForm(TESForm* f, TESObjectCELL*& c, TESWorldSpace*& w) {
    if (f->cFormType==0x39) c = static_cast<TESObjectCELL*>(f);
    else w = static_cast<TESWorldSpace*>(f);
    return true;
}
// Observe the boundary to the still separately reconstructed block maps.
void BGSReconstructFormsInFileMap::ProcessCell(TESObjectCELL* c, TESForm* f, unsigned id, unsigned flags) {
    lastCell=c; lastWorld=nullptr; lastForm=f; lastID=id; lastFlags=flags;
}
void BGSReconstructFormsInFileMap::ProcessWorld(TESWorldSpace* w, int x, int y,
                                               TESForm* f, unsigned id, unsigned flags) {
    lastCell=nullptr; lastWorld=w; lastX=x; lastY=y; lastForm=f; lastID=id; lastFlags=flags;
}
'''

TEST = r'''
int main() {
    TESFile files[38]{};
    files[0].marker = 3;
    files[37].marker = 5;
    TESObjectCELL cell;
    cell.id=100; cell.cFormType=0x39;
    TESWorldSpace world;
    world.id=200; world.cFormType=0x41;
    TESForm armor;
    armor.id=9; armor.cFormType=24;
    TESObjectREFR ref;
    ref.isRef=true;
    NavMesh mesh;
    mesh.cFormType=0x43; mesh.cell=&cell;
    {
        BGSReconstructFormsInAllFilesMap all;
        all.AddForm(nullptr,8);
        all.AddReference(nullptr,7,8);
        all.AddReference(nullptr,2,3,7,8);
        assert(!all.iCount && !warned);
        all.AddForm(&armor,8);
        assert(!strcmp(armor.TESForm_GetFormTypeString(),"ARMO") && warned==1);
        found=&armor;
        owner=&files[37];
        all.AddReference(&cell,42,8);
        assert(warned==2 && !all.iCount && !temporary && readFiles==100);
        armor.file=&files[0];
        all.AddForm(&armor,8);
        all.AddForm(&armor,0x20);
        BGSReconstructFormsInFileMap* first = nullptr;
        BGSReconstructFormsMap* records = nullptr;
        ReconstructFormData item;
        assert(all.GetAt(&files[0],first) && first->iCount==2);
        assert(first->GetAt(0x4f4d5241,records) && records->m_kItemCount.m_uiCount==1);
        assert(records->GetAt(9,item) && item.form==&armor && item.flags==0x20 && !records->iFlags);
        all.AddReference(&cell,42,8);
        assert(lastCell==&cell && !lastForm && lastID==42 && lastFlags==8 && !temporary);
        found=nullptr;
        cell.parent=&world;
        all.AddReference(&cell,55,0);
        assert(readFiles==200 && lastID==55 && !lastFlags && temporary==1 && !indexed);
        assert(all.m_kItemCount.m_uiCount==2 && all.iCount==4);
        assert(all.GetOrCreateFileMap(&files[0])==first);
        owner=nullptr;
        all.AddReference(&world,-128,32767,0xe1000002,8);
        assert(warned==3 && indexed==0xe1 && all.iCount==4);
        plugin=&files[0];
        all.AddReference(&world,-128,32767,0xe1000002,8);
        assert(lastWorld==&world && lastX==-128 && lastY==32767 && !lastForm);
        assert(lastID==0xe1000002 && lastFlags==8 && all.iCount==5);
        first->AddForm(&mesh,8);
        assert(lastForm==&mesh && lastX==-3 && lastY==9 && !lastID);
        first->AddForm(&cell,0);
        assert(lastCell==&cell && lastForm==&cell && !lastFlags);
        ref.cell=&cell;
        first->AddForm(&ref,4);
        assert(lastCell==&cell && lastForm==&ref && lastFlags==4);
        ref.world=&world;
        first->AddForm(&ref,8);
        assert(lastWorld==&world && lastX==-1 && lastY==1);
        ref.start=&world;
        first->AddForm(&ref,8);
        assert(lastX==0 && lastY==-2);
        ref.start=&cell;
        first->AddForm(&ref,8);
        assert(lastCell==&cell && !lastWorld);
        ref.id=44;
        ref.iFormFlags=0x400;
        records->AddForm(&ref,77,0xf1);
        assert(records->GetAt(44,item) && item.flags==0xf1 && records->iFlags==2);
        ref.iFormFlags=0;
        records->AddForm(&ref,77,7);
        assert(records->GetAt(44,item) && item.flags==7 && records->iFlags==6);
        records->iFlags=0;
        records->AddForm(&mesh,0,3);
        assert(records->iFlags==4);
        records->iFlags=0;
        records->AddForm(nullptr,77,8);
        assert(records->GetAt(77,item) && !item.form && item.flags==8 && records->iFlags==6);
        all.Clear();
        assert(!all.iCount && !all.GetFirstPos() && allocated==released+1);
        all.Clear();
        assert(allocated==released+1);
    }
    assert(allocated==released && files[0].marker==3 && files[37].marker==5);
}
'''


if __name__ == '__main__':
    run()
