//
// Created by mailm on 30/12/2026.
//

#include "uint_ls.h"

using std::cout;
using std::endl;

int main() {
    uint_ls a;
    uint_ls b = 100;
    uint_ls c("10");
    cout << a << endl;
    cout << b << endl;
    cout << c << endl;
    uint_ls d;
    d = std::move(c);
    cout << d << endl;
    cout << c << endl;
    c.debug_print();
    d.debug_print();
    return 0;
}