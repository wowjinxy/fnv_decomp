"""Test the Win32 shader keys in the native registry without invoking any factories."""
import re
from test_x86_actor_stop import source
from test_x86_pair_map import check
from x86_curve_owners import definition
from x86_shader_loaders import MANAGER, SHADER_KEYS


def run():
    text = source(MANAGER)
    routine = definition(text, 'void BSShaderManager_RegisterStreamables()')
    pairs = re.findall(r'NiStream::RegisterObjectLoader\(([^,]+), ([\w:]+)\);', routine)
    assert len(pairs) == 20
    assert [k for k, _ in pairs if k.startswith('g_')] == ['g_' + k + '_arg0' for k, _ in SHADER_KEYS]
    assert pairs[5] == ('"NoFaderShaderProperty"', pairs[3][1])
    assert pairs[17] == ('"BSFadeNode"', 'BSFadeNode::CreateObject')
    names = dict(('g_' + k + '_arg0', n) for k, n in SHADER_KEYS)
    arrays = [f'extern const char {k}[] = "{n}";' for k, n in names.items()]
    assert all(text.count(a) == 1 for a in arrays)
    assert names[pairs[11][0]] == 'BSTextureData'
    assert names[pairs[7][0]] == 'BSShaderNoLightingProperty'

    # Unique callback identities stand in for the unlinked factories only in this test.
    # Calling a factory is a test failure; registration should just store its address.
    funcs = ['struct BSFadeNode { static NiObject* CreateObject(); };']
    for i, factory in enumerate(dict.fromkeys(f for _, f in pairs)):
        funcs.append(f'NiObject* {factory}() {{ throw {i}; }}')
    tests = []
    for key, factory in pairs:
        name = names.get(key, key.strip('"'))
        tests.append(f'assert(FnvNif::FindFactory("{name}") == {factory});')
    registry = source('tools/x64/fnv_native_nistream.cpp')
    check('shader_loader_keys', '\n'.join([
        '#include <cassert>', registry[:registry.index('void RunPostProcess(')], '}',
        *arrays, *funcs, routine,
        'int main() { NiStream__SDMInit(); BSShaderManager_RegisterStreamables();',
        *tests,
        'assert(!FnvNif::FindFactory("BSShaderAccumulator"));',
        'NiStream::UnregisterObjectLoader("NoFaderShaderProperty");',
        'assert(!FnvNif::FindFactory("NoFaderShaderProperty"));',
        'assert(FnvNif::FindFactory("Lighting30ShaderProperty") == CreateObjectDerived);',
        'NiStream__SDMShutdown(); assert(!FnvNif::FindFactory("BSTextureData")); }',
    ]), headers=('include/NiStream.h',))


if __name__ == '__main__':
    run()
