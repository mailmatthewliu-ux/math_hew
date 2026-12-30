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
    uint_str c(std::move(b));
    std::cout << c << std::endl;
    c = std::move(b);
    std::cout << c << std::endl;
    std::cout << b << std::endl;
    return 0;
}
