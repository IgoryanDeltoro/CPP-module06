#include "ScalarConverter.hpp"
#include <cstring>
#include <cctype>

enum PseudoType {
    PSEUDO_NUN,
    PSEUDO_FLOAT,
    PSEUDO_DOUBLE
};

PseudoType getPseudoLiteralTepe(const std::string &str) {
    if (str == "nanf" || str == "+inff" || str == "-inff")
        return PSEUDO_FLOAT;
    if (str == "nan" || str == "+inf" || str == "-inf")
        return PSEUDO_DOUBLE;
    return PSEUDO_NUN;
}

bool isInt(std::string &str) {
    if (str.empty()) return false;
    size_t i = 0;
    if (str[i] == 43 || str[i] == 45) i++;
    if (i == str.length()) return false;
    while (str[i]) {
        if (!isdigit(str[i]))
            return false;
    }
    return true;
}

bool isChar(std::string &str) {
    if (str.length() == 1 && !isdigit(str[0]))
        return true;
    if (str.length() == 3 && str[0] == 39 && str[2] == 39 && (str[1] >= 32 && str[1] < 127))
        return true;
    return false;
}

bool isFloat(std::string &str) {
    if (getPseudoLiteralTepe(str) == PSEUDO_FLOAT)
        return true;
    size_t len = str.length();
    if (str.empty() || str[len - 1] != 'f')
        return false;
    bool dot = false;
    for (size_t i = 0; i < len - 1; i++) {
               
        if (i == 0 && (str[i] == 43 || str[i] == 45))  continue;
        if (str[i] == '.') {
            if (dot) return false;
                dot = true;
                continue;
        }  
        if (!isdigit(str[i])) return false;
    }
    return (dot);
}

bool isDouble(std::string &str) {
    if (getPseudoLiteralTepe(str) == PSEUDO_DOUBLE)
        return true;
    if (str.empty())
        return false;
    bool dot = false;
    size_t len = str.length();
    for (size_t i = 0; i < len - 1; i++) {
               
        if (i == 0 && (str[i] == 43 || str[i] == 45))  continue;
        if (str[i] == '.') {
            if (dot) return false;
                dot = true;
                continue;
        }  
        if (!isdigit(str[i])) return false;
    }
    return (dot);
} 

bool isPseudoLiteral(const std::string &str) {
    if (getPseudoLiteralTepe(str) == PSEUDO_DOUBLE || getPseudoLiteralTepe(str) == PSEUDO_DOUBLE){
        return true;
    }
    return false;
}

SclarConverter::SclarConverter() {}
SclarConverter::~SclarConverter() {}

void SclarConverter::convert(std::string literal) {
    std::cout << "isChar: " << isChar(literal) << std::endl;
    std::cout << "isInt: " << isInt(literal) << std::endl;
    std::cout << "isFloat: " << isFloat(literal) << std::endl;
    std::cout << "isDouble: " << isDouble(literal) << std::endl;
    std::cout << "isPseudoLiteral: " << isPseudoLiteral(literal) << std::endl;
}