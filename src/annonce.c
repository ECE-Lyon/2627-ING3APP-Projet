/*
 * annonce.c — Fichier de B1 (jour 5).
 * Les tests sont dans tests/test_annonce.c.
 */
#include <stdlib.h>
#include <string.h>
#include "annonce.h"

#define DEBUT_ANNONCE "*** "
#define FIN_ANNONCE   ", champion de l'arene ! ***"

/* ===================== TODO(etudiant) — Jour 5 — B1 =====================
 * But       : fabriquer le message qui proclame le champion, dans une chaîne qui a
 *             EXACTEMENT la taille nécessaire (allocation dynamique).
 * Reçoit    : nomChampion (non modifié).
 * Effet     : réserve avec malloc juste assez de caractères pour DEBUT_ANNONCE, le nom,
 *             FIN_ANNONCE et le '\0' final, puis y écrit le message complet.
 * Renvoie   : l'adresse de la nouvelle chaîne, ou NULL si malloc échoue.
 *             C'est l'APPELANT qui devra la libérer avec free.
 * Exemples  : "Kazor" -> "*** Kazor, champion de l'arene ! ***"  (36 caractères + '\0')
 *             ""      -> "*** , champion de l'arene ! ***"
 * Pistes    : Relisez d'abord experiences/experience3_malloc.c (jour 4).
 *             strlen fonctionne aussi sur DEBUT_ANNONCE et FIN_ANNONCE.
 *             Pourquoi ne pas simplement déclarer char annonce[100] et renvoyer annonce ?
 *             (Souvenez-vous de l'expérience 2.)
 * Tests     : testAnnonceCourte, testAnnonceNomVide, testAnnonceNomLong, testAnnoncesDistinctes
 * ======================================================================== */
char *creerAnnonce(const char nomChampion[]) {
    (void)nomChampion; /* à supprimer */
    return NULL;
}
