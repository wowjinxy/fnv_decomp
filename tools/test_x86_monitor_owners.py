"""Check generated Win32 monitor ownership and navigate a sample tree."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_monitor_owners import BASE, FULL, TEXTURE, COMMON


def run():
    owner, sample, texture = map(source, (BASE + '.cpp', FULL, TEXTURE))
    for signature in COMMON:
        assert [s.count('\n' + signature) for s in (owner, sample, texture)] == [1, 0, 0]
    assert '\n__declspec(noinline) int __cdecl getNodeSampledAtTick(' in sample
    assert 'getTimerLimits(const MonNodeList&' in sample
    assert 'getTimerLimits(const MonNodeList&' not in texture
    assert 'getTimerLimits(const Se0e0c0_ArrayBaseLocalForm' in texture
    assert 'static __forceinline void renderTextureColumns(' in texture
    assert 'hkMonitorStreamAnalyzer_writeStatisticsDetailsToTexture(' in texture
    begin = owner.index('struct S_00e0c750_Keys')
    end = owner.index('struct E0CC40Node', begin)
    code = '#include <cassert>\n' + owner[begin:end] + r'''
int main() {
    using Node = S_00e0c750_Node;
    Node root{}, left{}, right{}, leaf{};
    Node* roots[] = {&left, &right};
    Node* children[] = {&leaf};
    root.m_children = roots;
    root.m_numChildren = 2;
    left.m_parent = right.m_parent = &root;
    left.m_children = children;
    left.m_numChildren = 1;
    leaf.m_parent = &left;
    S_00e0c750_Keys up{true}, down{false, true}, collapse{false, false, true};
    S_00e0c750_Keys expand{false, false, false, true};
    auto move = hkMonitorStreamAnalyzer_navigateMonitors;
    assert(!move(&up, nullptr));
    assert(move(&down, &left) == &right);
    assert(move(&expand, &left) == &left && left.m_expanded);
    assert(move(&down, &left) == &leaf);
    assert(move(&down, &leaf) == &right);
    assert(move(&up, &right) == &leaf);
    assert(move(&up, &leaf) == &left);
    assert(move(&collapse, &leaf) == &left && !left.m_expanded);
    assert(move(&up, &right) == &left);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-monitor-') as tmp:
        cpp = Path(tmp) / 'tree.cpp'
        cpp.write_text(code, encoding='ascii')
        for mode in ('Od', 'O2'):
            exe = cpp.with_name(mode + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + mode,
                            str(cpp), '/Fe' + str(exe)], env=env, cwd=tmp, check=True)
            assert is_native_image(exe, 'x86')
            subprocess.run([str(exe)], cwd=tmp, check=True, timeout=10)
            release_image(exe)
            print(mode, 'Win32 monitor ownership and navigation passed')


if __name__ == '__main__':
    run()
