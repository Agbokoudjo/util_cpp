#include <iostream>
#include "print.h"
int main() {
    int P = 55, N = 10;
    std::string message = oss_printf("Fatal error: P=", P, " must not be greater than N=", N);
    std::cout << message << "\n"; // Fatal error: P=5 must not be greater than N=10


    P = 15, N = 10;
    try {
        if (P > N) {
            throw std::invalid_argument(oss_printf("Fatal error: P=", P, " must not be greater than N=", N));
        }
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
    }
    return 0 ;
}
