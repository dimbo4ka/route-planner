#pragma once

#include <optional>
#include <string>

#include "cpr/cpr.h"
#include "nlohmann/json.hpp"

#include "HttpFetcher.hpp"
#include "lib/CacheService/CacheService.hpp"

class CityCodeParser {
public:
    CityCodeParser(const std::string&, const std::string&);
    
    std::optional<std::string> GetCityCode(const std::string&);
private:
    std::string api_key_;
    HttpFetcher http_fetcher_;
    CacheService cache_service_;

    std::optional<nlohmann::json> FetchCityCodes();
    cpr::Parameters GenerateParameters() const;
};
