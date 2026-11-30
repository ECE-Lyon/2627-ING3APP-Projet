# 📅 Jour 5 — L'allocation dynamique

**Objectif :** chacun écrit **une** fonction avec `malloc`. 🎮 Quand les quatre sont poussées, **le Grand tournoi fonctionne** : autant de participants que le joueur le souhaite (jusqu'à 3000), une finale entre les 4 meilleurs, et l'annonce du champion. **Tous les tests sont verts.**

Gardez sous les yeux [`experiences/experience3_malloc.c`](../experiences/experience3_malloc.c) et le tableau récapitulatif du [jour 4](jour-4.md#tous--expérience-3--la-solution-malloc-et-free).

| Rôle | Fichier | Fonction | Ce qu'elle crée | Tests | Dépend de |
|---|---|---|---|---|---|
| **A1** | `src/recrutement.c` | `creerParticipants` | le tableau des participants, rempli de combattants aléatoires | `test_recrutement` (jour 5) | votre `creerCombattantAleatoire` |
| **A2** | `src/finale.c` | `copierMeilleurs` | une **copie** des meilleurs participants, pour la finale | `test_finale` | — |
| **B1** | `src/annonce.c` | `creerAnnonce` | la chaîne `"*** Kazor, champion de l'arene ! ***"`, à la taille exacte | `test_annonce` | — |
| **B2** | `src/tournoi.c` | `creerRencontres` | le tableau des rencontres, de la bonne taille | `test_tournoi` (jour 5) | votre `planifierRencontres` |

Le détail est dans le bloc `TODO(etudiant)` de chaque fonction. Remarquez qu'A1 et B2 **réutilisent** leur fonction des jours précédents sans la modifier : un tableau créé par `malloc` se passe à une fonction exactement comme un tableau automatique.

## Le grand tournoi

La fonction `lancerGrandTournoi` de `main.c` est **fournie** : elle appelle vos quatre fonctions et libère chaque tableau avec `free`. **Lisez-la attentivement, ligne par ligne** : elle est au programme de l'oral pour tout le monde. Comparez-la avec `lancerTournoi`, juste au-dessus : qu'est-ce qui change, et pourquoi ?

Quand tout le monde a poussé : *pull*, lancez **`Arene`**, mode 3, avec 5, 500 puis 2000 participants. Avec 2000, le programme réserve plus de 20 Mo et joue près de 2 millions de combats : comptez quelques secondes.

> 💡 C'est le bon moment pour le dernier point d'équipe de 15 minutes : lancez le grand tournoi ensemble et faites-vous expliquer mutuellement vos fonctions de la semaine.

## ✅ Avant de partir (dernier jour !)

- [ ] **Tous** les tests sont verts, dans CLion et dans l'onglet *Actions* de GitHub.
- [ ] Les trois modes de jeu fonctionnent.
- [ ] Vous avez lu `lancerGrandTournoi` et les fonctions des trois autres.
- [ ] Vos réponses aux questions de la semaine sont poussées.

## ❓ Questions de compréhension du jour 5

1. **(B2)** Dans `creerRencontres`, le nombre de rencontres est « renvoyé » par un paramètre `int *pNbRencontres`, et non par `return`. Pourquoi ? Qu'est-ce que la fonction renvoie déjà ?
2. **(A2 et code fourni)** Dans `lancerGrandTournoi`, on appelle `free(participants)` juste après `copierMeilleurs`, puis on continue à utiliser `finalistes`. Pourquoi est-ce correct ? Que se passerait-il si `copierMeilleurs` renvoyait simplement l'adresse `participants`, sans faire de copie ?
3. **(Tous)** Un `Combattant` occupe 64 octets et une `Rencontre` 12 octets (vérifiez avec `sizeof`). Combien de mémoire perdrait-on si l'on oubliait les `free` des deux grands tableaux et qu'on lançait 50 grands tournois de 3000 participants ?
