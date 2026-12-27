// Native NiFile and BSFile: use C streams and pointer-sized member accesses,
// with the original NiBinaryStream callback signatures and read/write modes.
#pragma pack(push, 8)
#include <algorithm>
#include <cerrno>
#include <climits>
#include <cstring>
#include <cwchar>
#include <io.h>
#include <new>
#include <string>
#pragma pack(pop)
#include "BSFile.h"
#include "BSStringT.h"
#include "MemoryManager.h"
#include "fnv_native_oei_io.h"

namespace FnvStartup {
// A layout-independent implementation of NiBinaryStream's component swap.
// The sizes describe a sequence that repeats until all bytes are consumed.
void SwapFileComponents(void* data, unsigned bytes, const unsigned* sizes, unsigned count)
{
    if (!data || !sizes || !count)
        return;
    auto* item = static_cast<unsigned char*>(data);
    for (unsigned i = 0; bytes; i = (i + 1) % count)
    {
        const unsigned size = sizes[i];
        if (!size || size > bytes)
            return;
        std::reverse(item, item + size);
        item += size;
        bytes -= size;
    }
}
}

namespace {
bool IsFileMode(int mode)
{
    return mode == NiFile::READ_ONLY || mode == NiFile::WRITE_ONLY || mode == NiFile::APPEND_ONLY;
}

unsigned Position32(__int64 position)
{
    return position >= 0 && static_cast<unsigned __int64>(position) <= 0xffffffffu
        ? static_cast<unsigned>(position) : 0;
}

unsigned FileLength(FILE* file)
{
    if (!file)
        return 0;
    const auto position = _ftelli64(file);
    if (position < 0 || FnvOei::Seek(file, 0, SEEK_END))
        return 0;
    const auto end = _ftelli64(file);
    return FnvOei::Seek(file, position, SEEK_SET) ? 0 : Position32(end);
}

template <bool Swap>
unsigned ReadNiFile(NiBinaryStream* stream, void* data, unsigned bytes, unsigned* sizes, unsigned count)
{
    const auto read = static_cast<NiFile*>(stream)->FileRead(data, bytes);
    if (Swap)
        FnvStartup::SwapFileComponents(data, read, sizes, count);
    return read;
}

template <bool Swap>
unsigned WriteNiFile(NiBinaryStream* stream, const void* data, unsigned bytes, unsigned* sizes, unsigned count)
{
    auto& file = *static_cast<NiFile*>(stream);
    if constexpr (Swap)
        if (data && bytes)
        {
            std::string copy(static_cast<const char*>(data), bytes);
            FnvStartup::SwapFileComponents(&copy[0], bytes, sizes, count);
            return file.FileWrite(copy.data(), bytes);
        }
    return file.FileWrite(data, bytes);
}

template <bool Swap>
unsigned ReadBSFile(NiBinaryStream* stream, void* data, unsigned bytes, unsigned* sizes, unsigned count)
{
    const auto read = static_cast<BSFile*>(stream)->ReadRawData(data, bytes);
    if (Swap)
        FnvStartup::SwapFileComponents(data, read, sizes, count);
    return read;
}

template <bool Swap>
unsigned WriteBSFile(NiBinaryStream* stream, const void* data, unsigned bytes, unsigned* sizes, unsigned count)
{
    auto& file = *static_cast<BSFile*>(stream);
    if constexpr (Swap)
        if (data && bytes)
        {
            std::string copy(static_cast<const char*>(data), bytes);
            FnvStartup::SwapFileComponents(&copy[0], bytes, sizes, count);
            return file.WriteRawData(copy.data(), bytes);
        }
    return file.WriteRawData(data, bytes);
}

template<class Character>
unsigned ReadFileString(BSFile& file, BSStringT<Character>& out, unsigned maxBytes)
{
    std::basic_string<Character> value;
    unsigned consumed = 0;
    unsigned width = sizeof(Character);
    Character ch;
    // Read through the stream callbacks to preserve endian conversion for
    // character units. The terminator counts toward bytes consumed.
    while (maxBytes - consumed >= width)
    {
        const auto read = file.BinaryRead(&ch, width, &width, 1);
        consumed += read;
        if (read != width || !ch)
            break;
        value.push_back(ch);
    }
    if (value.size() > USHRT_MAX)
        return 0;
    auto* replacement = value.empty() ? nullptr : new Character[value.size() + 1];
    if (replacement)
        std::copy_n(value.c_str(), value.size() + 1, replacement);
    delete[] out.pString;
    out.pString = replacement;
    out.sLen = out.sMaxLen = static_cast<unsigned short>(value.size());
    return consumed / width;
}

template<class Character>
unsigned WriteFileString(BSFile& file, const BSStringT<Character>& value, bool includeNull)
{
    const Character empty{};
    const Character* data = value.pString ? value.pString : &empty;
    const auto length = std::char_traits<Character>::length(data);
    unsigned width = sizeof(Character);
    if (length >= 0xffffffffu / width)
        return 0;
    return file.NiBinaryStream::BinaryWrite(data, static_cast<unsigned>(length + includeNull) * width, &width, 1) / width;
}
}

