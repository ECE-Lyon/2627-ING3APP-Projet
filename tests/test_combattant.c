/*
 * test_combattant.c — Tests de src/combattant.c (binôme A, jours 1, 2 et 4).
 *
 * Chaque fonction test... vérifie UN comportement précis. Lisez-les : ce sont aussi des
 * exemples d'utilisation de vos fonctions. Ne les modifiez pas pour les faire passer !
 */
#include <string.h>
#include "mini_test.h"
#include "combattant.h"

/* Petite fonction d'aide : un combattant prêt à l'emploi, sans passer par initialiserCombattant
 * (pour que les tests du jour 2 ne dépendent pas de ceux du jour 1). */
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

/* ============================== Jour 2 ============================== */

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

/* Le hasard intervient : on recommence 1000 fois et on compte les résultats anormaux. */
static void testAttaquerFaitPerdreDesPv(void) {
    int i;
    int nbAnomalies = 0;

    for (i = 0; i < 1000; i++) {
        Combattant attaquant = fabriquer(100, 100, 0, 0);
        Combattant defenseur = fabriquer(100, 100, 0, 0);
        int perdus = attaquer(&attaquant, &defenseur);
        /* attaque 20, défense 10 : base 15, donc entre 12 et 18, ou entre 24 et 36 (critique) */
        if (perdus < 12 || perdus > 36 || defenseur.pv != 100 - perdus || attaquant.pv != 100) {
            nbAnomalies++;
        }
    }
    VERIFIER_EGAL_INT(nbAnomalies, 0);
}

static void testAttaquerUnDefenseurEnDefense(void) {
    int i;
    int nbAnomalies = 0;

    for (i = 0; i < 1000; i++) {
        Combattant attaquant = fabriquer(100, 100, 0, 0);
        Combattant defenseur = fabriquer(100, 100, 0, 1);
        int perdus = attaquer(&attaquant, &defenseur);
        /* les dégâts sont divisés par 2 : entre 6 et 9, ou entre 12 et 18 (critique) */
        if (perdus < 6 || perdus > 18) {
            nbAnomalies++;
        }
    }
    VERIFIER_EGAL_INT(nbAnomalies, 0);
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

/* ============================== Jour 4 ============================== */

static void testRemettreEnForme(void) {
    Combattant c = fabriquer(3, 110, 0, 1);

    c.victoires = 4;
    remettreEnForme(&c);
    VERIFIER_EGAL_INT(c.pv, 110);
    VERIFIER_EGAL_INT(c.potions, NB_POTIONS_DEPART);
    VERIFIER_EGAL_INT(c.enDefense, 0);
    VERIFIER_EGAL_INT(c.victoires, 4);
}

int main(void) {
    printf("--- Jour 1 ---\n");
    LANCER_TEST(testInitialiserChamps);
    LANCER_TEST(testInitialiserNomCourt);
    LANCER_TEST(testInitialiserNomTropLong);
    LANCER_TEST(testEstVivant);
    LANCER_TEST(testBarreMoitie);
    LANCER_TEST(testBarrePleineEtVide);
    LANCER_TEST(testBarreUnPv);
    LANCER_TEST(testBarreArrondi);
    printf("--- Jour 2 ---\n");
    LANCER_TEST(testSubirDegatsNormal);
    LANCER_TEST(testSubirDegatsEnDefense);
    LANCER_TEST(testSubirDegatsPlusQueLesPv);
    LANCER_TEST(testSubirUnDegatEnDefense);
    LANCER_TEST(testAttaquerFaitPerdreDesPv);
    LANCER_TEST(testAttaquerUnDefenseurEnDefense);
    LANCER_TEST(testPotionNormale);
    LANCER_TEST(testPotionPlafonnee);
    LANCER_TEST(testPotionSansPotion);
    LANCER_TEST(testPotionPvMax120);
    printf("--- Jour 4 ---\n");
    LANCER_TEST(testRemettreEnForme);
    return BILAN_TESTS();
}
