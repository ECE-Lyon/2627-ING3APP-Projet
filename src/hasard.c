/*
 * hasard.c — Fichier du BINÔME B (jour 1).
 *
 * Rappel : rand() renvoie un entier au hasard entre 0 et RAND_MAX (au moins 32767).
 * srand(time(NULL)) est appelé UNE SEULE FOIS, dans main.c : n'appelez jamais srand ici.
 * Les tests sont dans tests/test_hasard.c.
 */
#include <stdlib.h>
#include "hasard.h"
#include "parametres.h"

/* ===================== TODO(etudiant) — Jour 1 — Binôme B =====================
 * But       : tirer un entier au hasard entre min et max, BORNES INCLUSES.
 * Reçoit    : min <= max.
 * Renvoie   : l'entier tiré. Chaque valeur doit pouvoir sortir.
 * Exemples  : tirerEntre(1, 6) -> un dé : 1, 2, 3, 4, 5 ou 6
 *             tirerEntre(7, 7) -> toujours 7
 * Pistes    : Quelles valeurs peut prendre rand() % 6 ? Combien y a-t-il de valeurs
 *             possibles entre min et max inclus ?
 * Tests     : testTirerEntreResteDansLesBornes, testTirerEntreAtteintLesBornes,
 *             testTirerEntreUneSeuleValeur, testTirerEntreNegatifs
 * ============================================================================== */
int tirerEntre(int min, int max) {
    (void)max; /* à supprimer */
    return min;
}

/* ===================== TODO(etudiant) — Jour 1 — Binôme B =====================
 * But       : renvoyer « vrai » avec une certaine probabilité.
 * Reçoit    : pourcentage, entre 0 et 100.
 * Renvoie   : 1 dans pourcentage % des cas, 0 sinon.
 * Exemples  : tirerPourcentage(0) -> toujours 0 ; tirerPourcentage(100) -> toujours 1 ;
 *             tirerPourcentage(30) -> 1 environ 3 fois sur 10.
 * Pistes    : Tirez un nombre entre 1 et 100 avec la fonction précédente.
 *             Pour quelles valeurs du tirage doit-on répondre 1 ?
 * Tests     : testPourcentageZero, testPourcentageCent, testPourcentageTrente
 * ============================================================================== */
int tirerPourcentage(int pourcentage) {
    (void)pourcentage; /* à supprimer */
    return 0;
}

/* ===================== TODO(etudiant) — Jour 1 — Binôme B =====================
 * But       : dégâts « de base » d'un coup, sans hasard.
 * Reçoit    : attaque de celui qui frappe, defense de celui qui est frappé.
 * Renvoie   : attaque - defense / 2 (division entière), mais AU MOINS 1 :
 *             un coup fait toujours un peu mal.
 * Exemples  : (20, 10) -> 15 ; (20, 11) -> 15 ; (10, 30) -> 1 (et pas -5)
 * Tests     : testDegatsDeBaseNormal, testDegatsDeBaseDivisionEntiere, testDegatsDeBaseMinimum
 * ============================================================================== */
int calculerDegatsDeBase(int attaque, int defense) {
    (void)attaque; (void)defense; /* à supprimer */
    return 0;
}

/* ===================== TODO(etudiant) — Jour 1 — Binôme B =====================
 * But       : dégâts réels d'un coup, avec une part de hasard.
 * Reçoit    : attaque, defense (comme ci-dessus).
 * Renvoie   : 1. les dégâts de base, multipliés par un pourcentage tiré entre VARIATION_MIN
 *                et VARIATION_MAX (division entière par 100) ; au moins 1 ;
 *             2. puis, dans POURCENTAGE_CRITIQUE % des cas, ce résultat est doublé
 *                (coup critique).
 * Exemples  : dégâts de base 15 -> entre 12 et 18, ou entre 24 et 36 en cas de critique.
 *             dégâts de base 1  -> 1, ou 2 en cas de critique (jamais 0 !).
 * Pistes    : Réutilisez les trois fonctions précédentes.
 *             Pourquoi 15 * 80 / 100 ne donne-t-il pas le même résultat que 15 * (80 / 100) ?
 * Tests     : testDegatsDansLesBornes, testDegatsJamaisNuls, testDegatsCritiquesFrequence
 * ============================================================================== */
int calculerDegats(int attaque, int defense) {
    (void)attaque; (void)defense; /* à supprimer */
    return 0;
}
