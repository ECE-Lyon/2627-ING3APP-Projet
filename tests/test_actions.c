/*
 * test_actions.c — Tests de src/actions.c (A2, jour 1).
 */
#include <string.h>
#include "mini_test.h"
#include "actions.h"

/* Petite fonction d'aide : un combattant prêt à l'emploi, sans passer par initialiserCombattant
 * (pour ne pas dépendre de initialiserCombattant, écrite par A1). */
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

static void testSubirDegatsNormal(void) {
    Combattant c = fabriquer(50, 100, 0, 0);

    VERIFIER_EGAL_INT(subirDegats(&c, 12), 12);
    VERIFIER_EGAL_INT(c.pv, 38);
}

static void testSubirDegatsEnDefense(void) {
    Combattant c = fabriquer(50, 100, 0, 1);

    VERIFIER_EGAL_INT(subirDegats(&c, 13), 6);
    VERIFIER_EGAL_INT(c.pv, 44);
}

static void testSubirDegatsPlusQueLesPv(void) {
    Combattant c = fabriquer(5, 100, 0, 0);

    VERIFIER_EGAL_INT(subirDegats(&c, 12), 5);
    VERIFIER_EGAL_INT(c.pv, 0);
}

static void testSubirUnDegatEnDefense(void) {
    Combattant c = fabriquer(50, 100, 0, 1);

    VERIFIER_EGAL_INT(subirDegats(&c, 1), 1);
    VERIFIER_EGAL_INT(c.pv, 49);
}

static void testPotionNormale(void) {
    Combattant c = fabriquer(20, 100, 2, 0);

    VERIFIER_EGAL_INT(boirePotion(&c), 40);
    VERIFIER_EGAL_INT(c.pv, 60);
    VERIFIER_EGAL_INT(c.potions, 1);
}

static void testPotionPlafonnee(void) {
    Combattant c = fabriquer(90, 100, 1, 0);

    VERIFIER_EGAL_INT(boirePotion(&c), 10);
    VERIFIER_EGAL_INT(c.pv, 100);
    VERIFIER_EGAL_INT(c.potions, 0);
}

static void testPotionSansPotion(void) {
    Combattant c = fabriquer(20, 100, 0, 0);

    VERIFIER_EGAL_INT(boirePotion(&c), 0);
    VERIFIER_EGAL_INT(c.pv, 20);
    VERIFIER_EGAL_INT(c.potions, 0);
}

static void testPotionPvMax120(void) {
    Combattant c = fabriquer(10, 120, 1, 0);

    VERIFIER_EGAL_INT(boirePotion(&c), 48);
    VERIFIER_EGAL_INT(c.pv, 58);
}

int main(void) {
    printf("--- Jour 1 ---\n");
    LANCER_TEST(testSubirDegatsNormal);
    LANCER_TEST(testSubirDegatsEnDefense);
    LANCER_TEST(testSubirDegatsPlusQueLesPv);
    LANCER_TEST(testSubirUnDegatEnDefense);
    LANCER_TEST(testPotionNormale);
    LANCER_TEST(testPotionPlafonnee);
    LANCER_TEST(testPotionSansPotion);
    LANCER_TEST(testPotionPvMax120);
    return BILAN_TESTS();
}
