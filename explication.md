## 1️⃣ Définition de `constexpr`

`constexpr` signifie **“constant expression”** → **expression constante**.

* Il indique au compilateur que **la valeur ou la fonction peut (et doit si possible) être évaluée à la compilation**.
* Cela permet de générer du code plus rapide et d’éviter certaines calculs à l’exécution.

---

## 2️⃣ `constexpr` dans une fonction

Exemple simple :

```cpp
constexpr int square(int x) {
    return x * x;
}

int main() {
    int arr[square(5)]; // square(5) évalué à la compilation → arr[25]
}
```

* Ici, `square(5)` est connu **à la compilation**, donc le compilateur peut créer directement un tableau de taille 25.
* Si la fonction **n’était pas `constexpr`**, ce calcul se ferait à l’exécution.

---

## 3️⃣ `if constexpr` (depuis C++17)

Dans notre fonction `is_nt` :

```cpp
if constexpr (std::is_integral_v<T>) {
    return true;
} else if constexpr (std::is_floating_point_v<T>) {
    return std::floor(std::fabs(val)) == std::fabs(val);
}
```

### Différence avec `if` classique

* `if constexpr` est **résolu à la compilation**, pas à l’exécution.
* Cela signifie que **seule la branche “vraie” pour le type utilisé est compilée**.
* Les autres branches sont **ignorées complètement**, donc aucun risque d’erreur si elles contiennent du code incompatible avec le type.

Exemple :

```cpp
template<typename T>
void test(T val) {
    if constexpr (std::is_integral_v<T>) {
        std::cout << "Type entier\n";
    } else {
        std::cout << "Type flottant\n";
    }
}

test(5);    // affiche "Type entier"
test(3.14); // affiche "Type flottant"
```

* Si on avait utilisé un `if` classique, le code pour l’autre branche serait aussi compilé → pourrait causer une **erreur de compilation** pour certains types.

---

## 4️⃣ En résumé

* `constexpr` = **évaluation à la compilation si possible**.
* `if constexpr` = **choix de branche à la compilation** → très utile pour le code générique (templates).
* Permet du code **plus sûr, plus rapide et flexible**, surtout avec les templates.

---

Si tu veux, je peux te **réécrire la fonction `is_nt` en version C++23 avec concepts et `if constexpr`**, en te montrant exactement **comment le compilateur choisit la bonne branche**.


