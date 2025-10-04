#pragma once

#include <string>

#include "Date.hpp"

class ArgsParser {
public:
    bool Parse(int, char**);

    Date date;
    std::string first_city;
    std::string second_city;
    std::string api_key;
    std::string api_path;
    std::string cache_directory;
};
