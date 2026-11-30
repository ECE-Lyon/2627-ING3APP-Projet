/*
 * combattant.c — Fichier du BINÔME A (jours 1, 2 et 4).
 *
 * Chaque fonction contient un corps minimal qui compile (un « return » neutre) :
 * remplacez-le par votre code. Les tests sont dans tests/test_combattant.c.
 *
 * Rappel : avec un pointeur vers une structure, on écrit pCombattant->pv
 * (c'est exactement la même chose que (*pCombattant).pv).
 */
#include <stdio.h>
#include <string.h>
#include "combattant.h"
#include "hasard.h"

/* ===================== TODO(etudiant) — Jour 1 — Binôme A =====================
 * But       : remplir tous les champs d'un combattant au début du jeu.
 * Reçoit    : pCombattant : adresse du combattant à remplir (MODIFIÉ) ;
 *             nom : le nom à copier (non modifié, d'où le « const ») ;
 *             pvMax, attaque, defense : ses caractéristiques.
 * Effet     : - copie le nom dans pCombattant->nom. Si le nom est trop long, on n'en garde que
 *               les TAILLE_NOM - 1 premiers caractères (il faut de la place pour le '\0') ;
 *             - pv et pvMax valent pvMax (le combattant commence en pleine forme) ;
 *             - potions vaut NB_POTIONS_DEPART ;
 *             - enDefense, estHumain et victoires valent 0.
 * Exemples  : initialiserCombattant(&c, "Brutus", 100, 20, 10) -> c.nom = "Brutus", c.pv = 100,
 *             c.potions = 2, c.victoires = 0...
 *             Avec un nom de 40 lettres -> c.nom contient les 29 premières, puis '\0'.
 * Pistes    : Que se passe-t-il si on copie 40 caractères dans un tableau de 30 ?
 *             Quelle condition doit arrêter la boucle de copie ? (il y en a deux)
 * Tests     : testInitialiserChamps, testInitialiserNomCourt, testInitialiserNomTropLong
 * ============================================================================== */
void initialiserCombattant(Combattant *pCombattant, const char nom[], int pvMax, int attaque, int defense) {
    (void)pCombattant; (void)nom; (void)pvMax; (void)attaque; (void)defense; /* à supprimer */
}

/* ===================== TODO(etudiant) — Jour 1 — Binôme A =====================
 * But       : savoir si un combattant peut encore se battre.
 * Reçoit    : combattant (passé par VALEUR : c'est une copie, on ne le modifie pas).
 * Renvoie   : 1 s'il lui reste des points de vie, 0 sinon.
 * Exemples  : pv = 12 -> 1 ; pv = 0 -> 0.
 * Pistes    : Une seule ligne suffit. Que vaut l'expression (3 > 0) en C ?
 * Tests     : testEstVivant
 * ============================================================================== */
int estVivant(Combattant combattant) {
    (void)combattant; /* à supprimer */
    return 0;
}

/* ===================== TODO(etudiant) — Jour 1 — Binôme A =====================
 * But       : construire la barre de vie à afficher, par exemple "##########----------".
 * Reçoit    : pv, pvMax : les points de vie actuels et maximum (pvMax > 0) ;
 *             barre : tableau d'au moins TAILLE_BARRE + 1 caractères (MODIFIÉ).
 * Effet     : barre contient TAILLE_BARRE caractères : d'abord des '#' (partie pleine),
 *             puis des '-' (partie vide), et enfin le '\0'.
 *             Nombre de '#' = pv x TAILLE_BARRE / pvMax, arrondi à l'inférieur.
 *             EXCEPTION : s'il reste au moins 1 PV, la barre contient au moins un '#'
 *             (sinon le joueur croirait son combattant mort).
 * Exemples  : (50, 100) -> "##########----------"   (10 '#')
 *             (0, 100)  -> "--------------------"
 *             (1, 100)  -> "#-------------------"   (l'exception)
 *             (99, 100) -> 19 '#' puis 1 '-'
 * Pistes    : Pourquoi (pv / pvMax) * TAILLE_BARRE donne-t-il presque toujours 0 ?
 *             Où faut-il écrire le '\0' ?
 * Tests     : testBarreMoitie, testBarrePleineEtVide, testBarreUnPv, testBarreArrondi
 * ============================================================================== */
void construireBarrePv(int pv, int pvMax, char barre[]) {
    (void)pv; (void)pvMax; /* à supprimer */
    barre[0] = '\0';
}

