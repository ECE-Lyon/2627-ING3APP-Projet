# Notions de C du projet

> Fichier tenu par l'enseignant. N'utilisez dans `src/` et `main.c` **que** les notions ci-dessous.
> En cas de doute, demandez à votre enseignant avant d'utiliser autre chose.

## ✅ Vues en cours

- Variables, types de base (`int`, `float`, `double`, `char`), constantes `#define`
- Casts explicites, division entière et modulo
- `printf`, `scanf`
- Conditions `if` / `else`, opérateur ternaire `? :`, `switch` / `case`
- Boucles `for`, `while`, `do … while`
- Fonctions, passage par valeur, **passage par adresse**
- Structures (`struct`, `typedef struct`)
- Tableaux automatiques
- Chaînes de caractères : tableaux de `char`, `'\0'`, fonctions de `<string.h>` (`strlen`, `strcpy`, `strcat`, `strcmp`)
- Nombres aléatoires : `rand()`, `srand()`, `time(NULL)`
- Programmation multi-fichiers : `.c` / `.h`, gardes d'inclusion `#ifndef`

## 🆕 Rencontrées dans le projet

Elles apparaissent dans le code fourni ou dans les pistes des `TODO`. Vous devez savoir les expliquer.

| Notion | Où | Remarque |
|---|---|---|
| L'opérateur `->` | Jour 1 | `pCombattant->pv` est un raccourci pour `(*pCombattant).pv`. |
| `const` sur un paramètre | Jour 1 | `const char nom[]` : « cette fonction ne modifie pas le nom ». |
| Formats de `printf` : `%-12s`, `%3d` | Code fourni | Largeur fixe, pour aligner l'affichage (`afficherCombattant`, `afficherClassement`). |
| Affectation d'une structure entière | Jours 2 et 5 | `Combattant temporaire = participants[i];` copie tous les champs d'un coup. |
| Tableau 2D de caractères | Jour 3 | Un tableau de chaînes : `syllabes[2]` est la chaîne `"bul"`. |
| Pointeur vers une structure que l'on échange | Jour 3 | Échanger deux adresses plutôt que deux structures. |
| `malloc`, `free`, `sizeof`, `NULL` | Jours 4 et 5 | Voir [docs/jour-4.md](docs/jour-4.md) et `experiences/`. |
| `long`, `%p`, `fflush(stdout)` | Jour 4 | Uniquement dans les programmes fournis de `experiences/`, expliqués en commentaire. |

## ❌ Hors programme : ne pas utiliser

- `calloc`, `realloc`
- Arithmétique des pointeurs (`p + 1`, `*(tab + i)`) : on écrit `tab[i]`
- Pointeurs de pointeurs, pointeurs de fonctions
- Listes chaînées et autres structures dynamiques
- Fichiers (`fopen`…)
- Variables globales et `static` hors fonction
- Récursivité
- `goto`, `union`, macros avec paramètres
- Bibliothèques autres que la bibliothèque standard du C

*Exception : `tests/mini_test.h` est un fichier d'infrastructure fourni. Il utilise des macros et des variables `static` ; vous n'avez pas à le modifier. Vous devez en revanche savoir **lire** un test qui l'utilise.*
