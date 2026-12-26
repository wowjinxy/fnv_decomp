"""Win32: share the D2EB50 feature flip between both contact output layouts."""
from x64_hk_transformed import PROCESS

TREE = 'src/havok/physics/collide/agent/compoundagent/bvtreestream/hkpbvtreestreamagent.cpp'


def port_feature_cache(s, path):
    if path == TREE:
        start = s.index('struct FUN_00d2eb50_nib')
        end = s.index('namespace fnv_00d2ebb0 {', start)
        if 'void FUN_00d2eb50_cls::SwapFields()' not in s[start:end]:
            raise ValueError(path)
        s = s[:start] + '''// @fnv 0x00d2eb50
void FnvHkFeatureCache::flip()
{
    packedDimensions = static_cast<unsigned char>((packedDimensions << 4) | (packedDimensions >> 4));
    const unsigned char a = countA;
    countA = countB;
    countB = a;

    const unsigned last = countA + countB - 1;
    const unsigned short first = vertices[0];
    vertices[0] = vertices[last];
    vertices[last] = first;
    if ((countA & countB) == 2) {
        const unsigned short second = vertices[1];
        vertices[1] = vertices[2];
        vertices[2] = second;
    }
}

''' + s[end:]
    elif path == PROCESS:
        for base, cache, result in [('ConvexFeaturePairCache', 'HeapContactFeatureCache', 'CollisionContactResults'),
                                    ('Q193', 'Q182', 'Q62')]:
            start = s.index(f'class {base}\n{{')
            end = s.index('\n};', start)
            body = s[start:end]
            if body.count('    inline void flip();') != 1:
                raise ValueError(path)
            s = s[:start] + body.replace(f'class {base}', f'class {base} : public ::FnvHkFeatureCache').replace(
                '\n    inline void flip();', '') + s[end:]
            target = f'void {result}::CollisionCacheState::flip()'
            if s.count(target) != 1:
                raise ValueError(path)
            checks = f'''static_assert(sizeof({cache}) == 16 && alignof({cache}) == 16);
static_assert(offsetof({result}, m_fTimeOfImpact) == 0x3010);
static_assert(offsetof({result}::CollisionCacheState, m_uiCommandId) == 0x20);
static_assert(offsetof({result}::CollisionCacheState, m_kGskCache) == 0x30);
'''
            s = s.replace(target, checks + target)
    else:
        return s
    return '#include "fnv_win32_hk_feature_cache.h"\n' + s
