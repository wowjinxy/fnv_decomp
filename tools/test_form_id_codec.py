"""Exercise the Win32 3-byte form ID codec, radio records and dialogue serialization."""

import argparse
import json
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_pass_pool import section


SAVE = 'src/fallout/misc/saveload/'
PARTS = {
    'include/fnv_native_tes_form_types.inl': (
        'unsigned TESForm::GetFormID() {', 'NiTPointerMap<unsigned, TESForm*>* TESForm::ms_pFormIDMap = nullptr;',
        'TESForm* TESForm::GetFormByID('),
    'include/fnv_native_tes_reference_cell.inl': ('TESBoundObject* TESObjectREFR::GetObjectReference() {',),
    'src/fallout_shared/tesform.cpp': ('ENUM_FORM_ID TESForm::GetFormType() const',),
    'src/fallout_shared/tes.cpp': ('BSAudio* DAT_011f6d98;', 'BSAudio* BSAudio::QInstance()'),
    'src/fallout/interface/forenderedmenu.cpp': ('unsigned int BSAudio::GetSynchTime()',),
    'src/bsaudio/bssoundhandle.cpp': (
        '__forceinline BSAudio* BSAudio::GetRandomGenerator()', '__forceinline bool BSAudio::IsAudioEnabled() const',
        'void BSSoundHandle::SetCompletionCallback(', 'bool BSSoundHandle::Stop()'),
    'src/bsaudio/bsaudio.cpp': ('bool BSSoundHandle::Release()',),
    'src/bsmenu/tile_ob1_variant.cpp': ('inline BSSoundHandle::BSSoundHandle()',
                                       'inline BSSoundHandle::~BSSoundHandle()'),
    'src/bscore/bssimplelist.inl': (
        'template<class T> void BSSimpleList<T>::AddTail(',
        'template<class T> BSSimpleList<T>::BSSimpleList()', 'template<class T> BSSimpleList<T>::BSSimpleList(T& item)',
        'template<class T> void BSSimpleList<T>::AddHead(', 'template<class T> void BSSimpleList<T>::RemoveAll()',
        'template<class T> void BSSimpleList<T>::RemoveHead()', 'template<class T> BSSimpleList<T>::~BSSimpleList()'),
    'src/bscore/bssimplelist_h_unit.cpp': (
        'Conversation::~Conversation()', 'void Conversation::ClearList()',
        'void FalloutRadio::RadioConversation::InitLoadGame('),
    'src/generated/global_object_initializers.cpp': (
        'BSSoundHandle DAT_011dd0a0;', 'BSSoundHandle DAT_011dd0d8;',
        'BSSoundHandle DAT_011dd5bc;', 'BSSoundHandle DAT_011dd638;'),
    'src/generated/global_object_initializers2.cpp': (
        'BSSimpleList<FalloutRadio::RadioReceiver*> DAT_011dd58c;',
        'BSSimpleList<FalloutRadio::RadioStationState*> DAT_011dd554;'),
    'src/fallout/audio/falloutradio.cpp': (
        'void __cdecl FalloutRadio_SoundCompletionCallback(void* context, bool abSkip)',
        'bool DAT_011dd434 = false;', 'unsigned char DAT_011dd436 = 0;', 'unsigned char DAT_011dd437 = 0;',
        'class FalloutAudioMedia\n{', 'bool FalloutRadio::SetRadioEnabled(',
        'void FalloutRadio::ApplyLoadBuffer(', 'void FalloutRadio::RadioStationState::FinishLoadGame(',
        'FalloutRadio::RadioReceiver::RadioReceiver()', 'FalloutRadio::RadioConversation::RadioConversation()',
        'FalloutRadio::RadioStationState::RadioStationState()',
        'FalloutRadio::RadioReceiver* __cdecl FalloutRadio::GetActiveReceiver('),
    'src/fallout/ai/dialoguepackage.cpp': ('Conversation::Conversation()',),
    'src/fallout/ai/highprocess.cpp': ('DialogueItem::DialogueItem()',),
    'src/fallout/dialogue/dialogueresponse.cpp': ('DialogueResponse::DialogueResponse()',),
    'src/fallout/dialogue/dialogueitem.cpp': (
        'DialogueItem::~DialogueItem()',
        'struct DialogueResponseArgument', 'struct DialogueSaveBufferArgument',
        'void __fastcall SetActiveDialogueResponse(', 'DialogueResponse* DialogueItem::GetActiveResponse()',
        'short DialogueItem::GetResponseIndex(', 'DialogueResponse* DialogueItem::GetResponseByIndex(',
        'void __fastcall DialogueItem_SaveGame('),
    'src/fallout/dialogue/conversation.cpp': (
        'short Conversation::GetDialogueItemIndex(', 'DialogueItem* Conversation::GetDialogueItemByIndex(',
        'void Conversation::FUN_0083c8a0(', 'void Conversation::LoadGameBGS_0083c330(',
        'void Conversation::SaveGameBGS_0083c270(', 'void Conversation::InitLoadGame_0083c420('),
    'src/fallout/ai/processlists.cpp': ('void FalloutRadio::RadioConversation::LoadGame(',),
    'src/staging/blk_00820000_od.cpp': (
        'void FalloutRadio::RadioConversation::FinishLoadGame(',
        'DialogueResponse::~DialogueResponse()', 'FalloutRadio::RadioConversation::~RadioConversation()',
        'FalloutRadio::RadioStationState::~RadioStationState()',
        'FalloutRadio::RadioReceiver::~RadioReceiver()', 'void FalloutRadio::RadioStationState::LoadGame(',
        'void DialogueItem::RefreshObjectRef(BGSLoadGameBuffer*', 'void DialogueItem::LoadGame(BGSLoadGameBuffer*',
        'void DialogueResponse::LoadGame(BGSLoadGameBuffer*'),
    'src/staging/blk_00860000_od.cpp': ('BGSSaveGameBuffer::BGSSaveGameBuffer()',
                                      'void BGSSaveGameBuffer::ShiftBuffer(',
                                      'void BGSSaveGameBuffer::ExpandBuffer()'),
    SAVE + 'bgssaveloadformidmap.cpp': (
        'BGSSaveLoadFormIDMap::BGSSaveLoadFormIDMap(', 'BGSSaveLoadFormIDMap::~BGSSaveLoadFormIDMap()',
        'void BGSSaveLoadFormIDMap::Clear()', 'unsigned int BGSSaveLoadFormIDMap::AddFormID(',
        'unsigned int BGSSaveLoadFormIDMap::GetFormID(', 'bool TESDataHandler::FormIDExists('),
    SAVE + 'bgssaveloadinitialdata.cpp': ('BGSNumericIDIndex::BGSNumericIDIndex()',),
    SAVE + 'bgssaveloadstructs.cpp': ('void BGSNumericIDIndex::SetNumericID(',
                                     'BGSSaveLoadFormIDMap* BGSSaveLoadGame::GetFormIDMap()'),
    SAVE + 'bgssaveloadgame.cpp': ('unsigned char BGSSaveLoadGame::GetLoadState()',),
    SAVE + 'bgssavegamebuffer.cpp': (
        'void BGSSaveGameBuffer::SaveString(', 'unsigned int BGSSaveGameBuffer::StartVariableSizedValue()',
        'void BGSSaveGameBuffer::SaveVariableSizedValue_00865ff0(', 'void DialogueResponse::SaveGame(',
        'TESForm* BGSSaveGameBuffer::GetForm()', 'TESObjectREFR* BGSSaveGameBuffer::GetReference()',
        'Actor* BGSSaveGameBuffer::GetActor()', 'BGSSaveGameBuffer::~BGSSaveGameBuffer()',
        'void BGSSaveGameBuffer::WriteAtOffset(', 'void BGSSaveGameBuffer::SaveData(void* source,',
        'void BGSSaveGameBuffer::SaveData(void* data, int', 'void BGSSaveGameBuffer::SaveData(void* data, unsigned',
        'void BGSSaveGameBuffer::SerializeFormData(unsigned int', 'void BGSSaveGameBuffer::SerializeFormData(TESForm*',
        'void FalloutRadio::RadioReceiver::SaveGame('),
    SAVE + 'bgsloadgamebuffer.cpp': (
        'char* BGSLoadGameBuffer::LoadString(',
        'BGSLoadGameBuffer::BGSLoadGameBuffer()', 'BGSLoadGameBuffer::~BGSLoadGameBuffer()',
        'unsigned char BGSLoadGameBuffer::GetVersion()', 'void BGSLoadGameBuffer::SetBuffer(',
        'void BGSLoadGameBuffer::ReadTypedData(NiQuaternion*', 'void BGSLoadGameBuffer::LoadData(',
        'unsigned int BGSNumericIDIndex::GetNumericID()', 'bool BGSNumericIDIndex::IsZero()',
        'unsigned int BGSLoadGameBuffer::ReadFormIdentifier()', 'bool BGSLoadGameBuffer::ReadFormIdentifier(unsigned int*',
        'int BGSLoadGameBuffer::ReadElementCount()', 'void FalloutRadio::RadioReceiver::LoadGame('),
}


