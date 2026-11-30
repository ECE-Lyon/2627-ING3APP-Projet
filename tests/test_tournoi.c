/*
 * test_tournoi.c — Tests de src/tournoi.c (B2, jours 1, 3, 4 et 5).
 */
#include <stdlib.h>
#include <string.h>
#include "mini_test.h"
#include "tournoi.h"

#define NB_PARTICIPANTS_TEST 5

static Combattant fabriquer(int pv, int pvMax, int attaque, int defense) {
    Combattant c;

    strcpy(c.nom, "Test");
    c.pv = pv;
    c.pvMax = pvMax;
    c.attaque = attaque;
    c.defense = defense;
    c.potions = NB_POTIONS_DEPART;
    c.enDefense = 0;
    c.estHumain = 0;
    c.victoires = 0;
    return c;
}

/* Vérifie qu'une rencontre oppose bien indice1 à indice2 et n'a pas encore été jouée. */
static void verifierRencontre(Rencontre rencontre, int indice1, int indice2) {
    VERIFIER_EGAL_INT(rencontre.indice1, indice1);
    VERIFIER_EGAL_INT(rencontre.indice2, indice2);
    VERIFIER_EGAL_INT(rencontre.vainqueur, -1);
}

/* ============================== Jour 1 ============================== */

static void testPlanifierQuatre(void) {
    Rencontre rencontres[NB_MAX_RENCONTRES];
    int nb = planifierRencontres(4, rencontres);

    VERIFIER_EGAL_INT(nb, 6);
    if (nb != 6) {
        return;
    }
    verifierRencontre(rencontres[0], 0, 1);
    verifierRencontre(rencontres[1], 0, 2);
    verifierRencontre(rencontres[2], 0, 3);
    verifierRencontre(rencontres[3], 1, 2);
    verifierRencontre(rencontres[4], 1, 3);
    verifierRencontre(rencontres[5], 2, 3);
}

static void testPlanifierToutesLesPaires(void) {
    Rencontre rencontres[NB_MAX_RENCONTRES];
    int nbFois[6][6] = {{0}};   /* nbFois[i][j] : combien de fois i rencontre j (tout à zéro) */
    int nb = planifierRencontres(6, rencontres);
    int k;
    int i;
    int j;
    int nbAnomalies = 0;

    VERIFIER_EGAL_INT(nb, 15);
    for (k = 0; k < nb && k < NB_MAX_RENCONTRES; k++) {
        i = rencontres[k].indice1;
        j = rencontres[k].indice2;
        if (i < 0 || i >= j || j >= 6) {
            nbAnomalies++;
        } else {
            nbFois[i][j]++;
        }
    }
    VERIFIER_EGAL_INT(nbAnomalies, 0);
    for (i = 0; i < 6; i++) {
        for (j = i + 1; j < 6; j++) {
            VERIFIER(nbFois[i][j] == 1, "chaque paire doit se rencontrer exactement une fois");
        }
    }
}

static void testPlanifierUnSeul(void) {
    Rencontre rencontres[NB_MAX_RENCONTRES];

    VERIFIER_EGAL_INT(planifierRencontres(1, rencontres), 0);
    VERIFIER_EGAL_INT(planifierRencontres(2, rencontres), 1);
    verifierRencontre(rencontres[0], 0, 1);
}

static void testPlanifierHuit(void) {
    Rencontre rencontres[NB_MAX_RENCONTRES];
    int nb = planifierRencontres(8, rencontres);

    VERIFIER_EGAL_INT(nb, 28);
    if (nb == 28) {
        verifierRencontre(rencontres[27], 6, 7);
    }
}

/* ============================== Jour 3 ============================== */

static void testRemettreEnForme(void) {
    Combattant c = fabriquer(3, 110, 20, 10);

    c.potions = 0;
    c.enDefense = 1;
    c.victoires = 4;
    remettreEnForme(&c);
    VERIFIER_EGAL_INT(c.pv, 110);
    VERIFIER_EGAL_INT(c.potions, NB_POTIONS_DEPART);
    VERIFIER_EGAL_INT(c.enDefense, 0);
    VERIFIER_EGAL_INT(c.victoires, 4);
}

/* ============================== Jour 4 ============================== */

/* Prépare un petit tournoi de NB_PARTICIPANTS_TEST combattants. */
static int preparerTournoi(Combattant participants[], Rencontre rencontres[]) {
    int i;

    for (i = 0; i < NB_PARTICIPANTS_TEST; i++) {
        participants[i] = fabriquer(90 + 5 * i, 90 + 5 * i, 18 + i, 8 + i);
    }
    return planifierRencontres(NB_PARTICIPANTS_TEST, rencontres);
}

