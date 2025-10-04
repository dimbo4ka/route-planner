#include "ArgsParser.hpp"

#include <iostream>
#include <fstream>

#include "lib/ArgParser.h"

bool ArgsParser::Parse(int argc, char** argv) { 
    ArgumentParser::ArgParser parser("Schedule parser");
    parser.AddStringArgument('f', "from").Default("Санкт-Петербург");
    parser.AddStringArgument('t', "to").Default("Чебоксары");
    parser.AddStringArgument('p', "path", "path to api key").Default("API_KEY.txt");
    parser.AddStringArgument('c', "dir", "cache directory").Default("cache");
    parser.AddStringArgument('d', "date", "YYYY-MM-DD");

    if (!parser.Parse(argc, argv)) {
        std::cerr << "Incorrect argument\n";
        return false;
    }
    
    if (!date.Parse(parser.GetStringValue("date"))) {
        std::cerr << "Incorrect date format\n";
        return false;
    }
    if (!date.IsCorrect()) {
        std::cerr << "Incorrect date\n";
        return false;
    }

    first_city = parser.GetStringValue("from");
    second_city = parser.GetStringValue("to");
    cache_directory = parser.GetStringValue("dir");
    api_path = parser.GetStringValue("path");

    std::ifstream api_file(api_path);
    if (!api_file.is_open()) {
        std::cerr << "Incorrect file path\n";
        return false;
    }
    if (!(api_file >> api_key)) {
        std::cerr << "Failed to read api key\n";
        return false;
    }

    return true;
}
