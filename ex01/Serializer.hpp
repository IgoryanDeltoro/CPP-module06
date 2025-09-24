#ifndef SERIALIZER_HPP
#define SERIALIZER_HPP
#include "Data.hpp"
#include <stdint.h>

struct Data;

class Serializer {
    private:
        Serializer();
        Serializer(const Serializer &oter);
        Serializer &operator=(const Serializer &oter);

    public:
        static Data* deserialize(uintptr_t raw);
        static uintptr_t serialize(Data* ptr);
};

#endif