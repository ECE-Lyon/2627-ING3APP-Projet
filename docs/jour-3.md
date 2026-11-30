# 📅 Jour 3 — Le combat

**Objectif :** 🎮 quand les quatre ont poussé leur travail, **le mode Combat rapide fonctionne**.

| Rôle | Fichier | Fonctions | Tests | Dépend de |
|---|---|---|---|---|
| **A1** | `src/recrutement.c` | `genererNom`, `creerCombattantAleatoire` | `test_recrutement` (jour 3) | votre `initialiserCombattant` ; `tirerEntre` (B1, jour 1) |
| **A2** | `src/combat.c` | `combattre` | `test_combat` (jour 3) | votre `jouerTour` ; `estVivant` (A1, jour 1) ; `choisirActionEnnemi` (B1, jour 2) |
| **B1** | `src/strategie.c` | `choisirActionJoueur` | aucun : à tester en jouant | — |
| **B2** | `src/tournoi.c` | `remettreEnForme` | `test_tournoi` (jour 3) | — |

## En bref

- **A1** invente des noms en collant 2 ou 3 syllabes au hasard (`"Drathagon"`), puis crée un adversaire aux caractéristiques tirées au hasard. *Notions : tableau de chaînes, `strcat`, codes ASCII.*
- **A2** écrit le cœur du jeu : qui commence, chacun son tour, jusqu'à la chute de l'un des deux. C'est la fonction la plus longue du projet : écrivez-la **en français** d'abord, en commentaires, puis traduisez ligne par ligne. *Notions : boucle à plusieurs conditions, échange de deux pointeurs.*
- **B1** affiche le menu des actions et lit le choix du joueur, en refusant la potion s'il n'en a plus. *Notions : `do … while`, `switch`.* Fonction courte : profitez du temps restant pour bien comprendre `combattre` (A2), c'est elle qui appelle votre IA et votre menu.
- **B2** remet un combattant en pleine forme avant chaque combat de tournoi. Fonction très courte : profitez du temps restant pour lire `combattre` (A2), dont vous aurez besoin demain.

## 🎮 Jouer

Quand tout le monde a poussé : *pull*, lancez **`Arene`**, mode 1. Gagnez **et** perdez au moins un combat. Testez aussi les saisies de B1 : que se passe-t-il si vous tapez `9`, `abc`, ou demandez une potion alors que vous n'en avez plus ?

> 💡 C'est le bon moment pour le point d'équipe de 15 minutes conseillé dans le README.

## ✅ Avant de partir

- [ ] Vos tests du jour 3 sont verts (B1 : votre menu fonctionne en jouant), votre code est poussé.
- [ ] Vous avez lu le code poussé par votre binôme, et `combattre`.
- [ ] Vous avez répondu aux questions ci-dessous.

## ❓ Questions de compréhension du jour 3

1. **(A2)** Dans `combattre`, on échange `pActeur` et `pCible` à chaque tour. Qu'échange-t-on exactement : les deux combattants, ou leurs adresses ? Combien d'octets sont copiés dans chaque cas (aidez-vous de `sizeof`) ?
2. **(A1)** Dans `genererNom`, que contient le tableau `nom` si l'on oublie `nom[0] = '\0'` avant le premier `strcat` ? Pourquoi le programme peut-il alors afficher n'importe quoi, ou même planter ?
3. **(Code fourni)** Dans `src/saisie.c`, que renvoie `scanf("%d", &valeur)` si l'utilisateur tape `abc` ? Que se passerait-il dans `lireEntier` si l'on supprimait l'appel à `viderLigne()` ?
