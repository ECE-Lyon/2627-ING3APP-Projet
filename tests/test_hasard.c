/*
 * test_hasard.c — Tests de src/hasard.c (binôme B, jour 1).
 *
 * Comment tester du hasard ? On ne peut pas prévoir UN tirage, mais on peut en faire
 * des milliers et vérifier qu'ils respectent les règles : jamais hors des bornes,
 * chaque valeur possible sort, et les fréquences sont à peu près les bonnes.
 */
#include "mini_test.h"
#include "hasard.h"
#include "parametres.h"

#define NB_TIRAGES 10000

static void testTirerEntreResteDansLesBornes(void) {
    int i;
    int nbHorsBornes = 0;

    for (i = 0; i < NB_TIRAGES; i++) {
        int tirage = tirerEntre(3, 8);
        if (tirage < 3 || tirage > 8) {
            nbHorsBornes++;
        }
    }
    VERIFIER_EGAL_INT(nbHorsBornes, 0);
}

static void testTirerEntreAtteintLesBornes(void) {
    int compteurs[6] = {0, 0, 0, 0, 0, 0};   /* combien de fois chaque valeur de 3 à 8 est sortie */
    int i;

    for (i = 0; i < NB_TIRAGES; i++) {
        int tirage = tirerEntre(3, 8);
        if (tirage >= 3 && tirage <= 8) {
            compteurs[tirage - 3]++;
        }
    }
    for (i = 0; i < 6; i++) {
        if (compteurs[i] < 1300 || compteurs[i] > 2000) {
            printf("    la valeur %d est sortie %d fois sur %d (attendu : environ %d)\n",
                   i + 3, compteurs[i], NB_TIRAGES, NB_TIRAGES / 6);
        }
        VERIFIER(compteurs[i] >= 1300 && compteurs[i] <= 2000, "chaque valeur doit sortir environ 1 fois sur 6");
    }
}

static void testTirerEntreUneSeuleValeur(void) {
    int i;

    for (i = 0; i < 10; i++) {
        VERIFIER_EGAL_INT(tirerEntre(7, 7), 7);
    }
}

static void testTirerEntreNegatifs(void) {
    int i;
    int vuMoins2 = 0;
    int vu2 = 0;
    int nbHorsBornes = 0;

    for (i = 0; i < NB_TIRAGES; i++) {
        int tirage = tirerEntre(-2, 2);
        if (tirage < -2 || tirage > 2) {
            nbHorsBornes++;
        }
        if (tirage == -2) {
            vuMoins2 = 1;
        }
        if (tirage == 2) {
            vu2 = 1;
        }
    }
    VERIFIER_EGAL_INT(nbHorsBornes, 0);
    VERIFIER(vuMoins2 && vu2, "tirerEntre(-2, 2) doit pouvoir donner -2 et 2");
}

static void testPourcentageZero(void) {
    int i;
    int nbVrais = 0;

    for (i = 0; i < NB_TIRAGES; i++) {
        nbVrais += tirerPourcentage(0);
    }
    VERIFIER_EGAL_INT(nbVrais, 0);
}

static void testPourcentageCent(void) {
    int i;
    int nbVrais = 0;

    for (i = 0; i < NB_TIRAGES; i++) {
        nbVrais += tirerPourcentage(100);
    }
    VERIFIER_EGAL_INT(nbVrais, NB_TIRAGES);
}

static void testPourcentageTrente(void) {
    int i;
    int nbVrais = 0;

    for (i = 0; i < NB_TIRAGES; i++) {
        nbVrais += tirerPourcentage(30);
    }
    printf("    tirerPourcentage(30) : %d fois vrai sur %d\n", nbVrais, NB_TIRAGES);
    VERIFIER(nbVrais >= 2700 && nbVrais <= 3300, "environ 30 % de vrai attendu");
}

static void testDegatsDeBaseNormal(void) {
    VERIFIER_EGAL_INT(calculerDegatsDeBase(20, 10), 15);
}

static void testDegatsDeBaseDivisionEntiere(void) {
    VERIFIER_EGAL_INT(calculerDegatsDeBase(20, 11), 15);
}

static void testDegatsDeBaseMinimum(void) {
    VERIFIER_EGAL_INT(calculerDegatsDeBase(10, 30), 1);
    VERIFIER_EGAL_INT(calculerDegatsDeBase(5, 10), 1);
}

static void testDegatsDansLesBornes(void) {
    int i;
    int nbHorsBornes = 0;
    int vu12 = 0;
    int vu18 = 0;

    for (i = 0; i < NB_TIRAGES; i++) {
        int degats = calculerDegats(20, 10);   /* base 15 */
        int normal = (degats >= 12 && degats <= 18);
        int critique = (degats >= 24 && degats <= 36);
        if (!normal && !critique) {
            nbHorsBornes++;
        }
        if (degats == 12) {
            vu12 = 1;
        }
        if (degats == 18) {
            vu18 = 1;
        }
    }
    VERIFIER_EGAL_INT(nbHorsBornes, 0);
    VERIFIER(vu12 && vu18, "les degats doivent pouvoir valoir 12 (80 %) et 18 (120 %)");
}

static void testDegatsJamaisNuls(void) {
    int i;
    int nbAnomalies = 0;

    for (i = 0; i < NB_TIRAGES; i++) {
        int degats = calculerDegats(1, 100);   /* base 1 */
        if (degats != 1 && degats != 2) {
            nbAnomalies++;
        }
    }
    VERIFIER_EGAL_INT(nbAnomalies, 0);
}

static void testDegatsCritiquesFrequence(void) {
    int i;
    int nbCritiques = 0;

    for (i = 0; i < NB_TIRAGES; i++) {
        if (calculerDegats(20, 10) >= 24) {
            nbCritiques++;
        }
    }
    printf("    %d coups critiques sur %d\n", nbCritiques, NB_TIRAGES);
    VERIFIER(nbCritiques >= 800 && nbCritiques <= 1200, "environ 10 % de coups critiques attendus");
}

int main(void) {
    printf("--- Jour 1 ---\n");
    LANCER_TEST(testTirerEntreResteDansLesBornes);
    LANCER_TEST(testTirerEntreAtteintLesBornes);
    LANCER_TEST(testTirerEntreUneSeuleValeur);
    LANCER_TEST(testTirerEntreNegatifs);
    LANCER_TEST(testPourcentageZero);
    LANCER_TEST(testPourcentageCent);
    LANCER_TEST(testPourcentageTrente);
    LANCER_TEST(testDegatsDeBaseNormal);
    LANCER_TEST(testDegatsDeBaseDivisionEntiere);
    LANCER_TEST(testDegatsDeBaseMinimum);
    LANCER_TEST(testDegatsDansLesBornes);
    LANCER_TEST(testDegatsJamaisNuls);
    LANCER_TEST(testDegatsCritiquesFrequence);
    return BILAN_TESTS();
}
