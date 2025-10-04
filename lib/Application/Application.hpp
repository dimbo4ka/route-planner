#pragma once

#include "lib/ArgsParser/ArgsParser.hpp"

class Application {
public:
    void Run(int, char**);
private:
    ArgsParser parser_;
};
