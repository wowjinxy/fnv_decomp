"""Win32 geometry: retain identical shared methods in the mapped base."""
import hashlib

from x86_curve_owners import definition


OWNER = 'src/havok/common/internal/convexhull/hkgeometryutility.cpp'
RTM = OWNER[:-4] + '_rtmfull_variant.cpp'
SHARED = (
    'void __cdecl InitAndSetB(void* a1,',
    'void __cdecl hkGeometryUtility_createConvexGeometry(',
    'void SubtractFromW(',
    'void __cdecl hkGeometryUtility_createGeometryFromPlaneEquations(',
    'void __cdecl hkGeometryUtility_createVerticesFromPlaneEquations(const void* shape, D5C110VertexArray& vertices)\n{',
    'unsigned char S00d5ad60_cls::S00d5ad60_call(',
    'int __cdecl S00d5ad90_Wrap(',
    'void hkGeometryUtility_calcObb(',
    'void obbCaller(',
    'void runProbe(',
)

PINS = {
    OWNER: '85b2f5769bb397feac3732db96ddd3e7d416230449e41c265d4d4eb1fa9bdf7b',
    RTM: '1f208f6530429743b928be132156ea710e39a405fda8bee7eb4fcd1866b55e8c',
}


def geometry_owners(text, path):
    if path not in PINS:
        return text
    bodies = [definition(text, sig) for sig in SHARED]
    if hashlib.sha256('\n'.join(bodies).encode()).hexdigest() != PINS[path]:
        raise ValueError(f'Recheck geometry ownership: {path}')
    # The OBB code has distinct local names; all ten compiled pairs
    # match in bytes and references. D5BB10 belongs to the RTM unit.
    if path == RTM:
        for body in bodies:
            text = text.replace(body, '\n' * body.count('\n'), 1)
    return text
