#include "RouteManager.hpp"

#include <iomanip>
#include <optional>

RouteManager::RouteManager(
        const std::string& api_key, 
        const std::string& directory
    )
    : schedule_fetcher_(api_key)
    , cache_service_(directory)
    , city_code_parser_(api_key, directory)
    {}

std::optional<nlohmann::json> RouteManager::Handle(
        const std::string& from, 
        const std::string& to, 
        const std::string& date
    ) {
    std::optional<std::string> from_city = city_code_parser_.GetCityCode(from);
    std::optional<std::string> to_city  = city_code_parser_.GetCityCode(to);
    if (!from_city.has_value() || !to_city.has_value())
        return std::nullopt;
    
    std::optional<nlohmann::json> schedule 
        = cache_service_.Fetch({from, to, date});

    if (!schedule.has_value()){
        schedule 
            = schedule_fetcher_.Fetch({
                date, 
                from_city.value(), 
                to_city.value()
            });
    }
    if (!schedule.has_value())
        return std::nullopt;

    cache_service_.Save(schedule.value(), {from, to, date});

    return schedule;
}
