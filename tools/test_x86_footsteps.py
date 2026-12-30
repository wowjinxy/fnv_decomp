"""Check Win32 impact-swap and sound-table code with a controlled form registry."""
from build_x64 import ROOT
from test_x86_actor_stop import source, method
from test_x86_pair_map import check


def run():
    mixer = source('src/fallout/audio/impactmixer.cpp')
    data = source('src/bgsimpactdataset.cpp')
    world = (ROOT / 'tools/x64/fnv_native_tes_world_offsets.inl').read_text()
    handler = source('src/fallout_shared/tesdatahandler.cpp')
    fmt = source('src/fallout_shared/magic/effectitemlist.cpp')
    assert 'g_footstepSounds[iIndexZ][8]' in mixer
    assert 'g_footstepSounds[water][special]' in mixer
    assert 'g_footstepSounds[typeY][idx11]' in mixer
    check('footsteps', '\n'.join([
        PRELUDE,
        method(world, 'bool NativeWorldImpactSwap::Load('),
        method(world, 'void NativeWorldImpactSwap::Resolve('),
        method(data, 'void BGSImpactDataSet::RefreshImpactData('),
        method(data, 'BGSImpactData* BGSImpactDataSet::GetImpactDataForMaterial('),
        method(data, 'BGSImpactData* ImpactSwap::GetSwappedImpactData('),
        method(handler, 'TESSound* TESDataHandler::GetSound(const char*'),
        method(fmt, 'int __cdecl BSsprintf(char* apString1'),
        mixer[mixer.index('static constexpr int DAT_011a17f8'):mixer.index('// @fnv 0x00acbb70')],
        mixer[mixer.index('unsigned char g_bFootstepsInit_011dd85c ='):mixer.index('}  // namespace fnv_00839ab0') + 1],
        TESTS,
    ]))


PRELUDE = r'''
#include <cassert>
#include <cstdarg>
#include <algorithm>
#include <cstring>
#include <cstdio>
#include <string>
#include "fnv_native_tes_world_form_deps.h"
#include "fnv_win32_footsteps.inl"

class TESFile {
public:
    unsigned id, size;
    const void* data;
    unsigned GetChunkID() { return id; }
    unsigned GetChunkSize() { return size; }
    bool IsEndianConversionRequired() { return false; }
    bool GetChunkData(void* dst, unsigned n) {
        memcpy(dst, data, n ? n : size);
        return true;
    }
};
class TESForm {
public:
    int kind = 13;
    TESFile* GetFile(int i) { assert(i == -1); return nullptr; }
    int GetFormType() { return kind; }
    static TESForm* LookupFormByEditorID(const char*);
};
class TESSound : public TESForm {};
class TESDataHandler {
public:
    TESSound* GetSound(const char*);
} handler;
TESDataHandler* g_dataHandler = &handler;
class BGSImpactData {} impacts[4];
template<class T> T* ResolveWorldForm(unsigned id, TESFile*, TESForm&, const char*) {
    if (id == 38 || id == 7) id = 1;
    return id < 4 && id ? &impacts[id] : nullptr;
}
NativeWorldImpactSwap* DAT_011ca834;
struct BGSImpactDataSet {
    BGSImpactData* ppImpactData[12]{};
    static void RefreshImpactData(NativeWorldImpactSwap*);
    BGSImpactData* GetImpactDataForMaterial(int);
};
struct Bucket {
    Bucket* m_pkNext;
    BGSImpactData *m_key, *m_val;
};
struct Map {
    Bucket* m_ppkHashTable[1];
    unsigned KeyToHashIndex(BGSImpactData*) const { return 0; }
    bool IsKeysEqual(BGSImpactData* a, BGSImpactData* b) const { return a == b; }
};
struct ImpactSwap {
    Map* maps[12]{};
    BGSImpactData* GetSwappedImpactData(int, BGSImpactData*);
};
'''


