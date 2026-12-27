"""Win32 hkpCdBody accessors: use the two shared declarations and one provider."""
import re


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


def collision_accessors(text, path):
    if 'hkpCdBody::get' not in text or 'hkpCdBody.h"' not in text:
        return text
    # Only these two direct field reads were identical across variants.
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
