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
FLORA = ROOT + 'tesflora.cpp'
LEV = ROOT + 'teslevcharacter.cpp'
MISC = ROOT + 'tesobjectmisc.cpp'

WATER_DTOR = '''// @fnv 0x004fc270
// Destroy TESModel (+30h), then TESBoundObject. Data is trivial.
BGSPlaceableWater::~BGSPlaceableWater() = default;

'''

MODEL_ENTRIES = {
    LEV: ('c1ecda8029803debc0716fb49a3e5c0fc1e120ed1c1e0e61f162111c701f8ceb',
          '''#include "TESLevCharacter.h"
#include "TESLevCreature.h"
#include "fnv_win32_model_cleanup.h"
static_assert(offsetof(TESLevCharacter, pTemplate)==0x6c);
static_assert(offsetof(TESLevCreature, pTemplate)==0x6c);
// 01028608[4] -> 0050ADE0 -> 0050A820 and 01028828[4] -> 0050B3F0
// -> 0050AEA0. Equal offsets, but only the character has an animated base.
void* LevCharacterModelEntry::destroy(unsigned flags) {
    auto* model = reinterpret_cast<TESModelTextureSwap*>(this);
    return destroyFormModelOwner(static_cast<TESLevCharacter*>(model), flags);
}
void* LevCreatureModelEntry::destroy(unsigned flags) {
    auto* model = reinterpret_cast<TESModelTextureSwap*>(this);
    return destroyFormModelOwner(static_cast<TESLevCreature*>(model), flags);
}
'''),
    FLORA: ('c5cbe4a2ef096acd97fdecab86c9074bff48695ec6803465a48d95553a223422',
            '''#include "TESFlora.h"
#include "fnv_win32_model_cleanup.h"
static_assert(sizeof(TESProduceForm)==0xc && sizeof(TESFlora)==0x9c);
// 01026A10[4] -> 00508DB0 and 01026A4C[4] -> 00508DF0.
// Both reach 00508DC0. 00508510 destroys the activator at +0C, not +00.
void* FloraModelEntry::destroy(unsigned flags) {
    auto* model = reinterpret_cast<TESModelTextureSwap*>(this);
    return destroyFormModelOwner(static_cast<TESFlora*>(model), flags);
}
void* FloraActivatorEntry::destroy(unsigned flags) {
    auto* activator = reinterpret_cast<TESObjectACTI*>(this);
    return destroyFormModelOwner(static_cast<TESFlora*>(activator), flags);
}
'''),
    MISC: ('b102575ce275599625322e73c34ebcb00967cd270d91c6a345c58d46087d2aaf',
           '''#include "TESObjectMISC.h"
#include "fnv_win32_model_cleanup.h"
static_assert(offsetof(TESObjectMISC, pLoopingSound)==0xa8);
// 0102B808[4] -> 0051B130 -> 0051A810
void* MiscModelEntry::destroy(unsigned flags) {
    auto* model = reinterpret_cast<TESModelTextureSwap*>(this);
    return destroyFormModelOwner(static_cast<TESObjectMISC*>(model), flags);
}
'''),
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
    # 525C00 and 51D760 lead to the scalar deleting destructors which
    # MSVC emits for the existing 51DB00 and 51B9D0 owners. Both take
    # a flags word and use 401030, not the no-argument virtual models.
    if path == ROOT + 'tesobjectweap_o2_variant.cpp':
        if sha256(text.encode()).hexdigest() != 'aa2b910b1a12841c9e032cfff2d8e4d2c6b65566ca8de2e604c494d2e196dad2':
            raise ValueError('Check weapon model adjustment')
        return block(text, '// sub ecx, 0x3c ; jmp target', '#include <math.h>',
                     '// 525C00: TESModelTextureSwap +3C, supplied with 51DAD0 by tesobjectweap.cpp.\n')
    if path == 'src/tesobjecttree_o2_variant.cpp':
        if sha256(text.encode()).hexdigest() != '130fb5afdfaa2bf8f166bf2abd3f77cfc0f9f20dbe5fadcb480dfcf7d803ba78':
            raise ValueError('Check tree model adjustment')
        return '''#include "TESObjectTREE.h"
// 51D760: model +30h -> 51B900, emitted by tesobjecttree.cpp.
static_assert(offsetof(TESObjectTREE, SeedArray) == 0x5c);
static_assert(sizeof(TESBoundTreeObject) == 0x30);
'''
    if path == ROOT + 'tesobjectweap.cpp':
        return block(text, 'void __cdecl _Deallocate(void*);\nstruct FUN_0051dad0_This {',
                     'struct FUN_004fb7a0_obj {',
                     '// 51DAD0 is generated with the virtual destructor at 51DB00.\n')
    if path == 'src/tesobjecttree.cpp':
        text = block(text, 'struct S_0051b900\n', '#include "../include/TESIcon.h"',
                     '// 51B900 is generated with the virtual destructor at 51B9D0.\n')
        return edit(text, '// Destructor: calls ClearData, then the NiTPrimitiveArray<unsigned int> member and base sub-objects are destroyed.',
                    '''static_assert(sizeof(TreeBase) == 0x30 && sizeof(TreeModel) == 0x18);
static_assert(offsetof(FUN_0051b9d0, seeds) == 0x5c);
// Destructor: calls ClearData, then the NiTPrimitiveArray<unsigned int> member and base sub-objects are destroyed.''')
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
    if path == FLORA:
        return block(text, 'void __cdecl Deallocate(void*);\nstruct FUN_00508510_shell', 'struct S_005085b0_Sec;', '')
    if path == 'include/TESProduceForm.h':
        # No virtual destructor in this four-slot component. 00508510
        # has no trailing release after destroying TESObjectACTI.
        return edit(text, '    ~TESProduceForm();', '    ~TESProduceForm() = default;')
    if path == LEV:
        return block(text, 'void __cdecl _Deallocate(void*);', 'struct FUN_005e78f0_t', '')
    if path == 'src/staging/blk_00500000_od.cpp':
        text = block(text, 'class FormPart508\n', 'struct Item;\n', '')
        return block(text, 'struct FUN_0050a850_Primary\n', 'class B0B8F0Form\n', '')
    if path == MISC:
        return block(text, 'void _Deallocate(void*);\nstruct CallHelper', 'struct S_00477f20\n',
                     '// 0051A840: empty 00483710 then components in reverse order.\n'
                     'TESObjectMISC::~TESObjectMISC() = default;\n\n')
    if path == ROOT + 'tesobjectimod.cpp':
        end = 'FUN_0051a840::~FUN_0051a840()\n{\n    FUN_00483710();\n}\n'
        return edit(block(text, 'struct FUN_0051a840 : TESBoundObject,', end, ''), end, '')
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
