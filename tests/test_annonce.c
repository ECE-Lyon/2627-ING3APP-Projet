/*
 * test_annonce.c — Tests de src/annonce.c (B1, jour 5).
 */
#include <stdlib.h>
#include <string.h>
#include "mini_test.h"
#include "annonce.h"

/* Vérifie l'annonce obtenue pour un nom, puis la libère. */
static void verifierAnnonce(const char nom[], const char attendue[]) {
    char *annonce = creerAnnonce(nom);

    VERIFIER(annonce != NULL, "creerAnnonce ne doit pas renvoyer NULL");
    if (annonce == NULL) {
        return;
    }
    if (strcmp(annonce, attendue) != 0) {
        printf("    obtenu  : \"%s\"\n    attendu : \"%s\"\n", annonce, attendue);
    }
    VERIFIER(strcmp(annonce, attendue) == 0, "annonce incorrecte");
    free(annonce);
}

static void testAnnonceCourte(void) {
    verifierAnnonce("Kazor", "*** Kazor, champion de l'arene ! ***");
}

static void testAnnonceNomVide(void) {
    verifierAnnonce("", "*** , champion de l'arene ! ***");
}

static void testAnnonceNomLong(void) {
    verifierAnnonce("Abcdefghijklmnopqrstuvwxyzabc",
                    "*** Abcdefghijklmnopqrstuvwxyzabc, champion de l'arene ! ***");
}

/* Deux annonces sont deux chaînes différentes en mémoire : chacune a son propre malloc. */
static void testAnnoncesDistinctes(void) {
    char *annonce1 = creerAnnonce("Kazor");
    char *annonce2 = creerAnnonce("Mibul");

    VERIFIER(annonce1 != NULL && annonce2 != NULL, "creerAnnonce ne doit pas renvoyer NULL");
    if (annonce1 != NULL && annonce2 != NULL) {
        VERIFIER(annonce1 != annonce2, "chaque annonce doit avoir sa propre zone memoire");
        VERIFIER(strcmp(annonce1, "*** Kazor, champion de l'arene ! ***") == 0,
                 "la premiere annonce ne doit pas etre ecrasee par la seconde");
    }
    free(annonce1);
    free(annonce2);
}

int main(void) {
    printf("--- Jour 5 ---\n");
    LANCER_TEST(testAnnonceCourte);
    LANCER_TEST(testAnnonceNomVide);
    LANCER_TEST(testAnnonceNomLong);
    LANCER_TEST(testAnnoncesDistinctes);
    return BILAN_TESTS();
}
