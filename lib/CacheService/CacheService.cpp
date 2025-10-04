#include "CacheService.hpp"

#include <filesystem>
#include <fstream>
#include <iomanip>

CacheService::CacheService(const std::string& directory)
    : directory_(directory) {
    namespace fs = std::filesystem;

    if (!fs::exists(directory)) {
        std::filesystem::create_directory(directory);
    }

    using RecDirIter = fs::recursive_directory_iterator;
    for (const fs::directory_entry& entry : RecDirIter(directory)) {
        if (!std::filesystem::is_regular_file(entry))
            continue;

        std::string entry_path = entry.path();
        if (ShouldRemove(entry_path))
            RemoveFile(entry_path);
    }
}

std::optional<nlohmann::json> CacheService::Fetch(
        const std::initializer_list<std::string>& directories) {
    return Fetch(GenerateCachePath(directories));
}

std::optional<nlohmann::json> CacheService::Fetch(
        const std::string& file_path) {
    namespace fs = std::filesystem;

    if (!fs::exists(file_path))
        return std::nullopt;

    std::ifstream in(file_path);
    if (!in.is_open())
        return std::nullopt;

    try {
        return nlohmann::json::parse(
            std::istreambuf_iterator<char>(in), 
            std::istreambuf_iterator<char>());
    } catch (const nlohmann::json::parse_error&) {
        if (!RemoveFile(file_path))
            std::cout << "Failed to remove invalid cache\n";

        return std::nullopt;
    }

    return std::nullopt;
}

bool CacheService::Save(
        const nlohmann::json& json_file, 
        const std::initializer_list<std::string>& directories) {
    return Save(json_file, GenerateCachePath(directories));
}

bool CacheService::Save(
        const nlohmann::json& json_file, 
        const std::string& file_path) {
    namespace fs = std::filesystem;

    fs::path dir_path = fs::path{file_path}.parent_path();
    std::error_code ec;
    if (!fs::create_directories(dir_path, ec)) {
        if (ec) {
            std::cerr << "Failed to create directory\n";
            return false;
        }
    }

    std::ofstream out(file_path);
    if (!out.is_open()) {
        std::cerr << "Failed to save cache\n";
        return false;
    }
    
    const int OUTPUT_WIDTH = 4;
    out << std::setw(OUTPUT_WIDTH) << json_file;
    return true;
}

std::string CacheService::GenerateCachePath(
        const std::initializer_list<std::string>& directories) const {
    std::string path = directory_;
    for (const std::string& str : directories) {
        path += "/" + str;
    }
    return path + ".json";
}

std::string CacheService::GenerateCachePath(
        const std::string& filename) const {
    return GenerateCachePath({filename});
}

bool CacheService::RemoveFile(const std::string& path) {
    std::error_code ec;
    if (!std::filesystem::remove(path, ec)) {
        if (ec) {
            std::cerr << "Failed to remove file\n";
            return false;
        }
    }
    return true;
}

bool CacheService::ShouldRemove(const std::string& path) {
    namespace fs = std::filesystem;
    namespace ch = std::chrono;

    std::error_code ec;
    fs::file_time_type file_last_write_time = fs::last_write_time(path, ec);
    if (ec)
        return true;

    ch::system_clock::time_point current_time = ch::system_clock::now();

    ch::seconds file_life_time
        = ch::duration_cast<ch::seconds>(current_time.time_since_epoch())
        - ch::duration_cast<ch::seconds>(
            file_last_write_time.time_since_epoch());
    
    const long long SECONDS_PER_DAY = 86400l;
    return file_life_time.count() > SECONDS_PER_DAY;
}
