#include "ScalarConverter.hpp"

int main(int n, char *arg[]) {
    if (n == 2) {
        SclarConverter::convert(arg[1]);
    } else {
        std::cout << "Enter: ./convertor <char|int|float|double>";
    }
    return 0;
}