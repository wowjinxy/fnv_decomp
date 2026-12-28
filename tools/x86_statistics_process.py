"""Use the two native Havok bases for the Win32 statistics process."""
from x86_doors import block, edit

UNIT = 'src/havok/common/visualize/process/hkstatisticsprocess.cpp'


def statistics_process(text, path):
    if path != UNIT:
        return text
    # DDC830 adjusts hkProcess* by -8 before DDC840. Both first slots
    # are deleting destructors, not no-argument primary/secondary methods.
    text = block(text, '// sub ecx,8; jmp FUN_00ddc840', 'struct Sbf00_Sub\n', '')
    text = block(text, '__forceinline void FreeAudioBlock(', 'hkMemoryRouter* __cdecl hkMemoryRouter_getInstance() throw();', '')
    text = block(text, 'struct FirstBase\n', '// Destructor of a container holding three array members',
                 '''struct hkStatisticsProcess : hkReferencedObject, hkProcess
{
    PtrArrayMember m_contexts;
    ArrayMember m_infoBuffer;
    ArrayMember m_strBuffer;

    ~hkStatisticsProcess() throw() override;
    int GetOperationType() override;
    void step(float frameTimeInMs) override;
    static void operator delete(void* memory)
    {
        // DDC840 passes the whole unsigned word, not a masked capacity.
        auto* bytes = static_cast<unsigned char*>(memory);
        unsigned size = bytes[4] | (static_cast<unsigned>(bytes[5]) << 8);
        hkMemoryRouter::getInstance().heap().blockFree(memory, static_cast<int>(size));
    }
};
static_assert(sizeof(hkReferencedObject) == 8 && sizeof(hkProcess) == 0x18);
static_assert(sizeof(hkStatisticsProcess) == 0x44);
static_assert(offsetof(hkStatisticsProcess, m_contexts) == 0x20);
static_assert(offsetof(hkStatisticsProcess, m_infoBuffer) == 0x2c);
static_assert(offsetof(hkStatisticsProcess, m_strBuffer) == 0x38);

''')
    text = edit(text, 'int Object_GetDAT_01269cd8_00ddc820()',
                'int hkStatisticsProcess::GetOperationType()')
    # The PC DDC1C0 writer receives the secondary (+8) view. Access the
    # arrays on the complete object instead of treating it as a ThisCls.
    text = block(text, 'struct ThisCls\n', '// @fnv 0x00ddc1c0', '')
    text = edit(text, 'void ThisCls::WriteToStream(int frameTimeInMs)\n{',
                '''void hkStatisticsProcess::step(float frameTimeInMs)
{
    Stream* m_0c = reinterpret_cast<Stream*>(m_outStream);''')
    text = edit(text, '    int count = m_1c;', '    int count = m_contexts.m_iArrayLength;')
    text = edit(text, 'm_18[i]->', 'static_cast<Entry*>(m_contexts.m_ppData[i])->', 3)
    text = edit(text, 'int iDataLen = m_28;', 'int iDataLen = m_infoBuffer.m_iArrayLength;')
    text = edit(text, 'hkOArchive_writeRaw(m_24, iDataLen);',
                'hkOArchive_writeRaw(reinterpret_cast<int>(m_infoBuffer.m_pData), iDataLen);')
    text = edit(text, 'm_30.m_iArrayLength', 'm_strBuffer.m_iArrayLength')
    text = edit(text, 'CharVec* pOutText = &m_30;', 'CharVec* pOutText = &m_strBuffer;')
    text = block(text, 'struct CharVec\n', '__forceinline void ReserveChars(', 'using CharVec = ArrayMember;\n')
    start = text.index('struct ArrayMember\n')
    end = text.index('struct PtrArrayMember\n', start)
    array = text[start:end].replace('void* m_pData;', 'char* m_pData;').replace('m_uCapacity', 'm_iCapacity')
    text = text[:start] + array + text[end:]
    # C85750 supplies the heap in the destructor, step, initial buffer
    # growth and DDC870. Keep the array frees at slot +10, not +8.
    text = edit(text, 'hkMemoryRouter* __cdecl hkMemoryRouter_getInstance() throw();', '')
    text = edit(text, 'hkMemoryRouter* hkMemoryRouter_getInstance();', '')
    text = edit(text, 'fnv_00ddc870::hkMemoryRouter_getInstance()', '&hkMemoryRouter::getInstance()')
    text = edit(text, 'return reinterpret_cast<hkMemoryRouter*>(hkMemoryRouter_getInstance());',
                'return &hkMemoryRouter::getInstance();')
    text = edit(text, 'hkMemoryRouter_getInstance()->m_heap', 'hkMemoryRouter::getInstance().m_heap')
    text = edit(text, 'hkMemoryRouter_getInstance()', '&hkMemoryRouter::getInstance()', 3)
    return '#include "hkReferencedObject.h"\n#include "hkProcess.h"\n' + text
