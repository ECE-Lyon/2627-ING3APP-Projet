/*
 * combattant.c — Fichier de A1 (jours 1 et 2).
 *
 * Chaque fonction à écrire contient un corps minimal qui compile (un « return » neutre) :
 * remplacez-le par votre code. Les tests sont dans tests/test_combattant.c.
 *
 * Rappel : avec un pointeur vers une structure, on écrit pCombattant->pv
 * (c'est exactement la même chose que (*pCombattant).pv).
 */
#include <stdio.h>
#include "combattant.h"

/* ===================== TODO(etudiant) — Jour 1 — A1 =====================
 * But       : remplir tous les champs d'un combattant.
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
 * ======================================================================== */
void initialiserCombattant(Combattant *pCombattant, const char nom[], int pvMax, int attaque, int defense) {
    (void)pCombattant; (void)nom; (void)pvMax; (void)attaque; (void)defense; /* à supprimer */
}

/* ===================== TODO(etudiant) — Jour 1 — A1 =====================
 * But       : savoir si un combattant peut encore se battre.
 * Reçoit    : combattant (passé par VALEUR : c'est une copie, on ne le modifie pas).
 * Renvoie   : 1 s'il lui reste des points de vie, 0 sinon.
 * Exemples  : pv = 12 -> 1 ; pv = 0 -> 0.
 * Pistes    : Une seule ligne suffit. Que vaut l'expression (3 > 0) en C ?
 * Tests     : testEstVivant
 * ======================================================================== */
int estVivant(Combattant combattant) {
    (void)combattant; /* à supprimer */
    return 0;
}

/* ===================== TODO(etudiant) — Jour 2 — A1 =====================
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
 * ======================================================================== */
void construireBarrePv(int pv, int pvMax, char barre[]) {
    (void)pv; (void)pvMax; /* à supprimer */
    barre[0] = '\0';
}

/* ---------- Fourni : à savoir lire et expliquer ----------
 * Affiche un combattant sur une ligne, par exemple :
 *     Brutus       [##########----------]  50/100 PV  potions : 2 (protege)
 * "%-12s" écrit le nom sur 12 caractères, aligné à gauche ; "%3d" écrit un entier sur 3. */
void afficherCombattant(Combattant combattant) {
    char barre[TAILLE_BARRE + 1];

    construireBarrePv(combattant.pv, combattant.pvMax, barre);
    printf("%-12s [%s] %3d/%3d PV  potions : %d%s\n",
           combattant.nom, barre, combattant.pv, combattant.pvMax, combattant.potions,
           combattant.enDefense ? " (protege)" : "");
}
