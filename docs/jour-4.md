# 📅 Jour 4 — Le tournoi

**Objectif :** 🎮 à la fin de la séance, **le mode Tournoi fonctionne** : 2 à 8 combattants s'affrontent tous entre eux, puis on affiche le classement.

Aujourd'hui, tout est rangé dans des **tableaux automatiques** de taille fixe : `participants[NB_MAX_PARTICIPANTS]` et `rencontres[NB_MAX_RENCONTRES]` (voir `lancerTournoi` dans `main.c`). Retenez bien ce choix : demain, on verra ses limites.

---

## Binôme A — `src/combattant.c` et `src/tournoi.c`

| Fonction | En bref | Tests |
|---|---|---|
| `remettreEnForme` | PV et potions au maximum avant chaque combat, sans toucher aux victoires. | `test_combattant` : `testRemettreEnForme` |
| `planifierRencontres` | Remplit la liste des rencontres 0-1, 0-2, 0-3, 1-2… et renvoie leur nombre. | `test_tournoi` : `testPlanifierQuatre`, `testPlanifierToutesLesPaires`, `testPlanifierUnSeul`, `testPlanifierHuit` |
| `jouerTournoi` | Joue toutes les rencontres sans affichage et compte les victoires. | `test_tournoi` : `testTournoiToutesLesRencontresJouees`, `testTournoiTotalDesVictoires`, `testTournoiVictoiresCoherentes`, `testTournoiRemiseEnForme` |

**Notions :** boucles imbriquées, tableau de structures, adresse d'une case de tableau (`&participants[i]`).

## Binôme B — `src/classement.c`

| Fonction | En bref | Tests (`test_classement`) |
|---|---|---|
| `trierParVictoires` | Tri par victoires décroissantes ; à égalité, par ordre alphabétique. | `testTriVictoiresDecroissantes`, `testTriEgaliteAlphabetique`, `testTriDejaTrie`, `testTriUnSeul`, `testTriDeplaceLesStructuresEntieres` |
| `afficherClassement` | Affiche le classement, avec les ex aequo au même rang. | aucun : vérifiez avec le mode Tournoi |

**Notions :** tri par sélection (ou à bulles), affectation d'une structure entière, `strcmp`, formats de `printf` (`%-15s`, `%4d`).

---

## ✅ Avant de partir

- [ ] Tous les tests de `test_tournoi` (partie « Jour 4 »), `test_classement` et `test_combattant` sont verts.
- [ ] Le mode Tournoi fonctionne avec 2, 5 et 8 participants. Les ex aequo ont le même rang.
- [ ] Explication croisée faite, questions répondues, tout est poussé, `JOURNAL.md` rempli.

## ❓ Questions de compréhension du jour 4

1. **(Code du binôme A)** Combien y a-t-il de rencontres pour 8 participants ? Pour 100 ? Expliquez, à partir de **vos deux boucles**, pourquoi on obtient `n × (n - 1) / 2`.
2. **(Code du binôme B)** Que compare vraiment l'expression `participants[i].nom < participants[j].nom` ? Pourquoi le compilateur l'accepte-t-il, alors qu'elle ne fait pas du tout ce que l'on veut ?
3. **(Code fourni)** Dans `main.c`, la fonction `lancerTournoi` affiche les rencontres **avant** de trier les participants. Que verrait-on si on triait d'abord ? Pourquoi ?
