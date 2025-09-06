#include <iostream>

int main() {
    try {
        // Charge la fonction à la volée
        auto is_int = load_module_function<bool(*)(double)>("../src/Math.h", "is_int");

        std::cout << is_int(5.0) << "\n";   // 1
        std::cout << is_int(-3.7) << "\n";  // 0
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
    }
}
