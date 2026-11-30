/*
 * classement.h — Classement des participants d'un tournoi.
 * Fichier de B2 (jour 2).
 */
#ifndef CLASSEMENT_H
#define CLASSEMENT_H

#include "combattant.h"

/* ---------- Jour 2 ---------- */
void trierParVictoires(Combattant participants[], int nbParticipants);

/* ---------- Fourni ---------- */
void afficherClassement(Combattant participants[], int nbParticipants, int nbLignesMax);

#endif
