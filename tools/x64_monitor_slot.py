"""Win32 TLS index for the PC Havok monitor. Do not alias other TLS slots."""
import re


# Verified units with reads of PC 0126835C. Use paths and declaration counts,
# not a general rewrite of types, addresses, TLS wrappers or export names.
_DECLARATIONS = {
    'src/havok/physics/collide/agent/convexagent/spherebox/hkpsphereboxagent_gs_nogs_variant.cpp': 0,
    'src/havok/physics/collide/agent/convexagent/spherecapsule/hkpspherecapsuleagent_gs_nogs_variant_rtm_variant.cpp': 0,
    'src/havok/physics/collide/shape/deprecated/convexpiecemesh/hkpconvexpieceshape.cpp': 1,
    'src/havok/physics/collide/shape/misc/transform/hkptransformshape_gs_ehsc_nogs_noehsc_variant.cpp': 1,
    'src/havok/physics/dynamics/collide/contactlistener/util/hkpcollisioncallbackutil.cpp': 1,
    'src/havok/physics/dynamics/world/simulation/multithreaded/cpu/hkpcpufirejacobiansetupcallbackjob.cpp': 0,
    'src/havok/physics/utilities/visualdebugger/viewer/collide/hkpshapedisplayviewer.cpp': 0,
    'src/havok/physics/utilities/visualdebugger/viewer/collide/hkpshapedisplayviewer_gs_ehsc_nogs_noehsc_variant.cpp': 0,
    'src/havok/animation/animation/animation/deltacompressed/hkadeltacompressedanimation.cpp': 2,
    'src/havok/animation/animation/animation/waveletcompressed/hkawaveletcompressedanimation.cpp': 4,
    'src/havok/common/base/thread/jobqueue/hkjobqueue.cpp': 4,
    'src/havok/physics/collide/agent/compoundagent/bvtree/hkpbvtreeagent_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp': 0,
    'src/havok/physics/collide/agent/compoundagent/shapecollection/hkpshapecollectionagent.cpp': 4,
    'src/havok/physics/collide/agent/convexagent/boxbox/hkpboxboxagent_gs_ehsc_nogs_noehsc_variant.cpp': 2,
    'src/havok/physics/collide/agent/convexagent/boxbox/hkpboxboxagent_gs_nogs_variant.cpp': 1,
    'src/havok/physics/collide/agent/convexagent/capsulecapsule/hkpcapsulecapsuleagent.cpp': 1,
    'src/havok/physics/collide/agent/convexagent/capsulecapsule/hkpcapsulecapsuleagent_gs_ehsc_nogs_noehsc_variant.cpp': 1,
    'src/havok/physics/collide/agent/convexagent/gjk/hkpgskbaseagent.cpp': 1,
    'src/havok/physics/collide/agent/convexagent/spheresphere/hkpspheresphereagent_gs_nogs_variant_rtm_variant.cpp': 2,
    'src/havok/physics/collide/agent/convexagent/spheretriangle/hkpspheretriangleagent.cpp': 2,
    'src/havok/physics/collide/agent/convexagent/spheretriangle/hkpspheretriangleagent_rtm_variant.cpp': 3,
    'src/havok/physics/collide/agent/deprecated/convexlist/hkpconvexlistagent.cpp': 3,
    'src/havok/physics/collide/agent/heightfieldagent/hkpheightfieldagent_gs_ehsc_nogs_noehsc_variant.cpp': 2,
    'src/havok/physics/collide/agent/miscagent/multirayconvex/hkpmultirayconvexagent_gs_ehsc_nogs_noehsc_variant.cpp': 1,
    'src/havok/physics/collide/agent/miscagent/multirayconvex/hkpmultirayconvexagent_rtm_variant.cpp': 1,
    'src/havok/physics/collide/agent3/convexlist3/hkpconvexlistagent3.cpp': 1,
    'src/havok/physics/collide/agent3/machine/nn/hkpagentnnmachine_rtm_variant.cpp': 1,
    'src/havok/physics/collide/agent3/predgskagent3/hkppredgskagent3.cpp': 1,
    'src/havok/physics/collide/filter/null/hkpnullcollisionfilter.cpp': 1,
    'src/havok/physics/collide/query/multithreaded/raycastquery/cpu/hkpcpuworldraycastjob_gs_ehsc_nogs_noehsc_variant.cpp': 1,
    'src/havok/physics/collide/shape/compound/collection/hkpshapecollection.cpp': 3,
    'src/havok/physics/collide/shape/compound/collection/hkpshapecollection_gs_ehsc_nogs_noehsc_variant.cpp': 2,
    'src/havok/physics/collide/shape/compound/tree/mopp/hkpmoppbvtreeshape.cpp': 3,
    'src/havok/physics/collide/shape/convex/convextransform/hkpconvextransformshape.cpp': 2,
    'src/havok/physics/collide/shape/convex/convextranslate/hkpconvextranslateshape.cpp': 1,
    'src/havok/physics/collide/shape/convex/convexvertices/hkpconvexverticesshape.cpp': 1,
    'src/havok/physics/collide/shape/heightfield/plane/hkpplaneshape.cpp': 1,
    'src/havok/physics/dynamics/entity/util/hkpentitycallbackutil.cpp': 9,
    'src/havok/physics/dynamics/phantom/hkpaabbphantom.cpp': 1,
    'src/havok/physics/dynamics/phantom/hkpaabbphantom_gs_ehsc_nogs_noehsc_variant.cpp': 1,
    'src/havok/physics/dynamics/world/hkpworld.cpp': 3,
    'src/havok/physics/dynamics/world/simulation/hkpsimulation.cpp': 5,
    'src/havok/physics/dynamics/world/simulation/multithreaded/cpu/hkpcpubroadphasejob.cpp': 1,
    'src/havok/physics/dynamics/world/simulation/multithreaded/cpu/hkpcpuintegratejob.cpp': 1,
    'src/havok/physics/dynamics/world/simulation/multithreaded/cpu/hkpcpupostcollidejob.cpp': 1,
    'src/havok/physics/dynamics/world/simulation/multithreaded/hkpmultithreadedsimulation.cpp': 1,
    'src/havok/physics/dynamics/world/simulation/multithreaded/hkpmultithreadedsimulation_rtm_variant.cpp': 1,
    'src/havok/physics/dynamics/world/util/aabbtree/hkpaabbtreeworldmanager.cpp': 3,
    'src/havok/physics/dynamics/world/util/aabbtree/hkpaabbtreeworldmanager_gs_ehsc_nogs_noehsc_variant.cpp': 1,
    'src/havok/physics/dynamics/world/util/hkpworldcallbackutil.cpp': 17,
    'src/havok/physics/dynamics/world/util/kdtree/hkpkdtreeworldmanager.cpp': 2,
    'src/havok/physics/utilities/charactercontrol/characterproxy/hkpcharacterproxy_ehsc_noehsc_variant.cpp': 1,
    'src/havok/physics/utilities/visualdebugger/viewer/dynamics/hkpconstraintviewer.cpp': 1,
    'src/havok/physics/utilities/visualdebugger/viewer/dynamics/hkprigidbodycentreofmassviewer.cpp': 1,
    'src/staging/blk_00ca0000_od_o2_gs_nood_nogs_variant.cpp': 1,
    'src/staging/blk_00cc0000_o2.cpp': 2,
    'src/staging/blk_00cc0000_o2_rtm_variant.cpp': 2,
    'src/staging/blk_00cc0000_od_o2_nood_variant_rtm_variant.cpp': 1,
    'src/staging/blk_00ce0000_o2.cpp': 1,
    'src/staging/blk_00ce0000_o2_gs_nogs_variant_rtm_variant.cpp': 1,
    'src/staging/blk_00ce0000_od_o2_nood_variant.cpp': 1,
    'src/staging/blk_00d00000_o2.cpp': 1,
    'src/staging/blk_00d20000_o2.cpp': 1,
    'src/staging/blk_00d20000_o2_gs_nogs_variant.cpp': 1,
    'src/staging/blk_00d20000_o2_rtm_variant.cpp': 1,
    'src/staging/blk_00d20000_od_o2_nood_variant.cpp': 1,
    'src/staging/blk_00d80000_o2.cpp': 8,
    'src/staging/blk_00e40000_o2.cpp': 1,
}

