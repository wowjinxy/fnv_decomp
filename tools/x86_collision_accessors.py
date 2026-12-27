"""Win32 hkpCdBody accessors: use the two shared declarations and one provider."""
import re
from x86_curve_owners import definition


OWNER = 'src/havok/physics/collide/agent3/bvtree3/hkpbvtreeagent3_rtm_variant.cpp'
GETTER = re.compile(
    r'^(?:(?:__forceinline|inline)[ \t]+)?const (?:hkTransform&|hkpShape\*)[ \t]*'
    r'hkpCdBody::get(?:Transform|Shape)\(\)\s*const\s*\{[^{}]*\}', re.M)
KNOWN = {
    'consthkpShape*hkpCdBody::getShape()const{returnm_shape;}',
    'consthkTransform&hkpCdBody::getTransform()const{return*static_cast<consthkTransform*>(m_motion);}',
    'consthkTransform&hkpCdBody::getTransform()const{return*reinterpret_cast<consthkTransform*>(m_motion);}',
    'consthkTransform&hkpCdBody::getTransform()const{return*(consthkTransform*)m_motion;}',
}


SHAPE = 'src/havok/physics/collide/agent/convexagent/gjk/hkppredgskfagent_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'
TREE = 'src/havok/physics/collide/agent3/collectioncollection3/hkpcollectioncollectionagent3_gs_ehsc_nogs_noehsc_variant_rtm_variant.cpp'
FIELD = re.compile(
    r'^(?:(?:__forceinline|inline) )?(?:const \w+\* *|unsigned int |hkpShapeKey |void )'
    r'hkpCdBody::(GetMotionState|getShapeKey|getParent|getRootCollidable|SetCollisionShapeAndKey)\(', re.M)
FIELDS = {
    'GetMotionState': (OWNER, ('returnstatic_cast<consthkMotionState*>(m_motion);',
                               'returnreinterpret_cast<consthkMotionState*>(m_motion);',
                               'return(consthkMotionState*)m_motion;')),
    'getShapeKey': (SHAPE, ('returnm_shapeKey;',)),
    'SetCollisionShapeAndKey': (SHAPE, ('m_shape=shape;m_shapeKey=key;',)),
    'getParent': (TREE, ('returnm_parent;',)),
    'getRootCollidable': (TREE, (
        'consthkpCdBody*body=this;while(body->m_parent){body=body->m_parent;}returnreinterpret_cast<consthkpCollidable*>(body);',
        'consthkpCdBody*body=this;while(body->m_parent)body=body->m_parent;returnreinterpret_cast<consthkpCollidable*>(body);')),
}


def collision_accessors(text, path):
    if 'hkpCdBody::' not in text or 'hkpCdBody.h"' not in text:
        return text
    retained = set()
    for match in list(FIELD.finditer(text)):
        name = match[1]
        body = definition(text, match[0])
        if name == 'SetCollisionShapeAndKey' and 'const hkpShape*' not in body:
            continue  # The hkpShapeV overload is separate.
        owner, known = FIELDS[name]
        if ''.join(body.split('{', 1)[1][:-1].split()) not in known:
            raise ValueError(f'Recheck {name} in {path}')
        if path == owner:
            retained.add(name)
        else:
            text = text.replace(body, '\n' * body.count('\n'), 1)
    if retained != {name for name, (owner, _) in FIELDS.items() if path == owner}:
        raise ValueError(f'Missing collision body provider in {path}')

    # The owner contains both out of line and already includes hkpCdBody.h.
    def replace(match):
        body = match.group()
        key = re.sub(r'\s+', '', body).removeprefix('__forceinline').removeprefix('inline')
        if key.replace('{;return', '{return') not in KNOWN:
            raise ValueError(f'Recheck collision accessors: {path}')
        return body if path == OWNER else '\n' * body.count('\n')

    result, count = GETTER.subn(replace, text)
    if path == OWNER and count != 2:
        raise ValueError('Expected both Win32 collision body accessors')
    return result
