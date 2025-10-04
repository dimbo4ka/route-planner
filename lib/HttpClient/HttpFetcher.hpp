#pragma once

#include <optional>

#include "cpr/cpr.h"
#include "nlohmann/json.hpp"

class HttpFetcher {
public:
    HttpFetcher(const std::string&);

    std::optional<nlohmann::json> Fetch(const cpr::Parameters&) const;
private:
    cpr::Url url_;
};
