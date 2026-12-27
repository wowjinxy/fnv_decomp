"""Exercise the generated Win32 float reader through its +8 stream field."""
from pathlib import Path
import subprocess
from tempfile import TemporaryDirectory

from build_x64 import find_msvc
from test_vector_checks import release_image
from test_x86_actor_stop import source
from x86_variant_helpers import FLOAT_UNITS


def run():
    for path in FLOAT_UNITS:
        assert 'stub_val' not in source(path)
    text = source(FLOAT_UNITS[0])
    code = '#include <cassert>\n#include <cstddef>\n#include <cstdlib>\n#include <cstring>\n'
    code += text[text.index('struct TokenReader;\n'):text.index('// ReadSignedInt:')]
    # Fixture owns the stream implementation; preserve the virtual slot order.
    interface = text[text.index('struct TokenReader\n'):text.index('static __declspec(noinline) void SkipWhitespace(')]
    assert interface.count(');') == 9
    code += interface.replace(');', ') = 0;')
    code += text[text.index('static __declspec(noinline) void SkipWhitespace('):text.index('extern TokenReader* volatile inputStream;')]
    code += text[text.index('static float readFloat(TokenReader* reader)\n'):text.index('float MatchCaller(TokenReader* s)')]
    code += r'''
struct Stream : TokenReader {
    void v0() override { abort(); }
    void v1() override { abort(); }
    void v2() override { abort(); }
    void v3() override { abort(); }
    void v6() override { abort(); }
    const char* data;
    int pos=0, mark=0;
    void prepare(int count) override {
        assert(count==64 || count==255);
        mark=pos;
    }
    int read(void* out,int limit) override {
        int n=int(strlen(data+pos));
        if (n>limit) n=limit;
        memcpy(out,data+pos,n);
        pos+=n;
        return n;
    }
    void reset() override { pos=mark; }
    void skip(int n) override { pos+=n; }
};
void check(const char* text,float expected,int consumed) {
    Stream stream;
    stream.data=text;
    FUN_00dcc5c0_cls input{11,22,&stream};
    float out=99;
    assert(input.GetFloatValue(&out)==&input);
    assert(out==expected && stream.pos==consumed);
    assert(input.unk00==11 && input.unk04==22 && input.m_08==&stream);
}
int main() {
    check(" \t\r\n-2,5E+1;",-25,11);
    check(".25x",0.25f,3);
    check("  bad",-1,2);
    check("",-1,0);
    char longInput[330];
    memset(longInput,' ',70);
    memset(longInput+70,'0',254);
    strcpy_s(longInput+324,6,"79;");
    check(longInput,7,325);
}
'''
    cl, env = find_msvc('x86')
    with TemporaryDirectory(prefix='fnv-readfloat-') as tmp:
        cpp = Path(tmp) / 'reader.cpp'
        cpp.write_text(code, encoding='ascii')
        for opt in ('Od', 'O2'):
            image = cpp.with_name(opt + '.exe')
            subprocess.run([cl, '/nologo', '/MT', '/EHsc', '/std:c++17', '/' + opt,
                            str(cpp), '/Fe:' + str(image), '/link', '/INCREMENTAL:NO', '/MACHINE:X86'],
                           cwd=tmp, env=env, check=True)
            try:
                subprocess.run([image], cwd=tmp, env=env, check=True, timeout=20)
            finally:
                release_image(image)
            print(f'Win32 /{opt}: float extraction, fallback and stream boundaries passed')


if __name__ == '__main__':
    run()
