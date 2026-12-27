"""Exercise the generated player class ID reads with a small form-map fixture."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import ROOT, find_msvc
from link_x64 import is_native_image
from test_vector_checks import release_image
from test_x86_actor_stop import method, source
from x86_doors import AI, SHARED


def run():
    player = source(AI + 'playercharacter.cpp')
    save = source(AI + 'playercharacter_rtti2_variant.cpp')
    reads = [line.strip() for body in (player, save) for line in body.splitlines()
             if '::FnvGame::Value_011d0a9c.' in line]
    if len(reads) != 3 or any('->GetClass(*::FnvGame::Value_011d0a9c.Int())' not in r for r in reads):
        raise ValueError(f'Unexpected player class settings: {reads}')
    native = (ROOT / 'tools/x64/fnv_native_tes_form_types.inl').read_text(encoding='latin1')
    lookup = method(native, 'TESForm* TESForm::GetFormByID(')
    numeric = next(line for line in native.splitlines() if line.startswith('TESForm* TESForm_GetFormByNumericID('))
    get_class = method(source(SHARED + 'tesdatahandler.cpp'), 'TESClass* TESDataHandler::GetClass(unsigned int')
    code = r'''
#include <cassert>
#include "fnv_form_lookup.h"
namespace FnvGame {
    struct Setting {
        int value;
        int* Int() { return &value; }
    } Value_011d0a9c{141379};
}
struct TestMap {
    unsigned key;
    TESForm* value;
    bool GetAt(unsigned id, TESForm*& out) {
        if (id != key) return false;
        out = value;
        return true;
    }
};
class TESForm {
public:
    virtual ~TESForm() = default;
    static TestMap* ms_pFormIDMap;
    static TESForm* GetFormByID(unsigned);
};
TestMap* TESForm::ms_pFormIDMap = nullptr;
struct TESClass : TESForm {};
struct TESDataHandler { TESClass* GetClass(unsigned); };
struct FormRecord;
''' + '\n'.join([lookup, numeric, get_class]) + r'''
static void verify(TESClass* expected) {
    TESDataHandler handler;
    void* DAT_011c3f2c = &handler;
    void* g_dataHandler = &handler;
    TESClass* q = nullptr;
''' + '\n'.join(reads) + r'''
    assert(q == expected && current5 == expected);
    assert(defaultClass == reinterpret_cast<FormRecord*>(expected));
}
int main() {
    TESClass custom;
    TESForm wrong;
    verify(nullptr);
    TestMap map{141379, &custom};
    TESForm::ms_pFormIDMap = &map;
    verify(&custom);
    map.value = &wrong;
    verify(nullptr);
    map.value = &custom;
    FnvGame::Value_011d0a9c.value += 256;
    verify(nullptr); // same low byte, different full ID
    map.key += 256;
    verify(&custom);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-player-class-') as tmp:
        cpp = Path(tmp) / 'player_class.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            '/I' + str(ROOT / 'tools/x64'), str(cpp), '/Fe:' + str(image),
                            '/link', '/INCREMENTAL:NO', '/MACHINE:X86'], cwd=tmp, env=env, check=True)
            if not is_native_image(image, 'x86'):
                raise RuntimeError('Expected a Win32 class lookup test')
            subprocess.run([image], cwd=tmp, env=env, check=True, timeout=30)
            release_image(image)
            print(f'Win32 /{opt}: player class save-size, save and load ID checks passed')


if __name__ == '__main__':
    run()
