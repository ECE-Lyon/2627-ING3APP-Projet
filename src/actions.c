/*
 * actions.c — Fichier de A2 (jour 1).
 * Les tests sont dans tests/test_actions.c.
 */
#include "actions.h"
#include "hasard.h"

/* ===================== TODO(etudiant) — Jour 1 — A2 =====================
 * But       : un combattant reçoit des dégâts.
 * Reçoit    : pCombattant : celui qui est touché (MODIFIÉ) ; degats : dégâts reçus (> 0).
 * Effet     : - si le combattant est en défense, les dégâts sont divisés par 2
 *               (division entière), mais valent toujours au moins 1 ;
 *             - ses PV diminuent d'autant, sans jamais descendre sous 0.
 * Renvoie   : le nombre de PV réellement perdus.
 * Exemples  : pv = 50, degats = 12, pas en défense -> pv = 38, renvoie 12
 *             pv = 50, degats = 13, en défense     -> pv = 44, renvoie 6
 *             pv = 5,  degats = 12, pas en défense -> pv = 0,  renvoie 5 (et pas 12 !)
 * Pistes    : Dans quel ordre faire les étapes ? Que doit-on renvoyer quand pv atteint 0 ?
 * Tests     : testSubirDegatsNormal, testSubirDegatsEnDefense, testSubirDegatsPlusQueLesPv,
 *             testSubirUnDegatEnDefense
 * ======================================================================== */
int subirDegats(Combattant *pCombattant, int degats) {
    (void)pCombattant; (void)degats; /* à supprimer */
    return 0;
}

/* ===================== TODO(etudiant) — Jour 1 — A2 =====================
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
 * ======================================================================== */
int boirePotion(Combattant *pCombattant) {
    (void)pCombattant; /* à supprimer */
    return 0;
}

/* ---------- Fourni : à savoir lire et expliquer ----------
 * L'attaquant frappe le défenseur. Renvoie les PV réellement perdus par le défenseur.
 * calculerDegats (hasard.c, B1) tire les dégâts au hasard, subirDegats (ci-dessus) les applique.
 * pDefenseur est déjà une adresse : on la transmet telle quelle, sans &. */
int attaquer(Combattant *pAttaquant, Combattant *pDefenseur) {
    int degats = calculerDegats(pAttaquant->attaque, pDefenseur->defense);

    return subirDegats(pDefenseur, degats);
}