# PC marker writers. Each tuple identifies one declaration and the exact
# number of TlsGetValue expressions, not the number of inlined calls.
_TIMERS = {
    'src/havok/physics/collide/agent/compoundagent/shapecollection/hkpshapecollectionagent.cpp':
        ('DWORD', 'hkMonitorStreamTls', 1),  # D43DC0
    'src/havok/physics/collide/agent/convexagent/gjk/hkpgskbaseagent.cpp':
        ('unsigned long', 'hkMonitorStreamTls', 3),  # DAC0B0
    'src/havok/physics/collide/agent/convexagent/spherebox/hkpsphereboxagent_gs_nogs_variant.cpp':
        ('DWORD', 'hkMonitorStreamTls', 1),  # D3C440
    'src/havok/physics/collide/agent/convexagent/spherecapsule/hkpspherecapsuleagent_gs_nogs_variant_rtm_variant.cpp':
        ('unsigned long', 'g_hkMonitorStreamTls', 1),  # D3E850
    'src/havok/physics/collide/agent/miscagent/multirayconvex/hkpmultirayconvexagent_gs_ehsc_nogs_noehsc_variant.cpp':
        ('DWORD', 'hkMonitorStreamTls', 1),  # D374F0
    'src/havok/physics/collide/shape/deprecated/convexpiecemesh/hkpconvexpieceshape.cpp':
        ('DWORD', 'hkMonitorStreamTls', 1),  # E609C0
    'src/havok/physics/collide/shape/misc/transform/hkptransformshape_gs_ehsc_nogs_noehsc_variant.cpp':
        ('unsigned long', 'hkMonitorStreamTlsIndex', 1),  # CF5CC0
    'src/havok/physics/dynamics/collide/contactlistener/util/hkpcollisioncallbackutil.cpp':
        ('DWORD', 'hkMonitorStreamTls', 1),  # D0AF60
    'src/havok/physics/dynamics/world/simulation/multithreaded/cpu/hkpcpufirejacobiansetupcallbackjob.cpp':
        ('DWORD', 'hkMonitorStreamTls', 2),  # D94C40
}

