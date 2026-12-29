#!/usr/bin/env python3
"""Exercise Win32 batch submission, queue order, draw-state locks and group lifetime."""
import argparse
from pathlib import Path
import re
import subprocess

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_audio_core import selected_bodies
from test_render_state_locks import fixture as render_state_fixture
from x64_frontier import I386, Object
from x64_sources import port_source

OUT = ROOT / 'out/win32-dec14-batch-dispatch-test'
BATCH = 'src/bsshader/bsbatchrenderer.cpp'
ACCUM = 'src/bsshader/bsshaderaccumulator.cpp'
CORE = 'src/bscore/bslist_h_unit.cpp'
OTHER = 'src/staging/blk_00b80000_o2.cpp'
SHADER = 'src/bsshader/bsshaderproperty.cpp'
SUBMIT = 'src/staging/blk_00b60000_o2.cpp'


def check_slots(path):
    """Verify the real COFF table, not the shortened renderer in the isolated test."""
    obj = Object(path)
    if obj.machine != I386:
        raise ValueError('Expected Win32 bsbatchrenderer.obj')
    table, = (s for s in obj.symbols if s and s.name == '??_7BSBatchRenderer@@6B@' and s.section > 0)
    slots = {site - table.value: target.name for site, target in obj.references(table.section)
             if target.section > 0}
    for offset, name in (
            (0x8c, '?AddPassToGroup@BSBatchRenderer@@UAEXPAVShaderPassEntry@BSShaderProperty@@I@Z'),
            (0x90, '?RenderBatches@BSBatchRenderer@@UAEXII_N@Z')):
        if slots.get(offset) != name:
            raise RuntimeError(f'Unexpected PC renderer slot +{offset:#x}: {slots.get(offset)}')
    print('Win32 object: typed AddPassToGroup +0x8c, RenderBatches +0x90', flush=True)


def fixture(sources):
    def part(path, start, stop):
        source = (sources / path).read_text(encoding='latin1')
        first = source.index(start)
        return source[first:source.index(stop, first)]

    (OUT / 'batch_pass_bodies.inl').write_text('\n'.join((
        part('include/BSShaderProperty.h', 'class BSShaderProperty::ShaderPassEntry\n', '// A property'),
        'namespace BSBatchPass { using RenderPass = BSShaderProperty::ShaderPassEntry; }',
        'using Pass = BSBatchPass::RenderPass;',
        selected_bodies(sources, {SHADER: ('BSShaderProperty::ShaderPassEntry::ShaderPassEntry(',)}),
    )), encoding='latin1')
    return '\n'.join((
        render_state_fixture(),
        part('src/bsshader/bsbatchrenderer_private.h', 'class BSBatchRenderer__PassList\n',
             '#pragma pack(pop)'),
        'BSBatchRenderer__GeometryGroup::~BSBatchRenderer__GeometryGroup() = default;',
        '#include "bsbatchrenderer_pass_list.inl"',
        part(BATCH, 'using BatchPassNode = ', '#if !defined(_WIN64)'),
        part(BATCH, 'namespace fnv_00b9a5b0\n{', '// @fnv 0x00b99a50'),
        part(BATCH, '// @fnv 0x00b99bb0', ';\n') + ';',
        selected_bodies(sources, {
            ACCUM: ('template <> void BSSimpleList<unsigned short>::RemoveAll()',),
            OTHER: ('int __cdecl CompareShorts(unsigned short a,',),
            BATCH: (
                'template <> inline BSSimpleList<unsigned short>::BSSimpleList()',
                'template <> inline BSSimpleList<unsigned short>::~BSSimpleList()',
                'fnv_00b9a5b0::RenderPassListCollection::RenderPassListCollection()',
                'static BSSimpleList<unsigned short>* AllocatePassIndex(',
                'template <> void BSSimpleList<unsigned short>::AddHead(',
                'template <> void BSSimpleList<unsigned short>::Insert(',
                'static BatchPassNode* AcquireBatchNode(BSBatchRenderer__PassList& list)\n{',
                'static void PersistentPassList_AddBack(',
                'static void PersistentPassList_PushFront(',
                'void BSBatchRenderer__GeometryGroup::DispatchPass(',
                'void BSBatchRenderer::DispatchToSlot(',
                'void BSBatchRenderer::SetupStage(',
                'void PassGroup_Layout::AddNode(',
                'void PassGroup_Layout::AppendNode(',
                'void __fastcall ClearPassGroups(',
                'void __cdecl ClearPassList(BSBatchRenderer__PassList* list,',
                'bool __cdecl BSShaderAccumulator_IsShadowPass(unsigned int v)',
                'void __cdecl BSRenderState_SetCullMode(',
            )
        }),
        part(BATCH, 'struct BSBatchRenderer_GroupEntry_00b99bc0\n', '// Clears each mapped group'),
        selected_bodies(sources, {BATCH: ('void BSBatchRenderer::ClearAllGroups(',)}),
        'namespace fnv_00b98540 { int DAT_011f94b8 = 1;',
        selected_bodies(sources, {BATCH: ('void __cdecl BSRenderState_SetAlphaToCoverageEnable(',)}),
        '}',
        selected_bodies(sources, {BATCH: (
            'void BSBatchRenderer::AddPassToGroup(', 'void BSBatchRenderer::RenderBatches(',
        )}),
        part(SUBMIT, 'struct BB63F90PassArray\n', 'class BB63F90Geometry'),
        'struct BB63F90Geometry { BB63F90PassArray* passes;',
        part(SUBMIT, '    virtual BB63F90PassArray* CreateRenderPasses(', 'static __forceinline int BatchRenderMode('),
        selected_bodies(sources, {SUBMIT: (
            'static __forceinline int BatchRenderMode(', 'bool __cdecl AccumulateRenderPasses(',
        )}),
        part(SUBMIT, 'using RSCommand = ', 'static_assert(offsetof(RSSettings, m_bSubmitExtra)'),
        *(f'void {owner}::{name}() {{ assert(false); }}'
          for owner, end in (('RSPacket', 'struct RSResponse'), ('RSNode', 'struct RSEffect'))
          for name in re.findall(r'virtual void (v\w+)\(\);', part(SUBMIT, 'struct ' + owner + '\n', end))),
        '#include "batch_commands_smoke.inl"',
        selected_bodies(sources, {SUBMIT: ('bool __cdecl ProcessCommands(',)}),
    ))


