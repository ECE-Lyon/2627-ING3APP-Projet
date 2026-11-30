# 📘 Guide Git de l'équipe

> Vous savez déjà cloner, commiter et pousser. Ce guide explique comment le faire **à quatre sur le même dépôt** sans vous gêner.
> Raccourcis CLion indiqués pour Windows/Linux. Sur macOS, remplacez `Ctrl` par `⌘`.

## Sommaire

1. [Ce que vous savez déjà](#1-ce-que-vous-savez-déjà)
2. [Une fois pour toutes : votre identité](#2-une-fois-pour-toutes--votre-identité)
3. [Le cycle d'une séance](#3-le-cycle-dune-séance)
4. [Push refusé : rien de grave](#4-push-refusé--rien-de-grave)
5. [Travailler sans être connectés en même temps](#5-travailler-sans-être-connectés-en-même-temps)
6. [Résoudre un conflit](#6-résoudre-un-conflit)
7. [Lire les résultats des tests sur GitHub](#7-lire-les-résultats-des-tests-sur-github)
8. [Antisèche en ligne de commande](#8-antisèche-en-ligne-de-commande)

---

## 1. Ce que vous savez déjà

| Action | CLion | Ce que ça fait |
|---|---|---|
| **Pull** | `Ctrl+T` | Récupère les commits des autres depuis GitHub. |
| **Commit** | `Ctrl+K` | Enregistre une « photo » de vos modifications, avec un message et **votre nom comme auteur**. |
| **Push** | `Ctrl+Shift+K` | Envoie vos commits sur GitHub. |

Dans ce projet, **tout le monde travaille sur la branche `main`**. C'est possible parce que chacun a ses propres fichiers : deux personnes ne modifient jamais les mêmes lignes.

## 2. Une fois pour toutes : votre identité

Git signe chaque commit avec un nom et un e-mail. À l'oral, on regarde **qui a écrit quoi** : vérifiez donc que vos commits portent bien **votre** nom, et que GitHub les relie à **votre** compte.

Dans le terminal de CLion (onglet *Terminal*, en bas) :

```bash
git config --global user.name    # affiche votre nom
git config --global user.email   # affiche votre e-mail
```

Si c'est vide ou faux :

```bash
git config --global user.name "Prénom Nom"
git config --global user.email "adresse@utilisee-sur-github.com"
```

> Sur un ordinateur partagé, n'utilisez pas `--global` : la configuration ne vaudra alors que pour ce dépôt.

## 3. Le cycle d'une séance

1. **En arrivant : *pull*** (`Ctrl+T`). Toujours, avant d'écrire la moindre ligne : vous récupérez les fonctions poussées par les autres depuis votre dernière séance.
2. **Une fonction terminée et ses tests verts : *commit*** (`Ctrl+K`), avec un message clair :
   - ✅ `Ajouter tirerEntre et tirerPourcentage (tests du jour 1 verts)`
   - ❌ `modif`, `ça marche`, `aaaa`
3. **En fin de séance : *push*** (`Ctrl+Shift+K`), même si ce n'est pas fini (le code doit au moins compiler). Votre travail est alors sauvegardé et les autres peuvent s'en servir.
4. Ne commitez **que vos fichiers** : si vous avez modifié par erreur le fichier d'un autre (ou `main.c` pour un essai), décochez-le.

## 4. Push refusé : rien de grave

Si CLion affiche *Push rejected* ou *fetch first*, c'est que quelqu'un a poussé avant vous. GitHub refuse votre *push* pour ne pas écraser son travail.

1. Faites un *pull* (`Ctrl+T`). Si CLion vous demande **Merge** ou **Rebase**, choisissez **Merge**.
2. Git fusionne ses commits et les vôtres. Comme vous n'avez pas modifié les mêmes fichiers, cela se fait tout seul.
3. Poussez à nouveau.

## 5. Travailler sans être connectés en même temps

### Voir ce que les autres ont fait

- Dans CLion : onglet **Git** (`Alt+9`), puis **Log** : la liste des commits, avec leur auteur. Cliquez sur un commit pour voir les lignes ajoutées.
- Sur GitHub : **Commits** (au-dessus de la liste des fichiers).

### Poser une question sur le code d'un coéquipier

Sur GitHub, ouvrez le commit concerné, survolez une ligne et cliquez sur le **+** bleu qui apparaît : vous laissez un commentaire **sur cette ligne précise**. Commencez par `@login` (son login GitHub) pour qu'il reçoive une notification. Par exemple :

> @kazor-dev Ligne 42 : si `pv` vaut 1, est-ce que la barre affiche bien un `#` ?

C'est exactement ce que fait un relecteur en entreprise. Répondez aux questions que l'on vous pose de la même façon.

## 6. Résoudre un conflit

Un conflit arrive si deux personnes ont modifié **les mêmes lignes** d'un même fichier. Comme chacun a ses fichiers, cela ne devrait pas arriver… sauf si quelqu'un a commité par erreur un essai dans `main.c` ou dans le fichier d'un autre. Git ne sait pas qui a raison : c'est à vous de choisir.

1. Au *pull*, CLion affiche la liste des fichiers en conflit. Cliquez sur **Merge…**
2. Trois colonnes s'affichent : **vos** modifications à gauche, le **résultat** au milieu, **les leurs** à droite.
3. Pour chaque bloc, cliquez sur `>>` ou `<<` pour garder une version, ou les deux, puis corrigez le résultat à la main si besoin.
4. **Apply**, vérifiez que le programme compile, puis commit et *push*.

> Lisez avant de cliquer : un conflit n'est pas une erreur, c'est une discussion entre deux versions.

## 7. Lire les résultats des tests sur GitHub

À chaque *push*, GitHub compile le projet et lance **tous** les tests (onglet **Actions** du dépôt).

- Cliquez sur la dernière exécution, puis sur **tests**, puis sur l'étape **Compiler et lancer les tests**.
- Tout en bas, le **BILAN** liste les fichiers de tests : ✅ ou ❌.
- Remontez pour lire le détail d'un ❌ : le nom du test et la ligne en cause.

Une pastille rouge est normale pendant le projet : seuls les tests des jours terminés doivent passer. **À la fin du jour 5, tout doit être vert.** Les tests sont rangés par jour : vous pouvez vérifier sur GitHub que les fonctions dont vous dépendez sont terminées.

## 8. Antisèche en ligne de commande

Dans le terminal de CLion :

```bash
git status                  # où en suis-je ? quels fichiers ai-je modifiés ?
git pull                    # récupérer le travail des autres
git add src/hasard.c        # préparer un fichier pour le commit
git commit -m "Message"     # commiter
git push                    # envoyer
git log --oneline -10       # les 10 derniers commits
git blame src/hasard.c      # qui a écrit chaque ligne de ce fichier ?
```
