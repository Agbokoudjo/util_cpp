#include <iostream>
#include "math.h"

int main() {
    try {
       unsigned   int n = 180;
    std::cout << "10000! avec Boost = " << IWASMath::boost_factoriel(n) << "\n";
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
    }
   return 0;
}