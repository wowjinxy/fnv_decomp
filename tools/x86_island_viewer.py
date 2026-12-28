"""Win32 viewer ownership and native multiple inheritance."""
from hashlib import sha256
from x86_doors import edit


ROOT = 'src/havok/physics/utilities/visualdebugger/viewer/'
ISLAND = ROOT + 'dynamics/hkpsimulationislandviewer.cpp'
POST = ISLAND[:-4] + '_gs_ehsc_nogs_noehsc_variant.cpp'
WORLD = ROOT + 'dynamics/hkpworldviewerbase.cpp'
CLIP = WORLD[:-4] + '_rtm_variant.cpp'
CONTACT = ROOT + 'collide/hkpcontactpointviewer.cpp'
CONTACT_VARIANT = CONTACT[:-4] + '_rtmfull_variant.cpp'
TOI = ROOT + 'collide/hkptoicontactpointviewer.cpp'
CONSTRAINT = ROOT + 'dynamics/hkpconstraintviewer.cpp'


def constraint_viewer(text):
    from x86_doors import block
    if sha256(text.encode()).hexdigest() != '3113204eb47ea836a52ee1f2f86ff830cc6efc10a4b754e258762f46ed151682':
        raise ValueError('Review changed constraint viewer methods')
    text = block(text, 'class D698B0Listener\n', 'struct S_00d69a20_Base',
                 '#include "fnv_win32_constraint_viewer.inl"\n')
    text = block(text, 'struct SpawnedTarget\n', '// FUN_00d69a40 (', '')
    text = block(text, 'typedef unsigned long unsigned32;', '#pragma pack(push, 8)', '')
    text = block(text, 'struct ConstraintListener\n', '// Iterates active and inactive simulation islands', '''
static_assert(offsetof(World, m_kActiveSimulationIslands) == 0x28);
static_assert(offsetof(World, m_kInactiveSimulationIslands) == 0x34);
static_assert(offsetof(Island, m_kActorEntries) == 0x48);
static_assert(offsetof(Entity, m_eSmallArraySerializeOverrideType) == 0xac);
static_assert(sizeof(ConstraintInternal) == 0x30);
''')
    text = edit(text, 'void ConstraintViewer::hkpConstraintViewer_postSimulationCallback(World* world)\n{',
                'void hkpConstraintViewer::postSimulationCallback(hkpWorld* raw)\n{\n    auto* world = reinterpret_cast<World*>(raw);')
    text = edit(text, 'entity, m_ucOperationType);', 'entity, m_displayHandler);', 2)
    text = block(text, 'struct Viewer : ConstraintViewer\n', '// Records a Ttdraw trace', '}\n')
    text = edit(text, 'void ConstraintDrawDetail::Viewer::hkpConstraintViewer_draw(',
                'void hkpConstraintViewer::hkpConstraintViewer_draw(')
    return edit(text, '    Viewer* owner = this;', '    auto* owner = this;')


def toi_viewer(text):
    if sha256(text.encode()).hexdigest() != 'd307017a89a6a7a15f6ab5666e297f33df235971ea336217823b6c5c49977fb2':
        raise ValueError('Review changed TOI viewer methods')
    # Keep D66BF0 and the arrow implementation. The compiler provides
    # __m128 with the native world headers; only the local alias is needed.
    text = (text[:text.index('extern int currentState;')]
            + text[text.index('struct SpawnedChild {'):text.index('struct Target {')]
            + '#include "fnv_win32_toi_viewer.inl"\n#include <math.h>\nusing LocalM128 = __m128;\n'
            + text[text.index('extern "C" __declspec(dllimport) void* __stdcall TlsGetValue'):])
    text = text[:text.index('// The unit keeps its own __m128')] + text[text.index('struct Handler {'):]
    text = text[:text.index('struct S00d68670_WorldViewerBase {')] + '''
// D68670: contact event, not the GPContact for slot four.
static_assert(offsetof(S00d68670_ContactPointEvent, m_type) == 0x10);
static_assert(offsetof(S00d68670_ContactPointEvent, m_vContactPoint) == 0x14);
void hkpToiContactPointViewer::contact0(void* raw)
{
    const auto& event = *static_cast<const S00d68670_ContactPointEvent*>(raw);
    auto* m_pDisplayHandler = reinterpret_cast<Handler*>(m_displayHandler);
''' + text[text.index('    if (event.isToi())'):]
    return text
