/*
 * recrutement.c — Fichier du BINÔME B (jours 3 et 5).
 * Les tests sont dans tests/test_recrutement.c.
 */
#include <stdlib.h>
#include <string.h>
#include "recrutement.h"
#include "hasard.h"

#define NB_SYLLABES     16
#define TAILLE_SYLLABE   4   /* 3 lettres au plus + '\0' */

/* ===================== TODO(etudiant) — Jour 3 — Binôme B =====================
 * But       : inventer un nom de combattant en collant 2 ou 3 syllabes tirées au hasard,
 *             avec une majuscule au début. Exemples : "Kazor", "Drathagon", "Elmi".
 * Reçoit    : nom : tableau d'au moins TAILLE_NOM caractères (MODIFIÉ).
 * Effet     : - le nombre de syllabes (2 ou 3) est tiré au hasard ;
 *             - chaque syllabe est tirée au hasard dans le tableau syllabes ci-dessous
 *               (la même peut sortir deux fois) ;
 *             - la première lettre est mise en majuscule.
 * Pistes    : syllabes est un tableau de chaînes : syllabes[2] est la chaîne "bul".
 *             Que doit contenir nom AVANT de lui coller la première syllabe ?
 *             En ASCII, 'a' vaut 97 et 'A' vaut 65 : comment passer de 'k' à 'K' ?
 * Tests     : testNomLongueur, testNomMajusculePuisMinuscules, testNomsVaries
 * ============================================================================== */
void genererNom(char nom[]) {
    /* Tableau 2D de caractères : 16 lignes, et chaque ligne est une chaîne de 4 cases au plus. */
    char syllabes[NB_SYLLABES][TAILLE_SYLLABE] = {
        "ka", "zor", "bul", "mi", "tha", "rok", "el", "dra",
        "gon", "vy", "lu", "mar", "sen", "to", "rax", "ni"
    };

    (void)syllabes; /* à supprimer */
    nom[0] = '\0';
}

/* ===================== TODO(etudiant) — Jour 3 — Binôme B =====================
 * But       : créer un adversaire au hasard.
 * Reçoit    : pCombattant (MODIFIÉ).
 * Effet     : nom inventé par genererNom ; PV max, attaque et défense tirés au hasard entre
 *             PV_MIN et PV_MAX, ATTAQUE_MIN et ATTAQUE_MAX, DEFENSE_MIN et DEFENSE_MAX.
 *             Tous les autres champs comme pour n'importe quel combattant.
 * Pistes    : Une fonction du binôme A fait déjà presque tout le travail.
 *             Où ranger le nom inventé avant de le donner à cette fonction ?
 * Tests     : testAleatoireCaracteristiques, testAleatoirePleineForme
 * ============================================================================== */
void creerCombattantAleatoire(Combattant *pCombattant) {
    (void)pCombattant; /* à supprimer */
}

/* ===================== TODO(etudiant) — Jour 5 — Binôme B =====================
 * But       : créer le tableau des participants du grand tournoi, de la taille choisie par
 *             le joueur pendant l'exécution du programme (allocation dynamique).
 * Reçoit    : nbParticipants : le nombre de combattants voulus.
 * Effet     : réserve avec malloc un tableau de nbParticipants combattants, puis remplit
 *             chaque case avec un combattant aléatoire.
 * Renvoie   : l'adresse du tableau, ou NULL si nbParticipants < 1 ou si malloc a échoué.
 *             C'est l'APPELANT qui devra libérer ce tableau avec free.
 * Exemples  : creerParticipants(1000) -> un tableau de 1000 combattants tous différents
 *             creerParticipants(0)    -> NULL
 * Pistes    : Lisez d'abord experiences/experience3_malloc.c.
 *             Combien d'octets demander à malloc ? (sizeof est votre ami.)
 *             Une fois créé, s'utilise-t-il différemment d'un tableau automatique ?
 * Tests     : testParticipantsNombreInvalide, testParticipantsRemplis, testParticipantsBeaucoup
 * ============================================================================== */
Combattant *creerParticipants(int nbParticipants) {
    (void)nbParticipants; /* à supprimer */
    return NULL;
}
