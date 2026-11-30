# 📅 Jour 2 — Un tour de jeu

**Objectif :** un combattant sait jouer son tour, l'ordinateur sait choisir quoi faire, et on sait afficher et classer les combattants.

> Commencez par un *pull* : certaines fonctions d'aujourd'hui utilisent celles d'hier.

| Rôle | Fichier | Fonctions | Tests | Dépend de |
|---|---|---|---|---|
| **A1** | `src/combattant.c` | `construireBarrePv` | `test_combattant` (jour 2) | — |
| **A2** | `src/combat.c` | `jouerTour` | `test_combat` (jour 2) | vos fonctions du jour 1 ; `calculerDegats` (B1, jour 1) |
| **B1** | `src/strategie.c` | `choisirActionEnnemi` | `test_strategie` | vos fonctions du jour 1 |
| **B2** | `src/classement.c` | `trierParVictoires` | `test_classement` | — |

## En bref

- **A1** fabrique la barre de vie `"##########----------"` utilisée par `afficherCombattant` (fournie, juste en dessous dans votre fichier). *Notions : chaînes de caractères, division entière, cas particulier.*
- **A2** réalise l'action choisie : attaquer (avec la fonction `attaquer`, fournie dans `actions.c`), se protéger ou boire une potion, et la raconte avec `printf`. *Notions : `switch`, pointeurs vers des structures.*
- **B1** écrit l'« intelligence » de l'ordinateur : achever l'adversaire si possible, sinon boire une potion s'il est bas, sinon se protéger une fois sur cinq, sinon attaquer. *Notions : ordre des conditions, pourcentages sans division.*
- **B2** trie les participants par victoires, puis par ordre alphabétique en cas d'égalité. *Notions : tri par sélection, affectation d'une structure entière, `strcmp`.*

💡 Le piège du jour, pour B1 (et A1) : en C, `30 / 100` vaut `0`. Et même avec des `float`, `36.0 / 120 * 100` ne vaut pas toujours exactement `30`. Comment comparer « 36 sur 120 » à « 30 % » avec **seulement des multiplications** d'entiers ?

## ✅ Avant de partir

- [ ] Vos tests du jour 2 sont verts, votre code est poussé.
- [ ] Vous avez lu le code poussé par votre binôme.
- [ ] Vous avez répondu aux questions ci-dessous.

## ❓ Questions de compréhension du jour 2

1. **(A1 et A2)** `estVivant` reçoit un `Combattant` **par valeur**, alors que `subirDegats` reçoit un `Combattant *` **par adresse**. Pourquoi ce choix ? Que se passerait-il, concrètement, si `subirDegats` recevait le combattant par valeur ?
2. **(B1)** Les règles de l'IA sont testées dans un ordre précis. Décrivez une situation (PV, potions de chacun) où l'IA ferait un **autre choix** si l'on inversait les règles 1 et 2. Lequel des deux choix est le plus malin ?
3. **(B2)** Que compare vraiment l'expression `participants[i].nom < participants[j].nom` ? Pourquoi le compilateur l'accepte-t-il, alors qu'elle ne fait pas du tout ce que l'on veut ?
