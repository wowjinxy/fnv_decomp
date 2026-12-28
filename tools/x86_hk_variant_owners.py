"""Win32: leave the Havok entry points with their mapped translation units."""
from x86_curve_owners import definition
from x86_doors import edit


ROOT = 'src/havok/'
AGENT = ROOT + 'physics/collide/agent/'
STREAM = AGENT + 'compoundagent/bvtreestream/hkpbvtreestreamagent_gs_ehsc_nogs_noehsc_variant'
CLOSEST = ('00d2dd50', '__stdcall FUN_00d2dd50(void* a, void* b, void* c, void* d)')
EXTRA = {
    ROOT + 'common/base/math/swepttransform/hkswepttransformutil_gs_nogs_variant_rtm_variant.cpp':
        ('00cf20d0', '__cdecl hkSweptTransformUtil_warpToPosition(const __m128* source, TransformData* data)'),
    ROOT + 'common/internal/geometryprocessing/hkgeometryprocessing_gs_nogs_variant_rtm_variant.cpp':
        ('00de9650', 'Geometry_MapCoordinatesToSphere(SphereInput276* in, SphereOutput276* out)'),
    # hkversionutil.cpp uses the router's heap() for both reserve and release.
    ROOT + 'common/serialize/version/hkversionutil_ehsc_noehsc_variant.cpp':
        ('00dc1230', '__cdecl VisitObjectList(int iList, int iFlags)'),
    # Both unreferenced stdcall wrappers duplicate the mapped stream
    # agent virtual forwarding all four arguments to 00D31110.
    STREAM + '.cpp': CLOSEST,
    STREAM + '_rtm_variant.cpp': CLOSEST,
    AGENT + 'convexagent/spheresphere/hkpspheresphereagent_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp':
        ('00d3f6a0', '__cdecl hkpSphereSphereAgent_staticGetPenetrations('
                     'void* bodyA, void* bodyB, void* input, void* collector)'),
}


def hk_variant_owners(text, path):
    if path not in EXTRA:
        return text
    address, signature = EXTRA[path]
    marker = '// @fnv 0x' + address
    body = definition(text, 'extern "C" void ' + signature + '\n')
    first = text.index(marker)
    last = text.index(body, first)
    if any(not line.startswith('//') for line in text[first:last].splitlines()):
        raise ValueError(f'{path}: unexpected declarations before {address}')
    return edit(text, text[first:last] + body, '// ' + address + ' is supplied by the mapped owner.')
