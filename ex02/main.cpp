#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <cstdlib>

Base * generate(void) {
    switch (rand() % 3)
    {
    case 0:
       return new A(); 
    case 1:
        return new B(); 
    default:
        return new C(); 
    }
}

void identify(Base* p) {
    if (dynamic_cast<A*>(p))  std::cout << "Class A* type identified.\n";  
    else if (dynamic_cast<B*>(p))  std::cout << "Class B* type identified.\n";
    else if (dynamic_cast<C*>(p))  std::cout << "Class C* type identified.\n";
    else std::cout << "Unknown type\n";
}

void identify(Base& p) {
    try{ dynamic_cast<A&>(p); std::cout << "Class A& type identified.\n"; return;}
    catch(...){ std::cerr << "Error occur while A& type casting." << '\n';}
    try{ dynamic_cast<B&>(p); std::cout << "Class B& type identified.\n"; return;}
    catch(...){ std::cerr << "Error occur while B& type casting." << '\n';}
    try{ dynamic_cast<C&>(p); std::cout << "Class C& type identified.\n"; return;}
    catch(...){ std::cerr << "Error occur while C& type casting." << '\n';}
}

int main () {
    Base *b = NULL;

    for (int i = 0; i < 5; i++) {
        std::cout << i << ": ==========================\n";
        b = generate();
        identify(b);
        identify(*b);
        std::cout << i << ": ==========================\n\n";

        if (b)
            delete b;
    }

    return 0;
}
