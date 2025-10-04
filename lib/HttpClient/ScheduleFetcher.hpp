#pragma once

#include <optional>
#include <string>

#include "cpr/cpr.h"
#include "nlohmann/json.hpp"

#include "lib/HttpClient/HttpFetcher.hpp"
#include "lib/RouteConfig/RouteConfig.hpp"

class ScheduleFetcher {
public:
    ScheduleFetcher(const std::string&);

    std::optional<nlohmann::json> Fetch(const RouteConfig&) const;
private:
    std::string api_key_;
    HttpFetcher http_fetcher_;

    cpr::Parameters GenerateParameters(const RouteConfig&) const;
};
