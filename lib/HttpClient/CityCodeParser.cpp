#include "CityCodeParser.hpp"

#include <iostream>

#include "nlohmann/json.hpp"

CityCodeParser::CityCodeParser(
        const std::string& api_key, 
        const std::string& directory)
    : api_key_(api_key)
    , http_fetcher_("https://api.rasp.yandex.net/v3.0/stations_list/")   
    , cache_service_(directory) 
    {}

std::optional<std::string> CityCodeParser::GetCityCode(
        const std::string& title) {
    std::optional<nlohmann::json> json = FetchCityCodes();
    if (!json.has_value())
        return std::nullopt;

    if (!json.value().contains("countries"))
        return std::nullopt;

    for (const auto& country : json.value()["countries"]) {
        if (!country.contains("regions"))
            return std::nullopt;

        for (const auto& region : country["regions"]) {
            if (!region.contains("settlements"))
                return std::nullopt;

            for (const auto& settlement : region["settlements"]) {
                if (!settlement.contains("title")
                    || !settlement.contains("codes")) {
                    return std::nullopt;
                }

                if (settlement["codes"].contains("yandex_code") 
                    && title == settlement["title"]) {
                    return settlement["codes"]["yandex_code"];
                }
            }
        }
    }

    return std::nullopt;
}

cpr::Parameters CityCodeParser::GenerateParameters() const {
    return cpr::Parameters{{"apikey", api_key_}};
}

std::optional<nlohmann::json> CityCodeParser::FetchCityCodes() {
    std::optional<nlohmann::json> json = cache_service_.Fetch({"CityCodes"});
    if (json.has_value())
        return json;

    json = http_fetcher_.Fetch(GenerateParameters());
    if (!json.has_value())
        return std::nullopt;

    cache_service_.Save(json.value(), {"CityCodes"});
    return json;
}
