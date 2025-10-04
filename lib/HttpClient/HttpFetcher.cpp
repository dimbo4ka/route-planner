#include "HttpFetcher.hpp"

#include <iostream>

HttpFetcher::HttpFetcher(const std::string& url) 
    : url_(url)
    {}

std::optional<nlohmann::json> HttpFetcher::Fetch(
        const cpr::Parameters& params) const {
    cpr::Response response = cpr::Get(url_, params);

    const int SUCCESS_STATUS_CODE = 200;
    if (response.status_code != SUCCESS_STATUS_CODE) {
        std::cerr 
            << "Error: failed to process data from HTTP request\n"
            << "Status code - " << response.status_code << '\n';
        return std::nullopt;
    }

    try {
        return nlohmann::json::parse(response.text);
    } catch (const nlohmann::json::parse_error&) {
        std::cerr 
            << "HTTP request parsing failed\n";
        return std::nullopt;
    }
}
