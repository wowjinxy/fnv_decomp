"""PC A645B0 queues one object link. The native stream reset clears the entire graph."""
import re

# Source, containing function, and exact PC calls. Other ResetStreamState uses
# (notably the real stream lifecycle) must not be redirected by name.
LOADERS = {
    'src/bsshader/bsshaderpplightingproperty.cpp':
        (0xb68dc0, (0xb68dfd,)),
    'src/fallout_shared/globalfunc_o2_variant.cpp':
        (0xc86790, (0xc8679a,)),
    'src/gamebryo2.2/corelibs/nianimation/nifloatcontroller.cpp':
        (0xa57970, (0xa5797d,)),
    'src/gamebryo2.2/corelibs/nianimation/nifloatextradatacontroller.cpp':
        (0xa4fbd0, (0xa4fbe9,)),
    'src/gamebryo2.2/corelibs/nianimation/nifloatsextradatacontroller.cpp':
        (0xa4f150, (0xa4f194,)),
    'src/gamebryo2.2/corelibs/nianimation/nimaterialcolorcontroller.cpp':
        (0xa4b7c0, (0xa4b82a,)),
    'src/gamebryo2.2/corelibs/nianimation/nipathinterpolator.cpp':
        (0xa3ed90, (0xa3ee64, 0xa3ee6b)),
    'src/gamebryo2.2/corelibs/nianimation/nitransformcontroller_o2_variant.cpp':
        (0xa36190, (0xa361a9,)),
    'src/gamebryo2.2/corelibs/nianimation/niviscontroller.cpp':
        (0xa44d20, (0xa44d39,)),
    'src/gamebryo2.2/corelibs/niconsolerenderer/niconsolepersistentsrctexturerendererdata.cpp':
        (0xa47660, (0xa476aa, 0xa47752)),
    'src/gamebryo2.2/corelibs/niconsolerenderer/niconsolepersistentsrctexturerendererdata_od_variant.cpp':
        (0xc36040, (0xc36056,)),
    'src/gamebryo2.2/corelibs/nimain/nicollisionobject.cpp':
        (0xa80fd0, (0xa80fdd,)),
    'src/gamebryo2.2/corelibs/nimain/niskininstance.cpp':
        (0xa86340, (0xa8634d, 0xa86360, 0xa86367)),
    'src/gamebryo2.2/corelibs/nimain/nisourcecubemap.cpp':
        (0xa612a0, (0xa61342,)),
    'src/gamebryo2.2/corelibs/nimain/nitextureeffect.cpp':
        (0xa93140, (0xa9321d,)),
    'src/gamebryo2.2/corelibs/nimain/nitexturingproperty.cpp':
        (0xa6b640, (0xa6b64f,)),
    'src/gamebryo2.2/corelibs/nimain/nitimecontroller.cpp':
        (0xa6d5e0, (0xa6d5f2, 0xa6d6b3)),
    'src/gamebryo2.2/corelibs/niparticle/nipsyscollider.cpp':
        (0xc32840, (0xc328db, 0xc328e2, 0xc328e9)),
    'src/gamebryo2.2/corelibs/niparticle/nipsyscolormodifier.cpp':
        (0xc2cf90, (0xc2cf9d,)),
    'src/gamebryo2.2/corelibs/niparticle/nipsysdragmodifier.cpp':
        (0xc2c450, (0xc2c461,)),
    'src/gamebryo2.2/corelibs/niparticle/nipsysemitterctlr.cpp':
        (0xc1bdf0, (0xc1bdfd,)),
    'src/gamebryo2.2/corelibs/niparticle/nipsysmodifier.cpp':
        (0xc318b0, (0xc3190d,)),
    'src/gamebryo2.2/corelibs/niparticle/nipsysplanarcollider.cpp':
        (0xc29770, (0xc29781,)),
    'src/gamebryo2.2/corelibs/niparticle/nipsyssphericalcollider.cpp':
        (0xc28070, (0xc28080,)),
    'src/gamebryo2.2/corelibs/niparticle/nipsysvolumeemitter.cpp':
        (0xc31b20, (0xc31b2d,)),
    'src/staging/blk_00c40000_od.cpp':
        (0xc46ca0, (0xc46cb6,)),
}


def stream_link_reads(text, path):
    if path not in LOADERS:
        return text
    owner, sites = LOADERS[path]
    hits = []
    current = None
    for line in text.splitlines():
        if line.startswith('// @fnv '):
            current = int(line.split()[2], 16)
        if 'ResetStreamState(' in line:
            if current != owner or not re.fullmatch(r'\s*\w+(?:\.|->)ResetStreamState\(\);\s*', line):
                raise ValueError(f'Review stream operation in {path}: {line}')
            hits.append(line)
    if len(hits) != len(sites):
        raise ValueError(f'Review link count in {path}')
    return text.replace('ResetStreamState(', 'ReadLinkID(')
