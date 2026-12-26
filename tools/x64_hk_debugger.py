"""Win32 Havok debugger arrays and listener subobjects."""
import re

DEBUGGER = 'src/havok/common/visualize/hkvisualdebugger.cpp'
CONTEXT = 'src/havok/physics/utilities/visualdebugger/hkpphysicscontext.cpp'
WORLD = 'src/havok/physics/dynamics/world/hkpworld.cpp'


def world_listeners(source):
    source = '#include "fnv_setting_globals.h"\n' + source
    source = source.replace('extern float DAT_01267b38;\n', '')
    source = source.replace('DAT_011ac3a0 * DAT_01267b38;', 'DAT_011ac3a0 * g_01267b34.uValue.f;')
    # All ten local stand-ins have no compiled consumers. C93A60 already
    # has a typed provider in fnv_native_world_border.inl.
    for first, last, count in (
        ('namespace fnv_00c937e0 {', 'namespace fnv_00c938a0 {', 3),
        ('class hkOwnerXc937a0 {', 'struct hkSmallArrayUtilC97', 1),
        ('class hkWorldXc91700 {', 'class hkWorldC918 {', 4),
        ('class hkWorldXc91a70 {', 'class hkWorldXc91ac0 {', 1),
        ('struct hkpWorld_Listener :', 'struct FUN_00c92c70_Class', 1),
    ):
        start = source.index(first)
        stop = source.index(last, start)
        assert source[start:stop].count('// @fnv ') == count
        source = source[:start] + source[stop:]
    # Preserve both legacy entry points still used outside this unit.
    source = source.replace('    hkReferencedObject_lockAll();\n    ++(*(int*)((char*)this + 0xbc));',
                            '    reinterpret_cast<hkpWorld*>(this)->lock();')
    source = source.replace('    --*(int*)((char*)this + 0xbc);\n    hkReferencedObject_unlockAll();',
                            '    reinterpret_cast<hkpWorld*>(this)->unlock();')
    a = source.index('int CD22Registry::hkpWorld_collide()')
    b = source.index('\n}', a)
    body = source[a:b].replace('IncrementCounter();', 'reinterpret_cast<hkpWorld*>(this)->lock();')
    body = body.replace('hkpWorld_unlock();', 'reinterpret_cast<hkpWorld*>(this)->unlock();')
    return source[:a] + body + source[b:] + '''
#include "fnv_win32_hk_world_listeners.inl"
#include "fnv_win32_hk_config_copy.h"
static_assert(offsetof(Src_00c91c50, p50) == 0x50 && offsetof(Src_00c91c50, p84) == 0x84);
static_assert(offsetof(Src_00c91c50, p_1bc) == 0x1bc && offsetof(Src_00c91c50, b_340) == 0x340);
static_assert(sizeof(Dst_00c91c50) == 0xf0 && offsetof(Dst_00c91c50, b_e0) == 0xe0);
static_assert(offsetof(Dst_00c91c50, p58) == 0x58 && offsetof(Dst_00c91c50, p6c) == 0x6c);
static_assert(offsetof(Dst_00c91c50, f_90) == 0x90);
void FnvWorld::copyConfiguration(hkpWorld* world, hkpWorldCinfo* config)
{
    reinterpret_cast<Src_00c91c50*>(world)->hkpWorld_getCinfo(reinterpret_cast<Dst_00c91c50*>(config));
}
'''


