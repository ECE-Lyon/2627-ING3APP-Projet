# 📅 Jour 4 — Le tournoi, et les limites de la mémoire

**Objectif :**
- **tout le monde** découvre, avec trois petits programmes, pourquoi les tableaux automatiques ne suffisent plus et comment `malloc` règle le problème (40 minutes environ) ;
- **B2** écrit le tournoi : 🎮 quand c'est poussé, **le mode Tournoi fonctionne**.

| Rôle | Tâche | Tests | Dépend de |
|---|---|---|---|
| **Tous** | Les 3 expériences ci-dessous | — | — |
| **B2** | `jouerTournoi` dans `src/tournoi.c` | `test_tournoi` (jour 4) | votre `remettreEnForme` ; `combattre` (A2, jour 3) |

**A1, A2 et B1 :** une fois les expériences faites, profitez du temps restant pour relire le code des jours 1 à 3 que vous n'avez pas écrit. À l'oral, on peut vous interroger sur n'importe quelle fonction.

---

## B2 — `jouerTournoi`

Jouer toutes les rencontres préparées par votre `planifierRencontres`, sans affichage, et compter les victoires. *Notions : tableau de structures, adresse d'une case (`&participants[i]`).* Ensuite, lancez le mode 2 du jeu avec 2, 5 puis 8 participants.

Remarquez, dans `lancerTournoi` (`main.c`), que tout est rangé dans des **tableaux automatiques** de taille fixe : `participants[NB_MAX_PARTICIPANTS]` et `rencontres[NB_MAX_RENCONTRES]`, avec 8 participants au plus. Et si l'on en voulait 3000 ?

---

## Tous — Expérience 1 : agrandir le tableau

Ouvrez [`experiences/experience1_pile.c`](../experiences/experience1_pile.c) et lisez-le : c'est le tournoi, avec un maximum porté à 3000 participants.

1. Lancez la configuration **`experience1_pile`** et répondez **4** participants.
2. 💥 Le programme plante, alors qu'on ne demandait que 4 participants !
3. Lisez ce qu'il a affiché avant de planter : combien de kilo-octets occupe le tableau `rencontres` ?
4. Remplacez `3000` par `300` dans le `#define`, relancez : tout fonctionne. **Remettez `3000`** (et ne commitez pas ce fichier).

**Explication.** Les variables locales d'une fonction (dont ses tableaux automatiques) sont rangées dans une zone de mémoire appelée **la pile**. Elle est petite : environ **1 Mo sous Windows et 8 Mo sous macOS**. Un tableau de 52 Mo n'y entre pas, quel que soit le nombre de cases réellement utilisées. Et comme la taille d'un tableau automatique doit être fixée **avant la compilation**, il faut toujours prévoir le pire cas.

> Et `Rencontre rencontres[n];`, avec `n` saisi au clavier ? C'est un « tableau de taille variable » (permis depuis le C99). Il est lui aussi rangé dans la pile : même plantage dès que `n` est grand. Et il a le même défaut que celui de l'expérience 2…

## Tous — Expérience 2 : créer le tableau dans une fonction

Pour ranger le code, on voudrait une fonction qui **crée** un tableau et le **renvoie** à l'appelant. Ouvrez [`experiences/experience2_adresse_locale.c`](../experiences/experience2_adresse_locale.c).

1. Avant de lancer : lisez l'**avertissement** (*warning*) du compilateur dans CLion. Que dit-il ?
2. Lancez la configuration **`experience2_adresse_locale`**. Selon votre compilateur :
   - **Windows (gcc) :** l'adresse reçue dans `main` est `(nil)` ou `0`, et le programme plante ;
   - **macOS (clang) :** il ne plante pas, mais certains scores sont faux.
3. Dans les deux cas, le programme est **faux**.

**Explication.** Un tableau automatique **disparaît à la fin de la fonction** qui l'a déclaré : sa place dans la pile est réutilisée par la fonction suivante (ici, `faireAutreChose`). Renvoyer son adresse, c'est donner l'adresse d'une maison déjà démolie. gcc préfère renvoyer `NULL` pour que l'erreur se voie tout de suite ; clang laisse l'adresse, et on lit ce que `faireAutreChose` a écrit par-dessus.

## Tous — Expérience 3 : la solution, `malloc` et `free`

Ouvrez [`experiences/experience3_malloc.c`](../experiences/experience3_malloc.c), **lisez-le en entier** (il est très commenté), puis lancez **`experience3_malloc`** avec 5 000 000 spectateurs : 39 Mo, aucun problème. C'est **le modèle** dont vous vous servirez demain.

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

---

## ✅ Avant de partir

- [ ] Vous avez fait les trois expériences (et remis `3000` dans l'expérience 1).
- [ ] B2 : vos tests du jour 4 sont verts, le mode Tournoi fonctionne, votre code est poussé.
- [ ] Vous avez répondu aux questions ci-dessous.

## ❓ Questions de compréhension du jour 4

1. **(Expérience 1)** Pourquoi le programme plante-t-il alors qu'on ne demande que 4 participants ? Pourquoi la version avec `malloc` n'aurait-elle pas ce problème ?
2. **(Expérience 2)** Expliquez avec vos mots pourquoi `creerScores` ne peut pas renvoyer son tableau `scores`. Pourquoi `vendreBillets`, dans l'expérience 3, peut-elle renvoyer le sien ?
3. **(Code fourni)** Dans `main.c`, la fonction `lancerTournoi` affiche les rencontres **avant** de trier les participants. Que verrait-on si on triait d'abord ? Pourquoi ?
