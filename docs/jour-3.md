# 📅 Jour 3 — Le combat

**Objectif :** 🎮 à la fin de la séance, **le mode Combat rapide fonctionne**. Le binôme A écrit le déroulement du combat, le binôme B fabrique les adversaires.

---

## Binôme A — `src/combat.c`

| Fonction | En bref | Tests (`test_combat`) |
|---|---|---|
| `jouerTour` | Réalise l'action choisie (attaque, protection ou potion) et la raconte si `afficher` vaut 1. | `testTourAttaque`, `testTourDefense`, `testTourPotion`, `testTourFinDeDefense` |
| `combattre` | Tire au hasard qui commence, fait jouer chacun son tour jusqu'à la chute de l'un des deux (ou 100 tours), et renvoie le vainqueur. | `testCombatSeTermine`, `testCombatVainqueurVivant`, `testCombatChacunPeutGagner`, `testCombatPremierTireAuHasard`, `testCombatLimiteDeTours` |

**Notions :** `switch`, boucle `while` à plusieurs conditions, **pointeurs de structures que l'on échange**, ternaire.

💡 `combattre` est la fonction la plus longue du projet. Écrivez-la **en français** d'abord, en commentaires, puis traduisez chaque ligne en C.

## Binôme B — `src/recrutement.c`

| Fonction | En bref | Tests (`test_recrutement`, partie « Jour 3 ») |
|---|---|---|
| `genererNom` | Colle 2 ou 3 syllabes au hasard (`"Drathagon"`), avec une majuscule. | `testNomLongueur`, `testNomMajusculePuisMinuscules`, `testNomsVaries` |
| `creerCombattantAleatoire` | Un adversaire au nom inventé, aux caractéristiques tirées au hasard. | `testAleatoireCaracteristiques`, `testAleatoirePleineForme` |

**Notions :** tableau 2D de caractères (un tableau de chaînes), `strcat`, codes ASCII, réutilisation des fonctions du binôme A.

💡 Quand vous avez fini : **jouez** ! C'est le moment de tester `choisirActionJoueur` (jour 2) pour de vrai : que se passe-t-il si vous tapez `9`, `abc`, ou demandez une potion alors que vous n'en avez plus ?

---

## ✅ Avant de partir

- [ ] Tous les tests de `test_combat` et ceux du jour 3 de `test_recrutement` sont verts.
- [ ] Chaque membre a gagné **et** perdu au moins un combat rapide.
- [ ] Explication croisée faite, questions répondues, tout est poussé, `JOURNAL.md` rempli.

## ❓ Questions de compréhension du jour 3

1. **(Code du binôme A)** Dans `combattre`, on échange `pActeur` et `pCible` à chaque tour. Qu'échange-t-on exactement : les deux combattants, ou leurs adresses ? Combien d'octets sont copiés dans chaque cas (aidez-vous de `sizeof`) ?
2. **(Code du binôme B)** Dans `genererNom`, que contient le tableau `nom` si l'on oublie `nom[0] = '\0'` avant le premier `strcat` ? Pourquoi le programme peut-il alors afficher n'importe quoi, ou même planter ?
3. **(Code fourni)** Dans `main.c`, la fonction `lancerCombatRapide` écrit `joueur.estHumain = 1;` **après** l'appel à `initialiserCombattant`. Que se passerait-il si on écrivait cette ligne **avant** ? Et si on l'oubliait ?
