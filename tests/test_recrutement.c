/*
 * test_recrutement.c — Tests de src/recrutement.c (binôme B, jours 3 et 5).
 */
#include <stdlib.h>
#include <string.h>
#include "mini_test.h"
#include "recrutement.h"

#define NB_ESSAIS 1000

/* Renvoie 1 si les caractéristiques d'un combattant aléatoire sont dans les bonnes bornes. */
static int caracteristiquesCorrectes(Combattant c) {
    return c.pvMax >= PV_MIN && c.pvMax <= PV_MAX
        && c.attaque >= ATTAQUE_MIN && c.attaque <= ATTAQUE_MAX
        && c.defense >= DEFENSE_MIN && c.defense <= DEFENSE_MAX
        && strlen(c.nom) >= 4;
}

/* Un combattant « vide » : tant que votre fonction n'est pas écrite, le test lit des zéros
 * au lieu de valeurs imprévisibles. */
static Combattant combattantVide(void) {
    Combattant c;

    c.nom[0] = '\0';
    c.pv = 0;
    c.pvMax = 0;
    c.attaque = 0;
    c.defense = 0;
    c.potions = 0;
    c.enDefense = 0;
    c.estHumain = 0;
    c.victoires = 0;
    return c;
}

/* ============================== Jour 3 ============================== */

static void testNomLongueur(void) {
    char nom[TAILLE_NOM];
    int i;
    int nbAnomalies = 0;
    int vuCourt = 0;   /* un nom de 5 lettres ou moins : forcément 2 syllabes */
    int vuLong = 0;    /* un nom de 7 lettres ou plus : forcément 3 syllabes */

    for (i = 0; i < NB_ESSAIS; i++) {
        int longueur;
        genererNom(nom);
        longueur = (int)strlen(nom);
        if (longueur < 4 || longueur > 9) {
            nbAnomalies++;
        }
        if (longueur <= 5) {
            vuCourt = 1;
        }
        if (longueur >= 7) {
            vuLong = 1;
        }
    }
    VERIFIER_EGAL_INT(nbAnomalies, 0);
    VERIFIER(vuCourt && vuLong, "il faut des noms de 2 syllabes ET des noms de 3 syllabes");
}

static void testNomMajusculePuisMinuscules(void) {
    char nom[TAILLE_NOM];
    int i;
    int j;
    int nbAnomalies = 0;

    for (i = 0; i < NB_ESSAIS; i++) {
        genererNom(nom);
        if (nom[0] < 'A' || nom[0] > 'Z') {
            nbAnomalies++;
        }
        for (j = 1; nom[j] != '\0'; j++) {
            if (nom[j] < 'a' || nom[j] > 'z') {
                nbAnomalies++;
            }
        }
    }
    VERIFIER_EGAL_INT(nbAnomalies, 0);
}

static void testNomsVaries(void) {
    char nom[TAILLE_NOM];
    char precedent[TAILLE_NOM];
    int i;
    int nbChangements = 0;

    genererNom(precedent);
    for (i = 0; i < 100; i++) {
        genererNom(nom);
        if (strcmp(nom, precedent) != 0) {
            nbChangements++;
        }
        strcpy(precedent, nom);
    }
    VERIFIER(nbChangements >= 90, "deux noms generes a la suite doivent presque toujours differer");
}

static void testAleatoireCaracteristiques(void) {
    int i;
    int nbAnomalies = 0;
    int vuPvMin = 0;
    int vuPvMax = 0;

    for (i = 0; i < NB_ESSAIS; i++) {
        Combattant c = combattantVide();
        creerCombattantAleatoire(&c);
        if (!caracteristiquesCorrectes(c)) {
            nbAnomalies++;
        }
        if (c.pvMax == PV_MIN) {
            vuPvMin = 1;
        }
        if (c.pvMax == PV_MAX) {
            vuPvMax = 1;
        }
    }
    VERIFIER_EGAL_INT(nbAnomalies, 0);
    VERIFIER(vuPvMin && vuPvMax, "les PV max doivent pouvoir valoir PV_MIN et PV_MAX");
}

static void testAleatoirePleineForme(void) {
    Combattant c = combattantVide();

    creerCombattantAleatoire(&c);
    VERIFIER(c.pv == c.pvMax && c.pv > 0, "un nouveau combattant est en pleine forme");
    VERIFIER_EGAL_INT(c.potions, NB_POTIONS_DEPART);
    VERIFIER_EGAL_INT(c.enDefense, 0);
    VERIFIER_EGAL_INT(c.estHumain, 0);
    VERIFIER_EGAL_INT(c.victoires, 0);
}

/* ============================== Jour 5 ============================== */

static void testParticipantsNombreInvalide(void) {
    VERIFIER(creerParticipants(0) == NULL, "0 participant -> NULL");
    VERIFIER(creerParticipants(-3) == NULL, "-3 participants -> NULL");
}

static void testParticipantsRemplis(void) {
    Combattant *participants = creerParticipants(50);
    int i;
    int nbAnomalies = 0;

    VERIFIER(participants != NULL, "creerParticipants(50) ne doit pas renvoyer NULL");
    if (participants == NULL) {
        return;   /* inutile d'aller plus loin : on ne peut pas lire un tableau qui n'existe pas */
    }
    for (i = 0; i < 50; i++) {
        if (!caracteristiquesCorrectes(participants[i]) || participants[i].pv != participants[i].pvMax) {
            nbAnomalies++;
        }
    }
    VERIFIER_EGAL_INT(nbAnomalies, 0);
    free(participants);
}

static void testParticipantsBeaucoup(void) {
    int nb = NB_MAX_GRAND_TOURNOI;
    Combattant *participants = creerParticipants(nb);

    VERIFIER(participants != NULL, "creerParticipants(3000) ne doit pas renvoyer NULL");
    if (participants == NULL) {
        return;
    }
    VERIFIER(caracteristiquesCorrectes(participants[0]), "le premier participant doit etre rempli");
    VERIFIER(caracteristiquesCorrectes(participants[nb - 1]), "le dernier participant doit etre rempli");
    free(participants);
}

int main(void) {
    printf("--- Jour 3 ---\n");
    LANCER_TEST(testNomLongueur);
    LANCER_TEST(testNomMajusculePuisMinuscules);
    LANCER_TEST(testNomsVaries);
    LANCER_TEST(testAleatoireCaracteristiques);
    LANCER_TEST(testAleatoirePleineForme);
    printf("--- Jour 5 ---\n");
    LANCER_TEST(testParticipantsNombreInvalide);
    LANCER_TEST(testParticipantsRemplis);
    LANCER_TEST(testParticipantsBeaucoup);
    return BILAN_TESTS();
}
