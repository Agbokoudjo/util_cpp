#include <iostream>
#include "math.h" // contient boost_factoriel

int main() {
    try {
        unsigned int N = 10, P = 3;
        auto result = IWASMath::arrang<unsigned int, unsigned int>(
            P, N, IWASMath::boost_factoriel
        );
        std::cout << "A(10,3) = " << result << "\n";
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
    }

     try {
        unsigned int Q = 14, R = 3;
        auto result = IWASMath::arrang<unsigned int, unsigned int>(
            Q, R, IWASMath::boost_factoriel
        );
        std::cout << "A(10,3) = " << result << "\n";
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
    }
}
