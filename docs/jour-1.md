# 📅 Jour 1 — Les combattants et le hasard

> Commencez par la [mise en route du README (§ 5)](../README.md#5-jour-1--mise-en-route-30-premières-minutes) : 30 minutes à quatre.
> Il reste ensuite environ **1 h 15 de code** : les fonctions du jour sont courtes.

**Objectif :** savoir créer et afficher un combattant, et savoir tirer des nombres au hasard.

---

## Binôme A — `src/combattant.c`

| Fonction | En bref | Tests (`test_combattant`, partie « Jour 1 ») |
|---|---|---|
| `initialiserCombattant` | Remplit tous les champs d'un combattant, en copiant son nom sans déborder. | `testInitialiserChamps`, `testInitialiserNomCourt`, `testInitialiserNomTropLong` |
| `estVivant` | 1 s'il reste des PV, 0 sinon. | `testEstVivant` |
| `construireBarrePv` | Fabrique la chaîne `"##########----------"`. | `testBarreMoitie`, `testBarrePleineEtVide`, `testBarreUnPv`, `testBarreArrondi` |
| `afficherCombattant` | Affiche un combattant sur une ligne. | aucun : vérifiez à l'œil |

**Notions :** structures, passage par adresse et `->`, chaînes de caractères et `'\0'`, division entière, ternaire.

💡 Pour voir votre `afficherCombattant` avant le jour 3, ajoutez **temporairement** au début du `main` :

```c
Combattant essai;
initialiserCombattant(&essai, "Essai", 100, 20, 10);
essai.pv = 37;
afficherCombattant(essai);
```

(Et retirez ces lignes avant de commiter.)

## Binôme B — `src/hasard.c`

| Fonction | En bref | Tests (`test_hasard`) |
|---|---|---|
| `tirerEntre` | Un entier au hasard entre `min` et `max`, **bornes incluses**. | `testTirerEntreResteDansLesBornes`, `testTirerEntreAtteintLesBornes`, `testTirerEntreUneSeuleValeur`, `testTirerEntreNegatifs` |
| `tirerPourcentage` | « Vrai » dans `p` % des cas. | `testPourcentageZero`, `testPourcentageCent`, `testPourcentageTrente` |
| `calculerDegatsDeBase` | `attaque - defense / 2`, au moins 1. | `testDegatsDeBaseNormal`, `testDegatsDeBaseDivisionEntiere`, `testDegatsDeBaseMinimum` |
| `calculerDegats` | Dégâts de base × un pourcentage entre 80 et 120, avec 10 % de coups critiques. | `testDegatsDansLesBornes`, `testDegatsJamaisNuls`, `testDegatsCritiquesFrequence` |

**Notions :** `rand()`, modulo, division entière, ordre des opérations.

💡 Comment teste-t-on du hasard ? Ouvrez `tests/test_hasard.c` : on fait 10 000 tirages et on vérifie les bornes et les fréquences. C'est une bonne question d'oral.

---

## ✅ Avant de partir

- [ ] Les tests du jour 1 sont verts dans `test_combattant` et tous ceux de `test_hasard` aussi.
- [ ] Chaque binôme a montré son code à l'autre (explication croisée).
- [ ] Chacun a répondu aux questions ci-dessous dans `reponses/<prénom>.md`.
- [ ] Tout est poussé. Le secrétaire du jour a rempli `JOURNAL.md`.

## ❓ Questions de compréhension du jour 1

À faire **seul**, avec vos mots, sans IA. Tout le monde répond aux trois questions.

1. **(Code du binôme A)** Dans `main.c`, on appelle `initialiserCombattant(&joueur, nom, ...)`. Pourquoi faut-il un `&` devant `joueur`, mais pas devant `nom` ?
2. **(Code du binôme B)** Un camarade propose d'appeler `srand(time(NULL))` au début de `tirerEntre`, « pour avoir plus de hasard ». Que se passerait-il si on appelait `tirerEntre` 10 000 fois dans la même seconde ?
3. **(Code fourni)** Dans `src/saisie.c`, la fonction `lireTexte` utilise la condition `i < taille - 1`. Pourquoi `- 1` ? Que contient le tableau si l'utilisateur tape un nom de 40 lettres et que `taille` vaut 30 ?
