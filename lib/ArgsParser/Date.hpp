#pragma once

#include <cinttypes>
#include <cstddef>
#include <string>

class Date {
public:
    bool Parse(const std::string& str);
    bool IsCorrect() const;
    std::string GetStr() const;
private:
    uint32_t year;
    uint32_t month;
    uint32_t day;

    bool ConvertToNumber(const char*, size_t, uint32_t&);
};