static void testTournoiToutesLesRencontresJouees(void) {
    Combattant participants[NB_PARTICIPANTS_TEST];
    Rencontre rencontres[NB_MAX_RENCONTRES];
    int nbRencontres = preparerTournoi(participants, rencontres);
    int k;
    int nbAnomalies = 0;

    jouerTournoi(participants, rencontres, nbRencontres);
    for (k = 0; k < nbRencontres; k++) {
        if (rencontres[k].vainqueur != rencontres[k].indice1
            && rencontres[k].vainqueur != rencontres[k].indice2) {
            nbAnomalies++;
        }
    }
    VERIFIER_EGAL_INT(nbAnomalies, 0);
}

static void testTournoiTotalDesVictoires(void) {
    Combattant participants[NB_PARTICIPANTS_TEST];
    Rencontre rencontres[NB_MAX_RENCONTRES];
    int nbRencontres = preparerTournoi(participants, rencontres);
    int i;
    int total = 0;

    jouerTournoi(participants, rencontres, nbRencontres);
    for (i = 0; i < NB_PARTICIPANTS_TEST; i++) {
        total += participants[i].victoires;
    }
    VERIFIER_EGAL_INT(total, 10);   /* 5 participants : 10 rencontres, donc 10 victoires */
}

static void testTournoiVictoiresCoherentes(void) {
    Combattant participants[NB_PARTICIPANTS_TEST];
    Rencontre rencontres[NB_MAX_RENCONTRES];
    int nbRencontres = preparerTournoi(participants, rencontres);
    int i;
    int k;

    jouerTournoi(participants, rencontres, nbRencontres);
    for (i = 0; i < NB_PARTICIPANTS_TEST; i++) {
        int nbGagnees = 0;
        for (k = 0; k < nbRencontres; k++) {
            if (rencontres[k].vainqueur == i) {
                nbGagnees++;
            }
        }
        VERIFIER_EGAL_INT(participants[i].victoires, nbGagnees);
    }
}

/* Un champion très fort, mais blessé avant le tournoi : remis en forme, il gagne tout. */
static void testTournoiRemiseEnForme(void) {
    Combattant participants[NB_PARTICIPANTS_TEST];
    Rencontre rencontres[NB_MAX_RENCONTRES];
    int nbRencontres = preparerTournoi(participants, rencontres);

    participants[2] = fabriquer(1, 1000, 100, 50);
    participants[2].potions = 0;
    jouerTournoi(participants, rencontres, nbRencontres);
    VERIFIER_EGAL_INT(participants[2].victoires, NB_PARTICIPANTS_TEST - 1);
}

/* ============================== Jour 5 ============================== */

static void testCreerRencontresInvalide(void) {
    int nb = 99;

    VERIFIER(creerRencontres(1, &nb) == NULL, "1 participant -> NULL");
    VERIFIER_EGAL_INT(nb, 0);
    nb = 99;
    VERIFIER(creerRencontres(-5, &nb) == NULL, "-5 participants -> NULL");
    VERIFIER_EGAL_INT(nb, 0);
}

static void testCreerRencontresRemplies(void) {
    int nb = 0;
    Rencontre *rencontres = creerRencontres(5, &nb);

    VERIFIER(rencontres != NULL, "creerRencontres(5, ...) ne doit pas renvoyer NULL");
    VERIFIER_EGAL_INT(nb, 10);
    if (rencontres == NULL || nb != 10) {
        free(rencontres);
        return;
    }
    verifierRencontre(rencontres[0], 0, 1);
    verifierRencontre(rencontres[9], 3, 4);
    free(rencontres);
}

static void testCreerRencontresBeaucoup(void) {
    int nb = 0;
    Rencontre *rencontres = creerRencontres(NB_MAX_GRAND_TOURNOI, &nb);

    VERIFIER(rencontres != NULL, "creerRencontres(3000, ...) ne doit pas renvoyer NULL");
    VERIFIER_EGAL_INT(nb, 4498500);   /* 3000 x 2999 / 2 */
    if (rencontres == NULL || nb != 4498500) {
        free(rencontres);
        return;
    }
    verifierRencontre(rencontres[nb - 1], 2998, 2999);
    free(rencontres);
}

int main(void) {
    printf("--- Jour 1 ---\n");
    LANCER_TEST(testPlanifierQuatre);
    LANCER_TEST(testPlanifierToutesLesPaires);
    LANCER_TEST(testPlanifierUnSeul);
    LANCER_TEST(testPlanifierHuit);
    printf("--- Jour 3 ---\n");
    LANCER_TEST(testRemettreEnForme);
    printf("--- Jour 4 ---\n");
    LANCER_TEST(testTournoiToutesLesRencontresJouees);
    LANCER_TEST(testTournoiTotalDesVictoires);
    LANCER_TEST(testTournoiVictoiresCoherentes);
    LANCER_TEST(testTournoiRemiseEnForme);
    printf("--- Jour 5 ---\n");
    LANCER_TEST(testCreerRencontresInvalide);
    LANCER_TEST(testCreerRencontresRemplies);
    LANCER_TEST(testCreerRencontresBeaucoup);
    return BILAN_TESTS();
}
