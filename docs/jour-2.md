# 📅 Jour 2 — Les actions

**Objectif :** qu'un combattant puisse attaquer, encaisser, se protéger et se soigner, et que l'ordinateur sache choisir quoi faire.

> Les fonctions d'aujourd'hui utilisent celles d'hier : `attaquer` a besoin de `calculerDegats` (binôme B), l'IA a besoin de `calculerDegatsDeBase` et de `tirerPourcentage`. Commencez par un *pull*.

---

## Binôme A — `src/combattant.c`

| Fonction | En bref | Tests (`test_combattant`, partie « Jour 2 ») |
|---|---|---|
| `subirDegats` | Enlève des PV (divisés par 2 si le combattant se protège), sans descendre sous 0. Renvoie les PV **réellement** perdus. | `testSubirDegatsNormal`, `testSubirDegatsEnDefense`, `testSubirDegatsPlusQueLesPv`, `testSubirUnDegatEnDefense` |
| `attaquer` | L'attaquant frappe le défenseur. Deux lignes suffisent ! | `testAttaquerFaitPerdreDesPv`, `testAttaquerUnDefenseurEnDefense` |
| `boirePotion` | Soigne de 40 % des PV max, sans dépasser le maximum, s'il reste une potion. | `testPotionNormale`, `testPotionPlafonnee`, `testPotionSansPotion`, `testPotionPvMax120` |

**Notions :** passage par adresse, `->`, bornage d'une valeur, réutilisation de fonctions.

## Binôme B — `src/strategie.c`

| Fonction | En bref | Tests (`test_strategie`) |
|---|---|---|
| `choisirActionEnnemi` | L'IA : achever l'adversaire si possible, sinon boire une potion si on est bas, sinon se protéger 1 fois sur 5, sinon attaquer. | `testIaAcheveAdversaire`, `testIaBoitSousLeSeuil`, `testIaNeBoitPasAuDessus`, `testIaSeuilAvecPvMax120`, `testIaSansPotion`, `testIaSeProtegeParfois` |
| `choisirActionJoueur` | Affiche le menu des actions et lit le choix du joueur (avec `lireEntier`). Refuse la potion s'il n'en a plus. | aucun : testé au jour 3, en jouant |
| `texteAction` | Écrit `"attaque"`, `"se protege"`… dans une chaîne. | `testTexteActions`, `testTexteActionInconnue` |

**Notions :** conditions et ordre des règles, comparaison de pourcentages **sans division**, `switch`, `strcpy`, boucle `do … while`.

💡 Le piège du jour : en C, `30 / 100` vaut `0`. Et même avec des `float`, `36.0 / 120 * 100` ne vaut pas toujours exactement `30`. Comment comparer « 36 sur 120 » à « 30 % » en ne faisant **que des multiplications** d'entiers ?

---

## ✅ Avant de partir

- [ ] Tous les tests de `test_strategie` et ceux du jour 2 de `test_combattant` sont verts.
- [ ] Explication croisée faite.
- [ ] Questions du jour répondues, tout est poussé, `JOURNAL.md` rempli.

## ❓ Questions de compréhension du jour 2

1. **(Code du binôme A)** `estVivant` reçoit un `Combattant` **par valeur**, alors que `subirDegats` reçoit un `Combattant *` **par adresse**. Pourquoi ce choix ? Que se passerait-il, concrètement, si `subirDegats` recevait le combattant par valeur ?
2. **(Code du binôme B)** Les règles de l'IA sont testées dans un ordre précis. Décrivez une situation (PV, potions de chacun) où l'IA ferait un **autre choix** si l'on inversait les règles 1 et 2. Lequel des deux choix est le plus malin ?
3. **(Code fourni)** Dans `src/saisie.c`, que renvoie `scanf("%d", &valeur)` si l'utilisateur tape `abc` ? Que se passerait-il dans `lireEntier` si l'on supprimait l'appel à `viderLigne()` ?
