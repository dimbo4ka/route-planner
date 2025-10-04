#pragma once

#include "lib/CacheService/CacheService.hpp"
#include "lib/HttpClient/CityCodeParser.hpp"
#include "lib/HttpClient/ScheduleFetcher.hpp"

class RouteManager {
public:
    RouteManager(const std::string&, const std::string&);
    
    std::optional<nlohmann::json> Handle(
        const std::string&, 
        const std::string&, 
        const std::string&
);
private:
    CacheService cache_service_;
    CityCodeParser city_code_parser_;
    ScheduleFetcher schedule_fetcher_;
};
