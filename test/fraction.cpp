#include <iostream>
#include "Fraction/Fraction"

int main() {
    std::cout << "=== Fraction Library Full Test ===\n\n";

    // --------- Création de fractions ----------
    Fraction<int,int> f1(3,4);
    Fraction<long,int> f2(5,2);
    Fraction<int,long> f3(7,3);
    Fraction<long,long> f4(2,5);
    Fraction<double,double> f5(0.5, 2.0);

    std::cout << "f1 = " << f1 << "\n";
    std::cout << "f2 = " << f2 << "\n";
    std::cout << "f3 = " << f3 << "\n";
    std::cout << "f4 = " << f4 << "\n";
    std::cout << "f5 = " << f5 << "\n\n";

    // --------- Opérations fraction + fraction ----------
    auto sum1 = f1 + f2;
    auto diff1 = f2 - f3;
    auto prod1 = f3 * f4;
    auto div1 = f2 / f1;

    std::cout << "f1 + f2 = " << sum1 << "\n";
    std::cout << "f2 - f3 = " << diff1 << "\n";
    std::cout << "f3 * f4 = " << prod1 << "\n";
    std::cout << "f2 / f1 = " << div1 << "\n\n";

    // --------- Opérations fraction + scalaire ----------
    int scalar = 2;
    auto sum2 = f1 + scalar;
    auto sum3 = scalar + f2;
    auto diff2 = f3 - scalar;
    auto diff3 = scalar - f4;
    auto prod2 = f1 * scalar;
    auto prod3 = scalar * f2;
    auto div2 = f1 / scalar;
    auto div3 = scalar / f2;

    std::cout << "f1 + 2 = " << sum2 << "\n";
    std::cout << "2 + f2 = " << sum3 << "\n";
    std::cout << "f3 - 2 = " << diff2 << "\n";
    std::cout << "2 - f4 = " << diff3 << "\n";
    std::cout << "f1 * 2 = " << prod2 << "\n";
    std::cout << "2 * f2 = " << prod3 << "\n";
    std::cout << "f1 / 2 = " << div2 << "\n";
    std::cout << "2 / f2 = " << div3 << "\n\n";

    // --------- Test des fonctions membres ----------
    Fraction<int,int> f6(6,8);
    std::cout << "f6 (avant simplification) = " << f6 << "\n";
    f6.simplify();
    std::cout << "f6 (après simplification) = " << f6 << "\n";

    auto f7 = f1.inverse();
    std::cout << "Inverse de f1 = " << f7 << "\n";

    auto f8 = f1.pow(3);
    std::cout << "f1^3 = " << f8 << "\n";

    // --------- Comparaisons ----------
    std::cout << std::boolalpha;
    std::cout << "f1 == f2? " << (f1 == f2) << "\n";
    std::cout << "f3 != f4? " << (f3 != f4) << "\n";
    std::cout << "f1 < f2? " << (f1 < f2) << "\n";
    std::cout << "f2 > f3? " << (f2 > f3) << "\n";
    std::cout << "f4 < 1? " << (f4 < 1) << "\n";
    std::cout << "3 > f1? " << (3 > f1) << "\n\n";

    // --------- std::common_type_t ----------
    using CT1 = std::common_type_t<int,long,double>;
    std::cout << "Example of common_type_t<int,long,double> = " << typeid(CT1).name() << "\n\n";

    // --------- Test lecture depuis std::cin ----------
    // Fraction<int,int> f_input;
    // std::cout << "Enter a fraction (num/deno) : ";
    // std::cin >> f_input;
    // std::cout << "You entered: " << f_input << "\n";

    std::cout << "=== All tests completed ===\n";

    return 0;
}
