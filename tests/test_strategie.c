/*
 * test_strategie.c — Tests de src/strategie.c (binôme B, jour 2).
 * choisirActionJoueur n'est pas testée ici : elle lit le clavier. Testez-la en jouant.
 */
#include <string.h>
#include "mini_test.h"
#include "strategie.h"

#define NB_ESSAIS 10000

static Combattant fabriquer(int pv, int pvMax, int potions) {
    Combattant c;

    strcpy(c.nom, "Test");
    c.pv = pv;
    c.pvMax = pvMax;
    c.attaque = 20;
    c.defense = 10;
    c.potions = potions;
    c.enDefense = 0;
    c.estHumain = 0;
    c.victoires = 0;
    return c;
}

/* Compte combien de fois l'IA choisit une action donnée sur NB_ESSAIS essais. */
static int compterChoix(Combattant moi, Combattant adversaire, int action) {
    int i;
    int nb = 0;

    for (i = 0; i < NB_ESSAIS; i++) {
        if (choisirActionEnnemi(moi, adversaire) == action) {
            nb++;
        }
    }
    return nb;
}

static void testIaAcheveAdversaire(void) {
    Combattant moi = fabriquer(10, 100, 1);         /* en danger, avec une potion... */
    Combattant adversaire = fabriquer(15, 100, 0);  /* ...mais l'adversaire tombe en un coup (base 15) */

    VERIFIER_EGAL_INT(compterChoix(moi, adversaire, ACTION_ATTAQUE), NB_ESSAIS);
}

static void testIaBoitSousLeSeuil(void) {
    Combattant moi = fabriquer(30, 100, 1);
    Combattant adversaire = fabriquer(80, 100, 0);

    VERIFIER_EGAL_INT(compterChoix(moi, adversaire, ACTION_POTION), NB_ESSAIS);
}

static void testIaNeBoitPasAuDessus(void) {
    Combattant moi = fabriquer(31, 100, 1);
    Combattant adversaire = fabriquer(80, 100, 0);

    VERIFIER_EGAL_INT(compterChoix(moi, adversaire, ACTION_POTION), 0);
}

static void testIaSeuilAvecPvMax120(void) {
    Combattant adversaire = fabriquer(80, 100, 0);

    /* 36 / 120 = 30 % exactement : potion. 37 / 120 = 30,8 % : pas de potion. */
    VERIFIER_EGAL_INT(compterChoix(fabriquer(36, 120, 1), adversaire, ACTION_POTION), NB_ESSAIS);
    VERIFIER_EGAL_INT(compterChoix(fabriquer(37, 120, 1), adversaire, ACTION_POTION), 0);
}

static void testIaSansPotion(void) {
    Combattant moi = fabriquer(10, 100, 0);
    Combattant adversaire = fabriquer(80, 100, 0);

    VERIFIER_EGAL_INT(compterChoix(moi, adversaire, ACTION_POTION), 0);
}

static void testIaSeProtegeParfois(void) {
    Combattant moi = fabriquer(100, 100, 2);
    Combattant adversaire = fabriquer(100, 100, 0);
    int nbDefenses = compterChoix(moi, adversaire, ACTION_DEFENSE);
    int nbAttaques = compterChoix(moi, adversaire, ACTION_ATTAQUE);

    printf("    %d defenses sur %d choix\n", nbDefenses, NB_ESSAIS);
    VERIFIER(nbDefenses >= 1700 && nbDefenses <= 2300, "environ 20 % de defenses attendues");
    VERIFIER(nbAttaques >= 7700 && nbAttaques <= 8300, "environ 80 % d'attaques attendues");
    VERIFIER_EGAL_INT(compterChoix(moi, adversaire, ACTION_POTION), 0);
}

static void testTexteActions(void) {
    char texte[20];

    texteAction(ACTION_ATTAQUE, texte);
    VERIFIER(strcmp(texte, "attaque") == 0, "ACTION_ATTAQUE -> \"attaque\"");
    texteAction(ACTION_DEFENSE, texte);
    VERIFIER(strcmp(texte, "se protege") == 0, "ACTION_DEFENSE -> \"se protege\"");
    texteAction(ACTION_POTION, texte);
    VERIFIER(strcmp(texte, "boit une potion") == 0, "ACTION_POTION -> \"boit une potion\"");
}

static void testTexteActionInconnue(void) {
    char texte[20];

    texteAction(42, texte);
    VERIFIER(strcmp(texte, "hesite") == 0, "action inconnue -> \"hesite\"");
}

int main(void) {
    printf("--- Jour 2 ---\n");
    LANCER_TEST(testIaAcheveAdversaire);
    LANCER_TEST(testIaBoitSousLeSeuil);
    LANCER_TEST(testIaNeBoitPasAuDessus);
    LANCER_TEST(testIaSeuilAvecPvMax120);
    LANCER_TEST(testIaSansPotion);
    LANCER_TEST(testIaSeProtegeParfois);
    LANCER_TEST(testTexteActions);
    LANCER_TEST(testTexteActionInconnue);
    return BILAN_TESTS();
}
