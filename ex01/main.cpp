#include "Serializer.hpp"

int main() {
    Data *prev_ptr = new Data();
    Data *ptr;
    
    uintptr_t addr = Serializer::serialize(prev_ptr);
    std::cout << addr << std::endl;

    ptr = Serializer::deserialize(addr);
    std::cout << ptr->str << std::endl;

    if (prev_ptr == ptr)
        std::cout << "The two addresses of class are equal!" << std::endl;
    else 
        std::cout << "The two addresses of class aren't equal!" << std::endl;

    delete ptr;
    return 0;
}