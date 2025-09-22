#include "ScalarConverter.hpp"
#include <cstring>
#include <cctype>


bool isInt(std::string &str) {
    bool res = false;
    if (str.length() == 1 && (str[0] >= 48 && str[0] <= 57))
        return !res;
    return res;
}

bool isChar(std::string &str) {
    bool res = false;
    if (str.length() == 1 && (str[0] >= 32 && str[0] < 127) && !isInt(str))
        return !res;
    if (str.length() == 3 && str[0] == 39 && str[2] == 39 && (str[1] >= 32 && str[1] < 127))
        return !res;
    return res;
}

bool isFloat(std::string &str) {
    bool res = true;
    bool dot = false;
    int len = str.length();

    if (str[len - 1] == 102) {
        for (int i = 0; i < len - 1; i++) {
            if (str[i] == 43 || str[i] == 45) {
                if (!isdigit(str[i + 1]))
                    break;
                else
                    continue;
            }
            if (!dot && strchr(".", str[i]) && isdigit(str[i + 1]) && isdigit(str[i - 1])) {
                dot = !dot;
                continue;
            }  
            if (res && !isdigit(str[i])) res = !res;
        }
    }
    return (res && dot);
}

bool isDouble(std::string &str) {
    bool res = true;
    bool dot = false;
    int len = str.length();

    for (int i = 0; i < len; i++) {
        if (str[i] == 43 || str[i] == 45) {
            if (!isdigit(str[i + 1]))
                break;
            else
                continue;
        }
        if (!dot && strchr(".", str[i]) && isdigit(str[i + 1]) && isdigit(str[i - 1])) {
            dot = !dot;
            continue;
        }  
        if (res && !isdigit(str[i])) res = !res;
    }
    return (res && dot);
} 
// bool isPseudoLiteral() {}

SclarConverter::SclarConverter() {}
SclarConverter::~SclarConverter() {}

void SclarConverter::convert(std::string literal) {
    std::cout << "isChar: " << isChar(literal) << std::endl;
    std::cout << "isInt: " << isInt(literal) << std::endl;
    std::cout << "isFloat: " << isFloat(literal) << std::endl;
    std::cout << "isDouble: " << isDouble(literal) << std::endl;

}