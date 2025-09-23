#include "ScalarConverter.hpp"

SclarConverter::SclarConverter() {}
SclarConverter::~SclarConverter() {}

enum PseudoType {
    PSEUDO_NONE,
    PSEUDO_FLOAT,
    PSEUDO_DOUBLE
};

PseudoType getPseudoLiteralType(const std::string &str) {
    if (str == "nanf" || str == "+inff" || str == "-inff")
        return PSEUDO_FLOAT;
    if (str == "nan" || str == "+inf" || str == "-inf")
        return PSEUDO_DOUBLE;
    return PSEUDO_NONE;
}

static bool isChar(const std::string &str) {
    if (str.length() == 1 && !isdigit(str[0]))
        return true; 
    if (str.length() == 3 && str[0] == 39 && str[2] == 39 &&
        str[1] >= 32 && str[1] < 127)
        return true; 
    return false;
}


static bool isInt(const std::string &str) {
    if (str.empty()) return false;

    size_t i = 0;
    if (str[i] == 43 || str[i] == 45) i++;
    if (i == str.length()) return false;

    for (; i < str.length(); i++) {
        if (!isdigit(str[i]))
            return false;
    }
    return true;
}


static bool isFloat(const std::string &str) {
    if (str.empty() || str[str.length() - 1] != 102)
        return false;

    bool dot = false;
    size_t i = 0;
    if (str[i] == 43 || str[i] == 45) i++;
    if (i == str.length() - 1) return false;

    for (; i < str.length() - 1; i++) {
        if (str[i] == 46) {
            if (dot) return false; 
            dot = true;
        } else if (!isdigit(str[i]))
            return false;
    }
    return dot;
}


static bool isDouble(const std::string &str) {
    if (str.empty())
        return false;

    bool dot = false;
    size_t i = 0;
    if (str[i] == 43 || str[i] == 45) i++;
    if (i == str.length()) return false;

    for (; i < str.length(); i++) {
        if (str[i] == 46) {
            if (dot) return false;
            dot = true;
        } else if (!isdigit(str[i]))
            return false;
    }
    return dot;
}

static void printFloat(double value) {
    std::cout << "float: " << std::fixed << std::setprecision((value == (int)value) ? 1 : 6)
              << static_cast<float>(value) << "f" << std::endl;
}

static void printDouble(double value) {
    std::cout << "double: " << std::fixed << std::setprecision((value == (int)value) ? 1 : 6)
              << value << std::endl;
}

static bool isPseudoLiteral(const std::string &literal) {
    if (getPseudoLiteralType(literal) == PSEUDO_DOUBLE || getPseudoLiteralType(literal) == PSEUDO_FLOAT)
        return true;
    return false;
}

void handleConvert(int idx, std::string literal) {
    switch (idx)
    {
        case 0: {
            std::cout << "char: impossible" << std::endl;
            std::cout << "int: impossible" << std::endl;
            if (getPseudoLiteralType(literal) == PSEUDO_FLOAT) {
                std::cout << "float: " << literal << std::endl;
                std::cout << "double: " << literal.substr(0, literal.length() - 1) << std::endl;
            } else {
                std::cout << "float: " << literal + "f" << std::endl;
                std::cout << "double: " << literal << std::endl;
            }
        }
        break;
        case 1: {
            float f = strtof(literal.substr(0, literal.length() - 1).c_str(), NULL);
            if (f < 32 || f > 126)
                std::cout << "char: Non displayable" << std::endl;
            else
                std::cout << "char: '" << static_cast<char>(f) << "'" << std::endl;
            if (f > INT_MAX || f < INT_MIN)
                std::cout << "int: impossible" << std::endl;
            else
                std::cout << "int: " << static_cast<int>(f) << std::endl;
            printFloat(f);
            printDouble(f);
        }
        break;
        case 2: {
            double d = strtod(literal.c_str(), NULL);
            if (d < 32 || d > 126)
                std::cout << "char: Non displayable" << std::endl;
            else
                std::cout << "char: '" << static_cast<char>(d) << "'" << std::endl;
            if (d > INT_MAX || d < INT_MIN)
                std::cout << "int: impossible" << std::endl;
            else
                std::cout << "int: " << static_cast<int>(d) << std::endl;
            printFloat(d);
            printDouble(d);
        }
        break;
        case 3: {
            char c = literal.length() == 1 ? literal[0] : literal[1];
            int ascii_int = static_cast<int>(c);
            std::cout << "char: '" << c << "'" << std::endl;
            std::cout << "int: " << ascii_int << std::endl;
            printFloat(ascii_int);
            printDouble(ascii_int);
        }
        break;
        case 4: {
            long num = atol(literal.c_str());
            if (num > INT_MAX || num < INT_MIN) {
                std::cout << "char: impossible" << std::endl;
                std::cout << "int: impossible" << std::endl;
            } else {
                int n = static_cast<int>(num);
                if (n < 32 || n > 126)
                    std::cout << "char: Non displayable" << std::endl;
                else
                    std::cout << "char: '" << static_cast<char>(n) << "'" << std::endl;
                std::cout << "int: " << n << std::endl;
                printFloat(n);
                printDouble(n);
            }
        }
        break;
    }
}

void SclarConverter::convert(std::string literal) {
    if (literal.empty()) return;
    typedef bool (*typeChecker)(const std::string &str);
    typeChecker funcs[] = {isPseudoLiteral, isFloat, isDouble, isChar, isInt};
    for (int i = 0; i < 5; i++) {
        if (funcs[i](literal)) {
            handleConvert(i, literal);
        }
    }
}