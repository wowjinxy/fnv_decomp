"""Keep compiler-matching harnesses out of the native Win32 game."""
import hashlib

from x86_curve_owners import definition


# These tiny test drivers only feed artificial values to the actual
# functions. None is mapped in units.json or referenced by the game.
# Never drop a unit or its real function together with a harness.
DRIVERS = {
    'src/havok/animation/animation/animation/waveletcompressed/hkawaveletcompressedanimation.cpp':
        ('void caller()', '175de493c83a367ff294cf7e00bfdb3d9ac67aa07c985c6f43382cb99eeb78a6'),
    'src/havok/physics/utilities/dynamics/inertia/hkpinertiatensorcomputer.cpp':
        ('void caller()', 'a9bcf7c0a9e3d1e713f25afa243ee96a4b8289f1b508214b09405770d8c98f71'),
    'src/staging/blk_00cc0000_o2.cpp':
        ('void caller()', '9403a924da0f505f20718c803b317be101eba09d6e31388f0418446487deb713'),
    'src/staging/blk_00d40000_o2.cpp':
        ('void caller()', '42f747f6418948b08162211bad80036375e35238dd41cba49c31908f84d13be2'),
    'src/staging/blk_00dc0000_o2.cpp':
        ('void caller()', '779f0b217151c6099052dda7aef14c5325bc6f772745ed61384ce0ef9719df01'),
    'src/havok/physics/collide/util/hkpcollidecapsuleutil.cpp':
        ('void dummy_caller()', '5cc745d6ec0c82dc6939ba15ef75926b8fef8e3d7380103d59776e956dce7bcf'),
    'src/staging/blk_00de0000_o2.cpp':
        ('void dummy_caller(void)', 'cb9956576ad1c7cd75c79d48995f145a12913750ea115f9ab9bedc9001cd5a9c'),
    'src/havok/physics/utilities/serialize/hkpphysicsdata.cpp':
        ('void probeCaller()', 'eff980976ea8afe0ee0bfc01bd25f8da734bf867e014606c02a8727c0d72cce9'),
    'src/staging/blk_00ea0000_o2.cpp':
        ('void probeCaller()', 'd29c53b9e06c111a26898c0fdc05ccdf28a1bdbae26e82659ba1d7b249bd09f1'),
    'src/staging/blk_00d60000_od_o2_nood_variant.cpp':
        ('extern "C" __declspec(noinline) void d6c030_dummy_caller(void)', '6e248b9698a572eca0cc846be60ab39b4a348789eaf410178679928d311e71d9'),
    'src/staging/blk_00d60000_od_o2_nood_variant_rtm_variant.cpp':
        ('extern "C" __declspec(noinline) void d6c030_dummy_caller(void)', '6e248b9698a572eca0cc846be60ab39b4a348789eaf410178679928d311e71d9'),
    'src/havok/physics/dynamics/world/util/hkpworldagentutil.cpp':
        ('int main()', 'e95033b8c8e887475055e7dee03ccc423342347498ec52105076d24e25b9f61b'),
    'src/staging/blk_00e20000_o2.cpp':
        ('int main(void)', 'c7affaaff4ace46bdd6f76198acd5311d2a2deb8ab1a460f0092e141a07148a0'),
    'src/staging/blk_00e20000_o2_rtm_variant.cpp':
        ('int main(void)', 'c7affaaff4ace46bdd6f76198acd5311d2a2deb8ab1a460f0092e141a07148a0'),
}


# The original probes forced emission of nine file-local mapped
# routines. Give those definitions ordinary linkage in the port.
ENTRY_POINTS = {
    'hkawaveletcompressedanimation.cpp': 'static __declspec(noinline) unsigned short hkaWaveletCompressedAnimation_SwapUnsignedShortByteOrder(',
    'blk_00cc0000_o2.cpp': 'static __declspec(noinline) T* getAnyNonFixedIsland(',
    'blk_00d40000_o2.cpp': 'static __declspec(noinline) void resetGskManifold(',
    'blk_00dc0000_o2.cpp': 'static __declspec(noinline) void CopyFloatsFromBytes(',
    'hkpcollidecapsuleutil.cpp': 'static __declspec(noinline) void hkVector4_UpdateFields_00cd6120(',
    'blk_00de0000_o2.cpp': 'static __declspec(noinline) void WriteFloatToVector(',
    'hkpphysicsdata.cpp': 'static __declspec(noinline) void tryMoveEntity(',
    'blk_00ea0000_o2.cpp': 'static __declspec(noinline) void Case00(',
    'blk_00d60000_od_o2_nood_variant.cpp': 'static __declspec(noinline) void Runtime_UpdateState_00d6c030(',
}


def separate_drivers(text, path):
    if path not in DRIVERS:
        return text
    signature, expected = DRIVERS[path]
    driver = definition(text, signature)
    if hashlib.sha256(driver.encode()).hexdigest() != expected:
        raise ValueError('Recheck compiler test driver in ' + path)
    entry = ENTRY_POINTS.get(path.rsplit('/', 1)[-1])
    if entry:
        if text.count(entry) != 1:
            raise ValueError('Recheck mapped routine in ' + path)
        text = text.replace(entry, entry[len('static '):], 1)
    return text.replace(driver, '\n' * driver.count('\n'), 1)
