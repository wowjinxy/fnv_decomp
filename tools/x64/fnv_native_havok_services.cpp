#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

#include "fnv_native_havok_services.h"
#include "fnv_native_havok_ref.h"
#include "hkError.h"
#include "hkFileSystem.h"
#include "hkStreamWriter.h"
#if defined(_M_IX86) && !defined(FNV_HAVOK_SMOKE)
#include "fnv_win32_hk_default_error.h"
#endif

#include <array>
#include <cstdio>
#include <cstring>
#include <limits>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>

// Storage shared by typed callers. Never bind other stand-ins for this
// address unless their pointer type and virtual-method ABI have been checked.
hkError* DAT_01268360 = nullptr;
hkFileSystem* DAT_01268364 = nullptr;
hkError* hkError::s_instance = nullptr;
template<> hkSingleton<hkFileSystem>::hkSingleton() = default;
template<> hkError* hkSingleton<hkError>::s_instance = nullptr;
template<> hkFileSystem* hkSingleton<hkFileSystem>::s_instance = nullptr;
template<> hkError& hkSingleton<hkError>::GetMonitorStream() { return *s_instance; }
template<> hkFileSystem& hkSingleton<hkFileSystem>::GetMonitorStream() { return *s_instance; }

namespace {
#if defined(_M_IX86) && !defined(FNV_HAVOK_SMOKE)
using DefaultError = FnvHkDefaultError;
#else
// 0x00D2B4F0/D2B3E0: use the top section for id==-1, filter by id,
// format with file and line only when both are supplied, and return 1
// for assertions/errors. Do not hold the filter lock across a callback.
class DefaultError final : public hkError {
public:
    DefaultError(FnvHavok::ErrorReport report, void* context) : report_(report), context_(context) {}

    int message(int type, int id, const char* description, const char* file, int line) override
    {
        {
            std::lock_guard<std::mutex> guard(lock_);
            if (id == -1 && !sections_.empty())
                id = sections_.back();
            if (disabled_.count(id))
                return 0;
        }
        const char* prefixes[] = {"Report", "Warning", "Assert", "Error"};
        const char* prefix = type >= 0 && type < static_cast<int>(std::size(prefixes)) ? prefixes[type] : "";
        std::array<char, 2048> message{};
        const char* text = description ? description : "";
        if (file && line)
            std::snprintf(message.data(), message.size(), "%s(%d): [0x%08X] %s : %s\n", file, line,
                          static_cast<unsigned>(id), prefix, text);
        else
            std::snprintf(message.data(), message.size(), "%s\n", text);
        report_(message.data(), context_);

        const bool stop = type == MESSAGE_ASSERT || type == MESSAGE_ERROR;
        if (stop) {
            void* frames[20]{};
            const auto depth = CaptureStackBackTrace(1, static_cast<DWORD>(std::size(frames)), frames, nullptr);
            report_("Stack trace is:\n", context_);
            for (unsigned i = 0; i < depth; ++i) {
                std::snprintf(message.data(), message.size(), "  %p\n", frames[i]);
                report_(message.data(), context_);
            }
        }
        return stop ? 1 : 0;
    }

