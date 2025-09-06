#include <iostream>
#include "math.h"
using namespace std;

int main() {
    cout << IWASMath::is_int(5) << "\n";       // true (int)
    cout << IWASMath::is_int(5.0) << "\n";     // true (double)
    cout << IWASMath::is_int(-3.7) << "\n";    // false (double)
    cout << IWASMath::is_int(0.0f) << "\n";    // true (float)
}
