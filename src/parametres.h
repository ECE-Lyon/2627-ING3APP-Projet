/*
 * parametres.h — Toutes les constantes du jeu (fichier fourni).
 *
 * Règle du projet : pas de « nombre magique » dans le code. Si vous avez besoin d'une valeur
 * fixe (un pourcentage, une limite...), elle est définie ici, avec un nom qui dit ce qu'elle est.
 * Vous pouvez changer ces valeurs pour équilibrer le jeu... mais relancez les tests ensuite !
 */
#ifndef PARAMETRES_H
#define PARAMETRES_H

/* ---------- Combattants ---------- */
#define TAILLE_NOM          30   /* taille du tableau nom : 29 lettres au plus + le '\0' final */
#define TAILLE_BARRE        20   /* nombre de caractères de la barre de PV (sans le '\0') */
#define NB_POTIONS_DEPART    2   /* potions de soin au début de chaque combat */
#define POURCENTAGE_SOIN    40   /* une potion rend 40 % des PV maximum */

/* ---------- Le joueur humain ---------- */
#define PV_JOUEUR          100
#define ATTAQUE_JOUEUR      20
#define DEFENSE_JOUEUR      10

/* ---------- Combattants tirés au hasard (bornes incluses) ---------- */
#define PV_MIN              80
#define PV_MAX             120
#define ATTAQUE_MIN         15
#define ATTAQUE_MAX         25
#define DEFENSE_MIN          5
#define DEFENSE_MAX         15

/* ---------- Dégâts ---------- */
#define VARIATION_MIN       80   /* les dégâts varient entre 80 % ... */
#define VARIATION_MAX      120   /* ... et 120 % des dégâts de base */
#define POURCENTAGE_CRITIQUE 10  /* 10 % de chances de faire un coup critique (dégâts x 2) */

/* ---------- Les actions possibles pendant un tour ---------- */
#define ACTION_ATTAQUE       1
#define ACTION_DEFENSE       2   /* se protéger : les prochains dégâts reçus sont divisés par 2 */
#define ACTION_POTION        3

/* ---------- Comportement des combattants contrôlés par l'ordinateur ---------- */
#define SEUIL_POTION_IA     30   /* boit une potion quand il lui reste 30 % de ses PV max ou moins */
#define POURCENTAGE_DEFENSE_IA 20 /* sinon, se protège 20 % du temps */

/* ---------- Combat ---------- */
#define NB_MAX_TOURS       100   /* au-delà, le combat s'arrête : on départage aux PV restants */

/* ---------- Tournoi (jour 4 : tableaux de taille fixe) ---------- */
#define NB_MAX_PARTICIPANTS  8
/* Chaque participant rencontre chacun des autres une fois : n x (n - 1) / 2 rencontres. */
#define NB_MAX_RENCONTRES   (NB_MAX_PARTICIPANTS * (NB_MAX_PARTICIPANTS - 1) / 2)

/* ---------- Grand tournoi (jour 5 : allocation dynamique) ---------- */
#define NB_MAX_GRAND_TOURNOI 3000 /* limite de la saisie, pour que le tournoi dure quelques secondes */
#define NB_FINALISTES        4   /* les 4 meilleurs du grand tournoi disputent une finale */

#endif
