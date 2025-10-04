#pragma once

#include <chrono>
#include <initializer_list>
#include <iostream>
#include <optional>
#include <string>

#include "nlohmann/json.hpp"

class CacheService {
public:
    CacheService(const std::string& = "cache");

    std::optional<nlohmann::json> Fetch(
        const std::initializer_list<std::string>&);
    bool Save(const nlohmann::json&, 
              const std::initializer_list<std::string>&);
private:
    std::string directory_;

    std::optional<nlohmann::json> Fetch(const std::string&);
    bool Save(const nlohmann::json&, const std::string&);

    std::string GenerateCachePath(
        const std::initializer_list<std::string>&) const;
    std::string GenerateCachePath(const std::string&) const;

    bool ShouldRemove(const std::string&);
    bool RemoveFile(const std::string&);
};
