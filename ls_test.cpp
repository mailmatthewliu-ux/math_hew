//
// Created by mailm on 30/12/2026.
//

#include "uint_ls.h"

using std::cout;
using std::endl;

int main() {
    uint_ls a;
    uint_ls b = 100;
    uint_str c("10");
    uint_ls d;
    d = std::move(c);
    cout << c << endl;
    cout << d << endl;
    //c.debug_print();
    d.debug_print();
    cout << uint_ls::max_small << endl;
    d = uint_ls::max_small - 1;
    cout << "start" << endl;
    (++d).debug_print();
    (++d).debug_print();
    (++d).debug_print();
    d++;
    d.debug_print();
    return 0;
}