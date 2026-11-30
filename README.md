# ⚔️ Arène — Projet C ING3 apprentis 2026-2027

> Un jeu de combat au tour par tour, en mode console.
> Créez votre champion, affrontez des adversaires aux noms improbables, puis organisez des tournois… jusqu'à 3000 combattants.

**Durée :** 5 jours, en autonomie. Le travail est prévu pour **1 h à 1 h 30 par jour** (vous avez 2 h : le reste sert à lire le code des autres et à préparer l'oral).
**Équipes :** 4 étudiants. **Chacun a ses propres tâches** et avance à son rythme, quand il le veut.
**Langage :** C (console : `printf` / `scanf`), avec CLion.
**Évaluation :** oral, noté **à 100 % sur votre compréhension** (voir [§ 8](#8-évaluation)).

---

## Sommaire

1. [Le jeu](#1-le-jeu)
2. [Ce que vous allez apprendre](#2-ce-que-vous-allez-apprendre)
3. [Organisation : chacun ses tâches](#3-organisation--chacun-ses-tâches)
4. [Les règles avec l'IA](#4-les-règles-avec-lia)
5. [Jour 1 : mise en route](#5-jour-1--mise-en-route)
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
| ⚔️ **Combat rapide** | Vous donnez un nom à votre champion et affrontez un adversaire tiré au hasard. À chaque tour : **attaquer**, **se protéger** (dégâts reçus divisés par 2) ou **boire une potion**. L'adversaire est joué par l'ordinateur. | Jour 3 |
| 🏆 **Tournoi** | 2 à 8 combattants tirés au hasard s'affrontent tous entre eux, puis on affiche le classement. | Jour 4 |
| 🏟️ **Grand tournoi** | Même chose, mais le nombre de participants est choisi **pendant l'exécution** : 5, 500 ou 3000. Les 4 meilleurs disputent ensuite une finale. Il faut pour cela **l'allocation dynamique**. | Jour 5 |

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

Le menu, les saisies au clavier, les affichages et l'enchaînement des modes sont **fournis**. **Les règles du jeu, c'est vous qui les écrivez.**

---

## 2. Ce que vous allez apprendre

| Domaine | Compétences |
|---|---|
| **C : réviser** | Structures, tableaux automatiques, chaînes de caractères, hasard (`rand`), `switch`, ternaire, casts, passage par valeur et **par adresse**, programmation multi-fichiers. |
| **C : découvrir** | L'**allocation dynamique** (`malloc`, `free`, `sizeof`, `NULL`) aux jours 4 et 5 : pourquoi les tableaux automatiques ne suffisent plus, et comment s'en passer. |
| **Tester** | Lire des tests automatiques, comprendre pourquoi l'un d'eux échoue, tester du hasard. |
| **Travailler en équipe** | Partager un dépôt Git à quatre, s'appuyer sur le code des autres, **lire et expliquer** du code que l'on n'a pas écrit. |

---

## 3. Organisation : chacun ses tâches

### Quatre rôles

Chaque membre de l'équipe prend un rôle, noté dans [`EQUIPE.md`](EQUIPE.md). Chaque rôle a **ses propres fichiers** : personne ne modifie les fichiers d'un autre, ce qui évite les conflits Git.

| Rôle | Binôme | Ses fichiers |
|---|---|---|
| **A1 — Les combattants** | A | `combattant.c`, `recrutement.c` |
| **A2 — Le combat** | A | `actions.c`, `combat.c`, `finale.c` |
| **B1 — Le hasard et la stratégie** | B | `hasard.c`, `strategie.c`, `annonce.c` |
| **B2 — Le tournoi** | B | `tournoi.c`, `classement.c` |

**Votre binôme** n'écrit pas votre code, mais c'est votre **relecteur** et votre premier recours : il relit ce que vous poussez, vous pose des questions, et vous l'aidez en retour. Pas besoin d'être connectés en même temps : tout passe par GitHub (voir le [guide Git, § 5](docs/guide-git.md#5-travailler-sans-être-connectés-en-même-temps)).

### Votre journée type (quand vous voulez)

1. ⬇️ **Pull**, puis lisez la fiche du jour.
2. 💻 **Codez votre tâche** jusqu'à ce que vos tests du jour soient verts. Commit, push.
3. 👀 **Lisez le code poussé par les autres**, au moins celui de votre binôme. Une question ? Laissez un commentaire sur son commit, dans GitHub.
4. ✍️ **Répondez aux 3 questions du jour** dans votre fichier `reponses/<prénom>.md`, avec une ligne sur votre avancement. Push.

> 💡 **Point d'équipe conseillé :** 15 minutes en visio à la fin des jours 3 et 5, pour jouer ensemble au jeu et vous montrer votre code. C'est le meilleur entraînement pour l'oral.

### Avancer sans attendre les autres

**Vos tests du jour N ne dépendent que de votre propre code et des fonctions des jours précédents.** Vous n'avez donc jamais besoin d'attendre un coéquipier qui travaille le même jour que vous. Si un test échoue parce qu'un coéquipier n'a pas encore poussé sa fonction **de la veille**, écrivez quand même votre code : vos tests passeront dès qu'il l'aura poussée. Chaque fiche indique de quelles fonctions vous dépendez.

---

## 4. Les règles avec l'IA

**L'oral est noté à 100 % sur votre compréhension.** On vous demandera d'expliquer votre code ligne par ligne, de prédire ce que fait un extrait et de le modifier en direct, sans IA. Une fonction écrite par une IA, c'est une fonction que vous ne saurez pas défendre.

| ✅ Autorisé | ❌ Interdit |
|---|---|
| Demander à une IA d'**expliquer une notion** de C ou un message d'erreur, **sans lui coller votre TODO**. | Faire écrire le code d'un `TODO(etudiant)` par une IA, quelle qu'elle soit (ChatGPT, Claude, Copilot, Gemini…). |
| S'entraider, expliquer, chercher un bug ensemble. | Écrire le code d'un coéquipier à sa place. |
| Relire les cours, les exemples fournis (`experiences/`), la documentation. | Modifier les tests pour qu'ils passent, ou modifier `.github/`. |

> 💡 **Désactivez la complétion IA de CLion.** Dans les réglages, cherchez *Inline Completion* ou *Full Line* et désactivez-la. Désactivez aussi le plugin *AI Assistant* ou *Junie* s'il est installé. Sinon, c'est l'IA qui code à votre place sans que vous vous en rendiez compte.

---

## 5. Jour 1 : mise en route

**Une seule personne, dès que possible :**
1. Sur la page de ce dépôt modèle : **Use this template → Create a new repository**.
   - Propriétaire : `ECE-Lyon` ;
   - Nom : `2627-ing3app-arene-equipe-XX` (XX = numéro de votre équipe) ;
   - Visibilité : **Private**.
2. *Settings → Collaborators and teams* : ajoutez les 3 autres membres et l'enseignant.
3. Après accord de l'équipe, remplissez [`EQUIPE.md`](EQUIPE.md) (qui a quel rôle), puis commit et push.

**Chacun, ensuite (20 minutes) :**
1. Clonez le dépôt dans CLion (*File → New → Project from Version Control*) et vérifiez votre identité Git ([guide Git, § 2](docs/guide-git.md#2-une-fois-pour-toutes--votre-identité)).
2. Lancez la configuration **`Arene`** (en haut à droite de CLion, puis ▶) : le menu s'affiche, mais aucun mode ne fonctionne encore.
3. Lancez la configuration de **vos** tests (par exemple **`test_hasard`** pour B1) : ils échouent. C'est normal : votre travail est de les faire passer au vert.
4. Copiez [`reponses/MODELE.md`](reponses/MODELE.md) en `reponses/<prénom>.md`, commit, push. Premier commit, premier *push* : vous êtes prêt.
5. Lisez [`main.c`](main.c) : il montre dans quel ordre toutes les fonctions sont appelées.

Puis attaquez la [fiche du jour 1](docs/jour-1.md).

---

## 6. Le programme des 5 jours

Chaque fiche du jour donne vos tâches, les tests à faire passer et les 3 questions de compréhension. **Le détail de chaque fonction (but, paramètres, exemples, pistes) est écrit dans le code**, au-dessus de la fonction, dans un bloc `TODO(etudiant)`.

| Jour | A1 | A2 | B1 | B2 | Résultat |
|---|---|---|---|---|---|
| [**1**](docs/jour-1.md) | `initialiserCombattant`, `estVivant` | `subirDegats`, `boirePotion` | `tirerEntre`, `tirerPourcentage`, `calculerDegatsDeBase`, `calculerDegats` | `planifierRencontres` | Les briques de base |
| [**2**](docs/jour-2.md) | `construireBarrePv` | `jouerTour` | `choisirActionEnnemi` (l'IA) | `trierParVictoires` | Un tour de jeu |
| [**3**](docs/jour-3.md) | `genererNom`, `creerCombattantAleatoire` | `combattre` | `choisirActionJoueur` | `remettreEnForme` | 🎮 **Combat rapide** |
| [**4**](docs/jour-4.md) | *Expériences sur la mémoire (tout le monde)* | | | + `jouerTournoi` | 🎮 **Tournoi** |
| [**5**](docs/jour-5.md) | `creerParticipants` | `copierMeilleurs` | `creerAnnonce` | `creerRencontres` | 🎮 **Grand tournoi** (allocation dynamique) |

---

## 7. Le code : architecture, tests et conventions

```
├── main.c             ← le menu et les trois modes de jeu (fourni : à savoir expliquer)
├── src/
│   ├── parametres.h   ← toutes les constantes du jeu (#define)
│   ├── saisie.c/.h    ← lecture au clavier (fourni)
│   ├── combattant.c, recrutement.c        ← A1
│   ├── actions.c, combat.c, finale.c      ← A2
│   ├── hasard.c, strategie.c, annonce.c   ← B1
│   └── tournoi.c, classement.c            ← B2
├── tests/             ← un programme de tests par fichier de src/ (+ mini_test.h)
├── experiences/       ← 3 petits programmes pour comprendre malloc (jour 4)
├── docs/              ← les fiches du jour et le guide Git
├── reponses/          ← vos réponses individuelles aux questions de compréhension
├── EQUIPE.md
└── .github/           ← tests automatiques sur GitHub (ne pas modifier)
```

Certaines fonctions de vos fichiers sont **fournies** (marquées « Fourni : à savoir lire et expliquer ») : elles font partie de votre code, et l'oral peut porter dessus.

### Les tests automatiques

- Dans CLion, chaque fichier `tests/test_xxx.c` est une configuration : choisissez par exemple **`test_actions`** en haut à droite, puis ▶. Chaque test affiche `-> ok` ou `-> ECHEC`, avec la ligne et les valeurs en cause.
- Les tests sont rangés par jour (`--- Jour 1 ---`, `--- Jour 2 ---`…) : **ne regardez que ceux de vos jours terminés**.
- À chaque *push*, GitHub relance tous les tests (onglet **Actions**). Une pastille ❌ rouge est normale tant que le projet n'est pas terminé ; à la fin, tout doit être ✅ vert.
- **Lisez les tests** : ce sont aussi des exemples d'utilisation de vos fonctions. Ne les modifiez jamais pour les faire passer.

### Conventions de code

- Noms en français, dans le style du cours : fonctions et variables en `camelCase` (`calculerDegats`, `nbRencontres`), pointeurs préfixés par `p` (`pCombattant`), types en `PascalCase` (`Combattant`, `Rencontre`).
- Pas de « nombre magique » : utilisez les constantes de [`parametres.h`](src/parametres.h).
- **Pas de variable globale** : tout passe par les paramètres.
- `srand` n'est appelé **qu'une fois**, dans `main.c`. Ailleurs, on n'utilise que `rand()`.
- Chaque fonction à écrire contient une ligne `(void)parametre; /* à supprimer */` : elle évite un avertissement du compilateur tant que le paramètre n'est pas utilisé. **Supprimez-la** quand vous écrivez la fonction.

---

## 8. Évaluation

**100 % de la note porte sur votre compréhension**, évaluée individuellement lors d'un oral d'équipe.

### Déroulement

1. **Démo** du jeu par l'équipe (courte, non notée : elle sert de support).
2. **Questions individuelles** : chacun à son tour, pendant que les autres écoutent **sans intervenir**.

### Ce qu'on peut vous demander

- **Expliquer votre code** ligne par ligne.
- **Expliquer le code d'un coéquipier**, en priorité celui de votre binôme : vous devez connaître le projet entier.
- **Décoder** un extrait : « que vaut `x` après ces lignes ? », « que se passe-t-il si on enlève ce `break` ? », « pourquoi ce paramètre est-il passé par adresse ? ».
- **Lire le code fourni** : `main.c`, `saisie.c`, les fonctions fournies, les expériences du jour 4, un test.
- **Modifier en direct**, sans IA : « fais en sorte qu'une potion soigne 50 % », « ajoute une 4ᵉ action ».
- **L'allocation dynamique** : pourquoi `malloc` ici ? que se passe-t-il sans `free` ? pourquoi tester `NULL` ?
- **Vos réponses écrites** dans `reponses/` : elles peuvent servir de point de départ à une question.

### Le livrable

C'est l'état de la branche `main` à la fin du jour 5 qui fait foi : le jeu, les tests et les fichiers `reponses/`.

---

## 9. FAQ

**Le test affiche `ECHEC` alors que je pense avoir bon.**
Lisez la ligne au-dessus : elle indique le fichier, la ligne du test et la valeur obtenue. Ouvrez le test à cette ligne : que vérifie-t-il exactement ? Faites le calcul à la main avec les valeurs du test.

**Mes tests échouent à cause de la fonction d'un coéquipier.**
Vérifiez dans la fiche du jour de quelles fonctions vous dépendez, faites un *pull*, et regardez si le coéquipier a poussé sa fonction (et si ses tests à lui sont verts). Sinon, laissez-lui un message et continuez : vos tests passeront dès qu'il l'aura poussée.

**Le programme s'arrête avec un code bizarre (`exit code 136`, `139`, `-1073741819`, `-1073741676`…).**
C'est un plantage, pas un échec de test : en général une **division par zéro** (`% 0` ou `/ 0`) ou un accès en dehors d'un tableau. Lancez le test en mode *Debug* (🐞) : CLion s'arrête sur la ligne fautive.

**Mon *push* est refusé (« rejected », « fetch first »).**
Quelqu'un a poussé avant vous. Faites un *pull* (`Ctrl+T`), puis poussez à nouveau. Voir le [guide Git](docs/guide-git.md#4-push-refusé--rien-de-grave).

**J'ai ajouté un fichier `.c` et CLion ne le compile pas (« undefined reference »).**
Rechargez CMake : *File → Reload CMake Project*.

**Les accents s'affichent mal dans la console.**
C'est pour cela que les textes affichés par le jeu n'ont pas d'accents. Faites de même dans vos `printf`.

**Un membre de l'équipe ne fait pas sa part.**
Prévenez votre enseignant **avant** la fin du projet, pas le jour de l'oral.
