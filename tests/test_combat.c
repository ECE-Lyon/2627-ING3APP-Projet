/*
 * test_combat.c — Tests de src/combat.c (A2, jours 2 et 3).
 * Ces tests utilisent aussi des fonctions des jours précédents, écrites par d'autres :
 * elles doivent être terminées et poussées (faites un pull).
 */
#include <string.h>
#include "mini_test.h"
#include "combat.h"

static Combattant fabriquer(int pv, int pvMax, int attaque, int defense) {
    Combattant c;

    strcpy(c.nom, "Test");
    c.pv = pv;
    c.pvMax = pvMax;
    c.attaque = attaque;
    c.defense = defense;
    c.potions = 2;
    c.enDefense = 0;
    c.estHumain = 0;   /* l'ordinateur choisit : pas de saisie au clavier pendant les tests */
    c.victoires = 0;
    return c;
}

/* ============================== Jour 2 ============================== */

static void testTourAttaque(void) {
    Combattant acteur = fabriquer(100, 100, 20, 10);
    Combattant cible = fabriquer(100, 100, 20, 10);

    jouerTour(&acteur, &cible, ACTION_ATTAQUE, 0);
    VERIFIER(cible.pv < 100, "la cible doit perdre des PV");
    VERIFIER_EGAL_INT(acteur.pv, 100);
}

static void testTourDefense(void) {
    Combattant acteur = fabriquer(100, 100, 20, 10);
    Combattant cible = fabriquer(100, 100, 20, 10);

    jouerTour(&acteur, &cible, ACTION_DEFENSE, 0);
    VERIFIER_EGAL_INT(acteur.enDefense, 1);
    VERIFIER_EGAL_INT(cible.pv, 100);
}

static void testTourPotion(void) {
    Combattant acteur = fabriquer(20, 100, 20, 10);
    Combattant cible = fabriquer(100, 100, 20, 10);

    jouerTour(&acteur, &cible, ACTION_POTION, 0);
    VERIFIER_EGAL_INT(acteur.pv, 60);
    VERIFIER_EGAL_INT(acteur.potions, 1);
    VERIFIER_EGAL_INT(cible.pv, 100);
}

static void testTourFinDeDefense(void) {
    Combattant acteur = fabriquer(100, 100, 20, 10);
    Combattant cible = fabriquer(100, 100, 20, 10);

    acteur.enDefense = 1;   /* il s'était protégé au tour précédent */
    jouerTour(&acteur, &cible, ACTION_ATTAQUE, 0);
    VERIFIER_EGAL_INT(acteur.enDefense, 0);
}

/* ============================== Jour 3 ============================== */

static void testCombatSeTermine(void) {
    int i;
    int nbAnomalies = 0;

    for (i = 0; i < 500; i++) {
        Combattant a = fabriquer(100, 100, 20, 10);
        Combattant b = fabriquer(100, 100, 20, 10);
        int resultat = combattre(&a, &b, 0);
        if (resultat != 1 && resultat != 2) {
            nbAnomalies++;
        }
    }
    VERIFIER_EGAL_INT(nbAnomalies, 0);
}

static void testCombatVainqueurVivant(void) {
    int i;
    int nbAnomalies = 0;

    for (i = 0; i < 500; i++) {
        Combattant a = fabriquer(100, 100, 20, 10);
        Combattant b = fabriquer(90, 90, 22, 8);
        int resultat = combattre(&a, &b, 0);
        int correct = (resultat == 1 && a.pv > 0 && b.pv == 0)
                   || (resultat == 2 && b.pv > 0 && a.pv == 0);
        if (!correct) {
            nbAnomalies++;
        }
    }
    VERIFIER_EGAL_INT(nbAnomalies, 0);
}

static void testCombatChacunPeutGagner(void) {
    int i;
    int nbVictoires1 = 0;

    for (i = 0; i < 1000; i++) {
        Combattant a = fabriquer(100, 100, 20, 10);
        Combattant b = fabriquer(100, 100, 20, 10);
        if (combattre(&a, &b, 0) == 1) {
            nbVictoires1++;
        }
    }
    printf("    combattants identiques : le premier gagne %d fois sur 1000\n", nbVictoires1);
    VERIFIER(nbVictoires1 >= 300 && nbVictoires1 <= 700, "a forces egales, chacun doit gagner souvent");
}

/* Deux combattants qui s'achèvent en un seul coup : celui qui joue en premier gagne toujours.
 * Si le premier à jouer est bien tiré au hasard, chacun gagne environ une fois sur deux. */
static void testCombatPremierTireAuHasard(void) {
    int i;
    int nbVictoires1 = 0;

    for (i = 0; i < 1000; i++) {
        Combattant a = fabriquer(15, 15, 100, 0);
        Combattant b = fabriquer(15, 15, 100, 0);
        if (combattre(&a, &b, 0) == 1) {
            nbVictoires1++;
        }
    }
    printf("    celui qui joue en premier gagne : le combattant 1 gagne %d fois sur 1000\n", nbVictoires1);
    VERIFIER(nbVictoires1 >= 400 && nbVictoires1 <= 600, "le premier a jouer doit etre tire au hasard");
}

/* Deux combattants qui ne se font presque pas mal : personne ne tombe en 100 tours. */
static void testCombatLimiteDeTours(void) {
    Combattant a = fabriquer(6000, 10000, 1, 100);   /* 6000 PV : plus de PV... */
    Combattant b = fabriquer(5000, 5000, 1, 100);    /* ...mais b est à 100 % et a à 60 % */
    int resultat = combattre(&a, &b, 0);

    VERIFIER(a.pv > 0 && b.pv > 0, "personne ne doit tomber");
    VERIFIER(a.pv < 6000 && b.pv < 5000, "les deux doivent avoir recu des coups");
    VERIFIER(a.pv > 5800 && b.pv > 4800, "le combat doit s'arreter au bout de NB_MAX_TOURS tours");
    VERIFIER_EGAL_INT(resultat, 2);   /* b a le plus grand POURCENTAGE de PV restants */
}

int main(void) {
    printf("--- Jour 2 ---\n");
    LANCER_TEST(testTourAttaque);
    LANCER_TEST(testTourDefense);
    LANCER_TEST(testTourPotion);
    LANCER_TEST(testTourFinDeDefense);
    printf("--- Jour 3 ---\n");
    LANCER_TEST(testCombatSeTermine);
    LANCER_TEST(testCombatVainqueurVivant);
    LANCER_TEST(testCombatChacunPeutGagner);
    LANCER_TEST(testCombatPremierTireAuHasard);
    LANCER_TEST(testCombatLimiteDeTours);
    return BILAN_TESTS();
}
