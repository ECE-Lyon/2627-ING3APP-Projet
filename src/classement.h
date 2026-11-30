/*
 * classement.h — Classement des participants d'un tournoi.
 * Fichier du BINÔME B (jour 4).
 */
#ifndef CLASSEMENT_H
#define CLASSEMENT_H

#include "combattant.h"

void trierParVictoires(Combattant participants[], int nbParticipants);
void afficherClassement(Combattant participants[], int nbParticipants, int nbLignesMax);

#endif