    void setEnabled(int id, hkBool enabled) override
    {
        std::lock_guard<std::mutex> guard(lock_);
        if (enabled)
            disabled_.erase(id);
        else
            disabled_.insert(id);
    }
    hkBool isEnabled(int id) override
    {
        std::lock_guard<std::mutex> guard(lock_);
        return disabled_.count(id) == 0;
    }
    void enableAll() override
    {
        std::lock_guard<std::mutex> guard(lock_);
        disabled_.clear();
    }
    void beginSection(int id, const char*) override
    {
        std::lock_guard<std::mutex> guard(lock_);
        sections_.push_back(id);
    }
    void endSection() override
    {
        std::lock_guard<std::mutex> guard(lock_);
        if (!sections_.empty())
            sections_.pop_back();
    }

private:
    FnvHavok::ErrorReport report_;
    void* context_;
    std::mutex lock_;
    std::unordered_set<int> disabled_;
    std::vector<int> sections_;
};

#endif
using File = std::unique_ptr<std::FILE, decltype(&std::fclose)>;

std::string NativePath(const char* name)
{
    std::string pcPath(name ? name : "");
    for (auto& c : pcPath)
        if (c == '/')
            c = '\\'; // PC path resolver 0x00D2B330.
    return pcPath;
}

File Open(const char* name, const char* mode)
{
    if (!name || !*name)
        return {nullptr, &std::fclose};
    const auto pcPath = NativePath(name);
    std::FILE* file = nullptr;
    if (fopen_s(&file, pcPath.c_str(), mode) != 0)
        return {nullptr, &std::fclose};
    return {file, &std::fclose};
}

int Tell(const File& file)
{
    if (!file)
        return -1;
    const auto offset = _ftelli64(file.get());
    return offset >= 0 && offset <= (std::numeric_limits<int>::max)() ? static_cast<int>(offset) : -1;
}

hkResult Seek(const File& file, int offset, int whence)
{
    if (!file || (whence != SEEK_SET && whence != SEEK_CUR && whence != SEEK_END))
        return HK_FAILURE;
    return _fseeki64(file.get(), offset, whence) == 0 ? HK_SUCCESS : HK_FAILURE;
}

class StdioReader final : public hkStreamReader {
public:
    explicit StdioReader(File file) : file_(std::move(file)) {}
    hkBool isOk() const override { return file_ && ok_; }
    int read(void* bytes, int count) override
    {
        if (!file_ || !bytes || count <= 0)
            return 0;
        const auto read = std::fread(bytes, 1, static_cast<std::size_t>(count), file_.get());
        if (read == 0)
            ok_ = false;
        return static_cast<int>(read);
    }
    hkBool markSupported() const override { return true; }
    hkResult setMark(int) override
    {
        mark_ = tell();
        return mark_ < 0 ? HK_FAILURE : HK_SUCCESS;
    }
    hkResult rewindToMark() override { return mark_ < 0 ? HK_FAILURE : seek(mark_, SEEK_SET); }
    hkBool seekTellSupported() const override { return true; }
    hkResult seek(int offset, int whence) override
    {
        const auto result = Seek(file_, offset, whence);
        if (result == HK_SUCCESS) {
            std::clearerr(file_.get());
            ok_ = true;
        }
        return result;
    }
    int tell() const override { return Tell(file_); }

private:
    File file_;
    int mark_ = -1;
    bool ok_ = true;
};

class StdioWriter final : public hkStreamWriter {
public:
    explicit StdioWriter(File file) : file_(std::move(file))
    {
        if (file_)
            std::setvbuf(file_.get(), buffer_.data(), _IOFBF, buffer_.size());
    }
    ~StdioWriter() override { file_.reset(); } // flush before releasing buffer_
    hkBool isOk() const override { return file_ && ok_; }
    int write(const void* bytes, int count) override
    {
        if (!file_ || !bytes || count <= 0)
            return 0;
        const auto written = std::fwrite(bytes, 1, static_cast<std::size_t>(count), file_.get());
        if (written == 0 || std::ferror(file_.get()))
            ok_ = false;
        return static_cast<int>(written);
    }
    void flush() override
    {
        if (file_ && std::fflush(file_.get()) != 0)
            ok_ = false;
    }
    hkBool seekTellSupported() const override { return true; }
    hkResult seek(int offset, SeekWhence whence) override { return Seek(file_, offset, whence); }
    int tell() const override { return Tell(file_); }

private:
    std::array<char, 4096> buffer_{};
    File file_;
    bool ok_ = true;
};

class NativeFileSystem final : public hkFileSystem {
public:
    hkStreamReader* OpenReader(const char* name) override { return FnvHavok::OpenFileReader(name); }
    hkStreamWriter* OpenWriter(const char* name) throw() override
    {
        try { return FnvHavok::OpenFileWriter(name); }
        catch (const std::bad_alloc&) { return nullptr; }
    }
    int return_1_0(const char* path, void* output) override
    {
        if (!path || !output)
            return 1;
        return FnvHavok::ListHavokDirectory(path, *static_cast<FnvHavok::DirectoryOutput*>(output));
    }
};
}

hkError::~hkError() throw() = default;
hkFileSystem::~hkFileSystem() = default;
int hkFileSystem::return_1_0(const char*, void*) { return 1; } // PC base-file-system default

// hkStreamWriter has always had separate status, write, flush, and seek
// slots. Retain the mismatched statistics-collector names as nonvirtual
// declarations until their callers are migrated, not in these vtable slots.
hkBool hkStreamWriter::isOk() const { return true; }
void hkStreamWriter::flush() {} // retail writers with no buffering
hkBool hkStreamWriter::seekTellSupported() const { return false; }
hkResult hkStreamWriter::seek(int, SeekWhence) { return HK_FAILURE; }
int hkStreamWriter::tell() const { return -1; }

int hkStreamReader::skip(int count)
{
    std::array<char, 512> scratch;
    int skipped = 0;
    while (skipped < count) {
        const int remaining = count - skipped;
        const int request = remaining < static_cast<int>(scratch.size()) ? remaining : static_cast<int>(scratch.size());
        const int readBytes = read(scratch.data(), request);
        if (readBytes <= 0)
            break;
        skipped += readBytes;
    }
    return skipped;
}

