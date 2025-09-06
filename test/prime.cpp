#include <iostream>
#include "math.h"
int main() {
    cpp_int big1 = "10000000019";   // connu comme premier
    cpp_int big2 = "10000000021";   // non premier

    std::cout << big1 << " is prime? " << IWASMath::is_prime_mr(big1) << "\n";
    std::cout << big2 << " is prime? " << IWASMath::is_prime_mr(big2) << "\n";

     cpp_int big = "10000000019"; // grand nombre
    std::cout << IWASMath::is_prime_boost(big) << "\n"; // 1 (true) si premier
    return 0 ;
}
