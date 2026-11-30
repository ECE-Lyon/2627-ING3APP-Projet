# 📅 Jour 1 — Les briques de base

> Commencez par la [mise en route du README (§ 5)](../README.md#5-jour-1--mise-en-route) (20 minutes).

**Objectif :** chacun écrit les premières fonctions de son domaine. **Aujourd'hui, personne ne dépend de personne.**

| Rôle | Fichier | Fonctions | Tests | Dépend de |
|---|---|---|---|---|
| **A1** | `src/combattant.c` | `initialiserCombattant`, `estVivant` | `test_combattant` (jour 1) | — |
| **A2** | `src/actions.c` | `subirDegats`, `boirePotion` | `test_actions` | — |
| **B1** | `src/hasard.c` | `tirerEntre`, `tirerPourcentage`, `calculerDegatsDeBase`, `calculerDegats` | `test_hasard` | — |
| **B2** | `src/tournoi.c` | `planifierRencontres` | `test_tournoi` (jour 1) | — |

## En bref

- **A1** remplit un combattant (attention à la copie du nom : il ne doit jamais déborder du tableau) et sait dire s'il est encore vivant. *Notions : structures, `->`, chaînes et `'\0'`.*
- **A2** fait encaisser des dégâts (divisés par 2 si le combattant se protège, jamais sous 0 PV) et boire une potion (sans dépasser les PV max). *Notions : passage par adresse, bornage d'une valeur.*
- **B1** tire des nombres au hasard, puis calcule les dégâts d'un coup (base, variation de 80 à 120 %, coups critiques). Quatre fonctions, mais toutes courtes : chacune réutilise les précédentes. *Notions : `rand()`, modulo, division entière.*
- **B2** prépare la liste de toutes les rencontres d'un tournoi : 0-1, 0-2, 0-3, 1-2… *Notions : boucles imbriquées, tableau de structures.*

💡 Comment teste-t-on du hasard ? Ouvrez `tests/test_hasard.c` : on fait 10 000 tirages et on vérifie les bornes et les fréquences. Tout le monde peut avoir cette question à l'oral.

## ✅ Avant de partir

- [ ] Vos tests du jour 1 sont verts, votre code est poussé.
- [ ] Vous avez lu le code poussé par votre binôme.
- [ ] Vous avez répondu aux questions ci-dessous dans `reponses/<prénom>.md`.

## ❓ Questions de compréhension du jour 1

À faire **seul**, avec vos mots, sans IA. **Tout le monde répond aux trois questions**, y compris sur le code des autres (attendez qu'ils l'aient poussé si besoin).

1. **(A1)** Dans `main.c`, on appelle `initialiserCombattant(&joueur, nom, ...)`. Pourquoi faut-il un `&` devant `joueur`, mais pas devant `nom` ?
2. **(B1)** Un camarade propose d'appeler `srand(time(NULL))` au début de `tirerEntre`, « pour avoir plus de hasard ». Que se passerait-il si on appelait `tirerEntre` 10 000 fois dans la même seconde ?
3. **(B2)** Combien `planifierRencontres` crée-t-elle de rencontres pour 8 participants ? Pour 100 ? Expliquez, à partir des deux boucles, pourquoi on obtient `n × (n - 1) / 2`.
