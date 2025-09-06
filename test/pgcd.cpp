#include <iostream>
#include <numeric> // pour std::gcd
#include "math.h"
using namespace IWASMath;
int main() {
    try {
        std::cout << pgcd_two(120, 300) << "\n";               // 60 (int)
        std::cout << pgcd_two(84LL, 36) << "\n";               // 12 (long long)
        std::cout << pgcd_two(922337, 3688) << "\n"; // long long
    } catch (const std::exception &e) {
        std::cerr << e.what() << "\n";
    }

    std::vector<cpp_int> vals = { 120, 300, 450 };

    cpp_int g = pgcd_multi(vals);
    std::cout << "PGCD = " << g << std::endl; // Résultat attendu : 30

      // Avec un vecteur
    std::vector<int> nums = {120, 300, 450};
    std::cout << "PGCD (vector) = " << pgcd_multi(nums) << "\n"; // 30

    // Avec des arguments multiples
    std::cout << "PGCD (variadic) = " << pgcd_multi(84, 36, 12, 48, 60) << "\n"; // 12


     // ✅ Version avec variadic
    std::cout << "PGCD (variadic) = " << pgcd_multi(84, 36, 12, 48, 60) << "\n"; // 12

    // ✅ Version avec Boost
    cpp_int big1("123456789123456789123456789");
    cpp_int big2("987654321987654321987654321");
    std::cout << "PGCD (boost) = " << IWASMath::pgcd_boost(big1, big2) << "\n";
    return 0 ;
}