_SCALAR = re.compile(
    r'\bextern (?:"C(?:\+\+)?" )?(?:volatile )?(?:unsigned(?: int| long)?|int|DWORD|u32) _?DAT_0126835c;'
)


def port_monitor_slot(source, path):
    expected = _DECLARATIONS.get(path)
    if expected is None:
        return source

    def edit(old, new, count=1):
        nonlocal source
        if source.count(old) != count:
            raise ValueError(f'Review monitor slot in {path}: {old}')
        source = source.replace(old, new)

    if path in _TIMERS:
        scalar, key, reads = _TIMERS[path]
        edit(f'extern {scalar} {key};', '')
        edit(f'TlsGetValue({key})', 'TlsGetValue(::DAT_0126835c)', reads)
    source, n = _SCALAR.subn('', source)
    if n != expected:
        raise ValueError(f'Review monitor declarations in {path}: {n} vs {expected}')
    if '/viewer/collide/hkpshapedisplayviewer' in path:
        # D65520 and the unused copy of its inline helper in the variant.
        edit('extern unsigned int g_0126835c;', '')
        edit('TlsGetValue(g_0126835c)', 'TlsGetValue(::DAT_0126835c)')
    if path.endswith('/hkjobqueue.cpp'):
        edit('TlsGetValue(_DAT_0126835c)', 'TlsGetValue(::DAT_0126835c)', 2)
    if path.endswith('/hkpmoppbvtreeshape.cpp'):
        edit('fnv_00d54520::DAT_0126835c', '::DAT_0126835c', 2)
    if path.endswith('/hkppredgskagent3.cpp'):
        edit('TlsGetValue(DAT_0126835c)', 'TlsGetValue(static_cast<const volatile unsigned long&>(::DAT_0126835c))', 2)

    # These three wrappers each carry only a DWORD index at offset zero.
    # Keep the original stream view and read through the same Windows API.
    if path.endswith('/hkpbvtreeagent_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'):
        edit('extern TlsSlotD3<MonitorD3*> DAT_0126835c;', '')
        edit('*DAT_0126835c.getData()', '*static_cast<MonitorD3*>(TlsGetValue(::DAT_0126835c))')
    if path.endswith('/hkpcpuintegratejob.cpp'):
        edit('extern TlsSlot<hkMonitorStream*> DAT_0126835c;', '')
        edit('fnv_00d95cf0::DAT_0126835c.get()', 'fnv_00d95cf0::TlsGetValue(::DAT_0126835c)')
    if path.endswith('/hkpworld.cpp'):
        edit('extern TTLD<hkMonitorStream*>OptMonitorStream__DAT_0126835c; return*OptMonitorStream__DAT_0126835c.getData();',
             'return *static_cast<hkMonitorStream*>(TlsGetValue(::DAT_0126835c));')
        edit('extern unsigned long g_monitorTls;', '')
        edit('TlsGetValue(g_monitorTls)', 'TlsGetValue(::DAT_0126835c)')

    return '#include "fnv_win32_monitor_slot.h"\n' + source