hkError* FnvHavok::CreateDefaultError(ErrorReport report, void* context)
{
    return Own(new DefaultError(report ? report : PrintHavokMessage, context));
}
hkFileSystem* FnvHavok::CreateNativeFileSystem() { return Own(new NativeFileSystem); }
hkStreamReader* FnvHavok::OpenFileReader(const char* name) { return Own(new StdioReader(Open(name, "rb"))); }
hkStreamWriter* FnvHavok::OpenFileWriter(const char* name) { return Own(new StdioWriter(Open(name, "wb"))); }

// PC BSprintf(0x0084CBD0) reaches the runtime's debug-character sink.
// This callback receives text that is already formatted.
void FnvHavok::PrintHavokMessage(const char* text, void*) noexcept
{
    if (text)
        OutputDebugStringA(text);
}

int FnvHavok::ListHavokDirectory(const char* path, DirectoryOutput& output)
{
    if (!path || !*path || !output.allocator)
        return 1;
    const auto capacity = output.capacityFlags & 0x3fffffff;
    if (output.count < 0 || output.count > capacity || (capacity && !output.entries))
        return 1;
    auto nativePath = NativePath(path);
    const auto attributes = GetFileAttributesA(nativePath.c_str());
    if (attributes == INVALID_FILE_ATTRIBUTES || !(attributes & FILE_ATTRIBUTE_DIRECTORY))
        return 1;
    if (nativePath.back() != '\\')
        nativePath += '\\';
    nativePath += '*';
    WIN32_FIND_DATAA found{};
    const HANDLE handle = FindFirstFileA(nativePath.c_str(), &found);
    if (handle == INVALID_HANDLE_VALUE)
        return GetLastError() == ERROR_FILE_NOT_FOUND ? 0 : 1;
    struct Search {
        HANDLE handle;
        ~Search() { FindClose(handle); }
    } search{handle};
    struct Result { std::string name; unsigned modified; unsigned flags; };
    std::vector<Result> results;
    do {
        const char* name = found.cFileName;
        if (!std::strcmp(name, ".") || !std::strcmp(name, ".."))
            continue;
        const bool directory = (found.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) != 0;
        constexpr unsigned long long FileTimeEpoch = 116444736000000000ULL;
        const auto stamp = (static_cast<unsigned long long>(found.ftLastWriteTime.dwHighDateTime) << 32) |
                           found.ftLastWriteTime.dwLowDateTime;
        const unsigned modified = !directory && stamp >= FileTimeEpoch
            ? static_cast<unsigned>((stamp - FileTimeEpoch) / 10000000ULL) : 0;
        results.push_back({name, modified, directory ? 2U : 1U});
    } while (FindNextFileA(handle, &found));
    if (GetLastError() != ERROR_NO_MORE_FILES)
        return 1;
    const auto total = static_cast<std::size_t>(output.count) + results.size();
    if (total > static_cast<std::size_t>((std::numeric_limits<int>::max)()) / sizeof(DirectoryEntry))
        return 1;
    auto& allocator = *output.allocator;
    DirectoryOutput pending{nullptr, 0, static_cast<int>(0x80000000U), &allocator};
    if (!results.empty()) {
        const int bytes = static_cast<int>(total * sizeof(DirectoryEntry));
        pending.entries = static_cast<DirectoryEntry*>(allocator.blockAlloc(bytes));
        if (!pending.entries)
            return 1;
        pending.capacityFlags = static_cast<int>(total);
        for (int i = 0; i < output.count; ++i)
            pending.entries[i] = output.entries[i];
        pending.count = output.count;
        for (const auto& entry : results) {
            const int nameBytes = static_cast<int>(entry.name.size() + 1);
            auto* name = static_cast<char*>(allocator.blockAlloc(nameBytes));
            if (!name) {
                for (int j = output.count; j < pending.count; ++j)
                    allocator.blockFree(pending.entries[j].name, static_cast<int>(std::strlen(pending.entries[j].name) + 1));
                allocator.blockFree(pending.entries, bytes);
                return 1;
            }
            std::memcpy(name, entry.name.c_str(), static_cast<std::size_t>(nameBytes));
            pending.entries[pending.count++] = {name, entry.modified, entry.flags};
        }
        if (output.entries && output.capacityFlags >= 0)
            allocator.blockFree(output.entries, static_cast<int>(static_cast<std::size_t>(capacity) * sizeof(DirectoryEntry)));
        output = pending;
    }
    return 0;
}

void FnvHavok::ClearHavokDirectory(DirectoryOutput& output) noexcept
{
    if (!output.allocator)
        return;
    for (int i = 0; i < output.count; ++i) {
        auto* name = output.entries[i].name;
        output.allocator->blockFree(name, static_cast<int>(std::strlen(name) + 1));
    }
    if (output.entries && output.capacityFlags >= 0)
        output.allocator->blockFree(output.entries, static_cast<int>(static_cast<std::size_t>(output.capacityFlags) * sizeof(DirectoryEntry)));
    output = {nullptr, 0, static_cast<int>(0x80000000U), output.allocator};
}
