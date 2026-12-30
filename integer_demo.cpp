//
// Created by mailm on 29/12/2026.
//

#include "uint_str.h"

int main() {
    uint_str a = "9000000000000000000000000000000000000000";
    uint_str b = "128";
    std::cout << a+b << std::endl;
    std::cout << a-b << std::endl;
    std::cout << a*b << std::endl;
    std::cout << a/b << std::endl;
    std::cout << a%b << std::endl;
    uint_str c = a + b;
    std::cout << c << std::endl;
    c = a;
    std::cout << c << std::endl;
    return 0;
}