NiFile::NiFile()
    : m_uiBufferAllocSize(0), m_uiBufferReadSize(0), m_uiPos(0), m_uiFilePos(0),
      m_pBuffer(nullptr), m_pFile(nullptr), m_eMode(READ_ONLY), m_bGood(false)
{
    NiFile::SetEndianSwap(false);
}

NiFile::~NiFile() { CloseNativeFile(); }
NiFile::operator bool() { return m_bGood; }
bool NiFile::IsGood() { return m_bGood; }
void NiFile::Seek(int distance) { Seek(distance, SEEK_CUR); }
void NiFile::Seek(int offset, int origin)
{
    if (m_pFile && (origin == SEEK_SET || origin == SEEK_CUR || origin == SEEK_END) &&
        FnvOei::Seek(m_pFile, offset, origin) == 0)
        m_uiAbsoluteCurrentPos = m_uiFilePos = Position32(_ftelli64(m_pFile));
}
char* NiFile::FileName() { return nullptr; } // Only BSFile owns a name in this PC hierarchy.
unsigned NiFile::GetFileSize() { return FileLength(m_pFile); }
void NiFile::SetEndianSwap(bool swap)
{
    m_pfnRead = swap ? ReadNiFile<true> : ReadNiFile<false>;
    m_pfnWrite = swap ? WriteNiFile<true> : WriteNiFile<false>;
}

bool NiFile::OpenNativeFile(const char* path, bool text, bool update)
{
    if (m_pFile)
        return m_bGood;
    if (!path || !*path || !IsFileMode(m_eMode))
        return false;
    if (m_eMode == READ_ONLY)
        fopen_s(&m_pFile, path, text ? "rt" : "rb");
    else if (m_eMode == WRITE_ONLY && update)
    {
        if (fopen_s(&m_pFile, path, text ? "r+t" : "r+b") == ENOENT)
            fopen_s(&m_pFile, path, text ? "w+t" : "w+b");
    }
    else if (m_eMode == WRITE_ONLY)
        fopen_s(&m_pFile, path, text ? "wt" : "wb");
    else
    {
        fopen_s(&m_pFile, path, text ? "a+t" : "a+b");
    }
    m_bGood = m_pFile != nullptr;
    if (m_pFile && m_uiBufferAllocSize != 0xffffffffu)
    {
        const unsigned size = (std::min)(m_uiBufferAllocSize, 2u * 1024 * 1024);
        setvbuf(m_pFile, nullptr, size ? _IOFBF : _IONBF, size);
    }
    if (m_pFile && m_eMode == APPEND_ONLY)
        FnvOei::Seek(m_pFile, 0, SEEK_END);
    m_uiAbsoluteCurrentPos = m_uiFilePos = m_pFile ? Position32(_ftelli64(m_pFile)) : 0;
    return m_bGood;
}

void NiFile::CloseNativeFile()
{
    if (m_pFile)
        fclose(m_pFile);
    m_pFile = nullptr;
    m_bGood = false;
    m_uiFilePos = m_uiAbsoluteCurrentPos = 0;
}

