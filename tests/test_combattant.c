/*
 * test_combattant.c — Tests de src/combattant.c (A1, jours 1 et 2).
 *
 * Chaque fonction test... vérifie UN comportement précis. Lisez-les : ce sont aussi des
 * exemples d'utilisation de vos fonctions. Ne les modifiez pas pour les faire passer !
 */
#include <string.h>
#include "mini_test.h"
#include "combattant.h"

/* Petite fonction d'aide : un combattant prêt à l'emploi, sans passer par initialiserCombattant
 * (pour que testEstVivant ne dépende pas de initialiserCombattant). */
static Combattant fabriquer(int pv, int pvMax, int potions, int enDefense) {
    Combattant c;

    strcpy(c.nom, "Test");
    c.pv = pv;
    c.pvMax = pvMax;
    c.attaque = 20;
    c.defense = 10;
    c.potions = potions;
    c.enDefense = enDefense;
    c.estHumain = 0;
    c.victoires = 0;
    return c;
}

/* ============================== Jour 1 ============================== */

static void testInitialiserChamps(void) {
    Combattant c;

    c.nom[0] = '\0';
    c.victoires = 99;   /* valeurs « poubelle » : initialiserCombattant doit tout écraser */
    c.enDefense = 99;
    c.estHumain = 99;
    initialiserCombattant(&c, "Brutus", 100, 20, 10);
    VERIFIER_EGAL_INT(c.pv, 100);
    VERIFIER_EGAL_INT(c.pvMax, 100);
    VERIFIER_EGAL_INT(c.attaque, 20);
    VERIFIER_EGAL_INT(c.defense, 10);
    VERIFIER_EGAL_INT(c.potions, NB_POTIONS_DEPART);
    VERIFIER_EGAL_INT(c.enDefense, 0);
    VERIFIER_EGAL_INT(c.estHumain, 0);
    VERIFIER_EGAL_INT(c.victoires, 0);
}

static void testInitialiserNomCourt(void) {
    Combattant c;

    c.nom[0] = '\0';
    initialiserCombattant(&c, "Brutus", 100, 20, 10);
    VERIFIER(strcmp(c.nom, "Brutus") == 0, "le nom doit etre \"Brutus\"");
}

static void testInitialiserNomTropLong(void) {
    Combattant c;
    char nomLong[] = "Abcdefghijklmnopqrstuvwxyzabcdefghijklmn";   /* 40 lettres */

    c.nom[0] = '\0';
    initialiserCombattant(&c, nomLong, 100, 20, 10);
    VERIFIER_EGAL_INT(strlen(c.nom), TAILLE_NOM - 1);
    VERIFIER(strncmp(c.nom, nomLong, TAILLE_NOM - 1) == 0, "le nom doit commencer comme le nom donne");
}

static void testEstVivant(void) {
    VERIFIER_EGAL_INT(estVivant(fabriquer(12, 100, 0, 0)), 1);
    VERIFIER_EGAL_INT(estVivant(fabriquer(1, 100, 0, 0)), 1);
    VERIFIER_EGAL_INT(estVivant(fabriquer(0, 100, 0, 0)), 0);
}

/* ============================== Jour 2 ============================== */

static void testBarreMoitie(void) {
    char barre[TAILLE_BARRE + 1];

    construireBarrePv(50, 100, barre);
    VERIFIER(strcmp(barre, "##########----------") == 0, "50/100 : 10 '#' puis 10 '-'");
}

static void testBarrePleineEtVide(void) {
    char barre[TAILLE_BARRE + 1];

    construireBarrePv(100, 100, barre);
    VERIFIER(strcmp(barre, "####################") == 0, "100/100 : 20 '#'");
    construireBarrePv(0, 100, barre);
    VERIFIER(strcmp(barre, "--------------------") == 0, "0/100 : 20 '-'");
}

static void testBarreUnPv(void) {
    char barre[TAILLE_BARRE + 1];

    construireBarrePv(1, 100, barre);
    VERIFIER(strcmp(barre, "#-------------------") == 0, "1/100 : au moins un '#'");
}

static void testBarreArrondi(void) {
    char barre[TAILLE_BARRE + 1];

    construireBarrePv(99, 100, barre);
    VERIFIER(strcmp(barre, "###################-") == 0, "99/100 : 19 '#' (arrondi a l'inferieur)");
    construireBarrePv(60, 120, barre);
    VERIFIER(strcmp(barre, "##########----------") == 0, "60/120 : 10 '#'");
}

int main(void) {
    printf("--- Jour 1 ---\n");
    LANCER_TEST(testInitialiserChamps);
    LANCER_TEST(testInitialiserNomCourt);
    LANCER_TEST(testInitialiserNomTropLong);
    LANCER_TEST(testEstVivant);
    printf("--- Jour 2 ---\n");
    LANCER_TEST(testBarreMoitie);
    LANCER_TEST(testBarrePleineEtVide);
    LANCER_TEST(testBarreUnPv);
    LANCER_TEST(testBarreArrondi);
    return BILAN_TESTS();
}