def bodies(sources):
    # Shared string methods include explicit template instantiations.
    strings = 'src/bscore/bsstring.cpp'
    yield section(strings, 'unsigned int __cdecl BSMAX(unsigned int auiFirst,')
    yield section(strings, 'namespace {\nenum', 'template BSStringT<char>& BSStringT<char>::operator=(', end=';')
    yield section('src/bsmenu/tile3d.cpp', 'template <class T> inline const T* BSStringT<T>::String() const')
    for path, signatures in PARTS.items():
        source = '\n' + (sources / path).read_text(encoding='latin1')
        for signature in signatures:
            marker = '\n' + signature
            if source.count(marker) != 1:
                raise ValueError(f'Expected one {signature} in {path}')
            start = source.index(marker) + 1
            if signature.endswith(';'):
                yield source[start:start + len(signature)]
                continue
            brace = source.index('{', start)
            end = source.index('\n', brace)
            if '}' not in source[brace:end]:
                end = source.index('\n}', brace) + 2
            if signature.startswith(('struct ', 'class ')):
                end = source.index('\n};', brace) + 3
            yield source[start:end]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--build', type=Path, required=True, help='Win32 object build with sources and report.json')
    build = parser.parse_args().build.resolve()
    report = json.loads((build / 'report.json').read_bytes())
    if report['target'] != 'i686-pc-windows-msvc' or report['syntax_only']:
        parser.error('Expected a compiled Win32 build')
    sources = build / 'sources'
    runtime = ROOT / 'tools/x64'
    cl, env = find_msvc('x86')
    (ROOT / 'out').mkdir(exist_ok=True)
    with TemporaryDirectory(prefix='form-id-', dir=ROOT / 'out') as folder:
        out = Path(folder)
        env.update(TEMP=folder, TMP=folder)
        (out / 'form_id_bodies.inl').write_text('\n'.join(bodies(sources)), encoding='latin1')
        exe = out / 'codec.exe'
        for mode in ('/Od', '/O2'):
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/UNDEBUG', '/Zc:sizedDealloc-', mode,
                            '/FI' + str(sources / 'include/fnv_x64.h'), '/I' + str(sources / 'include'),
                            '/I' + str(sources / SAVE), '/I' + folder, '/I' + str(runtime),
                            str(runtime / 'form_id_codec_smoke.cpp'), str(runtime / 'fnv_native_allocator.cpp'),
                            str(runtime / 'fnv_native_global_new.cpp'), '/Fe:' + str(exe),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=out, env=env, check=True)
            if not is_native_image(exe, 'x86'):
                raise RuntimeError('Expected a Win32 codec test image')
            subprocess.run([exe], cwd=out, env=env, check=True, timeout=15)
            print(f'Win32 {mode}: packed form IDs, radio completion and populated dialogue round-trip passed')


if __name__ == '__main__':
    main()
