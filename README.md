# ⚔️ Arène — Projet C ING3 apprentis 2026-2027

> Un jeu de combat au tour par tour, en mode console.
> Créez votre champion, affrontez des adversaires aux noms improbables, puis organisez des tournois… jusqu'à 3000 combattants.

**Durée :** 5 jours, **2 h par jour**, en autonomie.
**Équipes :** 4 étudiants, organisés en **2 binômes** qui programment à deux.
**Langage :** C (console : `printf` / `scanf`), avec CLion.
**Évaluation :** oral, noté **à 100 % sur votre compréhension** (voir [§ 8](#8-évaluation)).

---

## Sommaire

1. [Le jeu](#1-le-jeu)
2. [Ce que vous allez apprendre](#2-ce-que-vous-allez-apprendre)
3. [Organisation : deux binômes, une équipe](#3-organisation--deux-binômes-une-équipe)
4. [Les règles avec l'IA](#4-les-règles-avec-lia)
5. [Jour 1 : mise en route (30 premières minutes)](#5-jour-1--mise-en-route-30-premières-minutes)
6. [Le programme des 5 jours](#6-le-programme-des-5-jours)
7. [Le code : architecture, tests et conventions](#7-le-code--architecture-tests-et-conventions)
8. [Évaluation](#8-évaluation)
9. [FAQ](#9-faq)

À garder sous la main :
- 📅 les fiches du jour : [jour 1](docs/jour-1.md) · [jour 2](docs/jour-2.md) · [jour 3](docs/jour-3.md) · [jour 4](docs/jour-4.md) · [jour 5](docs/jour-5.md) ;
- 📘 le [guide Git de l'équipe](docs/guide-git.md) ;
- 📚 les [notions de C autorisées](NOTIONS.md).

---

## 1. Le jeu

Au lancement, un menu propose trois modes, qui se débloquent au fil des jours :

| Mode | Description | Disponible après |
|---|---|---|
| ⚔️ **Combat rapide** | Vous donnez un nom à votre champion et affrontez un adversaire tiré au hasard. À chaque tour : **attaquer**, **se protéger** (dégâts reçus divisés par 2) ou **boire une potion**. L'adversaire, lui, est joué par l'ordinateur. | Jour 3 |
| 🏆 **Tournoi** | 2 à 8 combattants tirés au hasard s'affrontent tous entre eux. Le programme affiche les résultats puis le classement. | Jour 4 |
| 🏟️ **Grand tournoi** | Même chose, mais le nombre de participants est choisi **pendant l'exécution** : 5, 500 ou 3000. Il faut alors **l'allocation dynamique**. | Jour 5 |

Exemple de combat :

```
Maximus      [#################---]  85/100 PV  potions : 2
Nidraka      [##############------]  73/103 PV  potions : 2
1. Attaquer
2. Se proteger
3. Boire une potion (reste 2)
Votre choix (1 a 3) : 1
Maximus attaque Nidraka : -15 PV
```

Le menu, les saisies au clavier et l'enchaînement des modes sont **fournis** (`main.c`, `src/saisie.c`). **Toute la logique du jeu, c'est vous qui l'écrivez.**

---

## 2. Ce que vous allez apprendre

| Domaine | Compétences |
|---|---|
| **C : réviser** | Structures, tableaux automatiques, chaînes de caractères, hasard (`rand`), `switch`, ternaire, casts, passage par valeur et **par adresse**, programmation multi-fichiers. |
| **C : découvrir** | L'**allocation dynamique** (`malloc`, `free`, `sizeof`, `NULL`) au jour 5 : pourquoi les tableaux automatiques ne suffisent plus, et comment s'en passer. |
| **Tester** | Lire des tests automatiques, comprendre pourquoi l'un d'eux échoue, tester du hasard. |
| **Travailler en équipe** | Programmer en binôme, partager un dépôt Git à quatre, **expliquer son code** aux autres. |

---

## 3. Organisation : deux binômes, une équipe

### Les binômes

L'équipe de 4 se répartit en **binôme A** et **binôme B**, fixes pendant les 5 jours. Chaque binôme a **ses propres fichiers** : vous ne modifiez jamais les mêmes fichiers en même temps, ce qui évite les conflits Git.

| | Binôme A : « le combat » | Binôme B : « le hasard et la stratégie » |
|---|---|---|
| Fichiers | `combattant.c`, `combat.c`, `tournoi.c` | `hasard.c`, `strategie.c`, `recrutement.c`, `classement.c` |

### Programmer à deux

Dans un binôme, on travaille à deux sur **le même code**, côte à côte ou en partage d'écran :
- le **pilote** tient le clavier, **sur son propre ordinateur**, et écrit le code ;
- le **copilote** lit la fiche du jour, relit chaque ligne, pose des questions (« que vaut `i` au dernier tour ? ») et cherche les erreurs.

**On échange les rôles toutes les 25 minutes, par un relais Git :** le pilote commite et pousse ; le copilote fait un *pull* sur son ordinateur et devient pilote. Ainsi, chacun écrit du code, l'historique Git le montre, et vous pratiquez *pull* et *push* une dizaine de fois par jour (voir le [guide Git, § 5](docs/guide-git.md#5-programmer-à-deux--le-relais-et-le-co-auteur)).

### Une séance de 2 h

| Temps | Qui | Quoi |
|---|---|---|
| 0:00 – 0:10 | Toute l'équipe | *Pull*, lecture de la fiche du jour, on lance les tests du jour (ils sont rouges). |
| 0:10 – 1:35 | Chaque binôme | Code en binôme. Une fonction terminée et testée = un commit. |
| 1:35 – 1:50 | Toute l'équipe | **Explication croisée** : chaque binôme montre son code à l'autre (≈ 7 min chacun). On lance le jeu ensemble. |
| 1:50 – 2:00 | Chacun | Réponses **individuelles** aux 3 questions du jour (dans `reponses/<prénom>.md`), puis *push*. Le secrétaire du jour remplit [`JOURNAL.md`](JOURNAL.md). |

> ⚠️ **L'explication croisée n'est pas facultative.** À l'oral, vous serez interrogé sur **tout** le projet, y compris le code de l'autre binôme.

---

## 4. Les règles avec l'IA

**L'oral est noté à 100 % sur votre compréhension.** On vous demandera d'expliquer votre code ligne par ligne, de prédire ce que fait un extrait et de le modifier en direct, sans IA. Une fonction écrite par une IA, c'est une fonction que vous ne saurez pas défendre.

| ✅ Autorisé | ❌ Interdit |
|---|---|
| Demander à une IA d'**expliquer une notion** de C ou un message d'erreur, **sans lui coller votre TODO**. | Faire écrire le code d'un `TODO(etudiant)` par une IA, quelle qu'elle soit (ChatGPT, Claude, Copilot, Gemini…). |
| S'entraider entre binômes, expliquer, chercher un bug à quatre devant un écran. | Écrire le code de l'autre binôme à sa place. |
| Relire les cours, les exemples fournis (`experiences/`), la documentation. | Modifier les tests pour qu'ils passent, ou modifier `.github/`. |

> 💡 **Désactivez la complétion IA de CLion.** Dans les réglages, cherchez *Inline Completion* ou *Full Line* et désactivez-la. Désactivez aussi le plugin *AI Assistant* ou *Junie* s'il est installé. Sinon, c'est l'IA qui code à votre place sans que vous vous en rendiez compte.

---

## 5. Jour 1 : mise en route (30 premières minutes)

1. **Une seule personne** crée le dépôt de l'équipe : sur la page de ce dépôt modèle, **Use this template → Create a new repository**.
   - Propriétaire : `ECE-Lyon` ;
   - Nom : `2627-ing3app-arene-equipe-XX` (XX = numéro de votre équipe) ;
   - Visibilité : **Private**.
2. Elle ajoute les 3 autres membres et l'enseignant : *Settings → Collaborators and teams*.
3. Elle remplit [`EQUIPE.md`](EQUIPE.md) (qui est dans quel binôme), puis commite et pousse.
4. **Chacun** clone le dépôt dans CLion (*File → New → Project from Version Control*) et vérifie son identité Git (voir le [guide Git, § 2](docs/guide-git.md#2-une-fois-pour-toutes--votre-identité)).
5. **Chacun** lance :
   - la configuration **`Arene`** (en haut à droite de CLion, puis ▶) : le menu s'affiche, mais aucun mode ne fonctionne encore ;
   - la configuration **`test_hasard`** : les tests s'exécutent… et échouent. C'est normal : c'est votre travail de les faire passer au vert.
6. **Chacun** crée son fichier de réponses `reponses/<prénom>.md` (copie de [`reponses/MODELE.md`](reponses/MODELE.md)), le commite et le pousse. Premier commit, premier *push* : vous êtes prêts.
7. Lisez [`main.c`](main.c) ensemble : il montre dans quel ordre vos fonctions seront appelées.

Puis chaque binôme attaque la [fiche du jour 1](docs/jour-1.md).

---

## 6. Le programme des 5 jours

Chaque fiche détaille les fonctions à écrire, les tests à faire passer et les 3 questions de compréhension du jour. **Le détail de chaque fonction (but, paramètres, exemples, pistes) est écrit dans le code**, au-dessus de la fonction, dans un bloc `TODO(etudiant)`.

| Jour | Binôme A | Binôme B | À la fin de la journée |
|---|---|---|---|
| [**1**](docs/jour-1.md) Les combattants | `initialiserCombattant`, `estVivant`, `construireBarrePv`, `afficherCombattant` | `tirerEntre`, `tirerPourcentage`, `calculerDegatsDeBase`, `calculerDegats` | Tests du jour 1 verts dans `test_combattant` et `test_hasard`. |
| [**2**](docs/jour-2.md) Les actions | `subirDegats`, `attaquer`, `boirePotion` | `choisirActionEnnemi` (l'IA), `choisirActionJoueur`, `texteAction` | `test_strategie` vert, jour 2 vert dans `test_combattant`. |
| [**3**](docs/jour-3.md) Le combat | `jouerTour`, `combattre` | `genererNom`, `creerCombattantAleatoire` | 🎮 **Le mode Combat rapide fonctionne.** |
| [**4**](docs/jour-4.md) Le tournoi | `remettreEnForme`, `planifierRencontres`, `jouerTournoi` | `trierParVictoires`, `afficherClassement` | 🎮 **Le mode Tournoi fonctionne.** |
| [**5**](docs/jour-5.md) L'allocation dynamique | `creerRencontres` | `creerParticipants` | 🎮 **Le Grand tournoi fonctionne**, écrit par toute l'équipe (`lancerGrandTournoi`). Tous les tests sont verts. |

> ⏱️ Les tests d'un jour supposent que ceux des jours précédents passent. Si vous prenez du retard, **rattrapez-le d'abord** : l'autre binôme peut vous aider en vous posant des questions (pas en codant à votre place).

---

## 7. Le code : architecture, tests et conventions

```
├── main.c             ← le menu et les modes de jeu (fourni, sauf lancerGrandTournoi au jour 5)
├── src/
│   ├── parametres.h   ← toutes les constantes du jeu (#define)
│   ├── saisie.c/.h    ← lecture au clavier (fourni : à savoir expliquer)
│   ├── combattant.c/.h, combat.c/.h, tournoi.c/.h                  ← binôme A
│   └── hasard.c/.h, strategie.c/.h, recrutement.c/.h, classement.c/.h ← binôme B
├── tests/             ← un programme de tests par fichier de src/ (+ mini_test.h)
├── experiences/       ← 3 petits programmes pour comprendre malloc (jour 5)
├── docs/              ← les fiches du jour et le guide Git
├── reponses/          ← vos réponses individuelles aux questions de compréhension
├── EQUIPE.md, JOURNAL.md
└── .github/           ← tests automatiques sur GitHub (ne pas modifier)
```

### Les tests automatiques

- Dans CLion, chaque fichier `tests/test_xxx.c` est une configuration : choisissez par exemple **`test_combattant`** en haut à droite, puis ▶. Chaque test affiche `-> ok` ou `-> ECHEC`, avec la ligne et les valeurs en cause.
- Les tests sont rangés par jour (`--- Jour 1 ---`, `--- Jour 2 ---`…) : **ne regardez que ceux du jour**.
- À chaque *push*, GitHub relance tous les tests (onglet **Actions**). Une pastille ❌ rouge est normale tant que les 5 jours ne sont pas terminés ; à la fin, tout doit être ✅ vert.
- **Lisez les tests** : ce sont aussi des exemples d'utilisation de vos fonctions. Ne les modifiez jamais pour les faire passer.

### Conventions de code

- Noms en français, dans le style du cours : fonctions et variables en `camelCase` (`calculerDegats`, `nbRencontres`), pointeurs préfixés par `p` (`pCombattant`), types en `PascalCase` (`Combattant`, `Rencontre`).
- Pas de « nombre magique » : utilisez les constantes de [`parametres.h`](src/parametres.h).
- **Pas de variable globale** : tout passe par les paramètres.
- `srand` n'est appelé **qu'une fois**, dans `main.c`. Ailleurs, on n'utilise que `rand()`.
- Pas de `printf` dans une fonction de calcul (sauf celles dont c'est le but : `afficher…`, `jouerTour`…).
- Chaque stub contient une ligne `(void)parametre; /* à supprimer */` : elle évite un avertissement du compilateur tant que le paramètre n'est pas utilisé. **Supprimez-la** quand vous écrivez la fonction.

---

## 8. Évaluation

**100 % de la note porte sur votre compréhension**, évaluée individuellement lors d'un oral d'équipe.

### Déroulement

1. **Démo** du jeu par l'équipe (courte, non notée : elle sert de support).
2. **Questions individuelles** : chacun à son tour, pendant que les autres écoutent **sans intervenir**.

### Ce qu'on peut vous demander

- **Expliquer votre code** ligne par ligne, en priorité celui dont vous êtes l'auteur dans Git.
- **Expliquer le code de l'autre binôme** : vous devez connaître le projet entier.
- **Décoder** un extrait : « que vaut `x` après ces lignes ? », « que se passe-t-il si on enlève ce `break` ? », « pourquoi ce paramètre est-il passé par adresse ? ».
- **Lire le code fourni** : `main.c`, `saisie.c`, les expériences du jour 5, un test.
- **Modifier en direct**, sans IA : « fais en sorte qu'une potion soigne 50 % », « ajoute une 4ᵉ action ».
- **L'allocation dynamique** : pourquoi `malloc` ici ? que se passe-t-il sans `free` ? pourquoi tester `NULL` ?
- **Vos réponses écrites** dans `reponses/` : elles peuvent servir de point de départ à une question.

> 💡 Le meilleur entraînement : l'explication croisée de chaque fin de séance, et les questions du jour.

### Le livrable

C'est l'état de la branche `main` à la fin du jour 5 qui fait foi : le jeu, les tests, `reponses/` et `JOURNAL.md`.

---

## 9. FAQ

**Le test affiche `ECHEC` alors que je pense avoir bon.**
Lisez la ligne au-dessus : elle indique le fichier, la ligne du test et la valeur obtenue. Ouvrez le test à cette ligne : que vérifie-t-il exactement ? Faites le calcul à la main avec les valeurs du test.

**Le programme s'arrête avec un code bizarre (`exit code 136`, `139`, `-1073741819`, `-1073741676`…).**
C'est un plantage, pas un échec de test : en général une **division par zéro** (`% 0` ou `/ 0`) ou un accès en dehors d'un tableau. Lancez le test en mode *Debug* (🐞) : CLion s'arrête sur la ligne fautive.

**Les tests de mon jour échouent à cause d'une fonction de l'autre binôme.**
Les fonctions s'appellent les unes les autres (par exemple, `attaquer` utilise `calculerDegats`). Vérifiez que l'autre binôme a bien poussé son travail, puis faites un *pull*.

**Mon *push* est refusé (« rejected », « fetch first »).**
Quelqu'un a poussé avant vous. Faites un *pull* (`Ctrl+T`), puis poussez à nouveau. Voir le [guide Git](docs/guide-git.md#4-push-refusé--rien-de-grave).

**J'ai ajouté un fichier `.c` et CLion ne le compile pas (« undefined reference »).**
Rechargez CMake : *File → Reload CMake Project*.

**Les accents s'affichent mal dans la console.**
C'est pour cela que les textes affichés par le jeu n'ont pas d'accents. Faites de même dans vos `printf`.

**Un membre de l'équipe ne fait pas sa part.**
Le secrétaire du jour le note dans `JOURNAL.md`. Si ça continue, prévenez votre enseignant **avant** la fin du projet, pas le jour de l'oral.