def context_listeners(source):
    source = '#include <hkpWorld.h>\n#include "fnv_win32_hk_world_listeners.h"\n' + source
    for action in ('add', 'remove'):
        for kind in ('Entity', 'Phantom', 'Action', 'Constraint'):
            name = action + kind + 'Listener'
            call = 'w->hkpWorld_' + name + '('
            assert source.count(call) == 1
            source = source.replace(call, 'FnvWorld::' + name + '(reinterpret_cast<hkpWorld*>(w), ')
    source = source.replace('w->IncrementCounter();', 'reinterpret_cast<hkpWorld*>(w)->lock();')
    source = source.replace('w->hkpWorld_unlock();', 'reinterpret_cast<hkpWorld*>(w)->unlock();')
    # Replace the redundant one-method context views, not the inspection
    # bodies or their outstanding snapshot dependencies.
    for first, last, count in (
        ('struct Prefix\n{\n    virtual void slot();\n    unsigned int f04;',
         'static_assert(sizeof(hkProcessContext)', 2),
        ('struct CD2050World\n', 'struct S_00cd2080_Listener\n', 1),
        ('struct CD2210Listener;', 'struct CD22Listener\n', 2),
        ('struct SpawnedCallee\n', 'extern const char DAT_010cb2c0[] =', 2),
    ):
        a = source.index(first)
        b = source.index(last, a)
        if source[a:b].count('// @fnv ') != count:
            raise ValueError('Review context boundaries at ' + first)
        source = source[:a] + source[b:]
    # Both inspection paths consume a C929E0 result. Preserve that real
    # dependency until the system builder is implemented.
    source = '#include "fnv_win32_hk_inspection.inl"\n#include "fnv_win32_hk_config_copy.h"\n' + source
    source = source.replace('w->hkpWorld_getCinfo(e);',
                            'FnvWorld::copyConfiguration(reinterpret_cast<hkpWorld*>(w), reinterpret_cast<hkpWorldCinfo*>(e));')
    for start, end, replacement in (
        ('struct S_00cd2080_Lists\n', 'struct S_00cd2080_Class\n',
         'struct S_00cd2080_Param;\n'),
        ('struct CD22Table\n', 'struct CD22Owner\n',
         'struct CD22Registry;\n\n'),
        ('    S_00cd2080_Lists* lists =', '\n}',
         '''    FnvPhysics::inspect(reinterpret_cast<hkpWorld*>(w)->getWorldAsOneSystem(),
                        &S_00cd2080_Listener::onEvent, pListener0, pListener1, pListener3, pListener2);'''),
        ('    CD22Table* tbl =', '    reinterpret_cast<hkpWorld*>(w)->unlock();',
         '''    FnvPhysics::inspect(reinterpret_cast<hkpWorld*>(w)->getWorldAsOneSystem(),
                        &CD22Listener::Notify, &m_5c, &m_60, &m_68, &m_64);
'''),
    ):
        a = source.index(start)
        b = source.index(end, a)
        if '// @fnv ' in source[a:b]:
            raise ValueError('Review inspection boundaries at ' + start)
        source = source[:a] + replacement + source[b:]
    # C90B80 initializes the 0xf0-byte slot in place. The same type must
    # destroy each removed record and each remaining record during CD2690.
    source = '#include "fnv_win32_hk_snapshot_config.h"\n' + source
    for first, last, name in (
        ('struct S_00cd2080_Element\n', 'struct S_00cd2080_Param;', 'S_00cd2080_Element'),
        ('struct CD22Elem\n', 'struct CD22Array\n', 'CD22Elem'),
        ('class ElementD269\n', 'class FUN_00cd2690 :', 'ElementD269'),
    ):
        a = source.index(first)
        b = source.index(last, a)
        assert '// @fnv ' not in source[a:b]
        source = source[:a] + 'using ' + name + ' = SnapshotConfig;\n\n' + source[b:]
    source = source.replace('pNewElem->FUN_00c90b80();', '::new (pNewElem) SnapshotConfig;')
    source = source.replace('reinterpret_cast<hkpWorldCinfo*>(e)', 'e')
    marker = 'class FUN_00cd2690 :'
    source = source.replace(marker, '''#include "fnv_win32_hk_context_worlds.inl"

void FnvPhysics::ContextView::addForInspection(hkpWorld* w)
{
    reinterpret_cast<CD22Object*>(this)->hkpPhysicsContext_addForInspection(reinterpret_cast<CD22Registry*>(w));
}

void FnvPhysics::ContextView::removeFromInspection(hkpWorld* w)
{
    reinterpret_cast<S_00cd2080_Class*>(this)->hkpPhysicsContext_removeFromInspection(reinterpret_cast<S_00cd2080_Param*>(w));
}

''' + marker)
    source = source.replace('    void hkpPhysicsContext_removeWorld(void* oldWorld);\n', '')
    return source.replace('        hkpPhysicsContext_removeWorld(m_kTrackedObjects[i]);',
                          '''        reinterpret_cast<FnvPhysics::ContextView*>(this)->removeWorld(
            static_cast<hkpWorld*>(m_kTrackedObjects[i]));
    static_assert(offsetof(FUN_00cd2690, m_kTrackedObjects) == 0x6c);
    static_assert(sizeof(FUN_00cd2690) == sizeof(FnvPhysics::ContextView));''')



