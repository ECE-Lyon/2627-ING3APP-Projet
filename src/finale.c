/*
 * finale.c — Fichier de A2 (jour 5).
 * Les tests sont dans tests/test_finale.c.
 */
#include <stdlib.h>
#include "finale.h"

/* ===================== TODO(etudiant) — Jour 5 — A2 =====================
 * But       : après le grand tournoi, recopier les meilleurs participants dans un NOUVEAU
 *             tableau, pour qu'ils disputent une finale. Le grand tableau des participants
 *             pourra alors être libéré, sans perdre les finalistes.
 * Reçoit    : participants : tableau DÉJÀ TRIÉ (non modifié, d'où le « const ») ;
 *             nbParticipants ; nbMeilleurs : combien de finalistes copier.
 * Effet     : réserve avec malloc un tableau de nbMeilleurs combattants, puis y recopie les
 *             nbMeilleurs premiers participants.
 * Renvoie   : l'adresse du nouveau tableau, ou NULL si nbMeilleurs < 1, si nbMeilleurs est
 *             plus grand que nbParticipants, ou si malloc échoue.
 *             C'est l'APPELANT qui devra libérer ce tableau avec free.
 * Exemples  : 2000 participants, nbMeilleurs = 4 -> un tableau de 4 combattants, copies des
 *             cases 0 à 3 ; modifier la copie ne modifie PAS l'original.
 *             5 participants, nbMeilleurs = 8 -> NULL
 * Pistes    : Relisez d'abord experiences/experience3_malloc.c (jour 4).
 *             Une structure se copie en une seule affectation.
 * Tests     : testMeilleursInvalides, testMeilleursCopies, testMeilleursIndependants
 * ======================================================================== */
Combattant *copierMeilleurs(const Combattant participants[], int nbParticipants, int nbMeilleurs) {
    (void)participants; (void)nbParticipants; (void)nbMeilleurs; /* à supprimer */
    return NULL;
}
