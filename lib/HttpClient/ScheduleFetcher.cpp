#include "ScheduleFetcher.hpp"

ScheduleFetcher::ScheduleFetcher(const std::string& api_key)
    : api_key_(api_key)
    , http_fetcher_("https://api.rasp.yandex.net/v3.0/search/")
    {}

std::optional<nlohmann::json> ScheduleFetcher::Fetch(
    const RouteConfig& route_cfg) const {
    return http_fetcher_.Fetch(GenerateParameters(route_cfg));
}

cpr::Parameters ScheduleFetcher::GenerateParameters(
    const RouteConfig& route_cfg) const {
    return 
        cpr::Parameters{
            {"apikey", api_key_}
            , {"from", route_cfg.start_city}
            , {"to", route_cfg.end_city}
            , {"date", route_cfg.date}
            , {"transfers", "true"}
        };
}
