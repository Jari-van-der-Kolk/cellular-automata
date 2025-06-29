//
// Created by Jari on 29/03/2025.
//

#ifndef DOONCE_H
#define DOONCE_H

#include <iostream>

#define MY_MACRO(x) do {            \
std::cout << "Value: " << x << "\n"; \
/* Additional code can go here */ \
} while(0)

////    Example
/*int main() {
    int a = 10;

    if (a > 5)
        MY_MACRO(a);
    else
        std::cout << "a is not greater than 5\n";

    return 0;
}*/

#endif //DOONCE_H
