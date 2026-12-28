"""Win32 secondary model destruction: typed owners, not no-argument overrides."""
from hashlib import sha256
from x86_doors import block, edit

ROOT = 'src/fallout_shared/'
EXPLOSION = ROOT + 'bgsexplosion.cpp'
WATER = ROOT + 'bgsplaceablewater.cpp'
CARAVAN = ROOT + 'tescaravan.cpp'
COLLECTION = ROOT + 'bgsstaticcollection.cpp'
GRASS = ROOT + 'tesgrass.cpp'
FURNITURE = ROOT + 'tesfurniture.cpp'
ANIO = ROOT + 'tesobjectanio.cpp'

WATER_DTOR = '''// @fnv 0x004fc270
// Destroy TESModel (+30h), then TESBoundObject. Data is trivial.
BGSPlaceableWater::~BGSPlaceableWater() = default;

'''

MODEL_ENTRIES = {
    FURNITURE: ('7a1188c9d66fe7698b8effbbd5a48efa644f5f58209685ff2be28a3071ed3fbb',
                '''#include "TESFurniture.h"
#include "fnv_win32_model_cleanup.h"
static_assert(sizeof(TESBoundAnimObject)+sizeof(TESFullName)==0x3c);
static_assert(offsetof(TESFurniture, m_iMarkerCount)==0x90);
// 00509A00 -> 00508EB0
void* FurnitureModelEntry::destroy(unsigned flags) {
    auto* model = reinterpret_cast<TESModelTextureSwap*>(this);
    return destroyFormModelOwner(static_cast<TESFurniture*>(model), flags);
}
'''),
    ANIO: ('e2045ea1040321d62f2facf8ceba2bf4eeed4a9a266f045cd887da9875e16895',
           '''#include "TESObjectANIO.h"
#include "fnv_win32_model_cleanup.h"
static_assert(sizeof(TESForm)==0x18 && offsetof(TESObjectANIO, pIdleAnim)==0x38);
// 00511E30 -> 005119E0 -> 00511A10 (00483710 is empty).
void* AnimModelEntry::destroy(unsigned flags) {
    auto* model = reinterpret_cast<TESModelTextureSwap*>(this);
    return destroyFormModelOwner(static_cast<TESObjectANIO*>(model), flags);
}
'''),
    COLLECTION: ('f8524598b74904941c58a6806a82093e1451d7943db370faef5348cd0447633d',
                 '''#include "BGSStaticCollection.h"
#include "fnv_win32_model_cleanup.h"
static_assert(sizeof(BGSStaticCollection)==0x50 && sizeof(TESBoundObject)==0x30);
// 004FE630 -> 004FE2E0 -> 004FE310. 0052D240 calls only the empty 00483710.
void* StaticModelEntry::destroy(unsigned flags) {
    auto* model = reinterpret_cast<TESModelTextureSwap*>(this);
    return destroyFormModelOwner(static_cast<BGSStaticCollection*>(model), flags);
}
'''),
    GRASS: ('f6268f3ceb50a14ad4d760eba3ddb35e1d1fbee84d3a44a3a8137b0a19bc389d',
            '''#include "TESGrass.h"
#include "fnv_win32_model_cleanup.h"
static_assert(sizeof(TESBoundObject)==0x30 && offsetof(TESGrass, Data)==0x48);
// 0050A590 -> 00509C90
void* GrassModelEntry::destroy(unsigned flags) {
    auto* model = reinterpret_cast<TESModel*>(this);
    return destroyFormModelOwner(static_cast<TESGrass*>(model), flags);
}
'''),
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
    # No derived resources to clear. Default on the first declaration so
    # the shared class definition owns the compiler-generated destructor.
    for form in ('TESGrass', 'TESFurniture'):
        if path == 'include/' + form + '.h':
            return edit(text, f'virtual ~{form}();', f'virtual ~{form}() = default;')
    for owner, (digest, body) in MODEL_ENTRIES.items():
        if path == owner[:-4] + '_o2_variant.cpp':
            if sha256(text.encode()).hexdigest() != digest:
                raise ValueError('Check model deletion entry coverage: ' + path)
            return body
    if path == EXPLOSION:
        return block(text, 'struct BaseDtor_b4673\n', '#include <string.h>\nstruct FUN_005e78f0_t', '')
    if path == FURNITURE:
        return block(text, 'void operator delete(void*);', 'struct S_00487010\n',
                     '// 00508EE0: empty 00483710, then TESObjectACTI.\n\n')
    if path == GRASS:
        text = block(text, 'struct FUN_00509c90_shell\n', 'struct FUN_00509d30_shell\n', '')
        return block(text, 'struct CcSub\n', 'struct ResetState\n',
                     '// 00509CC0: TESModel then TESBoundObject.\n\n')
    if path == COLLECTION:
        text = block(text, 'struct Dummy\n', 'struct FUN_005e78f0_t\n', '')
        return block(text, 'struct FUN_004fe310 : B1_4fe', 'class FormComponentComparison', '')
    if path == ANIO:
        text = block(text, 'void operator delete(void*);', 'struct FUN_004855a0\n', '')
        end = 'FUN_00511a10_cls::~FUN_00511a10_cls()\n{\n    ClearData();\n}\n'
        text = block(text, 'class B511A10Form\n', end, '')
        return edit(text, end, '// 00511A10: implicit TESObjectANIO destructor.\n')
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
