"""Check native Win32 form constructor ownership in a link response file."""
from pathlib import Path
import struct

from x64_frontier import Object, I386


def run(response):
    objects = [Path(line.strip().strip('"')) for line in response.read_text().splitlines()
               if line.strip().strip('"').lower().endswith('.obj')]

    def load(stem):
        path, = (p for p in objects if p.stem.partition('-')[2] == stem)
        obj = Object(path)
        assert obj.machine == I386
        return obj, {s.name: s.section for s in obj.symbols if s and s.section > 0 and s.storage == 2}

    for owner, variant, cls, offset in (
        ('bgsaddonnode', 'bgsaddonnode_o2_variant', 'BGSAddonNode', 0x30),
        ('bgsragdoll', 'bgsragdoll_o2_variant', 'BGSRagdoll', 0x18),
        ('bgsdefaultobjectmanager', 'navmesh_loadsave_o2_variant', 'NavMesh', 0x1c),
        ('blk_00500000_od', 'teskey_o2_variant', 'TESKey', 0x3c),
        ('bgsexplosion', 'bgsexplosion_o2_variant', 'BGSExplosion', 0x3c),
        ('bgsheadpart', 'bgsheadpart_o2_variant', 'BGSHeadPart', 0x24),
        ('bgsprojectile', 'bgsprojectile_o2_variant', 'BGSProjectile', 0x3c),
        ('bgstextureset', 'bgstextureset_o2_variant', 'BGSTextureSet', 0x30),
        ('tesammo', 'tesammo_o2_variant', 'TESAmmo', 0x3c),
        ('teshair', 'teshair_o2_variant', 'TESHair', 0x24),
        ('tesobjectdoor', 'tesobjectdoor_o2_variant', 'TESObjectDOOR', 0x3c),
    ):
        obj, symbols = load(owner)
        _, other = load(variant)
        ctor = '??0' + cls + '@@QAE@XZ'
        assert ctor not in other
        assert not any(k.startswith(('??0Derived@@', '??0ThunkDerived@@')) for k in other)
        if cls == 'BGSTextureSet':
            assert any(k.startswith('?BSShaderPPLightingProperty_LoadTextureSet@') for k in other)
            assert any(k.startswith('?BSShaderPPLightingProperty_PrecacheTextures@') for k in other)
        assert any(s.name.startswith('?SetFormType@') for _, s in obj.references(symbols[ctor]))
        if cls == 'BGSRagdoll':
            assert any(n.startswith('?Diff@RagdollAnimationDataComparison@@') for n in other)
        thunk, = (n for n in symbols if n.startswith('??_E' + cls + '@@W'))
        slot = 0 if cls in ('NavMesh', 'BGSTextureSet') else 16
        assert any(s.name == thunk and i - vt.value == slot for vt in obj.symbols
                   if vt and vt.section > 0 and vt.name.startswith('??_7' + cls + '@@')
                   for i, s in obj.references(vt.section))
        section = symbols[thunk]
        # PC 004F93A0, 005EFFB0, 00692940 and 0050A760: sub ecx, imm8; jmp rel32.
        header = 56 if obj.data[:4] == b'\0\0\xff\xff' else 20
        length, pos = struct.unpack_from('<II', obj.data, header + 40*(section-1) + 16)
        assert length == 8 and obj.data[pos:pos+4] == bytes([0x83, 0xe9, offset, 0xe9])
        assert [(i, s.name) for i, s in obj.references(section)] == [(4, '??_E' + cls + '@@UAEPAXI@Z')]
        print(cls, 'full constructor and secondary deleting destructor passed')


if __name__ == '__main__':
    import sys
    run(Path(sys.argv[1]))
