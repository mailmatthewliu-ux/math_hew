//
// Created by mailm on 29/12/2026.
//

#include "vector.h"
#include "uint_str.h"

int main() {
    Vector<int> a({1,2,3});
    std::cout << a << std::endl;
    Array<Vector<double>> set = {{1,3,5},{9,3,2},{5,0,4}};
    std::cout << set[0] << set[1] << set[2] << std::endl;
    gram_schmidt(set);
    std::cout << set[0] << set[1] << set[2] << std::endl;
    std::cout << (set[0],set[1]) << (set[1],set[2]) << (set[0],set[2]) << std::endl;
    return 0;
}