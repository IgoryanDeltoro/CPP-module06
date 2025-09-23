#ifndef SCALARCONVERTER_HPP
#define SCALARCONVERTER_HPP
#include <iostream>
#include <climits>
#include <cstdlib>
#include <iomanip>

class SclarConverter {
    protected:
        SclarConverter();
        SclarConverter(const SclarConverter &other);
        SclarConverter &operator=(const SclarConverter &other);
        ~SclarConverter();

    public:
        static void convert(std::string literal);
};

#endif