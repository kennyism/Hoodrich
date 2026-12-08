#pragma once
#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
#include <mutex>
#include <thread>
#include <regex>
#include <unordered_set>
#include <windows.h>
#include <shlobj.h>

namespace FileSystem {
    bool CreateDirectoryRecursive(const std::filesystem::path& path);
    std::string GetRoot();
    std::filesystem::path GetBoundedPath(const std::string& strFilePath);
    bool ValidatePath(const std::filesystem::path& path);
    bool ReadFile(const std::string& strFilePath, std::string& strOutContent);
    bool WriteFile(const std::string& strFilePath, const std::string& strContent, bool bAppend = false);
    bool _CreateDirectory(const std::string& strPath);
    bool Find(const std::string& strPath, std::vector<std::string>& vecFiles, std::vector<std::string>& vecDirectories);
    bool Exists(const std::string& strPath);
    bool Delete(const std::string& strPath);
    bool IsDir(const std::string& strPath);

    void Initialize();
}