bool NiFile::Flush() { return m_pFile ? (m_eMode == READ_ONLY || fflush(m_pFile) == 0) : m_bGood; }
bool NiFile::Open(bool, bool) { return m_bGood; } // NiFile opens at construction; BSFile opens lazily.
// 00AA1570: unbuffered read via the OEI read worker. 00AA1750 is
// the separate buffered path. Neither is a write.
unsigned NiFile::FileRead(void* out, unsigned bytes)
{
    if (!m_pFile || m_eMode == WRITE_ONLY || !out || !bytes)
        return 0;
    const auto read = static_cast<unsigned>(FnvOei::Read(out, bytes, m_pFile));
    m_uiFilePos += read;
    if (ferror(m_pFile))
        m_bGood = false;
    return read;
}
unsigned NiFile::FileWrite(const void* data, unsigned bytes)
{
    if (!m_pFile || m_eMode == READ_ONLY || !data || !bytes)
        return 0;
    const auto written = static_cast<unsigned>(FnvOei::Write(data, bytes, m_pFile));
    m_uiFilePos = m_eMode == APPEND_ONLY ? Position32(_ftelli64(m_pFile)) : m_uiFilePos + written;
    if (written != bytes)
        m_bGood = false;
    return written;
}
unsigned NiFile::WriteBytesToFile(const void* data, unsigned size, unsigned count, FILE* file)
{
    if (!size || !count || static_cast<size_t>(count) > SIZE_MAX / size)
        return 0;
    return static_cast<unsigned>(FnvOei::Write(data, static_cast<size_t>(size) * count, file) / size);
}

BSFile::BSFile(const char* path, int mode, unsigned buffer, bool text)
    : m_bIsOpen(false), m_bEndianSwap(false), unk32{}, m_pFileBuffer(nullptr), m_iBufferSize(-1),
      m_uiFileSize(0), m_uiFilePosition(0), pFileName{}, iResult(0),
      m_uiBufferPosition(0), m_uiBufferSize(0), m_uiValueId(0)
{
    if (!IsFileMode(mode))
        return;
    m_eMode = static_cast<OpenMode>(mode);
    m_uiBufferAllocSize = buffer;
    BSFile::SetEndianSwap(false);
    if (!path || strlen(path) >= sizeof(pFileName) || strcpy_s(pFileName, path))
        return;
    if (m_eMode == READ_ONLY)
        m_bGood = Exist();
    else if (m_eMode == WRITE_ONLY)
        BSFile::Open(false, text);
}
BSFile::BSFile(const char* path, bool write, unsigned size, bool text)
    : BSFile(path, write ? WRITE_ONLY : READ_ONLY, size, text) {}
BSFile::BSFile(const char* path, OpenMode mode, unsigned size, bool text)
    : BSFile(path, static_cast<int>(mode), size, text) {}
BSFile::~BSFile() { Close(); }
void BSFile::Close()
{
    CloseNativeFile();
    m_bIsOpen = false;
    m_uiBufferSize = 0;
}

// The original class draws its own objects from the game heap. Keep that
// contract for all BSFile subclasses including the native archive streams.
void* BSFile::operator new(size_t bytes)
{
    if (bytes <= 0xffffffffu)
        if (auto* allocation = g_memoryManager.Allocate(static_cast<unsigned>(bytes)))
            return allocation;
    throw std::bad_alloc();
}
void BSFile::operator delete(void* pointer)
{
    if (pointer)
        g_memoryManager.Deallocate(pointer);
}