/* ===================== TODO(etudiant) — Jour 1 — Binôme A =====================
 * But       : afficher un combattant sur une ligne, par exemple :
 *                 Brutus       [##########----------]  50/100 PV  potions : 2
 *             et ajouter " (protege)" à la fin si enDefense vaut 1.
 * Reçoit    : combattant (par valeur).
 * Pistes    : Utilisez construireBarrePv. Le format "%-12s" de printf aligne un texte
 *             sur 12 caractères et "%3d" un entier sur 3 : à essayer !
 *             Le " (protege)" tient en une ligne avec l'opérateur ternaire.
 * Tests     : aucun (affichage) : lancez le jeu pour vérifier.
 * ============================================================================== */
void afficherCombattant(Combattant combattant) {
    (void)combattant; /* à supprimer */
}

/* ===================== TODO(etudiant) — Jour 2 — Binôme A =====================
 * But       : un combattant reçoit des dégâts.
 * Reçoit    : pCombattant : celui qui est touché (MODIFIÉ) ; degats : dégâts reçus (> 0).
 * Effet     : - si le combattant est en défense, les dégâts sont divisés par 2
 *               (division entière), mais valent toujours au moins 1 ;
 *             - ses PV diminuent d'autant, sans jamais descendre sous 0.
 * Renvoie   : le nombre de PV réellement perdus.
 * Exemples  : pv = 50, degats = 12, pas en défense -> pv = 38, renvoie 12
 *             pv = 50, degats = 12, en défense     -> pv = 44, renvoie 6
 *             pv = 5,  degats = 12, pas en défense -> pv = 0,  renvoie 5 (et pas 12 !)
 * Pistes    : Dans quel ordre faire les étapes ? Que doit-on renvoyer quand pv atteint 0 ?
 * Tests     : testSubirDegatsNormal, testSubirDegatsEnDefense, testSubirDegatsPlusQueLesPv,
 *             testSubirUnDegatEnDefense
 * ============================================================================== */
int subirDegats(Combattant *pCombattant, int degats) {
    (void)pCombattant; (void)degats; /* à supprimer */
    return 0;
}

/* ===================== TODO(etudiant) — Jour 2 — Binôme A =====================
 * But       : l'attaquant frappe le défenseur.
 * Reçoit    : pAttaquant (non modifié ici) ; pDefenseur (MODIFIÉ : il perd des PV).
 * Renvoie   : les PV réellement perdus par le défenseur.
 * Pistes    : Deux fonctions existent déjà pour faire tout le travail : calculerDegats
 *             (hasard.h, écrite par le binôme B) et subirDegats (juste au-dessus).
 *             Faut-il écrire &pDefenseur ou pDefenseur pour appeler subirDegats ? Pourquoi ?
 * Tests     : testAttaquerFaitPerdreDesPv, testAttaquerUnDefenseurEnDefense
 * ============================================================================== */
int attaquer(Combattant *pAttaquant, Combattant *pDefenseur) {
    (void)pAttaquant; (void)pDefenseur; /* à supprimer */
    return 0;
}

/* ===================== TODO(etudiant) — Jour 2 — Binôme A =====================
 * But       : le combattant boit une potion de soin.
 * Reçoit    : pCombattant (MODIFIÉ).
 * Effet     : s'il n'a plus de potion, rien ne change.
 *             Sinon, il perd une potion et regagne POURCENTAGE_SOIN % de ses PV maximum,
 *             sans dépasser pvMax.
 * Renvoie   : le nombre de PV réellement regagnés (0 s'il n'avait pas de potion).
 * Exemples  : pv = 20/100, 2 potions -> pv = 60, 1 potion, renvoie 40
 *             pv = 90/100, 1 potion  -> pv = 100, 0 potion, renvoie 10
 *             pv = 20/100, 0 potion  -> rien ne change, renvoie 0
 *             pv = 10/120, 1 potion  -> pv = 58 (40 % de 120 = 48), renvoie 48
 * Pistes    : Calculez d'abord le soin, puis réduisez-le s'il fait dépasser pvMax.
 * Tests     : testPotionNormale, testPotionPlafonnee, testPotionSansPotion, testPotionPvMax120
 * ============================================================================== */
int boirePotion(Combattant *pCombattant) {
    (void)pCombattant; /* à supprimer */
    return 0;
}

/* ===================== TODO(etudiant) — Jour 4 — Binôme A =====================
 * But       : remettre un combattant en pleine forme avant un nouveau combat du tournoi.
 * Reçoit    : pCombattant (MODIFIÉ).
 * Effet     : PV au maximum, NB_POTIONS_DEPART potions, plus en défense.
 *             ATTENTION : son nombre de victoires ne change pas.
 * Tests     : testRemettreEnForme
 * ============================================================================== */
void remettreEnForme(Combattant *pCombattant) {
    (void)pCombattant; /* à supprimer */
}