TESTS = r'''
using namespace fnv_00839ab0;
static std::vector<std::string> names;
static TESSound sounds[130];
static TESForm wrong;
static int mode;
TESForm* TESForm::LookupFormByEditorID(const char* id) {
    assert(g_bFootstepsInit_011dd85c == 1);
    if (names.empty()) ImpactMixer_InitFootsteps();
    names.emplace_back(id);
    if (!mode) return &sounds[names.size()-1];
    if (mode == 1 && names.back() == "FSTMetalSolidLand") return &sounds[5];
    return mode == 2 ? &wrong : nullptr;
}

int main() {
    wrong.kind = 12;
    assert(GetTypeValue(-1)==0 && GetTypeValue(0)==0 && GetTypeValue(36)==0);
    assert(GetTypeValue(34)==12 && GetTypeValue(35)==7 && GetTypeValue(8)==9);
    ImpactMixer_InitFootsteps();
    ImpactMixer_InitFootsteps();
    assert(names.size()==130);
    assert(names[0]=="FSTConcSolidWalkL" && names[8]=="FSTConcSolidLand");
    assert(names[46]=="FSTMetalSheetStairsL" && names[129]=="FSTCarpetJump");
    for (int i=0; i<130; ++i)
        assert(g_footstepSounds[i/10][i%10]==&sounds[i]);

    NativeWorldImpactSwap swap;
    char materials[300]{};
    memcpy(materials, "Rock", 5);
    memcpy(materials+270, "Mud", 4);
    TESFile file{0x46504d49, sizeof materials, materials};
    assert(swap.Load(file));
    SetGlobalPointerAtOffset(10, "Custom");
    names.clear();
    BGSImpactDataSet::RefreshImpactData(&swap);
    assert(DAT_011ca834==&swap && names.size()==130);
    assert(names[0]=="FSTRockWalkL" && names[10]=="FSTConcBrokenWalkL");
    assert(names[99]=="FSTMudJump" && names[100]=="FSTCustomWalkL");
    assert(ImpactMixer_GetMaterialSoundName(9)==swap.GetAltFootstepMaterialName(9));

    mode=1;
    names.clear();
    BGSImpactDataSet::RefreshImpactData(nullptr);
    assert(!DAT_011ca834 && names[0]=="FSTConcSolidWalkL" && names[1]=="FSTConcSolidWalkR");
    assert(g_footstepSounds[4][8]==&sounds[5]);
    assert(!g_footstepSounds[4][9]);
    auto k=std::find(names.begin(), names.end(), "FSTMetalSheetLand");
    assert(k!=names.end() && k[1]=="FSTMetalHollowLand" && k[2]=="FSTMetalSolidLand");
    assert(k[3]=="FSTMetalSheetJump" && k[4]=="FSTMetalHollowJump");
    assert(k[5]=="FSTMetalSolidJump" && k[6]=="FSTConcSolidWalkR");
    mode=2;
    names.clear();
    ResetFootstepSounds();
    assert(!g_footstepSounds[4][8] && !g_footstepSounds[0][0]);

    auto* a=&impacts[1]; auto* b=&impacts[2]; auto* c=&impacts[3];
    BGSImpactDataSet data;
    data.ppImpactData[0]=a;
    assert(data.GetImpactDataForMaterial(0)==a);
    TESForm owner;
    auto put = [&](unsigned mat, unsigned from, unsigned to) {
        unsigned ids[3]={mat,from,to};
        TESFile chunk{0,sizeof ids,ids};
        assert(swap.Load(chunk));
    };
    put(0,1,3); put(0,1,2); put(0,38,3);
    put(1,7,3); put(1,1,2);
    put(2,99,98);
    put(3,99,2); put(4,1,98);
    swap.Resolve(owner);
    names.clear();
    BGSImpactDataSet::RefreshImpactData(&swap);
    assert(data.GetImpactDataForMaterial(0)==b);
    assert(swap.GetSwappedImpactData(0,b)==nullptr);
    assert(swap.GetSwappedImpactData(1,a)==c);
    assert(swap.GetSwappedImpactData(2,b)==b);
    assert(swap.GetSwappedImpactData(3,nullptr)==b);
    assert(swap.GetSwappedImpactData(4,a)==nullptr);
    assert(swap.GetSwappedImpactData(11,c)==c);
    ImpactSwap legacy;
    assert(legacy.GetSwappedImpactData(0,a)==a);
    Bucket tail{nullptr,a,b}, head{&tail,c,a};
    Map map{{&head}};
    legacy.maps[0]=&map;
    assert(legacy.GetSwappedImpactData(0,a)==b);
    assert(legacy.GetSwappedImpactData(0,b)==nullptr);
}
'''


if __name__ == '__main__':
    run()
