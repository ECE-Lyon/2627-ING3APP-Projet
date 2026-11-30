/*
 * combat.c — Fichier du BINÔME A (jour 3).
 * Les tests sont dans tests/test_combat.c.
 */
#include <stdio.h>
#include "combat.h"
#include "strategie.h"
#include "hasard.h"

/* ===================== TODO(etudiant) — Jour 3 — Binôme A =====================
 * But       : réaliser l'action choisie par un combattant pendant son tour.
 * Reçoit    : pActeur : celui dont c'est le tour (MODIFIÉ) ;
 *             pCible : son adversaire (MODIFIÉ s'il est attaqué) ;
 *             action : ACTION_ATTAQUE, ACTION_DEFENSE ou ACTION_POTION ;
 *             afficher : 1 pour raconter le tour avec printf, 0 pour ne rien afficher
 *             (le tournoi enchaîne des milliers de combats sans rien afficher).
 * Effet     : 1. au début de son tour, l'acteur n'est plus en défense (sa protection
 *                ne dure qu'un tour) ;
 *             2. puis : ACTION_ATTAQUE -> il attaque la cible ;
 *                       ACTION_DEFENSE -> il se met en défense ;
 *                       ACTION_POTION  -> il boit une potion.
 *             Exemples d'affichage : "Brutus attaque Kazor : -14 PV"
 *                                    "Kazor boit une potion : +40 PV"
 *                                    "Brutus se protege"
 * Pistes    : Utilisez attaquer et boirePotion (jour 2) et texteAction (binôme B).
 * Tests     : testTourAttaque, testTourDefense, testTourPotion, testTourFinDeDefense
 * ============================================================================== */
void jouerTour(Combattant *pActeur, Combattant *pCible, int action, int afficher) {
    (void)pActeur; (void)pCible; (void)action; (void)afficher; /* à supprimer */
}

/* ===================== TODO(etudiant) — Jour 3 — Binôme A =====================
 * But       : faire combattre deux combattants jusqu'à ce que l'un des deux tombe.
 * Reçoit    : pCombattant1, pCombattant2 (MODIFIÉS) ; afficher : comme pour jouerTour.
 * Effet     : - on tire au hasard (une chance sur deux) celui qui commence ;
 *             - à chaque tour, celui dont c'est le tour choisit son action :
 *               au clavier s'il est humain (choisirActionJoueur), sinon par l'IA
 *               (choisirActionEnnemi) ; puis il joue son tour ; puis c'est à l'autre ;
 *             - si afficher vaut 1, on affiche les deux combattants avant chaque tour ;
 *             - le combat s'arrête dès qu'un combattant n'est plus vivant, ou au bout de
 *               NB_MAX_TOURS tours.
 * Renvoie   : 1 si pCombattant1 a gagné, 2 si c'est pCombattant2.
 *             Si les NB_MAX_TOURS sont écoulés, gagne celui à qui il reste le plus grand
 *             POURCENTAGE de ses PV max (1 en cas d'égalité parfaite).
 * Pistes    : Deux pointeurs pActeur et pCible, que l'on échange à chaque tour, évitent
 *             d'écrire deux fois le même code. Comment échanger deux variables ?
 *             Le pourcentage : même astuce que pour l'IA du binôme B (pas de division).
 * Tests     : testCombatSeTermine, testCombatVainqueurVivant, testCombatChacunPeutGagner,
 *             testCombatPremierTireAuHasard, testCombatLimiteDeTours
 * ============================================================================== */
int combattre(Combattant *pCombattant1, Combattant *pCombattant2, int afficher) {
    (void)pCombattant1; (void)pCombattant2; (void)afficher; /* à supprimer */
    return 0;
}
