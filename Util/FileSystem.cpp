#include "FileSystem.h"

static std::mutex g_AsyncLock;
static std::string g_strRootPath;

const std::vector<std::string> g_vecDisallowedExtensions = { ".exe", ".scr", ".bat", ".com", ".csh", ".msi", ".vb", ".vbs", ".vbe", ".ws", ".wsf", ".wsh", ".ps1", ".dll", ".cmd" };

bool FileSystem::CreateDirectoryRecursive(const std::filesystem::path& path) {
    std::error_code ec;
    return std::filesystem::create_directories(path, ec);
}

std::string FileSystem::GetRoot() {
    char szPath[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathA(NULL, CSIDL_PROGRAM_FILESX86, NULL, 0, szPath))) {
        std::filesystem::path pathSteam(szPath);
        pathSteam /= "Steam/steamapps/common/GarrysModA";

        if (!std::filesystem::exists(pathSteam)) {
            if (!CreateDirectoryRecursive(pathSteam)) {
                return "";
            }
        }
        return pathSteam.string();
    }
    return "";
}

std::filesystem::path FileSystem::GetBoundedPath(const std::string& strFilePath) {
    if (g_strRootPath.empty()) return std::filesystem::path("");

    std::filesystem::path pathRoot(g_strRootPath);
    std::filesystem::path pathCombined = pathRoot / strFilePath;
    std::filesystem::path pathNormalized = pathCombined.lexically_normal();

    if (std::mismatch(pathRoot.begin(), pathRoot.end(), pathNormalized.begin()).first != pathRoot.end()) {
        return std::filesystem::path("");
    }

    return pathNormalized;
}

bool FileSystem::ValidatePath(const std::filesystem::path& path) {
    if (path.empty()) return false;

    std::string strExt = path.extension().string();
    std::transform(strExt.begin(), strExt.end(), strExt.begin(), ::tolower);
    if (std::find(g_vecDisallowedExtensions.begin(), g_vecDisallowedExtensions.end(), strExt) != g_vecDisallowedExtensions.end()) {
        return false;
    }

    return true;
}

bool FileSystem::ReadFile(const std::string& strFilePath, std::string& strOutContent) {
    std::lock_guard<std::mutex> lock(g_AsyncLock);
    std::filesystem::path pathBounded = GetBoundedPath(strFilePath);
    if (!ValidatePath(pathBounded)) return false;

    std::ifstream fileStream(pathBounded, std::ios::binary);
    if (!fileStream.is_open()) return false;

    strOutContent.assign((std::istreambuf_iterator<char>(fileStream)), std::istreambuf_iterator<char>());
    return true;
}

bool FileSystem::WriteFile(const std::string& strFilePath, const std::string& strContent, bool bAppend) {
    std::lock_guard<std::mutex> lock(g_AsyncLock);
    std::filesystem::path pathBounded = GetBoundedPath(strFilePath);
    if (!ValidatePath(pathBounded)) return false;

    CreateDirectoryRecursive(pathBounded.parent_path());

    std::ofstream fileStream;
    fileStream.open(pathBounded, std::ios::binary | (bAppend ? std::ios::app : std::ios::out));
    if (!fileStream.is_open()) return false;

    fileStream.write(strContent.c_str(), strContent.size());
    return fileStream.good();
}

bool FileSystem::_CreateDirectory(const std::string& strPath) {
    std::lock_guard<std::mutex> lock(g_AsyncLock);
    std::filesystem::path pathBounded = GetBoundedPath(strPath);
    return !pathBounded.empty() && CreateDirectoryRecursive(pathBounded);
}

bool FileSystem::Find(const std::string& strPath, std::vector<std::string>& vecFiles, std::vector<std::string>& vecDirectories) {
    std::lock_guard<std::mutex> lock(g_AsyncLock);

    std::filesystem::path inputPath(strPath);
    std::string wildcard = inputPath.filename().string();
    std::filesystem::path searchDir = inputPath;

    bool hasWildcard = wildcard.find('*') != std::string::npos || wildcard.find('?') != std::string::npos;
    if (hasWildcard) {
        searchDir = inputPath.parent_path();
        if (searchDir.empty()) {
            searchDir = "."; 
        }
    } else {
        wildcard = "*";
    }

    std::filesystem::path pathBounded = GetBoundedPath(searchDir.string());

    if (pathBounded.empty() || !std::filesystem::exists(pathBounded) || !std::filesystem::is_directory(pathBounded)) {
        return false;
    }

    std::string rxString = wildcard;
    rxString = std::regex_replace(rxString, std::regex("\\."), "\\.");
    rxString = std::regex_replace(rxString, std::regex("\\*"), ".*");
    rxString = std::regex_replace(rxString, std::regex("\\?"), ".");
    
    std::regex rx("^" + rxString + "$", std::regex_constants::icase);

    std::error_code ec;
    for (const auto& entry : std::filesystem::directory_iterator(pathBounded, ec)) {
        std::string filename = entry.path().filename().string();
        if (std::regex_match(filename, rx)) {
            if (entry.is_regular_file(ec)) {
                vecFiles.push_back(filename);
            } else if (entry.is_directory(ec)) {
                vecDirectories.push_back(filename);
            }
        }
    }

    return !ec;
}

bool FileSystem::Exists(const std::string& strPath) {
    std::lock_guard<std::mutex> lock(g_AsyncLock);
    std::filesystem::path pathBounded = GetBoundedPath(strPath);
    return !pathBounded.empty() && std::filesystem::exists(pathBounded);
}

bool FileSystem::Delete(const std::string& strPath) {
    std::lock_guard<std::mutex> lock(g_AsyncLock);
    std::filesystem::path pathBounded = GetBoundedPath(strPath);
    if (!ValidatePath(pathBounded)) return false;
    if (!std::filesystem::exists(pathBounded)) return false;

    std::error_code ec;
    return std::filesystem::remove(pathBounded, ec) && !ec;
}

bool FileSystem::IsDir(const std::string& strPath) {
    std::lock_guard<std::mutex> lock(g_AsyncLock);
    std::filesystem::path pathBounded = GetBoundedPath(strPath);
    return !pathBounded.empty() && std::filesystem::is_directory(pathBounded);
}

void FileSystem::Initialize() {
    g_strRootPath = GetRoot();
    if (g_strRootPath.empty()) {
        throw std::runtime_error("Failed to initialize filesystem: Could not locate or create GarrysModA directory");
    }
}