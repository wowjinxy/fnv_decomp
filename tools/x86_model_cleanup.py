"""Win32 secondary model destruction: typed owners, not no-argument overrides."""
from hashlib import sha256
from x86_doors import block, edit

ROOT = 'src/fallout_shared/'
EXPLOSION = ROOT + 'bgsexplosion.cpp'
WATER = ROOT + 'bgsplaceablewater.cpp'
CARAVAN = ROOT + 'tescaravan.cpp'

WATER_DTOR = '''// @fnv 0x004fc270
// Destroy TESModel (+30h), then TESBoundObject. Data is trivial.
BGSPlaceableWater::~BGSPlaceableWater() = default;

'''

MODEL_ENTRIES = {
    WATER: ('def7f92613e92897c46f85a40d51fc3ab70797baf3e54ffaf5905894a7094f34',
            '''#include "BGSPlaceableWater.h"
#include "fnv_win32_model_cleanup.h"
static_assert(sizeof(TESBoundObject) == 0x30);
// @fnv 0x004fcbf0 -> 004fc240
void* WaterModelEntry::destroy(unsigned flags) {
    auto* model = reinterpret_cast<TESModel*>(this);
    return destroyFormModelOwner(static_cast<BGSPlaceableWater*>(model), flags);
}
'''),
    CARAVAN: ('d0263972e5ecf782cd4887b26b319ec376df3cff07fee16c7ee84eddc35714bd',
              '''#include "TESCaravanCard.h"
#include "TESCaravanMoney.h"
#include "fnv_win32_model_cleanup.h"
static_assert(sizeof(TESBoundObject) + sizeof(TESFullName) == 0x3c);
static_assert(offsetof(TESCaravanCard, faceTexture) == 0x9c);
static_assert(offsetof(TESCaravanCard, backTexture) == 0xa8);
static_assert(offsetof(TESCaravanMoney, anteModels) == 0x8c);
// @fnv 0x0059bf40 -> 0059af90
void* MoneyModelEntry::destroy(unsigned flags) {
    auto* model = reinterpret_cast<TESModelTextureSwap*>(this);
    return destroyFormModelOwner(static_cast<TESCaravanMoney*>(model), flags);
}
// @fnv 0x0059bf70 -> 0059a4c0
void* CardModelEntry::destroy(unsigned flags) {
    auto* model = reinterpret_cast<TESModelTextureSwap*>(this);
    return destroyFormModelOwner(static_cast<TESCaravanCard*>(model), flags);
}
'''),
}


def model_cleanup(text, path):
    for owner, (digest, body) in MODEL_ENTRIES.items():
        if path == owner[:-4] + '_o2_variant.cpp':
            if sha256(text.encode()).hexdigest() != digest:
                raise ValueError('Check model deletion entry coverage: ' + path)
            return body
    if path == EXPLOSION:
        return block(text, 'struct BaseDtor_b4673\n', '#include <string.h>\nstruct FUN_005e78f0_t', '')
    if path == WATER:
        return block(text, '// @fnv 0x004fc240', 'static_assert(sizeof(BGSPlaceableWater)', WATER_DTOR)
    if path == CARAVAN:
        text = block(text, 'void _Deallocate(void*);\nstruct CaravanCardRelease',
                     'struct FUN_0048e370_obj', '#include "fnv_win32_model_cleanup.h"\n')
        text = block(text, 'void _Deallocate(void*);\n// Destroy the money form', '// @fnv 0x0059b0e0',
                     '''// @fnv 0x0059af90
void* TESCaravanMoney::Release(unsigned flags)
{
    return destroyFormModelOwner(this, flags);
}

''')
        # The deck has a separate destructor. Only the free call is common.
        text = edit(text, '        _Deallocate(this);', '        ::operator delete(this);')
        text = edit(text, 'void _Deallocate(void*);\n', '')
        return edit(text, 'with _Deallocate when bit 0', 'with global delete when bit 0')
    return text
