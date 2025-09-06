# util_cpp

Projet C++ développé par **AGBOKOUDJO Franck** pour manipuler des fractions génériques et d’autres utilitaires.

---

## Auteurs
- **AGBOKOUDJO Franck**  
  Email : internationaleswebservices@gmail.com  
  GitHub : [Agbokoudjo](https://github.com/Agbokoudjo/)  
  LinkedIn : [Profil LinkedIn](https://www.linkedin.com/in/internationales-web-apps-services-120520193/)

---

## Description du projet

Ce projet contient des utilitaires C++ pour :

- Manipuler des fractions génériques (`Fraction<N,D>`) avec numérateur et dénominateur de types différents.
- Effectuer des opérations arithmétiques (`+`, `-`, `*`, `/`) entre fractions ou avec des nombres.
- Comparer des fractions avec les opérateurs (`==`, `!=`, `<`, `>`).
- Simplifier automatiquement les fractions.
- Élever une fraction à une puissance avec gestion des grands nombres via Boost si nécessaire.
- Afficher les fractions facilement dans la console.

---

## Aperçus du projet

### 1. Code et affichage principal
![Affichage du code](img/print_cod.png)  
![Exécution main arrangée](img/main_arrang.png)  

### 2. Gestion des entiers
![Vérification d'entiers](img/is_int.png)  
![Code vérification entier](img/is_int_code.png)  

### 3. Classe Fraction
![Fraction.h Partie 1](img/FractionH1.png)  
![Fraction.h Partie 2](img/FractionH.png)  

### 4. Organisation du projet
![Organisation](img/arrang.png)  

### 5. Fonction Factorielle avec Boost
![Factorielle Boost](img/boos_factorile.png)  

---

## Fonctions principales

### Classe `Fraction<N,D>`
- **Constructeurs :**
  - `Fraction(N const& num, D const& deno)` : créer une fraction avec numérateur et dénominateur.
  - `Fraction(Fraction<N,D> const& other)` : constructeur de copie.
  - `Fraction(Fraction<N,D>&& other) noexcept` : constructeur de déplacement.
  
- **Opérateurs arithmétiques :**
  - `+=`, `-=`, `*=`, `/=` : opérations sur fractions ou nombres, avec conversion automatique entre types via `std::common_type_t`.
  
- **Comparaisons :**
  - `==`, `!=`, `<`, `>` : fonctions adaptées pour toutes combinaisons de types.

- **Méthodes utilitaires :**
  - `simplify()` : simplifie la fraction automatiquement.
  - `pow(n)` : élève la fraction à la puissance `n` en utilisant Boost pour les grands nombres.
  - `inverse()` : retourne la fraction inversée.
  - `toDouble()` : retourne la valeur décimale de la fraction.

- **Affichage :**
  - Opérateur `<<` pour afficher la fraction dans la console.

---

## Instructions pour compiler et exécuter

```bash
# Compiler le projet
g++ -std=c++23 -Wall -I./src test/fraction.cpp -o build/fraction

# Exécuter le programme
./build/fraction