def run(mode='O2'):
    cl, env = find_msvc('x86')
    sources = OUT / 'fixture'
    for path in (BATCH, ACCUM, CORE, OTHER, SHADER, SUBMIT, 'include/BSShaderProperty.h',
                 'include/NiFixedString.h', 'include/NiGlobalStringTable.h',
                 'include/NiTPointerAllocator.h', 'include/MemoryManager.h', 'include/BSSimpleList.h',
                 'include/NiUIntMap.inl', 'include/NiScalarMapInstances.inl', 'include/NiTMapStorage.inl',
                 'include/NiTMap.h', 'include/NiTMapBase.h',
                 'include/NiTMapItem.h', 'include/DFALL.h', 'include/NiTMapIteration.inl',
                 'src/bsshader/bsbatchrenderer_private.h', 'src/bsshader/bsbatchrenderer_pass_list.inl'):
        target = sources / path
        target.parent.mkdir(exist_ok=True, parents=True)
        target.write_text(port_source((ROOT / path).read_text(encoding='latin1'), path, 'x86'),
                          encoding='latin1')
    (OUT / 'batch_dispatch_bodies.inl').write_text(fixture(sources), encoding='latin1')
    native = ROOT / 'tools/x64'
    # Avoid the legacy Win32 installer's heuristic for names containing "patch".
    exe = OUT / ('batch-queues-' + mode + '.exe')
    subprocess.run([
        cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/Zc:sizedDealloc-', '/' + mode,
        '/I' + str(OUT), '/I' + str(sources / 'src/bsshader'), '/I' + str(sources / 'include'),
        '/I' + str(ROOT / 'include'), '/I' + str(ROOT / 'src/bsshader'),
        '/I' + str(ROOT / 'src/bscore'), '/I' + str(native),
        str(native / 'batch_dispatch_smoke.cpp'), str(sources / CORE),
        str(native / 'fnv_native_allocator.cpp'), str(native / 'fnv_native_global_new.cpp'),
        '/Fe:' + str(exe), '/link', '/INCREMENTAL:NO', '/MACHINE:X86',
    ], cwd=OUT, env=env, check=True)
    if not is_native_image(exe, 'x86'):
        raise RuntimeError('Expected a Win32 batch dispatch executable')
    subprocess.run([exe], cwd=OUT, env=env, check=True, timeout=15)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--coff', type=Path, help='Also verify the real bsbatchrenderer.obj vtable')
    args = parser.parse_args()
    if args.coff:
        check_slots(args.coff)
    for mode in ('Od', 'O2'):
        run(mode)
