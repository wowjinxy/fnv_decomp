#pragma once

#include <cstdlib>
#include <cstring>
#include <string>
#include <sys/stat.h>
#include <vector>

namespace FnvStartup {

// Loose-file portion of 0x00afe220; archive resolution is owned by FileFinder.
class LooseFilePaths {
public:
    static constexpr size_t PathCapacity = 260;

    const std::string& BaseDirectory() const { return base; }

#if defined(_M_IX86)
    void ClearSearchPaths()
    {
        while (!paths.empty())
            paths.pop_back();
    }
#endif

    static bool IsAbsolute(const char* path)
    {
        return path && path[0] && ((path[1] == ':' && IsSeparator(path[2])) ||
                                  (IsSeparator(path[0]) && IsSeparator(path[1])));
    }

    bool SetBase(const char* directory)
    {
        char absolute[PathCapacity];
        if (!_fullpath(absolute, directory && directory[0] ? directory : ".", sizeof(absolute)) ||
            !Exists(absolute, _S_IFDIR))
            return false;
        base = absolute;
        paths.clear();
        return true;
    }

    void AddPath(const char* path)
    {
        if (!path || !path[0] || base.empty())
            return;
        char full[PathCapacity];
        const auto candidate = IsAbsolute(path) ? std::string(path) : Join(base, path);
        if (!_fullpath(full, candidate.c_str(), sizeof(full)))
            return;
        for (const auto& current : paths)
            if (::_stricmp(current.c_str(), full) == 0)
                return;
        paths.push_back(full);
    }

    bool Resolve(const char* name, char (&resolved)[PathCapacity], bool direct, bool search) const
    {
        resolved[0] = 0;
        if (!name || !name[0] || base.empty())
            return false;
        const auto tryPath = [&](const char* path) {
            char full[PathCapacity];
            if (!_fullpath(full, path, sizeof(full)) || !Exists(full, _S_IFREG))
                return false;
            strcpy_s(resolved, full);
            return true;
        };
        if (IsAbsolute(name))
            return direct && tryPath(name);
        if (direct && tryPath(Join(base, name).c_str()))
            return true;
        if (search)
            for (const auto& prefix : paths)
                if (tryPath(Join(prefix, name).c_str()))
                    return true;
        return false;
    }

private:
    static bool IsSeparator(char c) { return c == '\\' || c == '/'; }

    static std::string Join(const std::string& prefix, const char* path)
    {
        return IsSeparator(prefix.back()) ? prefix + path : prefix + '\\' + path;
    }

    static bool Exists(const char* path, int kind)
    {
        struct _stat64 info{};
        return _stat64(path, &info) == 0 && (info.st_mode & _S_IFMT) == kind;
    }

    std::string base;
    std::vector<std::string> paths;
};
}
