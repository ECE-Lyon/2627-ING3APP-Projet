/*
 * test_classement.c — Tests de src/classement.c (binôme B, jour 4).
 * afficherClassement n'est pas testée ici : vérifiez-la avec le mode Tournoi du jeu.
 */
#include <string.h>
#include "mini_test.h"
#include "classement.h"

static Combattant fabriquer(const char nom[], int victoires, int pvMax) {
    Combattant c;

    strcpy(c.nom, nom);
    c.pv = pvMax;
    c.pvMax = pvMax;
    c.attaque = 20;
    c.defense = 10;
    c.potions = 0;
    c.enDefense = 0;
    c.estHumain = 0;
    c.victoires = victoires;
    return c;
}

/* Vérifie le nom et le nombre de victoires du participant rangé à une case donnée. */
static void verifierPlace(Combattant participants[], int indice, const char nomAttendu[], int victoiresAttendues) {
    if (strcmp(participants[indice].nom, nomAttendu) != 0) {
        printf("    case %d : \"%s\" au lieu de \"%s\"\n", indice, participants[indice].nom, nomAttendu);
    }
    VERIFIER(strcmp(participants[indice].nom, nomAttendu) == 0, "mauvais participant a cette place");
    VERIFIER_EGAL_INT(participants[indice].victoires, victoiresAttendues);
}

static void testTriVictoiresDecroissantes(void) {
    Combattant participants[4];

    participants[0] = fabriquer("Ana", 2, 100);
    participants[1] = fabriquer("Bul", 5, 100);
    participants[2] = fabriquer("Cyr", 0, 100);
    participants[3] = fabriquer("Dan", 3, 100);
    trierParVictoires(participants, 4);
    verifierPlace(participants, 0, "Bul", 5);
    verifierPlace(participants, 1, "Dan", 3);
    verifierPlace(participants, 2, "Ana", 2);
    verifierPlace(participants, 3, "Cyr", 0);
}

static void testTriEgaliteAlphabetique(void) {
    Combattant participants[4];

    participants[0] = fabriquer("Mira", 2, 100);
    participants[1] = fabriquer("Kazor", 2, 100);
    participants[2] = fabriquer("Bul", 5, 100);
    participants[3] = fabriquer("Ana", 2, 100);
    trierParVictoires(participants, 4);
    verifierPlace(participants, 0, "Bul", 5);
    verifierPlace(participants, 1, "Ana", 2);
    verifierPlace(participants, 2, "Kazor", 2);
    verifierPlace(participants, 3, "Mira", 2);
}

static void testTriDejaTrie(void) {
    Combattant participants[3];

    participants[0] = fabriquer("Zed", 3, 100);
    participants[1] = fabriquer("Yan", 2, 100);
    participants[2] = fabriquer("Xia", 1, 100);
    trierParVictoires(participants, 3);
    verifierPlace(participants, 0, "Zed", 3);
    verifierPlace(participants, 1, "Yan", 2);
    verifierPlace(participants, 2, "Xia", 1);
}

static void testTriUnSeul(void) {
    Combattant participants[1];

    participants[0] = fabriquer("Solo", 0, 100);
    trierParVictoires(participants, 1);
    verifierPlace(participants, 0, "Solo", 0);
}

/* Les structures doivent être déplacées EN ENTIER : pas seulement le nom et les victoires. */
static void testTriDeplaceLesStructuresEntieres(void) {
    Combattant participants[3];

    participants[0] = fabriquer("Ana", 0, 81);
    participants[1] = fabriquer("Bul", 1, 82);
    participants[2] = fabriquer("Cyr", 2, 83);
    trierParVictoires(participants, 3);
    verifierPlace(participants, 0, "Cyr", 2);
    VERIFIER_EGAL_INT(participants[0].pvMax, 83);
    VERIFIER_EGAL_INT(participants[2].pvMax, 81);
}

int main(void) {
    printf("--- Jour 4 ---\n");
    LANCER_TEST(testTriVictoiresDecroissantes);
    LANCER_TEST(testTriEgaliteAlphabetique);
    LANCER_TEST(testTriDejaTrie);
    LANCER_TEST(testTriUnSeul);
    LANCER_TEST(testTriDeplaceLesStructuresEntieres);
    return BILAN_TESTS();
}
