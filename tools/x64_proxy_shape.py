"""Win32 callers of 00CAC980: the shape phantom at proxy +30h."""

from x64_startup_tasks import replace_region


def port_proxy_shape(source, path):
    calls = {
        'src/havok/physics/dynamics/world/hkpworld.cpp': [('obj', 'void', 1)],
        'src/staging/blk_00620000_od.cpp': [('p', 'void', 1)],
        'src/staging/blk_00c60000_o2.cpp': [('m_object', 'TargetWorld', 1), ('link', 'BodyProxy', 1)],
        'src/staging/blk_00c60000_od_o2_nood_variant.cpp': [
            ('owner', 'ParticleResult', 1), ('(*(S00c6e680_Holder**)((char*)this + 8))', 'void', 1)],
        'src/staging/blk_00ca0000_o2.cpp': [('m_8', 'void', 2), ('unk08', 'S_00cac0b0_Inner', 1),
                                          ('m_pkHavokObject', 'ShapeHolderCAC4B0', 1), ('holder', 'void', 1)],
    }
    if path not in calls:
        return source
    if path.endswith('/blk_00ca0000_o2.cpp'):
        source = replace_region(source, 'struct FUN_00cac980_class\n', 'struct CAC980_Twin_class\n', '''
// @fnv 0x00cac980
FnvCharacter::ProxyPosition::Phantom* FnvCharacter::ProxyPosition::shapePhantom() const
{
    return phantom;
}

''')
    for receiver, result, count in calls[path]:
        old = f'{receiver}->hkpCharacterProxy_getShapePhantom()'
        if source.count(old) != count:
            raise ValueError(f'Unexpected phantom calls on {receiver} in {path}')
        read = f'reinterpret_cast<const FnvCharacter::ProxyPosition*>({receiver})->shapePhantom()'
        source = source.replace(old, f'reinterpret_cast<{result}*>({read})')
        for conv in ('', '__thiscall '):
            source = source.replace(f'    {result}* {conv}hkpCharacterProxy_getShapePhantom();', '')
    if 'hkpCharacterProxy_getShapePhantom(' in source:
        raise ValueError(f'Unaccounted shape phantom declaration in {path}')
    return '#include "fnv_win32_proxy_position.h"\n' + source