def physics_name(source, path):
    # CD2890, both E0F800 variants and E0F340 all use the very same
    # read-only string. E0F340 already declares the const global correctly.
    if path == CONTEXT:
        start = source.index('struct CD2890Class\n')
        stop = source.index('struct EmptyArray', start)
        return source[:start] + '''extern const char DAT_010cb2c0[] = "Physics";

struct CD2890World
{
    virtual const char* getType() const;
};

// @fnv 0x00cd2890
const char* CD2890World::getType() const
{
    return DAT_010cb2c0;
}

''' + source[stop:]
    if '/monitorstreamanalyzer/hkmonitorstreamanalyzer' in path and 'namespace fnv_00e0f800 {' in source:
        start = source.index('namespace fnv_00e0f800 {')
        end = source.index('}  // namespace fnv_00e0f800', start)
        block = source[start:end]
        if block.count('extern char DAT_010cb2c0[];') != 1 or block.count('void* m20;') != 1:
            raise ValueError('Review analyzer name field in ' + path)
        block = block.replace('extern char DAT_010cb2c0[];', '').replace('void* m20;', 'const char* m20;')
        return source[:start] + 'extern const char DAT_010cb2c0[];\n' + block + source[end:]
    return source


def debugger_calls(source, path):
    def change(old, new, n=1):
        nonlocal source
        if source.count(old) != n:
            raise ValueError(f'Review debugger calls in {path}: {old}')
        source = source.replace(old, new)

    # CD12E0, CD1330, CD13C0 (twice), CD2470, CD22F0 and CD2530:
    # C85750 returns the thread router; C90940 grows the array via its heap.
    source = re.sub(r'^(?:extern )?void (?:__cdecl )?ResizeAudioStream\([^;\n]*\);\n',
                    '', source, flags=re.M)
    if path == DEBUGGER:
        change('ResizeAudioStream(router->m_heap,', 'hkArrayUtil::_reserveMore(router->heap(),')
        change('void* heap = hkMemoryRouter::getInstance().m_heap;',
               'hkMemoryAllocator& heap = hkMemoryRouter::getInstance().heap();')
        change('fnv_00cd1330::ResizeAudioStream(heap,', 'hkArrayUtil::_reserveMore(heap,')
        change('ResizeAudioStream(router.m_heap,', 'hkArrayUtil::_reserveMore(router.heap(),')
        change('    hkVisualDebuggerTrackedObject& e =', '''    static_assert(sizeof(hkVisualDebuggerTrackedObject) == 12);
    static_assert(offsetof(hkVisualDebugger, m_trackedObjects) == 0x28);
    static_assert(offsetof(hkVisualDebugger, m_trackCallbacks) == 0x34);
    static_assert(offsetof(hkVisualDebugger, m_trackCallbackHandles) == 0x40);
    hkVisualDebuggerTrackedObject& e =''')
        return source

    source = '#include <hkVisualDebugger.h>\n#include <hkMemoryRouter.h>\n' + source
    # CD2690, CD27F0 and CD2900 all fetch the heap at router+10.
    # Stream arrays free capacity through slot 4; the scalar delete uses slot 2.
    a = source.index('namespace fnv_00cd27f0 {')
    b = source.index('struct FUN_00cd2900_owner\n', a)
    source = source[:a] + '''static_assert(sizeof(hkProcessContext) == 0x50);
static_assert(offsetof(hkProcessContext, m_monitorStreamBegins) == 8);
static_assert(offsetof(hkProcessContext, m_monitorStreamEnds) == 0x2c);
static inline void clearMonitorArray(InplaceArray6& stream)
{
    auto& heap = hkMemoryRouter::getInstance().heap();
    unsigned flags = stream.capacityAndFlags;
    stream.size = 0;
    if (!(flags & 0x80000000u))
        heap.bufFree(stream.data, (flags & 0x3fffffffu) * sizeof(void*));
    stream.data = nullptr;
    stream.capacityAndFlags = 0x80000000u;
}

// @fnv 0x00cd27f0
hkProcessContext::~hkProcessContext() throw()
{
    clearMonitorArray(m_monitorStreamEnds);
    clearMonitorArray(m_monitorStreamBegins);
}

namespace fnv_00cd2900 {
''' + source[b:]
    change('        Manager* manager = hkMemoryRouter_getInstance();\n'
           '        manager->iface->deleteObject(this, unk04);',
           '        hkMemoryRouter::getInstance().heap().blockFree(this, unk04);')
    change('physicsContextHeap(hkMemoryRouter_getInstance())', 'hkMemoryRouter::getInstance().heap()')
    change('extern AllocatorState* __cdecl hkMemoryRouter_getInstance();\n', '', 2)
    a = source.index('inline hkMemoryAllocator& physicsContextHeap(')
    source = source[:a] + source[source.index('template <typename T>', a):]
    a = source.index('struct AllocatorState\n')
    source = source[:a] + source[source.index('struct PointerArray\n', a):]
    change('AllocatorState* state = hkMemoryRouter_getInstance();',
           'auto& state = hkMemoryRouter::getInstance();')
    change('AllocatorState* holder = hkMemoryRouter_getInstance();',
           'auto& holder = hkMemoryRouter::getInstance();', 2)
    change('ResizeAudioStream(state->allocator,', 'hkArrayUtil::_reserveMore(state.heap(),')
    change('ResizeAudioStream(holder->allocator,', 'hkArrayUtil::_reserveMore(holder.heap(),', 2)

    # CD10A0: retain the callback ABI and the original -50/-54/-58/-5C
    # receiver adjustments. The value is the object, not an object ID.
    source, count = re.subn(r'struct (?:Owner|CD1FA0Target|FUN_00cd10a0_Class)\n'
                            r'\{\n    void UntrackObject\([^;]*\);\n};\n', '', source)
    if count != 4:
        raise ValueError('Review the debugger removal receivers')
    change('Owner* owner = *(Owner**)', 'hkVisualDebugger* owner = *(hkVisualDebugger**)', 2)
    change('(*(Owner**)', '(*(hkVisualDebugger**)')
    change('CD1FA0Target* m_target;', 'hkVisualDebugger* m_target;', 2)
    change('FUN_00cd10a0_Class*', 'hkVisualDebugger*', 2)
    change('->UntrackObject(value);', '->removeTrackedObject(reinterpret_cast<void*>(value));', 3)
    change('->UntrackObject(constraint);', '->removeTrackedObject(constraint);')
    change('->UntrackObject((int)&this->m_elements[idx]);', '->removeTrackedObject(&this->m_elements[idx]);')
    # CD1F70 tags the phantom with the address of its embedded collidable,
    # not the four bytes stored there. Its listener starts 0x54 past the owner.
    start = source.index('struct CD1F70Stats\n')
    stop = source.index('class CD1F70Primary\n', start)
    source = source[:start] + 'struct CD1F70Stats;\nextern hkClass g_0126902c;\n' + source[stop:]
    change('CD1F70Collection* m_kPhantoms;', 'hkVisualDebugger* m_kPhantoms;')
    change('// If the collection pointer is set, forwards stats to its child-stats collector under the "Phantoms" name.',
           '''static_assert(sizeof(CD1F70Primary) == 0x58 && offsetof(CD1F70Primary, m_kPhantoms) == 4);
static_assert(sizeof(CD1FA0Primary) == 0x58 && offsetof(CD1FA0Primary, m_target) == 4);''')
    change('m_kPhantoms->AddStat(stats, g_CD1F70Parent, "Phantoms", &stats->m_childStats);',
           '''m_kPhantoms->addTrackedObject(stats, &g_0126902c, "Phantoms",
                                     reinterpret_cast<unsigned long>(stats) + 0x10);''')
    change('// @fnv 0x00cd2080', '''static_assert(offsetof(S_00cd2080_Class, m_target) == 0x0c);
static_assert(offsetof(S_00cd2080_Class, m_elements) == 0x78);
static_assert(sizeof(S_00cd2080_Element) == 0xf0);
// @fnv 0x00cd2080''')
    return source
