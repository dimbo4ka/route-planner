#include "Date.hpp"

#include <charconv>
#include <iostream>
#include <string>

bool Date::ConvertToNumber(const char* str, size_t size, uint32_t& result) {
    std::from_chars_result conversion_result
        = std::from_chars(
            str
            , str + size
            , result
        );
    
    return conversion_result.ec == std::errc{};
} 

bool Date::Parse(const std::string& str) {
    const size_t DATE_SIZE = 10;
    if (str.size() != DATE_SIZE)
        return false;
    
    if (str[4] != '-' || str[7] != '-')
        return false;

    if (!ConvertToNumber(&str[0], 4, year) 
        || !ConvertToNumber(&str[0] + 5, 2, month) 
        || !ConvertToNumber(&str[0] + 8, 2, day)) {
        std::cerr << "Error: Invalid date format. Expected format: YYYY-MM-DD\n";
        return false;
    }
    
    return true;
}

bool Date::IsCorrect() const {
    switch(month) {
        case 1: 
        case 3: 
        case 5: 
        case 7: 
        case 8: 
        case 10: 
        case 12: {
            return day <= 31;
        }
        case 4: 
        case 6: 
        case 9: 
        case 11: {
            return day <= 30;
        }
        case 2: {
            if ((year % 400 == 0) || ((year % 100 != 0) && (year % 4 == 0)))
                return day <= 29;

            return day <= 28; 
        }   
    }

    return day != 0;
}

std::string Date::GetStr() const {
    const uint32_t MIN_TWO_DIGIT_VALUE = 10;
    return std::to_string(year)
           + "-"
           + ((month < MIN_TWO_DIGIT_VALUE) ? "0" : "")
           + std::to_string(month)
           + "-"
           + ((day < MIN_TWO_DIGIT_VALUE) ? "0" : "")
           + std::to_string(day);
}
