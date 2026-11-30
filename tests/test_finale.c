/*
 * test_finale.c — Tests de src/finale.c (A2, jour 5).
 */
#include <stdlib.h>
#include <string.h>
#include "mini_test.h"
#include "finale.h"

static Combattant fabriquer(const char nom[], int victoires) {
    Combattant c;

    strcpy(c.nom, nom);
    c.pv = 100;
    c.pvMax = 100;
    c.attaque = 20;
    c.defense = 10;
    c.potions = NB_POTIONS_DEPART;
    c.enDefense = 0;
    c.estHumain = 0;
    c.victoires = victoires;
    return c;
}

/* Un classement déjà trié de 6 participants. */
static void preparerClassement(Combattant participants[]) {
    participants[0] = fabriquer("Drathagon", 5);
    participants[1] = fabriquer("Kazor", 4);
    participants[2] = fabriquer("Mibul", 3);
    participants[3] = fabriquer("Elrok", 2);
    participants[4] = fabriquer("Vylu", 1);
    participants[5] = fabriquer("Tosen", 0);
}

static void testMeilleursInvalides(void) {
    Combattant participants[6];

    preparerClassement(participants);
    VERIFIER(copierMeilleurs(participants, 6, 0) == NULL, "0 finaliste -> NULL");
    VERIFIER(copierMeilleurs(participants, 6, -1) == NULL, "-1 finaliste -> NULL");
    VERIFIER(copierMeilleurs(participants, 6, 7) == NULL, "7 finalistes parmi 6 -> NULL");
}

static void testMeilleursCopies(void) {
    Combattant participants[6];
    Combattant *finalistes;

    preparerClassement(participants);
    finalistes = copierMeilleurs(participants, 6, 4);
    VERIFIER(finalistes != NULL, "copierMeilleurs(..., 6, 4) ne doit pas renvoyer NULL");
    if (finalistes == NULL) {
        return;
    }
    VERIFIER(strcmp(finalistes[0].nom, "Drathagon") == 0, "le 1er finaliste doit etre Drathagon");
    VERIFIER(strcmp(finalistes[3].nom, "Elrok") == 0, "le 4e finaliste doit etre Elrok");
    VERIFIER_EGAL_INT(finalistes[1].victoires, 4);
    VERIFIER_EGAL_INT(finalistes[2].pvMax, 100);
    free(finalistes);
}

/* La copie est un NOUVEAU tableau : modifier l'un ne modifie pas l'autre. */
static void testMeilleursIndependants(void) {
    Combattant participants[6];
    Combattant *finalistes;

    preparerClassement(participants);
    finalistes = copierMeilleurs(participants, 6, 2);
    VERIFIER(finalistes != NULL, "copierMeilleurs(..., 6, 2) ne doit pas renvoyer NULL");
    if (finalistes == NULL) {
        return;
    }
    VERIFIER(finalistes != participants, "il faut un nouveau tableau, pas l'adresse de l'ancien");
    finalistes[0].victoires = 99;
    strcpy(participants[1].nom, "Change");
    VERIFIER_EGAL_INT(participants[0].victoires, 5);
    VERIFIER(strcmp(finalistes[1].nom, "Kazor") == 0, "la copie ne doit pas changer avec l'original");
    free(finalistes);
}

int main(void) {
    printf("--- Jour 5 ---\n");
    LANCER_TEST(testMeilleursInvalides);
    LANCER_TEST(testMeilleursCopies);
    LANCER_TEST(testMeilleursIndependants);
    return BILAN_TESTS();
}
