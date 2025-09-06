
/*!
 * This file is part of the project by AGBOKOUDJO Franck.
 *
 * (c) AGBOKOUDJO Franck <internationaleswebservices@gmail.com>
 * Phone: +229 01 67 25 18 86
 * LinkedIn: https://www.linkedin.com/in/internationales-web-apps-services-120520193/
 * Github: https://github.com/Agbokoudjo/
 * Company: INTERNATIONALES WEB APPS & SERVICES
 *
 * For more information, please feel free to contact the author.
 */

#pragma once
#include <cmath>
#include <type_traits>
#include <stdexcept>
#include <boost/multiprecision/cpp_int.hpp>
#include <boost/multiprecision/cpp_dec_float.hpp>
#include <boost/random.hpp>
#include <random>
#include <ctime>
#include <vector>
#include "print.h"
using boost::multiprecision::cpp_int; 

namespace IWASMath {  

template<typename T>
bool is_int(T const &val) 
{
    if constexpr (std::is_integral_v<T>) {
        // Si c'est déjà un entier, c'est vrai
        return true;
    } else if constexpr (std::is_floating_point_v<T>) {
        // Si c'est un réel, on vérifie qu'il n'a pas de partie fractionnaire
        return std::floor(std::fabs(val)) == std::fabs(val);
    } else {
        static_assert(std::is_arithmetic_v<T>, "Type non numérique !");
        return false; // pour satisfaire le compilateur
    }
}

// Factorielle avec Boost.Multiprecision
inline cpp_int boost_factoriel(unsigned int n) {
	 if (n < 0 || !is_int(n)) {
        throw std::invalid_argument(oss_printf("Fatal error: the number" ,n ,"must be a positive integer"));
    }
   
    cpp_int fact = 1;
    for (unsigned int i = 1; i <= n; ++i)
        fact *= i;

    return fact;
}


template<typename TargP, typename TargN, typename FactorialFunc>
auto arrang(TargP const &P, TargN const &N, FactorialFunc factorial) {
    if (P > N) {
        throw std::invalid_argument(oss_printf("Fatal error: P=", P, " must not be greater than N=", N));
    }

    // formule des arrangements: A(N, P) = N! / (N-P)!
    auto result_arrang=(factorial(N) / factorial(N - P));

    return result_arrang ;
}

// Vérifie si un nombre est premier
template<typename Tp>
bool is_prime(Tp const& p) {
    if (!is_int(p)) {
        throw std::invalid_argument(
            oss_printf("Fatal error: the number ", p, " must be an integer.")
        );
    }

    auto abs_value = static_cast<long long>(std::llabs(p));
    if (abs_value < 2) return false;
    if (abs_value == 2) return true;
    if (abs_value % 2 == 0) return false;

    long long limit = static_cast<long long>(std::sqrt(abs_value));
    for (long long j = 3; j <= limit; j += 2) {
        if (abs_value % j == 0) {
            return false;
        }
    }
    return true;
}


// Vérifie si un grand nombre est premier (naïf)
bool is_prime_boost(const cpp_int& p) {
    if (p < 0) {
        throw std::invalid_argument(
            oss_printf("Fatal error: negative numbers",p," cannot be prime."
        ));
    }

    if (p < 2) return false;
    if (p == 2) return true;
    if (p % 2 == 0) return false;


    // Vérification naïve pour tous les nombres impairs
    for (cpp_int j = 3; j * j <= p; j += 2) {
        if (p % j == 0) return false;
    }

    return true;
}

cpp_int mod_exp(cpp_int base, cpp_int exp, const cpp_int& mod) {
    cpp_int result = 1;          // Résultat initialisé à 1 (neutre pour la multiplication)
    base %= mod;                 // Réduction de la base modulo "mod" pour éviter les grands nombres

    while (exp > 0) {            // Tant que l'exposant est supérieur à 0
        if (exp % 2 == 1)        // Si l'exposant est impair
            result = (result * base) % mod;  // Multiplier le résultat par la base et réduire modulo

        base = (base * base) % mod; // Élever la base au carré et réduire modulo
        exp /= 2;                   // Diviser l'exposant par 2 (décalage binaire à droite)
    }

    return result;  // Retourne (base^exp) % mod
}

bool is_prime_mr(const cpp_int& n, int iterations = 10) {
    if (n < 2) return false;                 // 0 et 1 ne sont pas premiers
    if (n == 2 || n == 3) return true;       // 2 et 3 sont premiers
    if (n % 2 == 0) return false;            // Tous les nombres pairs > 2 ne sont pas premiers

    // Décomposer n-1 en d * 2^r
    cpp_int d = n - 1;                       // d commence à n-1
    int r = 0;                               // Compteur de facteurs 2
    while (d % 2 == 0) {                     // Tant que d est pair
        d /= 2;                              // Diviser par 2
        r++;                                 // Compter combien de fois on divise
    }
    // Ici on a n-1 = d * 2^r avec d impair

    // Générateur de nombres aléatoires pour choisir les bases a
    std::mt19937 gen(static_cast<unsigned>(std::time(nullptr)));  // RNG basé sur le temps
    std::uniform_int_distribution<long long> dist(2, std::numeric_limits<long long>::max());

    for (int i = 0; i < iterations; i++) {   // Répéter plusieurs fois pour plus de fiabilité
        cpp_int a = dist(gen) % (n - 4) + 2; // Choisir un "a" aléatoire dans [2, n-2]

        cpp_int x = mod_exp(a, d, n);        // Calculer a^d % n

        if (x == 1 || x == n - 1) continue;  // Si x vaut 1 ou n-1, le test est validé pour ce tour

        bool composite = true;               // On suppose que n est composé
        for (int j = 1; j < r; j++) {        // Vérifier les puissances successives de x
            x = (x * x) % n;                 // Élever x au carré modulo n

            if (x == n - 1) {                // Si on obtient n-1, alors le test passe
                composite = false;
                break;
            }
        }

        if (composite) return false;         // Si jamais aucun x == n-1, alors n est composé
    }

    return true;  // Si tous les tests passent, n est "probablement premier"
}

template<typename Ta, typename Tb>
auto pgcd_two(Ta const &a, Tb const &b) {
    // Conversion en valeur absolue
    auto a1 = std::llabs(static_cast<long long>(a));
    auto b1 = std::llabs(static_cast<long long>(b));

    // Vérification que ce sont bien des entiers
    if (!is_int(a1) || !is_int(b1)) {
        throw std::invalid_argument(
            oss_printf("Fatal error: the numbers ", a, " and ", b, " must be integers. -- Franck AGBOKOUDJO")
        );
    }

    // Cas particulier : les deux sont nuls
    if (a1 == 0 && b1 == 0) {
        throw std::invalid_argument(
            oss_printf("Fatal error: the two integers ", a, " and ", b, " are both zero. -- Franck AGBOKOUDJO")
        );
    }

    // Si égaux → c’est leur PGCD
    if (a1 == b1) return a1;

    // Si l’un est nul → c’est l’autre
    if (a1 == 0) return b1;
    if (b1 == 0) return a1;

    // Permutation si b1 > a1
    if (a1 < b1) {
        std::swap(a1, b1);
    }

    // Algorithme d’Euclide
    auto r = 0;
    while (b1 != 0) {
        r = a1 % b1;
        a1 = b1;
        b1 = r;
    }

    return a1;
}
template<typename T>
auto pgcd_multi(T a) {
    return a; // retourne le nombre lui-même
}

// -------------------------
// 🔹 PGCD avec std::vector
// -------------------------
template<typename T>
auto pgcd_multi(const std::vector<T>& numbers) {
    if (numbers.empty()) {
        throw std::invalid_argument("Error: empty list provided to gcd_multi() -- Franck AGBOKOUDJO");
    }

    auto result = numbers[0];
    for (size_t i = 1; i < numbers.size(); ++i) {
        try{
            result = pgcd_two(result, numbers[i]);

        }catch (const std::exception& e) {
           throw e ;
        }
    }
    return result;
}

// -------------------------
// 🔹 PGCD avec variadic template
// -------------------------
template<typename T, typename... Args>
auto pgcd_multi(T first, Args... rest) {
    if constexpr (sizeof...(rest) == 0) {
        return first; // cas de base
    } 
    
    try{
         return pgcd_two(first, pgcd_multi(rest...));
    }catch (const std::exception& e) {
        throw e ;
    }
}

//
// 🔹 BOOST.Multiprecision (optionnel)
//
// #ifdef USE_BOOST

inline cpp_int pgcd_boost(const cpp_int& a, const cpp_int& b) {
    cpp_int x = a, y = b;
    while (y != 0) {
        cpp_int r = x % y;
        x = y;
        y = r;
    }
    return x;
}
// #endif

}