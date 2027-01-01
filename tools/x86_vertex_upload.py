"""Win32 E6DA60 and E74120 share the same fixed-function vertex fallback."""
from x86_doors import block, edit
from x86_geometry_groups import CONSOLE, DX

HEADER = '#include "fnv_win32_vertex_upload.h"\n'
TERRAIN = 'src/fallout_shared/tesland_iso_variant.cpp'
CONTROLLER = 'src/gamebryo2.2/corelibs/nianimation/nifloatsextradatapoint3controller.cpp'


def vertex_upload(text, path):
    if path == 'include/NiDX9Renderer.h':
        # +8BC is also read by the console units. Keep the remaining
        # extension members at their previous offsets.
        text = edit(text, '    NiDX9VertexBufferManager* m_vertexBuffers = nullptr;',
                    '    unsigned _reservedVertexManager;')
        text = edit(text, '    NiDX9IndexBufferManager* m_indexBuffers = nullptr;',
                    '    unsigned _reservedIndexManager;')
        return edit(text, '    unsigned char _undescribed_8BC[12];',
                    '    NiDX9VertexBufferManager* m_vertexBuffers = nullptr;\n'
                    '    NiDX9IndexBufferManager* m_indexBuffers = nullptr;\n'
                    '    unsigned char _undescribed_8C4[4];')
    if path == CONTROLLER:
        head, marker, tail = text.partition('struct Vec12 {')
        if not marker or tail.count('// @fnv ') != 1 or '// @fnv 0x00e8c820' not in tail:
            raise ValueError('Recheck the skinned VB tail')
        return head
    if path == DX + 'niconsolevbmanager.cpp':
        head, marker, tail = text.partition('// @fnv 0x00e8c120')
        if not marker or tail.count('// @fnv ') != 2 or '// @fnv 0x00e8c1e0' not in tail:
            raise ValueError('Recheck the vertex manager tail')
        head = block(head, 'struct Outer;', '// Copies count blocks', '')
        head = edit(head, 'extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);\n', '')
        head = edit(head, 'LeaveCriticalSection(m_cs);',
                    'LeaveCriticalSection(reinterpret_cast<CRITICAL_SECTION*>(m_cs));')
        return ('#include <windows.h>\n#include "nigeometrybufferdata.h"\n'
                + head + '#include "fnv_win32_vertex_upload.inl"\n')
    if path == TERRAIN:
        text = block(text, 'class S_00e8c0d0\n', 'class Helper_00e8f200', '')
        text = edit(text, 'S_00e8c0d0* helper8bc;', 'NiDX9VertexBufferManager* helper8bc;')
        text = edit(text, 'unsigned int base = helper8bc->NiDX9VertexBufferManager_LockVB(vb, lo, hi - lo, fl);',
                    'char* base = helper8bc->LockVB(static_cast<IDirect3DVertexBuffer9*>(vb), lo, hi - lo, fl);')
        text = edit(text, 'unsigned int offset = sub->firstByte + base;', 'char* offset = base + sub->firstByte;')
        text = edit(text, 'unsigned int p7, int p8, int p9);', 'char* p7, int p8, int p9);')
        text = edit(text, 'helper8bc->FUN_00e8c0d0(sub->buffer);',
                    'helper8bc->UnlockVB(static_cast<IDirect3DVertexBuffer9*>(sub->buffer));')
        text = block(text, '                        if (it->unk08)\n', '                    }\n                    if (it->unk1c', '''                        auto* data = reinterpret_cast<NiGeometryData*>(it->unk00);
                        auto* skin = static_cast<NiSkinInstance*>(it->unk04);
                        auto* chip = reinterpret_cast<NiVBChip*>(sub);
                        if (it->unk08)
                            FnvVertexUpload::PackSkinned(helper8bc, data, skin, it->unk08, 0xfff, chip, offset);
                        else
                            FnvVertexUpload::Pack(helper8bc, data, skin, 0xfff, chip, offset);
''')
        return HEADER + text
    if path != CONSOLE + '.cpp':
        return text
    text = edit(text, '    const char* entry;\n    unsigned int count;\n    unsigned int rowsStored;',
                '    unsigned frameID;\n    unsigned int count;\n    unsigned int rowsStored;')
    text = edit(text, '    const char* cur = block->entry;', '''    static_assert(offsetof(SkinMatrixBlock, frameID) == 0x18);
    static_assert(offsetof(NiDX9Renderer, m_vertexBuffers) == 0x8bc);
    const unsigned cur = block->frameID;''')
    text = edit(text, 'block->entry = (*(NiD3DHLSLVertexShader**)', 'block->frameID = (*(NiD3DHLSLVertexShader**)')
    text = edit(text, '(*(NiD3DHLSLVertexShader**)self->_undescribed_8BC)->NiD3DHLSLVertexShader::GetEntryPoint()',
                'self->m_vertexBuffers->GetFrameID()', 2)
    text = edit(text, 'struct FUN_00e8bf80_shell { void __thiscall NiDX9VertexBufferManager_EndFrame(); };', '')
    text = edit(text, 'FUN_00e8bf80_shell* h8bc;', 'NiDX9VertexBufferManager* h8bc;')
    text = edit(text, 'h8bc->NiDX9VertexBufferManager_EndFrame();', 'h8bc->EndFrame();')
    text = block(text, 'struct VBManager_e6da60\n', 'struct ShaderStreamPacketBuilder', '')
    text = edit(text, 'VBManager_e6da60* m_pShaderStreamInfo;', 'NiDX9VertexBufferManager* m_pShaderStreamInfo;')
    text = edit(text, '    unsigned int uiOutC, uiOutD, uiOutE, uiOutF, uiOutG;', '')
    text = block(text, '        m_pShaderStreamInfo->Pack(pkModel, pkData,', '    }\n\n    pkPacket->ResizeStreams(', '''        FnvVertexUpload::Layout layout{};
        FnvVertexUpload::Describe(pkModel, pkData, layout);
        uiStreams = layout.fvf;
        uiSingleValue = layout.stride;
''')
    text = edit(text, 'm_pShaderStreamInfo->CreateStream(pkPacket, j)',
                'FnvVertexUpload::Allocate(reinterpret_cast<NiGeometryBufferData*>(pkPacket), j)')
    text = edit(text, 'pkPacket->ResizeStreams(ItemUpdateArray);',
                'reinterpret_cast<NiGeometryBufferData*>(pkPacket)->SetStreamCount(ItemUpdateArray);')
    text = edit(text, 'pkPacket->SetSingleStream(uiStreams);',
                'SetGeometryGroupIndex(reinterpret_cast<NiGeometryBufferData*>(pkPacket), 0, uiStreams);')
    text = edit(text, 'pkPacket->SetStreams(uiSingle);',
                'FnvVertexUpload::BindDeclaration(reinterpret_cast<NiGeometryBufferData*>(pkPacket), uiSingle);')
    text = block(text, 'struct PackingVertexManager {', 'struct PackingIndexManager {', '')
    text = block(text, '                if (streamCount != 1 || !((PackingVertexManager*)', '                    return false;', '''                if (streamCount != 1 || !FnvVertexUpload::PackSkinned(m_pShaderStreamInfo,
                    model, static_cast<NiSkinInstance*>(geometryData), data, dirty, static_cast<NiVBChip*>(stream), nullptr))
''')
    text = block(text, 'struct VB108 {', 'struct IB108 {', '')
    text = edit(text, 'VB108* vb; IB108* ib;', 'NiDX9VertexBufferManager* vb; IB108* ib;')
    text = edit(text, 'vb->FUN_00e8bf90()', 'vb->GetFrameID()', 2)
    text = edit(text, 'vb->NiDX9VertexBufferManager_PackUntransformedVB(source,geometry,dirty,stream,0)',
                '''FnvVertexUpload::Pack(vb, reinterpret_cast<NiGeometryData*>(source),
        reinterpret_cast<NiSkinInstance*>(geometry), dirty, static_cast<NiVBChip*>(stream), nullptr)''')
    for count in ('streamCount', 'streams'):
        text = edit(text, f'packet->NiGeometryBufferData_SetStreamCount({count});',
                    f'reinterpret_cast<NiGeometryBufferData*>(packet)->SetStreamCount({count});', 2)
    return HEADER + '#include "../../../../include/NiGeometryBufferData.h"\nvoid __fastcall SetGeometryGroupIndex(NiGeometryBufferData*, int, int);\n' + index_packets(text)