SOURCES = {
    ISLAND: 'd13f5db284471acdb63369f0f28663aa5b84707b98398d95bfaa0e5800fd0889',
    POST: '5415e2c40906fef9bb8972b34388416df7e65d4ef47476d1eeadb4347e1f30f2',
    WORLD: '82646041db6340c709cfeae1c691e94d881cd11e71b0444167c02f2bd772e971',
    CLIP: '3cb9a330954f4aa0ba85ad4c45c26bf27f71d29930f81f95d12c1db52f12d0d7',
    CONTACT: '5df236fa1087ce1955eb8652608040eb43d86dce96212cacf0de9a7fc55632ee',
    CONTACT_VARIANT: '12edeb7c4250f5435738493e0475f8522417f9e10a3b1e7d68312bb5074aa497',
}


def viewer_bases(text, path):
    if path == CONSTRAINT:
        return constraint_viewer(text)
    if path == TOI:
        return toi_viewer(text)
    # D690D0 and D63CB0 both end with a jump to DDCC60.
    if path == ROOT + 'collide/hkpconvexradiusviewer.cpp':
        text = text[:text.index('struct S_B0\n')] + '''#include "hkpWorldViewerBase.h"
static void removeRadiusWorld(void*, int);
''' + text[text.index('struct S_D28\n'):]
        text = edit(text, 'struct FUN_00d690d0 : FUN_00ddcc60,', 'struct FUN_00d690d0 : hkpWorldViewerBase,')
        text = edit(text, '        hkpConvexRadiusViewer_removeWorld(i);', '        removeRadiusWorld(this, i);')
        return text + '''
static_assert(offsetof(FUN_00d690d0, m30) == 0x30);
static_assert(offsetof(Phantom_d65f, m_kNodeCollection) == 0x30);
static void removeRadiusWorld(void* viewer, int i) {
    static_cast<Phantom_d65f*>(viewer)->hkpConvexRadiusViewer_removeWorld(i);
}
'''
    if path == ROOT + 'vehicle/hkpvehicleviewer.cpp':
        text = text[:text.index('struct S_B20\n')] + '#include "hkpWorldViewerBase.h"\n' + text[text.index('inline hkpActionListener::~'):]
        text = edit(text, 'struct FUN_00d63cb0 : FUN_00ddcc60,', 'struct FUN_00d63cb0 : hkpWorldViewerBase,')
        text = edit(text, '    if (m24)', '    auto* m24 = m_iValueAtOffset0C;\n    if (m24)')
        text = edit(text, '((S_B20*)this)->PassMembersToTarget(',
                    'reinterpret_cast<FUN_00d63480_cls*>(static_cast<hkpPhysicsContextWorldListener*>(this))->PassMembersToTarget(')
        return text + '\nstatic_assert(offsetof(FUN_00d63cb0, m30) == 0x30);\n'
    return text