void BSFile::SetEndianSwap(bool swap)
{
    m_bEndianSwap = swap;
    m_pfnRead = swap ? ReadBSFile<true> : ReadBSFile<false>;
    m_pfnWrite = swap ? WriteBSFile<true> : WriteBSFile<false>;
}
void BSFile::Seek(int offset, int origin)
{
    if (Open(false, false))
    {
        // BSFile takes a distance from EOF, as opposed to a signed CRT delta.
        const auto delta = origin == SEEK_END ? -static_cast<__int64>(offset) : offset;
        if (!FnvOei::Seek(m_pFile, delta, origin))
            m_uiAbsoluteCurrentPos = m_uiFilePos = m_uiBufferSize = Position32(_ftelli64(m_pFile));
    }
}
char* BSFile::FileName() { return pFileName; }
char* BSFile::FileName() const { return const_cast<char*>(pFileName); }
unsigned BSFile::GetFileSize() { return GetSize(); }
bool BSFile::Open(bool, bool text)
{
    m_bIsOpen = OpenNativeFile(pFileName, text, true);
    return m_bIsOpen;
}
bool BSFile::AttachFileStream(FILE* file)
{
    if (!m_pFile && file)
    {
        m_pFile = file;
        m_uiAbsoluteCurrentPos = m_uiFilePos = m_uiBufferSize = Position32(_ftelli64(file));
    }
    CheckIsGood();
    return m_bGood;
}
bool BSFile::AttachFileStream(bool wait, bool text) { return Open(wait, text); }
void BSFile::CheckIsGood() { m_bGood = m_bIsOpen = m_pFile && !ferror(m_pFile); }
unsigned BSFile::GetSize()
{
    return Open(false, false) ? (m_uiValueId = m_uiFileSize = FileLength(m_pFile)) : 0;
}
bool BSFile::Exist() { return pFileName[0] && _access(pFileName, 0) == 0; }
bool BSFile::Write() { return Exist(); } // 0x00affc60 is the file-existence query.
bool BSFile::Good() const { return m_bGood; }
bool BSFile::IsGood() { return m_bGood; }
bool BSFile::IsOpen() { return m_bIsOpen; }
unsigned BSFile::GetFilePosition() { return m_uiBufferSize; }
unsigned BSFile::ReadRawData(void* out, unsigned bytes)
{
    if (!out || !bytes || !Open(false, false))
        return 0;
    const auto read = FileRead(out, bytes);
    m_uiBufferSize = m_uiFilePos;
    return read;
}
unsigned BSFile::WriteRawData(const void* data, unsigned bytes)
{
    if (!data || !bytes || !Open(false, false))
        return 0;
    const auto written = FileWrite(data, bytes);
    m_uiBufferSize = m_uiFilePos;
    return written;
}
unsigned BSFile::BinaryRead(void* out, unsigned bytes, unsigned* sizes, unsigned count)
{
    return NiBinaryStream::BinaryRead(out, bytes, sizes, count);
}
unsigned BSFile::Read(void* out, unsigned bytes) { return NiBinaryStream::BinaryRead(out, bytes); }
unsigned BSFile::Read(BSStringT<char>& out, unsigned max) { return ReadFileString(*this, out, max); }
unsigned BSFile::Read(BSStringT<wchar_t>& out, unsigned max) { return ReadFileString(*this, out, max); }
unsigned BSFile::Write(const BSStringT<char>& value, bool null) { return WriteFileString(*this, value, null); }
unsigned BSFile::Write(const BSStringT<wchar_t>& value, bool null) { return WriteFileString(*this, value, null); }
unsigned BSFile::GetLine(char* out, unsigned max, wchar_t terminator)
{
    if (!out || !max)
        return 0;
    unsigned i = 0, consumed = 0;
    char ch;
    while (i + 1 < max && Read(&ch, 1) == 1)
    {
        ++consumed;
        if (static_cast<unsigned char>(ch) == terminator)
            break;
        out[i++] = ch;
    }
    out[i] = '\0';
    return consumed;
}

bool BSFile::SetBufferSize(unsigned bytes)
{
    // CRT buffering is independent of the legacy engine's raw buffer fields.
    // Set the requested size immediately; an open stream keeps its CRT buffer.
    m_uiBufferAllocSize = bytes;
    return true;
}

extern "C" NiFile* NiFile_DefaultFileCreateFunc(const char* path, NiFile::OpenMode mode, unsigned size)
{
    if (!IsFileMode(mode))
        return nullptr;
    auto* file = new NiFile;
    file->m_eMode = mode;
    file->m_uiBufferAllocSize = size;
    if (file->OpenNativeFile(path, false, false))
        return file;
    delete file;
    return nullptr;
}
extern "C" bool NiFile_DefaultFileAccessFunc(const char* path, NiFile::OpenMode mode)
{
    // Access checks must not create or truncate anything.
    return path && IsFileMode(mode) && _access(path, mode == NiFile::READ_ONLY ? 4 : 2) == 0;
}
