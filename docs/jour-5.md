# 📅 Jour 5 — L'allocation dynamique

**Objectif :** 🎮 à la fin de la séance, **le Grand tournoi fonctionne** avec autant de participants que le joueur le souhaite (jusqu'à 3000), et **tous les tests sont verts**.

Pour y arriver, il faut une notion nouvelle : l'**allocation dynamique** (`malloc` et `free`). Avant de l'utiliser, vous allez voir **pourquoi** on en a besoin.

| Temps | Qui | Quoi |
|---|---|---|
| 0:00 – 0:25 | Toute l'équipe, sur un seul écran | Partie 1 : deux expériences qui plantent. Partie 2 : la solution. |
| 0:25 – 1:05 | Chaque binôme | Partie 3 : votre fonction avec `malloc`. |
| 1:05 – 1:35 | Toute l'équipe, sur un seul écran | Partie 4 : `lancerGrandTournoi`, écrite ensemble. |
| 1:35 – 2:00 | Chacun | Vérifications finales, questions du jour, préparation de l'oral. |

---

## Partie 1 — Le problème (toute l'équipe, 15 min)

Hier, le tournoi utilisait des tableaux **automatiques** de taille fixe : 8 participants au plus. Le directeur de l'arène en veut maintenant **3000**. Que faire ?

### Expérience 1 : agrandir le tableau

Ouvrez [`experiences/experience1_pile.c`](../experiences/experience1_pile.c) et lisez-le : c'est le tournoi d'hier, avec un maximum porté à 3000 participants.

1. Lancez la configuration **`experience1_pile`** et répondez **4** participants.
2. 💥 Le programme plante, alors qu'on ne demandait que 4 participants !
3. Lisez ce qu'il a affiché avant de planter : combien de kilo-octets occupe le tableau `rencontres` ?
4. Remplacez `3000` par `300` dans le `#define`, relancez : tout fonctionne. Remettez `3000`.

**Explication.** Les variables locales d'une fonction (dont ses tableaux automatiques) sont rangées dans une zone de mémoire appelée **la pile**. Elle est petite : environ **1 Mo sous Windows et 8 Mo sous macOS**. Un tableau de 52 Mo n'y entre pas, quel que soit le nombre de cases réellement utilisées. Et comme la taille d'un tableau automatique doit être prévue **avant la compilation**, il faut toujours prévoir le pire cas.

> Et `Rencontre rencontres[n];`, avec `n` saisi au clavier ? C'est un « tableau de taille variable » (permis depuis le C99). Il est lui aussi rangé dans la pile : même plantage dès que `n` est grand. Et il a le même défaut que celui de l'expérience 2…

### Expérience 2 : créer le tableau dans une fonction

Pour ranger le code, on voudrait une fonction qui **crée** un tableau et le **renvoie** à l'appelant. Ouvrez [`experiences/experience2_adresse_locale.c`](../experiences/experience2_adresse_locale.c).

1. Avant de lancer : lisez l'**avertissement** (*warning*) du compilateur dans CLion. Que dit-il ?
2. Lancez la configuration **`experience2_adresse_locale`**. Selon votre compilateur :
   - **Windows (gcc) :** l'adresse reçue dans `main` est `(nil)` ou `0`, et le programme plante ;
   - **macOS (clang) :** il ne plante pas, mais certains scores sont faux.
3. Dans les deux cas, le programme est **faux**.

**Explication.** Un tableau automatique **disparaît à la fin de la fonction** qui l'a déclaré : sa place dans la pile est réutilisée par la fonction suivante (ici, `faireAutreChose`). Renvoyer son adresse, c'est donner l'adresse d'une maison déjà démolie. gcc préfère renvoyer `NULL` pour que l'erreur se voie tout de suite ; clang laisse l'adresse, et on lit ce que `faireAutreChose` a écrit par-dessus.

### Bilan : deux limites des tableaux automatiques

| Limite | Conséquence |
|---|---|
| Leur **taille** est fixée à la compilation, et la pile est petite. | Impossible d'avoir « exactement ce qu'il faut », et impossible d'avoir beaucoup. |
| Leur **durée de vie** s'arrête à la fin de la fonction. | Une fonction ne peut pas créer un tableau et le renvoyer. |

## Partie 2 — La solution : `malloc` et `free` (toute l'équipe, 10 min)

Ouvrez [`experiences/experience3_malloc.c`](../experiences/experience3_malloc.c), **lisez-le en entier** (il est très commenté), puis lancez **`experience3_malloc`** avec 5 000 000 spectateurs : 39 Mo, aucun problème.

`malloc` (dans `<stdlib.h>`) réserve de la mémoire dans **le tas**, une autre zone, bien plus grande que la pile :

| | Tableau automatique | Tableau alloué avec `malloc` |
|---|---|---|
| Où ? | Dans la pile (petite) | Dans le tas (toute la mémoire libre) |
| Taille décidée… | À la compilation (`#define`) | **À l'exécution** (une variable) |
| Disparaît… | À la fin de la fonction, automatiquement | **Quand on appelle `free`**, et seulement à ce moment |
| Si la mémoire manque | Plantage | `malloc` renvoie `NULL` : on peut le tester |
| S'utilise avec | `tab[i]` | `tab[i]` : **exactement pareil** |

Les quatre règles à retenir :
1. On demande un nombre d'**octets** : nombre de cases × `sizeof` d'une case.
2. On **teste** toujours si le résultat vaut `NULL`.
3. Chaque `malloc` a **son** `free`, quand on n'a plus besoin du tableau. Sinon, la mémoire reste réservée jusqu'à la fin du programme : c'est une **fuite de mémoire**.
4. Après `free`, on ne touche plus au tableau.

## Partie 3 — Votre fonction (chaque binôme, 40 min)

Chaque binôme transforme son propre code du jour 3 ou 4 pour qu'il fonctionne avec une taille choisie à l'exécution.

| Binôme | Fonction | Fichier | Tests |
|---|---|---|---|
| A | `creerRencontres` : crée le tableau des rencontres, de la bonne taille, et le remplit. | `src/tournoi.c` | `test_tournoi`, partie « Jour 5 » |
| B | `creerParticipants` : crée le tableau des participants et le remplit de combattants aléatoires. | `src/recrutement.c` | `test_recrutement`, partie « Jour 5 » |

Le détail est dans le bloc `TODO(etudiant)` de chaque fonction. Remarquez que vous **réutilisez** votre fonction d'hier (`planifierRencontres`) ou du jour 3 (`creerCombattantAleatoire`) sans la modifier : un tableau créé par `malloc` se passe à une fonction exactement comme un tableau automatique.

## Partie 4 — Le grand tournoi (toute l'équipe, 30 min)

Écrivez **ensemble** la fonction `lancerGrandTournoi` de `main.c`, sur un seul ordinateur. Le pilote est le membre de l'équipe qui a **le moins écrit** cette semaine (regardez `git log`). Créditez les trois autres comme co-auteurs dans le message de commit (voir le [guide Git, § 5](guide-git.md#5-programmer-à-deux--le-relais-et-le-co-auteur)).

Les étapes sont détaillées dans le bloc `TODO(etudiant)`. Comparez avec `lancerTournoi`, juste au-dessus : qu'est-ce qui change ?

Testez avec 5, 500, puis 2000 participants. Avec 2000, le programme réserve plus de 20 Mo et joue près de 2 millions de combats : comptez quelques secondes.

---

## ✅ Avant de partir (dernier jour !)

- [ ] **Tous** les tests sont verts, dans CLion et dans l'onglet *Actions* de GitHub.
- [ ] Les trois modes de jeu fonctionnent.
- [ ] Chaque `malloc` a son `free`.
- [ ] Questions du jour répondues, tout est poussé, `JOURNAL.md` complet.

## ❓ Questions de compréhension du jour 5

1. **(Expérience 1)** Pourquoi le programme plante-t-il alors qu'on ne demande que 4 participants ? Pourquoi la version avec `malloc` n'a-t-elle pas ce problème ?
2. **(Votre code)** Dans `creerRencontres`, le nombre de rencontres est « renvoyé » par un paramètre `int *pNbRencontres`, et non par `return`. Pourquoi ? Qu'est-ce que la fonction renvoie déjà ?
3. **(Le grand tournoi)** Un `Combattant` occupe 64 octets et une `Rencontre` 12 octets (vérifiez avec `sizeof`). Combien de mémoire perdrait-on si l'on oubliait les deux `free` de `lancerGrandTournoi` et qu'on lançait 50 grands tournois de 3000 participants ?
