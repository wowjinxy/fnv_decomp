"""Assign the shared Win32 E40000 routines to their mapped units."""
import hashlib


OWNER = 'src/staging/blk_00e40000_o2.cpp'
VARIANTS = tuple(OWNER[:-4] + suffix + '.cpp' for suffix in (
    '_decl_variant_ob1_variant', '_fpfast_variant_rtm_variant', '_gs_nogs_variant',
    '_gs_nogs_variant_rtm_variant', '_rtm_variant',
))

VECTORS = (
    'FourComponentVector::FourComponentVector(',
    '__declspec(noinline) Vec4f::Vec4f(',
    '__declspec(noinline) float Vec4f::operator[](',
    '__declspec(noinline) float& Vec4f::operator[](',
)
KNOTS = (
    'KeyedPointerEntry* KeyedPointerEntry::InitializeFields_00e49080(',
    'void Owner::AccumulateControlPointStatistics(',
    '__declspec(noinline) Quat4::Quat4(',
    '__declspec(noinline) KnotVector::KnotVector(',
    '__declspec(noinline) KnotVector& KnotVector::FUN_00e53180(',
    '__declspec(noinline) KnotVector& KnotVector::ComputeValue_00e531a0(',
    '__declspec(noinline) KnotVector& KnotVector::SubtractFourComponents(',
    '__declspec(noinline) KnotVector& KnotVector::FUN_00e53200(',
    '__declspec(noinline) KnotVector& KnotVector::DivideByScalar(',
    '__declspec(noinline) KnotVector KnotVector::ScaleCopy(',
    '__declspec(noinline) Vertex4::Vertex4(',
    '__declspec(noinline) Vertex4* Vertex4::FUN_00e53180(',
)
COMPONENT = '__declspec(noinline) FUN_00e53160::FUN_00e53160('
CURVES = (
    '__declspec(noinline) CurvePoint::CurvePoint(',
    '__declspec(noinline) float& CurvePoint::GetElementAddress_00e53590(',
    '__declspec(noinline) V4Init_00e53160*\nV4Init_00e53160::FUN_00e53160(',
    'void Container::hkpCollisionFilterList_addCollisionFilter(',
    'KnotVector hkaNURBS_CurvePoint(int a,',
    '__declspec(noinline) void __cdecl ProcessGeometryPasses(int m, const S00e58310_Array',
    '__declspec(noinline) void __cdecl hkaNURBS_GlobalCurveApproxErrBnd_00e58310(',
)


def copies(path):
    if path not in VARIANTS:
        return ()
    result = VECTORS
    if path in VARIANTS[2:]:
        result += KNOTS
    if path in (VARIANTS[2], VARIANTS[4]):
        result += (COMPONENT,)
    if path == VARIANTS[4]:
        result += CURVES
    return result


def definition(text, signature):
    prefix = '\n' + signature
    if text.count(prefix) != 1:
        raise ValueError(f'Expected one definition: {signature}')
    start = text.index(prefix) + 1
    # These pinned functions use both one-line constructor initializers
    # and multi-line bodies. Never scan through the next declaration.
    level = 0
    for pos in range(text.index('{', start), len(text)):
        level += (text[pos] == '{') - (text[pos] == '}')
        if not level:
            return text[start:pos + 1]
    raise ValueError(f'Unterminated definition: {signature}')


# All 65 copies have the same Win32 bytes and COFF relocation targets
# as their corresponding definitions in 2880. Pin just the audited
# bodies, not unrelated code in these large translation units.
def canonical(body):
    return ' '.join(body.replace('afBoundRadius', 'fRadius').split())


PINS = {
    4: 'f4178c32f0b8fdce2b77bb9830bb6c4c996f6bf134324db40578498697de50fb',
    17: 'ecaf7ee06db01fca41897c040a55a8d970295d7cea50b60aac4eaf7498c6ef28',
    16: '198475eb45143ca3fc60f4b82fe64b30b988e88b5ff31a69c976e8eebb177c95',
    24: 'ae8c0231ada21a2a41c82a55bfa5adc530b4052209f55e00dd0aa92d8021f3c4',
}


# The PC factorial table, two-way knot scan and four-at-a-time minimum
# loop are mapped to 2880. The vector subtraction copy belongs to 2885.
# Both already declare the other unit's functions before using them.
MATH = (
    'int __cdecl Factorial(int count)\n{',
    'int __cdecl GetRunLength(int lo, int hi, float** arr)\n{',
    'int __cdecl hkaNURBS_MinIndex(float **arr, int len)\n{',
)
RTM_MATH = (
    '__declspec(noinline) int __cdecl Factorial(int n) {',
    '__declspec(noinline) int GetRunLength(int index, int last, float** samples)\n{',
    '__declspec(nothrow) __declspec(noinline) int __cdecl hkaNURBS_MinIndex(float** arr,int len) {',
)
UPDATE = 'KnotVector KnotVector::UpdateState_00e532b0(const KnotVector& other) const'
UPDATE_COPY = '__declspec(noinline) KnotVector KnotVector::UpdateState_00e532b0(const KnotVector& v) const'


def curve_owners(text, path):
    if path != OWNER and path not in VARIANTS:
        return text
    # The base has a second namespace-local KnotVector. Use only the
    # first, global set, never the fnv_00e57620 namespace's distinct members.
    if path == OWNER:
        global_part, sep, _ = text.partition('namespace fnv_00e57620 {')
        if not sep:
            raise ValueError('Missing fnv_00e57620 namespace')
        bodies = [definition(global_part if 'KnotVector::' in sig else text, sig)
                  for sig in copies(VARIANTS[4])]
    else:
        bodies = [definition(text, sig) for sig in copies(path)]
    digest = hashlib.sha256('\n'.join(map(canonical, bodies)).encode()).hexdigest()
    if digest != PINS[len(bodies)]:
        raise ValueError(f'{path}: recheck E40000 ownership')
    if path != OWNER:
        for body in bodies:
            text = text.replace(body, '\n' * body.count('\n'), 1)
    if path == OWNER:
        # Leave the separate fnv_00e53130::Factorial and namespace-local
        # knot implementation alone.
        definition(text.partition('namespace fnv_00e53130 {')[0], MATH[0])
        for sig in MATH[1:]:
            definition(text, sig)
        text = text.replace(definition(global_part, UPDATE_COPY), '', 1)
    elif path == VARIANTS[4]:
        definition(text, UPDATE)
        for sig in RTM_MATH:
            body = definition(text, sig)
            text = text.replace(body, '\n' * body.count('\n'), 1)
    return text