def island_viewer(text, path):
    if path == ROOT + 'dynamics/hkpswepttransformdisplayviewer.cpp':
        return edit(text, 'return self->FUN_00ddcc60();', 'self->hkpWorldViewerBase::~hkpWorldViewerBase();')
    if path == 'include/hkpPhysicsContextWorldListener.h':
        for name in ('WorldAddedCallback', 'WorldRemovedCallback'):
            sig = 'virtual void ' + name + '(hkpWorld* world)'
            text = edit(text, sig + ';', sig + ' = 0;')
        return edit(text, '    void UpdateFields_00de2980(void*) throw();', '')
    if path == 'include/hkpWorldViewerBase.h':
        return edit(text, '    void FUN_00ddcc60() throw();', '''    static void operator delete(void*);
    void WorldAddedCallback(hkpWorld*) override;
    void WorldRemovedCallback(hkpWorld*) override;''')
    if path == 'include/hkpContactPointViewer.h':
        return edit(text, '    virtual void init();', '''    virtual void init();
    void WorldAddedCallback(hkpWorld*) override;
    void WorldRemovedCallback(hkpWorld*) override;''')
    if path not in SOURCES:
        return text
    if sha256(text.encode()).hexdigest() != SOURCES[path]:
        raise ValueError('Review changed viewer methods: ' + path)
    if path in (CONTACT, CONTACT_VARIANT):
        if path == CONTACT:
            text = (text[:text.index('struct Context\n')] + '#include "fnv_win32_contact_callbacks.inl"\n'
                    + text[text.index('// Initializes the base'):])
        return edit(text, 'this->hkpPhysicsContextWorldListener::UpdateFields_00de2980(this->contacts->data[i]);',
                    'hkpContactPointViewer::WorldRemovedCallback(static_cast<hkpWorld*>(contacts->data[i]));')
    if path == WORLD:
        # Keep the independent welding, angle and vector methods.
        return (text[:text.index('struct DDCC60BaseObject')]
                + text[text.index('extern double DAT_010cd5a8;'):text.index('int __cdecl hkString_strCmp(')]
                + text[text.index('struct Item\n'):text.index('struct FUN_00ddcc40\n')]
                + '#include "fnv_win32_world_viewer.inl"\n')
    if path == CLIP:
        return text[text.index('namespace ClipSimd {'):]
    if path == ISLAND:
        return '#include "fnv_win32_island_viewer.inl"\n'
    return post_simulation(text)


def post_simulation(text):
    # Retain D64C00 in the flag variant; only the owner constructs a viewer.
    text = (text[:text.index('// src/')]
            + '#include "fnv_win32_island_viewer.h"\n#include <new>\n'
            + text[text.index('#include <xmmintrin.h>'):text.index('inline void* operator new')]
            + text[text.index('extern DWORD DAT_0126835c;'):text.index('struct FUN_00de1210\n')]
            + text[text.index('__forceinline void ConstructRange'):text.index('struct Cont\n')]
            + text[text.index('__forceinline void Cont::Resize'):text.index('struct Parent\n')]
            + text[text.index('struct Item\n'):text.index('struct ParentObject;')]
            + text[text.index('// @fnv 0x00d64c00'):])
    text = edit(text, 'extern void* DAT_01268fdc;', '')
    text = edit(text, 'extern const char str_010c41f8[];', '')
    text = edit(text, 'acc->m_pTag = str_010c41f8;', 'acc->m_pTag = "Et";')
    text = edit(text, '    void __cdecl hkArrayUtil__reserve(void*, int, int);', '')
    text = edit(text, 'hkArrayUtil__reserve(v, g, elemSize);',
                'hkArrayUtil::_reserve(*reinterpret_cast<hkMemoryAllocator*>(this), v, g, elemSize);')
    text = text.replace('hkMemoryRouter_getInstance()', '&hkMemoryRouter::getInstance()')
    text = text.replace('static_cast<ParentObject*>(this)->Parent::m_00', 'reinterpret_cast<EmitObj*>(m_displayHandler)')
    text = text.replace('Cont::Resize', 'IslandBounds::Resize').replace('Cont* cont', 'IslandBounds* cont')
    return edit(text, 'void ThisCls::hkpSimulationIslandViewer_postSimulationCallback(Param* world)\n{',
                'void hkpSimulationIslandViewer::postSimulationCallback(hkpWorld* raw)\n{\n'
                '    auto* world = reinterpret_cast<Param*>(raw);')