def index_packets(text):
    for receiver, count in (('packet', 3), ('pkPkt', 1), ('pkPacket', 1)):
        text = edit(text, receiver + '->FUN_00e8eeb0()',
                    f'FnvVertexUpload::Ready(reinterpret_cast<NiGeometryBufferData*>({receiver}))', count)
    for receiver, count in (('packet', 2), ('geometry', 1)):
        text = edit(text, receiver + '->FUN_00e8eee0();',
                    f'reinterpret_cast<NiGeometryBufferData*>({receiver})->ReleaseBuffers();', count)
    text = block(text, 'struct PackingIndexManager {', 'extern bool DAT_0126f0d0;', '')
    text = edit(text, 'PackingIndexManager* indexManager;', 'NiDX9IndexBufferManager* indexManager;')
    text = edit(text, 'void* indexData;', 'unsigned indexData;')
    text = edit(text, 'void* indexData = packet->indexData;', 'unsigned indexData = packet->indexData;')
    text = edit(text, '''indexManager->FUN_00e8f200(lengths, indices, indices,
            oldBuffer, &indexData,''', '''indexManager->PackBuffer(static_cast<unsigned short*>(lengths), indices, indices,
            static_cast<IDirect3DIndexBuffer9*>(oldBuffer), indexData,''')
    text = block(text, 'struct IB108 {', '// NiDX9Renderer packet-building view:', '')
    text = edit(text, 'IB108* ib;', 'NiDX9IndexBufferManager* ib;')
    text = edit(text, 'ib->FUN_00e8f200(indices,indexCount,indexCount,oldBuffer,&offset,',
                '''ib->PackBuffer(static_cast<unsigned short*>(indices), indexCount, indexCount,
      static_cast<IDirect3DIndexBuffer9*>(oldBuffer), offset, ''')
    text = edit(text, 'QuadIndexUploader* indexUploader;', 'NiDX9IndexBufferManager* indexUploader;')
    text = edit(text, 'indexUploader->FUN_00e8f200(indices,nindices,nindices,old,&handle,!DAT_0126f0d0,geometry->flag ? 16:0);',
                '''reinterpret_cast<unsigned>(indexUploader->PackBuffer(indices, nindices, nindices,
        reinterpret_cast<IDirect3DIndexBuffer9*>(old), handle, !DAT_0126f0d0, geometry->flag ? 16 : 0));''')
    return '#include "fnv_dx9_index_buffers.h"\n' + text
